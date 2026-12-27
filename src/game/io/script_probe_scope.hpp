#pragma once

#include <optional>
#include <vector>
#include <string>
#include <unordered_map>

namespace engine::io {
// Only Lua's private open hook can consume an in-memory member in place of a
// disk stream. Other FileClass users may request the underlying OS handle.
class ScriptArchiveRead final {
public:
    explicit ScriptArchiveRead(bool enabled) noexcept : previous(active) { active = enabled; }
    ~ScriptArchiveRead() { active = previous; }
    ScriptArchiveRead(const ScriptArchiveRead&) = delete;
    ScriptArchiveRead& operator=(const ScriptArchiveRead&) = delete;
    static bool Enabled() noexcept { return active; }

private:
    inline static thread_local bool active = false;
    bool previous;
};

// One synchronous load can repeat the same search for every model or Lua
// state. Remember only definite loose-file misses until this pass ends.
// Archive matches, live handles, script bytes and Lua state are never cached.
class ScriptProbeScope final {
public:
    enum class Pass { PlayerUpdate, PlanDirectory, CommandBar };
    explicit ScriptProbeScope(Pass pass = Pass::PlayerUpdate) noexcept;
    bool Tracks(const std::string& path) const noexcept;
    ~ScriptProbeScope();
    ScriptProbeScope(const ScriptProbeScope&) = delete;
    ScriptProbeScope& operator=(const ScriptProbeScope&) = delete;

    unsigned Hits() const noexcept { return hits; }
    unsigned long Lookup(const std::string& path) const;
    void Remember(const std::string& path, unsigned long error);
    // Model loading can probe all 119 animation groups for a single type.
    // A complete directory listing can rule out absent loose animations.
    bool Animation_Missing(const std::string& path);
    void Invalidate();

private:
    struct Directory {
        bool complete = false;
        std::vector<std::wstring> names;
    };
    std::optional<std::unordered_map<std::string, Directory>> animations;
    mutable unsigned hits=0;
    ScriptProbeScope* previous;
    Pass pass;
    std::optional<std::unordered_map<std::string, unsigned long>> misses;
};
}
