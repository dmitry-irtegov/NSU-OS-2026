#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>



int main(int argc, char *argv[]) {

    if (argc > 1 && strcmp(argv[1], "-c") == 0) {

        char buf[BUFSIZ];

        while (fgets(buf, sizeof(buf), stdin) != NULL) {
            int i = 0;
            while (buf[i] != '\0') {
                buf[i] = toupper((unsigned char)buf[i]);
                i++;
            }

            if (fputs(buf, stdout) == EOF) {
                perror("fputs");
                return 1;
            }
        }

        if (ferror(stdin)) {
            perror("fgets");
            return 1;
        }

        return 0;
    }

    size_t len = strlen(argv[0]) + 6;
    char* buf = malloc(len);
    if (!buf) {
        perror("malloc");
        return 1;
    }
    
    snprintf(buf, len, "'%s' -c", argv[0]);

    FILE* pipe = popen(buf, "w");
    free(buf);
    if (pipe == NULL) {
        perror("popen");
        return 1;
    }

    if (fprintf(pipe, "Message with DIFFERENT ReGiStErS\n") < 0) {
        perror("fprintf");
        pclose(pipe);
        return 1;
    }

    int status = pclose(pipe);
    if (status == -1) {
        perror("pclose");
        return 1;
    }   

    return 0;
}