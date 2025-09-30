#include <GameOverState.hpp>
#include <MainGameState.hpp>
#include <StateMachine.hpp>
#include <memory>
extern "C" {
    #include <raylib.h>
}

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

    DrawText("Pulsa ESPACIO para reiniciar", 20, GetScreenHeight() - 50, 20, DARKGRAY);

    EndDrawing();
}
