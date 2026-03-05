#pragma once
#include <SDL3/SDL.h>
#include "../core/Input.h"
#include "VirtualPadLayout.h"

class SdlRenderer2D; // forward

class VirtualPadOverlay {
public:
    void SetEnabled(bool e) { enabled_ = e; }
    bool Enabled() const { return enabled_; }

    // Llamar cada frame: actualiza rects si cambió ventana/viewport
    void UpdateLayout(int winW, int winH, SDL_FRect viewport, ScreenMargins margins);

    // Procesar puntero (mouse/touch). Para PC: mouse. Para Android: touch.
    // wx/wy en coordenadas de ventana real.
    void HandlePointer(InputState& input, bool down, float wx, float wy);

    // Debug draw overlay (sobre la ventana real)
    void Draw(SDL_Renderer* sdlRenderer);

private:
    bool enabled_ = false;
    PadRects rects_{};
    bool haveLayout_ = false;

    // Estado del puntero actual (para “mantener pulsado”)
    bool pointerDown_ = false;
    float px_ = 0, py_ = 0;

    void ApplyHit(InputState& input, bool down, float wx, float wy);
    static bool Hit(const SDL_FRect& r, float x, float y);
};