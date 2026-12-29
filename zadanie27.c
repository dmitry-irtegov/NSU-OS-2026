#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s filename\n", argv[0]);
        return 1;
    }

    FILE *input = fopen(argv[1], "r");
    if (input == NULL) {
        perror("fopen");
        return 1;
    }

    FILE *output = popen("wc -l", "w");
    if (output == NULL) {
        perror("popen");
        fclose(input);
        return 1;
    }

    char *line = NULL;
    size_t capacity = 0;
    ssize_t length;
    int failed = 0;

    while ((length = getline(&line, &capacity, input)) != -1) {
        if (length == 1 && line[0] == '\n') {
            if (fputs(line, output) == EOF) {
                perror("fputs");
                failed = 1;
                break;
            }
        }
    }

    if (ferror(input)) {
        perror("getline");
        failed = 1;
    }

    free(line);

    if (fclose(input) == EOF) {
        perror("fclose");
        failed = 1;
    }

    if (pclose(output) == -1) {
        perror("pclose");
        failed = 1;
    }

    return failed;
}
