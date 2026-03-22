#pragma once
#include <string>
#include <unordered_map>

// ---------------------------------------------------------------------------
// FlagRegistry: a global store of named boolean flags.
// Used by events to track what has already happened in the world.
// ---------------------------------------------------------------------------

class FlagRegistry {
public:
    // Returns the value of a flag. Missing flags default to false.
    bool Get(const std::string& name) const;

    // Sets a flag to a value.
    void Set(const std::string& name, bool value);

    // Returns true if a flag has been explicitly set.
    bool Has(const std::string& name) const;

    // Resets all flags. Useful for new game.
    void Clear();

private:
    std::unordered_map<std::string, bool> flags_;
};