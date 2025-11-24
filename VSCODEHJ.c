#include <stdio.h>
#include <stdlib.h>

/* Estrutura do nó */
typedef struct No {
    int valor;
    struct No *anterior;
    struct No *proximo;
} No;

/* Ponteiro para o início da lista */
No *inicio = NULL;

/* Protótipos */
No* criarNo(int valor);
int tamanho();
void inserirInicio(int valor);
void inserirFim(int valor);
void inserirPosicao(int valor, int pos);
void removerPosicao(int pos);
int buscar(int valor);
void listar();
void liberarLista();

/* Criar nó com verificação de alocação */
No* criarNo(int valor) {
    No *novo = (No*) malloc(sizeof(No));
    if (!novo) {
        printf("Erro ao alocar memória!\n");
        exit(1);
    }
    novo->valor = valor;
    novo->anterior = NULL;
    novo->proximo = NULL;
    return novo;
}

/* Retorna tamanho da lista */
int tamanho() {
    int cont = 0;
    No *aux = inicio;
    while (aux != NULL) {
        cont++;
        aux = aux->proximo;
    }
    return cont;
}

/* Inserir no início */
void inserirInicio(int valor) {
    No *novo = criarNo(valor);

    if (inicio == NULL) {
        inicio = novo;
    } else {
        novo->proximo = inicio;
        inicio->anterior = novo;
        inicio = novo;
    }
}

/* Inserir no final */
void inserirFim(int valor) {
    No *novo = criarNo(valor);

    if (inicio == NULL) {
        inicio = novo;
        return;
    }

    No *aux = inicio;
    while (aux->proximo != NULL) {
        aux = aux->proximo;
    }

    aux->proximo = novo;
    novo->anterior = aux;
}

/* Inserir em posição específica */
void inserirPosicao(int valor, int pos) {
    int n = tamanho();

    if (pos < 1 || pos > n + 1) {
        printf("Posição inválida!\n");
        return;
    }

    if (pos == 1) {
        inserirInicio(valor);
        return;
    }

    if (pos == n + 1) {
        inserirFim(valor);
        return;
    }

    No *aux = inicio;
    int i = 1;
    while (i < pos - 1) {
        aux = aux->proximo;
        i++;
    }

    No *novo = criarNo(valor);
    novo->proximo = aux->proximo;
    novo->anterior = aux;
    aux->proximo->anterior = novo;
    aux->proximo = novo;
}

/* Remover posição */
void removerPosicao(int pos) {
    int n = tamanho();

    if (inicio == NULL || pos < 1 || pos > n) {
        printf("Posição inválida!\n");
        return;
    }

    No *aux = inicio;

    if (pos == 1) {
        inicio = inicio->proximo;
        if (inicio != NULL)
            inicio->anterior = NULL;
        free(aux);
        return;
    }

    int i = 1;
    while (i < pos) {
        aux = aux->proximo;
        i++;
    }

    if (aux->proximo != NULL)
        aux->proximo->anterior = aux->anterior;

    aux->anterior->proximo = aux->proximo;

    free(aux);
}

/* Buscar valor e retornar posição */
int buscar(int valor) {
    No *aux = inicio;
    int pos = 1;

    while (aux != NULL) {
        if (aux->valor == valor)
            return pos;

        aux = aux->proximo;
        pos++;
    }
    return -1;
}

/* Listar elementos com ponteiros */
void listar() {
    if (inicio == NULL) {
        printf("Lista vazia!\n");
        return;
    }

    No *aux = inicio;
    printf("\nLista:\n");

    while (aux != NULL) {
        printf("[VALOR: %d | ANT: %p | PROX: %p]\n",
               aux->valor,
               (void*)aux->anterior,
               (void*)aux->proximo);

        aux = aux->proximo;
    }
}

/* Liberar memória ao sair */
void liberarLista() {
    No *aux = inicio;
    while (aux != NULL) {
        No *prox = aux->proximo;
        free(aux);
        aux = prox;
    }
    inicio = NULL;
}

/* MENU PRINCIPAL */
int main() {
    int opcao, valor, pos;

    do {
        printf("\n--- MENU ---\n");
        printf("1 - Inserir no inicio\n");
        printf("2 - Inserir no final\n");
        printf("3 - Inserir em posicao\n");
        printf("4 - Remover posicao\n");
        printf("5 - Buscar valor\n");
        printf("6 - Listar\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                printf("Valor: ");
                scanf("%d", &valor);
                inserirInicio(valor);
                break;

            case 2:
                printf("Valor: ");
                scanf("%d", &valor);
                inserirFim(valor);
                break;

            case 3:
                printf("Valor: ");
                scanf("%d", &valor);
                printf("Posicao: ");
                scanf("%d", &pos);
                inserirPosicao(valor, pos);
                break;

            case 4:
                printf("Posicao: ");
                scanf("%d", &pos);
                removerPosicao(pos);
                break;

            case 5:
                printf("Valor: ");
                scanf("%d", &valor);
                pos = buscar(valor);
                if (pos == -1)
                    printf("Não encontrado!\n");
                else
                    printf("Encontrado na posicao %d\n", pos);
                break;

            case 6:
                listar();
                break;

            case 0:
                printf("Encerrando...\n");
                liberarLista();
                break;

            default:
                printf("Opcao inválida!\n");
        }

    } while (opcao != 0);

    return 0;
}