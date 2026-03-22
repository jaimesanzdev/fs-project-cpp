#include "EventAction.h"
#include "OverworldState.h"
#include "BattleState.h"
#include "../app/App.h"

// ---------------------------------------------------------------------------
// DialogAction
// ---------------------------------------------------------------------------

void DialogAction::Start(EventContext& ctx) {
    ctx.world.EventOpenDialog(pages_);
    started_   = true;
    prevADown_ = false;
}

bool DialogAction::Update(EventContext& ctx, const InputState& input, float dt) {
    if (!started_) return false;
    if (!ctx.world.EventIsDialogOpen()) return true;

    const bool aDown    = input.a[(int)Action::A].down;
    const bool aPressed = aDown && !prevADown_;
    prevADown_ = aDown;

    if (aPressed) {
        ctx.world.EventAdvanceDialog();
    }

    return !ctx.world.EventIsDialogOpen();
}

// ---------------------------------------------------------------------------
// FaceNpcAction
// ---------------------------------------------------------------------------

void FaceNpcAction::Start(EventContext& ctx) {
    ctx.world.EventFaceNpc(npcIndex_, dir_);
}

// ---------------------------------------------------------------------------
// FacePlayerAction
// ---------------------------------------------------------------------------

void FacePlayerAction::Start(EventContext& ctx) {
    ctx.world.EventFacePlayer(dir_);
}

// ---------------------------------------------------------------------------
// MoveNpcAction
// ---------------------------------------------------------------------------

void MoveNpcAction::Start(EventContext& ctx) {
    ctx.world.EventStartNpcMove(npcIndex_, targetTileX_, targetTileY_);
}

bool MoveNpcAction::Update(EventContext& ctx, const InputState& input, float dt) {
    return ctx.world.EventIsNpcAtTarget(npcIndex_, targetTileX_, targetTileY_);
}

// ---------------------------------------------------------------------------
// MovePlayerAction
// ---------------------------------------------------------------------------

bool MovePlayerAction::Update(EventContext& ctx, const InputState& input, float dt) {
    return ctx.world.EventStepPlayerToward(targetTileX_, targetTileY_, dt);
}

// ---------------------------------------------------------------------------
// FadeOutAction
// ---------------------------------------------------------------------------

void FadeOutAction::Start(EventContext& ctx) {
    elapsed_ = 0.0f;
    ctx.world.EventSetFadeAlpha(0);
}

bool FadeOutAction::Update(EventContext& ctx, const InputState& input, float dt) {
    elapsed_ += dt;
    const float t     = std::min(elapsed_ / duration_, 1.0f);
    const uint8_t alpha = static_cast<uint8_t>(t * 255.0f);
    ctx.world.EventSetFadeAlpha(alpha);
    return t >= 1.0f;
}

// ---------------------------------------------------------------------------
// FadeInAction
// ---------------------------------------------------------------------------

void FadeInAction::Start(EventContext& ctx) {
    elapsed_ = 0.0f;
    ctx.world.EventSetFadeAlpha(255);
}

bool FadeInAction::Update(EventContext& ctx, const InputState& input, float dt) {
    elapsed_ += dt;
    const float t       = std::min(elapsed_ / duration_, 1.0f);
    const uint8_t alpha = static_cast<uint8_t>((1.0f - t) * 255.0f);
    ctx.world.EventSetFadeAlpha(alpha);
    return t >= 1.0f;
}

// ---------------------------------------------------------------------------
// StartBattleAction
// ---------------------------------------------------------------------------

void StartBattleAction::Start(EventContext& ctx) {
    ctx.app.PushState(std::make_unique<BattleState>(ctx.app,
        ctx.world.ViewW(), ctx.world.ViewH(), enemyName_));
    battleStarted_ = true;
}

bool StartBattleAction::Update(EventContext& ctx, const InputState& input, float dt) {
    if (!battleStarted_) return false;

    // Wait until the BattleState has finished and been popped.
    // We detect this by checking if the top state is still a BattleState.
    return !ctx.app.TopStateIsBattle();
}