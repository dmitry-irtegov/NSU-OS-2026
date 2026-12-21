#include <csignal>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int count = 0;
volatile sig_atomic_t quit = 0;
void sigint_handler(int sig) {
    write(STDOUT_FILENO, "\a", 1);
    count++;
}

void sigquit_handler(int sig) {
    quit = 1;
}

int main() {
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));

    sa.sa_handler = sigint_handler;
    if (sigaction(SIGINT, &sa, NULL) == -1) {
        perror("sigaction sigint");
        exit(EXIT_FAILURE);
    }

    sa.sa_handler = sigquit_handler;
    if (sigaction(SIGQUIT, &sa, NULL) == -1) {
        perror("sigaction sigquit");
        exit(EXIT_FAILURE);
    }

    while (!quit) {
        pause();
    }
    printf("\n%d\n", count);
    return 0;
}
