#define _POSIX_C_SOURCE 200809L
#include <stdint.h>
#include <stdio.h>
#include <unistd.h>

static void show_access(const char *stage)
{
    printf("%s: RUID=%ju, EUID=%ju\n", stage,
           (uintmax_t)getuid(), (uintmax_t)geteuid());
    fflush(stdout);

    FILE *file = fopen("lab3-data.txt", "r");
    if (file == NULL) {
        perror("fopen");
        return;
    }

    puts("fopen: OK");
    if (fclose(file) == EOF) {
        perror("fclose");
    }
}

int main(void)
{
    show_access("Before setuid");
    if (setuid(getuid()) == -1) {
        perror("setuid");
        return 1;
    }

    show_access("After setuid");
    return 0;
}
