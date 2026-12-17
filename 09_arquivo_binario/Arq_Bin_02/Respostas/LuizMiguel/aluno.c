#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "aluno.h"

#define TAM_MAX_NOME_ALUNO 101
#define TAM_MAX_CURSO_ALUNO 51
#define TAM_MAX_NASCIMENTO_ALUNO 12


/**
 * @brief Estrutura para representar um aluno.
 */

struct Aluno {
    char* nome;
    char* nascimento;
    char* curso;
    int periodo;
    float CR;
};

/**
 * @brief Função para criar um novo aluno.
 * 
 * @param nome Nome do aluno.
 * @param dataNascimento Data de nascimento do aluno.
 * @param curso Curso em que o aluno está matriculado.
 * @param periodo Período do curso em que o aluno está.
 * @param coeficienteRendimento Coeficiente de rendimento do aluno.
 * @return Um ponteiro para o aluno recém-criado. Se houver erro na alocação de memória, o programa é encerrado.
 */
tAluno* CriarAluno(char* nome, char* dataNascimento, char* curso, int periodo, float coeficienteRendimento) {
    tAluno* a = (tAluno *) calloc (1, sizeof(tAluno));

    if(a == NULL) {
        printf("ERRO\nalocacao (aluno)");
        exit(1);
    }

    a->nome = (char *) calloc (TAM_MAX_NOME_ALUNO, sizeof(char));
    a->curso = (char *) calloc (TAM_MAX_CURSO_ALUNO, sizeof(char));
    a->nascimento = (char *) calloc (TAM_MAX_NASCIMENTO_ALUNO, sizeof(char));

    strcpy(a->nome, nome);
    strcpy(a->curso, curso);
    strcpy(a->nascimento, dataNascimento);

    a->periodo = periodo;
    a->CR = coeficienteRendimento;

    return a;
}

/**
 * @brief Função para destruir um aluno.
 * 
 * @param aluno O aluno a ser destruído.
 */
void DestruirAluno(tAluno* aluno) {
    free(aluno->nome);
    free(aluno->curso);
    free(aluno->nascimento);

    free(aluno);
}

/**
 * @brief Função para ler um aluno de um arquivo binário.
 * 
 * @param arquivo_binario O arquivo binário para ler o aluno.
 * @return Um ponteiro para o aluno lido.
 */
tAluno *LeAluno(FILE *arquivo_binario) {
    tAluno* a;

    char nome[TAM_MAX_NOME_ALUNO];
    char curso[TAM_MAX_CURSO_ALUNO];
    char nascimento[TAM_MAX_NASCIMENTO_ALUNO];
    float CR;
    int periodo;

    fread(nome, sizeof(char), 100, arquivo_binario);
    nome[100] = '\0';

    fread(nascimento, sizeof(char), 11, arquivo_binario);
    nascimento[11] = '\0';

    fread(curso, sizeof(char), 50, arquivo_binario);
    curso[50] = '\0';

    fread(&periodo, sizeof(int), 1, arquivo_binario);
    fread(&CR, sizeof(float), 1, arquivo_binario);

    a = CriarAluno(nome, nascimento, curso, periodo, CR);

    return a;
}

/**
 * @brief Função para obter o coeficiente de rendimento de um aluno.
 * 
 * @param aluno O aluno para obter o coeficiente de rendimento.
 * @return O coeficiente de rendimento do aluno.
 */
float GetCoeficienteRendimentoAluno(tAluno* aluno) {
    return aluno->CR;
}

