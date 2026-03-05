#include "App.h"

void App::Update(const InputState& in, float dt) {
    const float speed = 240.0f;

    if (in.a[(int)Action::Left].down)  x_ -= speed * dt;
    if (in.a[(int)Action::Right].down) x_ += speed * dt;
    if (in.a[(int)Action::Up].down)    y_ -= speed * dt;
    if (in.a[(int)Action::Down].down)  y_ += speed * dt;
}

void App::Render(Renderer2D& r) {
    // Player
    r.FillRect((int)x_, (int)y_, 32, 32, {255, 255, 255, 255});

    // Indicadores de botones A/B/X/Y (HUD simple)
    // Se iluminan si están pulsados (lo haremos con color en main por ahora si quieres),
    // pero aquí mantenemos solo el player para que App no dependa del input.
}