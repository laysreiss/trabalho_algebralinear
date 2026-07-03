#ifndef ALGEBRA_H
#define ALGEBRA_H

#include "matriz.h"
#include "arquivos.h"



//Entrada de sistema pelo teclado (equações digitadas)
SistemaLinear* lerSistemaDoTeclado(void);

//Resolução de sistemas lineares (Gauss-Jordan)
void resolverSistemaGauss(SistemaLinear *s);

void ordenarVariaveisPorNome(SistemaLinear *s);

// Entrada de matriz genérica pelo teclado
Matriz* lerMatrizTeclado(int linhas, int colunas);

//Entrada de transformação linear por FORMULA, ex: T(x,y) = (y+2x, 3x-y)
Matriz* lerTransformacaoFormula(void);

// Posto (rank) de uma matriz
int calcularPosto(Matriz *m);

// Injetividade / Sobrejetividade / Bijetividade
void analisarTransformacao(Matriz *T);

// Determinação de bases
void determinarBase(Matriz *vetores);

//Autovalores / Autovetores
int calcularAutovalores(Matriz *A, double *autovalores);
void imprimirAutovetor(Matriz *A, double lambda);
void calcularAutovaloresEVetores(Matriz *A);

// diagonalizaçao
void diagonalizarMatriz(Matriz *A);

#endif
