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
        npc.pages        = {"I GUARD THIS HOUSE.", "ONE DAY THIS WILL BE A REAL QUEST.", "asdkasmASMkcoeit ASKDALSDKJSA IEIRIEWRFJOUASD JDKSLFAS DFISFOAÑSÑDFIKA SFFA"};
        npc.behavior     = NpcBehavior::Patrol;
        npc.patrolRoute  = {
            {27,12},{26,12},{25,12},
            {25,13},{26,13},{27,13},
        };
        npc.idleDuration = 0.3f;
        npc.InitRuntime(kTileSize);
        map.Npcs().push_back(npc);
    }

    // Enemy NPC
    {
        Npc npc;
        npc.originX      = 20;
        npc.originY      = 10;
        npc.facing       = Direction::Down;
        npc.solid        = true;
        npc.behavior     = NpcBehavior::Random;
        npc.area.type    = NpcAreaType::Radius;
        npc.area.radius  = 2;
        npc.idleDuration = 1.5f;

        npc.scriptFactory = [](FlagRegistry& flags) -> EventScript {
            EventScript script;
            script.Add<FacePlayerAction>(Direction::Down);
            script.Add<WaitAction>(0.2f);
            script.Add<DialogAction>(std::vector<std::string>{
                "A WILD SLIME APPEARS!"
            });
            script.Add<FadeOutAction>(0.4f);
            script.Add<StartBattleAction>("SLIME");
            script.Add<FadeInAction>(0.4f);
            script.Add<DialogAction>(std::vector<std::string>{
                "YOU ESCAPED!"
            });
            return script;
        };

        npc.InitRuntime(kTileSize);
        map.Npcs().push_back(npc);
    }

// Step trigger 1
map.StepTriggers().push_back({
    10, 8,
    [](FlagRegistry& flags) -> EventScript {
        if (flags.Get("first_trigger_done")) return EventScript{};

        EventScript script;
        script.Add<CallbackAction>([](FlagRegistry& f) {
            f.Set("first_trigger_done", true);
        });
        script.Add<DialogAction>(std::vector<std::string>{
            "YOU STEPPED ON A TRIGGER!",
            "THIS IS YOUR FIRST EVENT."
        });
        script.Add<WaitAction>(0.5f);
        script.Add<DialogAction>(std::vector<std::string>{
            "EVENTS CAN CHAIN ACTIONS."
        });
        return script;
    }
});

// Step trigger 2
map.StepTriggers().push_back({
    12, 10,
    [](FlagRegistry& flags) -> EventScript {
        if (flags.Get("npc_face_done")) return EventScript{};

        EventScript script;
        script.Add<CallbackAction>([](FlagRegistry& f) {
            f.Set("npc_face_done", true);
        });
        script.Add<FaceNpcAction>(0, Direction::Down);
        script.Add<WaitAction>(1.0f);
        script.Add<DialogAction>(std::vector<std::string>{
            "HEY! YOU STEPPED ON MY TILE.",
            "I AM NOW FACING DOWN."
        });
        return script;
    }
});

// Flag trigger
map.StepTriggers().push_back({
    3, 8,
    [](FlagRegistry& flags) -> EventScript {
        // Only fires once.
        if (flags.Get("intro_done")) return EventScript{};

        EventScript script;
        script.Add<CallbackAction>([](FlagRegistry& f) {
            f.Set("intro_done", true);
        });
        script.Add<FaceNpcAction>(0, Direction::Down);
        script.Add<WaitAction>(0.3f);
        script.Add<DialogAction>(std::vector<std::string>{
            "HEY! YOU STEPPED ON MY TILE.",
            "THIS ONLY HAPPENS ONCE."
        });
        return script;
    }
});

map.StepTriggers().push_back({
    8, 8,
    [](FlagRegistry& flags) -> EventScript {
        if (flags.Get("cutscene_done")) return EventScript{};

        EventScript script;
        script.Add<CallbackAction>([](FlagRegistry& f) {
            f.Set("cutscene_done", true);
        });
        script.Add<FadeOutAction>(1.0f);
        script.Add<FacePlayerAction>(Direction::Down);
        script.Add<FadeInAction>(1.0f);
        script.Add<WaitAction>(0.2f);
        script.Add<FaceNpcAction>(0, Direction::Right);
        script.Add<MoveNpcAction>(0, 14, 14);
        script.Add<DialogAction>(std::vector<std::string>{
            "I WALKED OVER TO YOU.",
            "EVENTS ARE WORKING!"
        });
        script.Add<MovePlayerAction>(10, 8);
        script.Add<DialogAction>(std::vector<std::string>{
            "AND THE PLAYER MOVED TOO."
        });
        return script;
    }
});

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