#include <stdio.h>
#include <ctype.h>

int main(void) {
    int c;
    while ((c = getchar()) != EOF) {
        if (putchar(toupper(c)) == EOF) {
            perror("putchar failed");
            return 1;
        }
    }

    return 0;
}
    
