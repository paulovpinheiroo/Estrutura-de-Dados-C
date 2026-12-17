#include <stdio.h>
#include <stdlib.h>
#include "lista_dupla.h"

typedef struct no_duplo NoDuplo;

struct no_duplo {
    int valor;
    NoDuplo *ant;
    NoDuplo *prox;
};

struct lista_dupla {
    NoDuplo *inicio;
    NoDuplo *fim;
};

ListaDupla *ld_criar(void) {
    ListaDupla *l = malloc(sizeof(ListaDupla));
    if (l != NULL) {
        l->inicio = NULL;
        l->fim = NULL;
    }
    return l;
}

void ld_inserir_inicio(ListaDupla *l, int valor) {
    NoDuplo *novo = malloc(sizeof(NoDuplo));
    novo->valor = valor;
    novo->ant = NULL;
    novo->prox = l->inicio;

    if (l->inicio != NULL) {
        l->inicio->ant = novo;
    } else {
        l->fim = novo;
    }

    l->inicio = novo;
}

void ld_inserir_fim(ListaDupla *l, int valor) {
    NoDuplo *novo = malloc(sizeof(NoDuplo));
    novo->valor = valor;
    novo->prox = NULL;
    novo->ant = l->fim;

    if (l->fim != NULL) {
        l->fim->prox = novo;
    } else {
        l->inicio = novo;
    }

    l->fim = novo;
}

static NoDuplo *ld_buscar_no(ListaDupla *l, int valor) {
    NoDuplo *p;
    for (p = l->inicio; p != NULL; p = p->prox) {
        if (p->valor == valor) {
            return p;
        }
    }
    return NULL;
}

void ld_remover(ListaDupla *l, int valor) {
    NoDuplo *p = ld_buscar_no(l, valor);
    if (p == NULL) {
        return;
    }

    if (p == l->inicio) {
        l->inicio = p->prox;
    } else {
        p->ant->prox = p->prox;
    }

    if (p == l->fim) {
        l->fim = p->ant;
    } else {
        p->prox->ant = p->ant;
    }

    free(p);
}

void ld_mostrar(const ListaDupla *l) {
    NoDuplo *p;
    printf("[ ");
    for (p = l->inicio; p != NULL; p = p->prox) {
        printf("%d ", p->valor);
    }
    printf("]");
}

void ld_liberar(ListaDupla *l) {
    NoDuplo *p = l->inicio;
    while (p != NULL) {
        NoDuplo *prox = p->prox;
        free(p);
        p = prox;
    }
    free(l);
}

void ld_retirar_inicio(ListaDupla *l) {
    NoDuplo *p = l->inicio;
    if (p == NULL) {
        return;
    }

    l->inicio = p->prox;
    if (l->inicio != NULL) {
        l->inicio->ant = NULL;
    } else {
        l->fim = NULL;
    }

    free(p);
}

void ld_retirar_fim(ListaDupla *l) {
    NoDuplo *p = l->fim;
    if (p == NULL) {
        return;
    }

    l->fim = p->ant;
    if (l->fim != NULL) {
        l->fim->prox = NULL;
    } else {
        l->inicio = NULL;
    }

    free(p);
}
