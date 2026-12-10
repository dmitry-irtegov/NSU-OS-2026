#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>
#include <signal.h>

static struct termios oldt;

static void restore() {
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
}

static void handle_signal(int sig) {
    restore();
    _exit(128 + sig);
}

int main() {
    struct termios newt;
    char answer;

    tcgetattr(STDIN_FILENO, &oldt);

    atexit(restore);
    signal(SIGINT, handle_signal);
    signal(SIGTERM, handle_signal);
    signal(SIGHUP, handle_signal);

    newt = oldt;

    newt.c_lflag &= ~(ICANON | ECHO);
    newt.c_cc[VMIN] = 1; 
    newt.c_cc[VTIME] = 0;

    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    printf("Enter symbol: ");
    fflush(stdout);

    answer = getchar();

    printf("\nYou have entered a symbol: %c\n", answer);

    return 0;
}
