#pragma once
#include <string>
#include "../game/GameState.h"
#include "../ui/BitmapFont.h"

class App;

class BattleState : public GameState {
public:
    BattleState(App& app, int viewW, int viewH, const std::string& enemyName);

    void Update(const InputState& input, float dt) override;
    void Render(Renderer2D& r) override;

    bool TransparentUpdate() const override { return false; }
    bool TransparentRender() const override { return false; }

    bool IsFinished() const { return finished_; }

private:
    enum class Phase {
        PlayerTurn,
        PlayerAction,
        EnemyTurn,
        EnemyAction,
        Victory,
        Defeat,
        Flee,
    };

    enum class PlayerAction {
        Attack = 0,
        Run    = 1,
        Count  = 2
    };

    void StartPlayerTurn();
    void StartEnemyTurn();
    void AdvanceLog();

    void RenderBackground(Renderer2D& r) const;
    void RenderCombatants(Renderer2D& r) const;
    void RenderHud(Renderer2D& r) const;
    void RenderMenu(Renderer2D& r) const;
    void RenderLog(Renderer2D& r) const;

    App& app_;
    int  viewW_ = 0;
    int  viewH_ = 0;

    std::string playerName_  = "HERO";
    int         playerHpMax_ = 20;
    int         playerHp_    = 20;
    int         playerAtk_   = 5;

    std::string enemyName_;
    int         enemyHpMax_ = 15;
    int         enemyHp_    = 15;
    int         enemyAtk_   = 3;

    Phase       phase_        = Phase::PlayerTurn;
    int         menuIndex_    = 0;
    bool        prevADown_    = false;
    bool        prevUpDown_   = false;
    bool        prevDownDown_ = false;

    std::string logLine_;
    float       logTimer_  = 0.0f;
    bool        finished_  = false;

    static constexpr float kLogDuration = 1.5f;

    BitmapFont font_;
};