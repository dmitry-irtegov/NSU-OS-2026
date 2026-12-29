#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

void subroutine(char *filename) {
    printf("real UID: %d\nefct UID: %d\n", getuid(), geteuid());
    FILE *fp = fopen(filename, "r");
    if (fp != NULL) {
        printf("successfully opened: '%s'.\n", filename);
        fclose(fp);
    } else {
        perror("fopen");
    }
}

int main(int argc, char *argv[]) {
    if (argc==1 || argc > 2) {
        printf("provide a filename as a single argument.\n");
        return 0;
    }
    char *filename = argv[1];
    subroutine(filename);
    if (setuid(getuid()) != 0) {
        perror("setuid");
    }
    subroutine(filename);
    return 0;
}
