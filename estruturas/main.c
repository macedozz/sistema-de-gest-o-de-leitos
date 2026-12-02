#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "GestaoDeLeitos.h"


int main() {

    Leito *leitos;

    int quantidadeDeLeitos = 0;

    do {
        printf("Informe a quantidade de leito que você deseja cadastrar:\n");
        scanf("%d", &quantidadeDeLeitos);
    }while (quantidadeDeLeitos <= 0);

    leitos = alocarLeito(quantidadeDeLeitos);

    if (leitos == NULL) {
        return 1;
    }



    printf("----Cadastro de Salas----\n");
    for (int i=0; i<quantidadeDeLeitos; i++) {
        cadastrarLeitos(&leitos[i], i);
    }

    int entrada = 0;

    do {

        printf("\nOpções:\n");

        printf("1 - cadastrar paciente\n");
        printf("2 - mostrar leitos\n");
        printf("3 - mostra pacientes\n");
        printf("4 - dar alta\n"); // liberar leito
        printf("5 - excluir leito\n");
        printf("6 - sair\n");

        printf("\n");

        printf("Opção: ");
        scanf("%d", &entrada);

        switch (entrada) {
            case 1:
                int indexLeito = posicao(leitos, quantidadeDeLeitos);

                if (indexLeito != -1) {
                    if (internarPaciente(leitos, quantidadeDeLeitos, indexLeito)) {
                        printf("Paciente internado com sucesso!\n");
                    }
                }else {
                    printf("Todos os leitos estão ocupados!\n");
                }
                break;
            case 2:

                printf("\n-----Leitos-----\n");

                for (int i=0; i<quantidadeDeLeitos; i++) {
                    exibirLeitos(&leitos[i]);
                }

                break;
            case 3:

                printf("\n-----Pacientes-----\n");

                for (int i=0; i<quantidadeDeLeitos; i++) {
                    if (leitos[i].status == OCUPADO) {
                        exibirPaciente(&leitos[i]);
                    }
                }

                break;
            case 4:

                int idDoPaciente;
                printf("Informe o id do paciente:\n");
                scanf("%d", &idDoPaciente);

                int idLeito = retornar_id(leitos, quantidadeDeLeitos, idDoPaciente);
                if (idLeito != -1) {
                    dar_alta(&leitos[idLeito]);
                    printf("O paciente de ID = %d recebeu alta", idDoPaciente);
                }else {
                    printf("ID não encontrado\n");
                }

                break;
        }

    }while (entrada != 6);

    for (int i=0; i<quantidadeDeLeitos; i++) {
        desalocarPaciente(&leitos[i]);
    }
    free(leitos);

    return 0;
}