#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "aluno.h"

#define TAM_MAX_NOME_ALUNO 50
#define TAM_MAX_CURSO_ALUNO 50
#define TAM_MAX_NASCIMENTO_ALUNO 30
#define TAM_MAX_INGRESSOU_ALUNO 30


/**
 * @brief Estrutura que representa um aluno da UFES.
 */

struct aluno {
    char* nome;
    char* nascimento;
    char* curso;
    char* quandoIngressou;
    int cursoRealizadoPorcentagem;
    float CRA;
    
};

/**
 * @brief Cria um vetor de ponteiros para alunos, com espaço para numeroAlunos elementos.
 *
 * @param numeroAlunos - Quantidade de alunos que o vetor deve comportar
 *
 * @return Ponteiro para o vetor de alunos criado
 */
Aluno** CriaVetorAlunos(int numeroAlunos) {
    Aluno** vetor;

    vetor = (Aluno **) calloc (numeroAlunos, sizeof(Aluno *));

    if(vetor == NULL) {
        printf("ERRO\nalocacao (vetor alunos)");
    }

    return vetor;
}

/**
 * @brief Cria um aluno com os dados passados como parâmetro.
 *
 * @param nome - Nome do aluno
 * @param dtNasc - Data de nascimento do aluno
 * @param cursoUfes - Curso do aluno na UFES
 * @param periodoIngresso - Período de ingresso do aluno
 * @param percConclusao - Porcentagem de conclusão do curso
 * @param CRA - Coeficiente de rendimento acadêmico
 *
 * @return Ponteiro para o aluno criado
 */
Aluno* CriaAluno(char *nome, char *dtNasc, char *cursoUfes, char* periodoIngresso, int percConclusao, float CRA) {
    Aluno* a;

    a = (Aluno *) calloc (1, sizeof(Aluno));

    if(a == NULL) {
        printf("ERRO\nalocacao (aluno)");
        exit(1);
    }

    a->nome = (char *) calloc (TAM_MAX_NOME_ALUNO, sizeof(char));
    a->curso = (char *) calloc (TAM_MAX_CURSO_ALUNO, sizeof(char));
    a->nascimento = (char *) calloc (TAM_MAX_NASCIMENTO_ALUNO, sizeof(char));
    a->quandoIngressou = (char *) calloc (TAM_MAX_INGRESSOU_ALUNO, sizeof(char));

    strcpy(a->nome, nome);
    strcpy(a->nascimento, dtNasc);
    strcpy(a->curso, cursoUfes);
    strcpy(a->quandoIngressou, periodoIngresso);
    
    a->cursoRealizadoPorcentagem = percConclusao;
    a->CRA = CRA;

    return a;
}

/**
 * @brief Lê da entrada padrão os dados de numeroAlunos alunos, criando cada um deles e guardando-o no vetor.
 *
 * @param vetorAlunos - Vetor (já criado) onde os alunos serão guardados
 * @param numeroAlunos - Quantidade de alunos a serem lidos
 */
void LeAlunos(Aluno** vetorAlunos, int numeroAlunos) {
    Aluno* a;

    char nome[TAM_MAX_NOME_ALUNO];
    char curso[TAM_MAX_CURSO_ALUNO];
    char ingressou[TAM_MAX_INGRESSOU_ALUNO];
    char nascimento[TAM_MAX_NASCIMENTO_ALUNO];
    float CRA;
    int percConclusaoCurso;


    for(int i = 0 ; i < numeroAlunos ; i++) {

        scanf(" %[^\n]\n", nome);
        scanf(" %[^\n]\n", nascimento);
        scanf(" %[^\n]\n", curso);
        scanf(" %[^\n]\n", ingressou);
        scanf("%d", &percConclusaoCurso);
        scanf("%f", &CRA);

        a = CriaAluno(nome, nascimento, curso, ingressou, percConclusaoCurso, CRA);

        vetorAlunos[i] = a;
    }
    
}

/**
 * @brief Libera a memória de todos os alunos e do próprio vetor.
 *
 * @param alunos - Vetor de alunos a ser liberado
 * @param numeroAlunos - Quantidade de alunos no vetor
 */
void LiberaAlunos(Aluno** alunos, int numeroAlunos) {
    for(int i = 0 ; i < numeroAlunos ; i++) {
        free(alunos[i]->nome);
        free(alunos[i]->curso);
        free(alunos[i]->nascimento);
        free(alunos[i]->quandoIngressou);
        
        free(alunos[i]);
    }

    free(alunos);
}

/**
 * @brief Salva o vetor de alunos em um arquivo binário e imprime a quantidade de bytes salvos
 * no formato "Numero de bytes salvos: X", seguido de uma quebra de linha.
 *
 *
 * @param alunos - Vetor de alunos a ser salvo
 * @param fileName - Nome do arquivo binário a ser criado
 * @param numeroAlunos - Quantidade de alunos no vetor
 */
void SalvaAlunosBinario(Aluno **alunos, char *fileName, int numeroAlunos) {
    int bytesSalvos = 0;
    int tamanho;

    FILE * arq = fopen(fileName, "wb");

    bytesSalvos +=  (fwrite(&numeroAlunos, sizeof(int), 1, arq) * sizeof(int));

    for(int i = 0 ; i < numeroAlunos ; i++) {
        tamanho = strlen(alunos[i]->nome);

        bytesSalvos += (fwrite(&tamanho, sizeof(int), 1, arq) * sizeof(int));
        bytesSalvos += (fwrite(alunos[i]->nome, sizeof(char), tamanho, arq) * sizeof(char));

        tamanho = strlen(alunos[i]->nascimento);

        bytesSalvos += (fwrite(&tamanho, sizeof(int), 1, arq) * sizeof(int));
        bytesSalvos += (fwrite(alunos[i]->nascimento, sizeof(char), tamanho, arq) * sizeof(char));

        tamanho = strlen(alunos[i]->curso);

        bytesSalvos += (fwrite(&tamanho, sizeof(int), 1, arq) * sizeof(int));
        bytesSalvos += (fwrite(alunos[i]->curso, sizeof(char), tamanho, arq) * sizeof(char));

        tamanho = strlen(alunos[i]->quandoIngressou);

        bytesSalvos += (fwrite(&tamanho, sizeof(int), 1, arq) * sizeof(int));
        bytesSalvos += (fwrite(alunos[i]->quandoIngressou, sizeof(char), tamanho, arq) * sizeof(char));

        bytesSalvos += (fwrite(&alunos[i]->cursoRealizadoPorcentagem, sizeof(int), 1, arq) * sizeof(int));

        bytesSalvos += (fwrite(&alunos[i]->CRA , sizeof(float), 1, arq) * sizeof(float));
    }
    
    printf("Numero de bytes salvos: %d\n", bytesSalvos);

    fclose(arq);
}

/**
 * @brief Lê os alunos de um arquivo binário criando cada um deles e guardando no vetor.
 *
 * @param alunos - Vetor (já criado, com espaço para todos os alunos do arquivo) onde os alunos serão guardados
 * @param fileName - Nome do arquivo binário a ser lido
 */
void CarregaAlunosBinario(Aluno **alunos, char *fileName) {
    Aluno* a;

    int qtdAlunos;
    int tamanhoChar;
    FILE * arq = fopen(fileName, "rb");


    char nome[TAM_MAX_NOME_ALUNO];
    char curso[TAM_MAX_CURSO_ALUNO];
    char ingressou[TAM_MAX_INGRESSOU_ALUNO];
    char nascimento[TAM_MAX_NASCIMENTO_ALUNO];
    float CRA;
    int percConclusaoCurso;

    fread(&qtdAlunos, sizeof(int), 1, arq);

    for(int i = 0 ; i < qtdAlunos ; i++) {
        //nome
        fread(&tamanhoChar, sizeof(int), 1, arq);
        fread(nome, sizeof(char), tamanhoChar, arq);
        nome[tamanhoChar] = '\0';

        //nascimento
        fread(&tamanhoChar, sizeof(int), 1, arq);
        fread(nascimento, sizeof(char), tamanhoChar, arq);
        nascimento[tamanhoChar] = '\0';

        //curso
        fread(&tamanhoChar, sizeof(int), 1, arq);
        fread(curso, sizeof(char), tamanhoChar, arq);
        curso[tamanhoChar] = '\0';

        //ingressou
        fread(&tamanhoChar, sizeof(int), 1, arq);
        fread(ingressou, sizeof(char), tamanhoChar, arq);
        ingressou[tamanhoChar] = '\0';

        fread(&percConclusaoCurso, sizeof(int), 1, arq);
        fread(&CRA, sizeof(float), 1, arq);

        a = CriaAluno(nome, nascimento, curso, ingressou, percConclusaoCurso, CRA);

        alunos[i] = a;
    }

    fclose(arq);
}

/**
 * @brief Imprime os dados de todos os alunos do vetor.
 *
 * @param alunos - Vetor de alunos a ser impresso
 * @param numeroAlunos - Quantidade de alunos no vetor
 */
void ImprimeAlunos(Aluno** alunos, int numeroAlunos) {
    for(int i = 0 ; i < numeroAlunos ; i++) {
        printf("Aluno %d:\n", i);

        printf("Nome: %s\n", alunos[i]->nome);
        printf("Data Nascimento: %s\n", alunos[i]->nascimento);
        printf("Curso: %s\n", alunos[i]->curso);
        printf("Periodo Ingresso: %s\n", alunos[i]->quandoIngressou);
        printf("%% Conclusao do Curso: %d\n", alunos[i]->cursoRealizadoPorcentagem);
        printf("CRA: %.2f\n", alunos[i]->CRA);
    }
}
