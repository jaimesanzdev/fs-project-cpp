#include "DialogBox.h"
#include "BitmapFont.h"

void DialogBox::Open(const std::vector<std::string>& pages) {
    if (pages.empty()) return;

    open_          = true;
    pages_         = pages;
    pageIndex_     = 0;
    visibleChars_  = 0;
    charTimer_     = 0.0f;
}

void DialogBox::CompleteCurrentPage() {
    if (!open_ || pages_.empty()) return;
    visibleChars_ = static_cast<int>(pages_[pageIndex_].size());
}

bool DialogBox::IsCurrentPageComplete() const {
    if (!open_ || pages_.empty()) return true;
    return visibleChars_ >= static_cast<int>(pages_[pageIndex_].size());
}

void DialogBox::Advance() {
    if (!open_) return;

    // If typewriter is still going, complete the page first
    if (!IsCurrentPageComplete()) {
        CompleteCurrentPage();
        return;
    }

    ++pageIndex_;
    if (pageIndex_ >= static_cast<int>(pages_.size())) {
        Close();
    } else {
        visibleChars_ = 0;
        charTimer_    = 0.0f;
    }
}

void DialogBox::Close() {
    open_         = false;
    pageIndex_    = 0;
    visibleChars_ = 0;
    charTimer_    = 0.0f;
    pages_.clear();
}

bool DialogBox::IsOpen() const {
    return open_;
}

bool DialogBox::IsEmpty() const {
    return pages_.empty();
}

void DialogBox::Update(float dt) {
    if (!open_ || pages_.empty()) return;
    if (IsCurrentPageComplete()) return;

    charTimer_ += dt;
    while (charTimer_ >= kCharInterval) {
        charTimer_ -= kCharInterval;
        ++visibleChars_;

        if (IsCurrentPageComplete()) {
            charTimer_ = 0.0f;
            break;
        }
    }
}

void DialogBox::Render(Renderer2D& renderer,
                       const BitmapFont& font,
                       int viewW, int viewH) const {
    if (!open_ || pages_.empty()) return;

    const int boxX = 8;
    const int boxY = viewH - 52;
    const int boxW = viewW - 16;
    const int boxH = 44;

    // Border
    renderer.FillRect(boxX,     boxY,     boxW,     boxH,     {20,  20,  28,  255});
    renderer.FillRect(boxX + 2, boxY + 2, boxW - 4, boxH - 4, {240, 240, 240, 255});
    renderer.FillRect(boxX + 4, boxY + 4, boxW - 8, boxH - 8, {32,  32,  44,  255});

    // Draw only visible characters
    const std::string& page    = pages_[pageIndex_];
    const std::string  visible = page.substr(0, visibleChars_);
    font.DrawText(renderer, boxX + 8, boxY + 8, visible, {255, 255, 255, 255}, 1);

    // Advance indicator — only shown when page is complete and more pages remain
    if (IsCurrentPageComplete() &&
        pageIndex_ + 1 < static_cast<int>(pages_.size())) {
        renderer.FillRect(boxX + boxW - 10, boxY + boxH - 10, 4, 4,
                          {255, 220, 120, 255});
    }
}