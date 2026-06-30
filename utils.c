#include <stdio.h>  // Incluído diretamente para garantir que EOF e FILE funcionem
#include "utils.h"

int tcc_info = 0;

const char* ERR_INVALID_CHARACTER = "\nVoce digitou um numero ou caracter invalido. Por favor, tente novamente.\n";
const char* ERR_INVALID_PRINT_TYPE = "\nSe voce esta vendo essa mensagem, houve um erro por parte do programador. Por favor, comunique isso a ele.\n";
const char* ERR_NO_RESULT = "\nEssa consulta nao retornou nenhum resultado. Certifique-se de que digitou corretamente.\n";
const char* MSG_EXACT_SEARCH = "\nAtencao: esse mecanismo de pesquisa e rudimentar e apenas encontra resultados se a consulta for exata.\nSe voce nao encontrar o que procura e tiver certeza de que existe, procure na listagem geral desse tipo.\n";
const char* MSG_SAME_UPDATE = "\nCaso nao queira atualizar algum dos dados, apenas insira o mesmo.\n";

int count_line_breaks(FILE* file) {
    fseek(file, 0, SEEK_SET);
    int count = 0, c = 0;
    while ((c = fgetc(file)) != EOF) {
        if (c == '\n') {
            count++;
        }
    }
    return count;
}