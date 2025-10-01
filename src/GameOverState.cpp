#include <GameOverState.hpp>
#include <MainGameState.hpp>
#include <StateMachine.hpp>
#include <memory>
#include <string>
extern "C" {
    #include <raylib.h>
}

// TECLA ESPACIO REINICIAR JUEGO
void GameOverState::handleInput() {
    if (IsKeyPressed(KEY_SPACE)) {
        this->state_machine->add_state(std::make_unique<MainGameState>(), true);
    }
}

void GameOverState::render() {
    BeginDrawing();
    ClearBackground(RAYWHITE);

    const char* text = "GAME OVER";
    int fontSize = 40;
    int textWidth = MeasureText(text, fontSize);
    DrawText(text, (GetScreenWidth() - textWidth) / 2, GetScreenHeight() / 2 - 20, fontSize, RED);

    // Puntuación
    std::string scoreText = "Puntos: " + std::to_string(finalScore);
    int scoreWidth = MeasureText(scoreText.c_str(), 30);
    DrawText(scoreText.c_str(), (GetScreenWidth() - scoreWidth) / 2, GetScreenHeight() / 2 + 20, 30, BLACK);

    const char* line1 = "Pulsa ESPACIO";
    const char* line2 = "para reiniciar";
    int fontSizeSmall = 20;
    int line1Width = MeasureText(line1, fontSizeSmall);
    int line2Width = MeasureText(line2, fontSizeSmall);
    int x1 = (GetScreenWidth() - line1Width) / 2;
    int x2 = (GetScreenWidth() - line2Width) / 2;
    int baseY = GetScreenHeight() - 70;

    DrawText(line1, x1, baseY, fontSizeSmall, DARKGRAY);
    DrawText(line2, x2, baseY + fontSizeSmall + 5, fontSizeSmall, DARKGRAY);

    EndDrawing();
}
