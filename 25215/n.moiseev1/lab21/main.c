#define _POSIX_C_SOURCE 200809L

#include <signal.h>
#include <stdio.h>
#include <unistd.h>

int main(void) {
    sigset_t set;
    unsigned int count = 0;

    sigemptyset(&set);
    sigaddset(&set, SIGINT);
    sigaddset(&set, SIGQUIT);

    if (sigprocmask(SIG_BLOCK, &set, NULL) == -1) {
        perror("sigprocmask");
        return 1;
    }

    while (1) {
        int sig = sigwaitinfo(&set, NULL);

        if (sig == -1) {
            perror("sigwaitinfo");
            return 1;
        }

        if (sig == SIGQUIT) {
            break;
        }

        if (write(STDOUT_FILENO, "\a", 1) == -1) {
            perror("write");
            return 1;
        }

        count++;
    }

    printf("\nNumber of beeps: %u\n", count);
    return 0;
}