#pragma once
#include <vector>
#include <string>
#include <functional>
#include "Direction.h"
#include "Npc.h"
#include "FlagRegistry.h"
#include "EventScript.h"

enum class TileType : unsigned char {
    Grass = 0,
    Path,
    Water,
    Wall,
    Door,
    Floor,
    Sign
};

struct Warp {
    int fromX = 0;
    int fromY = 0;

    int targetMapId        = 0;
    int targetX            = 0;
    int targetY            = 0;
    Direction targetFacing = Direction::Down;
};

struct Interaction {
    int x = 0;
    int y = 0;

    // Simple dialog (used when scriptFactory is not set)
    std::vector<std::string> pages;

    // Event script (optional, takes priority over pages)
    std::function<EventScript(FlagRegistry&)> scriptFactory;
};

struct StepTrigger {
    int x = 0;
    int y = 0;
    std::function<EventScript(FlagRegistry&)> scriptFactory;
};

class Map {
public:
    Map() = default;
    Map(int id, int width, int height);

    int GetId()     const;
    int GetWidth()  const;
    int GetHeight() const;

    void SetId(int id);
    void Resize(int width, int height, TileType fillTile = TileType::Grass);

    std::vector<TileType>&       Tiles();
    const std::vector<TileType>& Tiles() const;

    std::vector<Warp>&           Warps();
    const std::vector<Warp>&     Warps() const;

    std::vector<Interaction>&       Interactions();
    const std::vector<Interaction>& Interactions() const;

    std::vector<Npc>&       Npcs();
    const std::vector<Npc>& Npcs() const;

    std::vector<StepTrigger>&       StepTriggers();
    const std::vector<StepTrigger>& StepTriggers() const;

    bool     InBounds(int tx, int ty) const;
    int      Index(int tx, int ty)    const;
    TileType GetTile(int tx, int ty)  const;

    bool IsNpcBlocking(int tx, int ty) const;
    bool IsSolid(int tx, int ty)       const;

    const Warp*        FindWarpAt(int tx, int ty)        const;
    const Interaction* FindInteractionAt(int tx, int ty) const;
    const Npc*         FindNpcAt(int tx, int ty)         const;
    const StepTrigger* FindStepTriggerAt(int tx, int ty) const;

private:
    int id_     = 0;
    int width_  = 0;
    int height_ = 0;

    std::vector<TileType>    tiles_;
    std::vector<Warp>        warps_;
    std::vector<Interaction> interactions_;
    std::vector<Npc>         npcs_;
    std::vector<StepTrigger> stepTriggers_;
};