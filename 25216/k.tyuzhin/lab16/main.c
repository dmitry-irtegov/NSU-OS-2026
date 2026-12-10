#include <stdio.h>
#include <unistd.h>
#include <termios.h>
#include <signal.h>

static struct termios savetty;

static void handler(int sig) {
    tcsetattr(STDIN_FILENO, TCSANOW, &savetty);

    _exit(128 + sig);
}

int main() {
    struct termios tty;

    if (!isatty(STDIN_FILENO)) {
        perror("isatty");
        return 1;
    }

    if (tcgetattr(STDIN_FILENO, &tty) == -1) {
        perror("tcgetattr");
        return 1;
    }

    savetty = tty;

    if (signal(SIGINT, handler) == SIG_ERR ||
        signal(SIGQUIT, handler) == SIG_ERR ||
        signal(SIGTERM, handler) == SIG_ERR) {
        perror("signal");
        return 1;
    }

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

    char ch;
    ssize_t n = read(STDIN_FILENO, &ch, 1);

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