#ifndef MATRIZ_H
#define MATRIZ_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#define MAX_VARIAVEIS 26
#define MAX_EQUACOES 100
#define MAX_VAR_NOME 32
#define EPSILON 1e-9 // Usei pra evitar erro de arredondamento (Ajuda)

typedef struct {
    int linhas;
    int colunas;
    double **dados; 
} Matriz;

typedef struct {
    int num_variaveis;
    int num_equacoes;
    char *nomes_vars[MAX_VARIAVEIS];
    Matriz *aumentada;
} SistemaLinear;


//FUNÇÕES
Matriz* criarMatriz(int linhas, int colunas);

void liberarMatriz(Matriz *m);

Matriz* copiarMatriz(Matriz *original);

void trocarLinhas(Matriz *m, int linha1, int linha2);

void imprimirMatriz(Matriz *m);

SistemaLinear* criarSistema(int num_equacoes, int num_variaveis);

void liberarSistema(SistemaLinear *s);

void imprimirSistema(SistemaLinear *s);

#endif