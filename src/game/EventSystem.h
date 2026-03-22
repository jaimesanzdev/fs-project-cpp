#pragma once
#include "EventScript.h"
#include "FlagRegistry.h"
#include "../core/Input.h"

class OverworldState;
class App;

class EventSystem {
public:
    void Run(EventScript script, OverworldState& world, App& app);

    bool IsRunning() const { return running_; }

    void Update(float dt, const InputState& input,
                OverworldState& world, App& app, FlagRegistry& flags);

private:
    void StartCurrentAction(OverworldState& world, App& app, FlagRegistry& flags);

    EventScript script_;
    int         currentIndex_  = 0;
    bool        running_       = false;
    bool        actionStarted_ = false;
};