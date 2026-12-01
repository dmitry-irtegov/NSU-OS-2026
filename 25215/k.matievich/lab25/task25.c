#include <unistd.h>
#include <string.h>
#include <limits.h>
#include <ctype.h>



int main() {

    int pipefd[2];

    int status = pipe(pipefd);

    if (status == -1) {
        write(2, "Pipe is not opened\n", strlen("Pipe is not opened\n"));
        return 1;
    }

    pid_t pid = fork();

    if (pid == -1) {
        write(2, "Fork failed\n", strlen("Fork failed\n"));
        return 1;
    }

    if (pid == 0) {

        char message[] = "Message with DIFFERENT ReGiStErS\n";
        write(pipefd[1], message, strlen(message));

    } else {

        char buf[PIPE_BUF];

        int count = read(pipefd[0], buf, PIPE_BUF - 1);

        if (count > 0) {
            buf[count] = '\0';

            for (int i = 0; i < count; i++) {
                buf[i] = toupper(buf[i]);
            }

            write(0, buf, count + 1);
        } else {
            write(2, "Reading error\n", strlen("Reading error\n"));
        }

    }

    return 0;
}