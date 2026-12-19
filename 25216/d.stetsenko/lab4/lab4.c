#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUF_SIZE 1024

struct Node {
    char *str;
    struct Node *next;
};

int main(void)
{
    char buf[BUF_SIZE];
    struct Node *head = NULL;
    struct Node *tail = NULL;
    struct Node *p;

    printf("Enter lines. A line starting with '.' ends input.\n");

    while (1) {
        if (fgets(buf, BUF_SIZE, stdin) == NULL) {
            break;
        }
        if (buf[0] == '.') {
            break;
        }

        size_t len = strlen(buf);
        char *copy = malloc(len + 1);
        if (copy == NULL) {
            perror("malloc");
            while (head != NULL) {
                p = head->next;
                free(head->str);
                free(head);
                head = p;
            }
            return 1;
        }
        strcpy(copy, buf);

        struct Node *node = malloc(sizeof(struct Node));
        if (node == NULL) {
            perror("malloc");
            free(copy);
            while (head != NULL) {
                p = head->next;
                free(head->str);
                free(head);
                head = p;
            }
            return 1;
        }
        node->str = copy;
        node->next = NULL;

        if (head == NULL) {
            head = node;
            tail = node;
        } else {
            tail->next = node;
            tail = node;
        }
    }

    printf("\nLines in the list:\n");
    for (p = head; p != NULL; p = p->next) {
        printf("%s", p->str);
    }

    p = head;
    while (p != NULL) {
        struct Node *next = p->next;
        free(p->str);
        free(p);
        p = next;
    }

    return 0;
}