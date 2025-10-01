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
    // TECLA ESPACIO IMPULSO HACIA ARRIBA
    if (IsKeyPressed(KEY_SPACE)) {
        player.vy = -300.0f;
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
        player.x - 17, player.y - 17, 34, 34
    };

    // Si salimos de los límites = Game Over
    if (player.y > GetScreenHeight() || player.y < 0) {
        this->state_machine->add_state(std::make_unique<GameOverState>(score), true);
        return;
    }

    // EJ 2
    spawnTimer += deltaTime;

    if (spawnTimer >= SPAWN_EVERY) {
        spawnTimer = 0.0f;

        int pipe_y_offset_top = GetRandomValue(PIPE_H / 2, GetScreenHeight() / 2);
        // Ajuste para que me dejase porque me salia un error de de paso de int a float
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
        // Añadimos el par de tubos a la cola
        pipes.push_back(newPipe);
    }

    // Movimiento de tubos
    for (auto &pipe : pipes) {
        pipe.top.x -= PIPE_SPEED * deltaTime;
        pipe.bot.x -= PIPE_SPEED * deltaTime;
    }

    // Si el jugador ya pasó el tubo y todavía no se sumó el punto
    for (auto &pipe : pipes) {
        if (!pipe.scored && (pipe.top.x + PIPE_W < player.x)) {
            score++;
            pipe.scored = true;
        }
    }

    // Comprobar colisión entre tubos y pajaro
    for (const auto &pipe : pipes) {
        if (CheckCollisionRecs(playerBB, pipe.top) || CheckCollisionRecs(playerBB, pipe.bot)) {
            this->state_machine->add_state(std::make_unique<GameOverState>(score), true);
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
    
    const char* line1 = "Bienvenido a";
    const char* line2 = "Flappy Bird DCA";

    int fontSize = 25;
    int w1 = MeasureText(line1, fontSize);
    int w2 = MeasureText(line2, fontSize);

    DrawText(line1, (GetScreenWidth() - w1) / 2, 20, fontSize, BLACK);
    DrawText(line2, (GetScreenWidth() - w2) / 2, 50, fontSize, BLACK);
    
    // EJ 1 dibujar pájaro
    DrawCircle((int)player.x, (int)player.y, 17, RED);

    // EJ 2 Dibujar tubos
    for (const auto &pipe : pipes) {
        DrawRectangle((int)pipe.top.x, (int)pipe.top.y, (int)pipe.top.width, (int)pipe.top.height, GREEN);
        DrawRectangle((int)pipe.bot.x, (int)pipe.bot.y, (int)pipe.bot.width, (int)pipe.bot.height, GREEN);
    }

    std::string scoreText = std::to_string(score);
    int scoreFont = 30;
    int scoreWidth = MeasureText(scoreText.c_str(), scoreFont);
    DrawText(scoreText.c_str(), (GetScreenWidth() - scoreWidth) / 2, 80, scoreFont, BLACK);
    
    EndDrawing();
} 