#include "game/lua/script/execution_context.hpp"
#include "game/input/cursor_manager.hpp"
#include "game/profile/player_profile.hpp"
#include "game/render/window_state.hpp"
// Small original wrappers and value operations; original names are unknown.
#include <cstddef>
#include <cstdint>
#include <cstring>
#include "core/hook.hpp"
#include "game/statics/static_templates.hpp"

namespace game {
std::uint32_t crc32_bytes(const void*, std::uint32_t, std::uint32_t) noexcept;
}
#include "game/leaf/leaf_q/leaf_api_q.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/lua/lua_c/leaf_api_lua_c.hpp"
#include "game/lua/lua_b/leaf_api_lua_b.hpp"
#include "game/lua/lua_a/leaf_api_lua_a.hpp"
#include "game/lua/lua_api.hpp"
#include "game/lua/lua_t/leaf_api_lua_t.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
namespace {
struct QuantizedField {
    float Minimum, Scale, Maximum;
    std::int32_t Bits;
};
static_assert(sizeof(QuantizedField) == 0x10);
static_assert(offsetof(QuantizedField, Scale) == 4);
static_assert(offsetof(QuantizedField, Maximum) == 8);
static_assert(offsetof(QuantizedField, Bits) == 0xc);
void Initialize_Quantized_Field_Bits(QuantizedField* field, std::int32_t bits) {
    field->Maximum = 1.0f;
    field->Minimum = 0.0f;
    field->Bits = bits;
    field->Scale = bits == 33 ? 0.0f : 1.0f;
}
REIMPL_REPLACE(0x140241940, Initialize_Quantized_Field_Bits);

struct LuaExecutionRecord {
    std::uint8_t Padding[0x38];
    void* Context;
};
static_assert(offsetof(LuaExecutionRecord, Context) == 0x38);
void* Get_Lua_Execution_Context(void* state) {
    auto* record = reinterpret_cast<LuaExecutionRecord*>(leaf::Lua_Get_File_Hooks(static_cast<lua50::lua_State*>(state)));
    return record ? record->Context : nullptr;
}
REIMPL_REPLACE(0x140245790, Get_Lua_Execution_Context);

struct LuaScriptStateView {
    std::uint8_t Padding[0x58];
    void* State;
};
static_assert(offsetof(LuaScriptStateView, State) == 0x58);
void Remove_Lua_Thread_Table_Entry(LuaScriptStateView* script, void* thread) {
    leaf::lua_pushlstring(static_cast<lua50::lua_State*>(script->State),
        "LuaThreadTable", std::size_t{14});
    leaf::lua_gettable(static_cast<lua50::lua_State*>(script->State), std::int32_t{-10001});
    if (static_cast<std::int32_t>(leaf::lua_type(static_cast<lua50::lua_State*>(script->State), std::int32_t{-1})) == 5) {
        statics::Push_Tagged_Value<8>(static_cast<std::uint8_t*>(script->State),
            reinterpret_cast<std::uint64_t>(thread));
        leaf::lua_pushnil(static_cast<lua50::lua_State*>(script->State));
        leaf::lua_settable(static_cast<lua50::lua_State*>(script->State), std::int32_t{-3});
        leaf::lua_settop(static_cast<lua50::lua_State*>(script->State), std::int32_t{-2});
    }
}
REIMPL_REPLACE(0x140248d10, Remove_Lua_Thread_Table_Entry);

struct VideoModeState {
    std::uint8_t ActiveMode;
    std::uint8_t Padding01[0x3f];
    std::uint32_t Mode40;
    std::uint8_t Padding44[0x44];
    std::uint32_t Mode88;
};
static_assert(offsetof(VideoModeState, Mode40) == 0x40);
static_assert(offsetof(VideoModeState, Mode88) == 0x88);
void Set_Video_Mode_Available(std::uint8_t available) {
    engine::graphics::Set_Vsync_Enabled(available);
}
REIMPL_REPLACE(0x14025e360, Set_Video_Mode_Available);
bool Is_Video_Mode_Available() {
    const auto* state = static_cast<const VideoModeState*>(engine::graphics::Display_Field<void>());
    return (state->ActiveMode ? state->Mode40 : state->Mode88) != 0x80000000u;
}
REIMPL_REPLACE(0x14025ebc0, Is_Video_Mode_Available);

void Set_Packed_Rgb_From_Copy(const float* rgb) {
    float copy[3];
    std::memcpy(copy, rgb, sizeof(copy));
    leaf::Store_Packed_Rgb_Color_Components(copy);
}
REIMPL_REPLACE(0x14025fc80, Set_Packed_Rgb_From_Copy);
void Set_Gamma_And_Save_Profile(float gamma) {
    leaf::Set_Primary_Device_Gamma_SF(gamma);
    *player_profile::Field<float>(&PlayerProfileClass::Gamma) = gamma;
    (&player_profile::Global())->PlayerProfileClass::Save();
}
REIMPL_REPLACE(0x14025fcc0, Set_Gamma_And_Save_Profile);

struct CameraTranslationView {
    std::uint8_t Padding00[8];
    std::uint32_t X;
    std::uint8_t Padding0c[0xc];
    std::uint32_t Y;
};
static_assert(offsetof(CameraTranslationView, X) == 8);
static_assert(offsetof(CameraTranslationView, Y) == 0x18);
struct CameraOwnerView {
    std::uint8_t Padding00[0x40];
    const CameraTranslationView* Transform;
};
static_assert(offsetof(CameraOwnerView, Transform) == 0x40);
struct Vector3Bits { std::uint32_t X, Y, Z; };
static_assert(sizeof(Vector3Bits) == 0xc);
void Get_Camera_Origin_And_Direction(const CameraOwnerView* owner,
                                    Vector3Bits* origin, Vector3Bits* direction) {
    const auto x = owner->Transform->X;
    const auto y = owner->Transform->Y;
    origin->X = x ^ 0x80000000u;
    origin->Y = y ^ 0x80000000u;
    origin->Z = 0;
    direction->X = direction->Y = 0;
    direction->Z = 0xbf800000u;
}
REIMPL_REPLACE(0x140261690, Get_Camera_Origin_And_Direction);

struct PointerModeEntry {
    std::uint8_t Padding00[0x10];
    std::uint32_t NameCrc;
    std::uint8_t Padding14[0x3c];
};
static_assert(sizeof(PointerModeEntry) == 0x50);
static_assert(offsetof(PointerModeEntry, NameCrc) == 0x10);
std::uint32_t Find_Pointer_Mode_By_Name(const PointerModeEntry* entries, const char* name) {
    return engine::input::Find_Cursor_Mode(entries,name);
}
REIMPL_REPLACE(0x140262510, Find_Pointer_Mode_By_Name);
const char* Get_Pointer_Mode_Name(void*, std::uint32_t index) {
    return engine::input::Cursor_Mode_Name(index);
}
REIMPL_REPLACE(0x140262580, Get_Pointer_Mode_Name);

struct ViewportBoundsView {
    std::uint8_t Padding00[0x60];
    float Left, Top, Right, Bottom;
    std::uint8_t Padding70[0x450];
    std::uint8_t Inverted;
};
static_assert(offsetof(ViewportBoundsView, Left) == 0x60);
static_assert(offsetof(ViewportBoundsView, Top) == 0x64);
static_assert(offsetof(ViewportBoundsView, Right) == 0x68);
static_assert(offsetof(ViewportBoundsView, Bottom) == 0x6c);
static_assert(offsetof(ViewportBoundsView, Inverted) == 0x4c0);
struct Vector2 { float X, Y; };
Vector2* Viewport_To_Normalized(const ViewportBoundsView* view, Vector2* out, float x, float y) {
    float u = (x - view->Left) / (view->Right - view->Left);
    float v = (y - view->Top) / (view->Bottom - view->Top);
    if (view->Inverted) { u = 1.0f - u; v = 1.0f - v; }
    // Preserve the instruction order, including rounding and NaN paths.
    out->X = ((u - 0.5f) + u) - 0.5f;
    out->Y = ((v - 0.5f) + v) - 0.5f;
    return out;
}
REIMPL_REPLACE(0x14026af80, Viewport_To_Normalized);
} // namespace

namespace leaf { void Set_Gamma_And_Save_Profile(float gamma) { ::Set_Gamma_And_Save_Profile(gamma); } }

// ---- 0x140262980 (added in review; callee in this file) --------------------
// Original name unknown. Looks up the pointer mode named by the game string
// (0x140262510 over the 53 records at +0x10, CRC at record +0) and stores the
// three values at record +0x28, +0x2c and +0x4c. Nothing happens for an empty
// name, a negative value or an unknown name.
struct PointerModeValues {
    std::uint32_t NameCrc;          // +0x00
    std::uint8_t Padding04[0x24];
    std::int32_t First_28;
    std::int32_t Second_2C;
    std::uint8_t Padding30[0x1c];
    std::int32_t Third_4C;
};
static_assert(offsetof(PointerModeValues, First_28) == 0x28);
static_assert(offsetof(PointerModeValues, Second_2C) == 0x2c);
static_assert(offsetof(PointerModeValues, Third_4C) == 0x4c);
static_assert(sizeof(PointerModeValues) == sizeof(PointerModeEntry));

struct PointerModeTable {
    std::uint8_t Padding00[0x10];
    PointerModeValues Records[53];
};
static_assert(offsetof(PointerModeTable, Records) == 0x10);

void Set_Pointer_Mode_Values(void* self, const statics::GameString* name, std::int32_t first,
                             std::int32_t second, std::int32_t third) {
    if (name->Size < 1 || first < 0 || second < 0 || third < 0) {
        return;
    }
    const std::uint32_t index =
        Find_Pointer_Mode_By_Name(static_cast<const PointerModeEntry*>(self), name->c_str());
    if (index > 0x34) {
        return;
    }
    PointerModeValues& record = static_cast<PointerModeTable*>(self)->Records[index];
    record.First_28 = first;
    record.Second_2C = second;
    record.Third_4C = third;
}
REIMPL_REPLACE(0x140262980, Set_Pointer_Mode_Values);
namespace leaf { void Initialize_Quantized_Field_Bits_Entry(void* field, std::int32_t bits) { Initialize_Quantized_Field_Bits(static_cast<QuantizedField*>(field), bits); } }  // 0x140241940

void* engine::lua::Execution_Context(void* state){return Get_Lua_Execution_Context(state);}

void engine::lua::Remove_Thread_Root(void* script,void* thread){Remove_Lua_Thread_Table_Entry(static_cast<LuaScriptStateView*>(script),thread);}

namespace engine::graphics {void Set_Frame_Clear_Color(const float* rgb){::Set_Packed_Rgb_From_Copy(rgb);}}

namespace leaf {
void Get_Camera_Origin_And_Direction_Entry(void* owner, void* origin, void* direction) {
    ::Get_Camera_Origin_And_Direction(static_cast<const CameraOwnerView*>(owner),
                                    static_cast<Vector3Bits*>(origin),
                                    static_cast<Vector3Bits*>(direction));
}
}  // namespace leaf
