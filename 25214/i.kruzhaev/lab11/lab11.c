#include <stdio.h>
#include <unistd.h>

extern char** environ;

int execvpe(char* file, char* argv[], char* envp[]) {
    char** old_environ = environ;
    environ = envp;
    
    execvp(file, argv);

    environ = old_environ;
    return -1;
}

int main() {
    char* args[] = {"env", NULL};
    char* env[] = {"TZ=Europe/London", "editor=vi", NULL};

    if (execvpe("env", args, env) == -1) {
        perror("execvpe failed");
        return -1;
    }
    return 0;
}