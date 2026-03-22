#pragma once
#include "../core/Input.h"
#include "../render/Renderer2D.h"
#include "../game/OverworldState.h"

class App {
public:
    App();

    void Update(const InputState& in, float dt);
    void Render(Renderer2D& r);

private:
    OverworldState overworld_;
};