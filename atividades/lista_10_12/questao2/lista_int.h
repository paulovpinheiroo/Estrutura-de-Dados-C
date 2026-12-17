#ifndef LISTA_INT_H
#define LISTA_INT_H

typedef struct lista_int ListaInt;

ListaInt *li_criar(void);
void li_liberar(ListaInt *l);
void li_inserir_inicio(ListaInt *l, int valor);
void li_inserir_ordenado(ListaInt *l, int valor);
void li_remover(ListaInt *l, int valor);
int li_vazia(const ListaInt *l);
int li_contem(const ListaInt *l, int valor);
void li_mostrar(const ListaInt *l);

/* exercicios */
int li_tamanho(const ListaInt *l);
int li_contar_maiores(const ListaInt *l, int limite);
int li_ultimo(const ListaInt *l);
void li_juntar(ListaInt *l1, ListaInt *l2);
void li_remover_todos(ListaInt *l, int valor);
ListaInt *li_dividir(ListaInt *l, int valor);
ListaInt *li_intercalar(ListaInt *l1, ListaInt *l2);
void li_inverter(ListaInt *l);
void li_tornar_circular(ListaInt *l);

void li_circular_mostrar(const ListaInt *l);
void li_circular_liberar(ListaInt *l);

#endif
