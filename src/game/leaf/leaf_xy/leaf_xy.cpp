#include "game/ai/perception_tokens.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/lua/script/game_object_wrapper.hpp"
#include "leaf_api_xy.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include <cstddef>
#include <cstdint>

namespace {
// RTTI GameObjectWrapper, vtables 0x14089a490 / 0x14089a538;
// member writes evidenced by constructor 0x14056d4c0.
struct Game_Object_Wrapper_XY {
    std::uint8_t LuaUserVar[0x28];
    void* SignalVtable;
    void* Object;
    std::uint8_t Released;
    std::uint8_t Pad39[7];
    void* Reference;
    void* First;
    void* Last;
    void* CacheFirst;
    void* CacheLast;
    void* CacheEnd;
    std::uint8_t Enabled;
};
static_assert(offsetof(Game_Object_Wrapper_XY, SignalVtable) == 0x28);
static_assert(offsetof(Game_Object_Wrapper_XY, Object) == 0x30);
static_assert(offsetof(Game_Object_Wrapper_XY, Released) == 0x38);
static_assert(offsetof(Game_Object_Wrapper_XY, Reference) == 0x40);
static_assert(offsetof(Game_Object_Wrapper_XY, First) == 0x48);
static_assert(offsetof(Game_Object_Wrapper_XY, Last) == 0x50);
static_assert(offsetof(Game_Object_Wrapper_XY, CacheFirst) == 0x58);
static_assert(offsetof(Game_Object_Wrapper_XY, CacheLast) == 0x60);
static_assert(offsetof(Game_Object_Wrapper_XY, CacheEnd) == 0x68);
static_assert(offsetof(Game_Object_Wrapper_XY, Enabled) == 0x70);
// MSVC member pointer moved from [rbp-0x10]: qword code address, zero
// adjustment dword, four unwritten padding bytes. Leave padding untouched.
struct Member_Pointer_XY {
    void* Function;
    std::int32_t Adjustment;
    std::uint8_t Padding[4];
};
static_assert(sizeof(Member_Pointer_XY) == 0x10);
static_assert(offsetof(Member_Pointer_XY, Function) == 0);
static_assert(offsetof(Member_Pointer_XY, Adjustment) == 8);
// RTTI LuaMemberFunctionWrapper<GameObjectWrapper>, vtable 0x14089a7a8.
struct Lua_Member_Wrapper_XY {
    std::uint8_t LuaUserVar[0x28];
    Member_Pointer_XY Member;
    void* Owner;
    std::uint8_t Bound;
    std::uint8_t Padding[7];
};
static_assert(sizeof(Lua_Member_Wrapper_XY) == 0x48);
static_assert(offsetof(Lua_Member_Wrapper_XY, Member) == 0x28);
static_assert(offsetof(Lua_Member_Wrapper_XY, Owner) == 0x38);
static_assert(offsetof(Lua_Member_Wrapper_XY, Bound) == 0x40);
} // namespace

namespace leaf {
std::uint32_t Initialize_Perception_Tokens_XY() {
    return engine::ai::Initialize_Perception_Token_Ids()?1u:0u;
}
REIMPL_REPLACE(0x1405b43d0, leaf::Initialize_Perception_Tokens_XY);

void* Construct_Game_Object_Wrapper_XY(void* self) {
    return engine::lua::Construct_Game_Object_Wrapper(self);
}
REIMPL_REPLACE(0x14056d4c0, leaf::Construct_Game_Object_Wrapper_XY);
} // namespace leaf
