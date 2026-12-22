#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ctype.h>
#include <string.h>
#include <errno.h>
#include <sys/wait.h>

int main(void)
{
    int fd[2];
    pid_t pid;

    if (pipe(fd) == -1)
        perror("error Pipe");
        exit(EXIT_FAILURE);

    pid = fork();
    if (pid == -1)
    perror("error fork");
        exit(EXIT_FAILURE);

    if (pid == 0) {
        char buf[256];
        ssize_t n;

        close(fd[1]);

        while ((n = read(fd[0], buf, sizeof(buf))) > 0) {
            for (ssize_t i = 0; i < n; i++)
                putchar(toupper((unsigned char)buf[i]));
        }

        if (n == -1) {
            perror("error read")
            close(fd[0]);
            exit(EXIT_FAILURE);
        }
        close(fd[0]);
        exit(EXIT_SUCCESS);
    } else {
        const char *text = "Hello, UNIX! This Is Mixed Case Text 123.\n";
        size_t len = strlen(text);
        size_t off = 0;

        close(fd[0]);

        while (off < len) {
            ssize_t n = write(fd[1], text + off, len - off);
            if (n == -1) {
                if (errno == EINTR)
                    continue;
                close(fd[1]);
                perror("error write");
                exit(EXIT_FAILURE);
            }
            off += (size_t)n;
        }

        close(fd[1]);

        if (waitpid(pid, NULL, 0) == -1)
            perror("error waitpid");
            exit(EXIT_FAILURE);
    }

    return 0;
}