#include <signal.h>
#include <stdio.h>
#include <unistd.h>

static volatile sig_atomic_t count = 0;

static void handle_sigint(int sig) {
    if (signal(sig, handle_sigint) == SIG_ERR || write(STDOUT_FILENO, "\a", 1) < 0) {
        _exit(1);
    }
    count++;
}

static void handle_sigquit(int sig) {
    char buf[64];
    int len;
    (void)sig;
    len = snprintf(buf, sizeof(buf), "\nBeep count: %ld\n", (long)count);
    if (len < 0 || write(STDOUT_FILENO, buf, (size_t)len) < 0) {
        _exit(1);
    }
    _exit(0);
}

int main(void) {
    if (signal(SIGINT, handle_sigint) == SIG_ERR ||
        signal(SIGQUIT, handle_sigquit) == SIG_ERR) {
        perror("signal");
        return 1;
    }

    while (1) {
        pause();
    }
}
