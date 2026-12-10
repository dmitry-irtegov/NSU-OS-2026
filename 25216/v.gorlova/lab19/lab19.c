#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>

static int compare(const char *pattern, const char *name) {
    if (*pattern == '\0') {
        return *name == '\0';
    }
    if (*pattern == '*') {
        const char *new_pattern = pattern + 1, *new_name = name - 1;
        do {
            new_name++;
            if (compare(new_pattern, new_name)) {
                return 1;
            }
        } while (*new_name != '\0');
        return 0;
    }
    if (*pattern == '?') {
        if (*name == '\0') {
            return 0;
        }
        return compare(pattern + 1, name + 1);
    }
    if (*pattern == *name) {
        return compare(pattern + 1, name + 1);
    }
    return 0;
}

int main() {
    size_t capasity = 64, length = 0;
    char *pattern = malloc(capasity * sizeof(char));
    if (pattern == NULL) { 
        perror("malloc"); 
        return 1; 
    }
    DIR *directory;
    struct dirent *entry;
    int flag_found = 0, c;

    printf("Введите шаблон имени файла: ");
    fflush(stdout);
    
    c = getchar();
    while (c != EOF && c != '\n') {
        if (length + 1 >= capasity) {
            capasity *= 2;
            char *tmp = realloc(pattern, capasity * sizeof(char));
            if (tmp == NULL) { 
                perror("realloc"); 
                free(pattern); 
                return 1; 
            }
            pattern = tmp;
        }
        pattern[length] = (char)c;
        length++;
        c = getchar();
    }
    pattern[length] = '\0';

    if (strchr(pattern, '/') != NULL) {
        fprintf(stderr, "Шаблон не должен содержать '/'\n");
        free(pattern);
        return 1;
    }

    directory = opendir(".");
    if (directory == NULL) {
        perror("opendir");
        free(pattern);
        return 1;
    }
    entry = readdir(directory);
    while (entry != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            entry = readdir(directory);
            continue;
        }

        if (compare(pattern, entry->d_name)) {
            printf("%s\n", entry->d_name);
            flag_found = 1;
        }

        entry = readdir(directory);
    }

    closedir(directory);
    if (!flag_found){
        printf("Шаблон: %s\n", pattern);
    }
    free(pattern);
    return 0;
}