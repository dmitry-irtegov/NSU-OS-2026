#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <libgen.h>
#include <sys/wait.h>

int main(void) {
    FILE *fp[2];
    int number;
    int status;
    int failed = 0;

    srand(time(NULL));

    if (p2open("sort -n", fp) == -1) {
        perror("p2open");
        return 1;
    }

    for (int i = 0; i < 100; i++) {
        fprintf(fp[0], "%d\n", rand() % 100);
    }

    if (fclose(fp[0]) == EOF) {
        perror("fclose");
        failed = 1;
    }

    if (!failed) {
        for (int i = 0; i < 100; i++) {
            if (fscanf(fp[1], "%d", &number) != 1) {
                failed = 1;
                break;
            }

            printf("%d%c", number, (i + 1) % 10 == 0 ? '\n' : ' ');
        }
    }

    if (fclose(fp[1]) == EOF) {
        perror("fclose");
        failed = 1;
    }

    if (wait(&status) == -1) {
        perror("wait");
        return 1;
    }

    if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) {
        fprintf(stderr, "sort failed\n");
        return 1;
    }

    return failed;
}
