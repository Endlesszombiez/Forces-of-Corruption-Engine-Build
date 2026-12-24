#include "game/ui/notifications.hpp"
#include "game/application/demo_state.hpp"
#include "game/modes/manager.hpp"
#include "game/platform/steam_lifecycle.hpp"
// Leaf group gh: small original routines called from one or two places each.
// Original names are unknown for all of them; the names describe what each
// routine does. Routines that could not be reproduced exactly are listed in
// the group report, not written here.

#include "game/timing/clock.hpp"
#include "core/hook.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"

namespace {

// ---- 0x140022ee0 ------------------------------------------------------------
// Original name unknown. Stores the milliseconds elapsed since the start value
// at 0x140a7bec0 in the dword at +8. The time comes from timeGetTime through
// the game's import slot (0x1407fd900).
struct Timer_Stamp_Owner {
    std::uint8_t Pad_0[8];
    std::uint32_t Elapsed_8;
};
static_assert(offsetof(Timer_Stamp_Owner, Elapsed_8) == 0x8);

void Store_Elapsed_Ticks_At_8(void* self) {
    using TimeGetTime = std::uint32_t (*)();
    const std::uint32_t now = engine::timing::Clock_Ticks();
    static_cast<Timer_Stamp_Owner*>(self)->Elapsed_8 = now - engine::timing::Clock_Origin();
}
REIMPL_REPLACE(0x140022ee0, Store_Elapsed_Ticks_At_8);

// ---- 0x140033690 ------------------------------------------------------------
// Original name unknown. Calls 0x14028d930 on the global at 0x140b153e0 with
// argument 0 (the same call the select event factories make) and returns true.
bool Reset_Global_Object_Return_True() {
    leaf::Set_Changed_Value_RY(engine::modes::Manager_Field<void,0x0>(), 0);
    return true;
}
REIMPL_REPLACE(0x140033690, Reset_Global_Object_Return_True);

// ---- 0x1400365d0 ------------------------------------------------------------
// Original name unknown. Converts the two int32 fields at +0xdc and +0xe0 to
// floats, stores them in out[0] and out[1], and returns out.
struct Int_Pair_Owner {
    std::uint8_t Pad_0[0xdc];
    std::int32_t Int_dc;
    std::int32_t Int_e0;
};
static_assert(offsetof(Int_Pair_Owner, Int_dc) == 0xdc);
static_assert(offsetof(Int_Pair_Owner, Int_e0) == 0xe0);

float* Read_Int_Pair_As_Float(void* self, float* out) {
    auto* owner = static_cast<Int_Pair_Owner*>(self);
    out[0] = static_cast<float>(owner->Int_dc);
    out[1] = static_cast<float>(owner->Int_e0);
    return out;
}
REIMPL_REPLACE(0x1400365d0, Read_Int_Pair_As_Float);

// ---- 0x1400463d0 ------------------------------------------------------------
// Original name unknown. Copies two dwords from src to dst and returns dst.
void* Copy_Two_Dwords(void* dst, const void* src) {
    auto* d = static_cast<std::uint32_t*>(dst);
    const auto* s = static_cast<const std::uint32_t*>(src);
    d[0] = s[0];
    d[1] = s[1];
    return dst;
}
REIMPL_REPLACE(0x1400463d0, Copy_Two_Dwords);

// ---- 0x1400463e0 ------------------------------------------------------------
// Original name unknown. Copies three dwords from src to dst and returns dst.
void* Copy_Three_Dwords(void* dst, const void* src) {
    auto* d = static_cast<std::uint32_t*>(dst);
    const auto* s = static_cast<const std::uint32_t*>(src);
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    return dst;
}
REIMPL_REPLACE(0x1400463e0, Copy_Three_Dwords);

// ---- 0x140046400 ------------------------------------------------------------
// Original name unknown. Stores three float arguments into dst and returns dst.
void* Set_Three_Floats(void* dst, float x, float y, float z) {
    auto* f = static_cast<float*>(dst);
    f[0] = x;
    f[1] = y;
    f[2] = z;
    return dst;
}
REIMPL_REPLACE(0x140046400, Set_Three_Floats);

// ---- 0x140046c50 ------------------------------------------------------------
// Original name unknown. out = in * scale for three floats; returns out.
float* Scale_Vec3(const float* in, float* out, float scale) {
    out[0] = scale * in[0];
    out[1] = scale * in[1];
    out[2] = scale * in[2];
    return out;
}
REIMPL_REPLACE(0x140046c50, Scale_Vec3);

// ---- 0x140046c80 ------------------------------------------------------------
// Original name unknown. out = a + b for three floats; returns out.
float* Add_Vec3(const float* a, float* out, const float* b) {
    out[0] = a[0] + b[0];
    out[1] = a[1] + b[1];
    out[2] = a[2] + b[2];
    return out;
}
REIMPL_REPLACE(0x140046c80, Add_Vec3);

// ---- 0x140046cc0 ------------------------------------------------------------
// Original name unknown. Subtracts the x and y components of other from self
// in place (z is untouched), copies the new x and y to out, and returns out.
float* Subtract_Vec2_In_Place_Copy_Out(float* self, float* out, const float* other) {
    const float old_y = self[1];
    self[0] = self[0] - other[0];
    const float new_y = old_y - other[1];
    self[1] = new_y;
    out[0] = self[0];
    out[1] = new_y;
    return out;
}
REIMPL_REPLACE(0x140046cc0, Subtract_Vec2_In_Place_Copy_Out);

// ---- 0x140047950 ------------------------------------------------------------
// Original name unknown. Linear interpolation of component 0 at the value of
// component 2 between two points: returns from[0] + (to[0] - from[0]) /
// (to[2] - from[2]) * (value - from[2]).
float Interpolate_First_At_Third(float value, const float* from, const float* to) {
    return ((to[0] - from[0]) / (to[2] - from[2])) * (value - from[2]) + from[0];
}
REIMPL_REPLACE(0x140047950, Interpolate_First_At_Third);

// ---- 0x140047980 ------------------------------------------------------------
// Original name unknown. As 0x140047950, interpolating component 1 at the
// value of component 2: from[1] + (to[1] - from[1]) / (to[2] - from[2]) *
// (value - from[2]).
float Interpolate_Second_At_Third(float value, const float* from, const float* to) {
    return ((to[1] - from[1]) / (to[2] - from[2])) * (value - from[2]) + from[1];
}
REIMPL_REPLACE(0x140047980, Interpolate_Second_At_Third);

// ---- 0x1400479b0 ------------------------------------------------------------
// Original name unknown. The object at +0x20 is a child that carries a flag
// byte at +0x4d. When the child exists and that flag equals 1, returns whether
// the float at +0x28 is <= 0 (written as 0.0 >= value, which is false for
// NaN, as the original's setae is). Otherwise returns false.
struct Flag_Child {
    std::uint8_t Pad_0[0x4d];
    std::uint8_t Flag_4d;
};
static_assert(offsetof(Flag_Child, Flag_4d) == 0x4d);

struct Flagged_Value_Owner {
    std::uint8_t Pad_0[0x20];
    Flag_Child* Child_20;
    float Value_28;
};
static_assert(offsetof(Flagged_Value_Owner, Child_20) == 0x20);
static_assert(offsetof(Flagged_Value_Owner, Value_28) == 0x28);

bool Child_Flag_Set_And_Value_Not_Positive(void* self) {
    const auto* owner = static_cast<const Flagged_Value_Owner*>(self);
    const Flag_Child* child = owner->Child_20;
    if (child == nullptr || child->Flag_4d != 1) {
        return false;
    }
    return 0.0f >= owner->Value_28;
}
REIMPL_REPLACE(0x1400479b0, Child_Flag_Set_And_Value_Not_Positive);

// ---- 0x140047a00 ------------------------------------------------------------
// Original name unknown. Squared length of a 2D vector: x * x + y * y.
float Length_Squared_2D(const float* v) {
    return v[0] * v[0] + v[1] * v[1];
}
REIMPL_REPLACE(0x140047a00, Length_Squared_2D);

// ---- 0x140048210 ------------------------------------------------------------
// Original name unknown. Stores the byte argument at +0x2065; when the reset
// argument is nonzero, also zeroes the dword at +0x2068.
struct Flag_Counter_Owner {
    std::uint8_t Pad_0[0x2065];
    std::uint8_t Flag_2065;
    std::uint8_t Pad_2066[2];
    std::uint32_t Counter_2068;
};
static_assert(offsetof(Flag_Counter_Owner, Flag_2065) == 0x2065);
static_assert(offsetof(Flag_Counter_Owner, Counter_2068) == 0x2068);

void Set_Flag_Byte_And_Maybe_Reset_Counter(void* self, std::uint8_t flag, bool reset) {
    auto* owner = static_cast<Flag_Counter_Owner*>(self);
    owner->Flag_2065 = flag;
    if (reset) {
        owner->Counter_2068 = 0;
    }
}
REIMPL_REPLACE(0x140048210, Set_Flag_Byte_And_Maybe_Reset_Counter);

// ---- 0x140049270 ------------------------------------------------------------
// Original name unknown. Stores two float arguments (xmm1, xmm2) at +0x5c and
// +0x60 and two int32 arguments (r9d and the fifth argument) at +0x64 and
// +0x68.
struct Float_Int_Owner {
    std::uint8_t Pad_0[0x5c];
    float Float_5c;
    float Float_60;
    std::int32_t Int_64;
    std::int32_t Int_68;
};
static_assert(offsetof(Float_Int_Owner, Float_5c) == 0x5c);
static_assert(offsetof(Float_Int_Owner, Float_60) == 0x60);
static_assert(offsetof(Float_Int_Owner, Int_64) == 0x64);
static_assert(offsetof(Float_Int_Owner, Int_68) == 0x68);

void Set_Float_Pair_And_Int_Pair(void* self, float first, float second, std::int32_t third,
                                 std::int32_t fourth) {
    engine::ui::Set_Notification_Parameters(*static_cast<engine::ui::Notification_Owner*>(self),first,second,static_cast<std::uint32_t>(third),fourth);
}
REIMPL_REPLACE(0x140049270, Set_Float_Pair_And_Int_Pair);

// ---- 0x140055220 ------------------------------------------------------------
// Original name unknown. Table of 0x70-byte records (array at +8, count at
// +0x10). Returns the byte at +0x6c of record[index] for 0 <= index < count,
// otherwise 0. The result is zero-extended to 32 bits.
struct Flag_Record {
    std::uint8_t Pad_0[0x6c];
    std::uint8_t Flag_6c;
    std::uint8_t Pad_6d[0x70 - 0x6d];
};
static_assert(sizeof(Flag_Record) == 0x70);
static_assert(offsetof(Flag_Record, Flag_6c) == 0x6c);

struct Flag_Record_Table {
    std::uint8_t Pad_0[8];
    Flag_Record* Records_8;
    std::int32_t Count_10;
};
static_assert(offsetof(Flag_Record_Table, Records_8) == 0x8);
static_assert(offsetof(Flag_Record_Table, Count_10) == 0x10);

std::uint32_t Get_Record_Flag_6c(void* self, std::int32_t index) {
    const auto* table = static_cast<const Flag_Record_Table*>(self);
    if (index < 0 || index >= table->Count_10) {
        return 0;
    }
    return table->Records_8[index].Flag_6c;
}
REIMPL_REPLACE(0x140055220, Get_Record_Flag_6c);

// ---- 0x14006bda0 ------------------------------------------------------------
// Original name unknown. Counts down the global at 0x140a61b90 when it is
// nonzero; when the count reaches 0 it calls SteamAPI_Shutdown through the
// import slot 0x1407fdcb8 (the original tail-jumps there).
void Steam_Release_Count_Shutdown() {
    engine::steam::Release_API();
}
REIMPL_REPLACE(0x14006bda0, Steam_Release_Count_Shutdown);

// ---- 0x14008c530 ------------------------------------------------------------
// Original name unknown. Clamps value to [low, high]: returns low when
// value < low; otherwise returns high when high < value, else value. The
// comparisons match the original minss, including for NaN.
float Clamp_Value_Between(float value, float low, float high) {
    if (value < low) {
        return low;
    }
    return (high < value) ? high : value;
}
REIMPL_REPLACE(0x14008c530, Clamp_Value_Between);

}  // namespace

namespace engine::application {
void Stamp_Demo_Activity(void* p){Store_Elapsed_Ticks_At_8(p);}
bool Reset_Selection_Activity(){return Reset_Global_Object_Return_True();}
}
