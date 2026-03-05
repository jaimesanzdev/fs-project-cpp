#pragma once
#include <cstdint>

struct Color { uint8_t r, g, b, a; };

class Renderer2D {
public:
    virtual ~Renderer2D() = default;

    virtual void BeginFrame(Color clear) = 0;
    virtual void FillRect(int x, int y, int w, int h, Color c) = 0;
    virtual void EndFrame() = 0;
};