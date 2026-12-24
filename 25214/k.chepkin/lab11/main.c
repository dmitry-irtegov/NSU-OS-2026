#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

extern char** environ;

int execvpe(const char* path, char* argv[], char *envp[]) {
    char** swap = environ;
    environ = (char**)envp;
    int ret = execvp(path, argv);
    environ = swap;
    return ret;
}



int main() {
    char* argv[] = {"env", NULL};
    char* envp[] = {"HELLO=WORLD", NULL};

    int ret = execvpe("env", argv, envp);
    if (ret == -1) {
        perror("execvp failed");
    }
    exit(1);
}