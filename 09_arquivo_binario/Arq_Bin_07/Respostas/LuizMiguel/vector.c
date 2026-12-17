#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "vector.h"
#include "database.h"
#include "aluno.h"
#include "professor.h"

typedef void *DataType; // void pointer
typedef struct Vector Vector;

struct Vector{
    DataType* dados;
    int qtdVetor;
};
/**
 * @brief Cria um vetor vazio
 * 
 * @return A estrutura Vector inicializada. Caso não seja possível alocar memória, o programa é encerrado.
*/
Vector *VectorConstruct() {
    Vector* v = (Vector *) calloc (1, sizeof(Vector));

    if(v == NULL) {
        printf("ERRO\nalocacao (vector)");
        exit(1);
    }
    return v;
}

/**
 * @brief Adiciona um elemento no final do vetor
 * 
 * @param v Ponteiro para o vetor
 * @param val Valor a ser adicionado
*/
void VectorPushBack(Vector *v, DataType val) {
    v->qtdVetor += 1;

    v->dados = (DataType *) realloc(v->dados, v->qtdVetor * sizeof(DataType));
    v->dados[v->qtdVetor - 1] = val;
}

/**
 * @brief Remove o i-ésimo elemento do vetor
 * 
 * @param v Ponteiro para o vetor
 * @param i Índice do elemento
*/
void VectorRemove(Vector *v, int i) {
    DestroiDatabase (v->dados[i]);

    for(int j = i ; j < v->qtdVetor - 1 ; j++) {
        v->dados[j] = v->dados[j + 1];
    }

    v->qtdVetor += -1;
}

/**
 * @brief Retorna o i-ésimo elemento do vetor
 * 
 * @param v Ponteiro para o vetor
 * @param i Índice do elemento
 * @return DataType Elemento do vetor
*/
DataType VectorGet(Vector *v, int i) {
    return v->dados[i];
}

/**
 * @brief Retorna o tamanho do vetor
 * 
 * @param v Ponteiro para o vetor
 * @return int Tamanho do vetor
*/
int VectorSize(Vector *v) {
    return v->qtdVetor;
}


/**
 * @brief Troca os elementos i e j do vetor
 * 
 * @param v Ponteiro para o vetor
 * @param i Índice do primeiro elemento
 * @param j Índice do segundo elemento
*/
void VectorSwap(Vector *v, int i, int j) {
    DataType aux;

    aux = v->dados[i];
    v->dados[i] = v->dados[j];
    v->dados[j] = aux;
}

/**
 * @brief Libera a memória alocada para o vetor
 * 
 * @param v Ponteiro para o vetor
 * @param destroy Função que libera a memória alocada para cada elemento do vetor
*/
void VectorDestroy(Vector *v, void (*destroy)(DataType)) {
    for(int i = 0 ; i < v->qtdVetor ; i++) {
        destroy(v->dados[i]);
    }
    free(v->dados);
    free(v);
}

