#include "aluno.h"
#include "utils.h"
#include <string.h>

const char* ALUNO_FORMAT_IN = "(%lf;%[^;];%d)";
const char* ALUNO_FORMAT_OUT = "(%.0lf;%s;%d)\n";

void write_aluno(FILE* file, double matricula, char* nome, int semestre) {
    fseek(file, 0, SEEK_END);
    fprintf(file, ALUNO_FORMAT_OUT, matricula, nome, semestre);
}

Aluno read_aluno(FILE* file) {
    fseek(file, 0, SEEK_SET);
    Aluno al;
    double matricula = 0;
    char nome[100] = { "\0" };
    int semestre = 0;

    fscanf(file, ALUNO_FORMAT_IN, &matricula, nome, &semestre);
    al.matricula = matricula;
    strcpy(al.nome, nome);
    al.semestre = semestre;

    if (al.matricula == 0) {
        printf("ERRO: Nao existe aluno cadastrado.");
        return al;
    } else {
        return al;
    }
}

void delete_aluno(FILE* file) {
    FILE* new_file = fopen("aluno_new.dat", "w+");
    fseek(file, 0, SEEK_SET);

    fclose(file);
    fclose(new_file);
    
    if (remove("aluno.dat") == 0 && rename("aluno_new.dat", "aluno.dat") == 0) {
        printf("Aluno deletado com sucesso!\n");
    } else {
        printf("Erro ao deletar aluno\n");
    }
    fopen("aluno.dat", "a+");
}

void update_aluno(FILE* file, char* nome, int semestre) {
    Aluno save_aluno_id = read_aluno(file);

    delete_aluno(file);
    write_aluno(file, save_aluno_id.matricula, nome, semestre);
    printf("Aluno updated com sucesso!\n");
}

void print_aluno(Aluno al) {
    printf("Matricula: %.0lf, Nome: %s, %do Semestre\n", al.matricula, al.nome, al.semestre);
}

void menu_print_aluno_options(int type) {
    switch (type) {
    case (1):
        printf("\n1. Ver dados do aluno\n");
        printf("2. Atualizar dados do aluno\n");
        printf("3. De volta ao menu principal\n");
        printf("\nSua entrada: ");
        break;
    case (2):
        printf("\n1. Atualizar nome/nome social e/ou semestre\n");
        printf("2. Voltar\n");
        printf("Nao e possivel alterar o codigo da matricula.\n");
        printf("\nSua entrada: ");
        break;
    default:
        printf(ERR_INVALID_PRINT_TYPE);
    }
}

void menu_aluno_update_data(FILE* file, Aluno al) {
    char aluno_upd_dat_next_action = '0';
    do {
        menu_print_aluno_options(2);
        scanf("\n%c", &aluno_upd_dat_next_action);
        switch (aluno_upd_dat_next_action) {
        case ('1'):
            printf(MSG_SAME_UPDATE);
            
            printf("\nNome atualmente cadastrado: %s\n", al.nome);
            printf("Insira o novo nome: ");
            char nome_upd[100] = { '\0' };
            scanf("\n%[^\n]", &nome_upd);
            
            printf("\nSemestre atualmente cadastrado: %d\n", al.semestre);
            printf("Insira o novo semestre: ");
            int semestre_upd = 0;
            scanf("%d", &semestre_upd);

            update_aluno(file, nome_upd, semestre_upd);
            break;
        case ('2'):
            printf("Voltando.\n");
            break;
        default:
            printf(ERR_INVALID_CHARACTER);
        }
    } while (aluno_upd_dat_next_action != '2');
}

void menu_aluno(FILE* file) {
    char aluno_next_action = '0';
    do {
        menu_print_aluno_options(1);
        scanf("\n%c", &aluno_next_action);

        Aluno al = read_aluno(file);

        switch (aluno_next_action) {
        case ('1'):
            printf("O aluno cadastrado tem os seguintes dados: ");
            print_aluno(al);
            break;
        case ('2'):
            menu_aluno_update_data(file, al);
            break;
        case ('3'):
            printf("Voltando.\n");
            break;
        case ('\n'):
            break;
        default:
            printf(ERR_INVALID_CHARACTER);
        }
    } while (aluno_next_action != '3');
}