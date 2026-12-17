#ifndef LISTA_NOMES_H
#define LISTA_NOMES_H

typedef struct lista_nomes ListaNomes;

ListaNomes *ln_criar(void);
void ln_inserir(ListaNomes *l, const char *nome);
void ln_mostrar(const ListaNomes *l);
void ln_liberar(ListaNomes *l);

ListaNomes *ln_copiar(const ListaNomes *l);
ListaNomes *ln_copiar_rec(const ListaNomes *l);

#endif
