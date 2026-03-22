#pragma once
#include "../core/Input.h"
#include "../render/Renderer2D.h"

// ---------------------------------------------------------------------------
// Base interface for all game states.
// Each state controls whether it updates and renders the state below it
// in the stack via the two flags returned by the virtual methods.
// ---------------------------------------------------------------------------

class GameState {
public:
    virtual ~GameState() = default;

    // Called every frame to update logic.
    virtual void Update(const InputState& input, float dt) = 0;

    // Called every frame to render.
    virtual void Render(Renderer2D& r) = 0;

    // If true, the state below this one in the stack also updates.
    virtual bool TransparentUpdate() const { return false; }

    // If true, the state below this one in the stack also renders.
    virtual bool TransparentRender() const { return false; }
};