#include "OverworldState.h"
#include "MapBuilder.h"
#include "TileSet.h"
#include <algorithm>

namespace {
    template <typename T>
    T Clamp(T v, T lo, T hi) {
        return std::max(lo, std::min(v, hi));
    }
}

OverworldState::OverworldState(int viewW, int viewH)
    : viewW_(viewW), viewH_(viewH) {
    maps_.push_back(MapBuilder::BuildOverworld());
    maps_.push_back(MapBuilder::BuildHouseInterior());

    currentMapId_ = 0;
    player_.SetStartPosition(6, 8, kTileSize);

    UpdateCamera();
}

void OverworldState::Update(const InputState& input, float dt) {
    animTimer_ += dt;

    const bool interactDown    = IsInteractPressed(input);
    const bool interactPressed = interactDown && !prevInteractDown_;

    if (dialogBox_.IsOpen()) {
        if (interactPressed) {
            AdvanceDialog();
        }
        prevInteractDown_ = interactDown;
        UpdateCamera();
        return;
    }

    if (!player_.IsMoving() && interactPressed) {
        TryInteract();
    }

    if (!dialogBox_.IsOpen()) {
        if (player_.IsMoving()) {
            player_.UpdateMove(dt);
            if (!player_.IsMoving()) {
                TryEnterWarp();
            }
        } else {
            player_.TryStartMove(input, kWalkSpeed, kRunSpeed, kTileSize,
                [&](int tx, int ty) {
                    return CurrentMap().IsSolid(tx, ty);
                });
        }
    }

    UpdateNpcs(dt);
    UpdateCamera();
    prevInteractDown_ = interactDown;
}

void OverworldState::UpdateNpcs(float dt) {
    const int playerTileX = player_.TileX();
    const int playerTileY = player_.TileY();

    for (Npc& npc : CurrentMap().Npcs()) {
        npc.Update(dt, kTileSize, [&](int tx, int ty) {
            // Blocked by map geometry or other NPCs
            if (CurrentMap().IsSolid(tx, ty)) {
                return true;
            }
            // Blocked by player position
            if (tx == playerTileX && ty == playerTileY) {
                return true;
            }
            return false;
        });
    }
}

void OverworldState::Render(Renderer2D& r) const {
    RenderMap(r);
    RenderNpcs(r);
    RenderPlayer(r);
    RenderDialog(r);
}

Map& OverworldState::CurrentMap() {
    return maps_[currentMapId_];
}

const Map& OverworldState::CurrentMap() const {
    return maps_[currentMapId_];
}

bool OverworldState::IsInteractPressed(const InputState& input) const {
    return input.a[(int)Action::A].down;
}

void OverworldState::UpdateCamera() {
    const float playerCenterX = player_.WorldX() + kTileSize * 0.5f;
    const float playerCenterY = player_.WorldY() + kTileSize * 0.5f;

    const float mapPixelW = static_cast<float>(CurrentMap().GetWidth()  * kTileSize);
    const float mapPixelH = static_cast<float>(CurrentMap().GetHeight() * kTileSize);

    cameraX_ = playerCenterX - viewW_ * 0.5f;
    cameraY_ = playerCenterY - viewH_ * 0.5f;

    const float maxCameraX = std::max(0.0f, mapPixelW - viewW_);
    const float maxCameraY = std::max(0.0f, mapPixelH - viewH_);

    cameraX_ = Clamp(cameraX_, 0.0f, maxCameraX);
    cameraY_ = Clamp(cameraY_, 0.0f, maxCameraY);
}

void OverworldState::TryEnterWarp() {
    const Warp* warp = CurrentMap().FindWarpAt(player_.TileX(), player_.TileY());
    if (!warp) return;
    ApplyWarp(*warp);
}

void OverworldState::ApplyWarp(const Warp& warp) {
    currentMapId_ = warp.targetMapId;
    player_.SetStartPosition(warp.targetX, warp.targetY, kTileSize, warp.targetFacing);
    dialogBox_.Close();
    UpdateCamera();
}

void OverworldState::TryInteract() {
    int dx = 0;
    int dy = 0;
    player_.GetFacingDelta(dx, dy);

    const int targetX = player_.TileX() + dx;
    const int targetY = player_.TileY() + dy;

    const Npc* npc = CurrentMap().FindNpcAt(targetX, targetY);
    if (npc) {
        OpenDialog(npc->pages);
        return;
    }

    const Interaction* interaction = CurrentMap().FindInteractionAt(targetX, targetY);
    if (interaction) {
        OpenDialog(interaction->pages);
    }
}

void OverworldState::OpenDialog(const std::vector<std::string>& pages) {
    dialogBox_.Open(pages);
}

void OverworldState::AdvanceDialog() {
    dialogBox_.Advance();
}

void OverworldState::RenderMap(Renderer2D& r) const {
    const Map& map = CurrentMap();

    const int firstTileX = std::max(0, static_cast<int>(cameraX_) / kTileSize);
    const int firstTileY = std::max(0, static_cast<int>(cameraY_) / kTileSize);
    const int lastTileX  = std::min(map.GetWidth()  - 1, (static_cast<int>(cameraX_) + viewW_) / kTileSize + 1);
    const int lastTileY  = std::min(map.GetHeight() - 1, (static_cast<int>(cameraY_) + viewH_) / kTileSize + 1);

    for (int ty = firstTileY; ty <= lastTileY; ++ty) {
        for (int tx = firstTileX; tx <= lastTileX; ++tx) {
            const TileType        tile    = map.GetTile(tx, ty);
            const TileDef&        def     = TileSet::Get(tile);
            const int             frame   = TileSet::CurrentFrame(def, animTimer_);
            const TileDef::Frame& f       = def.frames[frame];
            const int             screenX = tx * kTileSize - static_cast<int>(cameraX_);
            const int             screenY = ty * kTileSize - static_cast<int>(cameraY_);

            r.FillRect(screenX, screenY, kTileSize, kTileSize, def.baseColor);

            for (int i = 0; i < f.count; ++i) {
                const TileDef::DetailRect& d = f.rects[i];
                r.FillRect(screenX + d.x, screenY + d.y, d.w, d.h, d.color);
            }
        }
    }
}

void OverworldState::RenderNpcs(Renderer2D& r) const {
    for (const Npc& npc : CurrentMap().Npcs()) {
        RenderNpc(r, npc);
    }
}

void OverworldState::RenderNpc(Renderer2D& r, const Npc& npc) const {
    const int screenX = static_cast<int>(npc.worldX - cameraX_);
    const int screenY = static_cast<int>(npc.worldY - cameraY_);

    r.FillRect(screenX + 3, screenY + 13, 10, 2, {0,   0,   0,   90});
    r.FillRect(screenX + 2, screenY + 2,  12, 9, {235, 210, 120, 255});
    r.FillRect(screenX + 4, screenY + 4,  8,  4, {120, 60,  180, 255});

    switch (npc.animFrame) {
        case 0:
            r.FillRect(screenX + 4, screenY + 11, 8, 4, {80, 40, 120, 255});
            break;
        case 1:
            r.FillRect(screenX + 3, screenY + 11, 4, 4, {80, 40, 120, 255});
            r.FillRect(screenX + 8, screenY + 12, 4, 3, {80, 40, 120, 255});
            break;
        case 2:
            r.FillRect(screenX + 3, screenY + 12, 4, 3, {80, 40, 120, 255});
            r.FillRect(screenX + 8, screenY + 11, 4, 4, {80, 40, 120, 255});
            break;
    }

    switch (npc.facing) {
        case Direction::Down:  r.FillRect(screenX + 6,  screenY + 10, 4, 2, {40, 40, 40, 255}); break;
        case Direction::Up:    r.FillRect(screenX + 6,  screenY + 4,  4, 2, {40, 40, 40, 255}); break;
        case Direction::Left:  r.FillRect(screenX + 4,  screenY + 7,  2, 4, {40, 40, 40, 255}); break;
        case Direction::Right: r.FillRect(screenX + 10, screenY + 7,  2, 4, {40, 40, 40, 255}); break;
    }
}

void OverworldState::RenderPlayer(Renderer2D& r) const {
    const int screenX = static_cast<int>(player_.WorldX() - cameraX_);
    const int screenY = static_cast<int>(player_.WorldY() - cameraY_);
    const int frame   = player_.AnimFrame();

    r.FillRect(screenX + 3, screenY + 13, 10, 2, {0,   0,   0,   90});
    r.FillRect(screenX + 2, screenY + 2,  12, 9, {235, 235, 235, 255});
    r.FillRect(screenX + 4, screenY + 4,  8,  4, {40,  80,  200, 255});

    switch (frame) {
        case 0:
            r.FillRect(screenX + 4, screenY + 11, 8, 4, {60, 60, 160, 255});
            break;
        case 1:
            r.FillRect(screenX + 3, screenY + 11, 4, 4, {60, 60, 160, 255});
            r.FillRect(screenX + 8, screenY + 12, 4, 3, {60, 60, 160, 255});
            break;
        case 2:
            r.FillRect(screenX + 3, screenY + 12, 4, 3, {60, 60, 160, 255});
            r.FillRect(screenX + 8, screenY + 11, 4, 4, {60, 60, 160, 255});
            break;
    }

    switch (player_.Facing()) {
        case Direction::Down:  r.FillRect(screenX + 6,  screenY + 10, 4, 2, {220, 60, 60, 255}); break;
        case Direction::Up:    r.FillRect(screenX + 6,  screenY + 4,  4, 2, {220, 60, 60, 255}); break;
        case Direction::Left:  r.FillRect(screenX + 4,  screenY + 7,  2, 4, {220, 60, 60, 255}); break;
        case Direction::Right: r.FillRect(screenX + 10, screenY + 7,  2, 4, {220, 60, 60, 255}); break;
    }
}

void OverworldState::RenderDialog(Renderer2D& r) const {
    dialogBox_.Render(r, font_, viewW_, viewH_);
}