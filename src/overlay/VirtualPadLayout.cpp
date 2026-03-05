#include "VirtualPadLayout.h"
#include <algorithm>
#include <cmath>

static float clampf(float v, float lo, float hi) {
    return std::max(lo, std::min(v, hi));
}

static void BuildDpad(const SDL_FRect& area, PadRects& out) {
    out.dpadArea = area;

    const float cellW = area.w / 3.0f;
    const float cellH = area.h / 3.0f;

    out.up    = SDL_FRect{ area.x + cellW,      area.y,             cellW, cellH };
    out.down  = SDL_FRect{ area.x + cellW,      area.y + 2 * cellH, cellW, cellH };
    out.left  = SDL_FRect{ area.x,              area.y + cellH,     cellW, cellH };
    out.right = SDL_FRect{ area.x + 2 * cellW,  area.y + cellH,     cellW, cellH };
}

static void BuildFaceButtons(const SDL_FRect& area, PadRects& out) {
    out.faceArea = area;

    const float s = std::min(area.w, area.h);
    const float b = s * 0.28f;

    const float cx = area.x + area.w * 0.5f;
    const float cy = area.y + area.h * 0.5f;

    const float gap = b * 0.15f;
    const float step = b + gap;

    // X up, B down, Y left, A right
    out.X = SDL_FRect{ cx - b * 0.5f,          cy - step - b * 0.5f, b, b };
    out.B = SDL_FRect{ cx - b * 0.5f,          cy + step - b * 0.5f, b, b };
    out.Y = SDL_FRect{ cx - step - b * 0.5f,   cy - b * 0.5f,        b, b };
    out.A = SDL_FRect{ cx + step - b * 0.5f,   cy - b * 0.5f,        b, b };
}

PadRects VirtualPadLayout::Compute(int winW, int winH, SDL_FRect viewport, ScreenMargins m) {
    PadRects r{};

    // Clamp margins to non-negative.
    m.left   = std::max(0.0f, m.left);
    m.right  = std::max(0.0f, m.right);
    m.top    = std::max(0.0f, m.top);
    m.bottom = std::max(0.0f, m.bottom);

    // Free area per margin.
    const float areaL = m.left   * (float)winH;
    const float areaR = m.right  * (float)winH;
    const float areaT = m.top    * (float)winW;
    const float areaB = m.bottom * (float)winW;

    enum class Region { Left, Right, Top, Bottom };

    // Start from Bottom to get a stable tie-break that naturally prefers Bottom when equal area.
    Region best = Region::Bottom;
    float bestArea = areaB;

    if (areaT > bestArea) { bestArea = areaT; best = Region::Top; }
    if (areaL > bestArea) { bestArea = areaL; best = Region::Left; }
    if (areaR > bestArea) { bestArea = areaR; best = Region::Right; }

    // Layout constants (window-space pixels).
    const float PAD_PADDING = 14.0f;
    const float MIN_STRIP   = 90.0f;
    const float SCALE_STRIP = 0.85f;
    const float SCALE_SIDE  = 0.60f;

    // If a horizontal placement is selected, prefer Bottom whenever it's viable.
    if ((best == Region::Top || best == Region::Bottom) && m.bottom >= MIN_STRIP) {
        best = Region::Bottom;
    }

    auto place_in_horizontal_strip = [&](bool atBottom) {
        const float freeH = atBottom ? m.bottom : m.top;
        float stripH = clampf(freeH, 140.0f, winH * 0.45f);

        float y = atBottom ? (viewport.y + viewport.h) : (viewport.y - stripH);
        y = clampf(y, 0.0f, (float)winH - stripH);

        // Split the strip: LEFT = face buttons, RIGHT = D-pad.
        SDL_FRect leftArea  { 0.0f,             y, (float)winW * 0.5f, stripH };
        SDL_FRect rightArea { (float)winW*0.5f, y, (float)winW * 0.5f, stripH };

        const float fSize = std::min(leftArea.w, leftArea.h) * SCALE_STRIP;
        const float dSize = std::min(rightArea.w, rightArea.h) * SCALE_STRIP;

        SDL_FRect fArea{
            std::round(leftArea.x + PAD_PADDING),
            std::round(leftArea.y + (leftArea.h - fSize) * 0.5f),
            std::round(fSize),
            std::round(fSize)
        };

        SDL_FRect dArea{
            std::round(rightArea.x + (rightArea.w - dSize - PAD_PADDING)),
            std::round(rightArea.y + (rightArea.h - dSize) * 0.5f),
            std::round(dSize),
            std::round(dSize)
        };

        BuildFaceButtons(fArea, r);
        BuildDpad(dArea, r);
    };

    auto place_in_vertical_sides = [&](bool dpadOnRight) {
        const float freeLeft  = m.left;
        const float freeRight = m.right;

        SDL_FRect leftStrip  { 0.0f,                 0.0f, freeLeft,  (float)winH };
        SDL_FRect rightStrip { (float)winW-freeRight,0.0f, freeRight, (float)winH };

        const bool hasLeft  = freeLeft  >= MIN_STRIP;
        const bool hasRight = freeRight >= MIN_STRIP;

        auto makeSquareInStrip = [&](SDL_FRect strip, float size, float centerY, float xPad) {
            size = std::min(size, strip.w - 2 * xPad);
            size = std::max(60.0f, size);

            const float x = strip.x + xPad + (strip.w - 2 * xPad - size) * 0.5f;
            const float y = centerY - size * 0.5f;

            return SDL_FRect{ std::round(x), std::round(y), std::round(size), std::round(size) };
        };

        const float dSizeBase = (float)winH * 0.28f;
        const float fSizeBase = (float)winH * 0.28f;

        if (hasLeft && hasRight) {
            // Split across sides: LEFT = face buttons, RIGHT = D-pad.
            SDL_FRect dStrip = dpadOnRight ? rightStrip : leftStrip;
            SDL_FRect fStrip = dpadOnRight ? leftStrip  : rightStrip;

            const float dSize = std::min(dSizeBase, dStrip.w) * SCALE_SIDE;
            const float fSize = std::min(fSizeBase, fStrip.w) * SCALE_SIDE;

            SDL_FRect dArea = makeSquareInStrip(dStrip, dSize, winH * 0.55f, PAD_PADDING);
            SDL_FRect fArea = makeSquareInStrip(fStrip, fSize, winH * 0.55f, PAD_PADDING);

            BuildFaceButtons(fArea, r);
            BuildDpad(dArea, r);
            return;
        }

        // Only one viable side: stack both on the same side.
        SDL_FRect strip = hasLeft ? leftStrip : rightStrip;
        const float maxW = strip.w;
        const float size = std::min(maxW, (float)winH * 0.30f) * SCALE_SIDE;

        SDL_FRect fArea = makeSquareInStrip(strip, size, winH * 0.35f, PAD_PADDING);
        SDL_FRect dArea = makeSquareInStrip(strip, size, winH * 0.62f, PAD_PADDING);

        BuildFaceButtons(fArea, r);
        BuildDpad(dArea, r);
    };

    switch (best) {
        case Region::Bottom:
            if (m.bottom >= MIN_STRIP) { place_in_horizontal_strip(true); return r; }
            break;
        case Region::Top:
            if (m.top >= MIN_STRIP) { place_in_horizontal_strip(false); return r; }
            break;

        // IMPORTANT:
        // We always want face buttons on the LEFT and D-pad on the RIGHT (when splitting sides).
        // Therefore, dpadOnRight must be true regardless of which side had the larger area.
        case Region::Left:
            if (m.left >= MIN_STRIP) { place_in_vertical_sides(true); return r; }
            break;
        case Region::Right:
            if (m.right >= MIN_STRIP) { place_in_vertical_sides(true); return r; }
            break;
    }

    // Fallback: bottom band in window space.
    {
        float stripH = clampf(winH * 0.28f, 140.0f, winH * 0.40f);
        float y = (float)winH - stripH;

        // LEFT = face buttons, RIGHT = D-pad.
        SDL_FRect leftArea  { 0.0f,             y, (float)winW * 0.5f, stripH };
        SDL_FRect rightArea { (float)winW*0.5f, y, (float)winW * 0.5f, stripH };

        const float fSize = std::min(leftArea.w, leftArea.h) * 0.80f;
        const float dSize = std::min(rightArea.w, rightArea.h) * 0.80f;

        SDL_FRect fArea{
            std::round(leftArea.x + PAD_PADDING),
            std::round(leftArea.y + (leftArea.h - fSize) * 0.5f),
            std::round(fSize),
            std::round(fSize)
        };

        SDL_FRect dArea{
            std::round(rightArea.x + (rightArea.w - dSize - PAD_PADDING)),
            std::round(rightArea.y + (rightArea.h - dSize) * 0.5f),
            std::round(dSize),
            std::round(dSize)
        };

        BuildFaceButtons(fArea, r);
        BuildDpad(dArea, r);
        return r;
    }
}