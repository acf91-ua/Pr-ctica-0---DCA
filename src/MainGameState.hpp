#pragma once
#include <GameState.hpp>

struct Bird {
    float x;
    float y;
    float vy;
};

class MainGameState : public GameState
{
    private:
        Bird player;
        const float gravity = 500.0f;

    public:
        MainGameState();
        ~MainGameState() = default;

        void init() override;
        void handleInput() override;
        void update(float deltaTime) override;
        void render() override;

        void pause(){};
        void resume(){};

    
    private:
        char entered_key;
};