#include <stdio.h>
#include "lista_int.h"
#include "lista_nomes.h"
#include "lista_dupla.h"
#include "lista_circ_dupla.h"

static void cabecalho(const char *titulo) {
    printf("\n========== %s ==========\n", titulo);
}

int main(void) {
    cabecalho("TAD Lista - funcoes basicas");
    {
        ListaInt *l = li_criar();
        printf("Lista vazia? %s\n", li_vazia(l) ? "sim" : "nao");

        li_inserir_inicio(l, 23);
        li_inserir_inicio(l, 45);
        li_inserir_inicio(l, 56);
        li_inserir_inicio(l, 78);
        printf("Apos inserir 23, 45, 56, 78: ");
        li_mostrar(l);
        printf("\n");

        printf("Pertence 45? %s | Pertence 99? %s\n",
               li_contem(l, 45) ? "sim" : "nao",
               li_contem(l, 99) ? "sim" : "nao");

        li_remover(l, 78);
        printf("Depois de remover 78: ");
        li_mostrar(l);
        printf("\n");

        li_remover(l, 45);
        printf("Depois de remover 45: ");
        li_mostrar(l);
        printf("\n");

        li_liberar(l);
    }

    {
        ListaInt *ord = li_criar();
        li_inserir_ordenado(ord, 30);
        li_inserir_ordenado(ord, 10);
        li_inserir_ordenado(ord, 50);
        li_inserir_ordenado(ord, 20);
        printf("Insercao ordenada (30,10,50,20): ");
        li_mostrar(ord);
        printf("\n");
        li_liberar(ord);
    }

    cabecalho("Exercicio 1 - tamanho");
    {
        ListaInt *a = li_criar();
        li_inserir_inicio(a, 7);
        li_inserir_inicio(a, 3);
        li_inserir_inicio(a, 9);
        li_inserir_inicio(a, 1);
        li_inserir_inicio(a, 5);
        printf("Lista: ");
        li_mostrar(a);
        printf("\nQuantidade de nos: %d\n", li_tamanho(a));

        cabecalho("Exercicio 2 - maiores que x");
        printf("Valores > 4: %d\n", li_contar_maiores(a, 4));
        printf("Valores > 10: %d\n", li_contar_maiores(a, 10));

        cabecalho("Exercicio 3 - ultimo elemento");
        printf("Ultimo no: %d\n", li_ultimo(a));

        cabecalho("Exercicio 4 - concatenacao");
        {
            ListaInt *b = li_criar();
            li_inserir_inicio(b, 200);
            li_inserir_inicio(b, 100);
            printf("l1 antes: ");
            li_mostrar(a);
            printf("\n");
            printf("l2 antes: ");
            li_mostrar(b);
            printf("\n");
            li_juntar(a, b);
            printf("l1 apos concatenar: ");
            li_mostrar(a);
            printf("\n");
            printf("l2 apos concatenar: ");
            li_mostrar(b);
            printf("\n");
            li_liberar(b);
        }

        cabecalho("Exercicio 5 - remover todas as ocorrencias");
        {
            ListaInt *c = li_criar();
            li_inserir_inicio(c, 2);
            li_inserir_inicio(c, 8);
            li_inserir_inicio(c, 2);
            li_inserir_inicio(c, 4);
            li_inserir_inicio(c, 2);
            printf("Antes: ");
            li_mostrar(c);
            printf("\n");
            li_remover_todos(c, 2);
            printf("Removendo todos os 2: ");
            li_mostrar(c);
            printf("\n");
            li_liberar(c);
        }

        cabecalho("Exercicio 6 - separar lista");
        printf("Lista original: ");
        li_mostrar(a);
        printf("\n");
        {
            ListaInt *segunda = li_dividir(a, 9);
            printf("Apos separar no valor 9:\n");
            printf("Primeira parte: ");
            li_mostrar(a);
            printf("\n");
            printf("Segunda parte:  ");
            li_mostrar(segunda);
            printf("\n");

            {
                ListaInt *vazia = li_dividir(segunda, 999);
                printf("Separando por valor inexistente (999): ");
                li_mostrar(vazia);
                printf("\n");
                li_liberar(vazia);
            }

            cabecalho("Exercicio 7 - merge alternado");
            /* vamos usar 'segunda' e recriar uma lista para demonstrar merge */
            li_liberar(segunda);
        }
        li_liberar(a);
    }

    {
        ListaInt *m1 = li_criar();
        ListaInt *m2 = li_criar();
        li_inserir_inicio(m1, 5);
        li_inserir_inicio(m1, 3);
        li_inserir_inicio(m1, 1);
        li_inserir_inicio(m2, 80);
        li_inserir_inicio(m2, 60);
        li_inserir_inicio(m2, 40);
        li_inserir_inicio(m2, 20);
        printf("l1: ");
        li_mostrar(m1);
        printf("\n");
        printf("l2: ");
        li_mostrar(m2);
        printf("\n");
        {
            ListaInt *mesclada = li_intercalar(m1, m2);
            printf("Resultado do merge: ");
            li_mostrar(mesclada);
            printf("\n");

            cabecalho("Exercicio 8 - inverter");
            li_inverter(mesclada);
            printf("Lista invertida: ");
            li_mostrar(mesclada);
            printf("\n");
            li_liberar(mesclada);
        }
    }

    cabecalho("Exercicio 9 - copia de lista de strings");
    {
        ListaNomes *nomes = ln_criar();
        ListaNomes *copia1;
        ListaNomes *copia2;
        ln_inserir(nomes, "Carla");
        ln_inserir(nomes, "Bruno");
        ln_inserir(nomes, "Ana");
        printf("Original: ");
        ln_mostrar(nomes);
        printf("\n");

        copia1 = ln_copiar(nomes);
        copia2 = ln_copiar_rec(nomes);
        printf("Copia iterativa: ");
        ln_mostrar(copia1);
        printf("\n");
        printf("Copia recursiva: ");
        ln_mostrar(copia2);
        printf("\n");

        ln_liberar(nomes);
        printf("Original liberada. Copias ainda validas:\n");
        printf("  iterativa -> ");
        ln_mostrar(copia1);
        printf("\n");
        printf("  recursiva -> ");
        ln_mostrar(copia2);
        printf("\n");
        ln_liberar(copia1);
        ln_liberar(copia2);
    }

    cabecalho("Exercicio 10 - lista circular");
    {
        ListaInt *circ = li_criar();
        li_inserir_inicio(circ, 7);
        li_inserir_inicio(circ, 3);
        li_inserir_inicio(circ, 9);
        li_inserir_inicio(circ, 1);
        li_inserir_inicio(circ, 5);
        printf("Lista linear: ");
        li_mostrar(circ);
        printf("\n");
        li_tornar_circular(circ);
        printf("Apos tornar circular: ");
        li_circular_mostrar(circ);
        printf("\n");
        li_circular_liberar(circ);
    }

    cabecalho("Exercicio 11 - lista duplamente encadeada");
    {
        ListaDupla *d = ld_criar();
        ld_inserir_fim(d, 10);
        ld_inserir_fim(d, 20);
        ld_inserir_fim(d, 30);
        ld_inserir_inicio(d, 5);
        printf("Lista inicial: ");
        ld_mostrar(d);
        printf("\n");

        ld_retirar_inicio(d);
        printf("Apos retirar_inicio: ");
        ld_mostrar(d);
        printf("\n");

        ld_retirar_fim(d);
        printf("Apos retirar_fim: ");
        ld_mostrar(d);
        printf("\n");

        ld_retirar_fim(d);
        ld_retirar_inicio(d);
        printf("Apos esvaziar: ");
        ld_mostrar(d);
        printf("\n");

        ld_retirar_inicio(d); /* nao deve quebrar em lista vazia */
        ld_inserir_fim(d, 99);
        printf("Inserindo 99 apos esvaziar: ");
        ld_mostrar(d);
        printf("\n");

        ld_liberar(d);
    }

    cabecalho("Exercicio 12 - circular duplamente encadeada");
    {
        ListaCircDupla *cd = lcd_criar();
        lcd_inserir(cd, 1);
        lcd_inserir(cd, 2);
        lcd_inserir(cd, 3);
        lcd_inserir(cd, 4);
        printf("Percurso direto:  ");
        lcd_mostrar(cd);
        printf("\n");
        printf("Percurso inverso: ");
        lcd_mostrar_inverso(cd);
        printf("\n");

        lcd_remover(cd, 1);
        printf("Removendo 1 (inicio): ");
        lcd_mostrar(cd);
        printf("\n");

        lcd_remover(cd, 3);
        printf("Removendo 3 (meio):   ");
        lcd_mostrar(cd);
        printf("\n");
        printf("Inverso apos remocoes: ");
        lcd_mostrar_inverso(cd);
        printf("\n");

        lcd_remover(cd, 2);
        lcd_remover(cd, 4);
        printf("Apos remover o resto: ");
        lcd_mostrar(cd);
        printf("\n");

        lcd_liberar(cd);
    }

    printf("\nFim dos testes.\n");
    return 0;
}
