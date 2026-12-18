#include <stdio.h>
#include <string.h>

#define BUF_SIZE 30

int main() {
    FILE *pipe_fp = popen("./upper", "w");
    if (pipe_fp == NULL) {
        perror("popen");
        return 1;
    }

    char sent_text[BUF_SIZE];
    while (fgets(sent_text, BUF_SIZE, stdin) != NULL) {
        size_t len = strlen(sent_text);
        if (fwrite(sent_text, 1, len, pipe_fp) < len) {
            perror("fwrite");
            pclose(pipe_fp);
            return 1;
        }

        if (fflush(pipe_fp) == EOF) {
            perror("fflush");
            pclose(pipe_fp);
            return 1;
        }
    }

    if (ferror(stdin)) {
        perror("fgets");
        pclose(pipe_fp);
        return 1;
    }

    if (pclose(pipe_fp) == -1) {
        perror("pclose");
        return 1;
    }

    return 0;
}
