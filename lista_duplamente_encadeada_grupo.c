#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int valor;
    struct Node *next;
    struct Node *prev;
} Node;

// Protótipos
void inserirInicio(Node **lista, int valor);
void inserirFinal(Node **lista, int valor);
int  tamanhoLista(Node *lista);
int  inserirPosicao(Node **lista, int pos, int valor);
int  removerPosicao(Node **lista, int pos, int *valorRemovido);
int  buscarValor(Node *lista, int valor);
void imprimirDetalhado(Node *lista);
void liberarLista(Node **lista);
void flushstdin(void);

// Implementações

void inserirInicio(Node **lista, int valor) {
    Node *novoNode = (Node *) malloc(sizeof(Node));
    if (novoNode == NULL) {
        printf("Erro de alocação de memória!\n");
        return;
    }

    novoNode->valor = valor;
    novoNode->prev = NULL;
    novoNode->next = *lista;

    if (*lista != NULL)
        (*lista)->prev = novoNode;

    *lista = novoNode;
}

void inserirFinal(Node **lista, int valor) {
    Node *novoNode = (Node *) malloc(sizeof(Node));
    if (novoNode == NULL) {
        printf("Erro de alocação de memória!\n");
        return;
    }

    novoNode->valor = valor;
    novoNode->prev = NULL;
    novoNode->next = NULL;

    if (*lista == NULL) {
        *lista = novoNode;
        return;
    }

    Node *atual = *lista;
    while (atual->next != NULL)
        atual = atual->next;

    atual->next = novoNode;
    novoNode->prev = atual;
}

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

int removerPosicao(Node **lista, int pos, int *valorRemovido) {
    if (*lista == NULL || pos < 1) return 0;

    int n = tamanhoLista(*lista);
    if (pos > n) return 0;

    Node *rem;

    if (pos == 1) {
        rem = *lista;
        *lista = rem->next;
        if (*lista != NULL)
            (*lista)->prev = NULL;
    } else {
        Node *atual = *lista;
        for (int i = 1; i < pos; i++)
            atual = atual->next;
        rem = atual;

        if (rem->prev) rem->prev->next = rem->next;
        if (rem->next) rem->next->prev = rem->prev;
    }

    *valorRemovido = rem->valor;
    free(rem);
    return 1;
}

int buscarValor(Node *lista, int valor) {
    Node *p = lista;
    int pos = 1;

    while (p != NULL) {
        if (p->valor == valor)
            return pos;
        p = p->next;
        pos++;
    }

    return -1;
}

void imprimirDetalhado(Node *lista) {
    printf("\n====== LISTAGEM COMPLETA ======\n");

    if (lista == NULL) {
        printf("Lista: NULL\n");
        return;
    }

    // --- LISTAGEM SIMPLES ---
    printf("Lista: ");
    Node *p = lista;
    while (p != NULL) {
        printf("%d -> ", p->valor);
        p = p->next;
    }
    printf("NULL\n");

    // --- LISTAGEM DETALHADA ---
    printf("\n====== LISTAGEM DETALHADA ======\n");

    p = lista;
    int pos = 1;

    while (p != NULL) {
        printf("Pos %d | Valor=%d | Prev=%p | Self=%p | Next=%p\n",
               pos, p->valor, (void*)p->prev, (void*)p, (void*)p->next);

        p = p->next;
        pos++;
    }

    printf("Tamanho total: %d nós.\n", tamanhoLista(lista));
}

void liberarLista(Node **lista) {
    Node *temp;
    while (*lista != NULL) {
        temp = *lista;
        *lista = (*lista)->next;
        free(temp);
    }
}

void flushstdin(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

void menu() {

    Node *lista = NULL;
    int opcao, val, pos, res, valorRemovido;

    while (1) {
        printf("\n==== MENU ====\n");
        printf("1 - Inserir no início\n");
        printf("2 - Inserir em posição específica\n");
        printf("3 - Inserir no final\n");
        printf("4 - Remover por posição\n");
        printf("5 - Buscar valor\n");
        printf("6 - Listar detalhado\n");
        printf("7 - Tamanho da lista\n");
        printf("8 - Liberar lista\n");
        printf("0 - Sair\n");
        printf("Escolha: ");

        if (scanf("%d", &opcao) != 1) {
            printf("Entrada inválida.\n");
            flushstdin();
            continue;
        }

        switch (opcao) {

            case 0:
                liberarLista(&lista);
                printf("Saindo...\n");
                return;

            case 1:
                printf("Valor: ");
                if (scanf("%d", &val) != 1) { flushstdin(); break; }
                inserirInicio(&lista, val);
                break;

            case 2:
                printf("Posição: ");
                if (scanf("%d", &pos) != 1) { flushstdin(); break; }
                printf("Valor: ");
                if (scanf("%d", &val) != 1) { flushstdin(); break; }

                res = inserirPosicao(&lista, pos, val);
                if (!res) printf("Posição inválida.\n");
                break;

            case 3:
                printf("Valor: ");
                if (scanf("%d", &val) != 1) { flushstdin(); break; }
                inserirFinal(&lista, val);
                break;

            case 4:
                printf("Posição: ");
                if (scanf("%d", &pos) != 1) { flushstdin(); break; }

                res = removerPosicao(&lista, pos, &valorRemovido);
                if (res) printf("Removido: %d\n", valorRemovido);
                else printf("Posição inválida.\n");
                break;

            case 5:
                printf("Valor a buscar: ");
                if (scanf("%d", &val) != 1) { flushstdin(); break; }

                res = buscarValor(lista, val);
                if (res != -1) printf("Encontrado na posição %d.\n", res);
                else printf("Valor não encontrado.\n");
                break;

            case 6:
                imprimirDetalhado(lista);
                break;

            case 7:
                printf("Tamanho: %d nós.\n", tamanhoLista(lista));
                break;

            case 8:
                liberarLista(&lista);
                printf("Lista liberada.\n");
                break;

            default:
                printf("Opção inválida.\n");
        }
    }

}

int main(void) {
    #ifdef _WIN32
        system("chcp 65001 > nul"); //acentos UTF-8 no Windows
    #endif

    menu();

    return 0;
}
