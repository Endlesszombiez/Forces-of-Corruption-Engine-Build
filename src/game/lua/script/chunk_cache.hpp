#pragma once
#include "game/lua/lua50.hpp"
#include <optional>
#include <string>
#include <vector>

namespace engine::lua {
// One synchronous player pass. Cache owned source and bytecode only, never
// closures, globals, GC pointers or references to the script's read buffer.
class ScriptChunkScope final {
public:
    ScriptChunkScope() noexcept;
    ~ScriptChunkScope();
    ScriptChunkScope(const ScriptChunkScope&) = delete;
    ScriptChunkScope& operator=(const ScriptChunkScope&) = delete;

    // Empty means the normal file reader still owns an untouched stream.
    static std::optional<int> Try_Load(lua50::lua_State* state, void* stream, const char* name);
    unsigned Hits() const noexcept { return hits; }

private:
    struct Chunk { std::string name, source, code; };
    ScriptChunkScope* previous;
    std::vector<Chunk> chunks;
    std::size_t bytes = 0;
    unsigned hits = 0;
    bool loading = false;
};
}
