#include <grp.h>
#include <libgen.h>
#include <pwd.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <time.h>

void print_perms(mode_t mode) {
    char perms[10];

    // user
    perms[0] = (mode & S_IRUSR) ? 'r' : '-';
    perms[1] = (mode & S_IWUSR) ? 'w' : '-';
    perms[2] = (mode & S_IXUSR) ? 'x' : '-';

    // group
    perms[3] = (mode & S_IRGRP) ? 'r' : '-';
    perms[4] = (mode & S_IWGRP) ? 'w' : '-';
    perms[5] = (mode & S_IXGRP) ? 'x' : '-';

    // other
    perms[6] = (mode & S_IROTH) ? 'r' : '-';
    perms[7] = (mode & S_IWOTH) ? 'w' : '-';
    perms[8] = (mode & S_IXOTH) ? 'x' : '-';

    perms[9] = '\0';

    printf("%s", perms);
}

int main(int argc, char** argv) {
    if (argc < 2) {
        fprintf(stderr, "No args\n");
        exit(EXIT_FAILURE);
    }

    for (int i = 1; i < argc; i++) {

        char* file = argv[i];
        struct stat st;

        if (lstat(file, &st) == -1) {
            perror(file);
            exit(EXIT_FAILURE);
        }

        // file type
        if (S_ISDIR(st.st_mode)) {
            printf("d");
        } else if (S_ISREG(st.st_mode)) {
            printf("-");
        } else {
            printf("?");
        }

        // permissions
        print_perms(st.st_mode);

        // links
        printf(" %3lu ", (unsigned long)st.st_nlink);

        // owner
        struct passwd* pwd = getpwuid(st.st_uid);
        if (!pwd)
            printf("%-12u", (unsigned int)st.st_uid);
        else
            printf("%-12s", pwd->pw_name);

        // group
        struct group* group = getgrgid(st.st_gid);
        if (!group)
            printf(" %-12u", (unsigned int)st.st_gid);
        else
            printf(" %-12s", group->gr_name);

        // size
        if (S_ISREG(st.st_mode))
            printf(" %7lld ", (long long)st.st_size);
        else
            printf(" %7s ", "");

        // time
        char m_date[64];
        struct tm* time = localtime(&st.st_mtime);
        if (!time) {
            snprintf(m_date, sizeof(m_date), "?");
        } else {
            strftime(m_date, sizeof(m_date), "%b %d %H:%M", time);
        }

        printf("%s %s\n", m_date, basename(file));
    }

    return 0;
}
