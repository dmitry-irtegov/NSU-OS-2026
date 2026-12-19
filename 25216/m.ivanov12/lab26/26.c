// gcc -std=gnu17 -Wall -Wextra -Werror 26.c -o 26

#include <ctype.h>
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>

static int print_uppercase(FILE *stream) {
    int ch;

    while ((ch = fgetc(stream)) != EOF) {
        if (putchar(toupper(ch)) == EOF) {
            perror("putchar");
            return EXIT_FAILURE;
        }
    }

    if (ferror(stream)) {
        perror("fgetc");
        return EXIT_FAILURE;
    }

    if (fflush(stdout) == EOF) {
        perror("fflush");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

int main(void) {
    (void) setlocale(LC_CTYPE, "");

    FILE *stream = popen("exec cat", "r");
    if (stream == NULL) {
        perror("popen");
        return EXIT_FAILURE;
    }

    int result = print_uppercase(stream);
    int status = pclose(stream);

    if (status == -1) {
        perror("pclose");
        return EXIT_FAILURE;
    }

    if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) {
        fprintf(stderr, "cat failed.\n");
        return EXIT_FAILURE;
    }

    return result;
}
