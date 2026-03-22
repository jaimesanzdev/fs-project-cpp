#pragma once

#include <array>
#include <string>
#include "../render/Renderer2D.h"

class BitmapFont {
public:
    void DrawText(Renderer2D& renderer,
                  int x,
                  int y,
                  const std::string& text,
                  Color color,
                  int scale) const;

private:
    using Glyph = std::array<unsigned char, 7>;

    static Glyph GetGlyph(char ch);
    void DrawGlyph(Renderer2D& renderer,
                   int x,
                   int y,
                   char ch,
                   Color color,
                   int scale) const;
};