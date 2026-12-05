#include <unistd.h>
#include <string.h>
#include <ctype.h>
#include <stdio.h>
#include <sys/types.h>

#define BUF_SIZE 30

int main() {
    int fildes[2];
    if (pipe(fildes) == -1) {
        perror("pipe");
        return 1;
    }

    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        return 1;
    }

    if (pid != 0) {
        char sent_text[BUF_SIZE];
        
        if (close(fildes[0]) == -1) {
            perror("close");
            return 1;
        }

        while (1) {
            if (fgets(sent_text, BUF_SIZE, stdin) == NULL) {
                if (ferror(stdin)) {
                    perror("fgets");
                    return 1;
                }
                break;
            }
            size_t len = strlen(sent_text);
            if (write(fildes[1], sent_text, len) == -1) {
                perror("write");
                return 1;
            }

            if (sent_text[len - 1] == '\n') {
                break;
            }
        }

    } else {
        char received_text[BUF_SIZE];
        ssize_t n;
        
        if (close(fildes[1]) == -1) {
            perror("close");
            return 1;
        }
        
        while ((n = read(fildes[0], received_text, BUF_SIZE)) > 0) {
            for (int i = 0; i < n; i++) {
                received_text[i] = toupper(received_text[i]);
            }
            fwrite(received_text, 1, n, stdout);
        }
        if (n == -1) {
            perror("read");
            return 1;
        }
    }
    return 0;
}
