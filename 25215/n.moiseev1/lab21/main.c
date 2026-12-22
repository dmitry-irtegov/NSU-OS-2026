#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <signal.h>
#include <stdatomic.h>
#include <stdio.h>
#include <unistd.h>

static atomic_uint count = 0;
static volatile sig_atomic_t stop = 0;

static void on_sigint(int sig) {
    (void)sig;

    int saved_errno = errno;

    if (write(STDOUT_FILENO, "\a", 1) == 1)
        ++count;

    errno = saved_errno;
}

static void on_sigquit(int sig) {
    (void)sig;
    stop = 1;
}

int main(void) {
    struct sigaction action = {0};
    sigset_t wait_mask;

    sigemptyset(&action.sa_mask);
    sigaddset(&action.sa_mask, SIGINT);
    sigaddset(&action.sa_mask, SIGQUIT);

    if (sigprocmask(SIG_BLOCK, &action.sa_mask, &wait_mask) == -1) {
        perror("sigprocmask");
        return 1;
    }

    action.sa_handler = on_sigint;

    if (sigaction(SIGINT, &action, NULL) == -1) {
        perror("sigaction SIGINT");
        return 1;
    }

    action.sa_handler = on_sigquit;

    if (sigaction(SIGQUIT, &action, NULL) == -1) {
        perror("sigaction SIGQUIT");
        return 1;
    }

    sigdelset(&wait_mask, SIGINT);
    sigdelset(&wait_mask, SIGQUIT);

    while (!stop) {
        if (sigsuspend(&wait_mask) == -1 && errno != EINTR) {
            perror("sigsuspend");
            return 1;
        }
    }

    printf("\nNumber of beeps: %u\n", count);
    return 0;
}