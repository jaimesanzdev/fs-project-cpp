#include "SdlPlatform.h"
#include <algorithm>

static bool KeyToAction(SDL_Keycode key, Action& out) {
    switch (key) {
        case SDLK_UP:    out = Action::Up; return true;
        case SDLK_DOWN:  out = Action::Down; return true;
        case SDLK_LEFT:  out = Action::Left; return true;
        case SDLK_RIGHT: out = Action::Right; return true;

        case SDLK_Z: out = Action::A; return true;
        case SDLK_X: out = Action::B; return true;
        case SDLK_C: out = Action::X; return true;
        case SDLK_V: out = Action::Y; return true;

        default: return false;
    }
}

bool SdlPlatform::Init(const char* title, int w, int h) {
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS)) {
        return false;
    }

    window_ = SDL_CreateWindow(title, w, h, SDL_WINDOW_RESIZABLE);
    if (!window_) return false;

    renderer_ = SDL_CreateRenderer(window_, nullptr);
    if (!renderer_) return false;

    SDL_GetWindowSize(window_, &winW_, &winH_);
    resized_ = true;

    // Estado inicial del puntero
    pointerDown_ = false;
    pointerMoved_ = false;
    pointerX_ = 0.0f;
    pointerY_ = 0.0f;

    lastTicks_ = SDL_GetTicks();
    dt_ = 1.0f / 60.0f;
    return true;
}

void SdlPlatform::Shutdown() {
    if (renderer_) { SDL_DestroyRenderer(renderer_); renderer_ = nullptr; }
    if (window_)   { SDL_DestroyWindow(window_); window_ = nullptr; }
    SDL_Quit();
}

void SdlPlatform::HandleKeyEvent(const SDL_KeyboardEvent& ke, InputState& input) {
    Action act;
    if (!KeyToAction(ke.key, act)) return;
    input.Set(act, ke.down != 0);
}

bool SdlPlatform::Pump(InputState& input) {
    input.BeginFrame();
    resized_ = false;

    // Nuevo: cada frame reseteamos el flag de movimiento del puntero
    pointerMoved_ = false;

    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        if (e.type == SDL_EVENT_QUIT) return false;

        // Teclado (acciones)
        if (e.type == SDL_EVENT_KEY_DOWN || e.type == SDL_EVENT_KEY_UP) {
            HandleKeyEvent(e.key, input);
        }

        // Resize de ventana
        if (e.type == SDL_EVENT_WINDOW_RESIZED) {
            winW_ = e.window.data1;
            winH_ = e.window.data2;
            resized_ = true;
        }

        // --- Nuevo: Mouse como puntero (simula touch) ---
        if (e.type == SDL_EVENT_MOUSE_MOTION) {
            pointerX_ = e.motion.x;
            pointerY_ = e.motion.y;
            pointerMoved_ = true;
        }

        if (e.type == SDL_EVENT_MOUSE_BUTTON_DOWN || e.type == SDL_EVENT_MOUSE_BUTTON_UP) {
            pointerX_ = e.button.x;
            pointerY_ = e.button.y;
            pointerDown_ = (e.type == SDL_EVENT_MOUSE_BUTTON_DOWN);
            pointerMoved_ = true;
        }
    }

    const uint64_t now = SDL_GetTicks();
    const uint64_t diff = now - lastTicks_;
    lastTicks_ = now;

    dt_ = std::clamp(diff / 1000.0f, 0.0f, 0.05f);
    return true;
}