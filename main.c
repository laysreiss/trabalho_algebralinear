#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "matriz.h"
#include "arquivos.h"
#include "algebra.h"

int exibirMenuPrincipal() {
    //Ponteiros de char com os símbolos UTF-8 diretos (ajuda)
    const char* cantoSupEsq = "╔";
    const char* cantoSupDir = "╗";
    const char* cantoInfEsq = "╚";
    const char* cantoInfDir = "╝";
    const char* horizontal  = "═";
    const char* vertical    = "║";

    //Largura da tela
    int largura = 64;

    int i;

    //Limpa a tela
    system("clear");

    //DESENHO DA PARTE DE CIMA
    printf("%s", cantoSupEsq);
    for(i = 0; i < largura; i++) {
        printf("%s", horizontal);
    }
    printf("%s\n", cantoSupDir);

    // DESENHO DA TABELA
    int opcao;
    printf("%s               Sistema ÁLGEBRA LINEAR - for ATP2                %s\n", vertical, vertical);
    printf("%s================================================================%s\n", vertical, vertical);
    printf("%s                                                                %s\n", vertical, vertical);
    printf("%s [1] Carregar Sistema (.txt) e Resolver (Gauss)                 %s\n", vertical, vertical);
    printf("%s [2] Verificação de Injetividade/Sobrejetividade/Bijetividade   %s\n", vertical, vertical);
    printf("%s [3] Determinação de Bases                                      %s\n", vertical, vertical);
    printf("%s [4] Cálculo de Autovalores e Autovetores                       %s\n", vertical, vertical);
    printf("%s [5] Diagonalização de Matrizes                                 %s\n", vertical, vertical);
    printf("%s [0] Sair do programa                                           %s\n", vertical, vertical);
    printf("%s                                                                %s\n", vertical, vertical);

    //DESENHO DA PARTE DE BAIXO
    printf("%s", cantoInfEsq);
    for(i = 0; i < largura; i++) {
        printf("%s", horizontal);
    }
    printf("%s\n", cantoInfDir);

    printf("Escolha sua opção: ");

    if (scanf("%d", &opcao) != 1) {
        //Bloqueia se o usuário digitar uma letra (Ajuda)
        while (getchar() != '\n');
        return 0;
    }
    return opcao;
}

//Caixinha de cabeçalho igual a do menu principal, só que pra cada opção
void exibirCabecalho(const char* titulo) {
    const char* cantoSupEsq = "╔";
    const char* cantoSupDir = "╗";
    const char* cantoInfEsq = "╚";
    const char* cantoInfDir = "╝";
    const char* horizontal  = "═";
    const char* vertical    = "║";

    int largura = 64;
    int i;

    printf("%s", cantoSupEsq);
    for (i = 0; i < largura; i++) printf("%s", horizontal);
    printf("%s\n", cantoSupDir);

    int tam = (int) strlen(titulo);
    int espaco_esq = (largura - tam) / 2;
    if (espaco_esq < 0) espaco_esq = 0;
    int espaco_dir = largura - tam - espaco_esq;
    if (espaco_dir < 0) espaco_dir = 0;

    printf("%s", vertical);
    for (i = 0; i < espaco_esq; i++) printf(" ");
    printf("%s", titulo);
    for (i = 0; i < espaco_dir; i++) printf(" ");
    printf("%s\n", vertical);

    printf("%s", cantoInfEsq);
    for (i = 0; i < largura; i++) printf("%s", horizontal);
    printf("%s\n", cantoInfDir);
}

// Nova função para desenhar a caixa em volta das opções do submenu
void exibirCaixaOpcoes(const char* linhas[], int num_linhas) {
    const char* cantoSupEsq = "╔";
    const char* cantoSupDir = "╗";
    const char* cantoInfEsq = "╚";
    const char* cantoInfDir = "╝";
    const char* horizontal  = "═";
    const char* vertical    = "║";
    int largura = 64;
    int i, j;

    printf("\n%s", cantoSupEsq);
    for (i = 0; i < largura; i++) printf("%s", horizontal);
    printf("%s\n", cantoSupDir);

    for (i = 0; i < num_linhas; i++) {
        printf("%s%s%s\n", vertical, linhas[i], vertical);
    }

    printf("%s", cantoInfEsq);
    for (i = 0; i < largura; i++) printf("%s", horizontal);
    printf("%s\n", cantoInfDir);
}

int main() {
    int opcao;
    char caminho_arquivo[256];
    SistemaLinear *sistema;

    do {
        opcao = exibirMenuPrincipal();

        switch (opcao) {
            case 1: {
                exibirCabecalho("CARREGAR SISTEMA E RESOLVER (GAUSS)");
                int subopcao;

                // Textos já com espaçamento formatado para 64 caracteres
                const char* opc1[] = {
                    "  Como deseja informar o sistema?                               ",
                    "  [1] Ler de um arquivo .txt                                    ",
                    "  [2] Digitar as equações pelo teclado                          "
                };
                exibirCaixaOpcoes(opc1, 3);

                printf("  Opção: ");
                scanf("%d", &subopcao);
                { int _c; while ((_c = getchar()) != '\n' && _c != EOF); }

                if (subopcao != 1 && subopcao != 2) {
                    printf("\nOpcao invalida! Escolha 1 ou 2.\n");
                    break;
                }

                if (subopcao == 1) {
                    printf("\n--->>> Escreva o nome ou caminho completo do arquivo .txt: ");
                    fgets(caminho_arquivo, sizeof(caminho_arquivo), stdin);
                    {
                        int tam = (int) strlen(caminho_arquivo);
                        while (tam > 0 && (caminho_arquivo[tam-1] == '\n' || caminho_arquivo[tam-1] == '\r')) {
                            caminho_arquivo[tam-1] = '\0';
                            tam--;
                        }
                    }
                    sistema = lerSistemaDeArquivo(caminho_arquivo);
                } else {
                    sistema = lerSistemaDoTeclado();
                }

                if (sistema == NULL) {
                    printf("\nNão foi possivel carregar o sistema!\n");
                    break;
                }

                ordenarVariaveisPorNome(sistema);

                printf("\nSistema carregado com SUCESSO!\n");
                imprimirSistema(sistema);
                resolverSistemaGauss(sistema);
                liberarSistema(sistema);
                break;
            }

            case 2: {
                exibirCabecalho("INJETIVIDADE / SOBREJETIVIDADE / BIJETIVIDADE");
                int subopcao;

                const char* opc2[] = {
                    "  Como deseja informar T?                                       ",
                    "  [1] Por formula, ex: T(x,y) = (y+2x, 3x-y)                    ",
                    "  [2] Digitando a matriz numerica direto                        "
                };
                exibirCaixaOpcoes(opc2, 3);

                printf("  Opção: ");
                scanf("%d", &subopcao);
                { int _c; while ((_c = getchar()) != '\n' && _c != EOF); }

                if (subopcao != 1 && subopcao != 2) {
                    printf("\nOpcao invalida! Escolha 1 ou 2.\n");
                    break;
                }

                Matriz *T;
                if (subopcao == 1) {
                    T = lerTransformacaoFormula();
                    if (T == NULL) {
                        printf("\nNão foi possivel ler a transformação.\n");
                        break;
                    }
                } else {
                    int m, n;
                    printf("  Dimensão do dominio (n): ");
                    scanf("%d", &n);
                    printf("  Dimensão do contradominio (m): ");
                    scanf("%d", &m);
                    T = lerMatrizTeclado(m, n);
                }

                analisarTransformacao(T);
                liberarMatriz(T);
                break;
            }

            case 3: {
                exibirCabecalho("DETERMINACAO DE BASES");
                int qtd, dim;

                const char* opc3[] = {
                    "  --->>> Determinação de bases                                  "
                };
                exibirCaixaOpcoes(opc3, 1);

                printf("  Quantos vetores tem o conjunto? ");
                scanf("%d", &qtd);
                printf("  Dimensão de cada vetor (R^?): ");
                scanf("%d", &dim);

                Matriz *vetores = lerMatrizTeclado(qtd, dim);
                determinarBase(vetores);
                liberarMatriz(vetores);
                break;
            }

            case 4: {
                exibirCabecalho(" CALCULO DE AUTOVALORES E AUTOVETORES ");
                int subopcao;

                const char* opc4[] = {
                    "  Como deseja informar a matriz/transformação?                  ",
                    "  [1] Por formula, ex: T(x,y) = (3x - 5/2 y, 1/2 y)             ",
                    "  [2] Digitando a matriz numerica direto                        "
                };
                exibirCaixaOpcoes(opc4, 3);

                printf("  Opção: ");
                scanf("%d", &subopcao);
                { int _c; while ((_c = getchar()) != '\n' && _c != EOF); }

                if (subopcao != 1 && subopcao != 2) {
                    printf("\nOpcao invalida! Escolha 1 ou 2.\n");
                    break;
                }

                Matriz *A;
                if (subopcao == 1) {
                    A = lerTransformacaoFormula();
                    if (A == NULL) {
                        printf("\nNão foi possivel ler a transformação.\n");
                        break;
                    }
                    if (A->linhas != A->colunas) {
                        printf("\nA transformação precisa ter o mesmo número de componentes e de variaveis (matriz quadrada).\n");
                        liberarMatriz(A);
                        break;
                    }
                } else {
                    int ordem;
                    printf("  Ordem da matriz quadrada (ate 3): ");
                    scanf("%d", &ordem);
                    A = lerMatrizTeclado(ordem, ordem);
                }

                calcularAutovaloresEVetores(A);
                liberarMatriz(A);
                break;
            }

            case 5: {
                exibirCabecalho("DIAGONALIZACAO DE MATRIZES");
                int subopcao;

                const char* opc5[] = {
                    "  Como deseja informar a matriz/transformação?                  ",
                    "  [1] Por formula, ex: T(x,y) = (3x - 5/2 y, 1/2 y)             ",
                    "  [2] Digitando a matriz numerica direto                        "
                };
                exibirCaixaOpcoes(opc5, 3);

                printf("  Opção: ");
                scanf("%d", &subopcao);
                { int _c; while ((_c = getchar()) != '\n' && _c != EOF); }

                if (subopcao != 1 && subopcao != 2) {
                    printf("\nOpcao invalida! Escolha 1 ou 2.\n");
                    break;
                }

                Matriz *A;
                if (subopcao == 1) {
                    A = lerTransformacaoFormula();
                    if (A == NULL) {
                        printf("\nNão foi possivel ler a transformação.\n");
                        break;
                    }
                    if (A->linhas != A->colunas) {
                        printf("\nA transformação precisa ter o mesmo número de componentes e de variaveis (matriz quadrada).\n");
                        liberarMatriz(A);
                        break;
                    }
                } else {
                    int ordem;
                    printf("  Ordem da matriz quadrada (até 3): ");
                    scanf("%d", &ordem);
                    A = lerMatrizTeclado(ordem, ordem);
                }

                diagonalizarMatriz(A);
                liberarMatriz(A);
                break;
            }
            case 0:
                printf("\nSaindo do Sistema... \n");
                break;
            default:
                printf("\n!!ERROr!! Opção não funcional. Tenta de novo!\n");
        }

        // Trava para o usuário conseguir ler o resultado antes de limpar a tela
        if (opcao != 0) {
            printf("\nAperta ENTER pra voltar pro menu principal... \n");

            { int _c; while ((_c = getchar()) != '\n' && _c != EOF); }
        }

    } while (opcao != 0);

    return 0;
}