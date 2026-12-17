#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "professor.h"

#define TAM_MAX_NOME_PROFESSOR 50
#define TAM_MAX_NASCIMENTO_PROFESSOR 12
#define TAM_MAX_DEPARTAMENTO_PROFESSOR 50

struct Professor {
    char* nome;
    char* nascimento;
    char* departamento;
};

/**
 * @brief Cria um novo professor.
 * @param nome Nome do professor.
 * @param dataNascimento Data de nascimento do professor.
 * @param departamento Departamento do professor.
 * @return Um ponteiro para a estrutura do professor criada. Caso a alocação falhe, a função termina o programa.
 */
tProfessor *CriaProfessor(char *nome, char *dataNascimento, char *departamento) {
    tProfessor* p = (tProfessor *) calloc (1, sizeof(tProfessor));

    if(p == NULL) {
        printf("ERRO\nalocacao (professor)");
    }
    p->nome = (char *) calloc (TAM_MAX_NOME_PROFESSOR, sizeof(char));
    p->departamento = (char *) calloc (TAM_MAX_DEPARTAMENTO_PROFESSOR, sizeof(char));
    p->nascimento = (char *) calloc (TAM_MAX_NASCIMENTO_PROFESSOR, sizeof(char));

    strcpy(p->nome, nome);
    strcpy(p->departamento, departamento);
    strcpy(p->nascimento, dataNascimento);

    return p;
}

/**
 * @brief Destroi um professor.
 * @param prof Ponteiro para a estrutura do professor a ser destruída.
 */
void DestroiProfessor(tProfessor *prof) {
    free(prof->nome);
    free(prof->departamento);
    free(prof->nascimento);

    free(prof);
}

/**
 * @brief Lê um professor da entrada padrão. Cada dado vem em uma linha própria, na ordem: nome, data de nascimento
 * e departamento.
 * @return Um ponteiro para a estrutura do professor lida.
 */
tProfessor *LeProfessor() {
    tProfessor* p;

    char nome[TAM_MAX_NOME_PROFESSOR];
    char departamento[TAM_MAX_DEPARTAMENTO_PROFESSOR];
    char nascimento[TAM_MAX_NASCIMENTO_PROFESSOR];

    scanf(" %[^\n]\n", nome);
    scanf(" %[^\n]\n", nascimento);
    scanf(" %[^\n]\n", departamento);

    p = CriaProfessor(nome, nascimento, departamento);

    return p;
}

/**
 * @brief Compara o nome de dois professores.
 * @param prof1 Ponteiro para a estrutura do primeiro professor.
 * @param prof2 Ponteiro para a estrutura do segundo professor.
 * @return Um inteiro indicando o resultado da comparação, conforme a função strcmp.
 */
int ComparaNomeProfessor(tProfessor *prof1, tProfessor *prof2) {
    return strcmp(prof1->nome, prof2->nome);
}

/**
 * @brief Salva um professor em um arquivo binário.
 * @param prof Ponteiro para a estrutura do professor a ser salva.
 * @param file Ponteiro para o arquivo onde o professor será salvo.
 * @return Um inteiro indicando o número de bytes salvos deste professor.
 */
int SalvaProfessor(tProfessor *prof, FILE *file) {
    int bytesSalvos = 0;
    int tamanho = 0;

    tamanho = TAM_MAX_NOME_PROFESSOR;
    bytesSalvos += (fwrite(prof->nome, sizeof(char), tamanho, file) * sizeof(char));

    tamanho = TAM_MAX_NASCIMENTO_PROFESSOR;
    bytesSalvos += (fwrite(prof->nascimento, sizeof(char), tamanho, file) * sizeof(char));

    tamanho = TAM_MAX_DEPARTAMENTO_PROFESSOR;
    bytesSalvos += (fwrite(prof->departamento, sizeof(char), tamanho, file) * sizeof(char));

    return bytesSalvos;
}

/**
 * @brief Carrega um professor de um arquivo binário, na mesma ordem e com os mesmos tamanhos gravados por SalvaProfessor.
 * @param prof Ponteiro para a estrutura do professor a ser carregada.
 * @param file Ponteiro para o arquivo de onde o professor será carregado.
 * @return Um inteiro indicando o número de bytes lidos deste professor (retorno de cada fread multiplicado pelo tamanho do elemento lido).
 */
int CarregaProfessor(tProfessor *prof, FILE *file) {
    int bytesLidos = 0;
    int tamanho = 0;

    tamanho = TAM_MAX_NOME_PROFESSOR;
    bytesLidos += (fread(prof->nome, sizeof(char), tamanho, file) * sizeof(char));

    tamanho = TAM_MAX_NASCIMENTO_PROFESSOR;
    bytesLidos += (fread(prof->nascimento, sizeof(char), tamanho, file) * sizeof(char));

    tamanho = TAM_MAX_DEPARTAMENTO_PROFESSOR;
    bytesLidos += (fread(prof->departamento, sizeof(char), tamanho, file) * sizeof(char));

    return bytesLidos;
}

/**
 * @brief Imprime o nome de um professor.
 * @param prof Ponteiro para a estrutura do professor cujo nome será impresso.
 */
void ImprimeNomeProfessor(tProfessor *prof) {
    printf("%s\n", prof->nome);
}

