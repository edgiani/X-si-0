#include "raylib.h"
#include "logica.h"

typedef enum { MENIU, JOC } AppState;

int main(void) {
    const int screenWidth = 600;
    const int screenHeight = 600;
    InitWindow(screenWidth, screenHeight, "X si 0");
    SetTargetFPS(60);

    int cellSize = 150;
    int offsetX = (screenWidth - (cellSize * 3)) / 2;
    int offsetY = (screenHeight - (cellSize * 3)) / 2;

    AppState appState = MENIU;

    while (!WindowShouldClose()) {

        if (appState == MENIU) {
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                resetGame();
                appState = JOC; // schimba state
            }
        } else if (appState == JOC) {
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
                        break;
                    }
                }
            }

            if (gameState != 0 && IsMouseButtonPressed(MOUSE_RIGHT_BUTTON)) {
                appState = MENIU;
            }
        }
        BeginDrawing();
        ClearBackground(RAYWHITE);

        if (appState == MENIU) {
            // ecran de start, centreaza textulpe ecran)
            DrawText("X si 0", screenWidth / 2 - MeasureText("X si 0", 60) / 2, 180, 60, DARKGRAY);
            DrawText("Apasa click stanga pentru a juca", screenWidth / 2 - MeasureText("Apasa click stanga pentru a juca", 20) / 2, 350, 20, GRAY);

        } else if (appState == JOC){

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
            if (gameState != 0){
                DrawText("Click dreapta pentru a reveni la meniu", screenWidth / 2 - MeasureText("Click dreapta pentru a reveni la meniu", 20) / 2, 550, 20, DARKGRAY);
            }
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
