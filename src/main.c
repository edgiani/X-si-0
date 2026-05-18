#include "raylib.h"
#include "logica.h"
#include <stdlib.h>
#include <time.h>

typedef enum { START, MENIU_MOD, MENIU_DIFICULTATE, MENIU_FORMAT, JOC } AppState;

int main(void) {
    const int screenWidth = 600;
    const int screenHeight = 600;
    InitWindow(screenWidth, screenHeight, "X si 0");
    SetTargetFPS(60);

    // initializare generator numere random pentru AI
    srand(time(NULL));

    int cellSize = 150;
    int offsetX = (screenWidth - (cellSize * 3)) / 2;
    int offsetY = (screenHeight - (cellSize * 3)) / 2;

    AppState appState = START;
    bool joacaAI = false;

    while (!WindowShouldClose()) {
        // flag pentru a preveni resetarea instantanee in acelasi cadru
        bool mutareInCadru = false;

        // update state
        if (appState == START) {
            // intrare din ecranul principal
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                appState = MENIU_MOD;
            }
        } else if (appState == MENIU_MOD) {
            // alege 1v1 sau AI
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                Vector2 mousePoint = GetMousePosition();
                Rectangle btn1v1 = { 150, 280, 300, 60 };
                Rectangle btnAI = { 150, 360, 300, 60 };

                if (CheckCollisionPointRec(mousePoint, btn1v1)) {
                    joacaAI = false;
                    appState = MENIU_FORMAT;
                } else if (CheckCollisionPointRec(mousePoint, btnAI)) {
                    joacaAI = true;
                    appState = MENIU_DIFICULTATE; // mergi la meniu dificultate
                }
            }
        } else if (appState == MENIU_DIFICULTATE) {
            // alege dificultatea AI-ului
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                Vector2 mousePoint = GetMousePosition();
                Rectangle btnUsor = { 150, 260, 300, 50 };
                Rectangle btnMediu = { 150, 330, 300, 50 };
                Rectangle btnGreu = { 150, 400, 300, 50 };

                if (CheckCollisionPointRec(mousePoint, btnUsor)) {
                    dificultateAI = 1;
                    appState = MENIU_FORMAT;
                } else if (CheckCollisionPointRec(mousePoint, btnMediu)) {
                    dificultateAI = 2;
                    appState = MENIU_FORMAT;
                } else if (CheckCollisionPointRec(mousePoint, btnGreu)) {
                    dificultateAI = 3;
                    appState = MENIU_FORMAT;
                }
            }
        } else if (appState == MENIU_FORMAT) {
            // alege numarul de runde
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                Vector2 mousePoint = GetMousePosition();
                Rectangle btnBO1 = { 100, 320, 120, 50 };
                Rectangle btnBO3 = { 240, 320, 120, 50 };
                Rectangle btnBO5 = { 380, 320, 120, 50 };

                if (CheckCollisionPointRec(mousePoint, btnBO1)) {
                    tintaVictorii = 1;
                    resetSeries();
                    appState = JOC;
                } else if (CheckCollisionPointRec(mousePoint, btnBO3)) {
                    tintaVictorii = 2;
                    resetSeries();
                    appState = JOC;
                } else if (CheckCollisionPointRec(mousePoint, btnBO5)) {
                    tintaVictorii = 3;
                    resetSeries();
                    appState = JOC;
                }
            }
        } else if (appState == JOC) {
            // mutare AI sau jucator
            if (joacaAI && currentPlayer == 2 && gameState == 0) {
                // muta calculatorul
                makeAIMove();
                mutareInCadru = true;
            } else {
                // pune piesa jucatorul
                if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && gameState == 0) {
                    Vector2 mousePoint = GetMousePosition();

                    // verifica pe care din cele 9 casi ai dat click
                    for (int i = 0; i < 9; i++) {
                        int row = i / 3;
                        int col = i % 3;
                        Rectangle cellRect = { offsetX + col * cellSize, offsetY + row * cellSize, cellSize, cellSize };

                        // daca clickul pica fix pe patrat, trimite indexul la logica
                        if (CheckCollisionPointRec(mousePoint, cellRect)) {
                            placeSymbol(i);
                            mutareInCadru = true;
                            break;
                        }
                    }
                }
            }

            // verificare final runda/serie
            if (gameState != 0 && !mutareInCadru) {
                bool seriaGata = (scorX >= tintaVictorii || scor0 >= tintaVictorii);

                if(IsMouseButtonPressed(MOUSE_RIGHT_BUTTON)) {
                    appState = START;
                }

                if(IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && !seriaGata) {
                    resetGame();
                }
            }
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);

        if (appState == START) {
            // ecran de start
            DrawText("X si 0", screenWidth / 2 - MeasureText("X si 0", 60) / 2, 180, 60, DARKGRAY);
            DrawText("Apasa click stanga pentru a continua", screenWidth / 2 - MeasureText("Apasa click stanga pentru a continua", 20) / 2, 350, 20, GRAY);

        } else if (appState == MENIU_MOD) {
            // afisare butoane mod
            DrawText("Alege modul de joc", screenWidth / 2 - MeasureText("Alege modul de joc", 24) / 2, 200, 24, GRAY);

            Rectangle btn1v1 = { 150, 280, 300, 60 };
            Rectangle btnAI = { 150, 360, 300, 60 };

            DrawRectangleLinesEx(btn1v1, 2, DARKGRAY);
            DrawText("1 vs 1 (Local)", btn1v1.x + btn1v1.width/2 - MeasureText("1 vs 1 (Local)", 20)/2, btn1v1.y + 20, 20, DARKGRAY);

            DrawRectangleLinesEx(btnAI, 2, DARKGRAY);
            DrawText("1 vs Calculator", btnAI.x + btnAI.width/2 - MeasureText("1 vs Calculator", 20)/2, btnAI.y + 20, 20, DARKGRAY);

        } else if (appState == MENIU_DIFICULTATE) {
            // afisare butoane dificultate AI
            DrawText("Alege dificultatea", screenWidth / 2 - MeasureText("Alege dificultatea", 24) / 2, 180, 24, GRAY);

            Rectangle btnUsor = { 150, 260, 300, 50 };
            Rectangle btnMediu = { 150, 330, 300, 50 };
            Rectangle btnGreu = { 150, 400, 300, 50 };

            DrawRectangleLinesEx(btnUsor, 2, DARKGRAY);
            DrawText("Usor (Random)", btnUsor.x + btnUsor.width/2 - MeasureText("Usor (Random)", 20)/2, btnUsor.y + 15, 20, DARKGRAY);

            DrawRectangleLinesEx(btnMediu, 2, DARKGRAY);
            DrawText("Mediu", btnMediu.x + btnMediu.width/2 - MeasureText("Mediu", 20)/2, btnMediu.y + 15, 20, DARKGRAY);

            DrawRectangleLinesEx(btnGreu, 2, DARKGRAY);
            DrawText("Greu (Imposibil)", btnGreu.x + btnGreu.width/2 - MeasureText("Greu (Imposibil)", 20)/2, btnGreu.y + 15, 20, DARKGRAY);

        } else if (appState == MENIU_FORMAT) {
            // afisare butoane format
            DrawText("Alege formatul", screenWidth / 2 - MeasureText("Alege formatul", 24) / 2, 200, 24, GRAY);

            Rectangle btnBO1 = { 100, 320, 120, 50 };
            Rectangle btnBO3 = { 240, 320, 120, 50 };
            Rectangle btnBO5 = { 380, 320, 120, 50 };

            DrawRectangleLinesEx(btnBO1, 2, DARKGRAY);
            DrawText("BO1", btnBO1.x + btnBO1.width/2 - MeasureText("BO1", 20)/2, btnBO1.y + 15, 20, DARKGRAY);

            DrawRectangleLinesEx(btnBO3, 2, DARKGRAY);
            DrawText("BO3", btnBO3.x + btnBO3.width/2 - MeasureText("BO3", 20)/2, btnBO3.y + 15, 20, DARKGRAY);

            DrawRectangleLinesEx(btnBO5, 2, DARKGRAY);
            DrawText("BO5", btnBO5.x + btnBO5.width/2 - MeasureText("BO5", 20)/2, btnBO5.y + 15, 20, DARKGRAY);

        } else if (appState == JOC) {
            // afiseaza scor
            const char* scorText = TextFormat("SCOR  X: %d  |  0: %d  (Tinta: %d)", scorX, scor0, tintaVictorii);
            DrawText(scorText, screenWidth / 2 - MeasureText(scorText, 20) / 2, 30, 20, DARKGRAY);

            for (int i = 0; i < 9; i++) {
                int row = i / 3;
                int col = i % 3;
                int x = offsetX + col * cellSize;
                int y = offsetY + row * cellSize;

                // desenam casa
                DrawRectangleLines(x, y, cellSize, cellSize, DARKGRAY);

                // deseneaza x sau 0
                if (board[i] == 1) {
                    DrawLine(x + 20, y + 20, x + cellSize - 20, y + cellSize - 20, BLUE);
                    DrawLine(x + 20, y + cellSize - 20, x + cellSize - 20, y + 20, BLUE);
                } else if (board[i] == 2) {
                    DrawCircleLines(x + cellSize/2, y + cellSize/2, cellSize/2 - 20, RED);
                }
            }

            if (gameState == 1 || gameState == 2) {
                // coordonatele primei si ultimei casi
                int startRow = winCell[0] / 3;
                int startCol = winCell[0] % 3;
                int endRow = winCell[2] / 3;
                int endCol = winCell[2] % 3;

                // calcul centru
                Vector2 startPos = { offsetX + startCol * cellSize + cellSize / 2.0f, offsetY + startRow * cellSize + cellSize / 2.0f };
                Vector2 endPos = { offsetX + endCol * cellSize + cellSize / 2.0f, offsetY + endRow * cellSize + cellSize / 2.0f };

                // alege culoarea
                Color lineColor = (gameState == 1) ? BLUE : RED;

                // trage linia
                DrawLineEx(startPos, endPos, 10.0f, lineColor);
            }

            // texte final meci
            if (gameState != 0) {
                bool seriaGata = (scorX >= tintaVictorii || scor0 >= tintaVictorii);
                if (seriaGata) {
                    const char* castigator = (scorX >= tintaVictorii) ? "X A CASTIGAT SERIA!" : "0 A CASTIGAT SERIA!";
                    Color col = (scorX >= tintaVictorii) ? BLUE : RED;
                    DrawText(castigator, screenWidth / 2 - MeasureText(castigator, 24) / 2, 535, 24, col);
                    DrawText("Apasa click dreapta pentru intoarcere la meniu", screenWidth / 2 - MeasureText("Apasa click dreapta pentru intoarcere la meniu", 16) / 2, 565, 16, GRAY);
                } else {
                    DrawText("Apasa click stanga pentru a continua", screenWidth / 2 - MeasureText("Apasa click stanga pentru a continua", 18) / 2, 535, 18, DARKGRAY);
                    DrawText("Click dreapta: renunta", screenWidth / 2 - MeasureText("Click dreapta: renunta", 16) / 2, 565, 16, GRAY);
                }
            }
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
