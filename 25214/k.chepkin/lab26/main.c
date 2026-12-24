#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <ctype.h>

#define N 13



int main(int argc, char* argv[]) {
    if (argc == 2 && strcmp(argv[1], "--reader") == 0) {
        FILE* pipe = popen("./prog --writer", "r");
        if (pipe == NULL) {
            perror("popen failed");
            exit(1);
        }
        int ret = 1;
        while (1) {
            ret = fgetc(pipe);
            if (ferror(pipe) > 0) {
                perror("pipe stream");
                exit(1);
            }
            if (ret == EOF) {
                fprintf(stderr, "program only expects null-terminated strings.\n");
                exit(1);
            }
            if (ret == 0) {
                break;
            }
            ret = fputc(toupper(ret), stdout);
            if (ret == EOF) {
                perror("fputc failed");
                exit(1);
            }
        }
        ret = pclose(pipe);
        if (ret == -1) {
            perror("pclose failed");
            exit(1);
        }
    }
    else if (argc == 2 && strcmp(argv[1], "--writer") == 0) {
        unsigned char string[N] = "Hello world!";
        size_t i = 0;
        for (size_t i = 0; i < N; i++) {
            if (fputc((int)string[i], stdout) == EOF) {
                perror("fputc failed");
                exit(1);
            }
        }
        if (fflush(stdout) == EOF) {
            perror("fflush failed");
            exit(1);
        }
    }
    else {
        fprintf(stderr, "Wrong options.");
        exit(1);
    }
    exit(0);
}