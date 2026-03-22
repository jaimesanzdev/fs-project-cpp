#pragma once

#include <string>
#include <vector>
#include "../render/Renderer2D.h"

class BitmapFont;

class DialogBox {
public:
    void Open(const std::vector<std::string>& pages);
    void Advance();
    void Close();

    bool IsOpen() const;
    bool IsEmpty() const;

    void Render(Renderer2D& renderer,
                const BitmapFont& font,
                int viewW,
                int viewH) const;

private:
    bool open_ = false;
    std::vector<std::string> pages_;
    int pageIndex_ = 0;
};