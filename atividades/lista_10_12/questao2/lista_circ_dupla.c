#include <stdio.h>
#include <stdlib.h>
#include "lista_circ_dupla.h"

typedef struct no_cd NoCD;

struct no_cd {
    int valor;
    NoCD *ant;
    NoCD *prox;
};

struct lista_circ_dupla {
    NoCD *inicio;
};

ListaCircDupla *lcd_criar(void) {
    ListaCircDupla *l = malloc(sizeof(ListaCircDupla));
    if (l != NULL) {
        l->inicio = NULL;
    }
    return l;
}

void lcd_inserir(ListaCircDupla *l, int valor) {
    NoCD *novo = malloc(sizeof(NoCD));
    novo->valor = valor;

    if (l->inicio == NULL) {
        novo->prox = novo;
        novo->ant = novo;
        l->inicio = novo;
        return;
    }

    {
        NoCD *ultimo = l->inicio->ant;
        novo->prox = l->inicio;
        novo->ant = ultimo;
        ultimo->prox = novo;
        l->inicio->ant = novo;
    }
}

void lcd_remover(ListaCircDupla *l, int valor) {
    NoCD *p = l->inicio;
    if (p == NULL) {
        return;
    }

    do {
        if (p->valor == valor) {
            if (p->prox == p) {
                l->inicio = NULL;
            } else {
                p->ant->prox = p->prox;
                p->prox->ant = p->ant;
                if (p == l->inicio) {
                    l->inicio = p->prox;
                }
            }
            free(p);
            return;
        }
        p = p->prox;
    } while (p != l->inicio);
}

void lcd_mostrar(const ListaCircDupla *l) {
    NoCD *p = l->inicio;
    printf("[ ");
    if (p != NULL) {
        do {
            printf("%d ", p->valor);
            p = p->prox;
        } while (p != l->inicio);
    }
    printf("]");
}

void lcd_mostrar_inverso(const ListaCircDupla *l) {
    printf("[ ");
    if (l->inicio != NULL) {
        NoCD *p = l->inicio->ant;
        NoCD *ultimo = p;
        do {
            printf("%d ", p->valor);
            p = p->ant;
        } while (p != ultimo);
    }
    printf("]");
}

void lcd_liberar(ListaCircDupla *l) {
    NoCD *p = l->inicio;
    if (p != NULL) {
        NoCD *inicio = p;
        do {
            NoCD *prox = p->prox;
            free(p);
            p = prox;
        } while (p != inicio);
    }
    free(l);
}
