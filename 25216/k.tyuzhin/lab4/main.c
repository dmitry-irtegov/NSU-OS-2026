#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXLINE 128

struct node {
    char        *str;
    struct node *next;
};

static struct node *new_node(char *s) {
    struct node *n;

    n = (struct node *) malloc(sizeof(struct node));
    if (n == NULL)
        return NULL;

    n->str = s;
    n->next = NULL;
    return n;
}

static void free_list(struct node *head) {
    struct node *tmp;

    while (head != NULL) {
        tmp = head->next;
        free(head->str);
        free(head);
        head = tmp;
    }
}

int main() {
    char         buf[MAXLINE];
    char        *str;
    char        *tmp;
    struct node *head = NULL;
    struct node *tail = NULL;
    struct node *n;
    size_t       len;
    size_t       part_len;

    while (fgets(buf, sizeof(buf), stdin) != NULL) {
        if (buf[0] == '.')
            break;

        str = NULL;
        len = 0;

        do {
            part_len = strlen(buf);

            tmp = realloc(str, len + part_len + 1);
            if (tmp == NULL) {
                perror("realloc");
                free(str);
                free_list(head);
                return 1;
            }

            str = tmp;
            memcpy(str + len, buf, part_len + 1);
            len += part_len;

            if (len > 0 && str[len - 1] == '\n')
                break;

        } while (fgets(buf, sizeof(buf), stdin) != NULL);

        if (ferror(stdin)) {
            free(str);
            break;
        }

        n = new_node(str);
        if (n == NULL) {
            perror("malloc");
            free(str);
            free_list(head);
            return 1;
        }

        if (head == NULL)
            head = n;
        else
            tail->next = n;
        tail = n;
    }

    if (ferror(stdin)) {
        perror("fgets");
        free_list(head);
        return 1;
    }

    for (n = head; n != NULL; n = n->next)
        fputs(n->str, stdout);

    free_list(head);
    return 0;
}