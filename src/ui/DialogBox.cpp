#include "DialogBox.h"
#include "BitmapFont.h"

void DialogBox::Open(const std::vector<std::string>& pages) {
    if (pages.empty()) {
        return;
    }

    open_ = true;
    pages_ = pages;
    pageIndex_ = 0;
}

void DialogBox::Advance() {
    if (!open_) {
        return;
    }

    ++pageIndex_;
    if (pageIndex_ >= static_cast<int>(pages_.size())) {
        Close();
    }
}

void DialogBox::Close() {
    open_ = false;
    pages_.clear();
    pageIndex_ = 0;
}

bool DialogBox::IsOpen() const {
    return open_;
}

bool DialogBox::IsEmpty() const {
    return pages_.empty();
}

void DialogBox::Render(Renderer2D& renderer,
                       const BitmapFont& font,
                       int viewW,
                       int viewH) const {
    if (!open_ || pages_.empty()) {
        return;
    }

    const int boxX = 12;
    const int boxY = viewH - 76;
    const int boxW = viewW - 24;
    const int boxH = 64;

    renderer.FillRect(boxX, boxY, boxW, boxH, { 20, 20, 28, 255 });
    renderer.FillRect(boxX + 2, boxY + 2, boxW - 4, boxH - 4, { 240, 240, 240, 255 });
    renderer.FillRect(boxX + 6, boxY + 6, boxW - 12, boxH - 12, { 32, 32, 44, 255 });

    const std::string& page = pages_[pageIndex_];
    font.DrawText(renderer, boxX + 14, boxY + 14, page, { 255, 255, 255, 255 }, 2);

    if (pageIndex_ + 1 < static_cast<int>(pages_.size())) {
        font.DrawText(renderer, boxX + boxW - 42, boxY + boxH - 18, "A", { 255, 220, 120, 255 }, 2);
    }
}