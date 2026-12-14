#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#define MAX_MSG_SIZE 50
int main() {
    static char text[] = "This is another task!";
    FILE* fpout = popen("tr \'[:lower:]\' \'[:upper:]\'", "w");
    if (fpout == NULL) {
        perror("popen tr");
        exit(1);
    }
    int exit_code = 0;
    if (fprintf(fpout, "%s", text) < 0) {
        perror("fprintf");
        if (exit_code == 0) {
            exit_code = 2;
        }
    }
    int status_out = pclose(fpout);
    if (status_out == -1) {
        perror("pclose tr");
        if (exit_code == 0) {
            exit_code = 3;
        }
    } else if (!WIFEXITED(status_out) || WEXITSTATUS(status_out) != 0) {
        fprintf(stderr, "tr error\n");
        if (exit_code == 0) {
            exit_code = 4;
        }
    }
    return exit_code;
}