#include <stdio.h>
#include <termios.h>
#include <unistd.h>

int main(void) {
    
	struct termios old_t;
	struct termios new_t;
	int ch;
	
	if(tcgetattr(STDIN_FILENO, &old_t) != 0){
        perror("tcgetattr");
        return 1;
    }
	
	new_t = old_t;
	new_t.c_lflag &= ~(tcflag_t)(ICANON | ECHO);
	new_t.c_cc[VMIN] = 1;
	new_t.c_cc[VTIME] = 0;
	
	if(tcsetattr(STDIN_FILENO, TCSANOW, &new_t) != 0){
	    perror("tcsetattr");
        return 1;
	}
	
	printf("Press any key: ");
    fflush(stdout);
	
	ch = getchar();
    if(tcsetattr(STDIN_FILENO, TCSANOW, &old_t) != 0){
        perror("tcsetattr");
        return 1;
    }
	
	if(ch == EOF){
	    fprintf(stderr, "unexpected end of input\n");
        return 1;
	}
	
	 printf("\nYou pressed: %c\n", ch);
	 
	 return 0;
}

