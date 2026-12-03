#include <stdio.h>
#include <unistd.h>

extern char **environ;

int execvpe(const char *file, char *argv[], char *envp[]) {
    char **saved_environ = environ;
    environ = envp;
    execvp(file, argv);
    environ = saved_environ;
    return -1;
}

int main() {
    char *argv[] = {"printenv", NULL};
    char *envp[] = {"PATH=/usr/bin:/bin", "MY_VAR=hello", NULL};

    if (execvpe("printenv", argv, envp) == -1) {
        perror("execvpe");
        return 1;
    }

    return 0;
}