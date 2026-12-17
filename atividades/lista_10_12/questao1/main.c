#include <stdio.h>
#include <string.h>
#include "vetor_alunos.h"

static void descartar_resto_linha(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

static void ler_linha(char *destino, int tamanho) {
    if (fgets(destino, tamanho, stdin) == NULL) {
        destino[0] = '\0';
        return;
    }
    destino[strcspn(destino, "\n")] = '\0';
}

static void imprimir_aluno(const Aluno *a) {
    printf("  Nome: %s\n", a->nome);
    printf("  Matricula: %d\n", a->matricula);
    printf("  Nota final: %.2f\n", a->nota);
}

static void cadastrar_aluno(VetAlunos *turma) {
    Aluno a;
    char opcao = 's';

    while (opcao == 's' || opcao == 'S') {
        printf("\nCadastro de aluno\n");
        printf("Nome: ");
        ler_linha(a.nome, (int)sizeof(a.nome));

        printf("Matricula: ");
        scanf("%d", &a.matricula);

        printf("Nota final: ");
        scanf("%f", &a.nota);
        descartar_resto_linha();

        va_inserir(turma, a);
        printf("Aluno inserido. Total agora: %d (capacidade: %d)\n",
               va_quantidade(turma), va_capacidade(turma));

        printf("Deseja cadastrar outro? (s/n): ");
        scanf(" %c", &opcao);
        descartar_resto_linha();
    }
}

static void listar_alunos(const VetAlunos *turma) {
    int i;
    int total = va_quantidade(turma);

    printf("\n--- Lista de alunos (%d cadastrados, capacidade %d) ---\n",
           total, va_capacidade(turma));

    if (total == 0) {
        printf("Nenhum aluno na lista.\n");
        return;
    }

    for (i = 0; i < total; i++) {
        Aluno a = va_obter(turma, i);
        printf("\n[%d]\n", i);
        imprimir_aluno(&a);
    }
}

static void excluir_por_matricula(VetAlunos *turma) {
    int matricula;
    int indice;

    printf("\nInforme a matricula para remocao: ");
    scanf("%d", &matricula);
    descartar_resto_linha();

    indice = va_remover_por_matricula(turma, matricula);
    if (indice < 0) {
        printf("Nao existe aluno com matricula %d.\n", matricula);
    } else {
        printf("Aluno removido (posicao anterior: %d).\n", indice);
        printf("Novo total: %d (capacidade: %d)\n",
               va_quantidade(turma), va_capacidade(turma));
    }
}

static void consultar_por_nome(const VetAlunos *turma) {
    char nome[50];
    int indice;

    printf("\nNome para busca: ");
    ler_linha(nome, (int)sizeof(nome));

    indice = va_buscar_por_nome(turma, nome);
    if (indice < 0) {
        printf("Nenhum aluno chamado \"%s\" foi encontrado.\n", nome);
        return;
    }

    printf("Aluno encontrado no indice %d:\n", indice);
    {
        Aluno a = va_obter(turma, indice);
        imprimir_aluno(&a);
    }
}

int main(void) {
    VetAlunos *turma = va_criar(4);
    int opcao = 0;

    if (turma == NULL) {
        printf("Falha ao criar a estrutura.\n");
        return 1;
    }

    do {
        printf("\n==============================\n");
        printf("  Cadastro de Alunos (TAD)\n");
        printf("==============================\n");
        printf("1 - Inserir novo aluno\n");
        printf("2 - Listar alunos\n");
        printf("3 - Remover por matricula\n");
        printf("4 - Buscar por nome\n");
        printf("5 - Sair\n");
        printf("Escolha: ");

        if (scanf("%d", &opcao) != 1) {
            descartar_resto_linha();
            opcao = 0;
        } else {
            descartar_resto_linha();
        }

        switch (opcao) {
        case 1:
            cadastrar_aluno(turma);
            break;
        case 2:
            listar_alunos(turma);
            break;
        case 3:
            excluir_por_matricula(turma);
            break;
        case 4:
            consultar_por_nome(turma);
            break;
        case 5:
            printf("Encerrando...\n");
            break;
        default:
            printf("Opcao invalida. Tente novamente.\n");
            break;
        }
    } while (opcao != 5);

    va_destruir(turma);
    return 0;
}
