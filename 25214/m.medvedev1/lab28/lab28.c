#include <stdio.h>
#include <stdlib.h>
#include <libgen.h>
#include <time.h>
#include <sys/wait.h>

int main() {
    FILE *fp[2];

    if (p2open("sort -n", fp) == -1) {
        perror("p2open");
        return EXIT_FAILURE;
    }

    srand(time(NULL));

    for (int i = 0; i < 100; i++) {
        int number = rand() % 100;
        fprintf(fp[0], "%d\n", number);
    }

    fclose(fp[0]);

    int number;
    int count = 0;
    while (count < 100 && fscanf(fp[1], "%d", &number) == 1) {
        count++;

        printf("%2d ", number);

        if (count % 10 == 0) {
            printf("\n");
        }
    }

    int status = p2close(fp);

    if (status == -1) {
        perror("p2close");
        return EXIT_FAILURE;
    }

    if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) {
        fprintf(stderr, "Child failed\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;

}