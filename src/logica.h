#ifndef logica_h
#define logica_h

// starea a jocului
extern int board[9];
extern int currentPlayer;
extern int gameState;
extern int winCell[3];

// functii de baza
void checkWin(void);
void resetGame(void);
void placeSymbol(int index);

#endif
