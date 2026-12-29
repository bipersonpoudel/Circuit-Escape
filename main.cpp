#include "Game.h"

int main() {
    InitWindow(800, 800, "Circuit Escape");
    SetTargetFPS(60);

    Game game;
    while (!WindowShouldClose()) {
        game.update();
        game.draw();
       
    }
    CloseWindow();
}

