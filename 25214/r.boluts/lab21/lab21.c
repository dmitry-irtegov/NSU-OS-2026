#include <signal.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>
static volatile sig_atomic_t beep_counter = 0;
static void sigint_handler(int signo) {
    (void) signo;
    beep_counter++;
    if (write(STDOUT_FILENO, "\a", 1) == -1) {
        _exit(1);
    }
}
static size_t uint_to_string(sig_atomic_t value, char *buffer) {
    size_t length = 0;
    do {
        buffer[length] = '0' + value % 10;
        length++;
        value /= 10;
    } while (value > 0);
    for (size_t i = 0; i < length / 2; i++) {
        char tmp = buffer[i];
        buffer[i] = buffer[length - i - 1];
        buffer[length - i - 1] = tmp;
    }
    return length;
}
static void sigquit_handler(int signo) {
    (void) signo;
    char message[64];
    const char *prefix = "Number of beeps: ";
    size_t prefix_len = strlen(prefix);
    memcpy(message, prefix, prefix_len);
    size_t pos = prefix_len;
    pos += uint_to_string(beep_counter, message + pos);
    message[pos] = '\n';
    pos++;
    if (write(STDOUT_FILENO, message, pos) == -1) {
        _exit(EXIT_FAILURE);
    }
    _exit(EXIT_SUCCESS);
}
int main(void) {
    struct sigaction act;
    if (sigemptyset(&act.sa_mask) == -1) {
        perror("sigemptyset");
        exit(EXIT_FAILURE);
    }
    act.sa_flags = 0;
    act.sa_handler = sigint_handler;
    if (sigaction(SIGINT, &act, NULL) == -1) {
        perror("sigaction sigint");
        exit(EXIT_FAILURE);
    }
    act.sa_handler = sigquit_handler;
    if (sigaction(SIGQUIT, &act, NULL) == -1) {
        perror("sigaction sigquit");
        exit(EXIT_FAILURE);
    }
    while (1) {
        pause();
    }
}