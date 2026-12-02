#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Leito Leito;
typedef struct Paciente Paciente;

enum StatusLeito {
   LIVRE,
    OCUPADO
};

enum StatusPaciente {
    NAO_INTERNADO,
    INTERNADO
};

struct Leito {
    int numero;
    enum StatusLeito status;
    Paciente *paciente;
};

struct Paciente {
    int id;
    enum StatusPaciente status;
};

Leito *alocarLeito(int n);

void cadastrarLeitos(Leito *leito, int i);

int internarPaciente(Leito *leito, int quantidade, int indexLeito);

int posicao (Leito *leito, int quantidade);

void exibirLeitos(Leito *leito);

const char *status_para_texto(enum StatusLeito status);

void exibirPaciente(Leito *leito) ;

const char *status_para_paciente(enum StatusPaciente status);

Paciente *alocarPaciente();

void dar_alta(Leito *leito);

int retornar_id(Leito leito[], int quantidade, int id);

void desalocarPaciente(Leito *leito);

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
                        internarPaciente(&leitos[indexLeito], quantidadeDeLeitos, indexLeito);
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

    if (retornar_id(leito, quantidade, id) == -1) {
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