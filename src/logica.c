#include "logica.h"
#include <stdbool.h>
#include <stdlib.h>

// 0 = gol, 1 = x, 2 = 0
int board[9] = {0};

// variabile pentru modul extrem
bool isExtrem = false;
int extremBoard[9][9] = {0};
int extremMainBoard[9] = {0};
int extremActiveBoard = -1;

// jucatorul 1 incepe primul
int currentPlayer = 1;

// 0 = activ, 1 = x, 2 = 0, 3 = egal
int gameState = 0;

int winCell[3] = {-1, -1, -1};

// scor
int scorX = 0;
int scor0 = 0;
int tintaVictorii = 1;

// dificultate AI
int dificultateAI = 1;

// indicii pentru combinatii castigatoare
static const int winLines[8][3] = {
    {0, 1, 2}, {3, 4, 5}, {6, 7, 8}, {0, 3, 6}, {1, 4, 7}, {2, 5, 8}, {0, 4, 8}, {2, 4, 6}};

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
            if (gameState == 1)
                scorX++;
            if (gameState == 2)
                scor0++;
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
        if (isExtrem) {
            extremMainBoard[i] = 0;
            for (int j = 0; j < 9; j++) {
                extremBoard[i][j] = 0;
            }
        }
    }
    // reseteaza datele
    currentPlayer = 1;
    gameState = 0;
    if (isExtrem) {
        extremActiveBoard = -1;
    }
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
    if (index < 0 || index > 8)
        return;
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

void checkWinExtrem(int bigIndex) {
    if (extremMainBoard[bigIndex] == 0) {
        for (int i = 0; i < 8; i++) {
            int a = winLines[i][0], b = winLines[i][1], c = winLines[i][2];
            if (extremBoard[bigIndex][a] != 0 &&
                extremBoard[bigIndex][a] == extremBoard[bigIndex][b] &&
                extremBoard[bigIndex][a] == extremBoard[bigIndex][c]) {
                extremMainBoard[bigIndex] = extremBoard[bigIndex][a];
                break;
            }
        }
        if (extremMainBoard[bigIndex] == 0) {
            bool isFull = true;
            for (int i = 0; i < 9; i++) {
                if (extremBoard[bigIndex][i] == 0) {
                    isFull = false;
                    break;
                }
            }
            if (isFull)
                extremMainBoard[bigIndex] = 3;
        }
    }

    for (int i = 0; i < 8; i++) {
        int a = winLines[i][0], b = winLines[i][1], c = winLines[i][2];
        if (extremMainBoard[a] != 0 && extremMainBoard[a] != 3 &&
            extremMainBoard[a] == extremMainBoard[b] &&
            extremMainBoard[a] == extremMainBoard[c]) {
            gameState = extremMainBoard[a];
            winCell[0] = a;
            winCell[1] = b;
            winCell[2] = c;
            if (gameState == 1)
                scorX++;
            if (gameState == 2)
                scor0++;
            return;
        }
    }

    bool isFullMain = true;
    for (int i = 0; i < 9; i++) {
        if (extremMainBoard[i] == 0) {
            isFullMain = false;
            break;
        }
    }
    if (isFullMain && gameState == 0) {
        gameState = 3;
    }
}

void placeSymbolExtrem(int bigIndex, int smallIndex) {
    if (gameState != 0)
        return;
    if (bigIndex < 0 || bigIndex > 8 || smallIndex < 0 || smallIndex > 8)
        return;

    if (extremActiveBoard != -1 && extremActiveBoard != bigIndex)
        return;

    if (extremBoard[bigIndex][smallIndex] == 0 && extremMainBoard[bigIndex] == 0) {
        extremBoard[bigIndex][smallIndex] = currentPlayer;

        checkWinExtrem(bigIndex);

        if (gameState == 0) {
            currentPlayer = (currentPlayer == 1) ? 2 : 1;
            extremActiveBoard = smallIndex;
            if (extremMainBoard[extremActiveBoard] != 0) {
                extremActiveBoard = -1;
            }
        }
    }
}

// evalueaza tabla intern pentru minimax
int evaluateBoard(void) {
    for (int i = 0; i < 8; i++) {
        int a = winLines[i][0], b = winLines[i][1], c = winLines[i][2];
        if (board[a] != 0 && board[a] == board[b] && board[a] == board[c]) {
            if (board[a] == 2)
                return 10; // AI castiga
            if (board[a] == 1)
                return -10; // jucatorul castiga
        }
    }
    return 0; // egal sau neterminat
}

// verifica intern daca e plin pentru minimax
int isBoardFullLocal(void) {
    for (int i = 0; i < 9; i++) {
        if (board[i] == 0)
            return 0;
    }
    return 1;
}

// algoritm minimax pentru dificultate imposibila
int minimax(int depth, bool isMax) {
    int score = evaluateBoard();

    // favorizeaza castigul rapid si pierderea tarzie
    if (score == 10)
        return score - depth;
    if (score == -10)
        return score + depth;
    if (isBoardFullLocal())
        return 0;

    if (isMax) {
        int best = -1000;
        for (int i = 0; i < 9; i++) {
            if (board[i] == 0) {
                board[i] = 2;
                int val = minimax(depth + 1, false);
                board[i] = 0;
                if (val > best)
                    best = val;
            }
        }
        return best;
    } else {
        int best = 1000;
        for (int i = 0; i < 9; i++) {
            if (board[i] == 0) {
                board[i] = 1;
                int val = minimax(depth + 1, true);
                board[i] = 0;
                if (val < best)
                    best = val;
            }
        }
        return best;
    }
}

// mutarea calculatorului
void makeAIMove(void) {
    if (gameState != 0)
        return;

    int bestMove = -1;

    if (dificultateAI == 1) {
        // mutare complet la intamplare
        int emptyCells[9];
        int count = 0;
        for (int i = 0; i < 9; i++)
            if (board[i] == 0)
                emptyCells[count++] = i;
        if (count > 0)
            bestMove = emptyCells[rand() % count];

    } else if (dificultateAI == 2) {
        // mediu: incearca sa castige
        for (int i = 0; i < 9; i++) {
            if (board[i] == 0) {
                board[i] = 2;
                if (evaluateBoard() == 10)
                    bestMove = i;
                board[i] = 0;
                if (bestMove != -1)
                    break;
            }
        }
        // mediu: incearca sa blocheze jucatorul
        if (bestMove == -1) {
            for (int i = 0; i < 9; i++) {
                if (board[i] == 0) {
                    board[i] = 1;
                    if (evaluateBoard() == -10)
                        bestMove = i;
                    board[i] = 0;
                    if (bestMove != -1)
                        break;
                }
            }
        }
        // mediu: daca nu, random
        if (bestMove == -1) {
            int emptyCells[9];
            int count = 0;
            for (int i = 0; i < 9; i++)
                if (board[i] == 0)
                    emptyCells[count++] = i;
            if (count > 0)
                bestMove = emptyCells[rand() % count];
        }

    } else if (dificultateAI == 3) {
        // greu: minimax
        int bestVal = -1000;
        for (int i = 0; i < 9; i++) {
            if (board[i] == 0) {
                board[i] = 2;
                int moveVal = minimax(0, false);
                board[i] = 0;

                if (moveVal > bestVal) {
                    bestMove = i;
                    bestVal = moveVal;
                }
            }
        }
    }

    if (bestMove != -1) {
        placeSymbol(bestMove);
    }
}
