#include "TileSet.h"
#include <cassert>
#include <cmath>

static const TileDef kTileDefs[] = {

    // Grass (static)
    {
        {74, 156, 74, 255},
        false,
        {
            { { {3, 3, 2, 2, {92, 184, 92, 255}}, {10, 8, 2, 2, {92, 184, 92, 255}} }, 2 },
        },
        1
    },

    // Path (static)
    {
        {196, 172, 122, 255},
        false,
        {
            { { {4, 5, 2, 2, {170, 146, 100, 255}}, {11, 10, 2, 2, {170, 146, 100, 255}} }, 2 },
        },
        1
    },

    // Water (animated, 2 frames)
    {
        {64, 112, 220, 255},
        true,
        {
            { { {2, 4, 4, 2, {110, 150, 240, 255}}, {9, 9, 4, 2, {110, 150, 240, 255}} }, 2 },
            { { {4, 6, 4, 2, {130, 170, 245, 255}}, {7, 11, 4, 2, {130, 170, 245, 255}} }, 2 },
        },
        2
    },

    // Wall (static)
    {
        {84, 92, 96, 255},
        true,
        {
            { { {2, 2, 12, 12, {104, 112, 116, 255}} }, 1 },
        },
        1
    },

    // Door (static)
    {
        {140, 80, 42, 255},
        false,
        {
            { { {4, 2, 8, 12, {160, 94, 50, 255}} }, 1 },
        },
        1
    },

    // Floor (static)
    {
        {168, 138, 98, 255},
        false,
        {
            { { {3, 3, 10, 10, {182, 152, 110, 255}} }, 1 },
        },
        1
    },

    // Sign (static)
    {
        {190, 150, 80, 255},
        false,
        {
            { { {5, 2, 6, 7, {120, 86, 46, 255}}, {7, 9, 2, 5, {100, 68, 34, 255}} }, 2 },
        },
        1
    },
};

static constexpr int kTileDefCount = sizeof(kTileDefs) / sizeof(kTileDefs[0]);

const TileDef& TileSet::Get(TileType tile) {
    const int index = static_cast<int>(tile);
    assert(index >= 0 && index < kTileDefCount);
    return kTileDefs[index];
}

int TileSet::CurrentFrame(const TileDef& def, float animTimer, float frameDuration) {
    if (def.frameCount <= 1) {
        return 0;
    }

    const int frame = static_cast<int>(std::floor(animTimer / frameDuration));
    return frame % def.frameCount;
}