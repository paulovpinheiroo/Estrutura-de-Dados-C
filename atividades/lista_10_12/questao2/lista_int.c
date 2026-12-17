#include <stdio.h>
#include <stdlib.h>
#include "lista_int.h"

typedef struct no_int NoInt;

struct no_int {
    int valor;
    NoInt *prox;
};

struct lista_int {
    NoInt *inicio;
};

ListaInt *li_criar(void) {
    ListaInt *l = malloc(sizeof(ListaInt));
    if (l != NULL) {
        l->inicio = NULL;
    }
    return l;
}

void li_liberar(ListaInt *l) {
    NoInt *p = l->inicio;
    while (p != NULL) {
        NoInt *proximo = p->prox;
        free(p);
        p = proximo;
    }
    free(l);
}

void li_inserir_inicio(ListaInt *l, int valor) {
    NoInt *novo = malloc(sizeof(NoInt));
    novo->valor = valor;
    novo->prox = l->inicio;
    l->inicio = novo;
}

void li_inserir_ordenado(ListaInt *l, int valor) {
    NoInt *anterior = NULL;
    NoInt *atual = l->inicio;

    while (atual != NULL && atual->valor < valor) {
        anterior = atual;
        atual = atual->prox;
    }

    NoInt *novo = malloc(sizeof(NoInt));
    novo->valor = valor;

    if (anterior == NULL) {
        novo->prox = l->inicio;
        l->inicio = novo;
    } else {
        novo->prox = anterior->prox;
        anterior->prox = novo;
    }
}

void li_remover(ListaInt *l, int valor) {
    NoInt *anterior = NULL;
    NoInt *atual = l->inicio;

    while (atual != NULL && atual->valor != valor) {
        anterior = atual;
        atual = atual->prox;
    }

    if (atual == NULL) {
        return;
    }

    if (anterior == NULL) {
        l->inicio = atual->prox;
    } else {
        anterior->prox = atual->prox;
    }

    free(atual);
}

int li_vazia(const ListaInt *l) {
    return l->inicio == NULL;
}

int li_contem(const ListaInt *l, int valor) {
    NoInt *p;
    for (p = l->inicio; p != NULL; p = p->prox) {
        if (p->valor == valor) {
            return 1;
        }
    }
    return 0;
}

void li_mostrar(const ListaInt *l) {
    NoInt *p;
    printf("[ ");
    for (p = l->inicio; p != NULL; p = p->prox) {
        printf("%d ", p->valor);
    }
    printf("]");
}

int li_tamanho(const ListaInt *l) {
    int qtd = 0;
    NoInt *p = l->inicio;
    while (p != NULL) {
        qtd++;
        p = p->prox;
    }
    return qtd;
}

int li_contar_maiores(const ListaInt *l, int limite) {
    int qtd = 0;
    NoInt *p;
    for (p = l->inicio; p != NULL; p = p->prox) {
        if (p->valor > limite) {
            qtd++;
        }
    }
    return qtd;
}

int li_ultimo(const ListaInt *l) {
    NoInt *p = l->inicio;
    if (p == NULL) {
        return 0;
    }
    while (p->prox != NULL) {
        p = p->prox;
    }
    return p->valor;
}

void li_juntar(ListaInt *l1, ListaInt *l2) {
    if (l1->inicio == NULL) {
        l1->inicio = l2->inicio;
        l2->inicio = NULL;
        return;
    }

    NoInt *p = l1->inicio;
    while (p->prox != NULL) {
        p = p->prox;
    }
    p->prox = l2->inicio;
    l2->inicio = NULL;
}

void li_remover_todos(ListaInt *l, int valor) {
    NoInt *anterior = NULL;
    NoInt *atual = l->inicio;

    while (atual != NULL) {
        if (atual->valor == valor) {
            NoInt *alvo = atual;
            if (anterior == NULL) {
                l->inicio = atual->prox;
                atual = l->inicio;
            } else {
                anterior->prox = atual->prox;
                atual = anterior->prox;
            }
            free(alvo);
        } else {
            anterior = atual;
            atual = atual->prox;
        }
    }
}

ListaInt *li_dividir(ListaInt *l, int valor) {
    ListaInt *outra = li_criar();
    NoInt *p = l->inicio;

    while (p != NULL && p->valor != valor) {
        p = p->prox;
    }

    if (p != NULL) {
        outra->inicio = p->prox;
        p->prox = NULL;
    }

    return outra;
}

ListaInt *li_intercalar(ListaInt *l1, ListaInt *l2) {
    ListaInt *resultado = li_criar();
    NoInt *fim = NULL;
    NoInt *p1 = l1->inicio;
    NoInt *p2 = l2->inicio;
    int pega_da_primeira = 1;

    while (p1 != NULL || p2 != NULL) {
        NoInt *escolhido;

        if (p2 == NULL || (pega_da_primeira && p1 != NULL)) {
            escolhido = p1;
            p1 = p1->prox;
        } else {
            escolhido = p2;
            p2 = p2->prox;
        }

        if (fim == NULL) {
            resultado->inicio = escolhido;
        } else {
            fim->prox = escolhido;
        }
        fim = escolhido;
        pega_da_primeira = !pega_da_primeira;
    }

    if (fim != NULL) {
        fim->prox = NULL;
    }

    l1->inicio = NULL;
    l2->inicio = NULL;
    free(l1);
    free(l2);
    return resultado;
}

void li_inverter(ListaInt *l) {
    NoInt *anterior = NULL;
    NoInt *atual = l->inicio;

    while (atual != NULL) {
        NoInt *proximo = atual->prox;
        atual->prox = anterior;
        anterior = atual;
        atual = proximo;
    }

    l->inicio = anterior;
}

void li_tornar_circular(ListaInt *l) {
    NoInt *p = l->inicio;
    if (p == NULL) {
        return;
    }
    while (p->prox != NULL) {
        p = p->prox;
    }
    p->prox = l->inicio;
}

void li_circular_mostrar(const ListaInt *l) {
    NoInt *p = l->inicio;
    printf("[ ");
    if (p != NULL) {
        do {
            printf("%d ", p->valor);
            p = p->prox;
        } while (p != l->inicio);
    }
    printf("]");
    if (l->inicio != NULL) {
        printf(" (circular)");
    }
}

void li_circular_liberar(ListaInt *l) {
    NoInt *p = l->inicio;
    if (p != NULL) {
        NoInt *primeiro = p;
        do {
            NoInt *proximo = p->prox;
            free(p);
            p = proximo;
        } while (p != primeiro);
    }
    free(l);
}
