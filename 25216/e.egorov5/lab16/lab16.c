#define _POSIX_C_SOURCE 200809L

#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <termios.h>
#include <unistd.h>

static struct termios orig_termios;
static volatile sig_atomic_t tty_modified = 0;

static void restore_terminal(void) {
    if (tty_modified) {
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);
        tty_modified = 0;
    }
}

static void handle_signal(int sig) {
    restore_terminal();

    struct sigaction sa;
    sa.sa_handler = SIG_DFL;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(sig, &sa, NULL);

    raise(sig);
}

static void setup_signals(void) {
    struct sigaction sa;
    sa.sa_handler = handle_signal;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;

    int sigs[] = {SIGINT, SIGTERM, SIGHUP, SIGQUIT};
    size_t count = sizeof(sigs) / sizeof(sigs[0]);
    for (size_t i = 0; i < count; i++) {
        sigaction(sigs[i], &sa, NULL);
    }
}

int main(void) {
    if (!isatty(STDIN_FILENO)) {
        fprintf(stderr, "Стандартный ввод не является терминалом\n");
        return 1;
    }

    if (tcgetattr(STDIN_FILENO, &orig_termios) == -1) {
        perror("tcgetattr");
        return 1;
    }

    setup_signals();

    struct termios raw = orig_termios;
    raw.c_lflag &= (tcflag_t)~(ICANON | ECHO);
    raw.c_cc[VMIN] = 1;
    raw.c_cc[VTIME] = 0;

    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) == -1) {
        perror("tcsetattr");
        return 1;
    }
    tty_modified = 1;

    printf("Продолжить? [y/n]: ");
    fflush(stdout);

    unsigned char ch = 0;
    ssize_t nread;
    do {
        nread = read(STDIN_FILENO, &ch, 1);
    } while (nread == -1 && errno == EINTR);

    restore_terminal();

    if (nread <= 0) {
        if (nread == -1) {
            perror("read");
        }
        printf("\n");
        return 1;
    }

    printf("%c\n", (char)ch);
    return 0;
}