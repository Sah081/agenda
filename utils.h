#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>

// Variável Global Declarada para os outros arquivos
extern int tcc_info;

// Mensagens globais do sistema
extern const char* ERR_INVALID_CHARACTER;
extern const char* ERR_INVALID_PRINT_TYPE;
extern const char* ERR_NO_RESULT;
extern const char* MSG_EXACT_SEARCH;
extern const char* MSG_SAME_UPDATE;

// Funções auxiliares
int count_line_breaks(FILE* file);

#endif