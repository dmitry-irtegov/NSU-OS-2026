#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

int main()
{
    printf("Real user ID = %ld\n", (long)getuid());
    printf("Effective user ID = %ld\n", (long)geteuid());

    FILE* file = fopen("file", "r");
    if (file == NULL) {
        perror("fopen (before setuid)");
    }
    else {
        printf("File opened successfully\n\n");
        fclose(file);
    }

    if (setuid(getuid()) == -1) {
        perror("setuid");
        return 1;
    }

    printf("RUID and EUID set to the same value:\n");
    printf("Real user ID = %ld\n", (long)getuid());
    printf("Effective user ID = %ld\n", (long)geteuid());

    file = fopen("file", "r");
    if (file == NULL) {
        perror("fopen (after setuid)");
    }
    else {
        printf("File opened successfully again\n");
        fclose(file);
    }

    return 0;
}

