#pragma once
#include <vector>
#include <memory>
#include "../core/Input.h"
#include "../render/Renderer2D.h"
#include "../game/GameState.h"

class App {
public:
    App();

    void Update(const InputState& in, float dt);
    void Render(Renderer2D& r);

    void PushState(std::unique_ptr<GameState> state);
    void PopState();
    void ReplaceState(std::unique_ptr<GameState> state);

    bool HasStates() const { return !states_.empty(); }

    // Returns true if the top state is a BattleState.
    bool TopStateIsBattle() const;

    int ViewW() const { return 360; }
    int ViewH() const { return 240; }

private:
    void ApplyPendingTransitions();

    std::vector<std::unique_ptr<GameState>> states_;

    enum class TransitionType { Push, Pop, Replace };
    struct PendingTransition {
        TransitionType type;
        std::unique_ptr<GameState> state;
    };

    std::vector<PendingTransition> pending_;
};