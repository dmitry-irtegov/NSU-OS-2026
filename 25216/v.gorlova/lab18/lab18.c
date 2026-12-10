#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <pwd.h>
#include <grp.h>
#include <time.h>
#include <libgen.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Необходимо ввести: %s <файл>\n", argv[0]);
        exit(1);
    }
    char typeFile, permissions[11];
    for (int i = 1; i < argc; i++) {
        struct stat st;
        if (stat(argv[i], &st) == -1) {
            perror(argv[i]);
            continue;
        }
        
        if (S_ISDIR(st.st_mode)) {
            typeFile = 'd';
        } else if (S_ISREG(st.st_mode)) {
            typeFile = '-';
        } else {
            typeFile = '?';
        }

        permissions[0] = typeFile;
        permissions[1] = (st.st_mode & S_IRUSR) ? 'r' : '-';
        permissions[2] = (st.st_mode & S_IWUSR) ? 'w' : '-';
        permissions[3] = (st.st_mode & S_IXUSR) ? 'x' : '-';
        permissions[4] = (st.st_mode & S_IRGRP) ? 'r' : '-';
        permissions[5] = (st.st_mode & S_IWGRP) ? 'w' : '-';
        permissions[6] = (st.st_mode & S_IXGRP) ? 'x' : '-';
        permissions[7] = (st.st_mode & S_IROTH) ? 'r' : '-';
        permissions[8] = (st.st_mode & S_IWOTH) ? 'w' : '-';
        permissions[9] = (st.st_mode & S_IXOTH) ? 'x' : '-';
        permissions[10] = '\0';

        struct passwd *st_pw = getpwuid(st.st_uid);
        struct group *st_gr = getgrgid(st.st_gid);
        const char *owner = st_pw ? st_pw->pw_name : "?";
        const char *group = st_gr ? st_gr->gr_name : "?";

        char sizeString[20];
        if (S_ISREG(st.st_mode)) {
            snprintf(sizeString, sizeof(sizeString), "%19lld", (long long)st.st_size);
        } else {
            snprintf(sizeString, sizeof(sizeString), "%19s", "");
        }

        char timeString[14];
        struct tm *st_tm = localtime(&st.st_mtime);
        strftime(timeString, sizeof(timeString), "%b %e %H:%M", st_tm);

        char *path = strdup(argv[i]);
        char *name = basename(path);

        printf("%s %-8s %-8s %s %s %s\n", permissions, owner, group, sizeString, timeString, name);

        free(path);
    }

    return 0;
}