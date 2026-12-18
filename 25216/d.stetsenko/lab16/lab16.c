#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>

int main(void)
{
    struct termios oldt, newt;

    if (tcgetattr(STDIN_FILENO, &oldt) == -1) {
        perror("tcgetattr");
        return 1;
    }

    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);

    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &newt) == -1) {
        perror("tcsetattr");
        return 1;
    }

    printf("Continue? [y/n] ");
    fflush(stdout);

    char c;
    if (read(STDIN_FILENO, &c, 1) != 1) {
        perror("read");
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &oldt);
        return 1;
    }

    printf("%c\n", c);

    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &oldt) == -1) {
        perror("tcsetattr");
        return 1;
    }

    if (c == 'y' || c == 'Y') {
        printf("You answered yes\n");
    } else if (c == 'n' || c == 'N') {
        printf("You answered no\n");
    } else {
        printf("Unknown answer: '%c'\n", c);
    }

    return 0;
}
