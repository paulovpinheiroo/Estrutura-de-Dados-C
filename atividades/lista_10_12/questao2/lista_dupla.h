#ifndef LISTA_DUPLA_H
#define LISTA_DUPLA_H

typedef struct lista_dupla ListaDupla;

ListaDupla *ld_criar(void);
void ld_inserir_inicio(ListaDupla *l, int valor);
void ld_inserir_fim(ListaDupla *l, int valor);
void ld_remover(ListaDupla *l, int valor);
void ld_mostrar(const ListaDupla *l);
void ld_liberar(ListaDupla *l);

void ld_retirar_inicio(ListaDupla *l);
void ld_retirar_fim(ListaDupla *l);

#endif
