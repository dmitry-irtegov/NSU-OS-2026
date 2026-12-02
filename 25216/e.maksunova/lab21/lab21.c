#include <stdio.h>
#include <signal.h>
#include <unistd.h>

volatile sig_atomic_t count = 0;

void sigint_handler(int sig) {
    count++;
    write(1, "\a", 1);
}

void sigquit_handler(int sig) {
    printf("\nBeep sounded %d times.\n", count);
    _exit(0);
}

int main() {
    struct sigaction sa = {{0}};

    sa.sa_handler = sigint_handler;
    sigaction(SIGINT, &sa, NULL);

    sa.sa_handler = sigquit_handler;
    sigaction(SIGQUIT, &sa, NULL);

    while (1)
        pause();
}
