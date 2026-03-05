#pragma once
#include <SDL3/SDL.h>

enum class Orientation {
    Portrait,
    Landscape
};

struct PadRects {
    // D-pad (4 directions)
    SDL_FRect up{}, down{}, left{}, right{};
    // Face buttons (A/B/X/Y)
    SDL_FRect A{}, B{}, X{}, Y{};
    // Optional debug areas
    SDL_FRect dpadArea{}, faceArea{};
};

struct ScreenMargins {
    float left, right, top, bottom;
};

class VirtualPadLayout {
public:
    // Computes pad rects in real window coordinates.
    static PadRects Compute(
        int winW, int winH,
        SDL_FRect viewport,
        ScreenMargins margins
    );

    static Orientation GetOrientation(int winW, int winH) {
        return (winW >= winH) ? Orientation::Landscape : Orientation::Portrait;
    }
};