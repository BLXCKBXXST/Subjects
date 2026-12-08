#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

int main(void)
{
    struct Node *head;
    struct Node *tail;
    struct Node *p;

    // Пункт 1
    head = malloc(sizeof(struct Node));
    head->data = 1;
    head->next = NULL;
    tail = head;

    for (int i = 2; i <= 10; i++) {
        p = malloc(sizeof(struct Node));
        p->data = i;
        p->next = NULL;

        tail->next = p;

        tail = p;
    }

    p = head;
    while (p != NULL) {
        printf("%d ", p->data);
        p = p->next;
    }
    printf("\n");

    // Пункт 2
    struct Node *tretiy = head;
    for (int i = 1; i < 3; i++)
        tretiy = tretiy->next;

    struct Node *shestoy = tretiy;
    for (int i = 3; i < 6; i++)
        shestoy = shestoy->next;

    struct Node *chetvertiy = tretiy->next;
    struct Node *sedmoy = shestoy->next;
    struct Node *posle_chetvertogo = chetvertiy->next;

    chetvertiy->next = sedmoy->next;
    shestoy->next = chetvertiy;
    sedmoy->next = posle_chetvertogo;
    tretiy->next = sedmoy;

    p = head;
    while (p != NULL) {
        printf("%d ", p->data);
        p = p->next;
    }
    printf("\n");

    // Пункт 3
    p = head;
    head = head->next;
    free(p);

    p = head;
    while (p != NULL) {
        printf("%d ", p->data);
        p = p->next;
    }
    printf("\n");

    // free memory
    while (head != NULL) {
        p = head;
        head = head->next;
        free(p);
    }

    return 0;
}
