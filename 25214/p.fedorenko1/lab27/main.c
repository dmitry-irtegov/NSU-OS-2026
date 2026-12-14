#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    FILE *pipe = popen("wc -l", "w");
    if (pipe == NULL) {
        perror("popen");
        fclose(file);
        return EXIT_FAILURE;
    }

    int c;
    int empty = 1;
    int result = EXIT_SUCCESS;

    while ((c = fgetc(file)) != EOF) {
        if (c == '\n') {
            if (empty && fputc('\n', pipe) == EOF) {
                perror("fputc");
                result = EXIT_FAILURE;
                break;
            }
            empty = 1;
            
        } else {
            empty = 0;
        }
    }

    if (ferror(file)) {
        perror("fgetc");
        result = EXIT_FAILURE;
    }

    fclose(file);

    int status = pclose(pipe);

    if (status == -1) {
        perror("pclose");
        return EXIT_FAILURE;
    }

    if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) {
        return EXIT_FAILURE;
    }

    return result;
}
