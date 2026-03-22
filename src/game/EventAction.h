#pragma once
#include <string>
#include <vector>
#include <functional>
#include "Direction.h"
#include "FlagRegistry.h"
#include "../core/Input.h"

struct EventContext;

struct EventAction {
    virtual ~EventAction() = default;
    virtual void Start(EventContext& ctx)                                      = 0;
    virtual bool Update(EventContext& ctx, const InputState& input, float dt) = 0;
};

class OverworldState;
class App;

struct EventContext {
    OverworldState& world;
    FlagRegistry&   flags;
    App&            app;
};

// ---------------------------------------------------------------------------
// DialogAction
// ---------------------------------------------------------------------------

struct DialogAction : EventAction {
    explicit DialogAction(std::vector<std::string> pages)
        : pages_(std::move(pages)) {}

    void Start(EventContext& ctx) override;
    bool Update(EventContext& ctx, const InputState& input, float dt) override;

private:
    std::vector<std::string> pages_;
    bool started_   = false;
    bool prevADown_ = false;
};

// ---------------------------------------------------------------------------
// WaitAction
// ---------------------------------------------------------------------------

struct WaitAction : EventAction {
    explicit WaitAction(float seconds) : duration_(seconds) {}

    void Start(EventContext& ctx) override {}
    bool Update(EventContext& ctx, const InputState& input, float dt) override {
        elapsed_ += dt;
        return elapsed_ >= duration_;
    }

private:
    float duration_ = 0.0f;
    float elapsed_  = 0.0f;
};

// ---------------------------------------------------------------------------
// FaceNpcAction
// ---------------------------------------------------------------------------

struct FaceNpcAction : EventAction {
    FaceNpcAction(int npcIndex, Direction dir)
        : npcIndex_(npcIndex), dir_(dir) {}

    void Start(EventContext& ctx) override;
    bool Update(EventContext& ctx, const InputState& input, float dt) override {
        return true;
    }

private:
    int       npcIndex_ = 0;
    Direction dir_      = Direction::Down;
};

// ---------------------------------------------------------------------------
// CallbackAction
// ---------------------------------------------------------------------------

struct CallbackAction : EventAction {
    explicit CallbackAction(std::function<void(FlagRegistry&)> fn)
        : fn_(std::move(fn)) {}

    void Start(EventContext& ctx) override { fn_(ctx.flags); }
    bool Update(EventContext& ctx, const InputState& input, float dt) override {
        return true;
    }

private:
    std::function<void(FlagRegistry&)> fn_;
};

// ---------------------------------------------------------------------------
// FacePlayerAction
// ---------------------------------------------------------------------------

struct FacePlayerAction : EventAction {
    explicit FacePlayerAction(Direction dir) : dir_(dir) {}

    void Start(EventContext& ctx) override;
    bool Update(EventContext& ctx, const InputState& input, float dt) override {
        return true;
    }

private:
    Direction dir_ = Direction::Down;
};

// ---------------------------------------------------------------------------
// MoveNpcAction
// ---------------------------------------------------------------------------

struct MoveNpcAction : EventAction {
    MoveNpcAction(int npcIndex, int targetTileX, int targetTileY)
        : npcIndex_(npcIndex), targetTileX_(targetTileX), targetTileY_(targetTileY) {}

    void Start(EventContext& ctx) override;
    bool Update(EventContext& ctx, const InputState& input, float dt) override;

private:
    int npcIndex_    = 0;
    int targetTileX_ = 0;
    int targetTileY_ = 0;
};

// ---------------------------------------------------------------------------
// MovePlayerAction
// ---------------------------------------------------------------------------

struct MovePlayerAction : EventAction {
    MovePlayerAction(int targetTileX, int targetTileY)
        : targetTileX_(targetTileX), targetTileY_(targetTileY) {}

    void Start(EventContext& ctx) override {}
    bool Update(EventContext& ctx, const InputState& input, float dt) override;

private:
    int targetTileX_ = 0;
    int targetTileY_ = 0;
};

// ---------------------------------------------------------------------------
// FadeOutAction
// ---------------------------------------------------------------------------

struct FadeOutAction : EventAction {
    explicit FadeOutAction(float duration = 0.5f) : duration_(duration) {}

    void Start(EventContext& ctx) override;
    bool Update(EventContext& ctx, const InputState& input, float dt) override;

private:
    float duration_ = 0.5f;
    float elapsed_  = 0.0f;
};

// ---------------------------------------------------------------------------
// FadeInAction
// ---------------------------------------------------------------------------

struct FadeInAction : EventAction {
    explicit FadeInAction(float duration = 0.5f) : duration_(duration) {}

    void Start(EventContext& ctx) override;
    bool Update(EventContext& ctx, const InputState& input, float dt) override;

private:
    float duration_ = 0.5f;
    float elapsed_  = 0.0f;
};

// ---------------------------------------------------------------------------
// StartBattleAction: pushes a BattleState and waits until it finishes.
// The enemy name is hardcoded for now.
// ---------------------------------------------------------------------------

struct StartBattleAction : EventAction {
    explicit StartBattleAction(const std::string& enemyName)
        : enemyName_(enemyName) {}

    void Start(EventContext& ctx) override;
    bool Update(EventContext& ctx, const InputState& input, float dt) override;

private:
    std::string enemyName_;
    bool        battleStarted_ = false;
};