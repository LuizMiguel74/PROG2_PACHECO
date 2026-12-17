#include <stdio.h>
#include <stdlib.h>

#include "aluno.h"
#include "base_alunos.h"

int main() {
    tBaseAlunos* vetorAlunos;
    char caminhoArquivoBinario[30];
    float crMedio;

    vetorAlunos = CriarBaseAlunos();

    scanf(" %[^\n]\n", caminhoArquivoBinario);

    LerBaseAlunos(vetorAlunos, caminhoArquivoBinario);

    crMedio = GetCoeficienteRendimentoMedioBaseAlunos(vetorAlunos);

    printf("Coeficiente de Rendimento Medio da base de alunos: %.2f", crMedio);

    DestruirBaseAlunos(vetorAlunos);
    return 0;
}