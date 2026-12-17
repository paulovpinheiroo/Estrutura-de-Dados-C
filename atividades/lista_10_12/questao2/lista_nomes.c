#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lista_nomes.h"

typedef struct no_nome NoNome;

struct no_nome {
    char *texto;
    NoNome *prox;
};

struct lista_nomes {
    NoNome *inicio;
};

static NoNome *novo_no(const char *texto) {
    NoNome *n = malloc(sizeof(NoNome));
    if (n == NULL) {
        return NULL;
    }
    n->texto = malloc(strlen(texto) + 1);
    if (n->texto == NULL) {
        free(n);
        return NULL;
    }
    strcpy(n->texto, texto);
    n->prox = NULL;
    return n;
}

ListaNomes *ln_criar(void) {
    ListaNomes *l = malloc(sizeof(ListaNomes));
    if (l != NULL) {
        l->inicio = NULL;
    }
    return l;
}

void ln_inserir(ListaNomes *l, const char *nome) {
    NoNome *n = novo_no(nome);
    if (n == NULL) {
        return;
    }
    n->prox = l->inicio;
    l->inicio = n;
}

void ln_mostrar(const ListaNomes *l) {
    NoNome *p;
    printf("[ ");
    for (p = l->inicio; p != NULL; p = p->prox) {
        printf("\"%s\" ", p->texto);
    }
    printf("]");
}

void ln_liberar(ListaNomes *l) {
    NoNome *p = l->inicio;
    while (p != NULL) {
        NoNome *prox = p->prox;
        free(p->texto);
        free(p);
        p = prox;
    }
    free(l);
}

ListaNomes *ln_copiar(const ListaNomes *l) {
    ListaNomes *copia = ln_criar();
    NoNome *fim = NULL;
    NoNome *p;

    for (p = l->inicio; p != NULL; p = p->prox) {
        NoNome *n = novo_no(p->texto);
        if (n == NULL) {
            return copia;
        }
        if (fim == NULL) {
            copia->inicio = n;
        } else {
            fim->prox = n;
        }
        fim = n;
    }

    return copia;
}

static NoNome *copiar_nos_rec(NoNome *p) {
    NoNome *n;
    if (p == NULL) {
        return NULL;
    }
    n = novo_no(p->texto);
    if (n == NULL) {
        return NULL;
    }
    n->prox = copiar_nos_rec(p->prox);
    return n;
}

ListaNomes *ln_copiar_rec(const ListaNomes *l) {
    ListaNomes *copia = ln_criar();
    if (copia != NULL) {
        copia->inicio = copiar_nos_rec(l->inicio);
    }
    return copia;
}
