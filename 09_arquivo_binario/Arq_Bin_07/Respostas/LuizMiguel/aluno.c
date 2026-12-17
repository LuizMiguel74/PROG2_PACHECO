#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "aluno.h"

#define TAM_MAX_NOME_ALUNO 50
#define TAM_MAX_CURSO_ALUNO 50
#define TAM_MAX_NASCIMENTO_ALUNO 12


struct Aluno {
    char* nome;
    char* nascimento;
    char* curso;
    float percConclusao;
    float cfRendimento;
};

/**
 * @brief Cria um novo aluno.
 * @param nome Nome do aluno.
 * @param dataNascimento Data de nascimento do aluno.
 * @param curso Curso do aluno.
 * @param prctConclusao Percentual de conclusão do curso.
 * @param cfRendimento Coeficiente de rendimento do aluno.
 * @return Um ponteiro para a estrutura do aluno criada. Caso a alocação falhe, a função termina o programa.
 */
tAluno *CriaAluno(char *nome, char *dataNascimento, char *curso, float prctConclusao, float cfRendimento) {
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

    a->cfRendimento = cfRendimento;
    a->percConclusao = prctConclusao;

    return a;
}

/**
 * @brief Destroi um aluno.
 * @param aluno Ponteiro para a estrutura do aluno a ser destruída.
 */
void DestroiAluno(tAluno *aluno) {
    free(aluno->nome);
    free(aluno->curso);
    free(aluno->nascimento);

    free(aluno);
}

/**
 * @brief Lê um aluno da entrada padrão.
 * @return Um ponteiro para a estrutura do aluno lida.
 */
tAluno *LeAluno() {
    tAluno* a;

    char nome[TAM_MAX_NOME_ALUNO];
    char curso[TAM_MAX_CURSO_ALUNO];
    char nascimento[TAM_MAX_NASCIMENTO_ALUNO];
    float cfRendimento;
    float percConclusao;


    scanf(" %[^\n]\n", nome);
    scanf(" %[^\n]\n", nascimento);
    scanf(" %[^\n]\n", curso);
    scanf(" %f", &percConclusao);
    scanf(" %f", &cfRendimento);

    a = CriaAluno(nome, nascimento, curso, percConclusao, cfRendimento);

    return a;
}

/**
 * @brief Compara o nome de dois alunos.
 * @param aluno1 Ponteiro para a estrutura do primeiro aluno.
 * @param aluno2 Ponteiro para a estrutura do segundo aluno.
 * @return Um inteiro indicando o resultado da comparação, conforme a função strcmp.
 */
int ComparaNomeAluno(tAluno *aluno1, tAluno *aluno2) {
    return strcmp(aluno1->nome, aluno2->nome);
}

/**
 * @brief Salva um aluno em um arquivo binário.
 * @param aluno Ponteiro para a estrutura do aluno a ser salva.
 * @param file Ponteiro para o arquivo onde o aluno será salvo.
 * @return Um inteiro indicando o número de bytes salvos deste aluno.
 */
int SalvaAluno(tAluno *aluno, FILE *file) {
    int bytesSalvos = 0;
    int tamanho = 0;

    tamanho = TAM_MAX_NOME_ALUNO;
    bytesSalvos += (fwrite(aluno->nome, sizeof(char), tamanho, file) * sizeof(char));

    tamanho = TAM_MAX_NASCIMENTO_ALUNO;
    bytesSalvos += (fwrite(aluno->nascimento, sizeof(char), tamanho, file) * sizeof(char));

    tamanho = TAM_MAX_CURSO_ALUNO;
    bytesSalvos += (fwrite(aluno->curso, sizeof(char), tamanho, file) * sizeof(char));

    bytesSalvos += (fwrite(&aluno->percConclusao, sizeof(float), 1, file) * sizeof(float));
    bytesSalvos += (fwrite(&aluno->cfRendimento, sizeof(float), 1, file) * sizeof(float));

    return bytesSalvos;
}

/**
 * @brief Carrega um aluno de um arquivo binário, na mesma ordem e com os mesmos tamanhos gravados por SalvaAluno.
 * @param aluno Ponteiro para a estrutura do aluno a ser carregada.
 * @param file Ponteiro para o arquivo de onde o aluno será carregado.
 * @return Um inteiro indicando o número de bytes lidos deste aluno.
 */
int CarregaAluno(tAluno *aluno, FILE *file) {
    int bytesLidos = 0;
    int tamanho = 0;

    tamanho = TAM_MAX_NOME_ALUNO;
    bytesLidos += (fread(aluno->nome, sizeof(char), tamanho, file) * sizeof(char));
    

    tamanho = TAM_MAX_NASCIMENTO_ALUNO;
    bytesLidos += (fread(aluno->nascimento, sizeof(char), tamanho, file) * sizeof(char));
   


    tamanho = TAM_MAX_CURSO_ALUNO;
    bytesLidos += (fread(aluno->curso, sizeof(char), tamanho, file) * sizeof(char));
    

    bytesLidos += (fread(&aluno->percConclusao, sizeof(float), 1, file) * sizeof(float));
    bytesLidos += (fread(&aluno->cfRendimento, sizeof(float), 1, file) * sizeof(float));

    return bytesLidos;
}

/**
 * @brief Imprime o nome de um aluno na saída padrão.
 * @param aluno Ponteiro para a estrutura do aluno cujo nome será impresso.
 */
void ImprimeNomeAluno(tAluno *aluno) {
    printf("%s\n", aluno->nome);
}

