#ifndef ATIVIDADES_H
#define ATIVIDADES_H

#include <stdio.h>

typedef struct _atividade_complementar {
    int id;
    char nome[100];
    int horas;
} AtividadeComplementar;

typedef struct _estagio {
    int id;
    char nome[100];
    int horas;
} Estagio;

typedef struct _tcc {
    int id;
    char nome[100];
    char orientador[100];
} TCC;

// Funções Atividade Complementar
void write_atividade_complementar(FILE* file, int id, char* nome, int horas);
AtividadeComplementar read_atividade_complementar(FILE* file, int id_seek);
void delete_atividade_complementar(FILE* file, int id_seek);
void update_atividade_complementar(FILE* file, int id_seek, char* nome, int horas);
void print_atividade_complementar(AtividadeComplementar at);
void print_all_atv_com(FILE* file);
int atv_com_get_last_id(FILE* file);
void fill_atividade_complementar(FILE* file);
void menu_atv_com(FILE* file);

// Funções Estágio
void write_estagio(FILE* file, int id, char* nome, int horas);
Estagio read_estagio(FILE* file, int id_seek);
void delete_estagio(FILE* file, int id_seek);
void update_estagio(FILE* file, int id_seek, char* nome, int horas);
void print_estagio(Estagio es);
void print_all_estagio(FILE* file);
int est_get_last_id(FILE* file);
void fill_estagio(FILE* file);
void menu_estagio(FILE* file);

// Funções TCC
void write_tcc(FILE* file, int id, char* nome, char* orientador);
TCC read_tcc(FILE* file, int id_seek);
void delete_tcc(FILE* file, int id_seek);
void update_tcc(FILE* file, int id_seek, char* nome, char* orientador);
void print_tcc(TCC tcc);
void print_all_tcc(FILE* file);
int tcc_get_last_id(FILE* file);
void fill_tcc(FILE* file);
void menu_tcc(FILE* file);

#endif