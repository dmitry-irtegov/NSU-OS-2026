#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

static volatile sig_atomic_t beep_count = 0;
static volatile sig_atomic_t quit_requested = 0;

static void handle_sigint(int sig) {
    (void)sig;
    beep_count++;
    ssize_t res = write(STDOUT_FILENO, "\a", 1);
    (void)res;
}

static void handle_sigquit(int sig) {
    (void)sig;
    quit_requested = 1;
}

int main(void) {
    struct sigaction sa_int;
    struct sigaction sa_quit;

    sa_int.sa_handler = handle_sigint;
    sigemptyset(&sa_int.sa_mask);
    sa_int.sa_flags = 0;

    if (sigaction(SIGINT, &sa_int, NULL) == -1) {
        perror("sigaction SIGINT");
        return EXIT_FAILURE;
    }

    sa_quit.sa_handler = handle_sigquit;
    sigemptyset(&sa_quit.sa_mask);
    sa_quit.sa_flags = 0;

    if (sigaction(SIGQUIT, &sa_quit, NULL) == -1) {
        perror("sigaction SIGQUIT");
        return EXIT_FAILURE;
    }

    while (!quit_requested) {
        pause();
    }

    printf("\nЗвуковой сигнал прозвучал %d раз(а).\n", (int)beep_count);
    return EXIT_SUCCESS;
}