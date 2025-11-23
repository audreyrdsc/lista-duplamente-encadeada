#include <stdio.h>

typedef struct Node {
    int valor;
    struct Node *next;
    struct Node *prev;
} Node;

void imprimirDetalhado(Node *lista) {
    printf("Lista: ");
    Node *p = lista;

    while (p != NULL) {
        printf("%d -> ", p->valor);
        p = p->next;
    }
    printf("NULL\n");

    printf("\n=== DETALHADO ===\n");
    p = lista;
    int pos = 1;

    while (p != NULL) {
        printf("Pos %d | Valor=%d | Prev=%p | Self=%p | Next=%p\n",
               pos, p->valor, (void*)p->prev, (void*)p, (void*)p->next);
        p = p->next;
        pos++;
    }
}
