#include "atividades.h"
#include "utils.h"
#include <string.h>

const char* ATV_COM_FORMAT_IN = "(%d;%[^;];%d)";
const char* ATV_COM_FORMAT_OUT = "(%d;%s;%d)\n";

const char* ESTAGIO_FORMAT_IN = "(%d;%[^;];%d)";
const char* ESTAGIO_FORMAT_OUT = "(%d;%s;%d)\n";

const char* TCC_FORMAT_IN = "(%d;%[^;];%[^)])";
const char* TCC_FORMAT_OUT = "(%d;%s;%s)\n";

// --- ATIVIDADES COMPLEMENTARES ---

void write_atividade_complementar(FILE* file, int id, char* nome, int horas) {
    fseek(file, 0, SEEK_END);
    fprintf(file, ATV_COM_FORMAT_OUT, id, nome, horas);
}

AtividadeComplementar read_atividade_complementar(FILE* file, int id_seek) {
    AtividadeComplementar at;
    int id = 0, horas = 0;
    char nome[100] = { "\0" };

    int count = count_line_breaks(file);
    fseek(file, 0, SEEK_SET);

    for (int i = 0; i < count; i++) {
        fscanf(file, ATV_COM_FORMAT_IN, &id, nome, &horas);
        at.id = id;
        strcpy(at.nome, nome);
        at.horas = horas;

        if (at.id == id_seek) {
            return at;
        } else {
            fseek(file, 2, SEEK_CUR);
        }
    }

    printf("ERRO: ID de atividade complementar invalido.\n");
    AtividadeComplementar erro = { 0, "\0", 0 };
    return erro;
}

void delete_atividade_complementar(FILE* file, int id_seek) {
    FILE* new_file = fopen("atividade_complementar_new.dat", "w+");
    int count = count_line_breaks(file);
    fseek(file, 0, SEEK_SET);
    int id = 0, horas = 0;
    char nome[100] = { '\0' };
    for (int i = 0; i < count; i++) {
        fscanf(file, ATV_COM_FORMAT_IN, &id, nome, &horas);
        if (id != id_seek) {
            write_atividade_complementar(new_file, id, nome, horas);
        }
        fseek(file, 2, SEEK_CUR);
    }
    fclose(file);
    fclose(new_file);
    if (remove("atividade_complementar.dat") == 0 && rename("atividade_complementar_new.dat", "atividade_complementar.dat") == 0) {
        printf("Atividade complementar deletada com sucesso!\n");
    } else {
        printf("Erro ao deletar atividade complementar\n");
    }
    fopen("atividade_complementar.dat", "a+");
}

void update_atividade_complementar(FILE* file, int id_seek, char* nome, int horas) {
    delete_atividade_complementar(file, id_seek);
    write_atividade_complementar(file, id_seek, nome, horas);
    printf("Atividade complementar atualizada com sucesso!\n");
}

void print_atividade_complementar(AtividadeComplementar at) {
    printf("ID: %d, Nome: %s, %d horas\n", at.id, at.nome, at.horas);
}

void print_all_atv_com(FILE* file) {
    int id = 0, horas = 0;
    char nome[100] = { "\0" };
    AtividadeComplementar at;
    int count = count_line_breaks(file);
    printf("\n");
    fseek(file, 0, SEEK_SET);
    for (int i = 0; i < count; i++) {
        fscanf(file, ATV_COM_FORMAT_IN, &id, nome, &horas);
        fseek(file, 2, SEEK_CUR);
        at.id = id;
        strcpy(at.nome, nome);
        at.horas = horas;
        print_atividade_complementar(at);
    }
}

int atv_com_get_last_id(FILE* file) {
    int id = 0, horas = 0;
    char nome[100] = { "\0" };
    int count = count_line_breaks(file);
    fseek(file, 0, SEEK_SET);
    int atv_com_highest_id = 0;
    for (int i = 0; i < count; i++) {
        fscanf(file, ATV_COM_FORMAT_IN, &id, nome, &horas);
        if (id > atv_com_highest_id) {
            atv_com_highest_id = id;
        }
        fseek(file, 2, SEEK_CUR);
    }
    return atv_com_highest_id;
}

void fill_atividade_complementar(FILE* file) {
    printf("Quantas atividades complementares deseja preencher? ");
    int am_fill_atv_com = 0;
    scanf("%d", &am_fill_atv_com);
    for (int i = 0; i < am_fill_atv_com; i++) {
        printf("Insira o nome da %da atividade complementar: ", i + 1);
        char nome[100] = {'\0'};
        scanf("\n%[^\n]", nome);
        printf("Insira a quantidade de horas da %da atividade complementar: ", i + 1);
        int horas = 0;
        scanf("%d", &horas);
        int last_id = atv_com_get_last_id(file);
        int id = last_id + 1;
        write_atividade_complementar(file, id, nome, horas);
        printf("\n");
    }
}

void menu_print_atv_com_options(int type) {
    switch (type) {
    case (1):
        printf("\n1. Ver atividades complementares\n");
        printf("2. Atualizar atividades complementares\n");
        printf("3. Cadastrar novas atividades complementares\n");
        printf("4. Deletar atividades complementares\n");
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

void menu_atv_com_search_by_name(FILE* file) {
    int count = count_line_breaks(file);
    int id = 0, horas = 0;
    char nome[100] = { '\0' }, nome_search[100] = { '\0' };
    printf(MSG_EXACT_SEARCH);
    printf("Sua pesquisa: ");
    scanf("\n%[^\n]", nome_search);
    fseek(file, 0, SEEK_SET);
    for (int i = 0; i < count; i++) {
        fscanf(file, ATV_COM_FORMAT_IN, &id, nome, &horas);
        if (strcmp(nome, nome_search) == 0) {
            AtividadeComplementar search_result = read_atividade_complementar(file, id);
            printf("Atividade complementar encontrada!\n");
            printf("Os dados da atividade complementar sao: ");
            print_atividade_complementar(search_result);
            return;
        } else {
            fseek(file, 2, SEEK_CUR);
        }
    }
    printf(ERR_NO_RESULT);
}

void menu_atv_com_search(FILE* file) {
    char menu_atv_com_search_nxt_act = '0';
    do {
        print_all_atv_com(file);
        menu_print_atv_com_options(2);
        scanf("\n%c", &menu_atv_com_search_nxt_act);
        switch (menu_atv_com_search_nxt_act) {
        case ('1'):
            menu_atv_com_search_by_name(file);
            break;
        case ('2'):
            break;
        default:
            printf(ERR_INVALID_CHARACTER);
        }
    } while (menu_atv_com_search_nxt_act != '2');
}

void menu_atv_com_update(FILE* file) {
    print_all_atv_com(file);
    printf("\nInsira o ID da atividade complementar que deseja atualizar: ");
    int atv_com_id_for_update = 0;
    scanf("%d", &atv_com_id_for_update);
    AtividadeComplementar at = read_atividade_complementar(file, atv_com_id_for_update);
    int horas = 0;
    char nome[100] = { '\0' };
    if (at.id != 0) {
        printf(MSG_SAME_UPDATE);
        printf("Nome atual: %s\n", at.nome);
        printf("Insira o novo nome: ");
        scanf("\n%[^\n]", nome);
        printf("Horas atuais: %d\n", at.horas);
        printf("Insira as novas horas: ");
        scanf("%d", &horas);
        update_atividade_complementar(file, atv_com_id_for_update, nome, horas);
    } else {
        printf(ERR_NO_RESULT);
    }
}

void menu_atv_com_delete(FILE* file) {
    print_all_atv_com(file);
    printf("Digite o ID da atividade complementar a ser deletada: ");
    int id_atv_com_delete = 0;
    scanf("%d", &id_atv_com_delete);
    delete_atividade_complementar(file, id_atv_com_delete);
}

void menu_atv_com(FILE* file) {
    char atv_com_next_action = '0';
    do {
        menu_print_atv_com_options(1);
        scanf("\n%c", &atv_com_next_action);
        switch (atv_com_next_action) {
        case ('1'):
            menu_atv_com_search(file);
            break;
        case ('2'):
            menu_atv_com_update(file);
            break;
        case ('3'):
            fill_atividade_complementar(file);
            break;
        case ('4'):
            menu_atv_com_delete(file);
            break;
        case ('5'):
            break;
        default:
            printf(ERR_INVALID_CHARACTER);
        }
    } while (atv_com_next_action != '5');
}


// --- ESTÁGIOS ---

void write_estagio(FILE* file, int id, char* nome, int horas) {
    fseek(file, 0, SEEK_END);
    fprintf(file, ESTAGIO_FORMAT_OUT, id, nome, horas);
}

Estagio read_estagio(FILE* file, int id_seek) {
    Estagio es;
    int id = 0, horas = 0;
    char nome[100] = { "\0" };
    int count = count_line_breaks(file);
    fseek(file, 0, SEEK_SET);
    for (int i = 0; i < count; i++) {
        fscanf(file, ESTAGIO_FORMAT_IN, &id, nome, &horas);
        es.id = id;
        strcpy(es.nome, nome);
        es.horas = horas;
        if (es.id == id_seek) {
            return es;
        } else {
            fseek(file, 2, SEEK_CUR);
        }
    }
    printf("ERRO: ID de estagio invalido.\n");
    Estagio erro = { 0, "\0", 0 };
    return erro;
}

void delete_estagio(FILE* file, int id_seek) {
    FILE* new_file = fopen("estagio_new.dat", "w+");
    int count = count_line_breaks(file);
    fseek(file, 0, SEEK_SET);
    int id = 0, horas = 0;
    char nome[100] = { '\0' };
    for (int i = 0; i < count; i++) {
        fscanf(file, ESTAGIO_FORMAT_IN, &id, nome, &horas);
        if (id != id_seek) {
            write_estagio(new_file, id, nome, horas);
        }
        fseek(file, 2, SEEK_CUR);
    }
    fclose(file);
    fclose(new_file);
    if (remove("estagio.dat") == 0 && rename("estagio_new.dat", "estagio.dat") == 0) {
        printf("Estagio deletado com sucesso!\n");
    } else {
        printf("Erro ao deletar estagio\n");
    }
    fopen("estagio.dat", "a+");
}

void update_estagio(FILE* file, int id_seek, char* nome, int horas) {
    delete_estagio(file, id_seek);
    write_estagio(file, id_seek, nome, horas);
    printf("Estagio atualizado com sucesso!\n");
}

void print_estagio(Estagio es) {
    printf("ID: %d, Nome: %s, %d horas\n", es.id, es.nome, es.horas);
}

void print_all_estagio(FILE* file) {
    int id = 0, horas = 0;
    char nome[100] = { "\0" };
    Estagio es;
    int count = count_line_breaks(file);
    printf("\n");
    fseek(file, 0, SEEK_SET);
    for (int i = 0; i < count; i++) {
        fscanf(file, ESTAGIO_FORMAT_IN, &id, nome, &horas);
        fseek(file, 2, SEEK_CUR);
        es.id = id;
        strcpy(es.nome, nome);
        es.horas = horas;
        print_estagio(es);
    }
}

int est_get_last_id(FILE* file) {
    fseek(file, 0, SEEK_SET);
    int id = 0, horas = 0;
    char nome[100] = { "\0" };
    int count = count_line_breaks(file);
    fseek(file, 0, SEEK_SET);
    int est_highest_id = 0;
    for (int i = 0; i < count; i++) {
        fscanf(file, ESTAGIO_FORMAT_IN, &id, nome, &horas);
        if (id > est_highest_id) {
            est_highest_id = id;
        }
        fseek(file, 2, SEEK_CUR);
    }
    return est_highest_id;
}

void fill_estagio(FILE* file) {
    printf("Quantos estagios voce quer preencher? ");
    int am_estagio = 0;
    scanf("%d", &am_estagio);
    for (int i = 0; i < am_estagio; i++) {
        printf("Insira o nome do %do estagio: ", i + 1);
        char nome[100] = { '\0' };
        scanf("\n%[^\n]", nome);
        printf("Insira a quantidade de horas do %do estagio: ", i + 1);
        int horas = 0;
        scanf("%d", &horas);
        int id = est_get_last_id(file) + 1;
        write_estagio(file, id, nome, horas);
        printf("\n");
    }
}

void menu_print_estagio_options(int type) {
    switch (type) {
    case (1):
        printf("\n1. Ver estagios\n");
        printf("2. Atualizar estagios\n");
        printf("3. Cadastrar novos estagios\n");
        printf("4. Deletar estagios\n");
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

void menu_estagio_search_by_name(FILE* file) {
    int count = count_line_breaks(file);
    int id = 0, horas = 0;
    char nome[100] = { '\0' }, nome_search[100] = { '\0' };
    printf(MSG_EXACT_SEARCH);
    printf("Sua pesquisa: ");
    scanf("\n%[^\n]", nome_search);
    fseek(file, 0, SEEK_SET);
    for (int i = 0; i < count; i++) {
        fscanf(file, ESTAGIO_FORMAT_IN, &id, nome, &horas);
        if (strcmp(nome, nome_search) == 0) {
            Estagio search_result = read_estagio(file, id);
            printf("Estagio encontrado!\n");
            printf("Os dados do estagio sao: ");
            print_estagio(search_result);
            return;
        } else {
            fseek(file, 2, SEEK_CUR);
        }
    }
    printf(ERR_NO_RESULT);
}

void menu_estagio_search(FILE* file) {
    char menu_estagio_search_nxt_act = '0';
    do {
        print_all_estagio(file);
        menu_print_estagio_options(2);
        scanf("\n%c", &menu_estagio_search_nxt_act);
        switch (menu_estagio_search_nxt_act) {
        case ('1'):
            menu_estagio_search_by_name(file);
            break;
        case ('2'):
            break;
        default:
            printf(ERR_INVALID_CHARACTER);
        }
    } while (menu_estagio_search_nxt_act != '2');
}

void menu_estagio_update(FILE* file) {
    print_all_estagio(file);
    printf("\nInsira o ID do estagio que deseja atualizar: ");
    int estagio_id_for_update = 0;
    scanf("%d", &estagio_id_for_update);
    Estagio es = read_estagio(file, estagio_id_for_update);
    int horas = 0;
    char nome[100] = { '\0' };
    if (es.id != 0) {
        printf(MSG_SAME_UPDATE);
        printf("Nome atual: %s\n", es.nome);
        printf("Insira o novo nome: ");
        scanf("\n%[^\n]", nome);
        printf("Horas atuais: %d\n", es.horas);
        printf("Insira as novas horas: ");
        scanf("%d", &horas);
        update_estagio(file, estagio_id_for_update, nome, horas);
    } else {
        printf(ERR_NO_RESULT);
    }
}

void menu_estagio_delete(FILE* file) {
    print_all_estagio(file);
    printf("Digite o ID do estagio a ser deletado: ");
    int id_estagio_delete = 0;
    scanf("%d", &id_estagio_delete);
    delete_estagio(file, id_estagio_delete);
}

void menu_estagio(FILE* file) {
    char estagio_next_action = '0';
    do {
        menu_print_estagio_options(1);
        scanf("\n%c", &estagio_next_action);
        switch (estagio_next_action) {
        case ('1'):
            menu_estagio_search(file);
            break;
        case ('2'):
            menu_estagio_update(file);
            break;
        case ('3'):
            fill_estagio(file);
            break;
        case ('4'):
            menu_estagio_delete(file);
            break;
        case ('5'):
            break;
        default:
            printf(ERR_INVALID_CHARACTER);
        }
    } while (estagio_next_action != '5');
}


// --- TCC ---

void write_tcc(FILE* file, int id, char* nome, char* orientador) {
    fseek(file, 0, SEEK_END);
    fprintf(file, TCC_FORMAT_OUT, id, nome, orientador);
}

TCC read_tcc(FILE* file, int id_seek) {
    TCC tc;
    int id = 0;
    char nome[100] = { "\0" }, orientador[100] = { '\0' };
    int count = count_line_breaks(file);
    fseek(file, 0, SEEK_SET);
    for (int i = 0; i < count; i++) {
        fscanf(file, TCC_FORMAT_IN, &id, nome, orientador);
        tc.id = id;
        strcpy(tc.nome, nome);
        strcpy(tc.orientador, orientador);
        if (tc.id == id_seek) {
            return tc;
        } else {
            fseek(file, 2, SEEK_CUR);
        }
    }
    printf("ERRO: ID de TCC invalido.\n");
    TCC erro = { 0, "\0", "\0"};
    return erro;
}

void delete_tcc(FILE* file, int id_seek) {
    FILE* new_file = fopen("tcc_new.dat", "w+");
    int count = count_line_breaks(file);
    fseek(file, 0, SEEK_SET);
    int id = 0;
    char nome[100] = { '\0' }, orientador[100] = { '\0' };
    for (int i = 0; i < count; i++) {
        fscanf(file, TCC_FORMAT_IN, &id, nome, orientador);
        if (id != id_seek) {
            write_tcc(new_file, id, nome, orientador);
        }
        fseek(file, 2, SEEK_CUR);
    }
    fclose(file);
    fclose(new_file);
    if (remove("tcc.dat") == 0 && rename("tcc_new.dat", "tcc.dat") == 0) {
        printf("TCC deletado com sucesso!\n");
    } else {
        printf("Erro ao deletar TCC\n");
    }
    fopen("tcc.dat", "a+");
}

void update_tcc(FILE* file, int id_seek, char* nome, char* orientador) {
    delete_tcc(file, id_seek);
    write_tcc(file, id_seek, nome, orientador);
    printf("TCC atualizado com sucesso!\n");
}

void print_tcc(TCC tcc) {
    printf("ID: %d, Nome: %s, Orientador: %s\n", tcc.id, tcc.nome, tcc.orientador);
}

void print_all_tcc(FILE* file) {
    int id = 0;
    char nome[100] = { "\0" }, orientador[100] = { '\0' };
    TCC tc;
    int count = count_line_breaks(file);
    printf("\n");
    fseek(file, 0, SEEK_SET);
    for (int i = 0; i < count; i++) {
        fscanf(file, TCC_FORMAT_IN, &id, nome, orientador);
        fseek(file, 2, SEEK_CUR);
        tc.id = id;
        strcpy(tc.nome, nome);
        strcpy(tc.orientador, orientador);
        print_tcc(tc);
    }
}

int tcc_get_last_id(FILE* file) {
    int id = 0;
    char nome[100] = { "\0" }, orientador[100] = {'\0'};
    int count = count_line_breaks(file);
    fseek(file, 0, SEEK_SET);
    int tcc_highest_id = 0;
    for (int i = 0; i < count; i++) {
        fscanf(file, TCC_FORMAT_IN, &id, nome, orientador);
        if (id > tcc_highest_id) {
            tcc_highest_id = id;
        }
        fseek(file, 2, SEEK_CUR);
    }
    return tcc_highest_id;
}

void fill_tcc(FILE* file) {
    for (int i = 0; i < tcc_info; i++) {
        printf("Insira o nome do seu TCC %d: ", i + 1);
        char nome[100] = { '\0' };
        scanf("\n%[^\n]", nome);
        printf("Insira o nome do seu orientador para o TCC %d: ", i + 1);
        char orientador[100] = { '\0' };
        scanf("\n%[^\n]", orientador);
        int id = tcc_get_last_id(file) + 1;
        write_tcc(file, id, nome, orientador);
    }
}

void menu_print_tcc_options(int type) {
    switch (type) {
    case (1):
        printf("\n1. Ver TCCs\n");
        printf("2. Atualizar TCCs\n");
        printf("3. Cadastrar novos TCCs\n");
        printf("4. Deletar TCCs\n");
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

void menu_tcc_search_by_name(FILE* file) {
    int count = count_line_breaks(file);
    int id = 0;
    char nome[100] = { '\0' }, orientador[100] = { '\0' }, nome_search[100] = { '\0' };
    printf(MSG_EXACT_SEARCH);
    printf("Sua pesquisa: ");
    scanf("\n%[^\n]", nome_search);
    fseek(file, 0, SEEK_SET);
    for (int i = 0; i < count; i++) {
        fscanf(file, TCC_FORMAT_IN, &id, nome, orientador);
        if (strcmp(nome, nome_search) == 0) {
            TCC search_result = read_tcc(file, id);
            printf("TCC encontrado!\n");
            printf("Os dados do TCC sao: ");
            print_tcc(search_result);
            return;
        } else {
            fseek(file, 2, SEEK_CUR);
        }
    }
    printf(ERR_NO_RESULT);
}

void menu_tcc_search(FILE* file) {
    char menu_tcc_search_nxt_act = '0';
    do {
        print_all_tcc(file);
        menu_print_tcc_options(2);
        scanf("\n%c", &menu_tcc_search_nxt_act);
        switch (menu_tcc_search_nxt_act) {
        case ('1'):
            menu_tcc_search_by_name(file);
            break;
        case ('2'):
            break;
        default:
            printf(ERR_INVALID_CHARACTER);
        }
    } while (menu_tcc_search_nxt_act != '2');
}

void menu_tcc_update(FILE* file) {
    print_all_tcc(file);
    printf("\nInsira o ID do TCC que deseja atualizar: ");
    int tcc_id_for_update = 0;
    scanf("%d", &tcc_id_for_update);
    TCC tc = read_tcc(file, tcc_id_for_update);
    char nome[100] = { '\0' }, orientador[100] = { '\0' };
    if (tc.id != 0) {
        printf(MSG_SAME_UPDATE);
        printf("Nome atual: %s\n", tc.nome);
        printf("Insira o novo nome: ");
        scanf("\n%[^\n]", nome);
        printf("Orientador atual: %s\n", tc.orientador);
        printf("Insira o novo orientador: ");
        scanf("\n%[^\n]", orientador);
        update_tcc(file, tcc_id_for_update, nome, orientador);
    } else {
        printf(ERR_NO_RESULT);
    }
}

void menu_tcc_delete(FILE* file) {
    print_all_tcc(file);
    printf("Digite o ID do TCC a ser deletado: ");
    int id_tcc_delete = 0;
    scanf("%d", &id_tcc_delete);
    delete_tcc(file, id_tcc_delete);
}

void menu_tcc(FILE* file) {
    char tcc_next_action = '0';
    do {
        menu_print_tcc_options(1);
        scanf("\n%c", &tcc_next_action);
        switch (tcc_next_action) {
        case ('1'):
            menu_tcc_search(file);
            break;
        case ('2'):
            menu_tcc_update(file);
            break;
        case ('3'):
            fill_tcc(file);
            break;
        case ('4'):
            menu_tcc_delete(file);
            break;
        case ('5'):
            break;
        default:
            printf(ERR_INVALID_CHARACTER);
        }
    } while (tcc_next_action != '5');
}