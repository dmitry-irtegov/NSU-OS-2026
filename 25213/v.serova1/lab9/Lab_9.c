#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char* argv[]) {
    const char* path;
    if (argc < 2) {
        fprintf(stderr, "Error: no file argument given\n");
        return 1;
    } else path = argv[1];

    pid_t pid = fork();

    if (pid == -1) {
        perror("fork");
        return 1;
    } else if (pid == 0) {
        execlp("cat", "cat", path, (char*) NULL);
        perror("execlp");
        return 1;
    } else if (pid > 0) {
        printf("Parent process\n");
        if (wait(NULL) == -1) {
            perror("wait");
            return 1;
        }         
        printf("Parent process after wait\n");
    }
    return 0;
}
