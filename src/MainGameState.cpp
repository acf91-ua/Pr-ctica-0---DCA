#include <MainGameState.hpp>
#include <iostream>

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

    // Hitbox del pajaro
    Rectangle playerBB = {
        player.x - 17,  // esquina superior izquierda
        player.y - 17,
        34,             // ancho
        34              // alto
    };

    // Si salimos de los límites = Game Over
    if (player.y > GetScreenHeight() || player.y < 0) {
        this->state_machine->add_state(std::make_unique<GameOverState>(), true);
        return;
    }

    // EJ 2
    spawnTimer += deltaTime;
    if (spawnTimer >= SPAWN_EVERY) {
        spawnTimer = 0.0f;

        int pipe_y_offset_top = GetRandomValue(PIPE_H / 2, GetScreenHeight() / 2);

        PipePair newPipe;
        newPipe.top = Rectangle{ 
            (float)GetScreenWidth(), 
            -(float)pipe_y_offset_top, 
            PIPE_W, 
            PIPE_H 
        };
        newPipe.bot = Rectangle{ 
            (float)GetScreenWidth(), 
            -(float)pipe_y_offset_top + PIPE_H + PIPE_GAP, 
            PIPE_W, 
            PIPE_H 
        };

        pipes.push_back(newPipe);
    }

    // Movimiento de tubos
    for (auto &pipe : pipes) {
        pipe.top.x -= PIPE_SPEED * deltaTime;
        pipe.bot.x -= PIPE_SPEED * deltaTime;
    }

    // Comprobar colisión entre tubos y pajaro
    for (const auto &pipe : pipes) {
        if (CheckCollisionRecs(playerBB, pipe.top) || CheckCollisionRecs(playerBB, pipe.bot)) {
            this->state_machine->add_state(std::make_unique<GameOverState>(), true);
            return;
        }
    }

    // Delete de tubos
    while (!pipes.empty() && pipes.front().top.x + PIPE_W < 0) {
        pipes.pop_front();
    }
}

void MainGameState::render()
{
    BeginDrawing();
    ClearBackground(RAYWHITE);
    DrawText("Bienvenido a Flappy Bird", 20, 20, 20, BLACK);
    DrawText("     DCA    ", 80, 40, 20, BLACK);
    // EJ 1 dibujar pájaro
    DrawCircle((int)player.x, (int)player.y, 17, RED);

    // EJ 2 Dibujar tubos
    for (const auto &pipe : pipes) {
        DrawRectangle((int)pipe.top.x, (int)pipe.top.y, (int)pipe.top.width, (int)pipe.top.height, GREEN);
        DrawRectangle((int)pipe.bot.x, (int)pipe.bot.y, (int)pipe.bot.width, (int)pipe.bot.height, GREEN);
    }

    EndDrawing();
} 