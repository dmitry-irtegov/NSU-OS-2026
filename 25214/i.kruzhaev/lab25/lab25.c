#include <ctype.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>


int main() {
    int fildes[2];
    pid_t pid;

    if (pipe(fildes) == -1) {
        perror("Pipe open failed");
        return 1;
    }

    if ((pid = fork()) > 0) {
        close(fildes[0]);

        char msg_out[] = "Text in lower and UPPER reGIstOR\n";

        size_t written = 0;
        ssize_t w = 1;
        while (written < sizeof(msg_out)) {
            w = write(fildes[1], msg_out + written, sizeof(msg_out) - written);
            if (w == -1) {
                perror("Write operation failed");
                return 3;
            }
            written += w;
        }
        
        close(fildes[1]);

        if (waitpid(pid, NULL, 0) == -1) {
            perror("child process failed");
            return 5;
        }
    } else if (pid == 0) {
        close(fildes[1]);
        char msg_in[64] = {0};

        size_t readed = 0;
        ssize_t r = 1;
        while (readed < sizeof(msg_in) && r > 0) {
            r = read(fildes[0], msg_in + readed, sizeof(msg_in) - readed);
            if (r == -1) {
                perror("Read operation falied");
                return 4;
            }
            readed += r;
        }

        for (int i = 0; i < readed && msg_in[i] != '\0'; i++) {
            printf("%c", (unsigned char)toupper((unsigned char)msg_in[i]));
        }

        close(fildes[0]);
    } else {
        perror("Fork failed");
        return 2;
    }

    return 0;
}