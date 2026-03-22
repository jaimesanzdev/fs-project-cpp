#include "Npc.h"
#include <algorithm>
#include <cstdlib>

namespace {
    template <typename T>
    T Clamp(T v, T lo, T hi) {
        return std::max(lo, std::min(v, hi));
    }

    float Lerp(float a, float b, float t) {
        return a + (b - a) * t;
    }
}

void Npc::InitRuntime(int tileSize) {
    tileX = originX;
    tileY = originY;

    worldX = static_cast<float>(tileX * tileSize);
    worldY = static_cast<float>(tileY * tileSize);

    startWorldX  = worldX;
    startWorldY  = worldY;
    targetWorldX = worldX;
    targetWorldY = worldY;

    targetTileX = tileX;
    targetTileY = tileY;

    moving       = false;
    moveTimer    = 0.0f;
    moveDuration = 0.0f;
    idleTimer    = 0.0f;
    patrolIndex  = 0;
    patrolDir    = 1;
    animFrame    = 0;
    stepParity   = 0;
}

void Npc::UpdateMoveOnly(float dt, int tileSize) {
    if (!moving) return;

    moveTimer += dt;
    float t = moveDuration > 0.0f ? (moveTimer / moveDuration) : 1.0f;
    t = Clamp(t, 0.0f, 1.0f);

    worldX = Lerp(startWorldX, targetWorldX, t);
    worldY = Lerp(startWorldY, targetWorldY, t);

    if (t >= 1.0f) {
        moving    = false;
        tileX     = targetTileX;
        tileY     = targetTileY;
        worldX    = targetWorldX;
        worldY    = targetWorldY;
        animFrame = 0;
    }
}

void Npc::UpdateIdle(float dt) {
    if (!moving) {
        idleTimer += dt;
    }
}

bool Npc::ReadyToMove() const {
    return !moving
        && behavior != NpcBehavior::Idle
        && idleTimer >= idleDuration;
}

void Npc::TryMove(int tileSize, const SolidQuery& isSolid) {
    if (behavior == NpcBehavior::Patrol) {
        TryMovePatrol(tileSize, isSolid);
    } else if (behavior == NpcBehavior::Random) {
        TryMoveRandom(tileSize, isSolid);
    }
}

void Npc::CancelMove(int tileSize) {
    if (!moving) return;

    moving       = false;
    moveTimer    = 0.0f;
    moveDuration = 0.0f;
    animFrame    = 0;
    idleTimer    = 0.0f;

    worldX = static_cast<float>(tileX * tileSize);
    worldY = static_cast<float>(tileY * tileSize);

    targetTileX  = tileX;
    targetTileY  = tileY;
    targetWorldX = worldX;
    targetWorldY = worldY;
    startWorldX  = worldX;
    startWorldY  = worldY;
}

void Npc::StartMove(int toTileX, int toTileY, int tileSize) {
    targetTileX  = toTileX;
    targetTileY  = toTileY;
    targetWorldX = static_cast<float>(toTileX * tileSize);
    targetWorldY = static_cast<float>(toTileY * tileSize);
    startWorldX  = worldX;
    startWorldY  = worldY;
    moving       = true;
    moveTimer    = 0.0f;
    moveDuration = static_cast<float>(tileSize) / npcSpeed;
    idleTimer    = 0.0f;

    const int dx = toTileX - tileX;
    const int dy = toTileY - tileY;
    if      (dx < 0) facing = Direction::Left;
    else if (dx > 0) facing = Direction::Right;
    else if (dy < 0) facing = Direction::Up;
    else if (dy > 0) facing = Direction::Down;

    stepParity = 1 - stepParity;
    animFrame  = stepParity == 0 ? 1 : 2;
}

bool Npc::CanMoveTo(int tx, int ty) const {
    switch (area.type) {
        case NpcAreaType::None:
            return true;
        case NpcAreaType::Radius: {
            const int dx = tx - originX;
            const int dy = ty - originY;
            return (dx * dx + dy * dy) <= (area.radius * area.radius);
        }
        case NpcAreaType::Zone:
            for (const auto& t : area.tiles) {
                if (t.first == tx && t.second == ty) return true;
            }
            return false;
    }
    return false;
}

void Npc::TryMovePatrol(int tileSize, const SolidQuery& isSolid) {
    if (patrolRoute.empty()) return;

    patrolIndex += patrolDir;

    if (patrolIndex >= static_cast<int>(patrolRoute.size())) {
        patrolIndex = static_cast<int>(patrolRoute.size()) - 2;
        patrolDir   = -1;
    } else if (patrolIndex < 0) {
        patrolIndex = 1;
        patrolDir   = 1;
    }

    const int tx = patrolRoute[patrolIndex].first;
    const int ty = patrolRoute[patrolIndex].second;

    if (!isSolid(tx, ty)) {
        StartMove(tx, ty, tileSize);
    } else {
        // Path blocked: revert patrol index and wait
        patrolIndex -= patrolDir;
        idleTimer = 0.0f;
    }
}

void Npc::TryMoveRandom(int tileSize, const SolidQuery& isSolid) {
    const int dirs[4][2] = {{-1,0},{1,0},{0,-1},{0,1}};
    int candidates[4][2];
    int candidateCount = 0;

    for (const auto& d : dirs) {
        const int tx = tileX + d[0];
        const int ty = tileY + d[1];

        if (!isSolid(tx, ty) && CanMoveTo(tx, ty)) {
            candidates[candidateCount][0] = tx;
            candidates[candidateCount][1] = ty;
            ++candidateCount;
        }
    }

    if (candidateCount == 0) {
        idleTimer = 0.0f;
        return;
    }

    const int choice = std::rand() % candidateCount;
    StartMove(candidates[choice][0], candidates[choice][1], tileSize);
}