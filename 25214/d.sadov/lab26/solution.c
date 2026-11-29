#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "usage: %s <string>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    FILE *fp = popen("./upper_worker", "w");
    if (!fp) {
        perror("popen failed");
        exit(EXIT_FAILURE);
    }

    if (fputs(argv[1], fp) == EOF || fputc('\n', fp) == EOF) {
        perror("fputs error");
        pclose(fp);
        exit(EXIT_FAILURE);
    }

    if (pclose(fp) == -1) {
        perror("pclose failed");
        exit(EXIT_FAILURE);
    }

    return 0;
}
