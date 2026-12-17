#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "base_alunos.h"
#include "aluno.h"

/**
 * @brief Estrutura para representar uma base de alunos.
 */

struct BaseAlunos {
    tAluno ** alunos;
    int qtd;
};

/**
 * @brief Função para criar uma nova base de alunos.
 * 
 * @return Um ponteiro para a base de alunos recém-criada. Se houver erro na alocação de memória, o programa é encerrado.
 */
tBaseAlunos* CriarBaseAlunos() {
    tBaseAlunos* ab = (tBaseAlunos *) calloc (1, sizeof(tBaseAlunos));

    if(ab == NULL) {
        printf("ERRO\nalocacao (base alunos)");
        exit(1);
    }

    return ab;
}

/**
 * @brief Função para destruir uma base de alunos.
 * 
 * @param baseAlunos A base de alunos a ser destruída.
 */
void DestruirBaseAlunos(tBaseAlunos* baseAlunos) {
    for(int i = 0 ; i < baseAlunos->qtd ; i++) {
        DestruirAluno(baseAlunos->alunos[i]);
    }
    free(baseAlunos->alunos);
    free(baseAlunos);
}

/**
 * @brief Função para ler uma base de alunos de um arquivo binário.
 * 
 * @param baseAlunos A base de alunos para ler o arquivo.
 * @param nomeArquivo O nome do arquivo a ser lido.
 */
void LerBaseAlunos(tBaseAlunos* baseAlunos, char* nomeArquivo) {
    tAluno* aluno;

    FILE * arq = fopen(nomeArquivo, "rb");

    fread(&baseAlunos->qtd, sizeof(int), 1, arq);

    baseAlunos->alunos = (tAluno **) calloc (baseAlunos->qtd, sizeof(tAluno *));

    for(int i = 0 ; i < baseAlunos->qtd ; i++) {
        aluno = LeAluno(arq);
        baseAlunos->alunos[i] = aluno;
    }

    fclose(arq);
}

/**
 * @brief Função para obter o coeficiente de rendimento médio de uma base de alunos.
 * 
 * @param baseAlunos A base de alunos para obter o coeficiente de rendimento médio.
 * @return O coeficiente de rendimento médio da base de alunos.
 */
float GetCoeficienteRendimentoMedioBaseAlunos(tBaseAlunos* baseAlunos) {
    float medioCR = 0;

    for(int i = 0 ; i < baseAlunos->qtd ; i++) {
        medioCR += GetCoeficienteRendimentoAluno(baseAlunos->alunos[i]);
    }
    return medioCR / (float)baseAlunos->qtd;
}

