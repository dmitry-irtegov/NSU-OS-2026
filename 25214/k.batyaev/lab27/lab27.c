#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Need file\n");
        return EXIT_FAILURE;
    }

    FILE *in = fopen(argv[1], "r");
    if (in == NULL) {
        perror(argv[1]);
        return EXIT_FAILURE;
    }

    FILE *wc = popen("wc -l", "w");
    if (wc == NULL) {
        perror("popen");
        fclose(in);
        return EXIT_FAILURE;
    }

    int ch;
    int prev = '\n';
    while ((ch = fgetc(in)) != EOF) {
        if (ch == '\n' && prev == '\n') {
            if (fputc('\n', wc) == EOF) {
                perror("fputc");
                pclose(wc);
                fclose(in);
                return EXIT_FAILURE;
            }
        }
        prev = ch;
    }

    if (ferror(in)) {
        perror(argv[1]);
        pclose(wc);
        fclose(in);
        return EXIT_FAILURE;
    }

    fclose(in);

    int status = pclose(wc);
    if (status == -1) {
        perror("pclose");
        return EXIT_FAILURE;
    }
    if (status != 0) {
        fprintf(stderr, "wc exited with error\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
