#include <stdio.h>
#include <string.h>
#include <glob.h>
#include <errno.h>


int errfunc(const char *path, int error) {
    if (error != ENOTDIR) {
        fprintf(stderr, "%s: %s\n", path, strerror(error));
    }
    return 0;
}


int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s pattern\n", argv[0]);
        return 1;
    }

    char *pattern = argv[1];
    size_t length = strlen(pattern);

    char glob_pattern[length * 2 + 1];
    size_t pos = 0;

    for (size_t i = 0; i < length; i++) {
        if (pattern[i] == '[' || pattern[i] == ']' || pattern[i] == '\\') {
            glob_pattern[pos++] = '\\';
        }
        glob_pattern[pos++] = pattern[i];
    }

    glob_pattern[pos] = '\0';

    glob_t results = {0};
    int status = glob(glob_pattern, 0, errfunc, &results);

    if (status == GLOB_NOMATCH) {
        printf("%s\n", pattern);
        globfree(&results);
        return 0;
    }

    if (status != 0) {
        fprintf(stderr, "glob() failed with code %d\n", status);
        globfree(&results);
        return 1;
    }

    for (size_t i = 0; i < results.gl_pathc; i++) {
        printf("%s\n", results.gl_pathv[i]);
    }

    globfree(&results);

    return 0;
}

