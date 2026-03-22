#include "App.h"

App::App()
    : overworld_(360, 240) {
}

void App::Update(const InputState& in, float dt) {
    overworld_.Update(in, dt);
}

void App::Render(Renderer2D& r) {
    overworld_.Render(r);
}