#include <string.h>
#include <stdio.h>
#include <dirent.h>
#include <fnmatch.h>
#include <sys/stat.h>
#include <errno.h>
#include <stdlib.h>

void fsearch(int* cnt, const char* pat, const char* curpath) {

    const char* dir_to_open = (curpath[0] != '\0') ? curpath : ".";
    DIR* dir = opendir(dir_to_open);
    if (dir == NULL) {
        perror(dir_to_open);
        return;
    }

    struct dirent* curfile;
    errno = 0;
    while((curfile = readdir(dir)) != NULL) {

        if (strcmp(curfile->d_name, ".") == 0 || strcmp(curfile->d_name, "..") == 0) {
            continue;
        }

        size_t next_len = strlen(curpath) + strlen(curfile->d_name) + 2;
        char *ncurpath = malloc(next_len);
        if (!ncurpath) {
            perror("malloc");
            break;
        }

        if (curpath[0] != '\0') {
            snprintf(ncurpath, next_len, "%s/%s", curpath, curfile->d_name);
        } else {
            snprintf(ncurpath, next_len, "%s", curfile->d_name);
        }

        if (fnmatch(pat, ncurpath, FNM_PATHNAME) == 0) {
            printf("%s\n", ncurpath);
            (*cnt)++;
        }

        struct stat st;
        if (lstat(ncurpath, &st) == 0 && S_ISDIR(st.st_mode)) {
            fsearch(cnt, pat, ncurpath);
        }

        free(ncurpath);
        errno = 0;
    }

    if (errno != 0) {
        perror(dir_to_open);
    }

    closedir(dir);

    return;
}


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

    int cnt = 0;
    fsearch(&cnt, pattern, "");

    if (cnt == 0) {
        printf("%s\n", pattern);
    }

    free(pattern);
    
    return 0;
}