#include "platform/SdlPlatform.h"
#include "render/SdlRenderer2D.h"
#include "app/App.h"
#include "overlay/VirtualPadOverlay.h"
#include <iostream>

int main() {
    SdlPlatform plat;
    if (!plat.Init("FS Project", 960, 540)) {
        std::cerr << "Platform init failed: '" << SDL_GetError() << "'\n";
        return 1;
    }

    // Resolución virtual 3:2
    constexpr int VW = 360;
    constexpr int VH = 240;

    // Constructor correcto: renderer SDL + vw + vh
    SdlRenderer2D renderer(plat.Renderer(), VW, VH);
    App app;
    InputState input;

    VirtualPadOverlay vpad;
    vpad.SetEnabled(false); // OFF por defecto en PC

    bool running = true;
    while (running) {
        running = plat.Pump(input);

        // Toggle del pad virtual con F2 (SDL3 devuelve const bool*)
        const bool* keys = SDL_GetKeyboardState(nullptr);
        static bool prevF2 = false;
        const bool currF2 = keys[SDL_SCANCODE_F2];
        if (currF2 && !prevF2) {
            vpad.SetEnabled(!vpad.Enabled());
        }
        prevF2 = currF2;

        // Si la ventana cambió de tamaño, recalculamos viewport
        if (plat.WindowResized()) {
            renderer.OnWindowResized(plat.WindowW(), plat.WindowH());
        }

        // Actualizar layout del pad virtual según viewport/márgenes
        if (vpad.Enabled()) {
            vpad.UpdateLayout(
                renderer.WindowW(),
                renderer.WindowH(),
                renderer.Viewport(),
                renderer.Margins()
            );

            // Si hay puntero (mouse/touch) lo usamos para hit-test
            if (plat.PointerDown() || plat.PointerMovedThisFrame()) {
                vpad.HandlePointer(
                    input,
                    plat.PointerDown(),
                    plat.PointerX(),
                    plat.PointerY()
                );
            }
        }

        // Update lógica del juego
        app.Update(input, plat.DeltaSeconds());

        // --- RENDER en resolución virtual (VW x VH) ---
        renderer.BeginFrame({0, 0, 0, 255});
        app.Render(renderer);

        // HUD de debug (botones A/B/X/Y dibujados en coords virtuales)
        /*
        auto draw_button = [&](int x, int y, Action a, Color on, Color off) {
            const bool down = input.a[(int)a].down;
            renderer.FillRect(x, y, 22, 22, down ? on : off);
        };
        draw_button(12, 12, Action::A, {0, 255, 0, 255}, {0, 80, 0, 255});
        draw_button(40, 12, Action::B, {255, 0, 0, 255}, {80, 0, 0, 255});
        draw_button(68, 12, Action::X, {0, 128, 255, 255}, {0, 40, 80, 255});
        draw_button(96, 12, Action::Y, {255, 255, 0, 255}, {80, 80, 0, 255});
        */
        
        // Pasamos a window space sin presentar aún
        renderer.EndFrameNoPresent();

        //renderer.DebugDrawViewportOverlay();

        // Dibujar overlay (si está habilitado)
        if (vpad.Enabled()) {
            vpad.Draw(renderer.Raw());
        }

        // Finalmente present
        renderer.Present();
    }

    plat.Shutdown();
    return 0;
}