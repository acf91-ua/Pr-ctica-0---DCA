#include <MainGameState.hpp>
#include <iostream>
extern "C" {
    #include <raylib.h>
}

MainGameState::MainGameState()
{
}

void MainGameState::init()
{
    player.x = 200.0f;
    player.y = 200.0f;
    player.vy = 0.0f;
}

void MainGameState::handleInput()
{
    if (IsKeyPressed(KEY_SPACE)) {
        player.vy = -300.0f;  // impulso hacia arriba
    }
}

void MainGameState::update(float deltaTime)
{
    // EJ 1 aplicar gravedad
    player.vy += gravity * deltaTime;

    // EJ 1 actualizar posición
    player.y += player.vy * deltaTime;

    if(player.y > 512) player.y = 512;
    if(player.y < 0) player.y = 0;
}

void MainGameState::render()
{
    BeginDrawing();
    ClearBackground(RAYWHITE);
    DrawText("Bienvenido a Flappy Bird", 20, 20, 20, BLACK);
    DrawText("     DCA    ", 80, 40, 20, BLACK);
    // EJ 1 dibujar pájaro
    DrawCircle((int)player.x, (int)player.y, 17, RED);
    EndDrawing();
} 