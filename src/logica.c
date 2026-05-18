#include "logica.h"
#include <stdbool.h>

// 0 = gol, 1 = x, 2 = 0
int board[9] = {0};

// jucatorul 1 incepe primul
int currentPlayer = 1;

// 0 = activ, 1 = x, 2 = 0, 3 = egal
int gameState = 0;

int winCell[3] = {-1, -1, -1};

// scor
int scorX = 0;
int scor0 = 0;
int tintaVictorii = 1;

// indicii pentru combinatii castigatoare
const int winLines[8][3] = {
    {0, 1, 2}, {3, 4, 5}, {6, 7, 8},
    {0, 3, 6}, {1, 4, 7}, {2, 5, 8},
    {0, 4, 8}, {2, 4, 6}
};

void checkWin(void) {
    // verifica linie
    for (int i = 0; i < 8; i++) {
        int a = winLines[i][0];
        int b = winLines[i][1];
        int c = winLines[i][2];

        if (board[a] != 0 && board[a] == board[b] && board[a] == board[c]) {
            gameState = board[a];
            // save
            winCell[0] = a;
            winCell[1] = b;
            winCell[2] = c;
            // scor
            if (gameState == 1) scorX++;
            if (gameState == 2) scor0++;
            return;
        }
    }

    // verifica egalitate daca nu e gata
    bool isFull = true;
    for (int i = 0; i < 9; i++) {
        if (board[i] == 0) {
            isFull = false;
            break;
        }
    }

    if (isFull && gameState == 0) {
        gameState = 3;
    }
}

void resetGame(void) {
    // curata matricea
    for (int i = 0; i < 9; i++) {
        board[i] = 0;
    }
    // reseteaza datele
    currentPlayer = 1;
    gameState = 0;
    // clear casi
    winCell[0] = -1;
    winCell[1] = -1;
    winCell[2] = -1;
}

void resetSeries(void) {
    resetGame();
    scorX = 0;
    scor0 = 0;
}

void placeSymbol(int index) {
    // valideaza mutarea
    if (gameState == 0 && board[index] == 0) {
        board[index] = currentPlayer;

        checkWin();

        // schimba jucatorul
        if (gameState == 0) {
            currentPlayer = (currentPlayer == 1) ? 2 : 1;
        }
    }
}
