#include <unistd.h>
#include <string.h>
#include <limits.h>
#include <ctype.h>
#include <stdio.h>
#include <sys/wait.h>



int main() {

    int pipefd[2];

    int status = pipe(pipefd);

    if (status == -1) {
        perror("pipe");
        return 1;
    }

    pid_t pid = fork();

    if (pid == -1) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {

        close(pipefd[0]);

        const char* message = "Message with DIFFERENT ReGiStErS\n";
        size_t len = strlen(message);

        size_t total_written = 0;
        while (total_written < len) {
            ssize_t written = write(pipefd[1], message + total_written, len - total_written);
            if (written == -1) {
                perror("write");
                close(pipefd[1]);
                return 1;
            }
            total_written += (size_t)written;
        }

        close(pipefd[1]);
        return 0;

    } else {

        close(pipefd[1]);

        char buf[PIPE_BUF];

        ssize_t count = read(pipefd[0], buf, PIPE_BUF - 1);

        while (count > 0) {
            buf[count] = '\0';

            for (ssize_t i = 0; i < count; i++) {
                buf[i] = toupper((unsigned char)buf[i]);
            }

            if ((write(1, buf, count)) == -1) {
                perror("write");
                close(pipefd[0]);
                waitpid(pid, NULL, 0);
                return 1;
            }

            count = read(pipefd[0], buf, PIPE_BUF - 1);
        } 

        if (count == -1) {
            perror("read");
            close(pipefd[0]);
            waitpid(pid, NULL, 0);
            return 1;
        }

        close(pipefd[0]);

        if (waitpid(pid, NULL, 0) == -1) {
            perror("waitpid");
            return 1;
        }

    }

    return 0;
}