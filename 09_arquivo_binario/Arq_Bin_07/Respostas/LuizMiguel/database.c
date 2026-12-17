#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "aluno.h"
#include "professor.h"
#include "database.h"
#include "vector.h"


struct Database {
    tAluno* alunos;
    tProfessor* professores;
};

/**
 * @brief Cria um nova database.
 * @return Um ponteiro para a estrutura database criada. Caso a alocação falhe, a função termina o programa.
 */
tDatabase *CriaDatabase() {
    tDatabase* db = (tDatabase *) calloc (1, sizeof(tDatabase));

    if(db == NULL) {
        printf("ERRO\nalocacao (database)");
        exit(1);
    }
    db->alunos = VectorConstruct();
    db->professores = VectorConstruct();

    return db;
}

/**
 * @brief Destroi uma database.
 * @param db Ponteiro para a estrutura da database a ser destruída.
 */
void DestroiDatabase(tDatabase *db) {
    VectorDestroy(db->alunos, DestroiAluno);
    VectorDestroy(db->professores, DestroiProfessor);

    free(db);
}

/**
 * @brief Lê uma database da entrada padrão.
 * @param db Ponteiro para a estrutura da database a ser lida.
 */
void LeDatabase(tDatabase *db) {
    int qtdALuno;
    int qtdProfessor;
    tAluno* a;
    tProfessor* p;

    scanf(" %d", &qtdALuno);

    for(int i = 0 ; i < qtdALuno; i++) {
        a = LeAluno();
        VectorPushBack(db->alunos, a);
    } 

    scanf(" %d", &qtdProfessor);

    for(int i = 0 ; i < qtdProfessor ; i++) {
        p = LeProfessor();
        VectorPushBack(db->professores, p);
    }

}

/**
 * @brief Ordena uma database de acordo com o nome: os alunos entre si e os professores entre si.
 * @param db Ponteiro para a estrutura da database a ser ordenada.
 */
void OrdenaDatabase(tDatabase *db) {
    int qtd = VectorSize(db->alunos);

    for (int i = 0; i < qtd - 1; i++) {
        for (int j = 0; j < qtd - 1 - i; j++) {

            tAluno *a1 = VectorGet(db->alunos, j);
            tAluno *a2 = VectorGet(db->alunos, j + 1);

            if (ComparaNomeAluno(a1, a2) > 0) {
                VectorSwap(db->alunos, j, j + 1);
            }
        }
    }

    qtd = VectorSize(db->professores);

    for (int i = 0; i < qtd - 1; i++) {
        for (int j = 0; j < qtd - 1 - i; j++) {

            tProfessor *p1 = VectorGet(db->professores, j);
            tProfessor *p2 = VectorGet(db->professores, j + 1);

            if (ComparaNomeProfessor(p1, p2) > 0) {
                VectorSwap(db->professores, j, j + 1);
            }
        }
    }
}

/**
 * @brief Salva uma database em um arquivo binário: um int com o número de alunos, os alunos, um int com o
 * número de professores e os professores.
 * @param db Ponteiro para a estrutura da database a ser salva.
 * @param file Ponteiro para o arquivo onde a database será salva.
 * @return Um inteiro indicando o total de bytes salvos.
 */
int SalvarDatabase(tDatabase *db, FILE *file) {
    int bytesSalvos = 0;
    int qtd;
    qtd = VectorSize(db->alunos);

    bytesSalvos += (fwrite(&qtd, sizeof(int), 1, file) * sizeof(int));
    
    for(int i = 0 ; i < qtd ; i++) {
        bytesSalvos += SalvaAluno(VectorGet(db->alunos, i), file);
    }

    qtd = VectorSize(db->professores);

    bytesSalvos += (fwrite(&qtd, sizeof(int), 1, file) * sizeof(int));

    for(int i = 0 ; i < qtd ; i++) {
        bytesSalvos += SalvaProfessor(VectorGet(db->professores, i), file);
    }
    return bytesSalvos;
}

/**
 * @brief Carrega uma database de um arquivo binário, no mesmo formato gravado por SalvarDatabase.
 * @param db Ponteiro para a estrutura da database a ser carregada.
 * @param file Ponteiro para o arquivo de onde a database será carregada.
 * @return Um inteiro indicando o total de bytes lidos.
 */
int CarregaDatabase(tDatabase *db, FILE *file) {
    int bytesLidos = 0;
    int qtd;

    tAluno *a;
    tProfessor* p;

    bytesLidos += (fread(&qtd, sizeof(int), 1, file) * sizeof(int));
    
    for(int i = 0 ; i < qtd ; i++) {
        a = CriaAluno("vazio", "vazio", "vazio", 0.0, 0.0);
        bytesLidos += CarregaAluno(a, file);
        VectorPushBack(db->alunos, a);
    }

    bytesLidos += (fread(&qtd, sizeof(int), 1, file) * sizeof(int));

    for(int i = 0 ; i < qtd ; i++) {
        p = CriaProfessor("vazio", "vazio", "vazio");
        bytesLidos += CarregaProfessor(p, file);
        VectorPushBack(db->professores, p);
    }
    return bytesLidos;
}

/**
 * @brief Imprime uma database, primeiro os alunos e depois os professores. Apenas os nomes são impressos, um por linha.
 * Antes dos alunos é impressa a linha "Alunos:" e, antes dos professores, uma linha em branco seguida da linha "Professores:".
 * @param db Ponteiro para a estrutura da database a ser impressa.
 */
void ImprimeDatabase(tDatabase *db) {
    printf("Alunos:\n");

    for(int i = 0 ; i < VectorSize(db->alunos); i++) {
        ImprimeNomeAluno(VectorGet(db->alunos, i));
    }

    printf("Professores:\n");

    for(int i = 0 ; i < VectorSize(db->professores); i++) {
        ImprimeNomeProfessor(VectorGet(db->professores, i));
    }
}
