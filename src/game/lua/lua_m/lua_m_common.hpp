#pragma once

// Shared helpers for the lua_m recovery files (lgc.c of Lua 5.0.2, with the
// Petroglyph layouts from lua50.hpp). The lgc.c macros are written out here as
// small inline helpers.

#include "core/hook.hpp"
#include "game/lua/lua50.hpp"

#include <cstddef>
#include <cstdint>
#include "game/lua/lua_api.hpp"

namespace lua_m {

using lua50::GCObject;
using lua50::global_State;
using lua50::lu_byte;
using lua50::lu_mem;
using lua50::lua_State;
using lua50::Table;
using lua50::TObject;

// Bits of GCheader::marked used by the collector. An object with bit 0x01 or
// 0x10 set is not white (already marked, or fixed).
inline constexpr int kMarkedOrFixed = 0x11;
// Bit 0x02 on a userdata: separated, waiting for its __gc metamethod.
inline constexpr int kSeparatedBit = 0x02;
// Weak-table bits kept in Table::marked (0x02 weak keys, 0x04 weak values).
inline constexpr int kWeakKeyBit = 0x02;
inline constexpr int kWeakValueBit = 0x04;
// tmname index of the __mode tag method (ltm.h: index, newindex, gc, mode).
inline constexpr int TM_MODE = 3;
inline constexpr int TM_GC = 2;
// Table::flags bit for __mode (1 << TM_MODE: tag method known to be absent).
inline constexpr int kNoModeFlag = 1 << TM_MODE;
// Table::flags bit for __gc (1 << TM_GC).
inline constexpr int kNoGcFlag = 1 << TM_GC;

// The gray lists used by the mark phase. Field offsets are fixed by the
// original code: the mark functions push onto gray at +0x00 and onto the weak
// lists at +0x08 (weak keys only), +0x10 (weak values only) and +0x18 (both);
// +0x20 holds the global_State pointer (tmname[] is read through it).
// Bytes 0x08..0x28 are not otherwise described; the caller (luaC_step's mark
// phase, 0x1407bcbb0) owns the struct and is not recovered yet.
struct GCMarkState {
    GCObject* gray;
    GCObject* weakkeys;
    GCObject* weakvalues;
    GCObject* allweak;
    global_State* g;
};
static_assert(offsetof(GCMarkState, weakkeys) == 0x08 && offsetof(GCMarkState, weakvalues) == 0x10 &&
              offsetof(GCMarkState, allweak) == 0x18 && offsetof(GCMarkState, g) == 0x20);

inline GCObject* obj2gco(const void* p) { return reinterpret_cast<GCObject*>(const_cast<void*>(p)); }

// iscollectable: a TObject whose tag is above LUA_TNUMBER holds a GC object.
inline bool iscollectable(const TObject* o) { return o->tt > lua50::LUA_TNUMBER; }

}  // namespace lua_m
