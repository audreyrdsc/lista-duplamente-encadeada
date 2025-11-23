#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int valor;
    struct Node *next;
    struct Node *prev;
} Node;

void inserirInicio(Node **lista, int valor) {
    Node *novo = malloc(sizeof(Node));
    novo->valor = valor;
    novo->prev = NULL;
    novo->next = *lista;

    if (*lista != NULL)
        (*lista)->prev = novo;

    *lista = novo;
}
