#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Enter file name\n");
        return 1;
    }

    FILE *file = fopen(argv[1], "r");

    if (file == NULL) {
        perror("fopen");
        return 1;
    }

    FILE *pipe = popen("wc -l", "w");
    if (pipe == NULL) {
        perror("popen");
        fclose(file);
        return 1;
    }
    
    char buffer[BUFSIZ];
    size_t n;
    int empty = 1;

    while ((n = fread(buffer, 1, BUFSIZ, file)) > 0) {
        for (size_t i = 0; i < n; i++) {
            if (buffer[i] == '\n') {
                if (empty) {
                    fputc('\n', pipe);
                }   

                empty = 1;
            } else {
                empty = 0;
            }
        }
    }

    fclose(file);
    pclose(pipe);

    return 0;
}

