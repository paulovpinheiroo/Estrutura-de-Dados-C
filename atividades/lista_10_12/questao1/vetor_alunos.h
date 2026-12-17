#ifndef VETOR_ALUNOS_H
#define VETOR_ALUNOS_H

typedef struct {
    char nome[50];
    int matricula;
    float nota;
} Aluno;

typedef struct vetor_alunos VetAlunos;

VetAlunos *va_criar(int capacidade_inicial);
void va_inserir(VetAlunos *va, Aluno a);
int va_quantidade(const VetAlunos *va);
int va_capacidade(const VetAlunos *va);
Aluno va_obter(const VetAlunos *va, int indice);
void va_destruir(VetAlunos *va);
int va_remover_por_matricula(VetAlunos *va, int matricula);
int va_buscar_por_nome(const VetAlunos *va, const char *nome);

#endif
