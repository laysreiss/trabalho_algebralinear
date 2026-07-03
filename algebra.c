#include "algebra.h"
#include <math.h>

//le o sistema quando o usuario prefere digitar as equacoes em vez de usar arquivo
//faz a mesma coisa que lerSistemaDeArquivo (arquivos.c), só que lendo do teclado
SistemaLinear* lerSistemaDoTeclado(void) {
    char *equacoes[MAX_EQUACOES];
    int qtd = 0;
    char linha[MAX_LINHA_ARQUIVO];

    printf("\n  Digite as equacoes uma por linha, pode ser em qualquer ordem.\n");
    printf("  Ex: 2y + 3x = 4   ou   -x + z = 1\n");
    printf("  Quando terminar digite 'fim' e aperta ENTER.\n\n");

    while (qtd < MAX_EQUACOES) {
        printf("  Equacao %d: ", qtd + 1);
        if (fgets(linha, sizeof(linha), stdin) == NULL) break;

        int tam = strlen(linha);
        while (tam > 0 && (linha[tam - 1] == '\n' || linha[tam - 1] == '\r')) {
            linha[tam - 1] = '\0';
            tam--;
        }

        if (tam == 0) continue;
        if (strcmp(linha, "fim") == 0 || strcmp(linha, "FIM") == 0) break;

        equacoes[qtd] = (char*) malloc(tam + 1);
        strcpy(equacoes[qtd], linha);
        qtd++;
    }

    if (qtd == 0) return NULL;

    char *vars[MAX_VARIAVEIS] = {NULL};
    int n_vars = extrairVariaveis(equacoes, qtd, vars);

    if (n_vars == 0) {
        for (int i = 0; i < qtd; i++) free(equacoes[i]);
        return NULL;
    }

    SistemaLinear *sist = criarSistema(qtd, n_vars);

    for (int i = 0; i < n_vars; i++) {
        sist->nomes_vars[i] = vars[i];
    }

    for (int i = 0; i < qtd; i++) {
        parseEquacao(equacoes[i], sist->aumentada->dados[i], sist->nomes_vars, n_vars);
        free(equacoes[i]);
    }

    return sist;
}

//coloca as variaveis em ordem alfabetica (x, y, z) na matriz, nao importa a
//ordem que a pessoa digitou as equacoes. faz isso trocando as colunas de
//lugar (bubble sort simples, comparando os nomes de duas em duas)
void ordenarVariaveisPorNome(SistemaLinear *s) {
    int n = s->num_variaveis;
    int linhas = s->aumentada->linhas;

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {

            //se o nome da variavel j for "maior" que o de j+1, troca as duas de lugar
            if (strcmp(s->nomes_vars[j], s->nomes_vars[j + 1]) > 0) {

                //troca o nome
                char *tmp_nome = s->nomes_vars[j];
                s->nomes_vars[j] = s->nomes_vars[j + 1];
                s->nomes_vars[j + 1] = tmp_nome;

                //troca a coluna inteira na matriz (linha por linha)
                for (int lin = 0; lin < linhas; lin++) {
                    double tmp_valor = s->aumentada->dados[lin][j];
                    s->aumentada->dados[lin][j] = s->aumentada->dados[lin][j + 1];
                    s->aumentada->dados[lin][j + 1] = tmp_valor;
                }
            }
        }
    }
}

//resolve o sistema usando escalonamento de Gauss (metodo que a gente viu em
//sala), deixando a matriz na forma reduzida (cada variavel isolada numa
//coluna). depois so olha o resultado pra saber se é SPD, SPI ou SI
void resolverSistemaGauss(SistemaLinear *s) {
    Matriz *m = copiarMatriz(s->aumentada); //trabalha numa copia pra nao estragar o sistema original
    int nlin = m->linhas;
    int nvars = s->num_variaveis;

    int pivo_da_coluna[MAX_VARIAVEIS];
    for (int i = 0; i < nvars; i++) pivo_da_coluna[i] = -1;

    int linha_atual = 0;

    for (int col = 0; col < nvars && linha_atual < nlin; col++) {

        //procura a linha com o maior numero (em modulo) nessa coluna, pra usar
        //como pivo (evita dividir por numero muito pequeno e dar erro de arredondamento)
        int melhor_linha = linha_atual;
        for (int lin = linha_atual + 1; lin < nlin; lin++) {
            if (fabs(m->dados[lin][col]) > fabs(m->dados[melhor_linha][col])) {
                melhor_linha = lin;
            }
        }

        //se nem o maior numero da coluna presta (é quase zero), essa coluna nao
        //tem pivo -> essa variavel vai ficar livre
        if (fabs(m->dados[melhor_linha][col]) < EPSILON) continue;

        trocarLinhas(m, linha_atual, melhor_linha);

        //divide a linha toda pelo pivo, pra ele virar 1
        double pivo = m->dados[linha_atual][col];
        for (int c = col; c < m->colunas; c++) {
            m->dados[linha_atual][c] = m->dados[linha_atual][c] / pivo;
        }

        //zera essa coluna em todas as outras linhas
        for (int lin = 0; lin < nlin; lin++) {
            if (lin == linha_atual) continue;

            double fator = m->dados[lin][col];
            if (fabs(fator) < EPSILON) continue;

            for (int c = col; c < m->colunas; c++) {
                m->dados[lin][c] = m->dados[lin][c] - fator * m->dados[linha_atual][c];
            }
        }

        pivo_da_coluna[col] = linha_atual;
        linha_atual++;
    }

    //depois de escalonar, ve se alguma linha ficou tipo "0 0 0 | numero diferente de 0"
    //isso quer dizer que a conta deu uma contradicao tipo 0 = 5, entao o sistema nao tem solucao
    int impossivel = 0;
    for (int lin = linha_atual; lin < nlin; lin++) {
        if (fabs(m->dados[lin][nvars]) > EPSILON) {
            impossivel = 1;
            break;
        }
    }

    printf("\n  Matriz apos escalonamento (forma reduzida):\n");
    imprimirMatriz(m);

    if (impossivel) {
        printf("\n  >> Sistema IMPOSSIVEL (SI). Nao existe solucao.\n");

    } else if (linha_atual == nvars) {
        //todo mundo virou pivo -> tem solucao unica pra cada variavel
        printf("\n  >> Sistema POSSIVEL e DETERMINADO (SPD). Solucao unica:\n\n");
        for (int v = 0; v < nvars; v++) {
            char *nome = s->nomes_vars[v] ? s->nomes_vars[v] : "?";
            printf("    %s = %.4f\n", nome, m->dados[pivo_da_coluna[v]][nvars]);
        }

    } else {
        //sobrou variavel sem pivo -> infinitas solucoes, precisa mostrar a
        //formula geral usando parametros (t, s, r, ...) pras variaveis livres
        printf("\n  Tipo: SPI (Sistema Possivel Indeterminado)\n");

        char *nomes_param[] = {"t", "s", "r", "u", "v", "w"};
        char parametro[MAX_VARIAVEIS][8];
        int cont_param = 0;

        for (int v = 0; v < nvars; v++) {
            if (pivo_da_coluna[v] == -1) {
                if (cont_param < 6) {
                    strcpy(parametro[v], nomes_param[cont_param]);
                } else {
                    sprintf(parametro[v], "t%d", cont_param + 1);
                }
                cont_param++;
            }
        }

        printf("\n  Variaveis livres:\n");
        for (int v = 0; v < nvars; v++) {
            if (pivo_da_coluna[v] == -1) {
                char *nome = s->nomes_vars[v] ? s->nomes_vars[v] : "?";
                printf("    %s = %s\n", nome, parametro[v]);
            }
        }

        //monta a expressao de cada variavel (as com pivo ficam em funcao dos
        //parametros livres, ex: x = 5 - t - s). guarda cada expressao pronta
        //num vetor de string pra poder usar de novo la embaixo no S = {...}
        char expressao[MAX_VARIAVEIS][256];

        printf("\n  Formula generica:\n");
        for (int v = 0; v < nvars; v++) {
            char *nome = s->nomes_vars[v] ? s->nomes_vars[v] : "?";

            if (pivo_da_coluna[v] == -1) {
                //variavel livre, a "formula" dela é o proprio parametro
                strcpy(expressao[v], parametro[v]);

            } else {
                int lin = pivo_da_coluna[v];
                char texto[256] = "";
                char numero[32];
                int tem_termo = 0;

                //monta os termos com as variaveis livres (ex: "- t", "+ 0.5*s")
                for (int v2 = 0; v2 < nvars; v2++) {
                    if (pivo_da_coluna[v2] == -1 && fabs(m->dados[lin][v2]) > EPSILON) {

                        double coef = -m->dados[lin][v2];
                        char sinal = (coef >= 0) ? '+' : '-';
                        double coef_abs = fabs(coef);
                        char termo[64];

                        if (fabs(coef_abs - 1.0) < 1e-6) {
                            //coeficiente 1, ninguem escreve "1t" na mao, so "t"
                            sprintf(termo, " %c %s", sinal, parametro[v2]);
                        } else {
                            if (fabs(coef_abs - round(coef_abs)) < 1e-6) {
                                sprintf(numero, "%.0f", round(coef_abs));
                            } else {
                                sprintf(numero, "%.4f", coef_abs);
                            }
                            sprintf(termo, " %c %s*%s", sinal, numero, parametro[v2]);
                        }

                        strcat(texto, termo);
                        tem_termo = 1;
                    }
                }

                //agora monta o numero fixo (o "b" daquela linha)
                double valor_fixo = m->dados[lin][nvars];
                if (fabs(valor_fixo - round(valor_fixo)) < 1e-6) {
                    sprintf(numero, "%.0f", round(valor_fixo));
                } else {
                    sprintf(numero, "%.4f", valor_fixo);
                }

                if (fabs(valor_fixo) < EPSILON && tem_termo) {
                    //se o numero fixo é zero e ja tem termo, nao precisa mostrar
                    //o "0" na frente, so tira o sinal de "+" do primeiro termo
                    char *p = texto;
                    while (*p == ' ') p++;
                    if (*p == '+') {
                        p++;
                        while (*p == ' ') p++;
                    }
                    strcpy(expressao[v], p);
                } else {
                    sprintf(expressao[v], "%s%s", numero, texto);
                }
            }

            printf("    %s = %s\n", nome, expressao[v]);
        }

        //conjunto solucao, na ordem certa das variaveis
        printf("\n  S = {(");
        for (int v = 0; v < nvars; v++) {
            printf("%s", expressao[v]);
            if (v < nvars - 1) printf(", ");
        }
        printf(")}\n");
    }

    liberarMatriz(m);
}

//pede pro usuario digitar os numeros de uma matriz, elemento por elemento
Matriz* lerMatrizTeclado(int linhas, int colunas) {
    Matriz *m = criarMatriz(linhas, colunas);

    printf("\n  Digite os elementos da matriz (%d linhas x %d colunas):\n", linhas, colunas);
    for (int lin = 0; lin < linhas; lin++) {
        for (int col = 0; col < colunas; col++) {
            printf("    elemento [%d][%d]: ", lin + 1, col + 1);
            scanf("%lf", &m->dados[lin][col]);
        }
    }

    //limpa o \n que fica no buffer depois do ultimo scanf, senao a proxima
    //leitura com fgets pega uma linha vazia
    while (getchar() != '\n' && !feof(stdin));

    return m;
}

//le uma transformacao linear escrita como formula, tipo T(x,y) = (y+2x, 3x-y)
//primeiro pergunta a ordem das variaveis (importante pra autovalor depois),
//e cada componente digitada vira uma linha da matriz
Matriz* lerTransformacaoFormula(void) {
    char linha_vars[256];

    printf("\n  Quais sao as variaveis do dominio, e em que ordem?\n");
    printf("  (essa ordem tem que bater com a ordem das componentes que voce vai digitar)\n");
    printf("  Ex: x y   ou   x y z\n");
    printf("  Variaveis: ");
    if (fgets(linha_vars, sizeof(linha_vars), stdin) == NULL) return NULL;

    char *vars[MAX_VARIAVEIS] = {NULL};
    int n_vars = 0;

    char *palavra = strtok(linha_vars, " \t\r\n");
    while (palavra != NULL && n_vars < MAX_VARIAVEIS) {
        vars[n_vars] = (char*) malloc(strlen(palavra) + 1);
        strcpy(vars[n_vars], palavra);
        n_vars++;
        palavra = strtok(NULL, " \t\r\n");
    }

    if (n_vars == 0) return NULL;

    printf("\n  Agora digite cada componente de T(...), na mesma ordem das variaveis.\n");
    printf("  Ex: se T(x,y) = (y + 2x, 3x - y), digite:\n");
    printf("      y + 2x\n      3x - y\n");
    printf("  Coeficiente em fracao tambem funciona (ex: 5/2 x).\n");
    printf("  Quando terminar digite 'fim'.\n\n");

    char *componentes[MAX_EQUACOES];
    int qtd = 0;
    char linha[MAX_LINHA_ARQUIVO];

    while (qtd < MAX_EQUACOES) {
        printf("  Componente %d: ", qtd + 1);
        if (fgets(linha, sizeof(linha), stdin) == NULL) break;

        int tam = strlen(linha);
        while (tam > 0 && (linha[tam - 1] == '\n' || linha[tam - 1] == '\r')) {
            linha[tam - 1] = '\0';
            tam--;
        }

        if (tam == 0) continue;
        if (strcmp(linha, "fim") == 0 || strcmp(linha, "FIM") == 0) break;

        //cola um "=0" no final pra poder usar o mesmo parseEquacao dos sistemas
        char *linha_pronta = (char*) malloc(tam + 4);
        sprintf(linha_pronta, "%s=0", linha);
        componentes[qtd] = linha_pronta;
        qtd++;
    }

    if (qtd == 0) {
        for (int i = 0; i < n_vars; i++) free(vars[i]);
        return NULL;
    }

    Matriz *T = criarMatriz(qtd, n_vars);
    double linha_num[MAX_VARIAVEIS + 1];

    for (int i = 0; i < qtd; i++) {
        parseEquacao(componentes[i], linha_num, vars, n_vars);
        for (int c = 0; c < n_vars; c++) {
            T->dados[i][c] = linha_num[c];
        }
        free(componentes[i]);
    }

    for (int i = 0; i < n_vars; i++) free(vars[i]);

    return T;
}

//calcula o posto de uma matriz (quantidade de linhas realmente independentes),
//escalonando ela parecido com o Gauss, so que mais simples (nao precisa resolver
//sistema, só contar quantas linhas nao ficam zeradas)
int calcularPosto(Matriz *m) {
    Matriz *copia = copiarMatriz(m);
    int posto = 0;

    for (int col = 0; col < copia->colunas && posto < copia->linhas; col++) {

        int melhor_linha = posto;
        for (int lin = posto + 1; lin < copia->linhas; lin++) {
            if (fabs(copia->dados[lin][col]) > fabs(copia->dados[melhor_linha][col])) {
                melhor_linha = lin;
            }
        }

        if (fabs(copia->dados[melhor_linha][col]) < EPSILON) continue;

        trocarLinhas(copia, posto, melhor_linha);

        for (int lin = posto + 1; lin < copia->linhas; lin++) {
            double fator = copia->dados[lin][col] / copia->dados[posto][col];
            if (fabs(fator) < EPSILON) continue;

            for (int c = col; c < copia->colunas; c++) {
                copia->dados[lin][c] = copia->dados[lin][c] - fator * copia->dados[posto][c];
            }
        }

        posto++;
    }

    liberarMatriz(copia);
    return posto;
}

//verifica se a transformacao T é injetora, sobrejetora e/ou bijetora usando
//o teorema do nucleo e da imagem: dim(dominio) = dim(nucleo) + dim(imagem)
void analisarTransformacao(Matriz *T) {
    int dominio = T->colunas;
    int contradominio = T->linhas;

    int posto = calcularPosto(T);
    int dim_nucleo = dominio - posto; //o que sobra depois de tirar o posto
    int dim_imagem = posto;

    printf("\n  Dimensao do dominio: %d\n", dominio);
    printf("  Dimensao do contradominio: %d\n", contradominio);
    printf("  Posto da matriz (dim. da Imagem): %d\n", dim_imagem);
    printf("  Dimensao do Nucleo: %d\n", dim_nucleo);

    int injetora = (dim_nucleo == 0);
    int sobrejetora = (dim_imagem == contradominio);

    printf("\n  Injetora?   %s\n", injetora ? "SIM" : "NAO");
    printf("  Sobrejetora? %s\n", sobrejetora ? "SIM" : "NAO");
    printf("  Bijetora?   %s\n", (injetora && sobrejetora) ? "SIM" : "NAO");
}

//verifica se um conjunto de vetores é LI/LD e se forma base do espaco. cada
//linha da matriz 'vetores' é um vetor do conjunto
void determinarBase(Matriz *vetores) {
    int qtd_vetores = vetores->linhas;
    int dimensao = vetores->colunas;
    int posto = calcularPosto(vetores);

    printf("\n  Quantidade de vetores no conjunto: %d\n", qtd_vetores);
    printf("  Espaco de referencia: R^%d\n", dimensao);
    printf("  Posto do conjunto (qtd. de vetores LI): %d\n", posto);

    if (posto < qtd_vetores) {
        printf("\n  >> O conjunto e LINEARMENTE DEPENDENTE (LD).\n");
    } else {
        printf("\n  >> O conjunto e LINEARMENTE INDEPENDENTE (LI).\n");
    }

    if (posto == dimensao && qtd_vetores == dimensao) {
        printf("  >> O conjunto FORMA UMA BASE de R^%d.\n", dimensao);
    } else if (posto == dimensao && qtd_vetores > dimensao) {
        printf("  >> O conjunto gera R^%d, mas tem vetores demais (nao e base minimal).\n", dimensao);
    } else {
        printf("  >> O conjunto NAO forma uma base de R^%d (gera um subespaco de dimensao %d).\n", dimensao, posto);
        printf("     Pra completar uma base faltaria %d vetor(es) LI.\n", dimensao - posto);
    }
}

//calcula os autovalores reais de uma matriz quadrada (ate ordem 3x3, que é
//o que a materia pede). preenche o vetor 'autovalores' e devolve quantos
//autovalores reais foram achados
int calcularAutovalores(Matriz *A, double *autovalores) {
    int n = A->linhas;

    if (n == 1) {
        autovalores[0] = A->dados[0][0];
        return 1;
    }

    if (n == 2) {
        //pro caso 2x2 tem formula direta (Bhaskara em cima do polinomio caracteristico)
        double a = A->dados[0][0];
        double b = A->dados[0][1];
        double c = A->dados[1][0];
        double d = A->dados[1][1];

        double traco = a + d;
        double det = a * d - b * c;
        double delta = traco * traco - 4 * det;

        if (delta < -EPSILON) {
            return 0; //delta negativo, nao tem raiz real (ex: matriz de rotacao)
        }
        if (delta < 0) delta = 0; //corrige arredondamento bem pertinho de zero

        double raiz = sqrt(delta);
        autovalores[0] = (traco + raiz) / 2;
        autovalores[1] = (traco - raiz) / 2;
        return 2;
    }

    if (n == 3) {
        //pra 3x3 o polinomio caracteristico é do 3 grau, e nao tem uma
        //formula tao simples quanto Bhaskara. entao a solucao aqui foi
        //testar varios valores de lambda num intervalo e ver onde o
        //polinomio troca de sinal - ali perto tem uma raiz, e da pra
        //achar ela certinho cortando o intervalo ao meio repetidas vezes
        //(bissecao)
        double a11 = A->dados[0][0], a12 = A->dados[0][1], a13 = A->dados[0][2];
        double a21 = A->dados[1][0], a22 = A->dados[1][1], a23 = A->dados[1][2];
        double a31 = A->dados[2][0], a32 = A->dados[2][1], a33 = A->dados[2][2];

        double traco = a11 + a22 + a33;
        double soma_menores = (a11*a22 - a12*a21) + (a11*a33 - a13*a31) + (a22*a33 - a23*a32);
        double det = a11*(a22*a33 - a23*a32) - a12*(a21*a33 - a23*a31) + a13*(a21*a32 - a22*a31);

        //polinomio: lambda^3 - traco*lambda^2 + soma_menores*lambda - det = 0
        double c3 = 1, c2 = -traco, c1 = soma_menores, c0 = -det;

        double limite = 1 + fabs(c2) + fabs(c1) + fabs(c0); //os autovalores nao passam disso
        int passos = 4000;
        double passo = (2.0 * limite) / passos;

        double raizes[3];
        int qtd_raizes = 0;

        double x_ant = -limite;
        double f_ant = c3*x_ant*x_ant*x_ant + c2*x_ant*x_ant + c1*x_ant + c0;

        for (int i = 1; i <= passos && qtd_raizes < 3; i++) {
            double x = -limite + i * passo;
            double f = c3*x*x*x + c2*x*x + c1*x + c0;

            if (fabs(f) < 1e-7) {
                raizes[qtd_raizes] = x;
                qtd_raizes++;

            } else if ((f_ant < 0 && f > 0) || (f_ant > 0 && f < 0)) {
                //mudou de sinal entre x_ant e x, entao tem raiz nesse pedacinho.
                //vai cortando esse pedacinho ao meio ate achar certinho
                double lo = x_ant, hi = x;
                for (int it = 0; it < 100; it++) {
                    double meio = (lo + hi) / 2;
                    double f_meio = c3*meio*meio*meio + c2*meio*meio + c1*meio + c0;
                    double f_lo = c3*lo*lo*lo + c2*lo*lo + c1*lo + c0;

                    if ((f_lo < 0 && f_meio > 0) || (f_lo > 0 && f_meio < 0)) {
                        hi = meio;
                    } else {
                        lo = meio;
                    }
                }
                raizes[qtd_raizes] = (lo + hi) / 2;
                qtd_raizes++;
            }

            x_ant = x;
            f_ant = f;
        }

        for (int i = 0; i < qtd_raizes; i++) autovalores[i] = raizes[i];
        return qtd_raizes;
    }

    return 0; //nao mexe com ordem maior que 3
}

//acha o autovetor de um autovalor, resolvendo (A - lambda*I)v = 0. é basicamente
//o mesmo escalonamento de Gauss, so que sem coluna de resultado (é tudo zero)
void imprimirAutovetor(Matriz *A, double lambda) {
    int n = A->linhas;

    Matriz *B = criarMatriz(n, n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            B->dados[i][j] = A->dados[i][j];
            if (i == j) B->dados[i][j] -= lambda;
        }
    }

    int pivo_da_coluna[3];
    for (int i = 0; i < n; i++) pivo_da_coluna[i] = -1;

    int linha_atual = 0;
    for (int col = 0; col < n && linha_atual < n; col++) {

        int melhor_linha = linha_atual;
        for (int lin = linha_atual + 1; lin < n; lin++) {
            if (fabs(B->dados[lin][col]) > fabs(B->dados[melhor_linha][col])) {
                melhor_linha = lin;
            }
        }
        if (fabs(B->dados[melhor_linha][col]) < 1e-6) continue;

        trocarLinhas(B, linha_atual, melhor_linha);

        double pivo = B->dados[linha_atual][col];
        for (int c = col; c < n; c++) B->dados[linha_atual][c] /= pivo;

        for (int lin = 0; lin < n; lin++) {
            if (lin == linha_atual) continue;
            double fator = B->dados[lin][col];
            if (fabs(fator) < 1e-9) continue;
            for (int c = col; c < n; c++) {
                B->dados[lin][c] -= fator * B->dados[linha_atual][c];
            }
        }

        pivo_da_coluna[col] = linha_atual;
        linha_atual++;
    }

    //acha a primeira variavel que nao virou pivo (essa é a variavel livre do autovetor)
    int livre = -1;
    for (int i = 0; i < n; i++) {
        if (pivo_da_coluna[i] == -1) {
            livre = i;
            break;
        }
    }

    if (livre == -1) {
        printf("      (confere o arredondamento do autovalor)\n");
        liberarMatriz(B);
        return;
    }

    //fixa a variavel livre em 1 (qualquer multiplo do autovetor tambem é
    //autovetor, entao só escolhe 1 pra ter um valor pra mostrar)
    double v[3] = {0, 0, 0};
    v[livre] = 1;

    for (int i = 0; i < n; i++) {
        if (pivo_da_coluna[i] != -1) {
            v[i] = -B->dados[pivo_da_coluna[i]][livre];
        }
        if (fabs(v[i]) < 1e-9) v[i] = 0; //tira o "-0.0000" feio
    }

    printf("      Autovetor: (");
    for (int i = 0; i < n; i++) {
        printf("%.4f", v[i]);
        if (i < n - 1) printf(", ");
    }
    printf(")\n");

    liberarMatriz(B);
}

//junta as duas contas de cima: acha os autovalores e, pra cada um, mostra o autovetor
void calcularAutovaloresEVetores(Matriz *A) {
    int n = A->linhas;

    if (n != A->colunas) {
        printf("\n  Erro: a matriz precisa ser quadrada.\n");
        return;
    }
    if (n > 3) {
        printf("\n  Este programa calcula autovalores so ate ordem 3x3.\n");
        return;
    }

    double autov[3];
    int qtd = calcularAutovalores(A, autov);

    if (qtd == 0) {
        printf("\n  Nao existem autovalores reais para essa matriz.\n");
        return;
    }

    //coloca do maior pro menor so pra ficar mais organizado na tela (bubble sort)
    for (int i = 0; i < qtd - 1; i++) {
        for (int j = 0; j < qtd - 1 - i; j++) {
            if (autov[j] < autov[j + 1]) {
                double tmp = autov[j];
                autov[j] = autov[j + 1];
                autov[j + 1] = tmp;
            }
        }
    }

    for (int i = 0; i < qtd; i++) {
        if (i > 0 && fabs(autov[i] - autov[i - 1]) < 1e-6) {
            printf("\n  Autovalor %d: %.4f  (mesma raiz repetida)\n", i + 1, autov[i]);
        } else {
            printf("\n  Autovalor %d: %.4f\n", i + 1, autov[i]);
        }
        imprimirAutovetor(A, autov[i]);
    }
}

//diz se a matriz é diagonalizavel em R. regra usada: se tem 'n' autovalores
//reais e todos diferentes entre si, entao é diagonalizavel (autovalores
//distintos sempre garantem isso). se tiver autovalor repetido, o programa
//nao arrisca dizer se é ou nao, porque precisaria checar a multiplicidade
//geometrica, que fica complicado demais pro que foi pedido
void diagonalizarMatriz(Matriz *A) {
    int n = A->linhas;

    if (n != A->colunas) {
        printf("\n  Erro: a matriz precisa ser quadrada.\n");
        return;
    }
    if (n > 3) {
        printf("\n  Esse programa verifica diagonalização so ate ordem 3x3.\n");
        return;
    }

    double autov[3];
    int qtd = calcularAutovalores(A, autov);

    if (qtd < n) {
        printf("\n  >> A matriz não e diagonalizável em R (nao tem %d autovalores reais).\n", n);
        return;
    }

    int tem_repetido = 0;
    for (int i = 0; i < qtd && !tem_repetido; i++) {
        for (int j = i + 1; j < qtd; j++) {
            if (fabs(autov[i] - autov[j]) < 1e-6) {
                tem_repetido = 1;
                break;
            }
        }
    }

    if (tem_repetido) {
        printf("\n  >> A matriz tem autovalor repetido, esse programa nao verifica multiplicidade\n");
        printf("     geometrica entao nao da pra garantir diagonalizacao nesse caso.\n");
        return;
    }

    printf("\n  >> A matriz E DIAGONALIZAVEL em R (autovalores reais e distintos).\n");
    printf("  Matriz diagonal D:\n");

    Matriz *D = criarMatriz(n, n);
    for (int i = 0; i < n; i++) D->dados[i][i] = autov[i];
    imprimirMatriz(D);
    liberarMatriz(D);
}