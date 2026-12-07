
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <libgen.h>

#define COUNT 100
#define PER_LINE 10

int main(void) {
    FILE *fp[2];

    if (p2open("head -n 100 | sort -n", fp) == -1) {
        perror("p2open");
        return 1;
    }

    srand((unsigned int)time(NULL));

    for (int i = 0; i < COUNT; i++) {
        if (fprintf(fp[0], "%d\n", rand() % 100) < 0) {
            perror("fprintf");
            p2close(fp);
            return 1;
        }
    }

    if (fflush(fp[0]) == EOF) {
        perror("fflush");
        p2close(fp);
        return 1;
    }

    int number;

    for (int i = 0; i < COUNT; i++) {
        if (fscanf(fp[1], "%d", &number) != 1) {
            fprintf(stderr, "Failed to read number\n");
            p2close(fp);
            return 1;
        }

        printf("%2d", number);

        if ((i + 1) % PER_LINE == 0)
            printf("\n");
        else
            printf(" ");
    }

    int status = p2close(fp);

    if (status == -1) {
        perror("p2close");
        return 1;
    }

    if (status != 0) {
        fprintf(stderr, "Command failed\n");
        return 1;
    }

    return 0;
}
