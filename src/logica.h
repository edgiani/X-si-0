#ifndef GAME_LOGIC_H
#define GAME_LOGIC_H

// starea curenta a jocului
extern int board[9];
extern int currentPlayer;
extern int gameState;

// functii de baza
void checkWin(void);
void resetGame(void);
void placeSymbol(int index);

#endif
