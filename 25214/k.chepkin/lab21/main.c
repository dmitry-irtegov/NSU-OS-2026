#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <errno.h>
#include <signal.h>

volatile sig_atomic_t sigint_count = 0;
volatile sig_atomic_t sigquit_sent = 0;
volatile sig_atomic_t bell_error = 0;

void ring() {
    unsigned char bell = '\a';
    ssize_t bytes = 0;
    do {
        bytes = write(STDOUT_FILENO, &bell, 1);
    } while (bytes == -1 && (errno == EINTR));

    if (bytes != 1) {
        bell_error = 1;
    }
}

void handle_sigint(int sig) {
    sigint_count++;
    int sig_ = sig + 1;
    int errno_backup = errno;
    ring();
    errno = errno_backup;
}










void handle_sigquit(int sig) {
    int sig_ = sig + 1;
    sigquit_sent = 1;
}

int main() {
    struct sigaction sa_sigquit = {0};
    sa_sigquit.sa_handler = handle_sigquit;
    sigemptyset(&sa_sigquit.sa_mask);
    sa_sigquit.sa_flags = 0;

    struct sigaction sa_sigint = {0};
    sa_sigint.sa_handler = handle_sigint;
    sigemptyset(&sa_sigint.sa_mask);
    sa_sigint.sa_flags = 0;

    sigset_t signals_to_block, oldmask, waitmask;
    sigemptyset(&signals_to_block);
    sigaddset(&signals_to_block, SIGINT);
    sigaddset(&signals_to_block, SIGQUIT);
    if (sigprocmask(SIG_BLOCK, &signals_to_block, &oldmask) == -1) {
        perror("sigprocmask");
        exit(1);
    }

    if (sigaction(SIGQUIT, &sa_sigquit, NULL) == -1) {
        perror("sigaction failed to set the action for SIGQUIT");
        exit(1);
    }

    if (sigaction(SIGINT, &sa_sigint, NULL) == -1) {
        perror("sigaction failed to set the action for SIGINT");
        exit(1);
    }

    waitmask = oldmask;
    sigdelset(&waitmask, SIGINT);
    sigdelset(&waitmask, SIGQUIT);

    while (!sigquit_sent) {
        sigsuspend(&waitmask);
    }

    printf("%d\n", (int)sigint_count);

    if (bell_error) {
        fprintf(stderr, "Write failed when handling SIGINT\n");
    }
    exit(0);
}