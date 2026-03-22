#include "FlagRegistry.h"

bool FlagRegistry::Get(const std::string& name) const {
    const auto it = flags_.find(name);
    return it != flags_.end() ? it->second : false;
}

void FlagRegistry::Set(const std::string& name, bool value) {
    flags_[name] = value;
}

bool FlagRegistry::Has(const std::string& name) const {
    return flags_.find(name) != flags_.end();
}

void FlagRegistry::Clear() {
    flags_.clear();
}