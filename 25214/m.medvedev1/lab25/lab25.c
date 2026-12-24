#include <stdio.h>
#include <unistd.h>
#include <ctype.h>
#include <sys/wait.h>
#include <string.h>

int main() {
    int fd[2];

    if (pipe(fd) == -1) {
        perror("pipe");
        return 1;
    }

    pid_t pid = fork();

    if (pid == -1) {
        perror("fork");
        return 1;
    } else if (pid == 0) {
        close(fd[1]);

        char buffer[64];
        ssize_t n;

        while ((n = read(fd[0], buffer, sizeof(buffer) - 1)) > 0) {
            for (ssize_t i = 0; i < n; i++) {
                buffer[i] = (unsigned char)toupper((unsigned char)buffer[i]);
            }

            buffer[n] = '\0';
            printf("%s", buffer);
        }

        if (n == -1) {
            perror("read");
            close(fd[0]);
            return 1;
        }

        close(fd[0]);
    } else {
        close(fd[0]);

        char text[] = "HeLLo WoRLd!\n";
        if (write(fd[1], text, strlen(text)) == -1) {
            perror("write");
            close(fd[1]);
            return 1;
        }

        close(fd[1]);

        if (waitpid(pid, NULL, 0) == -1) {
            perror("waitpid");
            return 1;
        }
    }

    return 0;
}