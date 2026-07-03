#ifndef ARQUIVOS_H
#define ARQUIVOS_H

#include "matriz.h"

//tamanho maximo da linha lida do txt
#define MAX_LINHA_ARQUIVO 512

SistemaLinear* lerSistemaDeArquivo(char *caminho_arquivo);

FILE* abrirArquivoBuscando(const char *nome_digitado, char *caminho_encontrado);

int extrairVariaveis(char **linhas, int num_linhas, char **variaveis);

int parseEquacao(char *equacao, double *linha_matriz, char **variaveis, int num_variaveis);

int encontrarVariavel(char **variaveis, int num_variaveis, char *nome);

double converterCoeficiente(char *texto);

#endif