#include <MainGameState.hpp>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
MainGameState::MainGameState()
{
}

void MainGameState::init()
{

    backgroundDay = LoadTexture("assets/background-day.png");
    backgroundNight = LoadTexture("assets/background-night.png");
    baseTexture = LoadTexture("assets/base.png");

    srand(time(nullptr));

    int randomNumber = rand() % 3;

    if (randomNumber == 0) {
        birdMid   = LoadTexture("assets/yellowbird-midflap.png");
        birdUp    = LoadTexture("assets/yellowbird-upflap.png");
        birdDown  = LoadTexture("assets/yellowbird-downflap.png");
    } else if (randomNumber == 1) {
        birdMid   = LoadTexture("assets/redbird-midflap.png");
        birdUp    = LoadTexture("assets/redbird-upflap.png");
        birdDown  = LoadTexture("assets/redbird-downflap.png");
    } else {
        birdMid   = LoadTexture("assets/bluebird-midflap.png");
        birdUp    = LoadTexture("assets/bluebird-upflap.png");
        birdDown  = LoadTexture("assets/bluebird-downflap.png");
    }
    
    pipeSprite = LoadTexture("assets/pipe-green.png");

    player.x = 100.0f;
    player.y = 200.0f;
    player.vy = 0.0f;
    player.width = birdMid.width;
    player.height = birdMid.height;

    // Ajustar tuberías según sprite
    PIPE_W = pipeSprite.width;
    PIPE_H = pipeSprite.height;

    for(int i = 0; i < 10; i++){
        digitSprites[i] = LoadTexture(("assets/" + std::to_string(i) + ".png").c_str());
    }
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
        player.x, player.y,
        (float)player.width, (float)player.height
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
        // Ajuste para que me dejase porque me salia un error de paso de int a float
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
    
    // Aumento de dificultad progresivo cada 5 puntos obtenidos con un cap para que no se vuelva loco
    if (score > 0 && score % 5 == 0 && PIPE_GAP >= 80.0f && PIPE_SPEED <= 300.0f) {
        PIPE_GAP = 150.0f - score * 2;
        PIPE_SPEED = 150.0f + score * 5;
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
    
    // Ajuste para cambiar entre día y noche cada 10 puntos
    int backgroundIndex = (score / 10) % 2;
    if (backgroundIndex == 0) {
        DrawTexture(backgroundDay, 0, 0, WHITE);
    } else {
        DrawTexture(backgroundNight, 0, 0, WHITE);
    }
    
    DrawTexture(baseTexture, 0, GetScreenHeight() - baseTexture.height, WHITE);

    // EJ 1 dibujar pájaro
    Texture2D birdSprite;

    if (player.vy < -100) {
        birdSprite = birdUp;       // va subiendo rápido
    } else if (player.vy > 100) {
        birdSprite = birdDown;     // va cayendo rápido
    } else {
        birdSprite = birdMid;      // estable
    }

    DrawTexture(birdSprite, (int)player.x, (int)player.y, WHITE);

    // EJ 2 Dibujar tubos
    for (const auto &pipe : pipes) {
        // Recomendación de CHAT GPT utilizar el DrawTexturePro
        // porque cuando rotaba no coincidia el hitbox de la tubería con el sprite
        // Tubo superior
        Rectangle sourceRecTop = { 0, 0, (float)pipeSprite.width, (float)pipeSprite.height };
        Rectangle destRecTop = { pipe.top.x + PIPE_W/2, pipe.top.y + PIPE_H/2, (float)PIPE_W, (float)PIPE_H };
        Vector2 originTop = { (float)PIPE_W/2, (float)PIPE_H/2 };
        DrawTexturePro(pipeSprite, sourceRecTop, destRecTop, originTop, 180.f, WHITE);

        // Tubo inferior
        Rectangle sourceRecBot = { 0, 0, (float)pipeSprite.width, (float)pipeSprite.height };
        Rectangle destRecBot = { pipe.bot.x, pipe.bot.y, (float)PIPE_W, (float)PIPE_H };
        Vector2 originBot = { 0, 0 };
        DrawTexturePro(pipeSprite, sourceRecBot, destRecBot, originBot, 0.f, WHITE);
    }

    int scoreCopy = score;
    int x = 135;
    if(scoreCopy == 0) {
        DrawTexture(digitSprites[0], x, 80, WHITE);
    } else {
        while(scoreCopy > 0){
            int digit = scoreCopy % 10;
            DrawTexture(digitSprites[digit], x, 80, WHITE);
            scoreCopy /= 10;
            x -= 20;
        }
    }   
    EndDrawing();
} 