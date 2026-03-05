#pragma once
#include <SDL3/SDL.h>
#include "../core/Input.h"

class SdlPlatform {
public:
    bool Init(const char* title, int w, int h);
    void Shutdown();

    // Procesa eventos + calcula dt; devuelve false si hay que salir
    bool Pump(InputState& input);

    float DeltaSeconds() const { return dt_; }

    SDL_Window* Window() const { return window_; }
    SDL_Renderer* Renderer() const { return renderer_; }

    bool WindowResized() const { return resized_; }
    int WindowW() const { return winW_; }
    int WindowH() const { return winH_; }

    // --- NUEVO: puntero (mouse/touch simulado) en coordenadas de ventana ---
    bool PointerDown() const { return pointerDown_; }
    float PointerX() const { return pointerX_; }
    float PointerY() const { return pointerY_; }
    bool PointerMovedThisFrame() const { return pointerMoved_; }

private:
    void HandleKeyEvent(const SDL_KeyboardEvent& ke, InputState& input);

    SDL_Window* window_ = nullptr;
    SDL_Renderer* renderer_ = nullptr;

    uint64_t lastTicks_ = 0;
    float dt_ = 1.0f / 60.0f;

    bool resized_ = false;
    int winW_ = 0, winH_ = 0;

    // --- NUEVO: estado del puntero ---
    bool pointerDown_ = false;
    bool pointerMoved_ = false;   // true si hubo motion o click este frame
    float pointerX_ = 0.0f;
    float pointerY_ = 0.0f;
};