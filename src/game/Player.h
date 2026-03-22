#pragma once
#include <functional>
#include "../core/Input.h"
#include "../game/Direction.h"

class Player {
public:
    using SolidQuery = std::function<bool(int tx, int ty)>;

    Player();

    // Returns true if movement started, false if blocked.
    bool TryStartMove(const InputState& input, float walkSpeed, float runSpeed,
                      int tileSize, const SolidQuery& isSolid);

    void UpdateMove(float dt);

    // Updates bump animation timer when idle.
    void UpdateIdle(float dt);

    void GetFacingDelta(int& dx, int& dy) const;
    void SetFacing(Direction dir) { facing_ = dir; }
    void ForceStartMove(int targetTileX, int targetTileY, float speed, int tileSize);
    void SetStartPosition(int tileX, int tileY, int tileSize,
                          Direction facing = Direction::Down);

    int       AnimFrame()    const { return animFrame_; }
    int       TileX()        const { return tileX_; }
    int       TileY()        const { return tileY_; }
    int       TargetTileX()  const { return targetTileX_; }
    int       TargetTileY()  const { return targetTileY_; }
    float     WorldX()       const { return worldX_; }
    float     WorldY()       const { return worldY_; }
    bool      IsMoving()     const { return moving_; }
    Direction Facing()       const { return facing_; }

private:
    bool IsRunPressed(const InputState& input) const;
    bool TryGetMoveDirection(const InputState& input, Direction& outDir) const;

    int tileX_ = 0;
    int tileY_ = 0;

    float worldX_ = 0.0f;
    float worldY_ = 0.0f;

    float startWorldX_  = 0.0f;
    float startWorldY_  = 0.0f;
    float targetWorldX_ = 0.0f;
    float targetWorldY_ = 0.0f;

    int targetTileX_ = 0;
    int targetTileY_ = 0;

    Direction facing_ = Direction::Down;

    bool  moving_       = false;
    float moveTimer_    = 0.0f;
    float moveDuration_ = 0.0f;

    int   animFrame_  = 0;
    int   stepParity_ = 0;

    // Bump animation: plays walk frame briefly when hitting a solid
    float bumpTimer_ = 0.0f;
};