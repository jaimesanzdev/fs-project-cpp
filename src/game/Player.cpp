#include "Player.h"
#include <algorithm>

namespace {
    template <typename T>
    T Clamp(T v, T lo, T hi) {
        return std::max(lo, std::min(v, hi));
    }

    float Lerp(float a, float b, float t) {
        return a + (b - a) * t;
    }
}

Player::Player() = default;

void Player::SetStartPosition(int tileX, int tileY, int tileSize, Direction facing) {
    tileX_ = tileX;
    tileY_ = tileY;

    worldX_ = static_cast<float>(tileX * tileSize);
    worldY_ = static_cast<float>(tileY * tileSize);

    startWorldX_  = worldX_;
    startWorldY_  = worldY_;
    targetWorldX_ = worldX_;
    targetWorldY_ = worldY_;
    targetTileX_  = tileX;
    targetTileY_  = tileY;

    facing_     = facing;
    moving_     = false;
    animFrame_  = 0;
    stepParity_ = 0;
}

bool Player::IsRunPressed(const InputState& input) const {
    return input.a[(int)Action::B].down || input.a[(int)Action::X].down;
}

bool Player::TryGetMoveDirection(const InputState& input, Direction& outDir) const {
    const bool left  = input.a[(int)Action::Left].down;
    const bool right = input.a[(int)Action::Right].down;
    const bool up    = input.a[(int)Action::Up].down;
    const bool down  = input.a[(int)Action::Down].down;

    if (left && !right) { outDir = Direction::Left;  return true; }
    if (right && !left) { outDir = Direction::Right; return true; }
    if (up && !down)    { outDir = Direction::Up;    return true; }
    if (down && !up)    { outDir = Direction::Down;  return true; }

    return false;
}

void Player::TryStartMove(const InputState& input, float walkSpeed, float runSpeed,
                           int tileSize, const SolidQuery& isSolid) {
    if (moving_) {
        return;
    }

    Direction dir;
    if (!TryGetMoveDirection(input, dir)) {
        animFrame_ = 0;
        return;
    }

    facing_ = dir;

    int dx = 0;
    int dy = 0;

    switch (dir) {
        case Direction::Left:  dx = -1; break;
        case Direction::Right: dx =  1; break;
        case Direction::Up:    dy = -1; break;
        case Direction::Down:  dy =  1; break;
    }

    const int nextX = tileX_ + dx;
    const int nextY = tileY_ + dy;

    if (isSolid(nextX, nextY)) {
        animFrame_ = 0;
        return;
    }

    const float speed = IsRunPressed(input) ? runSpeed : walkSpeed;
    moving_           = true;
    moveTimer_        = 0.0f;
    moveDuration_     = static_cast<float>(tileSize) / speed;

    startWorldX_  = worldX_;
    startWorldY_  = worldY_;

    targetTileX_  = nextX;
    targetTileY_  = nextY;
    targetWorldX_ = static_cast<float>(nextX * tileSize);
    targetWorldY_ = static_cast<float>(nextY * tileSize);

    // Advance walk cycle at the start of each step.
    stepParity_ = 1 - stepParity_;
    animFrame_  = stepParity_ == 0 ? 1 : 2;
}

void Player::UpdateMove(float dt) {
    if (!moving_) {
        return;
    }

    moveTimer_ += dt;
    float t = moveDuration_ > 0.0f ? (moveTimer_ / moveDuration_) : 1.0f;
    t = Clamp(t, 0.0f, 1.0f);

    worldX_ = Lerp(startWorldX_, targetWorldX_, t);
    worldY_ = Lerp(startWorldY_, targetWorldY_, t);

    if (t >= 1.0f) {
        moving_ = false;
        tileX_  = targetTileX_;
        tileY_  = targetTileY_;
        worldX_ = targetWorldX_;
        worldY_ = targetWorldY_;
    }
}

void Player::GetFacingDelta(int& dx, int& dy) const {
    dx = 0;
    dy = 0;

    switch (facing_) {
        case Direction::Left:  dx = -1; break;
        case Direction::Right: dx =  1; break;
        case Direction::Up:    dy = -1; break;
        case Direction::Down:  dy =  1; break;
    }
}