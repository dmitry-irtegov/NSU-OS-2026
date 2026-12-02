#include <stdio.h>
#include <time.h>

int main(void) {
    time_t now;
    time_t pst;
    struct tm *sp;

    if (time(&now) == (time_t)-1) {
        perror("time");
        return 1;
    }

    // PST = UTC - 8 часов
    pst = now - 8 * 60 * 60;

    sp = gmtime(&pst);
    if (sp == NULL) {
        fprintf(stderr, "Ошибка преобразования времени.\n");
        return 1;
    }

    printf("%s", asctime(sp));

    printf("%d/%d/%04d %d:%02d PST\n",
        sp->tm_mon + 1,
        sp->tm_mday,
        sp->tm_year + 1900,
        sp->tm_hour,
        sp->tm_min);

    // Не уверен какой из двух вариантов вывода лучше
    return 0;
}
