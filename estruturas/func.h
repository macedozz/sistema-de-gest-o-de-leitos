//
// Created by luismacedo on 01/12/2026.
//

#ifndef REVISAO_P2_FUNC_H
#define REVISAO_P2_FUNC_H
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

#endif //REVISAO_P2_FUNC_H
