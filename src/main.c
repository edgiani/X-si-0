#include "raylib.h"
#include "logica.h"
#include <stdlib.h>
#include <time.h>

typedef enum { START, MENIU_MOD, MENIU_DIFICULTATE, MENIU_FORMAT, JOC } AppState;

int main(void) {
    const int screenWidth = 800;
    const int screenHeight = 800;
    InitWindow(screenWidth, screenHeight, "X si 0");
    SetTargetFPS(60);

    // soundtrack
    InitAudioDevice();
    Music playlist[4];
    playlist[0] = LoadMusicStream("src/audio/Reloaded Installer #1 - LHSchiptunes.mp3");
    playlist[1] = LoadMusicStream("src/audio/Reloaded Installer #2 - LHSchiptunes.mp3");
    playlist[2] = LoadMusicStream("src/audio/Reloaded Installer #3 - LHSchiptunes.mp3");
    playlist[3] = LoadMusicStream("src/audio/Reloaded Installer #4 - LHSchiptunes.mp3");

    for(int i = 0; i < 4; i++) {
        playlist[i].looping = false;
    }

    int trackCurent = 0;
    PlayMusicStream(playlist[trackCurent]);

    Sound sfxClick = LoadSound("src/audio/pop.mp3");

    // initializare generator numere random pentru AI
    srand(time(NULL));

    int cellSize = 200;
    int offsetX = (screenWidth - (cellSize * 3)) / 2;
    int offsetY = (screenHeight - (cellSize * 3)) / 2;

    AppState appState = START;
    bool joacaAI = false;

    while (!WindowShouldClose()) {
        // update sistem audio in fiecare cadru
        UpdateMusicStream(playlist[trackCurent]);

        // verificare final melodie pentru a trece la urmatoarea
        if (GetMusicTimePlayed(playlist[trackCurent]) >= GetMusicTimeLength(playlist[trackCurent]) - 0.1f) {
            StopMusicStream(playlist[trackCurent]);
            trackCurent++;
            if (trackCurent >= 4) trackCurent = 0; // reia playlistul
            PlayMusicStream(playlist[trackCurent]);
        }

        // flag pentru a preveni resetarea instantanee in acelasi cadru
        bool mutareInCadru = false;

        // update state
        if (appState == START) {
            // intrare din ecranul principal
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                PlaySound(sfxClick);
                appState = MENIU_MOD;
            }
        } else if (appState == MENIU_MOD) {
            // alege 1v1 sau AI
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                Vector2 mousePoint = GetMousePosition();
                Rectangle btn1v1 = { 250, 380, 300, 60 };
                Rectangle btnAI = { 250, 460, 300, 60 };

                if (CheckCollisionPointRec(mousePoint, btn1v1)) {
                    PlaySound(sfxClick);
                    joacaAI = false;
                    appState = MENIU_FORMAT;
                } else if (CheckCollisionPointRec(mousePoint, btnAI)) {
                    PlaySound(sfxClick);
                    joacaAI = true;
                    appState = MENIU_DIFICULTATE; // mergi la meniu dificultate
                }
            }
        } else if (appState == MENIU_DIFICULTATE) {
            // alege dificultatea AI-ului
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                Vector2 mousePoint = GetMousePosition();
                Rectangle btnUsor = { 250, 360, 300, 50 };
                Rectangle btnMediu = { 250, 430, 300, 50 };
                Rectangle btnGreu = { 250, 500, 300, 50 };

                if (CheckCollisionPointRec(mousePoint, btnUsor)) {
                    PlaySound(sfxClick);
                    dificultateAI = 1;
                    appState = MENIU_FORMAT;
                } else if (CheckCollisionPointRec(mousePoint, btnMediu)) {
                    PlaySound(sfxClick);
                    dificultateAI = 2;
                    appState = MENIU_FORMAT;
                } else if (CheckCollisionPointRec(mousePoint, btnGreu)) {
                    PlaySound(sfxClick);
                    dificultateAI = 3;
                    appState = MENIU_FORMAT;
                }
            }
        } else if (appState == MENIU_FORMAT) {
            // alege numarul de runde
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                Vector2 mousePoint = GetMousePosition();
                Rectangle btnBO1 = { 170, 400, 140, 60 };
                Rectangle btnBO3 = { 330, 400, 140, 60 };
                Rectangle btnBO5 = { 490, 400, 140, 60 };

                if (CheckCollisionPointRec(mousePoint, btnBO1)) {
                    PlaySound(sfxClick);
                    tintaVictorii = 1;
                    resetSeries();
                    appState = JOC;
                } else if (CheckCollisionPointRec(mousePoint, btnBO3)) {
                    PlaySound(sfxClick);
                    tintaVictorii = 2;
                    resetSeries();
                    appState = JOC;
                } else if (CheckCollisionPointRec(mousePoint, btnBO5)) {
                    PlaySound(sfxClick);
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
                PlaySound(sfxClick);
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
                            PlaySound(sfxClick);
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
                    PlaySound(sfxClick);
                    appState = START;
                }

                if(IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && !seriaGata) {
                    PlaySound(sfxClick);
                    resetGame();
                }
            }
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);

        if (appState == START) {
            // ecran de start
            DrawText("X si 0", screenWidth / 2 - MeasureText("X si 0", 80) / 2, 250, 80, DARKGRAY);
            DrawText("Apasa click stanga pentru a continua", screenWidth / 2 - MeasureText("Apasa click stanga pentru a continua", 24) / 2, 450, 24, GRAY);

        } else if (appState == MENIU_MOD) {
            Vector2 mousePoint = GetMousePosition();
            // afisare butoane mod
            DrawText("Alege modul de joc", screenWidth / 2 - MeasureText("Alege modul de joc", 30) / 2, 250, 30, GRAY);

            Rectangle btn1v1 = { 250, 380, 300, 60 };
            Rectangle btnAI = { 250, 460, 300, 60 };
            // hover
            if (CheckCollisionPointRec(mousePoint, btn1v1)) DrawRectangleRec(btn1v1, LIGHTGRAY);
            if (CheckCollisionPointRec(mousePoint, btnAI)) DrawRectangleRec(btnAI, LIGHTGRAY);

            DrawRectangleLinesEx(btn1v1, 2, DARKGRAY);
            DrawText("1 vs 1 (Local)", btn1v1.x + btn1v1.width/2 - MeasureText("1 vs 1 (Local)", 24)/2, btn1v1.y + 18, 24, DARKGRAY);

            DrawRectangleLinesEx(btnAI, 2, DARKGRAY);
            DrawText("1 vs Calculator", btnAI.x + btnAI.width/2 - MeasureText("1 vs Calculator", 24)/2, btnAI.y + 18, 24, DARKGRAY);

        } else if (appState == MENIU_DIFICULTATE) {
            Vector2 mousePoint = GetMousePosition();
            // afisare butoane dificultate AI
            DrawText("Alege dificultatea", screenWidth / 2 - MeasureText("Alege dificultatea", 30) / 2, 250, 30, GRAY);

            Rectangle btnUsor = { 250, 360, 300, 50 };
            Rectangle btnMediu = { 250, 430, 300, 50 };
            Rectangle btnGreu = { 250, 500, 300, 50 };

            if (CheckCollisionPointRec(mousePoint, btnUsor)) DrawRectangleRec(btnUsor, LIGHTGRAY);
            if (CheckCollisionPointRec(mousePoint, btnMediu)) DrawRectangleRec(btnMediu, LIGHTGRAY);
            if (CheckCollisionPointRec(mousePoint, btnGreu)) DrawRectangleRec(btnGreu, LIGHTGRAY);

            DrawRectangleLinesEx(btnUsor, 2, DARKGRAY);
            DrawText("Usor (Random)", btnUsor.x + btnUsor.width/2 - MeasureText("Usor (Random)", 24)/2, btnUsor.y + 13, 24, DARKGRAY);

            DrawRectangleLinesEx(btnMediu, 2, DARKGRAY);
            DrawText("Mediu", btnMediu.x + btnMediu.width/2 - MeasureText("Mediu", 24)/2, btnMediu.y + 13, 24, DARKGRAY);

            DrawRectangleLinesEx(btnGreu, 2, DARKGRAY);
            DrawText("Greu (Imposibil)", btnGreu.x + btnGreu.width/2 - MeasureText("Greu (Imposibil)", 24)/2, btnGreu.y + 13, 24, DARKGRAY);

        } else if (appState == MENIU_FORMAT) {
            Vector2 mousePoint = GetMousePosition();
            // afisare butoane format
            DrawText("Alege formatul", screenWidth / 2 - MeasureText("Alege formatul", 30) / 2, 250, 30, GRAY);

            Rectangle btnBO1 = { 170, 400, 140, 60 };
            Rectangle btnBO3 = { 330, 400, 140, 60 };
            Rectangle btnBO5 = { 490, 400, 140, 60 };

            if (CheckCollisionPointRec(mousePoint, btnBO1)) DrawRectangleRec(btnBO1, LIGHTGRAY);
            if (CheckCollisionPointRec(mousePoint, btnBO3)) DrawRectangleRec(btnBO3, LIGHTGRAY);
            if (CheckCollisionPointRec(mousePoint, btnBO5)) DrawRectangleRec(btnBO5, LIGHTGRAY);

            DrawRectangleLinesEx(btnBO1, 2, DARKGRAY);
            DrawText("BO1", btnBO1.x + btnBO1.width/2 - MeasureText("BO1", 24)/2, btnBO1.y + 18, 24, DARKGRAY);

            DrawRectangleLinesEx(btnBO3, 2, DARKGRAY);
            DrawText("BO3", btnBO3.x + btnBO3.width/2 - MeasureText("BO3", 24)/2, btnBO3.y + 18, 24, DARKGRAY);

            DrawRectangleLinesEx(btnBO5, 2, DARKGRAY);
            DrawText("BO5", btnBO5.x + btnBO5.width/2 - MeasureText("BO5", 24)/2, btnBO5.y + 18, 24, DARKGRAY);

        } else if (appState == JOC) {
            Vector2 mousePoint = GetMousePosition();
            // afiseaza scor
            const char* scorText = TextFormat("SCOR  X: %d  |  0: %d  (Tinta: %d)", scorX, scor0, tintaVictorii);
            DrawText(scorText, screenWidth / 2 - MeasureText(scorText, 28) / 2, 40, 28, DARKGRAY);

            for (int i = 0; i < 9; i++) {
                int row = i / 3;
                int col = i % 3;
                int x = offsetX + col * cellSize;
                int y = offsetY + row * cellSize;
                // hover
                Rectangle cellRect = { x, y, cellSize, cellSize };
                if (gameState == 0 && board[i] == 0 && CheckCollisionPointRec(mousePoint, cellRect)) {
                    DrawRectangleRec(cellRect, LIGHTGRAY);
                }
                // desenam casa
                DrawRectangleLines(x, y, cellSize, cellSize, DARKGRAY);

                // deseneaza x sau 0 (mai mari)
                if (board[i] == 1) {
                    DrawLine(x + 30, y + 30, x + cellSize - 30, y + cellSize - 30, BLUE);
                    DrawLine(x + 30, y + cellSize - 30, x + cellSize - 30, y + 30, BLUE);
                } else if (board[i] == 2) {
                    DrawCircleLines(x + cellSize/2, y + cellSize/2, cellSize/2 - 30, RED);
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
                DrawLineEx(startPos, endPos, 15.0f, lineColor);
            }

            // texte final meci
            if (gameState != 0) {
                bool seriaGata = (scorX >= tintaVictorii || scor0 >= tintaVictorii);
                if (seriaGata) {
                    const char* castigator = (scorX >= tintaVictorii) ? "X A CASTIGAT SERIA!" : "0 A CASTIGAT SERIA!";
                    Color col = (scorX >= tintaVictorii) ? BLUE : RED;
                    DrawText(castigator, screenWidth / 2 - MeasureText(castigator, 32) / 2, 700, 32, col);
                    DrawText("Apasa click dreapta pentru intoarcere la meniu", screenWidth / 2 - MeasureText("Apasa click dreapta pentru intoarcere la meniu", 20) / 2, 740, 20, GRAY);
                } else {
                    DrawText("Apasa click stanga pentru a continua", screenWidth / 2 - MeasureText("Apasa click stanga pentru a continua", 24) / 2, 700, 24, DARKGRAY);
                    DrawText("Click dreapta: renunta", screenWidth / 2 - MeasureText("Click dreapta: renunta", 20) / 2, 740, 20, GRAY);
                }
            }
        }

        EndDrawing();
    }
    // free audio
    UnloadSound(sfxClick);
    for(int i = 0; i < 4; i++) UnloadMusicStream(playlist[i]);
    CloseAudioDevice();

    CloseWindow();
    return 0;
}
