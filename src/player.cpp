#include "player.h"


Player::Player(const char* path) {
    img = LoadTexture(path);
    rect = { 10, 305,32,32}; // standing on the first platform (y = 337)
    prevBottom = rect.y + rect.height;
    velocity = { 0, 0 };
    isOnGround = false;
    // the character only fills a small part of the 96x80 frame: crop to it so
    // that what is drawn matches the 32x32 collision box
    src = {34,26,32,32};
}

Player::~Player(){
    UnloadTexture(img);
}

void Player::Update(float dt, float gravity, float jumpSpeed, float moveSpeed) {
    if (IsKeyDown(KEY_RIGHT)) velocity.x = moveSpeed;
    else if (IsKeyDown(KEY_LEFT)) velocity.x = -moveSpeed;
    else velocity.x = 0;

    if (IsKeyPressed(KEY_SPACE) && isOnGround) {
        velocity.y = jumpSpeed;
    }

    // set again by ResolvePlatformCollision if we are still standing on something
    isOnGround = false;
    prevBottom = rect.y + rect.height;

    velocity.y += gravity * dt;
    rect.x += velocity.x * dt;
    rect.y += velocity.y * dt;
}

 void Player::ResolvePlatformCollision(const Rectangle& platform) {
    // only land when coming from above, otherwise touching a platform from the
    // side or from below would teleport the player on top of it
    const bool wasAbove = prevBottom <= platform.y + 0.01f;
    if (wasAbove && velocity.y >= 0 && CheckCollisionRecs(rect, platform)) {
        rect.y = platform.y - rect.height;
        velocity.y = 0;
        isOnGround = true;
    
    }


}

void Player::Draw() const {
    // DrawRectangleRec(rect, WHITE);
    DrawTexturePro(img,src,rect,{0,0},0.0f,WHITE);
}

Rectangle Player::GetRect() const {
    return rect;
}

bool Player::IsOnGround() const {
    return isOnGround;
}
