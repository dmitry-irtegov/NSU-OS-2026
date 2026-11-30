#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <errno.h>

#define _POSIX_C_SOURCE 200809L

int match_pattern(const char *pattern, const char *name)
{
    const char *star = NULL;
    const char *retry = NULL;

    while (*name != '\0') {
        if (*pattern == '?' || *pattern == *name) {
            pattern++;
            name++;
        }
        else if (*pattern == '*') {
            star = pattern;
            pattern++;
            retry = name;
        }
        else if (star != NULL) {
            pattern = star + 1;
            name = ++retry;
        }
        else {
            return 0;
        }
    }

    while (*pattern == '*') {
        pattern++;
    }

    return *pattern == '\0';
}

int main(void)
{
    char *pattern = NULL;
    size_t size = 0;

    printf("Enter the file name pattern: ");

    if (getline(&pattern, &size, stdin) == -1) {
        printf("Error reading pattern.\n");
        free(pattern);
        return 1;
    }

    pattern[strcspn(pattern, "\r\n")] = '\0';

    if (strchr(pattern, '/') != NULL) {
        printf("Error: character '/' is not allowed in the pattern.\n");
        free(pattern);
        return 1;
    }

    DIR *dir = opendir(".");

    if (dir == NULL) {
        perror("Error opening directory");
        free(pattern);
        return 1;
    }

    struct dirent *entry;
    int found = 0;

    errno = 0;

    while ((entry = readdir(dir)) != NULL) {

        if (strcmp(entry->d_name, ".") == 0 ||
            strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        if (match_pattern(pattern, entry->d_name)) {
            printf("%s\n", entry->d_name);
            found = 1;
        }
    }

    if (errno != 0) {
        perror("Error reading directory");
    }

    if (!found) {
        printf("No files match the pattern '%s'\n", pattern);
    }

    closedir(dir);
    free(pattern);

    return 0;
}