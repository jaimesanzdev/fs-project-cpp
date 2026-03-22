#pragma once
#include <vector>
#include <memory>
#include "EventAction.h"

// ---------------------------------------------------------------------------
// EventScript: an ordered list of EventActions.
// Actions execute sequentially; the next starts when the previous completes.
// ---------------------------------------------------------------------------

class EventScript {
public:
    // Adds an action by constructing it in place.
    template <typename T, typename... Args>
    void Add(Args&&... args) {
        actions_.push_back(std::make_unique<T>(std::forward<Args>(args)...));
    }

    // Adds a pre-built action.
    void Add(std::unique_ptr<EventAction> action) {
        actions_.push_back(std::move(action));
    }

    bool Empty() const { return actions_.empty(); }

    const std::vector<std::unique_ptr<EventAction>>& Actions() const {
        return actions_;
    }

private:
    std::vector<std::unique_ptr<EventAction>> actions_;
};