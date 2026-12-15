#define _POSIX_C_SOURCE 200112L
#include <signal.h>
#include <stdio.h>
#include <unistd.h>

static volatile sig_atomic_t count = 0;
static volatile sig_atomic_t stop = 0;

void on_sigint(int sig)
{
    (void)sig;
    if (write(STDOUT_FILENO, "\a", 1) == 1)
        ++count;
}

void on_sigquit(int sig)
{
    (void)sig;
    stop = 1;
}

int main(void)
{
    struct sigaction action = {0};

    sigemptyset(&action.sa_mask);
    action.sa_handler = on_sigint;
    if (sigaction(SIGINT, &action, NULL) == -1) {
        perror("sigaction");
        return 1;
    }

    action.sa_handler = on_sigquit;
    if (sigaction(SIGQUIT, &action, NULL) == -1) {
        perror("sigaction");
        return 1;
    }

    while (!stop) {}

    printf("\nЗвуковой сигнал прозвучал %d раз(а).\n", (int)count);
    return 0;
}
