#include <stdio.h>
#include <unistd.h>
#include <termios.h>

int main() {
    struct termios tty, savetty;
    char ch;
    ssize_t n;

    if (!isatty(STDIN_FILENO)) {
        perror("isatty");
        return 1;
    }

    if (tcgetattr(STDIN_FILENO, &tty) == -1) {
        perror("tcgetattr");
        return 1;
    }

    savetty = tty;

    tty.c_lflag &= ~ICANON;
    tty.c_cc[VMIN] = 1;
    tty.c_cc[VTIME] = 0;

    if (printf("Do you want to continue? (y/n): ") < 0 ||
        fflush(stdout) == EOF) {
        perror("stdout");
        return 1;
    }

    if (tcsetattr(STDIN_FILENO, TCSANOW, &tty) == -1) {
        perror("tcsetattr");
        return 1;
    }

    n = read(STDIN_FILENO, &ch, 1);

    if (n == -1)
        perror("read");

    if (tcsetattr(STDIN_FILENO, TCSANOW, &savetty) == -1) {
        perror("tcsetattr");
        return 1;
    }

    if (n == -1)
        return 1;

    if (n == 0) {
        fprintf(stderr, "End of input\n");
        return 1;
    }

    if (printf("\nYour answer: %c\n", ch) < 0 ||
        fflush(stdout) == EOF) {
        perror("stdout");
        return 1;
    }

    return 0;
}