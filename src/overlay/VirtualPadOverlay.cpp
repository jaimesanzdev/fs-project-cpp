#include "VirtualPadOverlay.h"

bool VirtualPadOverlay::Hit(const SDL_FRect& r, float x, float y) {
    return x >= r.x && x < (r.x + r.w) && y >= r.y && y < (r.y + r.h);
}

void VirtualPadOverlay::UpdateLayout(int winW, int winH, SDL_FRect viewport, ScreenMargins margins) {
    rects_ = VirtualPadLayout::Compute(winW, winH, viewport, margins);
    haveLayout_ = true;
}

void VirtualPadOverlay::HandlePointer(InputState& input, bool down, float wx, float wy) {
    if (!enabled_ || !haveLayout_) return;

    pointerDown_ = down;
    px_ = wx; py_ = wy;

    ApplyHit(input, down, wx, wy);

    // Si sueltas, libera todo (no queremos “stuck keys”)
    if (!down) {
        input.Set(Action::Up, false);
        input.Set(Action::Down, false);
        input.Set(Action::Left, false);
        input.Set(Action::Right, false);
        input.Set(Action::A, false);
        input.Set(Action::B, false);
        input.Set(Action::X, false);
        input.Set(Action::Y, false);
    }
}

void VirtualPadOverlay::ApplyHit(InputState& input, bool down, float wx, float wy) {
    // Direcciones
    input.Set(Action::Up,    down && Hit(rects_.up, wx, wy));
    input.Set(Action::Down,  down && Hit(rects_.down, wx, wy));
    input.Set(Action::Left,  down && Hit(rects_.left, wx, wy));
    input.Set(Action::Right, down && Hit(rects_.right, wx, wy));

    // Botones
    input.Set(Action::A, down && Hit(rects_.A, wx, wy));
    input.Set(Action::B, down && Hit(rects_.B, wx, wy));
    input.Set(Action::X, down && Hit(rects_.X, wx, wy));
    input.Set(Action::Y, down && Hit(rects_.Y, wx, wy));
}

void VirtualPadOverlay::Draw(SDL_Renderer* r) {
    if (!enabled_ || !haveLayout_) return;

    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);

    auto draw = [&](const SDL_FRect& rr, int R, int G, int B, int A) {
        SDL_SetRenderDrawColor(r, (Uint8)R, (Uint8)G, (Uint8)B, (Uint8)A);
        SDL_RenderFillRect(r, &rr);
        SDL_SetRenderDrawColor(r, 255, 255, 255, 120);
        SDL_RenderRect(r, &rr);
    };

    // Areas
    draw(rects_.dpadArea, 255, 255, 255, 25);
    draw(rects_.faceArea, 255, 255, 255, 25);

    // D-pad
    draw(rects_.up,    255, 255, 255, 40);
    draw(rects_.down,  255, 255, 255, 40);
    draw(rects_.left,  255, 255, 255, 40);
    draw(rects_.right, 255, 255, 255, 40);

    // Buttons
    draw(rects_.A,  0, 255, 0, 60);
    draw(rects_.B,  255, 0, 0, 60);
    draw(rects_.X,  0, 128, 255, 60);
    draw(rects_.Y,  255, 255, 0, 60);

    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
}