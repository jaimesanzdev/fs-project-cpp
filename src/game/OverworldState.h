#pragma once
#include <string>
#include <vector>
#include <set>
#include <cstdint>
#include "../core/Input.h"
#include "../render/Renderer2D.h"
#include "../ui/BitmapFont.h"
#include "../ui/DialogBox.h"
#include "../game/Map.h"
#include "../game/Player.h"
#include "../game/EventSystem.h"
#include "../game/FlagRegistry.h"
#include "../game/GameState.h"

class App;

class OverworldState : public GameState {
public:
    OverworldState(int viewW, int viewH, App& app);

    void Update(const InputState& input, float dt) override;
    void Render(Renderer2D& r) override;

    int ViewW() const { return viewW_; }
    int ViewH() const { return viewH_; }

    // --- Event API ---
    void          EventOpenDialog(const std::vector<std::string>& pages);
    bool          EventIsDialogOpen() const;
    void          EventAdvanceDialog();
    void          EventFaceNpc(int npcIndex, Direction dir);
    void          EventFacePlayer(Direction dir);
    void          EventStartNpcMove(int npcIndex, int targetTileX, int targetTileY);
    bool          EventIsNpcAtTarget(int npcIndex, int targetTileX, int targetTileY) const;
    bool          EventStepPlayerToward(int targetTileX, int targetTileY, float dt);
    void          EventSetFadeAlpha(uint8_t alpha);
    FlagRegistry& EventFlags() { return flags_; }

private:
    Map&       CurrentMap();
    const Map& CurrentMap() const;

    bool IsInteractPressed(const InputState& input) const;

    void TryEnterWarp();
    void ApplyWarp(const Warp& warp);

    void TryInteract();
    void OpenDialog(const std::vector<std::string>& pages);
    void AdvanceDialog();

    void UpdateCamera();
    void UpdatePlayer(const InputState& input, float dt);
    void UpdateNpcs(float dt);
    void TryStepTrigger();

    using TileCoord = std::pair<int,int>;
    bool IsTileReserved(int tx, int ty) const;
    void BuildReservedTiles();

    void RenderMap(Renderer2D& r) const;
    void RenderNpcs(Renderer2D& r) const;
    void RenderPlayer(Renderer2D& r) const;
    void RenderDialog(Renderer2D& r) const;
    void RenderNpc(Renderer2D& r, const Npc& npc) const;
    void RenderFade(Renderer2D& r) const;

private:
    App& app_;

    int viewW_ = 0;
    int viewH_ = 0;

    static constexpr int   kTileSize         = 16;
    static constexpr float kWalkSpeed        = 64.0f;
    static constexpr float kRunSpeed         = 96.0f;
    static constexpr float kEventNpcSpeed    = 64.0f;
    static constexpr float kEventPlayerSpeed = 64.0f;

    std::vector<Map> maps_;
    int currentMapId_ = 0;

    Player       player_;
    EventSystem  eventSystem_;
    FlagRegistry flags_;

    std::set<TileCoord> reservedTiles_;

    float   cameraX_   = 0.0f;
    float   cameraY_   = 0.0f;
    float   animTimer_ = 0.0f;
    uint8_t fadeAlpha_ = 0;

    BitmapFont font_{};
    DialogBox  dialogBox_{};

    bool prevInteractDown_ = false;
};