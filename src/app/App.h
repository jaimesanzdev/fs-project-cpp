#pragma once
#include "../core/Input.h"
#include "../render/Renderer2D.h"

class App {
public:
    void Update(const InputState& in, float dt);
    void Render(Renderer2D& r);

private:
    float x_ = 200.0f;
    float y_ = 150.0f;
};