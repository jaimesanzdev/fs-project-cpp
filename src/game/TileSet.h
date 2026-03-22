#pragma once
#include "../render/Renderer2D.h"
#include "Map.h"

struct TileDef {
    Color baseColor;
    bool  solid;

    struct DetailRect {
        int x, y, w, h;
        Color color;
    };

    static constexpr int kMaxDetails = 4;
    static constexpr int kMaxFrames  = 4;

    struct Frame {
        DetailRect rects[kMaxDetails] = {};
        int        count              = 0;
    };

    Frame frames[kMaxFrames] = {};
    int   frameCount         = 1;
};

class TileSet {
public:
    static const TileDef& Get(TileType tile);
    static int CurrentFrame(const TileDef& def, float animTimer, float frameDuration = 0.4f);
};