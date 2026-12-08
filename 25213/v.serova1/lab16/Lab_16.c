#include <stdio.h>
#include <termios.h>
#include <unistd.h>

void set_origin(const struct termios *orig_term) {
    tcsetattr(STDIN_FILENO, TCSAFLUSH, orig_term);
}

int main(void) {
    struct termios orig_term, new_term;
    char c;

    if (!isatty(STDIN_FILENO)) {
        fprintf(stderr, "Error: Not a terminal\n");
        return 1;
    }

    if (tcgetattr(STDIN_FILENO, &orig_term) == -1) {
        perror("tcgetattr");
        return 1;
    }

    new_term = orig_term;
    new_term.c_cc[VMIN] = 1;
    new_term.c_cc[VTIME] = 0;
    new_term.c_lflag &= ~ICANON;

    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &new_term) == -1) {
        perror("tcsetattr");
        return 1;
    }

    printf("Everything okay? (y/n): ");
    fflush(stdout);

    ssize_t n = read(STDIN_FILENO, &c, 1);

    if (n == -1) {
        perror("read");
        set_origin(&orig_term);
        return 1;
    } 

    if (n == 0) {
        fprintf(stderr, "Unexpected EOF\n");
        set_origin(&orig_term);
        return 1;
    }
    
    if (c == 'y' || c == 'Y') {
        printf("\nGreat!\n");
    } else if (c == 'n' || c == 'N') {
        printf("\nSometimes it happens...\n");
    } else {
        printf("\nUnexpected answer\n");
    }

    set_origin(&orig_term);

    return 0;
}
