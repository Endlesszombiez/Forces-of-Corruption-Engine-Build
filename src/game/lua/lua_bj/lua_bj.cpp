#include "game/lua/lua_v/saved_userdata_cache.hpp"
#include "leaf_api_lua_bj.hpp"

#include "core/hook.hpp"
#include "game/lua/lua_api.hpp"
#include "game/statics/static_templates.hpp"

#include <emmintrin.h>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {

// The persistence entry's stack state, rbp-0x79..rbp-0x49. LoadState's
// unnamed bytes hold the userdata callback and the prototype-index flag.
// LoadFunction uses the same extended layout in lua_v.
struct SaveLoadState {
    lua50::lua_State* L;
    lua50::ZIO* Z;
    lua50::Mbuffer* b;
    leaf::LuaSaveUserdataReader userdata_reader;
    int swap;
    int use_index;
    const char* name;
};
static_assert(offsetof(SaveLoadState, L) == 0x00);
static_assert(offsetof(SaveLoadState, Z) == 0x08);
static_assert(offsetof(SaveLoadState, b) == 0x10);
static_assert(offsetof(SaveLoadState, userdata_reader) == 0x18);
static_assert(offsetof(SaveLoadState, swap) == 0x20);
static_assert(offsetof(SaveLoadState, use_index) == 0x24);
static_assert(offsetof(SaveLoadState, name) == 0x28);
static_assert(sizeof(SaveLoadState) == sizeof(leaf::LoadState));

// The cache created by LoadSaveRegistries (0x1407c4820), shared across loads.
using SavedUserdata=engine::lua::Saved_Userdata_Record;
static_assert(offsetof(SavedUserdata, udata) == 0);
static_assert(offsetof(SavedUserdata, key) == 8);
static_assert(sizeof(SavedUserdata) == 0x10);

// These are the loader's inlined LoadChar/LoadInt operations. Keep the same
// calls to luaZ_fill/luaZ_read, including the low-dword read-result check.
int ReadSaveByte(SaveLoadState* S) {
    const std::size_t remaining = S->Z->n;
    S->Z->n = remaining - 1;
    int byte;
    if (remaining == 0) {
        byte = leaf::luaZ_fill(S->Z);
    } else {
        byte = static_cast<unsigned char>(*S->Z->p);
        ++S->Z->p;
    }
    if (byte == -1) {
        leaf::luaG_runerror(S->L, "unexpected end of file in %s", S->name);
    }
    return byte;
}

int ReadSaveInt(SaveLoadState* S) {
    int value;
    if (S->swap == 0) {
        if (static_cast<std::uint32_t>(leaf::luaZ_read(S->Z, &value, 4)) != 0) {
            leaf::luaG_runerror(S->L, "unexpected end of file in %s", S->name);
        }
    } else {
        auto* bytes = reinterpret_cast<unsigned char*>(&value);
        for (int i = 3; i >= 0; --i) {
            bytes[i] = static_cast<unsigned char>(ReadSaveByte(S));
        }
    }
    if (value < 0) {
        leaf::luaG_runerror(S->L, "bad integer in %s", S->name);
    }
    return value;
}

inline void setobj(lua50::TObject* destination, const lua50::TObject* source) {
    destination->tt = source->tt;
    destination->value = source->value;
}

}  // namespace

namespace leaf {

// Petroglyph addition, original name unknown: combined numusearray,
// numusehash and computesizes. Rule 15: eax is only the final comparison
// temporary; caller 0x1407c05e1 ignores it and consumes the two out parameters.
void luaH_rehash_sizes(lua50::Table* t, int* array_size, int* hash_used) {
    int nums[25];
    const int sizearray = t->sizearray;
    int total_used = 0;
    int scanned = 0;
    std::ptrdiff_t position = 0;
    for (int exponent = 0; exponent <= 24; ++exponent) {
        const int limit = 1 << exponent;
        if (limit > sizearray && scanned >= sizearray) {
            std::memset(nums + exponent, 0,
                               static_cast<std::size_t>(25 - exponent) * sizeof(int));
            break;
        }
        nums[exponent] = 0;
        const int end = limit <= sizearray ? limit : sizearray;
        if (position < end) {
            const std::ptrdiff_t count = end - position;
            scanned += static_cast<int>(count);
            lua50::TObject* element = t->array + position;
            position += count;
            for (std::ptrdiff_t left = count; left != 0; --left, ++element) {
                if (element->tt != lua50::LUA_TNIL) {
                    ++nums[exponent];
                    ++total_used;
                }
            }
        }
    }

    *array_size = total_used;
    const int node_count = static_cast<int>(1u << (t->lsizenode & 31));
    int narray = total_used;
    if (node_count != 0) {
        for (std::ptrdiff_t i = node_count; i != 0;) {
            lua50::Node* node = t->node + --i;
            if (node->i_val.tt != lua50::LUA_TNIL) {
                if (node->i_key.tt == lua50::LUA_TNUMBER) {
                    const double number = node->i_key.value.n;
                    // cvttsd2si, including its INT_MIN result for NaN/overflow;
                    // ucomisd's unordered path does not classify a numeric key.
                    const int key = _mm_cvttsd_si32(_mm_set_sd(number));
                    if (static_cast<double>(key) == number && key >= 1 &&
                        ((static_cast<std::uint32_t>(key) - 1u) & 0xff000000u) == 0) {
                        const int bucket = luaO_ceillog2(static_cast<std::uint32_t>(key) - 1u) + 1;
                        ++nums[bucket];
                        ++*array_size;
                    }
                }
                ++total_used;
            }
        }
        narray = *array_size;
    }

    int cumulative = nums[0];
    int best_used = cumulative;
    int best_exponent = cumulative != 0 ? 0 : -1;
    for (int exponent = 1; cumulative < narray; ++exponent) {
        const int half_size = static_cast<int>(1u << ((exponent - 1) & 31));
        if (narray < half_size) break;
        if (nums[exponent] > 0) {
            cumulative += nums[exponent];
            if (cumulative >= half_size) {
                best_exponent = exponent;
                best_used = cumulative;
            }
        }
    }
    *hash_used = total_used - best_used;
    *array_size = best_exponent == -1 ? 0 : static_cast<int>(1u << (best_exponent & 31));
}
REIMPL_REPLACE(0x1407c0620, leaf::luaH_rehash_sizes);

// Petroglyph addition, original name unknown: restores a complete saved Lua
// state, including userdata hooks and the live call stack. Rule 15: the two
// exits leave only luaM_realloc's residual rax; caller 0x1407b9ea3 ignores it.
void Petroglyph_Load_Game(lua50::lua_State* L, lua50::lua_Chunkreader reader, void* data,
                         const char* name, LuaSaveUserdataReader userdata_reader, int clear_userdata_cache) {
    lua50::Mbuffer buffer{nullptr, 0};
    lua50::ZIO stream;
    luaZ_init(&stream, reader, data, name);
    SaveLoadState state;
    state.name = stream.name;
    state.Z = &stream;
    state.b = &buffer;
    state.userdata_reader = userdata_reader;
    state.L = L;
    state.use_index = 1;
    state.swap = 0;
    auto* S = reinterpret_cast<LoadState*>(&state);

    free_save_registries(L);
    LoadHeader(S);
    // The first nonnegative word is discarded; the second counts root protos.
    ReadSaveInt(&state);
    const int root_count = ReadSaveInt(&state);
    for (std::uint32_t remaining = static_cast<std::uint32_t>(root_count);
         root_count > 0 && remaining != 0; --remaining) {
        LoadFunction(S, nullptr);
    }
    LoadSaveRegistries(S);

    for (int i = 0; i < state.L->save_metatables.count; ++i) {
        lua50::TObject key;
        LoadObject(&key, S);
        while (key.tt != lua50::LUA_TNIL) {
            lua50::TObject value;
            LoadObject(&value, S);
            if (value.tt != lua50::LUA_TNIL) {
                setobj(luaH_set(state.L, state.L->save_metatables.array[i], &key), &value);
            }
            LoadObject(&key, S);
        }
        const int flags = ReadSaveByte(&state);
        state.L->save_metatables.array[i]->flags = static_cast<lua50::lu_byte>(flags);
    }
    LoadTables(S);

    for (std::uint32_t i = 0; static_cast<int>(i) < state.L->save_userdata.count; ++i) {
        if (static_cast<lua50::lu_byte>(ReadSaveByte(&state)) != 0) {
            const int index = ReadSaveInt(&state);
            auto* metatable = static_cast<lua50::Table*>(
                statics::One_Based_Element_Or_Null<0x28>(reinterpret_cast<const std::uint8_t*>(state.L), index));
            static_cast<lua50::Udata*>(state.L->save_userdata.array[i])->metatable = metatable;
        }
        if (state.userdata_reader != nullptr) {
            auto* userdata = static_cast<lua50::Udata*>(state.L->save_userdata.array[i]);
            // signature from call site 0x1407c546a: rcx=state.L, edx=0,
            // r8d=zero-based index, r9=payload, stack+0x20=size_t length,
            // stack+0x28=Z->data. No return register is consumed.
            state.userdata_reader(state.L, 0u, i, userdata + 1, userdata->len, state.Z->data);
        }
    }

    const int stack_size = ReadSaveInt(&state);
    luaD_reallocstack(L, stack_size);
    const int top_index = ReadSaveInt(&state);
    L->top = L->stack + static_cast<std::ptrdiff_t>(top_index);
    const int base_index = ReadSaveInt(&state);
    lua50::TObject* slot = L->stack;
    L->base = slot + static_cast<std::ptrdiff_t>(base_index);
    while (slot < L->top) {
        LoadObject(slot, S);
        ++slot;
    }

    const int globals_index = ReadSaveInt(&state);
    L->_gt.tt = lua50::LUA_TTABLE;
    L->_gt.value.gc = static_cast<lua50::GCObject*>(
        statics::One_Based_Element_Or_Null<0x38>(reinterpret_cast<const std::uint8_t*>(L), globals_index));

    const int ci_size = ReadSaveInt(&state);
    luaD_reallocCI(L, ci_size);
    const int end_ci_index = ReadSaveInt(&state);
    L->end_ci = L->base_ci + static_cast<std::ptrdiff_t>(end_ci_index);
    const int current_ci_index = ReadSaveInt(&state);
    lua50::CallInfo* ci = L->base_ci;
    L->ci = ci + static_cast<std::ptrdiff_t>(current_ci_index);
    // Inclusive: the current CallInfo is serialized too, even for index zero.
    while (ci <= L->ci) {
        const int frame_base = ReadSaveInt(&state);
        ci->base = state.L->stack + static_cast<std::ptrdiff_t>(frame_base);
        const int frame_top = ReadSaveInt(&state);
        ci->top = state.L->stack + static_cast<std::ptrdiff_t>(frame_top);
        const int frame_state = ReadSaveInt(&state);
        ci->state = frame_state;
        if ((frame_state & lua50::CI_C) == 0) {
            const int proto_index = ReadSaveInt(&state);
            lua50::Proto* proto = Petroglyph_Proto_By_Index(state.L, proto_index);
            const int saved_pc = ReadSaveInt(&state);
            ci->savedpc = proto->code + static_cast<std::ptrdiff_t>(saved_pc);
            const int tailcalls = ReadSaveInt(&state);
            ci->tailcalls = tailcalls;
        }
        ++ci;
    }

    buffer.buffer = static_cast<char*>(luaM_realloc(L, buffer.buffer, static_cast<lua50::lu_mem>(buffer.size), 0));
    buffer.size = 0;
    if (clear_userdata_cache != 0) {
        auto** cache = &engine::lua::Load_Userdata_Cache().Data;
        auto* capacity = &engine::lua::Load_Userdata_Cache().Capacity;
        auto* count = &engine::lua::Load_Userdata_Cache().Count;
        luaM_realloc(L, *cache, static_cast<lua50::lu_mem>(*capacity) << 4, 0);
        *cache = nullptr;
        *capacity = 0;
        *count = 0;
    }
}
REIMPL_REPLACE(0x1407c5020, leaf::Petroglyph_Load_Game);

}  // namespace leaf
