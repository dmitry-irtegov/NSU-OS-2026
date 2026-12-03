#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

extern char **environ;

int execvpe(const char *file, char *const argv[], char *envp[]) {
    char **old_environ = environ;
    environ = envp;
    int result = execvp(file, argv);

    environ = old_environ;
    return result;
}

int main(void) {
    char *args[] = {
        "env",
        NULL
    };

    char *env[] = {
        "PATH=/usr/bin:/bin",
        "HELLO=world",
        NULL
    };

    execvpe("env", args, env);
    perror("execvpe");
    return EXIT_FAILURE;
}
