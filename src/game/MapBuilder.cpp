#include "MapBuilder.h"

static constexpr int kTileSize = 16;

Map MapBuilder::BuildOverworld() {
    Map map(0, 64, 48);

    for (int x = 0; x < map.GetWidth(); ++x) {
        map.Tiles()[x] = TileType::Wall;
        map.Tiles()[(map.GetHeight() - 1) * map.GetWidth() + x] = TileType::Wall;
    }

    for (int y = 0; y < map.GetHeight(); ++y) {
        map.Tiles()[y * map.GetWidth()] = TileType::Wall;
        map.Tiles()[y * map.GetWidth() + (map.GetWidth() - 1)] = TileType::Wall;
    }

    for (int x = 4; x < 34; ++x) {
        map.Tiles()[12 * map.GetWidth() + x] = TileType::Path;
        map.Tiles()[13 * map.GetWidth() + x] = TileType::Path;
    }

    for (int y = 12; y < 32; ++y) {
        map.Tiles()[y * map.GetWidth() + 12] = TileType::Path;
        map.Tiles()[y * map.GetWidth() + 13] = TileType::Path;
    }

    for (int y = 20; y <= 28; ++y) {
        for (int x = 20; x <= 29; ++x) {
            map.Tiles()[y * map.GetWidth() + x] = TileType::Water;
        }
    }

    for (int y = 6; y <= 11; ++y) {
        for (int x = 22; x <= 29; ++x) {
            if (y == 6 || y == 11 || x == 22 || x == 29) {
                map.Tiles()[y * map.GetWidth() + x] = TileType::Wall;
            } else {
                map.Tiles()[y * map.GetWidth() + x] = TileType::Floor;
            }
        }
    }

    map.Tiles()[11 * map.GetWidth() + 25] = TileType::Door;
    map.Tiles()[12 * map.GetWidth() + 25] = TileType::Path;
    map.Tiles()[13 * map.GetWidth() + 25] = TileType::Path;

    for (int y = 30; y <= 36; ++y) {
        for (int x = 38; x <= 52; ++x) {
            if ((x + y) % 5 == 0) {
                map.Tiles()[y * map.GetWidth() + x] = TileType::Wall;
            }
        }
    }

    for (int y = 4; y <= 8; ++y) {
        for (int x = 40; x <= 50; ++x) {
            map.Tiles()[y * map.GetWidth() + x] = TileType::Path;
        }
    }

    map.Tiles()[16 * map.GetWidth() + 18] = TileType::Sign;

    map.Warps().push_back({25, 11, 1, 5, 8, Direction::Up});

    map.Interactions().push_back({18, 16, {"ROUTE 1", "A SMALL ROAD LEADS NORTH."}});
    map.Interactions().push_back({24, 11, {"THE DOOR IS OPEN.", "PRESS A TO INTERACT WITH THINGS."}});

    // NPC 0: Random with zone
    {
        Npc npc;
        npc.originX      = 16;
        npc.originY      = 14;
        npc.facing       = Direction::Down;
        npc.solid        = true;
        npc.pages        = {"HELLO THERE.", "THIS IS YOUR FIRST NPC."};
        npc.behavior     = NpcBehavior::Random;
        npc.area.type    = NpcAreaType::Zone;
        npc.area.tiles   = {
            {15,13},{16,13},{17,13},
            {15,14},{16,14},{17,14},
            {15,15},{16,15},{17,15},
        };
        npc.idleDuration = 1.2f;
        npc.InitRuntime(kTileSize);
        map.Npcs().push_back(npc);
    }

    // NPC 1: Patrol
    {
        Npc npc;
        npc.originX      = 27;
        npc.originY      = 12;
        npc.facing       = Direction::Left;
        npc.solid        = true;
        npc.pages        = {"I GUARD THIS HOUSE.", "ONE DAY THIS WILL BE A REAL QUEST."};
        npc.behavior     = NpcBehavior::Patrol;
        npc.patrolRoute  = {
            {27,12},{26,12},{25,12},
            {25,13},{26,13},{27,13},
        };
        npc.idleDuration = 0.3f;
        npc.InitRuntime(kTileSize);
        map.Npcs().push_back(npc);
    }

    return map;
}

Map MapBuilder::BuildHouseInterior() {
    Map map(1, 12, 10);

    for (int y = 0; y < map.GetHeight(); ++y) {
        for (int x = 0; x < map.GetWidth(); ++x) {
            if (x == 0 || y == 0 || x == map.GetWidth() - 1 || y == map.GetHeight() - 1) {
                map.Tiles()[y * map.GetWidth() + x] = TileType::Wall;
            }
        }
    }

    map.Tiles()[2 * map.GetWidth() + 2] = TileType::Wall;
    map.Tiles()[2 * map.GetWidth() + 3] = TileType::Wall;
    map.Tiles()[2 * map.GetWidth() + 8] = TileType::Wall;
    map.Tiles()[2 * map.GetWidth() + 9] = TileType::Wall;
    map.Tiles()[4 * map.GetWidth() + 8] = TileType::Wall;
    map.Tiles()[5 * map.GetWidth() + 8] = TileType::Wall;

    map.Tiles()[9 * map.GetWidth() + 5] = TileType::Door;

    map.Warps().push_back({5, 9, 0, 25, 12, Direction::Down});

    map.Interactions().push_back({2, 2, {"A SMALL BOOKSHELF.", "MOST OF THE BOOKS ARE ABOUT MONSTERS."}});
    map.Interactions().push_back({8, 4, {"A TIDY TABLE.", "SOMEBODY TAKES GOOD CARE OF THIS HOUSE."}});

    // NPC: Idle
    {
        Npc npc;
        npc.originX      = 6;
        npc.originY      = 3;
        npc.facing       = Direction::Down;
        npc.solid        = true;
        npc.pages        = {"WELCOME INSIDE.", "TRY TALKING TO OBJECTS AND PEOPLE."};
        npc.behavior     = NpcBehavior::Idle;
        npc.InitRuntime(kTileSize);
        map.Npcs().push_back(npc);
    }

    return map;
}