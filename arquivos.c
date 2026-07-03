#include "arquivos.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//Converte um texto numerico simples OU em formato de fracao (ex: "5/2") pra double.
//Isso é usado tanto nos coeficientes quanto no termo independente (depois do "="),
//porque a prova usa coeficientes em fração (ex: 3x - 5/2 y).
double converterCoeficiente(char *texto) {
    char *barra = strchr(texto, '/');
    if (barra != NULL) {
        char numerador[50], denominador[50];
        int tam_num = (int)(barra - texto);

        strncpy(numerador, texto, tam_num);
        numerador[tam_num] = '\0';
        strcpy(denominador, barra + 1);

        double num = atof(numerador);
        double den = atof(denominador);

        if (den == 0.0) return 0.0; // evita divisao por zero
        return num / den;
    }
    return atof(texto);
}

//Função auxiliar pra achar a coluna da variavel
int encontrarVariavel(char **variaveis, int num_variaveis, char *nome) {
    for (int i = 0; i < num_variaveis; i++) {
        if (variaveis[i] != NULL && strcmp(variaveis[i], nome) == 0) {
            return i;
        }
    }
    return -1;
}

//Primeira passagem: descobre o nome de todas as variaveis pra saber o tamanho da matriz
int extrairVariaveis(char **linhas, int num_linhas, char **variaveis) {
    int qtd_vars = 0;

    for (int i = 0; i < num_linhas; i++) {
        char *linha = linhas[i];
        int tam = strlen(linha);

        //Acha onde ta o sinal de igual
        int pos_igual = 0;
        while (linha[pos_igual] != '=' && pos_igual < tam) {
            pos_igual++;
        }

        //Procura letras antes do sinal de igual
        for (int j = 0; j < pos_igual; j++) {
            //Se for uma letra (inicio de uma variavel)
            if ((linha[j] >= 'a' && linha[j] <= 'z') || (linha[j] >= 'A' && linha[j] <= 'Z')) {

                char nome_temp[30];
                int pos_nome = 0;

                nome_temp[pos_nome++] = linha[j];

                //Pega o resto do nome da variavel (pode ter numero
                while (j + 1 < pos_igual &&
                      ((linha[j+1] >= 'a' && linha[j+1] <= 'z') ||
                       (linha[j+1] >= '0' && linha[j+1] <= '9'))) {
                    j++;
                    nome_temp[pos_nome++] = linha[j];
                }
                nome_temp[pos_nome] = '\0';

                //cadastra
                if (encontrarVariavel(variaveis, qtd_vars, nome_temp) == -1) {
                    variaveis[qtd_vars] = (char*)malloc(strlen(nome_temp) + 1);
                    strcpy(variaveis[qtd_vars], nome_temp);
                    qtd_vars++;
                }
            }
        }
    }
    return qtd_vars;
}

//Segunda passagem: le os numeros
int parseEquacao(char *equacao, double *linha_matriz, char **variaveis, int num_variaveis) {
    int tam = strlen(equacao);

    //Zera a linha inteira da matriz primeiro
    for (int i = 0; i <= num_variaveis; i++) {
        linha_matriz[i] = 0.0;
    }

    int pos_igual = 0;
    while (equacao[pos_igual] != '=' && pos_igual < tam) pos_igual++;

    if (pos_igual == tam) return 0; // linha invalida sem igual

    //Pega o termo independente (aceita fracao tipo "5/2" tambem)
    {
        int pos_rhs = pos_igual + 1;
        while (equacao[pos_rhs] == ' ') pos_rhs++;

        int sinal_rhs = 1;
        if (equacao[pos_rhs] == '-') { sinal_rhs = -1; pos_rhs++; }
        else if (equacao[pos_rhs] == '+') { pos_rhs++; }

        char buffer_rhs[50];
        int pos_b = 0;
        while (pos_rhs < tam &&
              ((equacao[pos_rhs] >= '0' && equacao[pos_rhs] <= '9') ||
                equacao[pos_rhs] == '.' || equacao[pos_rhs] == '/')) {
            buffer_rhs[pos_b++] = equacao[pos_rhs];
            pos_rhs++;
        }
        buffer_rhs[pos_b] = '\0';

        linha_matriz[num_variaveis] = sinal_rhs * converterCoeficiente(buffer_rhs);
    }

    int sinal = 1;
    char buffer_numero[50];
    int pos_num = 0;

    //Vai lendo caractere por caractere ate o igual
    for (int i = 0; i < pos_igual; i++) {
        char c = equacao[i];

        if (c == ' ') continue;

        if (c == '+') {
            sinal = 1;
        } else if (c == '-') {
            sinal = -1;
        }
        else if ((c >= '0' && c <= '9') || c == '.' || c == '/') {
            //vai guardando o numero (aceita fracao tipo 5/2)
            buffer_numero[pos_num++] = c;
        }
        else if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) {

            buffer_numero[pos_num] = '\0';

            double valor_coeficiente = 1.0; // se nao tiver numero antes, eh 1 (ex: "x" = 1x)
            if (pos_num > 0) {
                valor_coeficiente = converterCoeficiente(buffer_numero);
            }
            valor_coeficiente = valor_coeficiente * sinal;

            pos_num = 0; //eseta o buffer pro proximo numero

            //le o nome da variavel completa
            char nome_var[30];
            int pos_var = 0;
            nome_var[pos_var++] = c;

            while (i + 1 < pos_igual &&
                  ((equacao[i+1] >= 'a' && equacao[i+1] <= 'z') ||
                   (equacao[i+1] >= '0' && equacao[i+1] <= '9'))) {
                i++;
                nome_var[pos_var++] = equacao[i];
            }
            nome_var[pos_var] = '\0';

            //Joga o numero na coluna certa da matriz
            int coluna = encontrarVariavel(variaveis, num_variaveis, nome_var);
            if (coluna != -1) {
                linha_matriz[coluna] = linha_matriz[coluna] + valor_coeficiente;
            }

            sinal = 1;
        }
    }
    return 1;
}

//Tenta abrir o arquivo do jeito que foi digitado. Se for so um nome (sem
//caminho/pasta na frente) e nao encontrar no lugar onde o programa esta
//rodando, procura tambem nas pastas mais comuns do usuario (Desktop,
//Documentos, Downloads), pra nao depender de colocar o .txt numa pasta
//especifica do projeto.
FILE* abrirArquivoBuscando(const char *nome_digitado, char *caminho_encontrado) {
    FILE *arq = fopen(nome_digitado, "r");
    if (arq != NULL) {
        strcpy(caminho_encontrado, nome_digitado);
        return arq;
    }

    //se o usuario ja digitou um caminho (tem barra ou contrabarra), nao tem
    //mais o que tentar - o caminho dado que esta errado
    if (strchr(nome_digitado, '/') != NULL || strchr(nome_digitado, '\\') != NULL) {
        return NULL;
    }

    char *home = getenv("HOME");           //Linux/Mac
    if (home == NULL) home = getenv("USERPROFILE"); //Windows

    if (home == NULL) return NULL;

    const char *subpastas[] = {
        "Desktop", "Área de Trabalho", "Documents", "Documentos", "Downloads"
    };
    int qtd_subpastas = (int)(sizeof(subpastas) / sizeof(subpastas[0]));

    for (int i = 0; i < qtd_subpastas; i++) {
        char tentativa[600];
        snprintf(tentativa, sizeof(tentativa), "%s/%s/%s", home, subpastas[i], nome_digitado);

        arq = fopen(tentativa, "r");
        if (arq != NULL) {
            strcpy(caminho_encontrado, tentativa);
            return arq;
        }
    }

    return NULL;
}

//Abre o arquivo
SistemaLinear* lerSistemaDeArquivo(char *caminho_arquivo) {
    char caminho_real[600];
    FILE *arq = abrirArquivoBuscando(caminho_arquivo, caminho_real);

    if (arq == NULL) {
        printf("\nErro: nao encontrei o arquivo '%s'.\n", caminho_arquivo);
        printf("Dica: digite o caminho completo (ex: C:\\Users\\voce\\Desktop\\sistema.txt\n");
        printf("ou /home/voce/Desktop/sistema.txt), ou coloque o arquivo na pasta\n");
        printf("Desktop, Documentos ou Downloads e digite so o nome do arquivo.\n");
        return NULL;
    }

    if (strcmp(caminho_real, caminho_arquivo) != 0) {
        printf("\n(Arquivo encontrado em: %s)\n", caminho_real);
    }

    char *vetor_equacoes[100];
    int qtd_eq = 0;
    char linha_lida[512];

    while (fgets(linha_lida, sizeof(linha_lida), arq) && qtd_eq < 100) {
        int tam = strlen(linha_lida);

        while (tam > 0 && (linha_lida[tam-1] == '\n' || linha_lida[tam-1] == '\r')) {
            linha_lida[tam-1] = '\0';
            tam--;
        }

        if (tam == 0 || linha_lida[0] == '#') continue; // pula comentario e linha vazia

        vetor_equacoes[qtd_eq] = (char*)malloc(tam + 1);
        strcpy(vetor_equacoes[qtd_eq], linha_lida);
        qtd_eq++;
    }
    fclose(arq);

    if (qtd_eq == 0) return NULL;

    char *vetor_variaveis[26] = {NULL};
    int n_vars = extrairVariaveis(vetor_equacoes, qtd_eq, vetor_variaveis);

    if (n_vars == 0) {
        for(int i=0; i<qtd_eq; i++) free(vetor_equacoes[i]);
        return NULL;
    }

    SistemaLinear *sist = criarSistema(qtd_eq, n_vars);

    //Passa os nomes pro sistema
    for (int i = 0; i < n_vars; i++) {
        sist->nomes_vars[i] = vetor_variaveis[i];
    }

    //transforma cada texto em numeros na matriz
    for (int i = 0; i < qtd_eq; i++) {
        parseEquacao(vetor_equacoes[i], sist->aumentada->dados[i], sist->nomes_vars, n_vars);
        free(vetor_equacoes[i]);
    }
    return sist;
}