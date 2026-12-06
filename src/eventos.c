#include <raylib.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include "jogo.h"

void processarCasa(Jogo *j, int *resultado) {
    char casaAtual = j->mapa[j->linhaJ][j->colunaJ];

    if (casaAtual == 'C') {
        j->cristais++;
        strcpy(j->mensagem, "Cristal coletado!");
    }
    else if (casaAtual == 'R') {
        j->energia += 4;
        strcpy(j->mensagem, "Recuperou 4 de energia!");
    }
    else if (casaAtual == 'A') {
        j->energia -= 4;
        if (j->energia < 0) j->energia = 0;
        strcpy(j->mensagem, "Armadilha! Perdeu 4 de energia.");
    }
    else if (casaAtual == 'E') {
        int sorteio = rand() % 4;
        j->mapa[j->linhaJ][j->colunaJ] = '.';

        switch (sorteio) {
            case 0:
                j->cristais++;
                strcpy(j->mensagem, "Evento: Ganhou 1 cristal!");
                break;
            case 1:
                j->energia += 4;
                strcpy(j->mensagem, "Evento: Ganhou 4 de energia!");
                break;
            case 2:
                j->energia -= 4;
                if (j->energia < 0) j->energia = 0;
                strcpy(j->mensagem, "Evento: Perdeu 4 de energia!");
                break;
            case 3:
                j->linhaJ = j->linhaInicial;
                j->colunaJ = j->colunaInicial;
                strcpy(j->mensagem, "Evento: Voltou ao inicio!");
                break;
        }
    }
    else if (casaAtual == 'S') {
        strcpy(j->mensagem, "Chegou na saida!");
    }
    else if (casaAtual == 'V') {
        *resultado = DERROTA;
        strcpy(j->mensagem, "Caiu no buraco!");
    }
    else if (casaAtual == 'b') {
        strcpy(j->mensagem, "Passou pelo buraco tampado!");
    }

    if (casaAtual != 'S' && casaAtual != 'E' && casaAtual != 'b' && casaAtual != 'V') {
        j->mapa[j->linhaJ][j->colunaJ] = '.';
    }
}

int chegouNaSaida(Jogo *j) {
    if (j->mapa[j->linhaJ][j->colunaJ] == 'S') {
        return 1;
    }
    return 0;
}

int mostrarFimDeJogo(Jogo *j, int resultado) {
    int escolheu = 0;
    int opcao = 0;

    while (escolheu == 0) {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        if (resultado == VITORIA) {
            DrawText("VITORIA!", 100, 100, 80, GREEN);
            DrawText("Voce escapou da ilha!", 100, 190, 30, DARKGREEN);
        }
        else if (resultado == DERROTA) {
            DrawText("DERROTA", 100, 100, 80, RED);
            if (j->mapa[j->linhaJ][j->colunaJ] == 'V') {
                DrawText("Voce caiu no buraco...", 100, 190, 30, MAROON);
            }
            else if (j->energia < 1) {
                DrawText("Sua energia acabou...", 100, 190, 30, MAROON);
            }
        }
        else if (resultado == DESISTENCIA) {
            DrawText("DESISTENCIA", 100, 100, 80, ORANGE);
            DrawText("Voce abandonou a expedicao.", 100, 190, 30, DARKGRAY);
        }

        DrawText(TextFormat("Explorador: %s", j->nomeJogador), 100, 250, 25, DARKBLUE);
        DrawText(TextFormat("Fase alcancada: %d", j->nivel), 100, 285, 25, BLACK);
        DrawText(TextFormat("Energia restante: %d", j->energia), 100, 320, 25, BLACK);
        DrawText(TextFormat("Cristais coletados: %d / %d", j->cristais, j->minimoCristais), 100, 355, 25, BLACK);
        DrawText(TextFormat("Turnos gastos: %d", j->turnos), 100, 390, 25, BLACK);

        DrawText("O que deseja fazer?", 100, 445, 30, BLACK);

        if (resultado == DERROTA) {
            DrawText("Pressione [R] para Reiniciar esta Fase", 100, 485, 20, DARKGREEN);
            DrawText("Pressione [N] para Novo Jogo ou [Q] para Sair", 100, 515, 20, GRAY);
        } else {
            DrawText("Pressione [R] para Reiniciar ou [Q] para Sair", 100, 485, 20, GRAY);
        }

        EndDrawing();

        if (resultado == DERROTA && IsKeyPressed(KEY_R)) {
            opcao = 2;
            escolheu = 1;
        } else if ((resultado != DERROTA && IsKeyPressed(KEY_R)) ||
                   (resultado == DERROTA && IsKeyPressed(KEY_N))) {
            opcao = 1;
            escolheu = 1;
            j->nivel = 1;
        } else if (IsKeyPressed(KEY_Q)) {
            opcao = 0;
            escolheu = 1;
        }

        if (WindowShouldClose()) {
            return 0;
        }
    }

    return opcao;
}