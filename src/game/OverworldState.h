#pragma once
#include <string>
#include <vector>
#include "../core/Input.h"
#include "../render/Renderer2D.h"
#include "../ui/BitmapFont.h"
#include "../ui/DialogBox.h"
#include "../game/Map.h"
#include "../game/Player.h"

class OverworldState {
public:
    OverworldState(int viewW, int viewH);

    void Update(const InputState& input, float dt);
    void Render(Renderer2D& r) const;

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
    void UpdateNpcs(float dt);

    void RenderMap(Renderer2D& r) const;
    void RenderNpcs(Renderer2D& r) const;
    void RenderPlayer(Renderer2D& r) const;
    void RenderDialog(Renderer2D& r) const;
    void RenderNpc(Renderer2D& r, const Npc& npc) const;

private:
    int viewW_ = 0;
    int viewH_ = 0;

    static constexpr int   kTileSize  = 16;
    static constexpr float kWalkSpeed = 64.0f;
    static constexpr float kRunSpeed  = 96.0f;

    std::vector<Map> maps_;
    int currentMapId_ = 0;

    Player player_;

    float cameraX_   = 0.0f;
    float cameraY_   = 0.0f;
    float animTimer_ = 0.0f;

    BitmapFont font_{};
    DialogBox  dialogBox_{};

    bool prevInteractDown_ = false;
};