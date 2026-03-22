#include "EventSystem.h"
#include "EventAction.h"

void EventSystem::Run(EventScript script, OverworldState& world, App& app) {
    script_        = std::move(script);
    currentIndex_  = 0;
    running_       = !script_.Empty();
    actionStarted_ = false;
}

void EventSystem::StartCurrentAction(OverworldState& world, App& app,
                                      FlagRegistry& flags) {
    EventContext ctx{ world, flags, app };
    script_.Actions()[currentIndex_]->Start(ctx);
    actionStarted_ = true;
}

void EventSystem::Update(float dt, const InputState& input,
                          OverworldState& world, App& app, FlagRegistry& flags) {
    if (!running_) return;

    if (!actionStarted_) {
        StartCurrentAction(world, app, flags);
    }

    EventContext ctx{ world, flags, app };
    const bool done = script_.Actions()[currentIndex_]->Update(ctx, input, dt);

    if (done) {
        ++currentIndex_;

        if (currentIndex_ >= static_cast<int>(script_.Actions().size())) {
            running_       = false;
            currentIndex_  = 0;
            actionStarted_ = false;
        } else {
            actionStarted_ = false;
        }
    }
}