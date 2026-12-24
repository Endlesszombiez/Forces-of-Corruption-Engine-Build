#include "game/lua/script/files.hpp"
#include "game/lua/lua_api.hpp"
#include "game/foundation/memory.hpp"
#include "game/io/file_class.hpp"
#include "game/io/script_probe_scope.hpp"
#include "game/leaf/leaf_mi/leaf_api_mi.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_oi/leaf_api_oi.hpp"
#include "core/hook.hpp"
#include "game/lua/script/chunk_cache.hpp"
#include <cstddef>
#include <clocale>
#include <cstring>
#include <cstdint>
#include <memory>
#include <new>

namespace {
thread_local engine::lua::ScriptChunkScope* active_chunks = nullptr;

// Native virtual destruction returns the file to the allocator that owns it.
class ScriptFile final : public FileClass {
public:
    // Lua owns a 64-byte callback buffer. Amortize disk and MEG reads without
    // changing that ABI. FileClass already accounts for unread bytes in Tell,
    // invalidates them on Seek and releases the buffer on Close.
    int Read(void* out, std::uint32_t bytes) override {
        if (bytes == 0x40 && out && Access == FILE_ACCESS_READ && !Unicode && LinePos == LineBytes) {
            constexpr int capacity = 0x1000;
            if (!LineBuffer) {
                try { LineBuffer = static_cast<char*>(foundation::Allocate(capacity)); }
                catch (const std::bad_alloc&) { return FileClass::Read(out, bytes); }
            }
            LinePos = LineBytes = 0;
            const int count = FileClass::Read(LineBuffer, capacity);
            if (count <= 0) return count;
            LineBytes = count;
        }
        return FileClass::Read(out, bytes);
    }

    static void* operator new(std::size_t size) { return foundation::Allocate(size); }
    static void operator delete(void* file) noexcept { foundation::Deallocate(file); }
};
static_assert(sizeof(ScriptFile) == sizeof(FileClass));
struct ScriptBuffer { std::uint8_t Prefix[0xe1]; char Data[0x40]; };
static_assert(offsetof(ScriptBuffer, Data) == 0xe1);

void* Open(lua50::LuaFileHooks* hooks, const char* name, const char*) {
    engine::io::ScriptArchiveRead snapshot(active_chunks != nullptr);
    return leaf::Open_Named_File_MI(hooks, name);
}
int Close(lua50::LuaFileHooks* hooks, void* stream) {
    return leaf::Lua_Close_File_OI(hooks, stream);
}
const char* Read(lua50::LuaFileHooks* hooks, void* stream, std::size_t* bytes) {
    static_assert(sizeof(std::size_t) == sizeof(std::uint64_t));
    return static_cast<const char*>(leaf::Lua_File_Read_MS(hooks, stream, bytes));
}
int Peek(lua50::LuaFileHooks* hooks, void* stream) {
    return static_cast<int>(leaf::Lua_Peek_File_Byte_OI(hooks, stream));
}
// Original140245a50 returns an empty message only for a null stream.
const char* Message(lua50::LuaFileHooks*, void* stream) {
    return stream ? nullptr : "";
}
REIMPL_REPLACE(0x140245a50, Message);
}

void* leaf::Open_Named_File_MI(void*, const char* name) {
    if (!name) return nullptr;
    try {
        auto file = std::make_unique<ScriptFile>();
        if (!file->Open_Name(name, FILE_ACCESS_READ, false, false)) return nullptr;
        return file.release();
    } catch (const std::bad_alloc&) {
        return nullptr;
    }
}
REIMPL_REPLACE(0x140245a60, leaf::Open_Named_File_MI);

void* leaf::Lua_File_Read_MS(void* state, void* stream, std::uint64_t* bytes) {
    auto* hooks = static_cast<lua50::LuaFileHooks*>(state);
    auto* script = static_cast<ScriptBuffer*>(hooks->reserved_38);
    const auto count = static_cast<std::uint32_t>(static_cast<FileClass*>(stream)->Read(script->Data, 0x40));
    // Preserve the original: EOF/error return null without writing *bytes.
    if (count - 1u > 0xfffffffdu) return nullptr;
    *bytes = count;
    return script->Data;
}
REIMPL_REPLACE(0x140245b30, leaf::Lua_File_Read_MS);

std::int32_t leaf::Lua_Close_File_OI(void*, void* stream) {
    std::unique_ptr<FileClass> file(static_cast<FileClass*>(stream));
    return file->Close() ? 0 : -1;
}
REIMPL_REPLACE(0x140245a10, leaf::Lua_Close_File_OI);

std::uint32_t leaf::Lua_Peek_File_Byte_OI(void*, void* stream) {
    auto* file = static_cast<FileClass*>(stream);
    std::uint8_t value = 0;
    // A zero-byte EOF read still seeks backwards; only -1 suppresses seek.
    if (file->Read(&value, 1) != -1) file->Seek(0xffffffffu, FILE_SEEK_CUR);
    return value;
}
REIMPL_REPLACE(0x140245ae0, leaf::Lua_Peek_File_Byte_OI);

namespace {
constexpr std::size_t max_source = 256 * 1024;
constexpr std::size_t max_code = 512 * 1024;

// Reject anything that the binary reader would reject after it has already
// started assigning prototype slots in the receiving VM.
bool Can_Reload(lua50::Proto* f) {
    if (!leaf::Findsetreg_At_Proto_End(f) || (f->sizeupvalues && f->sizeupvalues != f->nups)) return false;
    for (int i = 0; i < f->sizek; ++i) {
        const auto type = f->k[i].tt;
        if (type != lua50::LUA_TNIL && type != lua50::LUA_TNUMBER && type != lua50::LUA_TSTRING) return false;
    }
    for (int i = 0; i < f->sizep; ++i) if (!Can_Reload(f->p[i])) return false;
    return true;
}

struct DumpBuffer {
    std::string code;
    bool failed = false;
    // The Petroglyph writer ignores callback results. Never publish a partial dump.
    static int Write(lua50::lua_State*, const void* data, std::size_t n, void* context) {
        auto& out = *static_cast<DumpBuffer*>(context);
        if (out.failed || n > max_code - out.code.size()) {
            out.failed = true;
            return 1;
        }
        if (n) out.code.append(static_cast<const char*>(data), n);
        return 0;
    }
};
}

namespace engine::lua {
ScriptChunkScope::ScriptChunkScope() noexcept : previous(active_chunks) { active_chunks = this; }
ScriptChunkScope::~ScriptChunkScope() { active_chunks = previous; }

std::optional<int> ScriptChunkScope::Try_Load(lua50::lua_State* state, void* stream, const char* name) {
    auto* scope = active_chunks;
    if (!scope || scope->loading) return std::nullopt;
    const auto* hooks = leaf::Lua_Get_File_Hooks(state);
    if (hooks->open != reinterpret_cast<void*>(Open) || hooks->reader != reinterpret_cast<void*>(Read) ||
        hooks->peek != reinterpret_cast<void*>(Peek) || hooks->close != reinterpret_cast<void*>(Close) ||
        hooks->message != reinterpret_cast<void*>(Message)) return std::nullopt;

    // The lexer uses CRT character classes and strtod. Do not reuse code
    // across a change in the interpretation of source bytes or literals.
    for (const int category : {LC_CTYPE, LC_NUMERIC}) {
        const char* locale = std::setlocale(category, nullptr);
        if (!locale || std::strcmp(locale, "C") != 0) return std::nullopt;
    }

    auto& file = *static_cast<ScriptFile*>(stream);
    const auto size = file.Size();
    if (!size || size > max_source || file.Tell() != 0) return std::nullopt;
    std::string source;
    try { source.resize(size); }
    catch (const std::bad_alloc&) { return std::nullopt; }
    if (file.Read(source.data(), size) != static_cast<int>(size)) {
        file.Seek(0, FILE_SEEK_SET);
        return std::nullopt;
    }

    // A collection during lua_load can run finalizers that load other files.
    // Do not let those nested loads move the vector while its bytes are in use.
    struct Loading {
        bool& flag;
        explicit Loading(bool& value) : flag(value) { flag = true; }
        ~Loading() { flag = false; }
    } loading(scope->loading);

    for (auto& chunk : scope->chunks) {
        if (chunk.name != name || chunk.source != source || chunk.code.empty()) continue;
        // The normal binary loader ignores saved indices and creates every
        // prototype and closure in the destination state, including upvalues.
        const auto top = leaf::lua_gettop(state);
        const int status = leaf::luaL_loadbuffer(state, chunk.code.data(), chunk.code.size(), name);
        if (!status) { ++scope->hits; return 0; }
        if (status == lua50::LUA_ERRMEM) return status;
        leaf::lua_settop(state, top);
        chunk.code.clear();
        break;
    }

    const int status = leaf::luaL_loadbuffer(state, source.data(), source.size(), name);
    if (status || scope->chunks.size() >= 64 || source.front() == 0x1b) return status;
    constexpr std::size_t budget = 4 * 1024 * 1024;
    const auto cost = source.size() + std::char_traits<char>::length(name);
    if (cost > budget - scope->bytes) return status;
    auto* closure = reinterpret_cast<lua50::LClosure*>(state->top[-1].value.gc);
    if (!Can_Reload(closure->p)) return status;
    try {
        DumpBuffer out;
        if (leaf::dump_top_function(state, DumpBuffer::Write, &out) && !out.failed &&
            out.code.size() <= budget - scope->bytes - cost) {
            const auto total = cost + out.code.size();
            scope->chunks.push_back({name, std::move(source), std::move(out.code)});
            scope->bytes += total;
        }
    } catch (const std::bad_alloc&) {
        // The source has already compiled successfully.
    }
    return status;
}
}

void engine::lua::Install_Script_File_Hooks(lua50::lua_State* state, void* script) {
    lua50::LuaFileHooks hooks{reinterpret_cast<void*>(Open), reinterpret_cast<void*>(Close),
        reinterpret_cast<void*>(Read), nullptr, reinterpret_cast<void*>(Peek),
        reinterpret_cast<void*>(Message), state, script};
    leaf::Lua_Install_File_Hooks(state, &hooks);
}
