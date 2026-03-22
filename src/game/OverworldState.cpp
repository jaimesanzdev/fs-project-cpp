#include "OverworldState.h"
#include "MapBuilder.h"
#include "TileSet.h"
#include "EventAction.h"
#include "../app/App.h"
#include <algorithm>

namespace {
    template <typename T>
    T Clamp(T v, T lo, T hi) {
        return std::max(lo, std::min(v, hi));
    }

    int Sign(int v) {
        return (v > 0) - (v < 0);
    }
}

OverworldState::OverworldState(int viewW, int viewH, App& app)
    : viewW_(viewW), viewH_(viewH), app_(app) {
    maps_.push_back(MapBuilder::BuildOverworld());
    maps_.push_back(MapBuilder::BuildHouseInterior());

    currentMapId_ = 0;
    player_.SetStartPosition(6, 8, kTileSize);

    UpdateCamera();
}

void OverworldState::Update(const InputState& input, float dt) {
    animTimer_ += dt;
    dialogBox_.Update(dt);

    if (eventSystem_.IsRunning()) {
        eventSystem_.Update(dt, input, *this, app_, flags_);
        UpdateNpcs(dt);
        UpdateCamera();
        return;
    }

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
        UpdatePlayer(input, dt);
    }

    UpdateNpcs(dt);
    UpdateCamera();
    prevInteractDown_ = interactDown;
}

void OverworldState::UpdatePlayer(const InputState& input, float dt) {
    if (player_.IsMoving()) {
        player_.UpdateMove(dt);

        if (!player_.IsMoving()) {
            BuildReservedTiles();
            TryEnterWarp();
            TryStepTrigger();
        }
    } else {
        player_.UpdateIdle(dt);

        BuildReservedTiles();

        player_.TryStartMove(input, kWalkSpeed, kRunSpeed, kTileSize,
            [&](int tx, int ty) {
                if (CurrentMap().IsSolid(tx, ty)) return true;
                if (IsTileReserved(tx, ty)) return true;
                return false;
            });

        if (player_.IsMoving()) {
            BuildReservedTiles();
        }
    }
}

void OverworldState::BuildReservedTiles() {
    reservedTiles_.clear();

    reservedTiles_.insert({player_.TileX(), player_.TileY()});
    if (player_.IsMoving()) {
        reservedTiles_.insert({player_.TargetTileX(), player_.TargetTileY()});
    }

    for (const Npc& npc : CurrentMap().Npcs()) {
        reservedTiles_.insert({npc.tileX, npc.tileY});
        if (npc.moving) {
            reservedTiles_.insert({npc.targetTileX, npc.targetTileY});
        }
    }
}

bool OverworldState::IsTileReserved(int tx, int ty) const {
    return reservedTiles_.count({tx, ty}) > 0;
}

void OverworldState::UpdateNpcs(float dt) {
    for (int i = 0; i < static_cast<int>(CurrentMap().Npcs().size()); ++i) {
        Npc& npc = CurrentMap().Npcs()[i];

        if (npc.moving) {
            npc.UpdateMoveOnly(dt, kTileSize);

            if (!npc.moving) {
                BuildReservedTiles();
            }
            continue;
        }

        npc.UpdateIdle(dt);

        if (!npc.ReadyToMove()) {
            continue;
        }

        BuildReservedTiles();
        reservedTiles_.erase({npc.tileX, npc.tileY});

        npc.TryMove(kTileSize, [&](int tx, int ty) {
            if (CurrentMap().IsSolid(tx, ty)) return true;
            if (IsTileReserved(tx, ty)) return true;
            return false;
        });

        if (npc.moving) {
            BuildReservedTiles();
        }
    }
}

void OverworldState::Render(Renderer2D& r) {
    RenderMap(r);
    RenderNpcs(r);
    RenderPlayer(r);
    RenderDialog(r);
    RenderFade(r);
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

void OverworldState::TryStepTrigger() {
    const StepTrigger* trigger = CurrentMap().FindStepTriggerAt(
        player_.TileX(), player_.TileY());
    if (!trigger) return;

    EventScript script = trigger->scriptFactory(flags_);
    if (script.Empty()) return;

    eventSystem_.Run(std::move(script), *this, app_);
}

void OverworldState::TryInteract() {
    int dx = 0;
    int dy = 0;
    player_.GetFacingDelta(dx, dy);

    const int targetX = player_.TileX() + dx;
    const int targetY = player_.TileY() + dy;

    const Npc* npc = CurrentMap().FindNpcAt(targetX, targetY);
    if (npc) {
        if (npc->scriptFactory) {
            EventScript script = npc->scriptFactory(flags_);
            if (!script.Empty()) {
                eventSystem_.Run(std::move(script), *this, app_);
            }
        } else if (!npc->pages.empty()) {
            OpenDialog(npc->pages);
        }
        return;
    }

    const Interaction* interaction = CurrentMap().FindInteractionAt(targetX, targetY);
    if (interaction) {
        if (interaction->scriptFactory) {
            EventScript script = interaction->scriptFactory(flags_);
            if (!script.Empty()) {
                eventSystem_.Run(std::move(script), *this, app_);
            }
        } else if (!interaction->pages.empty()) {
            OpenDialog(interaction->pages);
        }
    }
}

void OverworldState::OpenDialog(const std::vector<std::string>& pages) {
    dialogBox_.Open(pages);
}

void OverworldState::AdvanceDialog() {
    dialogBox_.Advance();
}

// --- Event API ---

void OverworldState::EventOpenDialog(const std::vector<std::string>& pages) {
    dialogBox_.Open(pages);
}

bool OverworldState::EventIsDialogOpen() const {
    return dialogBox_.IsOpen();
}

void OverworldState::EventAdvanceDialog() {
    dialogBox_.Advance();
}

void OverworldState::EventFaceNpc(int npcIndex, Direction dir) {
    auto& npcs = CurrentMap().Npcs();
    if (npcIndex >= 0 && npcIndex < static_cast<int>(npcs.size())) {
        npcs[npcIndex].facing = dir;
    }
}

void OverworldState::EventFacePlayer(Direction dir) {
    player_.SetFacing(dir);
}

void OverworldState::EventStartNpcMove(int npcIndex, int targetTileX, int targetTileY) {
    auto& npcs = CurrentMap().Npcs();
    if (npcIndex < 0 || npcIndex >= static_cast<int>(npcs.size())) return;

    Npc& npc = npcs[npcIndex];

    const int dx = Sign(targetTileX - npc.tileX);
    const int dy = Sign(targetTileY - npc.tileY);

    if (dx == 0 && dy == 0) return;

    const int stepX = dx != 0 ? dx : 0;
    const int stepY = dx != 0 ? 0  : dy;

    const int nextX = npc.tileX + stepX;
    const int nextY = npc.tileY + stepY;

    if (!CurrentMap().IsSolid(nextX, nextY)) {
        npc.targetTileX  = nextX;
        npc.targetTileY  = nextY;
        npc.targetWorldX = static_cast<float>(nextX * kTileSize);
        npc.targetWorldY = static_cast<float>(nextY * kTileSize);
        npc.startWorldX  = npc.worldX;
        npc.startWorldY  = npc.worldY;
        npc.moving       = true;
        npc.moveTimer    = 0.0f;
        npc.moveDuration = static_cast<float>(kTileSize) / kEventNpcSpeed;

        const int fdx = nextX - npc.tileX;
        const int fdy = nextY - npc.tileY;
        if      (fdx < 0) npc.facing = Direction::Left;
        else if (fdx > 0) npc.facing = Direction::Right;
        else if (fdy < 0) npc.facing = Direction::Up;
        else if (fdy > 0) npc.facing = Direction::Down;
    }
}

bool OverworldState::EventIsNpcAtTarget(int npcIndex,
                                         int targetTileX, int targetTileY) const {
    const auto& npcs = CurrentMap().Npcs();
    if (npcIndex < 0 || npcIndex >= static_cast<int>(npcs.size())) return true;

    const Npc& npc = npcs[npcIndex];
    if (npc.moving) return false;
    if (npc.tileX == targetTileX && npc.tileY == targetTileY) return true;

    const_cast<OverworldState*>(this)->EventStartNpcMove(
        npcIndex, targetTileX, targetTileY);
    return false;
}

bool OverworldState::EventStepPlayerToward(int targetTileX, int targetTileY, float dt) {
    if (player_.IsMoving()) {
        player_.UpdateMove(dt);
        return false;
    }

    if (player_.TileX() == targetTileX && player_.TileY() == targetTileY) {
        return true;
    }

    const int dx = Sign(targetTileX - player_.TileX());
    const int dy = Sign(targetTileY - player_.TileY());

    const int stepX = dx != 0 ? dx : 0;
    const int stepY = dx != 0 ? 0  : dy;

    Direction dir = Direction::Down;
    if      (stepX < 0) dir = Direction::Left;
    else if (stepX > 0) dir = Direction::Right;
    else if (stepY < 0) dir = Direction::Up;
    else if (stepY > 0) dir = Direction::Down;

    player_.SetFacing(dir);

    const int nextX = player_.TileX() + stepX;
    const int nextY = player_.TileY() + stepY;

    if (!CurrentMap().IsSolid(nextX, nextY)) {
        player_.ForceStartMove(nextX, nextY, kEventPlayerSpeed, kTileSize);
    }

    return false;
}

void OverworldState::EventSetFadeAlpha(uint8_t alpha) {
    fadeAlpha_ = alpha;
}

// --- Render ---

void OverworldState::RenderFade(Renderer2D& r) const {
    if (fadeAlpha_ == 0) return;
    r.FillRect(0, 0, viewW_, viewH_, {0, 0, 0, fadeAlpha_});
}

void OverworldState::RenderMap(Renderer2D& r) const {
    const Map& map = CurrentMap();

    const int firstTileX = std::max(0, static_cast<int>(cameraX_) / kTileSize);
    const int firstTileY = std::max(0, static_cast<int>(cameraY_) / kTileSize);
    const int lastTileX  = std::min(map.GetWidth()  - 1,
                           (static_cast<int>(cameraX_) + viewW_) / kTileSize + 1);
    const int lastTileY  = std::min(map.GetHeight() - 1,
                           (static_cast<int>(cameraY_) + viewH_) / kTileSize + 1);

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
        case Direction::Down:
            r.FillRect(screenX + 6,  screenY + 10, 4, 2, {40, 40, 40, 255});
            break;
        case Direction::Up:
            r.FillRect(screenX + 6,  screenY + 4,  4, 2, {40, 40, 40, 255});
            break;
        case Direction::Left:
            r.FillRect(screenX + 4,  screenY + 7,  2, 4, {40, 40, 40, 255});
            break;
        case Direction::Right:
            r.FillRect(screenX + 10, screenY + 7,  2, 4, {40, 40, 40, 255});
            break;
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
        case Direction::Down:
            r.FillRect(screenX + 6,  screenY + 10, 4, 2, {220, 60, 60, 255});
            break;
        case Direction::Up:
            r.FillRect(screenX + 6,  screenY + 4,  4, 2, {220, 60, 60, 255});
            break;
        case Direction::Left:
            r.FillRect(screenX + 4,  screenY + 7,  2, 4, {220, 60, 60, 255});
            break;
        case Direction::Right:
            r.FillRect(screenX + 10, screenY + 7,  2, 4, {220, 60, 60, 255});
            break;
    }
}

void OverworldState::RenderDialog(Renderer2D& r) const {
    dialogBox_.Render(r, font_, viewW_, viewH_);
}