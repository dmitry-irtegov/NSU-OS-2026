#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int c;
    while ((c = getchar()) != EOF) {
        if (putchar(toupper(c)) == EOF) {
            perror("putchar failed");
            return EXIT_FAILURE;
        }
    }

    if (ferror(stdin)) {
        perror("getchar failed");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
