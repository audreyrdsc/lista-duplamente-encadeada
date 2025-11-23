#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int valor;
    struct Node *next;
    struct Node *prev;
} Node;

int tamanhoLista(Node *lista) {
    int c = 0;
    Node *p = lista;
    while (p != NULL) {
        c++;
        p = p->next;
    }
    return c;
}

int inserirPosicao(Node **lista, int pos, int valor) {
    if (pos < 1) return 0;

    int n = tamanhoLista(*lista);

    if (pos == 1) {
        inserirInicio(lista, valor);
        return 1;
    }
    if (pos == n + 1) {
        inserirFinal(lista, valor);
        return 1;
    }
    if (pos > n + 1) return 0;

    Node *atual = *lista;
    for (int i = 1; i < pos - 1; i++)
        atual = atual->next;

    Node *novoNode = (Node *) malloc(sizeof(Node));
    if (!novoNode) {
        printf("Erro de alocação de memória!\n");
        return 0;
    }

    novoNode->valor = valor;
    novoNode->prev = atual;
    novoNode->next = atual->next;

    if (atual->next != NULL)
        atual->next->prev = novoNode;

    atual->next = novoNode;

    return 1;
}