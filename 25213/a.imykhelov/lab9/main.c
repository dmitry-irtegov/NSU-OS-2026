#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main()
{
    printf("Parent process started\n");
    fflush(stdout);
    
    pid_t pid;
    
    pid = fork();
    
    if (pid < 0) {
        perror("fork");
        return 1;
    }
    else if (pid == 0) {
        execl("/bin/cat", "cat", "long_file.txt", NULL);
        
        perror("execlp");
        return 1;
    }
    else {
        if (waitpid(pid, NULL, 0) == -1) {
            perror("waitpid");
            return 1;
        }
        
        printf("Child process finished\n");
        fflush(stdout);
    }
    
    return 0;
}

