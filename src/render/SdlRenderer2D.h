#pragma once
#include "Renderer2D.h"
#include <SDL3/SDL.h>
#include "../overlay/VirtualPadLayout.h"  // ScreenMargins

class SdlRenderer2D final : public Renderer2D {
public:
    SdlRenderer2D(SDL_Renderer* r, int vw, int vh);

    void OnWindowResized(int winW, int winH);

    void BeginFrame(Color clear) override;
    void FillRect(int x, int y, int w, int h, Color c) override;

    // Mantén por compatibilidad (por ahora)
    void EndFrame() override;

    // NUEVO: para overlays
    void EndFrameNoPresent();
    void Present();
    SDL_Renderer* Raw() const { return r_; }

    void DebugDrawViewportOverlay();

    int VirtualW() const { return vw_; }
    int VirtualH() const { return vh_; }

    SDL_FRect Viewport() const { return dst_; }
    int Scale() const { return scale_; }
    ScreenMargins Margins() const;

    int WindowW() const { return winW_; }
    int WindowH() const { return winH_; }

private:
    void RecomputeDestinationRect(int winW, int winH);

    SDL_Renderer* r_ = nullptr;
    int vw_ = 0, vh_ = 0;
    SDL_Texture* target_ = nullptr;

    SDL_FRect dst_{};
    int winW_ = 0, winH_ = 0;
    int scale_ = 1;
};