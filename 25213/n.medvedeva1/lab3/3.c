#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int main(void)
{
    FILE *file;

    printf("Real UID: %ld\n", (long)getuid());
    printf("Effective UID: %ld\n", (long)geteuid());

    file = fopen("secretFile.txt", "r");

    if (file == NULL) {
        perror("fopen");
    } else {
        printf("File opened successfully\n");
        fclose(file);
    }

    if (setuid(getuid()) == -1) {
        perror("setuid");
        return 1;
    }

    printf("\nAfter setuid:\n");
    printf("Real UID: %ld\n", (long)getuid());
    printf("Effective UID: %ld\n", (long)geteuid());

    file = fopen("secretFile.txt", "r");

    if (file == NULL) {
        perror("fopen");
    } else {
        printf("File opened successfully\n");
        fclose(file);
    }

    return 0;
}
