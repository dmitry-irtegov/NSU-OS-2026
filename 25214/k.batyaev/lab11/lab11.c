#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

extern char **environ;

int execvpe(const char *file, char *const argv[], char *envp[]) {
    char **environ_copy;

    environ_copy = environ;
    environ = (char **)envp;
    execvp(file, argv);
    environ = environ_copy;

    return -1;
}

int main(void) {
    char *const argv[] = {"env", NULL};
    char *new_env[] = {
        "CUSTOM_VAR=hello_world_execvpe",
        "PATH=/usr/bin:/bin",
        NULL
    };

    if (execvpe(argv[0], argv, new_env) == -1) {
        perror("execvpe");
    }

    return EXIT_FAILURE;
}
