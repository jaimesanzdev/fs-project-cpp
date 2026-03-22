#include "App.h"
#include "../game/OverworldState.h"
#include "../game/BattleState.h"

App::App() {
    states_.push_back(std::make_unique<OverworldState>(360, 240, *this));
}

void App::PushState(std::unique_ptr<GameState> state) {
    pending_.push_back({TransitionType::Push, std::move(state)});
}

void App::PopState() {
    pending_.push_back({TransitionType::Pop, nullptr});
}

void App::ReplaceState(std::unique_ptr<GameState> state) {
    pending_.push_back({TransitionType::Replace, std::move(state)});
}

bool App::TopStateIsBattle() const {
    if (states_.empty()) return false;
    return dynamic_cast<BattleState*>(states_.back().get()) != nullptr;
}

void App::Update(const InputState& input, float dt) {
    if (states_.empty()) return;

    int firstUpdate = static_cast<int>(states_.size()) - 1;
    while (firstUpdate > 0 && states_[firstUpdate]->TransparentUpdate()) {
        --firstUpdate;
    }

    for (int i = firstUpdate; i < static_cast<int>(states_.size()); ++i) {
        states_[i]->Update(input, dt);
    }

    ApplyPendingTransitions();
}

void App::Render(Renderer2D& r) {
    if (states_.empty()) return;

    int firstRender = static_cast<int>(states_.size()) - 1;
    while (firstRender > 0 && states_[firstRender]->TransparentRender()) {
        --firstRender;
    }

    for (int i = firstRender; i < static_cast<int>(states_.size()); ++i) {
        states_[i]->Render(r);
    }
}

void App::ApplyPendingTransitions() {
    for (auto& t : pending_) {
        switch (t.type) {
            case TransitionType::Push:
                states_.push_back(std::move(t.state));
                break;
            case TransitionType::Pop:
                if (!states_.empty()) {
                    states_.pop_back();
                }
                break;
            case TransitionType::Replace:
                if (!states_.empty()) {
                    states_.pop_back();
                }
                states_.push_back(std::move(t.state));
                break;
        }
    }
    pending_.clear();
}