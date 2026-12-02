#include <stdio.h>
#include <stdlib.h>
#include "GestaoDeLeitos.h"

Leito *alocarLeito(int n) {

    Leito *tmp = malloc(n * sizeof(Leito));

    if (tmp == NULL) {
        return NULL;
    }

    return tmp;
}

Paciente *alocarPaciente() {
    Paciente *tmp = malloc(sizeof(Paciente));

    if (tmp == NULL) {
        return NULL;
    }

    return tmp;
}

void cadastrarLeitos(Leito *leito, int id) {

    leito->numero = id;

    leito->status = LIVRE;

    leito->paciente = NULL;


}


int internarPaciente(Leito *leito, int quantidade, int indexLeito) {

    int id;

    printf("\nID do paciente:\n");
    scanf(" %d", &id);

    if (retornar_id(leito, quantidade, id) != -1) {
        printf("\nEsse id informado já existe.\n");
        return 0;
    }

    leito[indexLeito].paciente = alocarPaciente();
    if (leito[indexLeito].paciente == NULL) {
        printf("\nFalha na alocação.\n");
        return 0;
    }


    leito[indexLeito].paciente->id = id;
    leito[indexLeito].paciente->status = INTERNADO;
    leito[indexLeito].status = OCUPADO;

    return 1;
}

int posicao(Leito *leito, int quantidade) {
    int i=0;
    while (i < quantidade && leito[i].status != LIVRE) {
        i++;
    }

    if (i < quantidade && leito[i].status == LIVRE) {
        return i;
    }
    return -1;
}

const char *status_para_texto(enum StatusLeito status) {

    switch (status) {
        case LIVRE: return "Livre";
        case OCUPADO: return "Ocupado";
        default: return "Desconhecido";
    }

}

void exibirLeitos(Leito *leito) {

    printf("\nID: %d\n", leito->numero);
    printf("\nStatus: %s\n", status_para_texto(leito->status));
}

const char *status_para_paciente(enum StatusPaciente status) {
    switch (status) {

        case INTERNADO: return "Internado";
        case NAO_INTERNADO: return "Não internado";
        default: return "Desconhecido";

    }
}
void exibirPaciente(Leito *leito) {
    printf("\nID:%d\n", leito->paciente->id);
    printf("\nStatus: %s\n", status_para_paciente(leito->paciente->status));
}

int retornar_id(Leito leito[], int quantidade, int id) {

    for (int i=0; i<quantidade; i++) {
        if (leito[i].status == OCUPADO && leito[i].paciente->id == id) {
            return i;
        }
    }

    return -1;
}

void dar_alta(Leito *leito) {

    free(leito->paciente);
    leito->status = LIVRE;
    leito->paciente = NULL;

}

void desalocarPaciente(Leito *leito) {

    free(leito->paciente);

}