#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define BUF_SIZE 30

int main(void) {
    char received_text[BUF_SIZE];

    while (fgets(received_text, BUF_SIZE, stdin) != NULL) {
        size_t len = strlen(received_text);
        for (size_t i = 0; i < len; i++) {
            received_text[i] = (char) toupper((unsigned char) received_text[i]);
        }
        fwrite(received_text, 1, len, stdout);
        if (fflush(stdout) == EOF) {
            perror("fflush");
            return 1;
        }
    }

    if (ferror(stdin)) {
        perror("fgets");
        return 1;
    }

    return 0;
}
