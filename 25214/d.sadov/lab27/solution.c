#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <signal.h>

#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Invalid arguments. Usage: %s <file-name>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    FILE *in = fopen(argv[1], "r");
    if (in == NULL) {
        perror("fopen failed");
        return EXIT_FAILURE;
    }

    FILE *wc_pipe = popen("wc -l", "w");
    if (wc_pipe == NULL) {
        perror("popen failed");
        fclose(in);
        return EXIT_FAILURE;
    }

    if (signal(SIGPIPE, SIG_IGN) == SIG_ERR) {
        perror("signal failed");
        fclose(in);
        pclose(wc_pipe);
        return EXIT_FAILURE;
    }

    char buf[BUF_SIZE];
    int at_line_start = 1;
    size_t nread;

    while ((nread = fread(buf, 1, sizeof(buf), in))) {
        for (size_t i = 0; i < nread; i++) {
            if (buf[i] == '\n') {
                if (at_line_start) {
                    if (fputc('\n', wc_pipe) == EOF) {
                        perror("fputc");
                        fclose(in);
                        pclose(wc_pipe);
                        return EXIT_FAILURE;
                    }
                } else {
                    at_line_start = 1;
                }
            } else {
                at_line_start = 0;
            }
        }
    }

    if (ferror(in)) {
        perror(argv[1]);
        fclose(in);
        pclose(wc_pipe);
        return EXIT_FAILURE;
    }

    if (fclose(in) == EOF) {
        perror("fclose failed");
    }
    
    int status = pclose(wc_pipe);
    if (status == -1) {
        perror("pclose failed");
        return EXIT_FAILURE;
    }
    if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) {
        fprintf(stderr, "wc exited abnormally\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
