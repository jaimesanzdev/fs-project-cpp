#pragma once
#include <string>
#include <vector>
#include "../core/Input.h"
#include "../render/Renderer2D.h"
#include "../ui/BitmapFont.h"
#include "../ui/DialogBox.h"

class OverworldState {
public:
    OverworldState(int viewW, int viewH);

    void Update(const InputState& input, float dt);
    void Render(Renderer2D& r) const;

private:
    enum class Direction {
        Down,
        Left,
        Right,
        Up
    };

    enum class TileType : unsigned char {
        Grass = 0,
        Path,
        Water,
        Wall,
        Door,
        Floor,
        Sign
    };

    struct Warp {
        int fromX = 0;
        int fromY = 0;

        int targetMapId = 0;
        int targetX = 0;
        int targetY = 0;
        Direction targetFacing = Direction::Down;
    };

    struct Interaction {
        int x = 0;
        int y = 0;
        std::vector<std::string> pages;
    };

    struct Npc {
        int x = 0;
        int y = 0;
        Direction facing = Direction::Down;
        bool solid = true;
        std::vector<std::string> pages;
    };

    struct MapData {
        int id = 0;
        int width = 0;
        int height = 0;
        std::vector<TileType> tiles;
        std::vector<Warp> warps;
        std::vector<Interaction> interactions;
        std::vector<Npc> npcs;
    };

    struct Player {
        int tileX = 0;
        int tileY = 0;

        float worldX = 0.0f;
        float worldY = 0.0f;

        float startWorldX = 0.0f;
        float startWorldY = 0.0f;
        float targetWorldX = 0.0f;
        float targetWorldY = 0.0f;

        int targetTileX = 0;
        int targetTileY = 0;

        Direction facing = Direction::Down;

        bool moving = false;
        float moveTimer = 0.0f;
        float moveDuration = 0.0f;
    };

    void BuildMaps();

    MapData& CurrentMap();
    const MapData& CurrentMap() const;

    bool InBounds(int tx, int ty) const;
    int Index(int tx, int ty) const;
    TileType GetTile(int tx, int ty) const;
    bool IsSolid(int tx, int ty) const;
    bool IsNpcBlocking(int tx, int ty) const;

    bool IsRunPressed(const InputState& input) const;
    bool IsInteractPressed(const InputState& input) const;
    bool TryGetMoveDirection(const InputState& input, Direction& outDir) const;
    void TryStartMove(const InputState& input);
    void UpdateMove(float dt);
    void UpdateCamera();

    void TryEnterWarp();
    const Warp* FindWarpAt(int tx, int ty) const;
    void ApplyWarp(const Warp& warp);

    void GetFacingDelta(int& dx, int& dy) const;
    const Interaction* FindInteractionAt(int tx, int ty) const;
    const Npc* FindNpcAt(int tx, int ty) const;
    void TryInteract();
    void OpenDialog(const std::vector<std::string>& pages);
    void AdvanceDialog();

    Color TileColor(TileType tile) const;
    void RenderMap(Renderer2D& r) const;
    void RenderNpcs(Renderer2D& r) const;
    void RenderPlayer(Renderer2D& r) const;
    void RenderDialog(Renderer2D& r) const;
    void RenderNpc(Renderer2D& r, const Npc& npc) const;

private:
    int viewW_ = 0;
    int viewH_ = 0;

    static constexpr int kTileSize = 16;

    std::vector<MapData> maps_;
    int currentMapId_ = 0;

    Player player_{};

    float cameraX_ = 0.0f;
    float cameraY_ = 0.0f;

    float walkSpeed_ = 64.0f;
    float runSpeed_ = 96.0f;

    BitmapFont font_{};
    DialogBox dialogBox_{};

    bool prevInteractDown_ = false;
};