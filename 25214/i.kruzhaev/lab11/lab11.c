#include <stdio.h>
#include <unistd.h>

extern char** environ;

int execvpe(const char* file, char* argv[], char* envp[]) {
    char** old_environ = environ;
    environ = envp;
    
    execvp(file, argv);

    environ = old_environ;
    return -1;
}

int main() {
    char* args[] = {"./prog", NULL};
    char* env[] = {"TZ=Europe/London", "editor=vi", NULL};

    execvpe("./prog", args, env);
    
    perror("execvpe failed");
    return -1;
}