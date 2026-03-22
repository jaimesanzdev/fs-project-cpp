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

    bool IsOpen()     const;
    bool IsEmpty()    const;

    // Call every frame to advance the typewriter effect.
    void Update(float dt);

    void Render(Renderer2D& renderer,
                const BitmapFont& font,
                int viewW, int viewH) const;

private:
    // Completes the typewriter instantly for the current page.
    void CompleteCurrentPage();

    bool IsCurrentPageComplete() const;

    bool open_      = false;
    int  pageIndex_ = 0;
    std::vector<std::string> pages_;

    // Typewriter state
    int   visibleChars_ = 0;
    float charTimer_    = 0.0f;

    static constexpr float kCharInterval = 0.04f; // seconds per character
};