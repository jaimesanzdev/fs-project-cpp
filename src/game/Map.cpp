#include "Map.h"
#include "TileSet.h"

Map::Map(int id, int width, int height)
    : id_(id), width_(width), height_(height), tiles_(width * height, TileType::Grass) {
}

int Map::GetId()     const { return id_; }
int Map::GetWidth()  const { return width_; }
int Map::GetHeight() const { return height_; }

void Map::SetId(int id) { id_ = id; }

void Map::Resize(int width, int height, TileType fillTile) {
    width_  = width;
    height_ = height;
    tiles_.assign(width_ * height_, fillTile);
}

std::vector<TileType>& Map::Tiles()             { return tiles_; }
const std::vector<TileType>& Map::Tiles() const { return tiles_; }

std::vector<Warp>& Map::Warps()             { return warps_; }
const std::vector<Warp>& Map::Warps() const { return warps_; }

std::vector<Interaction>& Map::Interactions()             { return interactions_; }
const std::vector<Interaction>& Map::Interactions() const { return interactions_; }

std::vector<Npc>& Map::Npcs()             { return npcs_; }
const std::vector<Npc>& Map::Npcs() const { return npcs_; }

std::vector<StepTrigger>& Map::StepTriggers()             { return stepTriggers_; }
const std::vector<StepTrigger>& Map::StepTriggers() const { return stepTriggers_; }

bool Map::InBounds(int tx, int ty) const {
    return tx >= 0 && ty >= 0 && tx < width_ && ty < height_;
}

int Map::Index(int tx, int ty) const {
    return ty * width_ + tx;
}

TileType Map::GetTile(int tx, int ty) const {
    if (!InBounds(tx, ty)) {
        return TileType::Wall;
    }
    return tiles_[Index(tx, ty)];
}

bool Map::IsNpcBlocking(int tx, int ty) const {
    for (const Npc& npc : npcs_) {
        if (npc.solid && npc.tileX == tx && npc.tileY == ty) {
            return true;
        }
    }
    return false;
}

bool Map::IsSolid(int tx, int ty) const {
    if (TileSet::Get(GetTile(tx, ty)).solid) {
        return true;
    }
    return IsNpcBlocking(tx, ty);
}

const Warp* Map::FindWarpAt(int tx, int ty) const {
    for (const Warp& warp : warps_) {
        if (warp.fromX == tx && warp.fromY == ty) {
            return &warp;
        }
    }
    return nullptr;
}

const Interaction* Map::FindInteractionAt(int tx, int ty) const {
    for (const Interaction& interaction : interactions_) {
        if (interaction.x == tx && interaction.y == ty) {
            return &interaction;
        }
    }
    return nullptr;
}

const Npc* Map::FindNpcAt(int tx, int ty) const {
    for (const Npc& npc : npcs_) {
        if (npc.tileX == tx && npc.tileY == ty) {
            return &npc;
        }
    }
    return nullptr;
}

const StepTrigger* Map::FindStepTriggerAt(int tx, int ty) const {
    for (const StepTrigger& trigger : stepTriggers_) {
        if (trigger.x == tx && trigger.y == ty) {
            return &trigger;
        }
    }
    return nullptr;
}