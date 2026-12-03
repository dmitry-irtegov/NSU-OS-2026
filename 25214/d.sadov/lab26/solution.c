#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <signal.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "usage: %s <string>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *fp = popen("./upper_worker", "w");
    if (!fp) {
        perror("popen failed");
        return EXIT_FAILURE;
    }

    if (signal(SIGPIPE, SIG_IGN) == SIG_ERR) {
        perror("signal failed");
        pclose(fp);
        return EXIT_FAILURE;
    }

    if (fputs(argv[1], fp) == EOF || fputc('\n', fp) == EOF || fflush(fp) == EOF) {
        perror("write to pipe error");
        pclose(fp);
        return EXIT_FAILURE;
    }
    
    int status = pclose(fp);
    if (status == -1) {
        perror("pclose failed");
        return EXIT_FAILURE;
    }

    if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) {
        fprintf(stderr, "child process failed\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
