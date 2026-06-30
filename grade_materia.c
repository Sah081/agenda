#include "grade_materia.h"
#include "utils.h"
#include <string.h>

const char* GRD_CUR_FORMAT_IN = "(DPAAIN.%03d;%[^)])";
const char* GRD_CUR_FORMAT_OUT = "(DPAAIN.%03d;%s)\n";
const int NUM_MATERIAS = 60;

const char* MATERIA_FORMAT_IN = "(DPAAIN.%03d;%[^;];%f;%f;%d;%[^)])";
const char* MATERIA_FORMAT_OUT = "(DPAAIN.%03d;%s;%.2f;%.2f;%d;%s)\n";

// --- IMPLEMENTAÇÃO GRADE CURRICULAR ---

void write_grade_curricular(FILE* file, int id, char* nome) {
    fseek(file, 0, SEEK_END);
    fprintf(file, GRD_CUR_FORMAT_OUT, id, nome);
}

GradeCurricular read_grade_curricular(FILE* file, int id_seek) {
    fseek(file, 0, SEEK_SET);
    GradeCurricular gc;
    int id = 0;
    char nome_materia[100] = { "\0" };

    int count = count_line_breaks(file);
    fseek(file, 0, SEEK_SET);

    for (int i = 0; i < count; i++) {
        fscanf(file, GRD_CUR_FORMAT_IN, &id, nome_materia);
        gc.id = id;
        strcpy(gc.nome_materia, nome_materia);

        if (gc.id == id_seek) {
            return gc;
        } else {
            fseek(file, 2, SEEK_CUR);
        }
    }

    printf("ERRO: ID de materia invalido.\n");
    GradeCurricular erro = { 0, "\0" };
    return erro;
}

void delete_grade_curricular(FILE* file, int id_seek) {
    FILE* new_file = fopen("grade_curricular_new.dat", "w+");
    int count = count_line_breaks(file);
    fseek(file, 0, SEEK_SET);

    int id = 0;
    char nome_materia[100] = { "\0" };
    for (int i = 0; i < count; i++) {
        fscanf(file, GRD_CUR_FORMAT_IN, &id, nome_materia);
        if (id != id_seek) {
            write_grade_curricular(new_file, id, nome_materia);
        }
        fseek(file, 2, SEEK_CUR);
    }

    fclose(file);
    fclose(new_file);
    if (remove("grade_curricular.dat") == 0 && rename("grade_curricular_new.dat", "grade_curricular.dat") == 0) {
        printf("Materia deletada com sucesso!\n");
    } else {
        printf("Erro ao deletar materia\n");
    }
    fopen("grade_curricular.dat", "a+");
}

void update_grade_curricular(FILE* file, int id_seek, char* nome_materia) {
    delete_grade_curricular(file, id_seek);
    write_grade_curricular(file, id_seek, nome_materia);
    printf("Materia atualizada com sucesso!\n");
}

void print_grade_curricular(GradeCurricular gr) {
    printf("ID: DPAAIN.%03d, Nome: %s\n", gr.id, gr.nome_materia);
}

void fill_grade_curricular(FILE* file) {
    write_grade_curricular(file, 389, "Introducao a Engenharia de Software");
    write_grade_curricular(file, 390, "Fundamentos de Algebra e Calculo");
    write_grade_curricular(file, 391, "Logica e Pensamento Computacional");
    write_grade_curricular(file, 392, "Escrita Cientifica para Computacao");
    write_grade_curricular(file, 393, "Ingles Instrumental");
    write_grade_curricular(file, 394, "Engenharia de Requisitos");
    write_grade_curricular(file, 395, "Algoritmos e Tecnicas de Programacao I");
    write_grade_curricular(file, 396, "Diversidade e Inclusao");
    write_grade_curricular(file, 397, "Analise e Projeto de Sistemas");
    write_grade_curricular(file, 398, "Etica, Tecnologia e Sociedade");
    write_grade_curricular(file, 399, "Calculo 1");
    write_grade_curricular(file, 400, "Extensao Curricular I");
    write_grade_curricular(file, 401, "Algoritmos e Tecnicas de Programacao II");
    write_grade_curricular(file, 402, "Sistemas Operacionais");
    write_grade_curricular(file, 403, "Algebra Linear");
    write_grade_curricular(file, 404, "Banco de Dados I");
    write_grade_curricular(file, 405, "Extensao Curricular II");
    write_grade_curricular(file, 406, "Estruturas de Dados");
    write_grade_curricular(file, 407, "Programacao Orientada a Objetos I");
    write_grade_curricular(file, 408, "Banco de Dados II");
    write_grade_curricular(file, 409, "Extensao Curricular III");
    write_grade_curricular(file, 410, "Administracao e Gestao Estrategica");
    write_grade_curricular(file, 411, "Inovacao e Empreendedorismo");
    write_grade_curricular(file, 412, "Interface Homem-Maquina");
    write_grade_curricular(file, 413, "Programacao Orientada a Objetos II");
    write_grade_curricular(file, 414, "Redes de Computadores");
    write_grade_curricular(file, 415, "Extensao Curricular IV");
    write_grade_curricular(file, 416, "Sistemas Distribuidos");
    write_grade_curricular(file, 417, "Projeto de Pesquisa e Inovacao I");
    write_grade_curricular(file, 418, "Relacoes Etnico-Raciais e Cultura Afrobrasileira e Indigena");
    write_grade_curricular(file, 419, "Governanca, Seguranca e Auditoria de Sistemas");
    write_grade_curricular(file, 420, "Engenharia da Experiencia do Usuario");
    write_grade_curricular(file, 421, "Pratica de Fabrica de Software I");
    write_grade_curricular(file, 422, "Projeto de Pesquisa e Inovacao II");
    write_grade_curricular(file, 423, "Testes de Software");
    write_grade_curricular(file, 424, "Introducao a Inteligencia Artificial");
    write_grade_curricular(file, 425, "Economia Criativa");
    write_grade_curricular(file, 426, "Qualidade de Software");
    write_grade_curricular(file, 427, "Pratica de Fabrica de Software II");
    write_grade_curricular(file, 428, "Redes Moveis");
    write_grade_curricular(file, 429, "Estatistica Descritiva");
    write_grade_curricular(file, 430, "Marketing Digital");
    write_grade_curricular(file, 431, "Extensao Curricular V");
    write_grade_curricular(file, 432, "Pratica de Fabrica de Software III");
    write_grade_curricular(file, 433, "TCC I");
    write_grade_curricular(file, 434, "Software para Sistemas Ubiquos");
    write_grade_curricular(file, 435, "Arquitetura de Software");
    write_grade_curricular(file, 436, "Extensao Curricular VI");
    write_grade_curricular(file, 437, "TCC II");
    write_grade_curricular(file, 438, "Lingua Brasileira de Sinais");
    write_grade_curricular(file, 439, "Quimica, Meio Ambiente e Sociedade");
    write_grade_curricular(file, 440, "Gestao de Custos");
    write_grade_curricular(file, 441, "Comportamento Organizacional");
    write_grade_curricular(file, 442, "Probabilidade");
    write_grade_curricular(file, 443, "Desenvolvimento de Software para Dispositivos Moveis");
    write_grade_curricular(file, 444, "Ciencia de Dados");
    write_grade_curricular(file, 445, "Leitura e Producao de Generos Academicos");
    write_grade_curricular(file, 446, "Introducao a Teoria da Computacao");
    write_grade_curricular(file, 447, "Redes Neurais e Aprendizado Profundo");
    write_grade_curricular(file, 448, "Tecnicas de Programacao para Middleware");
}

void print_full_grade_curricular(FILE* file) {
    printf("\n");
    for (int i = 0; i < NUM_MATERIAS; i++) {
        GradeCurricular gc_printing = read_grade_curricular(file, i + 389);
        print_grade_curricular(gc_printing);
    }
}

void menu_print_grd_cur_options() {
    printf("\n1. Ver a grade curricular\n");
    printf("2. Voltar\n");
    printf("Nao e possivel fazer alteracoes na grade curricular.\n");
    printf("\nSua entrada: ");
}

void menu_grd_cur(FILE* file) {
    char grd_cur_next_action = '0';
    do {
        menu_print_grd_cur_options();
        scanf("\n%c", &grd_cur_next_action);
        switch (grd_cur_next_action) {
        case ('1'):
            print_full_grade_curricular(file);
            break;
        case('2'):
            printf("Voltando.\n");
            break;
        default:
            printf(ERR_INVALID_CHARACTER);
        }
    } while (grd_cur_next_action != '2');
}


// --- IMPLEMENTAÇÃO MATÉRIA ---

void write_materia(FILE* file, int id, char* nome, float nota1, float nota2, int faltas, char* status) {
    fseek(file, 0, SEEK_END);
    fprintf(file, MATERIA_FORMAT_OUT, id, nome, nota1, nota2, faltas, status);
}

Materia read_materia(FILE* file, int id_seek) {
    Materia mt;
    int id = 0, faltas = 0;
    char nome[100] = { "\0" }, status[12] = { "\0" };
    float nota1 = 0, nota2 = 0;

    int count = count_line_breaks(file);
    fseek(file, 0, SEEK_SET);

    for (int i = 0; i < count; i++) {
        fscanf(file, MATERIA_FORMAT_IN, &id, nome, &nota1, &nota2, &faltas, status);
        mt.id = id;
        strcpy(mt.nome, nome);
        mt.nota1 = nota1;
        mt.nota2 = nota2;
        mt.faltas = faltas;
        strcpy(mt.status, status);

        if (mt.id == id_seek) {
            return mt;
        } else {
            fseek(file, 2, SEEK_CUR);
        }
    }

    printf("ERRO: ID de materia invalido.\n");
    Materia erro = { 0, "\0", 0, 0, 0, "\0" };
    return erro;
}

void delete_materia(FILE* file, int id_seek) {
    FILE* new_file = fopen("materia_new.dat", "w+");
    fseek(file, 0, SEEK_SET);
    int count = count_line_breaks(file);

    fseek(file, 0, SEEK_SET);
    int id = 0, faltas = 0;
    char nome[100] = { "\0" }, status[12] = { "\0" };
    float nota1 = 0, nota2 = 0;
    for (int i = 0; i < count; i++) {
        fscanf(file, MATERIA_FORMAT_IN, &id, nome, &nota1, &nota2, &faltas, status);
        if (id != id_seek) {
            write_materia(new_file, id, nome, nota1, nota2, faltas, status);
        }
        fseek(file, 2, SEEK_CUR);
    }

    fclose(file);
    fclose(new_file);
    if (remove("materia.dat") == 0 && rename("materia_new.dat", "materia.dat") == 0) {
        printf("Materia deletada com sucesso!\n");
    } else {
        printf("Erro ao deletar materia\n");
    }
    fopen("materia.dat", "a+");
}

void update_materia(FILE* file, int id_seek, char* nome, float nota1, float nota2, int faltas, char* status) {
    delete_materia(file, id_seek);
    write_materia(file, id_seek, nome, nota1, nota2, faltas, status);
    printf("Materia atualizada com sucesso!\n");
}

void print_materia(Materia mt) {
    printf("ID: DPAAIN.%03d, Nome: %s, Nota 1: %.2f, Nota 2: %.2f, Faltas: %d, %s\n", mt.id, mt.nome, mt.nota1, mt.nota2, mt.faltas, mt.status);
}

void print_all_materia(FILE* file) {
    int id = 0, faltas = 0;
    char nome[100] = { "\0" }, status[12] = { "\0" };
    float nota1 = 0, nota2 = 0;
    Materia mt;

    int count = count_line_breaks(file);
    printf("\n");
    fseek(file, 0, SEEK_SET);

    for (int i = 0; i < count; i++) {
        fscanf(file, MATERIA_FORMAT_IN, &id, nome, &nota1, &nota2, &faltas, status);
        fseek(file, 2, SEEK_CUR);

        mt.id = id;
        strcpy(mt.nome, nome);
        mt.nota1 = nota1;
        mt.nota2 = nota2;
        mt.faltas = faltas;
        strcpy(mt.status, status);

        print_materia(mt);
    }
}

void fill_materia(FILE* materia, FILE* grade_curricular) {
    printf("Quantas materias deseja inserir? ");
    int am_materias = 0;
    // Proteção caso digitem letras aqui
    while (scanf("%d", &am_materias) != 1) {
        printf("Entrada invalida! Digite apenas numeros: ");
        int ch; while ((ch = getchar()) != '\n' && ch != EOF);
    }

    for (int i = 0; i < am_materias; i++) {
        printf("Insira apenas os digitos do codigo da %da materia (ex: se for DPAAIN.436, digite apenas 436): ", i + 1);
        int digits_materia = 0;
        
        // Se o usuário digitar letras, limpa o buffer e pede de novo
        while (scanf("%d", &digits_materia) != 1) {
            printf("Entrada invalida! Digite apenas os numeros do codigo: ");
            int ch; while ((ch = getchar()) != '\n' && ch != EOF); // Limpa o buffer
        }

        if (digits_materia == 433 || digits_materia == 437) {
            tcc_info++;
        }
        GradeCurricular gc_to_materia = read_grade_curricular(grade_curricular, digits_materia);
        
        printf("Insira suas notas na %da materia, separadas por um espaco (Se nao estiverem fechadas ainda, coloque 0): ", i + 1);
        double nota_1 = 0, nota_2 = 0;
        while (scanf("%lf %lf", &nota_1, &nota_2) != 2) {
            printf("Entrada invalida! Digite duas notas (ex: 7.5 8.0): ");
            int ch; while ((ch = getchar()) != '\n' && ch != EOF);
        }

        printf("Quantas faltas voce teve nessa materia? ");
        int faltas = 0;
        while (scanf("%d", &faltas) != 1) {
            printf("Entrada invalida! Digite um numero inteiro para as faltas: ");
            int ch; while ((ch = getchar()) != '\n' && ch != EOF);
        }

        printf("Ja Passou ou Reprovou nessa materia, ou ainda esta Cursando? <p/r/c> ");
        char status_materia = 0;
        
try_agn:scanf("\n%c", &status_materia);
        char status_final[15] = { '\0' };
        switch (status_materia) {
        case 'p':
            strcpy(status_final, "CONCLUIDA");
            break;
        case 'r':
            strcpy(status_final, "REPROVADO");
            break;
        case 'c':
            strcpy(status_final, "CURSANDO");
            break;
        default:
            printf("Caracter invalido digitado. Por favor, tente novamente: ");
            // Limpa o resto do buffer para não dar loop infinito se digitarem palavras inteiras
            int ch; while ((ch = getchar()) != '\n' && ch != EOF);
            goto try_agn;
        }
        write_materia(materia, digits_materia, gc_to_materia.nome_materia, (float)nota_1, (float)nota_2, faltas, status_final);
        printf("\n");
    }
}

void menu_print_materia_options(int type) {
    switch (type) {
    case (1):
        printf("\n1. Ver materias\n");
        printf("2. Atualizar materias\n");
        printf("3. Cadastrar novas materias\n");
        printf("4. Deletar materias\n");
        printf("5. Voltar\n");
        printf("\nSua entrada: ");
        break;
    case (2):
        printf("\n1.Pesquisar por nome\n");
        printf("2. Voltar\n");
        printf("\nSua entrada: ");
        break;
    default:
        printf(ERR_INVALID_PRINT_TYPE);
    }
}

void menu_materia_search_by_name(FILE* file) {
    int count = count_line_breaks(file);
    int id = 0, faltas = 0;
    char nome[100] = { '\0' }, status[15] = { '\0' }, nome_search[100] = { '\0' };
    float nota_1 = 0, nota_2 = 0;

    printf(MSG_EXACT_SEARCH);
    printf("Sua pesquisa: ");
    scanf("\n%[^\n]", &nome_search);
    
    fseek(file, 0, SEEK_SET);

    for (int i = 0; i < count; i++) {
        fscanf(file, MATERIA_FORMAT_IN, &id, nome, &nota_1, &nota_2, &faltas, status);

        if (strcmp(nome, nome_search) == 0) {
            Materia search_result = read_materia(file, id);
            printf("Materia encontrada!\n");
            printf("Os dados da materia sao: ");
            print_materia(search_result);
            return;
        } else {
            fseek(file, 2, SEEK_CUR);
        }
    }
    printf(ERR_NO_RESULT);
}

void menu_materia_search(FILE* file) {
    char menu_mat_search_nxt_act = '0';
    do {
        print_all_materia(file);
        menu_print_materia_options(2);
        scanf("\n%c", &menu_mat_search_nxt_act);
        switch (menu_mat_search_nxt_act) {
        case ('1'):
            menu_materia_search_by_name(file);
            break;
        case ('2'):
            break;
        default:
            printf(ERR_INVALID_CHARACTER);
        }
    } while (menu_mat_search_nxt_act != '2');
}

void menu_materia_update(FILE* file) {
    print_all_materia(file);
    printf("\nInsira o ID da materia que deseja atualizar: ");
    int mat_id_for_update = 0;
    scanf("%d", &mat_id_for_update);

    Materia mat = read_materia(file, mat_id_for_update);
    int faltas = 0;
    char nome[100] = { '\0' }, status[15] = { '\0' };
    float nota1 = 0, nota2 = 0;

    if (mat.id != 0) {
        printf(MSG_SAME_UPDATE);
        printf("Nome atual: %s\n", mat.nome);
        printf("Insira o novo nome: ");
        scanf("\n%[^\n]", &nome);

        printf("Notas atuais: %.2f %.2f\n", mat.nota1, mat.nota2);
        printf("Insira as novas notas: ");
        scanf("%f %f", &nota1, &nota2);

        printf("Faltas atuais: %d\n", mat.faltas);
        printf("Insira o novo numero de faltas: ");
        scanf("%d", &faltas);

        printf("Status atual: %s\n", mat.status);
        printf("Insira o novo status: ");
        scanf("\n%[^\n]", &status);

        update_materia(file, mat_id_for_update, nome, nota1, nota2, faltas, status);
    } else {
        printf(ERR_NO_RESULT);
    }
}

void menu_materia_delete(FILE* file) {
    print_all_materia(file);
    printf("Digite o ID da materia a ser deletada: ");
    int id_materia_delete = 0;
    scanf("%d", &id_materia_delete);
    delete_materia(file, id_materia_delete);
}

void menu_materia(FILE* materia, FILE* grd_cur) {
    char materia_next_action = '0';
    do {
        menu_print_materia_options(1);
        scanf("\n%c", &materia_next_action);
        switch (materia_next_action) {
        case ('1'):
            menu_materia_search(materia);
            break;
        case ('2'):
            menu_materia_update(materia);
            break;
        case ('3'):
            fill_materia(materia, grd_cur);
            break;
        case ('4'):
            menu_materia_delete(materia);
            break;
        case ('5'):
            printf("\nVoltando.\n");
            break;
        default:
            printf(ERR_INVALID_CHARACTER);
        }
    } while (materia_next_action != '5');
}