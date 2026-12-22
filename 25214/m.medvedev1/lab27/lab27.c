#include <stdio.h>
#include <sys/wait.h>
#include <stdlib.h>

int main() {
    FILE *file = fopen("file.txt", "r");

    if (file == NULL) {
        perror("fopen");
        return 1;
    }

    FILE *fp = popen("wc -l", "w");

    if (fp == NULL) {
        perror("popen");
        fclose(file);
        return 1;
    }

    int c;
    int has_chars = 0;
    int result = EXIT_SUCCESS;
    while ((c = fgetc(file)) != EOF) {
        if (c != '\n') {
            has_chars = 1;
        } else {
            if (has_chars == 0 && fputc('\n', fp) == EOF) {
                perror("fputc");
                result = EXIT_FAILURE;
                break;
            }

            has_chars = 0;
        }
    }

    if (ferror(file)) {
        perror("fgetc");
        result = EXIT_FAILURE;
    }

    fclose(file);

    int child_status = pclose(fp);

    if (child_status == -1) {
        perror("pclose");
        return EXIT_FAILURE;
    }

    if (!WIFEXITED(child_status) || WEXITSTATUS(child_status) != 0) {
        fprintf(stderr, "child failed\n");
        return EXIT_FAILURE;
    }

    return result;
}