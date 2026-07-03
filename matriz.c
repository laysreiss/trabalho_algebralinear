#include "matriz.h"

Matriz* criarMatriz(int linhas, int colunas) {
    Matriz* novamat = (Matriz*) malloc(sizeof(Matriz));
    novamat->linhas = linhas;
    novamat->colunas = colunas;

    //alocando o ponteiro
    novamat->dados = (double**)malloc(linhas * sizeof(double*));

    int ind = 0;
    while(ind < linhas) {
        //zera tudo logo usando calloc
        novamat->dados[ind] = (double*)calloc(colunas, sizeof(double));
        ind++;
    }

    return novamat;
}

void liberarMatriz(Matriz *m)
{
    int cont = 0;
    for(; cont < m->linhas; cont++){
       free(m->dados[cont]);
    }

    free(m->dados); //libera vetor principal
    free(m);
}

Matriz* copiarMatriz(Matriz *original) {
    int qtdL = original->linhas;
    int qtdC = original->colunas;

    Matriz *mat_copia = criarMatriz(qtdL, qtdC);

    for (int linha_atual=0; linha_atual<qtdL; linha_atual++) {

        int col_atual = 0;
        while(col_atual < qtdC)
        {
            mat_copia->dados[linha_atual][col_atual] = original->dados[linha_atual][col_atual];
            col_atual++;
        }
    }
    return mat_copia;
}

void trocarLinhas(Matriz *m, int l1, int l2) {

    double *temporario = m->dados[l1];
    m->dados[l1] = m->dados[l2];

    m->dados[l2] = temporario;
}

void imprimirMatriz(Matriz *m)
{
    for (int x = 0; x < m->linhas; x++) {
        printf("  [ ");

        for (int y = 0; y < m->colunas; y++)
        {
            printf("%8.4f ", m->dados[x][y]);
        }

        printf("]\n");
    }
}

SistemaLinear* criarSistema(int num_equacoes, int num_variaveis) {
    SistemaLinear* novo_sist = (SistemaLinear*) malloc(sizeof(SistemaLinear));
    novo_sist->num_equacoes = num_equacoes;
    novo_sist->num_variaveis = num_variaveis;

    //bota +1 na coluna por causa da coluna do resultado (vetor b)
    novo_sist->aumentada = criarMatriz(num_equacoes, num_variaveis + 1);

    return novo_sist;
}

void liberarSistema(SistemaLinear *s) {
    int idx = 0;

    while(idx < s->num_variaveis){
        free(s->nomes_vars[idx]);
        idx++;
    }

    liberarMatriz(s->aumentada);
    free(s);
}

void imprimirSistema(SistemaLinear *s) {
    printf("\n  Matriz Aumentada [A | b]:\n  ");

    int c = 0;
    for(c = 0; c < s->num_variaveis; c++){
        if(s->nomes_vars[c] != NULL)
           printf("%9s", s->nomes_vars[c]);
        else
           printf("     x%d", c + 1);
    }

    printf("  |%8s\n", "b");
    printf("  ");

    for(int traco=0; traco <= s->num_variaveis + 1; traco++)
        printf("---------");

    printf("\n");

    for (int l = 0; l < s->num_equacoes; l++) {
        printf("  [ ");

        for (int col = 0; col <= s->num_variaveis; col++)
        {
            if (col == s->num_variaveis) {
                printf("| ");
            }
            printf("%7.3f ", s->aumentada->dados[l][col]);
        }
        printf("]\n");
    }
    printf("\n");
}