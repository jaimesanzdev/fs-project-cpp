#pragma once
#include <vector>
#include <string>
#include <functional>
#include "Direction.h"

enum class NpcBehavior {
    Idle,
    Patrol,
    Random
};

enum class NpcAreaType {
    None,
    Radius,
    Zone
};

struct NpcArea {
    NpcAreaType type = NpcAreaType::None;
    int radius = 0;
    std::vector<std::pair<int,int>> tiles;
};

struct Npc {
    using SolidQuery = std::function<bool(int tx, int ty)>;

    // --- Static data ---
    int originX = 0;
    int originY = 0;
    Direction facing     = Direction::Down;
    bool      solid      = true;
    std::vector<std::string> pages;

    NpcBehavior behavior     = NpcBehavior::Idle;
    NpcArea     area{};
    float       npcSpeed     = 48.0f;
    float       idleDuration = 1.0f;

    std::vector<std::pair<int,int>> patrolRoute;

    // --- Runtime state ---
    int   tileX = 0;
    int   tileY = 0;

    float worldX = 0.0f;
    float worldY = 0.0f;

    float startWorldX  = 0.0f;
    float startWorldY  = 0.0f;
    float targetWorldX = 0.0f;
    float targetWorldY = 0.0f;

    int targetTileX = 0;
    int targetTileY = 0;

    bool  moving       = false;
    float moveTimer    = 0.0f;
    float moveDuration = 0.0f;
    float idleTimer    = 0.0f;

    int patrolIndex = 0;
    int patrolDir   = 1;

    int animFrame  = 0;
    int stepParity = 0;

    void InitRuntime(int tileSize);
    void Update(float dt, int tileSize, const SolidQuery& isSolid);

private:
    void StartMove(int toTileX, int toTileY, int tileSize);
    bool CanMoveTo(int tx, int ty) const;
    void UpdatePatrol(int tileSize, const SolidQuery& isSolid);
    void UpdateRandom(int tileSize, const SolidQuery& isSolid);
};