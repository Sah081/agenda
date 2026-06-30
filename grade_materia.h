#ifndef GRADE_MATERIA_H
#define GRADE_MATERIA_H

#include <stdio.h>

typedef struct _grade_curricular {
    int id;
    char nome_materia[100];
} GradeCurricular;

typedef struct _materia {
    int id;
    char nome[100];
    float nota1;
    float nota2;
    int faltas;
    char status[12];
} Materia;

// Funções da Grade Curricular
void write_grade_curricular(FILE* file, int id, char* nome);
GradeCurricular read_grade_curricular(FILE* file, int id_seek);
void delete_grade_curricular(FILE* file, int id_seek);
void update_grade_curricular(FILE* file, int id_seek, char* nome_materia);
void print_grade_curricular(GradeCurricular gr);
void fill_grade_curricular(FILE* file);
void print_full_grade_curricular(FILE* file);
void menu_grd_cur(FILE* file);

// Funções de Matéria
void write_materia(FILE* file, int id, char* nome, float nota1, float nota2, int faltas, char* status);
Materia read_materia(FILE* file, int id_seek);
void delete_materia(FILE* file, int id_seek);
void update_materia(FILE* file, int id_seek, char* nome, float nota1, float nota2, int faltas, char* status);
void print_materia(Materia mt);
void print_all_materia(FILE* file);
void fill_materia(FILE* materia, FILE* grade_curricular);
void menu_materia(FILE* materia, FILE* grd_cur);

#endif