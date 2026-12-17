#include <stdio.h>
#include <stdlib.h>

#include "aluno.h"

int main () {
    Aluno** alunos;
    int qtdALunos;

    printf("Digite o numero de alunos: ");

    scanf("%d", &qtdALunos);

    alunos = CriaVetorAlunos(qtdALunos);

    LeAlunos(alunos, qtdALunos);
    SalvaAlunosBinario(alunos, "alunos.bin", qtdALunos);

    LiberaAlunos(alunos, qtdALunos);

    alunos = CriaVetorAlunos(qtdALunos);

    CarregaAlunosBinario(alunos, "alunos.bin");
    ImprimeAlunos(alunos, qtdALunos);

    LiberaAlunos(alunos, qtdALunos);
    return 0;
}