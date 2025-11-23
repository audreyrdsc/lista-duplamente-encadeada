#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int valor;
    struct Node *next;
    struct Node *prev;
} Node;

int removerPosicao(Node **lista, int pos, int *removido) {
    if (*lista == NULL || pos < 1) return 0;

    Node *p = *lista;
    for (int i = 1; i < pos && p != NULL; i++)
        p = p->next;

    if (p == NULL) return 0;

    if (p->prev) p->prev->next = p->next;
    else *lista = p->next;

    if (p->next) p->next->prev = p->prev;

    *removido = p->valor;
    free(p);

    return 1;
}
