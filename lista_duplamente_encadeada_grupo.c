#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int valor;
    struct Node *next;
    struct Node *prev;
} Node;

void inserirFinal(Node **lista, int valor) {
    Node *novo = malloc(sizeof(Node));
    novo->valor = valor;
    novo->next = NULL;

    if (*lista == NULL) {
        novo->prev = NULL;
        *lista = novo;
        return;
    }

    Node *p = *lista;
    while (p->next != NULL)
        p = p->next;

    p->next = novo;
    novo->prev = p;
}
