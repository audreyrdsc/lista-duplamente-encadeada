#include <stdio.h>

typedef struct Node {
    int valor;
    struct Node *next;
    struct Node *prev;
} Node;

int buscarValor(Node *lista, int valor) {
    int pos = 1;
    Node *p = lista;

    while (p != NULL) {
        if (p->valor == valor)
            return pos;
        p = p->next;
        pos++;
    }

    return -1;
}
