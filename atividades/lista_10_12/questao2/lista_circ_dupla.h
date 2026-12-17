#ifndef LISTA_CIRC_DUPLA_H
#define LISTA_CIRC_DUPLA_H

typedef struct lista_circ_dupla ListaCircDupla;

ListaCircDupla *lcd_criar(void);
void lcd_inserir(ListaCircDupla *l, int valor);
void lcd_remover(ListaCircDupla *l, int valor);
void lcd_mostrar(const ListaCircDupla *l);
void lcd_mostrar_inverso(const ListaCircDupla *l);
void lcd_liberar(ListaCircDupla *l);

#endif
