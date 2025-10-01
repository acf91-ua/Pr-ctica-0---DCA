#pragma once
#include <GameOverState.hpp>
#include <StateMachine.hpp>
#include <deque>
extern "C" {
    #include <raylib.h>
}

// EJ 1
struct Bird {
    float x;
    float y;
    float vy;
};

// EJ 2
struct PipePair { Rectangle top, bot; bool scored = false; };

class MainGameState : public GameState
{
    private:

        char entered_key;

        // EJ 1
        Bird player;
        const float gravity = 500.0f;

        // EJ 2
        std::deque<PipePair> pipes;
        const float PIPE_W = 32.0f;
        const float PIPE_H = 320.0f;
        const float PIPE_SPEED = 150.0f;
        const float SPAWN_EVERY = 1.5f;
        float spawnTimer = 0.0f;
        const float PIPE_GAP = 150.0f;

        // EJ 4
        int score = 0;

    public:
        MainGameState();
        ~MainGameState() = default;

        void init() override;
        void handleInput() override;
        void update(float deltaTime) override;
        void render() override;

        void pause(){};
        void resume(){};       
};