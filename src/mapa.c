#include <raylib.h>
#include <stdio.h>
#include <string.h>
#include "jogo.h"

int carregarMapa(const char *nomeArquivo, Jogo *j, int nivelDesejado) {
    FILE *ficheiro = fopen(nomeArquivo, "r");
    if (ficheiro == NULL) {
        ficheiro = fopen("mapas/fases.txt", "r");
    }
    if (ficheiro == NULL) {
        strcpy(j->mensagem, "Nao foi possivel abrir o arquivo de mapa.");
        return 0;
    }

    int nivelAtual = 1;
    char linhaTemp[MAX_COLUNAS + 4];

    // Avança até a fase desejada usando o separador '-'
    while (nivelAtual < nivelDesejado) {
        if (fgets(linhaTemp, sizeof(linhaTemp), ficheiro) == NULL) {
            strcpy(j->mensagem, "Fim das fases.");
            fclose(ficheiro);
            return 0;
        }
        if (linhaTemp[0] == '-') nivelAtual++;
    }

    // 1ª linha do cabeçalho: linhas e colunas
    if (fgets(linhaTemp, sizeof(linhaTemp), ficheiro) == NULL ||
        sscanf(linhaTemp, "%d %d", &j->linhas, &j->colunas) != 2) {
        strcpy(j->mensagem, "Cabecalho de dimensoes invalido.");
        fclose(ficheiro);
        return 0;
    }

    // 2ª linha do cabeçalho: energia inicial e mínimo de cristais
    if (fgets(linhaTemp, sizeof(linhaTemp), ficheiro) == NULL ||
        sscanf(linhaTemp, "%d %d", &j->energia, &j->minimoCristais) != 2) {
        strcpy(j->mensagem, "Cabecalho de energia/cristais invalido.");
        fclose(ficheiro);
        return 0;
    }

    // Valida limites mínimos (6x8) e máximos do cabeçalho
    if (j->linhas < 6 || j->linhas > MAX_LINHAS ||
        j->colunas < 8 || j->colunas >= MAX_COLUNAS ||
        j->energia <= 0 || j->minimoCristais < 0) {
        strcpy(j->mensagem, "Dimensoes ou valores iniciais fora do permitido.");
        fclose(ficheiro);
        return 0;
    }

    int qtdJogador = 0;
    int qtdSaida = 0;
    int qtdCristais = 0;

    for (int linhaMatriz = 0; linhaMatriz < j->linhas; linhaMatriz++) {
        if (fgets(linhaTemp, sizeof(linhaTemp), ficheiro) == NULL || linhaTemp[0] == '-') {
            strcpy(j->mensagem, "Numero de linhas menor que o informado.");
            fclose(ficheiro);
            return 0;
        }

        // Remove '\r' e '\n' do final da linha
        linhaTemp[strcspn(linhaTemp, "\r\n")] = '\0';

        if ((int)strlen(linhaTemp) != j->colunas) {
            strcpy(j->mensagem, "Linha com comprimento diferente do informado.");
            fclose(ficheiro);
            return 0;
        }

        for (int colunaAtual = 0; colunaAtual < j->colunas; colunaAtual++) {
            char c = linhaTemp[colunaAtual];

            if (c != '#' && c != '.' && c != 'P' && c != 'C' && c != 'V' &&
                c != 'R' && c != 'A' && c != 'E' && c != 'S' && c != 'B' && c != 'b') {
                strcpy(j->mensagem, "Simbolo desconhecido no mapa.");
                fclose(ficheiro);
                return 0;
            }

            if (c == 'P') {
                j->linhaJ = linhaMatriz;
                j->colunaJ = colunaAtual;
                j->linhaInicial = linhaMatriz;
                j->colunaInicial = colunaAtual;
                c = '.';
                qtdJogador++;
            } else if (c == 'S') {
                qtdSaida++;
            } else if (c == 'C') {
                qtdCristais++;
            }

            j->mapa[linhaMatriz][colunaAtual] = c;
        }
        j->mapa[linhaMatriz][j->colunas] = '\0';
    }

    fclose(ficheiro);

    if (qtdJogador != 1 || qtdSaida != 1) {
        strcpy(j->mensagem, "O mapa deve conter exatamente um P e um S.");
        return 0;
    }

    if (j->minimoCristais > qtdCristais) {
        strcpy(j->mensagem, "Minimo de cristais maior que o total disponivel.");
        return 0;
    }

    return 1;
}

int movimentoValido(Jogo *j, int comando) {
    int novaLinha = j->linhaJ;
    int novaColuna = j->colunaJ;
    int colunaCaixa = 0, linhaCaixa = 0;

    if (comando == KEY_UP || comando == KEY_W) novaLinha--;
    else if (comando == KEY_DOWN || comando == KEY_S) novaLinha++;
    else if (comando == KEY_LEFT || comando == KEY_A) novaColuna--;
    else if (comando == KEY_RIGHT || comando == KEY_D) novaColuna++;
    else return 0;

    strcpy(j->mensagem, "Caminho livre...");

    if (novaLinha < 0 || novaLinha >= j->linhas || novaColuna < 0 || novaColuna >= j->colunas) {
        strcpy(j->mensagem, "Limite do mapa!");
        return 0;
    }
    if (j->mapa[novaLinha][novaColuna] == '#') {
        strcpy(j->mensagem, "Bateu na parede!");
        return 0;
    }
    if (j->mapa[novaLinha][novaColuna] == 'B') {
        colunaCaixa = novaColuna;
        linhaCaixa = novaLinha;

        if (comando == KEY_UP || comando == KEY_W) linhaCaixa--;
        else if (comando == KEY_DOWN || comando == KEY_S) linhaCaixa++;
        else if (comando == KEY_LEFT || comando == KEY_A) colunaCaixa--;
        else if (comando == KEY_RIGHT || comando == KEY_D) colunaCaixa++;

        if (linhaCaixa < 0 || linhaCaixa >= j->linhas ||
            colunaCaixa < 0 || colunaCaixa >= j->colunas) {
            strcpy(j->mensagem, "Caixa bateu no limite do mapa!");
            return 0;
        }
        if (j->mapa[linhaCaixa][colunaCaixa] != '.' &&
            j->mapa[linhaCaixa][colunaCaixa] != 'V') {
            strcpy(j->mensagem, "O caminho nao esta livre!");
            return 0;
        }

        // Libera a casa onde a caixa estava para o jogador ocupar
        j->mapa[novaLinha][novaColuna] = '.';

        if (j->mapa[linhaCaixa][colunaCaixa] == 'V') {
            j->mapa[linhaCaixa][colunaCaixa] = 'b';
            strcpy(j->mensagem, "Voce tampou o buraco!");
        } else {
            j->mapa[linhaCaixa][colunaCaixa] = 'B';
            strcpy(j->mensagem, "Empurrou a caixa!");
        }

        return 1;
    }

    return 1;
}

void desenharJogo(Jogo *j) {
    int larguraMapa = j->colunas * 41;
    int alturaMapa = j->linhas * 41;
    int larguraPainel = 300;
    int espacoMeio = 50;

    int larguraTotal = larguraMapa + espacoMeio + larguraPainel;
    int telaW = GetScreenWidth();
    int telaH = GetScreenHeight();

    // Centraliza o bloco inteiro na janela atual
    int offsetX = (telaW - larguraTotal) / 2;
    int offsetY = (telaH - alturaMapa) / 2;

    // Cores
    Color listraCaixaFunda = GetColor(0x201911FF);

    if (offsetY < 40) offsetY = 40;
    if (offsetX < 40) offsetX = 40;

    // DESENHO DA MATRIZ
    for (int op1 = 0; op1 < j->colunas; op1++) {
        for (int op2 = 0; op2 < j->linhas; op2++) {
            int posX = offsetX + (op1 * 41);
            int posY = offsetY + (op2 * 41);

            DrawRectangle(posX, posY, 40, 40, LIGHTGRAY);

            if (j->mapa[op2][op1] == '#') {
                DrawRectangle(posX, posY, 40, 40, DARKGRAY);
            }
            if (j->mapa[op2][op1] == 'b') {
                DrawRectangle(posX, posY, 40, 40, BLACK);
                DrawRectangle(posX + 4, posY + 4, 32, 32, DARKBROWN);
                DrawRectangle(posX + 4, posY + 9, 32, 4, listraCaixaFunda);
                DrawRectangle(posX + 4, posY + 18, 32, 4, listraCaixaFunda);
                DrawRectangle(posX + 4, posY + 27, 32, 4, listraCaixaFunda);
            }
            if (j->mapa[op2][op1] == 'C') {
                DrawCircle(posX + 20, posY + 20, 15, GOLD);
                DrawText("$", posX + 15, posY + 10, 20, BLACK);
            }
            if (j->mapa[op2][op1] == 'R') {
                DrawRectangle(posX + 3, posY + 3, 34, 34, GREEN);
                DrawText("+", posX + 15, posY + 10, 20, BLACK);
            }
            if (j->mapa[op2][op1] == 'A') {
                DrawRectangle(posX + 3, posY + 3, 34, 34, RED);
                DrawText("x", posX + 15, posY + 10, 20, BLACK);
            }
            if (j->mapa[op2][op1] == 'E') {
                DrawRectangle(posX + 3, posY + 3, 34, 34, ORANGE);
                DrawText("?", posX + 15, posY + 10, 20, BLACK);
            }
            if (j->mapa[op2][op1] == 'S') {
                DrawRectangle(posX + 3, posY + 3, 34, 34, PURPLE);
                DrawText("S", posX + 15, posY + 10, 20, BLACK);
            }
            if (j->mapa[op2][op1] == 'B') {
                DrawRectangle(posX + 1, posY + 1, 38, 38, BROWN);
                DrawRectangle(posX + 1, posY + 7, 38, 5, DARKBROWN);
                DrawRectangle(posX + 1, posY + 17, 38, 5, DARKBROWN);
                DrawRectangle(posX + 1, posY + 27, 38, 5, DARKBROWN);
            }
            if (j->mapa[op2][op1] == 'V') {
                DrawRectangle(posX, posY, 40, 40, BLACK);
                DrawCircle(posX + 20, posY + 20, 15, DARKGRAY);
            }
        }
    }

    // DESENHO DO JOGADOR
    int posJogX = offsetX + (j->colunaJ * 41) + 3;
    int posJogY = offsetY + (j->linhaJ * 41) + 3;
    DrawRectangle(posJogX, posJogY, 34, 34, BLUE);

    // PAINEL DE INFORMAÇÕES
    int painelX = offsetX + larguraMapa + espacoMeio;
    int topoY = 50;

    DrawText("PAINEL DO EXPLORADOR", painelX, topoY, 20, DARKGRAY);
    DrawText(TextFormat("Jogador: %s", j->nomeJogador), painelX, topoY + 35, 20, BLUE);
    DrawText(TextFormat("Fase: %d", j->nivel), painelX, topoY + 65, 20, MAGENTA);

    DrawText(TextFormat("Energia: %d", j->energia), painelX, topoY + 110, 20, BLACK);
    DrawText(TextFormat("Cristais: %d / %d", j->cristais, j->minimoCristais), painelX, topoY + 140, 20, BLACK);
    DrawText(TextFormat("Turnos: %d", j->turnos), painelX, topoY + 170, 20, BLACK);

    DrawText("Status:", painelX, topoY + 215, 20, DARKGRAY);
    DrawText(j->mensagem, painelX, topoY + 245, 18, DARKGREEN);

    desenharLegenda(painelX, topoY + 295);

    DrawText("Mover: Setas ou WASD", painelX, 625, 16, DARKGRAY);
    DrawText("Pressione 'Q' para desistir", painelX, 650, 16, GRAY);
}

void desenharLegenda(int x, int y) {
    Color listraCaixaFunda = GetColor(0x201911FF);

    DrawText("LEGENDA:", x, y, 18, DARKGRAY);

    // Jogador
    DrawRectangle(x, y + 26, 18, 18, BLUE);
    DrawText("Jogador", x + 28, y + 26, 18, BLACK);

    // Cristal
    DrawCircle(x + 9, y + 59, 9, GOLD);
    DrawText("$", x + 5, y + 52, 15, BLACK);
    DrawText("Cristal", x + 28, y + 50, 18, BLACK);

    // Recarga
    DrawRectangle(x, y + 74, 18, 18, GREEN);
    DrawText("+", x + 5, y + 75, 18, BLACK);
    DrawText("Recarga +4", x + 28, y + 74, 18, BLACK);

    // Armadilha
    DrawRectangle(x, y + 98, 18, 18, RED);
    DrawText("x", x + 5, y + 98, 18, BLACK);
    DrawText("Armadilha -4", x + 28, y + 98, 18, BLACK);

    // Evento
    DrawRectangle(x, y + 122, 18, 18, ORANGE);
    DrawText("?", x + 4, y + 123, 18, BLACK);
    DrawText("Evento Surpresa (E)", x + 28, y + 122, 18, BLACK);

    // Saida
    DrawRectangle(x, y + 146, 18, 18, PURPLE);
    DrawText("S", x + 4, y + 147, 18, BLACK);
    DrawText("Saida", x + 28, y + 146, 18, BLACK);

    // Caixa
    DrawRectangle(x, y + 170, 18, 18, BROWN);
    DrawRectangle(x, y + 174, 18, 2, DARKBROWN);
    DrawRectangle(x, y + 178, 18, 2, DARKBROWN);
    DrawRectangle(x, y + 182, 18, 2, DARKBROWN);
    DrawText("Caixa", x + 28, y + 170, 18, BLACK);

    // Buraco
    DrawRectangle(x, y + 194, 18, 18, BLACK);
    DrawCircle(x + 9, y + 203, 7, DARKGRAY);
    DrawText("Buraco", x + 28, y + 194, 18, BLACK);

    // Buraco tampado
    DrawRectangle(x, y + 218, 18, 18, BLACK);
    DrawRectangle(x + 2, y + 220, 14, 14, DARKBROWN);
    DrawRectangle(x + 2, y + 222, 14, 2, listraCaixaFunda);
    DrawRectangle(x + 2, y + 226, 14, 2, listraCaixaFunda);
    DrawRectangle(x + 2, y + 230, 14, 2, listraCaixaFunda);
    DrawText("Buraco tampado", x + 28, y + 218, 18, BLACK);

    // Parede
    DrawRectangle(x, y + 242, 18, 18, DARKGRAY);
    DrawText("Parede", x + 28, y + 242, 18, BLACK);
}