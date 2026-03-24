#include <stdio.h>
#include "game_logic.h"

void drawBoard() {
    printf("\n");
    for (int i = 0; i < 9; i++) {
        // x, 0 sau nr casii
        if (board[i] == 1) printf(" X ");
        else if (board[i] == 2) printf(" 0 ");
        else printf(" %d ", i); // 0, 1, 2... pentru casile goale

        // trece la rand nou
        if (i == 2 || i == 5) printf("\n---|---|---\n");
        else if (i != 8) printf("|");
    }
    printf("\n\n");
}

int main() {
    int choice;

    printf("=== Tic-Tac-Toe MVP (Versiunea Terminal) ===\n");

    // bucla joc
    while (gameState == 0) {
        drawBoard();

        // Spunem a cui e rândul
        if (currentPlayer == 1) printf("Rândul lui X. Alege o căsuță (0-8): ");
        else printf("Rândul lui 0. Alege o căsuță (0-8): ");

        // citire input
        scanf("%d", &choice);

        // nr valid => output
        if (choice >= 0 && choice <= 8) {
            placeSymbol(choice);
        } else {
            printf("Mutare invalidă! Alege un număr între 0 și 8.\n");
        }
    }

    // rezultat
    drawBoard();

    if (gameState == 1) printf(">>> X a câștigat! <<<\n");
    else if (gameState == 2) printf(">>> 0 a câștigat! <<<\n");
    else printf(">>> Egalitate! <<<\n");

    return 0;
}
