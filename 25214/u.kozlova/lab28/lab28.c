#include <stdio.h>
#include <stdlib.h>
#include <libgen.h>
#include <time.h>
#include <sys/wait.h>

int main(void)
{
    FILE *fp[2];

    if (p2open("sort -n", fp) == -1) {
        perror("p2open");
        return 1;
    }

    srand(time(NULL));

    for (int i = 0; i < 100; i++) {
        fprintf(fp[0], "%d\n", rand() % 100);
    }

    fclose(fp[0]);

    int number;
    for (int i = 0; i < 100 && fscanf(fp[1], "%d", &number) == 1; i++) {
        printf("%d", number);

        if ((i + 1) % 10 == 0) {
            printf("\n");
        } else {
            printf(" ");
        }
    }

    int status = p2close(fp);

    if (status == -1) {
        perror("p2close");
        return 1;
    }

    if (WIFEXITED(status)) {
        int exit_status = WEXITSTATUS(status);

        if (exit_status != 0) {
            fprintf(stderr, "Sort failed with code %d\n", exit_status);
            return 1;
        }
    } else if (WIFSIGNALED(status)) {
        int sig = WTERMSIG(status);
        fprintf(stderr, "Sort killed by sig: %d\n", sig);
        return 1;
    }

    return 0;
}
