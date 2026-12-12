#pragma once
#include "raylib.h"

class Player {
public:
    Player(const char* path= "assets/run_right.png");
    void Update(float dt, float gravity, float jumpSpeed, float moveSpeed);
    void ResolvePlatformCollision(const Rectangle& platform);
    void Draw() const;
    Rectangle GetRect() const;
    bool IsOnGround() const;

    ~Player();

    // owns a GPU texture, so it must not be copied
    Player(const Player&) = delete;
    Player& operator=(const Player&) = delete;

private:
    Rectangle rect;
    Vector2 velocity;
    float prevBottom; // y of the feet before the last Update
    bool isOnGround;
    Texture2D img;
    Rectangle src;
   
};
