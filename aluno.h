#ifndef ALUNO_H
#define ALUNO_H

#include <stdio.h>

typedef struct _aluno {
    double matricula;
    char nome[100];
    int semestre;
} Aluno;

void write_aluno(FILE* file, double matricula, char* nome, int semestre);
Aluno read_aluno(FILE* file);
void delete_aluno(FILE* file);
void update_aluno(FILE* file, char* nome, int semestre);
void print_aluno(Aluno al);
void menu_aluno(FILE* file);

#endif