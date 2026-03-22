#include "BattleState.h"
#include "../app/App.h"
#include <algorithm>

BattleState::BattleState(App& app, int viewW, int viewH, const std::string& enemyName)
    : app_(app), viewW_(viewW), viewH_(viewH), enemyName_(enemyName) {
    StartPlayerTurn();
}

void BattleState::StartPlayerTurn() {
    phase_     = Phase::PlayerTurn;
    menuIndex_ = 0;
    logLine_   = "";
}

void BattleState::StartEnemyTurn() {
    phase_    = Phase::EnemyTurn;
    logLine_  = "";
    logTimer_ = 0.0f;
}

void BattleState::AdvanceLog() {
    switch (phase_) {
        case Phase::PlayerAction:
            if (enemyHp_ <= 0) {
                phase_    = Phase::Victory;
                logLine_  = enemyName_ + " FAINTED!";
                logTimer_ = 0.0f;
            } else {
                StartEnemyTurn();
            }
            break;

        case Phase::EnemyTurn:
        case Phase::EnemyAction:
            if (playerHp_ <= 0) {
                phase_    = Phase::Defeat;
                logLine_  = "YOU FAINTED...";
                logTimer_ = 0.0f;
            } else {
                StartPlayerTurn();
            }
            break;

        case Phase::Victory:
        case Phase::Defeat:
        case Phase::Flee:
            finished_ = true;
            app_.PopState();
            break;

        default:
            break;
    }
}

void BattleState::Update(const InputState& input, float dt) {
    const bool aDown       = input.a[(int)Action::A].down;
    const bool aPressed    = aDown && !prevADown_;
    const bool upDown      = input.a[(int)Action::Up].down;
    const bool upPressed   = upDown && !prevUpDown_;
    const bool downDown    = input.a[(int)Action::Down].down;
    const bool downPressed = downDown && !prevDownDown_;

    prevADown_    = aDown;
    prevUpDown_   = upDown;
    prevDownDown_ = downDown;

    switch (phase_) {
        case Phase::PlayerTurn: {
            if (upPressed) {
                menuIndex_ = (menuIndex_ - 1 + (int)PlayerAction::Count)
                           % (int)PlayerAction::Count;
            }
            if (downPressed) {
                menuIndex_ = (menuIndex_ + 1) % (int)PlayerAction::Count;
            }

            if (aPressed) {
                if (menuIndex_ == (int)PlayerAction::Attack) {
                    const int dmg = playerAtk_;
                    enemyHp_  = std::max(0, enemyHp_ - dmg);
                    logLine_  = "YOU ATTACK! -" + std::to_string(dmg) + " HP";
                    logTimer_ = 0.0f;
                    phase_    = Phase::PlayerAction;
                } else if (menuIndex_ == (int)PlayerAction::Run) {
                    logLine_  = "GOT AWAY SAFELY!";
                    logTimer_ = 0.0f;
                    phase_    = Phase::Flee;
                }
            }
            break;
        }

        case Phase::PlayerAction:
        case Phase::EnemyAction:
        case Phase::Victory:
        case Phase::Defeat:
        case Phase::Flee: {
            logTimer_ += dt;
            if (logTimer_ >= kLogDuration || aPressed) {
                AdvanceLog();
            }
            break;
        }

        case Phase::EnemyTurn: {
            const int dmg = enemyAtk_;
            playerHp_ = std::max(0, playerHp_ - dmg);
            logLine_  = enemyName_ + " ATTACKS! -" + std::to_string(dmg) + " HP";
            logTimer_ = 0.0f;
            phase_    = Phase::EnemyAction;
            break;
        }
    }
}

void BattleState::Render(Renderer2D& r) {
    RenderBackground(r);
    RenderCombatants(r);
    RenderHud(r);

    if (phase_ == Phase::PlayerTurn) {
        RenderMenu(r);
    } else {
        RenderLog(r);
    }
}

void BattleState::RenderBackground(Renderer2D& r) const {
    r.FillRect(0, 0, viewW_, viewH_ / 2, {80, 120, 80, 255});
    r.FillRect(0, viewH_ / 2, viewW_, viewH_ / 2, {160, 140, 100, 255});
}

void BattleState::RenderCombatants(Renderer2D& r) const {
    const int enemyX = viewW_ - 80;
    const int enemyY = 20;
    r.FillRect(enemyX,      enemyY,      32, 32, {80, 180, 80, 255});
    r.FillRect(enemyX + 8,  enemyY + 8,  16, 16, {60, 140, 60, 255});
    r.FillRect(enemyX + 12, enemyY + 12, 8,  8,  {40, 100, 40, 255});

    const int playerX = 40;
    const int playerY = viewH_ / 2 + 10;
    r.FillRect(playerX,      playerY,      24, 32, {235, 235, 235, 255});
    r.FillRect(playerX + 4,  playerY + 4,  16, 8,  {40,  80,  200, 255});
    r.FillRect(playerX + 6,  playerY + 20, 12, 8,  {60,  60,  160, 255});
}

void BattleState::RenderHud(Renderer2D& r) const {
    r.FillRect(8, 8, 100, 28, {20, 20, 28, 255});
    r.FillRect(10, 10, 96, 24, {40, 40, 52, 255});
    font_.DrawText(r, 14, 12, enemyName_, {255, 255, 255, 255}, 1);

    const int barW    = 80;
    const int filledW = (enemyHp_ * barW) / enemyHpMax_;
    r.FillRect(14, 22, barW, 4, {80, 0, 0, 255});
    r.FillRect(14, 22, filledW, 4, {80, 220, 80, 255});

    const int hudX = viewW_ - 116;
    const int hudY = viewH_ - 40;
    r.FillRect(hudX, hudY, 108, 32, {20, 20, 28, 255});
    r.FillRect(hudX + 2, hudY + 2, 104, 28, {40, 40, 52, 255});
    font_.DrawText(r, hudX + 6, hudY + 4, playerName_, {255, 255, 255, 255}, 1);

    const std::string hpText = "HP " + std::to_string(playerHp_)
                             + "/" + std::to_string(playerHpMax_);
    font_.DrawText(r, hudX + 6, hudY + 16, hpText, {80, 220, 80, 255}, 1);

    const int pBarW   = 80;
    const int pFilled = (playerHp_ * pBarW) / playerHpMax_;
    r.FillRect(hudX + 6, hudY + 26, pBarW, 4, {80, 0, 0, 255});
    r.FillRect(hudX + 6, hudY + 26, pFilled, 4, {80, 220, 80, 255});
}

void BattleState::RenderMenu(Renderer2D& r) const {
    const int menuX = 8;
    const int menuY = viewH_ - 40;
    r.FillRect(menuX, menuY, 80, 32, {20, 20, 28, 255});
    r.FillRect(menuX + 2, menuY + 2, 76, 28, {40, 40, 52, 255});

    const char* labels[] = {"ATTACK", "RUN"};
    for (int i = 0; i < (int)PlayerAction::Count; ++i) {
        const Color col = (i == menuIndex_)
            ? Color{255, 220, 80, 255}
            : Color{200, 200, 200, 255};
        font_.DrawText(r, menuX + 10, menuY + 6 + i * 12, labels[i], col, 1);
    }

    r.FillRect(menuX + 4, menuY + 7 + menuIndex_ * 12, 3, 5, {255, 220, 80, 255});
}

void BattleState::RenderLog(Renderer2D& r) const {
    const int logX = 8;
    const int logY = viewH_ - 40;
    r.FillRect(logX, logY, viewW_ - 124, 32, {20, 20, 28, 255});
    r.FillRect(logX + 2, logY + 2, viewW_ - 128, 28, {40, 40, 52, 255});
    font_.DrawText(r, logX + 8, logY + 12, logLine_, {255, 255, 255, 255}, 1);
}