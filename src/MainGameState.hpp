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
    int width;
    int height;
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
        
        // Sprites
        Texture2D birdMid;
        Texture2D birdUp;
        Texture2D birdDown;
        Texture2D pipeSprite;
        Texture2D digitSprites[10];
        Texture2D backgroundDay;
        Texture2D backgroundNight;
        Texture2D baseTexture;

        // EJ 2
        std::deque<PipePair> pipes;
        float PIPE_W = 32.0f;
        float PIPE_H = 320.0f;
        float PIPE_SPEED = 150.0f;
        float SPAWN_EVERY = 1.5f;
        float spawnTimer = 0.0f;
        float PIPE_GAP = 150.0f;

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