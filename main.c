#include <stdio.h>
#include <string.h>
#include <locale.h>


#ifdef _WIN32
#include <windows.h>
#endif

#include "utils.h"
#include "aluno.h"
#include "grade_materia.h"
#include "atividades.h"

void initial_filling(FILE* grade_curricular, FILE* aluno, FILE* materia, FILE* tcc, FILE* estagio, FILE* atividade_complementar) {
    fill_grade_curricular(grade_curricular);
    
    printf("\n---------------------------------------------------------\n");
    printf("   CADASTRO INICIAL DE ALUNO\n");
    printf(" Vamos configurar o seu perfil academico agora.\n");
    printf("---------------------------------------------------------\n");
    
    printf("-> Insira seu numero de matricula no IFG: ");
    double matricula = 0;
    scanf("%lf", &matricula);
    
    printf("-> Perfeito. Agora me diga seu nome completo ou nome social, como esta no seu cadastro do IFG: ");
    char nome_aluno[100] = { '\0' };
    scanf("\n%[^\n]", nome_aluno);
    
    printf("-> Agora, preciso saber em qual semestre ou periodo de Engenharia de Software voce esta: ");
    int semestre_aluno = 0;
    scanf("%d", &semestre_aluno);
    write_aluno(aluno, matricula, nome_aluno, semestre_aluno);
    
    printf("\n[?] Agora vamos cadastrar as suas materias. Deseja ver a matriz curricular do curso? <s/n>: ");
    char yn_show_grd_cur = '\0';
    scanf("\n%c", &yn_show_grd_cur);
    if (yn_show_grd_cur == 's') {
        print_full_grade_curricular(grade_curricular);
    }

    fill_materia(materia, grade_curricular);

    printf("[?] Deseja preencher atividades complementares? <s/n>: ");
    char yn_initial_atv_com = 0;
    scanf("\n%c", &yn_initial_atv_com);
    if (yn_initial_atv_com == 's') {
        fill_atividade_complementar(atividade_complementar);
    }

    if (semestre_aluno >= 4) {
        printf("[?] Deseja preencher estagios? <s/n>: ");
        char yn_initial_estagio = 0;
        scanf("\n%c", &yn_initial_estagio);
        if (yn_initial_estagio == 's') {
            fill_estagio(estagio);
        }
    }

    if (semestre_aluno >= 8) {
        printf("[?] Deseja preencher TCC? <s/n>: ");
        char yn_initial_tcc = 0;
        scanf("\n%c", &yn_initial_tcc);
        if (yn_initial_tcc == 's') {
            fill_tcc(tcc);
        }
    }
}

void menu_print_main() {
    printf("\n=========================================================\n");
    printf("                    MENU PRINCIPAL                   \n");
    printf("=========================================================\n");
    printf("1. Meu Cadastro\n");
    printf("2. Grade Curricular\n");
    printf("3. Minhas Materias\n");
    printf("4. Minhas Atividades Complementares\n");
    printf("5. Meus Estagios\n");
    printf("6. Meu TCC\n");
    printf("7. Sair do Programa\n");
    printf("---------------------------------------------------------\n");
    printf("Sua entrada: ");
}

int main() {
    // Força o terminal do Windows a usar UTF-8 nativamente
    #ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    #endif
    setlocale(LC_ALL, ".UTF8"); 

    FILE *grade_curricular, *aluno, *materia, *tcc, *estagio, *atividade_complementar;
    grade_curricular = fopen("grade_curricular.dat", "a+");
    aluno = fopen("aluno.dat", "a+");
    materia = fopen("materia.dat", "a+");
    tcc = fopen("tcc.dat", "a+");
    estagio = fopen("estagio.dat", "a+");
    atividade_complementar = fopen("atividade_complementar.dat", "a+");

    if (grade_curricular != NULL && aluno != NULL && materia != NULL && tcc != NULL && estagio != NULL && atividade_complementar != NULL) {
        
       
        printf("\n");
        printf("⠀⠀⠀⢠⡾⠲⠶⣤⣀⣠⣤⣤⣤⡿⠛⠿⡴⠾⠛⢻⡆⠀⠀⠀\n");
        printf("⠀⠀⠀⣼⠁⠀⠀⠀⠉⠁⠀⢀⣿⠐⡿⣿⠿⣶⣤⣤⣷⡀⠀⠀\n");
        printf("⠀⠀⠀⢹⡶⠀⠀⠀⠀⠀⠀⠌⢯⣡⣿⣿⣀⣸⣿⣦⢓⡟⠀⠀\n");
        printf("⠀⠀⢀⡿⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠉⠹⣍⣭⣾⠁⠀⠀\n");
        printf("⠀⣀⣸⣇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣸⣷⣤⡀\n");
        printf("⠈⠉⠹⣏⡁⠀⢸⣿⠀⠀⠀⠀⠀⠀⠀⠀⣿⡇⠀⢀⣸⣇⣀⠀\n");
        printf("⠀⠐⠋⢻⣅⣄⢀⣀⣀⡀⠀⠯⠽⠀⢀⣀⣀⡀⠀⣤⣿⠀⠉⠀\n");
        printf("⠀⠀⠴⠛⠙⣳⠋⠉⠉⠙⣆⠀⠀⢰⡟⠉⠈⠙⢷⠟⠉⠙⠂⠀\n");
        printf("⠀⠀⠀⠀⠀⢻⣄⣠⣤⣴⠟⠛⠛⠛⢧⣤⣤⣀⡾⠀⠀⠀⠀⠀\n");

        printf("=========================================================\n");
        printf("                  >  AGENDA 33 v1.0  <                 \n");
        printf("       Controle Academico - Engenharia de Software       \n");
        printf("=========================================================\n");
        printf("----------------------------------------------------------\n");
        printf(" [!] ATENCAO: Este sistema nao suporta caracteres\n");
        printf("     especiais (acentos ou cedilha). Evite usa-los.\n");
        printf("---------------------------------------------------------\n");
        printf("=========================================================\n");
        printf(" [*] Arquivos do sistema carregados com sucesso.\n");
        printf("=========================================================\n\n");

        char yn_first_execution = 'n';
        printf("Esta e a primeira vez que esta executando esse programa? <s/N>: ");
        scanf("%c", &yn_first_execution);
        if (yn_first_execution == 's') {
            initial_filling(grade_curricular, aluno, materia, tcc, estagio, atividade_complementar);
        }

        char next_action = '0';

        do {
            menu_print_main();
            scanf("\n%c", &next_action);

            switch (next_action) {
            case ('1'):
                menu_aluno(aluno);
                break;
            case ('2'):
                menu_grd_cur(grade_curricular);
                break;
            case ('3'):
                menu_materia(materia, grade_curricular);
                break;
            case ('4'):
                menu_atv_com(atividade_complementar);
                break;
            case ('5'):
                menu_estagio(estagio);
                break;
            case ('6'):
                menu_tcc(tcc);
                break;
            case ('7'):
                printf("\n=========================================================\n");
                printf("          Obrigado por usar a Agenda 33. Ate mais!       \n");
                printf("=========================================================\n\n");
                break;
            case ('\n'):
                break;
            default:
                printf(ERR_INVALID_CHARACTER);
            }
        } while (next_action != '7');
    } else {
        printf("Erro ao abrir os arquivos necessarios para o funcionamento do programa.\n");
        printf("Certifique-se de que o programa tem as permissoes necessarias para a criacao de arquivos nessa pasta.\n");
    }

    if (grade_curricular) fclose(grade_curricular);
    if (aluno) fclose(aluno);
    if (materia) fclose(materia);
    if (tcc) fclose(tcc);
    if (estagio) fclose(estagio);
    if (atividade_complementar) fclose(atividade_complementar);

    return 0;
}