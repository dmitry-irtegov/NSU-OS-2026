#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s FILE\n", argv[0]);
        return EXIT_FAILURE;
    }

    char cmd[4096];
    int n = snprintf(cmd, sizeof(cmd),"grep '^$' \"%s\" | wc -l",argv[1]);

    if (n < 0 || (size_t)n >= sizeof(cmd)) {
        fprintf(stderr, "error of len filename\n");
        return EXIT_FAILURE;
    }

    FILE *fp = popen(cmd, "r");
    if (fp == NULL) {
        perror("popen");
        return EXIT_FAILURE;
    }

    char buf[64];
    if (fgets(buf, sizeof(buf), fp) == NULL) {
        pclose(fp);
        fprintf(stderr, "can't read wc result \n");
        return EXIT_FAILURE;
    }

    int status = pclose(fp);
    if (status == -1) {
        perror("pclose");
        return EXIT_FAILURE;
    }

    long empty_lines = strtol(buf, NULL, 10);
    printf("count of empty lines: %ld\n", empty_lines);

    return EXIT_SUCCESS;
}