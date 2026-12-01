#include <stdio.h>
#include <unistd.h>
#include <termios.h>

int main() {
    struct termios tty, savetty;
    char answer;

    if (!isatty(STDIN_FILENO)) {
        perror("isatty");
    	return 1;
    }	   

    if (tcgetattr(STDIN_FILENO, &tty) == -1) {
        perror("tcgetattr");
        return 1;
    }

    savetty = tty;

    tty.c_lflag &= ~(tcflag_t)(ICANON|ECHO);
    tty.c_cc[VMIN] = 1;
    tty.c_cc[VTIME] = 0;

    if (tcsetattr(STDIN_FILENO, TCSANOW, &tty) == -1) {
        perror("tcsetattr");
        return 1;
    }

    printf("Question(y/n): ");
    fflush(stdout);

    ssize_t n = read(STDIN_FILENO, &answer, 1);
    
    if (n <= 0) {
        if (n < 0) {
 	    perror("read");
	}
        else {
	    fprintf(stderr, "EOF\n");
	}
    	return 1;
    }

    printf("Your answer - %c\n", answer);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &savetty);

    return 0;
}
