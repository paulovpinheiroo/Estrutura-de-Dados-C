#include <stdlib.h>
#include <string.h>
#include "vetor_alunos.h"

struct vetor_alunos {
    int qtd;
    int cap;
    Aluno *dados;
};

static void ajustar_capacidade(VetAlunos *va, int nova_cap) {
    Aluno *novo = realloc(va->dados, nova_cap * sizeof(Aluno));
    if (novo == NULL) {
        return;
    }
    va->dados = novo;
    va->cap = nova_cap;
}

VetAlunos *va_criar(int capacidade_inicial) {
    VetAlunos *va = malloc(sizeof(VetAlunos));
    if (va == NULL) {
        return NULL;
    }

    if (capacidade_inicial < 1) {
        capacidade_inicial = 4;
    }

    va->qtd = 0;
    va->cap = capacidade_inicial;
    va->dados = malloc(va->cap * sizeof(Aluno));
    if (va->dados == NULL) {
        free(va);
        return NULL;
    }

    return va;
}

void va_inserir(VetAlunos *va, Aluno a) {
    if (va->qtd == va->cap) {
        ajustar_capacidade(va, va->cap * 2);
    }

    va->dados[va->qtd] = a;
    va->qtd++;
}

int va_quantidade(const VetAlunos *va) {
    return va->qtd;
}

int va_capacidade(const VetAlunos *va) {
    return va->cap;
}

Aluno va_obter(const VetAlunos *va, int indice) {
    return va->dados[indice];
}

void va_destruir(VetAlunos *va) {
    if (va == NULL) {
        return;
    }
    free(va->dados);
    free(va);
}

int va_remover_por_matricula(VetAlunos *va, int matricula) {
    int i;
    int indice = -1;

    for (i = 0; i < va->qtd; i++) {
        if (va->dados[i].matricula == matricula) {
            indice = i;
            break;
        }
    }

    if (indice == -1) {
        return -1;
    }

    for (i = indice; i < va->qtd - 1; i++) {
        va->dados[i] = va->dados[i + 1];
    }

    va->qtd--;

    /* reduz a capacidade quando sobra muito espaco */
    if (va->cap > 4 && va->qtd <= va->cap / 4) {
        ajustar_capacidade(va, va->cap / 2);
    }

    return indice;
}

int va_buscar_por_nome(const VetAlunos *va, const char *nome) {
    int i;

    for (i = 0; i < va->qtd; i++) {
        if (strcmp(va->dados[i].nome, nome) == 0) {
            return i;
        }
    }

    return -1;
}
