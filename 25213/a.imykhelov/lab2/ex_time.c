#include <sys/types.h>
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

extern char* tzname[];

int main(void)
{
    time_t now;
    struct tm* sp;

    if (putenv("TZ=PST8PDT") != 0) {
        fprintf(stderr, "putenv failed: %s\n", strerror(errno));
        return 1;
    }
    tzset();

    if (time(&now) == (time_t)-1) {
        perror("time");
        return 1;
    }

    printf("%s", ctime(&now));

    sp = localtime(&now);
    if (sp == NULL) {
        perror("localtime");
        return 1;
    }

    printf("%d/%d/%02d %d:%02d %s\n",
        sp->tm_mon + 1, sp->tm_mday,
        sp->tm_year + 1900, sp->tm_hour,
        sp->tm_min, tzname[sp->tm_isdst]);

    tzset();

    printf("%s", ctime(&now));

    sp = localtime(&now);
    if (sp == NULL) {
        perror("localtime");
        return 1;
    }

    printf("%d/%d/%02d %d:%02d %s\n",
        sp->tm_mon + 1, sp->tm_mday,
        sp->tm_year + 1900, sp->tm_hour,
        sp->tm_min, tzname[sp->tm_isdst]);

    return 0;
}

