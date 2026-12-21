#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <dirent.h>
#include <fnmatch.h>
#include <errno.h>


int main() {
    printf("Enter file name pattern:\n");

    char* pattern = NULL;
    size_t cap = 0;
    ssize_t len = getline(&pattern, &cap, stdin);

    if (len == -1) {
        if (errno != 0) {
            perror("getline");
        } else {
            fprintf(stderr, "Unexpected end of input\n");
        }
        free(pattern);
        return 1;
    }

    if (len > 0 && pattern[len - 1] == '\n') {
        pattern[len - 1] = '\0';
    }

    if (strchr(pattern, '/') != NULL) {
        fprintf(stderr, "Invalid pattern: '/' is not allowed.\n");
        free(pattern);
        return 1;
    }

    


    DIR* dir = opendir(".");
    if (!dir) {
        perror("opendir");
        free(pattern);
        return 1;
    }

    struct dirent* curfile;
    int cnt = 0;
    errno = 0;
    while((curfile = readdir(dir)) != NULL) {
        if (fnmatch(pattern, curfile->d_name, 0) == 0) {
            printf("%s\n", curfile->d_name);
            cnt++;
        }
    }

    if (errno != 0) {
        perror("readdir");
        closedir(dir);
        free(pattern);
        return 1;
    }

    closedir(dir);

    if (cnt == 0) {
        printf("%s\n", pattern);
    }
    
    free(pattern);
    return 0;
}