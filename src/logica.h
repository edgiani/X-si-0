#ifndef logica_h
#define logica_h

// starea a jocului
extern int board[9];
extern int currentPlayer;
extern int gameState;
extern int winCell[3];
extern int scorX;
extern int scor0;
extern int tintaVictorii;

// dificultate AI (1=usor, 2=mediu, 3=greu)
extern int dificultateAI;

// functii de baza
void checkWin(void);
void resetGame(void);
void resetSeries(void);
void placeSymbol(int index);

// functii AI
void makeAIMove(void);

#endif
