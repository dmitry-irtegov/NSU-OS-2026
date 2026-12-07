cat > lab-25.c << 'EOF'
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <ctype.h>


int main() {
    int fd[2];

    if (pipe(fd) == -1) {
        perror("pipe");
        return 1;
    }

    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        close(fd[1]);

        FILE *in = fdopen(fd[0], "r");

        if (in == NULL) {
            perror("fdopen");
            exit(1);
        }

        int ch;

        while ((ch = fgetc(in)) != EOF) {
            putchar((unsigned int)toupper((unsigned char)ch));
        }

        fclose(in);
        exit(0);
    }

    close(fd[0]);

    FILE *out = fdopen(fd[1], "w");

    if (out == NULL) {
        perror("fdopen");
        return 1;
    }

    fprintf(out, "Hello, World! This is a pipe.\n");
    fprintf(out, "lowercase and UPPERCASE letters.\n");

    fclose(out);

    waitpid(pid, NULL, 0);

    return 0;
}
EOF