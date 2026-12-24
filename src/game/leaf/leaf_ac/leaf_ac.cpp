#include "game/players/registry_access.hpp"
#include "game/render/weather_system.hpp"
#include "game/config/game_constants.hpp"
#include "game/config/damage.hpp"
#include "game/modes/manager.hpp"
#include "game/modes/resources.hpp"
// Leaf group ac: small original routines called from many places. Each struct
// below declares only the fields the disassembly touches, at the offsets the
// original uses. Original names are unknown unless noted. Routines that could
// not be reproduced exactly (virtual calls through unknown classes, STL
// deallocation tails, callees whose return value is passed through) are listed
// in the group report, not written here.
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/leaf/leaf_ac/leaf_api_ac.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_ah/leaf_api_ah.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"

// Recovered elsewhere and called directly (0x140215a30 in game/crc32.cpp).
namespace game {
std::uint32_t crc32_bytes(const void* source, std::uint32_t bytes, std::uint32_t previous) noexcept;
}  // namespace game

namespace {

// MSVC std::string layout: a 16-byte buffer/pointer union, size, capacity.
// Only the clear operation is recovered here (no allocation or free).
struct MsvcString {
    union {
        char* Ptr_0;
        char Buf_0[16];
    };
    std::uint64_t Size_10;
    std::uint64_t Capacity_18;
};
static_assert(sizeof(MsvcString) == 0x20);
static_assert(offsetof(MsvcString, Size_10) == 0x10);
static_assert(offsetof(MsvcString, Capacity_18) == 0x18);

// Same effect as std::string::clear() on the MSVC layout: size becomes zero and
// the first character becomes NUL. The first character lives in the heap block
// when the capacity is above 15 and in the inline buffer otherwise. Never frees.
void Clear_Msvc_String(MsvcString* s) {
    s->Size_10 = 0;
    char* first = s->Capacity_18 > 0xf ? s->Ptr_0 : s->Buf_0;
    *first = 0;
}

// ---- 0x14028af00 ------------------------------------------------------------
// Original name unknown. Returns true when the global byte at 0x140b270a1 is
// set, self->+0x38 is non-null, self->+0x2c is positive, and the int at
// +0x618 of the object at self->+0x38->+0x18 is zero.
struct Target618 {
    std::uint8_t Pad0[0x618];
    std::int32_t Int_618;
};
static_assert(offsetof(Target618, Int_618) == 0x618);

struct Link18 {
    std::uint8_t Pad0[0x18];
    Target618* Target_18;
};
static_assert(offsetof(Link18, Target_18) == 0x18);

struct Owner38 {
    std::uint8_t Pad0[0x2c];
    std::int32_t Int_2c;
    std::uint8_t Pad30[0x38 - 0x30];
    Link18* Link_38;
};
static_assert(offsetof(Owner38, Int_2c) == 0x2c);
static_assert(offsetof(Owner38, Link_38) == 0x38);

bool Link_Target_Is_Idle(void* self) {
    auto* owner = static_cast<Owner38*>(self);
    if (*engine::config::Game_Constants_Field<std::uint8_t,0x118a1>() == 0) {
        return false;
    }
    Link18* link = owner->Link_38;
    if (link == nullptr || owner->Int_2c <= 0) {
        return false;
    }
    return link->Target_18->Int_618 == 0;
}
REIMPL_REPLACE(0x14028af00, Link_Target_Is_Idle);

// ---- 0x14028c640 ------------------------------------------------------------
// Original name unknown. Resets a record of two cleared strings and a third
// string-sized slot to their default values. Writes only; nothing is freed.
struct Record28c640 {
    std::uint8_t Byte_0;
    std::uint8_t Pad1[3];
    std::int32_t Int_4;
    std::int32_t Int_8;
    std::int32_t Int_c;
    MsvcString Str_10;
    MsvcString Str_30;
    std::uint64_t Qword_50;
    MsvcString Str_58;
    std::uint8_t Byte_78;
    std::uint8_t Pad79[3];
    std::int32_t Int_7c;
    std::uint16_t Word_80;
    std::uint8_t Pad82[2];
    std::int32_t Int_84;
    std::uint16_t Word_88;
    std::uint8_t Byte_8a;
};
static_assert(offsetof(Record28c640, Int_4) == 0x4);
static_assert(offsetof(Record28c640, Int_c) == 0xc);
static_assert(offsetof(Record28c640, Str_10) == 0x10);
static_assert(offsetof(Record28c640, Str_30) == 0x30);
static_assert(offsetof(Record28c640, Qword_50) == 0x50);
static_assert(offsetof(Record28c640, Str_58) == 0x58);
static_assert(offsetof(Record28c640, Byte_78) == 0x78);
static_assert(offsetof(Record28c640, Int_7c) == 0x7c);
static_assert(offsetof(Record28c640, Word_80) == 0x80);
static_assert(offsetof(Record28c640, Int_84) == 0x84);
static_assert(offsetof(Record28c640, Word_88) == 0x88);
static_assert(offsetof(Record28c640, Byte_8a) == 0x8a);

void Reset_Record_Strings(void* self) { engine::modes::Reset_Mode_Request(self); }

// ---- 0x1402948d0 ------------------------------------------------------------
// Original name unknown. Returns the first item of the pointer list at
// self->+0x20 (count at +0x28) whose child at +0x68 is non-null and has the
// byte at +0x10b equal to 1. Returns null when no item qualifies.
struct Flag10bChild {
    std::uint8_t Pad0[0x10b];
    std::uint8_t Flag_10b;
};
static_assert(offsetof(Flag10bChild, Flag_10b) == 0x10b);

struct ListItem68 {
    std::uint8_t Pad0[0x68];
    Flag10bChild* Child_68;
};
static_assert(offsetof(ListItem68, Child_68) == 0x68);

struct ItemList {
    std::uint8_t Pad0[0x20];
    ListItem68** Items_20;
    std::int32_t Count_28;
};
static_assert(offsetof(ItemList, Items_20) == 0x20);
static_assert(offsetof(ItemList, Count_28) == 0x28);

void* Find_First_Item_With_Flag(void* self) {
    auto* list = static_cast<ItemList*>(self);
    for (std::int32_t i = 0; i < list->Count_28; ++i) {
        ListItem68* item = list->Items_20[i];
        if (item != nullptr && item->Child_68 != nullptr &&
            item->Child_68->Flag_10b == 1) {
            return item;
        }
    }
    return nullptr;
}
REIMPL_REPLACE(0x1402948d0, Find_First_Item_With_Flag);

// ---- 0x140294be0 ------------------------------------------------------------
// Original name unknown. Returns element `index` of a std::vector of pointers
// (begin at +0, end at +8), or null when the index is negative or past the end.
struct PointerVector {
    void** Begin_0;
    void** End_8;
};
static_assert(offsetof(PointerVector, End_8) == 0x8);

void* Pointer_Vector_At_Or_Null(void* vector, std::int32_t index) {
    auto* v = static_cast<PointerVector*>(vector);
    const std::int64_t count = static_cast<std::int64_t>(v->End_8 - v->Begin_0);
    if (index >= 0 && index < static_cast<std::int32_t>(count)) {
        return v->Begin_0[index];
    }
    return nullptr;
}
REIMPL_REPLACE(0x140294be0, Pointer_Vector_At_Or_Null);

// ---- 0x14029c040 ------------------------------------------------------------
// Original name unknown. Takes an unused first argument (rcx is overwritten
// before any read), an object and an id. Returns true when the object passes
// 0x14039b070, its +0x298 record's byte +0xe7 is clear, and either the object's
// int at +0x58 equals the id or the global check 0x14028afb0 returns 1, the
// record's byte +0x27 is 1, and 0x14039a230(object, id, 0) returns 1.
struct Sub298 {
    std::uint8_t Pad0[0x27];
    std::uint8_t Byte_27;
    std::uint8_t Pad28[0xe7 - 0x28];
    std::uint8_t Byte_e7;
};
static_assert(offsetof(Sub298, Byte_27) == 0x27);
static_assert(offsetof(Sub298, Byte_e7) == 0xe7);

struct Obj29c040 {
    std::uint8_t Pad0[0x58];
    std::int32_t Int_58;
    std::uint8_t Pad5c[0x298 - 0x5c];
    Sub298* Sub_298;
};
static_assert(offsetof(Obj29c040, Int_58) == 0x58);
static_assert(offsetof(Obj29c040, Sub_298) == 0x298);

bool Object_Id_Or_Accepted_Check(std::uint64_t /*rcx: not read by the original*/,
                                 void* object, std::int32_t id) {
    if (object == nullptr) {
        return false;
    }
    if (!gameobject::Is_Selection_Flag_Set(static_cast<GameObjectClass*>(object))) {
        return false;
    }
    auto* obj = static_cast<Obj29c040*>(object);
    if (obj->Sub_298->Byte_e7 != 0) {
        return false;
    }
    if (obj->Int_58 == id) {
        return true;
    }
    if (static_cast<std::uint8_t>(leaf::Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())) != 1) {
        return false;
    }
    if (obj->Sub_298->Byte_27 != 1) {
        return false;
    }
    return static_cast<std::uint8_t>(leaf::Relate_Flag_Owner_Pair_Entry(object, id, std::uint64_t{0})) == 1;
}
REIMPL_REPLACE(0x14029c040, Object_Id_Or_Accepted_Check);

// ---- 0x1402acb10 ------------------------------------------------------------
// Original name unknown. Returns the first helper's result minus the second
// helper's result, where the second result is clamped at zero first:
// first - max(second, 0). Both helpers receive (self, index). The arithmetic
// wraps like the original 32-bit `lea`/`sub`.
std::int32_t Index_Result_Minus_Clamped(void* self, std::int32_t index) {
    const std::int32_t first = static_cast<std::int32_t>(leaf::Player_Population_Limit_PB(self, index));
    const std::int32_t second = static_cast<std::int32_t>(leaf::Rounded_Group_Float_Sum_JL(self, index));
    const std::uint32_t clamped = second < 0 ? static_cast<std::uint32_t>(second) : 0U;
    const std::uint32_t delta = clamped - static_cast<std::uint32_t>(second);
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(first) + delta);
}
REIMPL_REPLACE(0x1402acb10, Index_Result_Minus_Clamped);

// ---- 0x1402b0470 ------------------------------------------------------------
// Original name unknown. Owner keeps a count (+0x478) and an array (+0x470) of
// 0x58-byte entries whose first int is a key. A null key matches any non-empty
// owner. Returns false for an empty owner, true when the key is found.
struct KeyedEntry {
    std::int32_t Key_0;
    std::uint8_t Pad4[0x58 - 4];
};
static_assert(sizeof(KeyedEntry) == 0x58);

struct KeyedOwner {
    std::uint8_t Pad0[0x470];
    KeyedEntry* Entries_470;
    std::int32_t Count_478;
};
static_assert(offsetof(KeyedOwner, Entries_470) == 0x470);
static_assert(offsetof(KeyedOwner, Count_478) == 0x478);

struct KeySource {
    std::uint8_t Pad0[0x50];
    std::int32_t Key_50;
};
static_assert(offsetof(KeySource, Key_50) == 0x50);

bool Keyed_Entry_Matches_Key(void* self, void* key) {
    auto* owner = static_cast<KeyedOwner*>(self);
    const std::int32_t count = owner->Count_478;
    if (count == 0) {
        return false;
    }
    if (key == nullptr) {
        return true;
    }
    if (count <= 0) {
        return false;
    }
    const std::int32_t wanted = static_cast<KeySource*>(key)->Key_50;
    for (std::int32_t i = 0; i < count; ++i) {
        if (owner->Entries_470[i].Key_0 == wanted) {
            return true;
        }
    }
    return false;
}
REIMPL_REPLACE(0x1402b0470, Keyed_Entry_Matches_Key);

// ---- 0x1402c7bb0 ------------------------------------------------------------
// Original name unknown. Searches the std::vector of 64-bit masks at +0x1600
// for the first element that shares any bit with `mask`. Returns its index,
// or -1 when the mask is zero or no element matches.
struct MaskVector {
    std::uint8_t Pad0[0x1600];
    std::uint64_t* Begin_1600;
    std::uint64_t* End_1608;
};
static_assert(offsetof(MaskVector, Begin_1600) == 0x1600);
static_assert(offsetof(MaskVector, End_1608) == 0x1608);

std::int32_t Find_First_Mask_Hit(void* self, std::uint64_t mask) {
    if (mask == 0) {
        return -1;
    }
    auto* vec = static_cast<MaskVector*>(self);
    const std::uint32_t count = static_cast<std::uint32_t>(vec->End_1608 - vec->Begin_1600);
    for (std::uint32_t i = 0; i < count; ++i) {
        if ((vec->Begin_1600[i] & mask) != 0) {
            return static_cast<std::int32_t>(i);
        }
    }
    return -1;
}
REIMPL_REPLACE(0x1402c7bb0, Find_First_Mask_Hit);

// ---- 0x1402c8480 ------------------------------------------------------------
// Original name unknown. Searches the same mask vector from the last element
// backwards for the first element sharing a bit with `mask`. Returns -1 for a
// zero mask. The original loop has no lower bound: the caller must guarantee a
// hit. The index is 32-bit and wraps like the original `dec eax`.
std::int32_t Find_Last_Mask_Hit(void* self, std::uint64_t mask) {
    if (mask == 0) {
        return -1;
    }
    auto* vec = static_cast<MaskVector*>(self);
    const std::uint32_t count = static_cast<std::uint32_t>(vec->End_1608 - vec->Begin_1600);
    std::uint32_t index = count - 1U;
    while ((vec->Begin_1600[index] & mask) == 0) {
        index = index - 1U;
    }
    return static_cast<std::int32_t>(index);
}
REIMPL_REPLACE(0x1402c8480, Find_Last_Mask_Hit);

// ---- 0x1402f48f0 ------------------------------------------------------------
// Original name unknown. When the callback pointer at +0x2878 is set and the
// flag argument's low byte is non-zero, calls the callback with cl = 1 and
// the full rdx argument, then clears the bytes at +0x20b3 and +0x20e8. Otherwise
// it only clears them. The callback's signature is not known: it is called as
// (rcx, rdx, r8, r9) with rcx's upper bits left as the object pointer's and
// r8/r9 passed through untouched.
struct Owner20b3 {
    std::uint8_t Pad0[0x20b3];
    std::uint8_t Byte_20b3;
    std::uint8_t Pad20b4[0x20e8 - 0x20b4];
    std::uint8_t Byte_20e8;
    std::uint8_t Pad20e9[0x2878 - 0x20e9];
    void* Callback_2878;
};
static_assert(offsetof(Owner20b3, Byte_20b3) == 0x20b3);
static_assert(offsetof(Owner20b3, Byte_20e8) == 0x20e8);
static_assert(offsetof(Owner20b3, Callback_2878) == 0x2878);

void Invoke_Callback_If_Flagged(void* self, std::uint64_t flag_rdx, std::uint64_t r8,
                                std::uint64_t r9) {
    auto* owner = static_cast<Owner20b3*>(self);
    void* callback = owner->Callback_2878;
    if (callback != nullptr && (flag_rdx & 0xff) != 0) {
        using Callback = void (*)(std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t);
        const std::uint64_t rcx_arg =
            (reinterpret_cast<std::uintptr_t>(self) & ~std::uintptr_t{0xff}) | 1U;
        reinterpret_cast<Callback>(callback)(rcx_arg, flag_rdx, r8, r9);
        owner->Byte_20b3 = 0;
        owner->Byte_20e8 = 0;
        return;
    }
    owner->Byte_20e8 = 0;
    owner->Byte_20b3 = 0;
}
REIMPL_REPLACE(0x1402f48f0, Invoke_Callback_If_Flagged);

// ---- 0x140326a30 ------------------------------------------------------------
// Original name unknown. Walks the list whose sentinel is at self->+0x68. For
// each node whose object (at node+0x18) has the byte at +0x660 set, calls
// 0x14052eb10(object, arg2, arg3, zero-extended arg4). Returns true at the
// first call that returns 1, false otherwise.
struct ListNode {
    ListNode* Next_0;
    ListNode* Prev_8;
    std::uint8_t Pad10[8];
    void* Object_18;
};
static_assert(offsetof(ListNode, Object_18) == 0x18);

struct ListOwner68 {
    std::uint8_t Pad0[0x68];
    ListNode* Head_68;
};
static_assert(offsetof(ListOwner68, Head_68) == 0x68);

struct ListObject660 {
    std::uint8_t Pad0[0x660];
    std::uint8_t Flag_660;
};
static_assert(offsetof(ListObject660, Flag_660) == 0x660);

bool Any_Enabled_Object_Accepts(void* self, std::uint64_t arg2, std::uint64_t arg3,
                                std::uint8_t arg4) {
    auto* owner = static_cast<ListOwner68*>(self);
    ListNode* head = owner->Head_68;
    ListNode* node = head->Next_0;
    if (node == head) {
        return false;
    }
    do {
        auto* obj = static_cast<ListObject660*>(node->Object_18);
        if (obj->Flag_660 != 0 &&
            static_cast<std::uint8_t>(leaf::StorySubPlotClass_Matches_PH(obj, reinterpret_cast<void*>(arg2), reinterpret_cast<void*>(arg3),
                                       std::uint64_t{arg4})) == 1) {
            return true;
        }
        node = node->Next_0;
    } while (node != owner->Head_68);
    return false;
}
REIMPL_REPLACE(0x140326a30, Any_Enabled_Object_Accepts);

// ---- 0x14034ce20 ------------------------------------------------------------
// Original name unknown. Returns bit 0 of the byte at +0x3e0 of the object at
// self->+0x80, or false when that pointer is null.
struct Flag3e0Object {
    std::uint8_t Pad0[0x3e0];
    std::uint8_t Flag_3e0;
};
static_assert(offsetof(Flag3e0Object, Flag_3e0) == 0x3e0);

struct Owner80 {
    std::uint8_t Pad0[0x80];
    Flag3e0Object* Object_80;
};
static_assert(offsetof(Owner80, Object_80) == 0x80);

bool Object_80_Has_Flag_3e0(void* self) {
    Flag3e0Object* object = static_cast<Owner80*>(self)->Object_80;
    if (object == nullptr) {
        return false;
    }
    return (object->Flag_3e0 & 1) != 0;
}
REIMPL_REPLACE(0x14034ce20, Object_80_Has_Flag_3e0);

// ---- 0x140371a10 ------------------------------------------------------------
// Original name unknown. Once only (while the dword cache at 0x140b2c314 is
// zero), computes the length of the NUL-terminated string the pointer at
// 0x140a28560 points to and stores the result of 0x140215a30(string, length,
// 0) in the cache.
std::uint32_t Cache_Default_Name_Id() {
    return engine::config::Default_Damage_Hash();
}
REIMPL_REPLACE(0x140371a10, Cache_Default_Name_Id);

// ---- 0x1403722a0 ------------------------------------------------------------
// Original name unknown. Multiplies the float at self->+0x1d68 by the value
// 0x140468510(global 0x140b30b40, int at +0x168c, arg2), or by 1.0 when that
// value is at most 0.0001f (a NaN value is kept, as the original's comiss does).
struct Scale1d68 {
    std::uint8_t Pad0[0x168c];
    std::int32_t Int_168c;
    std::uint8_t Pad1690[0x1d68 - 0x1690];
    float Float_1d68;
};
static_assert(offsetof(Scale1d68, Int_168c) == 0x168c);
static_assert(offsetof(Scale1d68, Float_1d68) == 0x1d68);

float Scale_By_Lookup_Or_One(void* self, std::uint64_t arg2) {
    auto* owner = static_cast<Scale1d68*>(self);
    float ratio = static_cast<float>(leaf::Type_Setting_Float_QK(static_cast<void*>(&engine::graphics::Weather_System()),
                                      owner->Int_168c, reinterpret_cast<void*>(arg2)));
    if (ratio <= 0.0001f) {
        ratio = 1.0f;
    }
    return ratio * owner->Float_1d68;
}
REIMPL_REPLACE(0x1403722a0, Scale_By_Lookup_Or_One);

// ---- 0x1403734d0 ------------------------------------------------------------
// Original name unknown. When arg3 is non-null and its object at +0xb8 is set,
// stores the int at +0x22c of that object into *out and returns 0. Otherwise
// stores self->+0x79c into *out and returns self->+0x7c0 (64-bit).
struct Child22c {
    std::uint8_t Pad0[0x22c];
    std::int32_t Int_22c;
};
static_assert(offsetof(Child22c, Int_22c) == 0x22c);

struct Source_b8 {
    std::uint8_t Pad0[0xb8];
    Child22c* Child_b8;
};
static_assert(offsetof(Source_b8, Child_b8) == 0xb8);

struct Owner79c {
    std::uint8_t Pad0[0x79c];
    std::int32_t Int_79c;
    std::uint8_t Pad7a0[0x7c0 - 0x7a0];
    std::uint64_t Qword_7c0;
};
static_assert(offsetof(Owner79c, Int_79c) == 0x79c);
static_assert(offsetof(Owner79c, Qword_7c0) == 0x7c0);

std::uint64_t Read_79c_Or_Child_22c(void* self, std::int32_t* out, void* source) {
    auto* owner = static_cast<Owner79c*>(self);
    if (source != nullptr) {
        Child22c* child = static_cast<Source_b8*>(source)->Child_b8;
        if (child != nullptr) {
            *out = child->Int_22c;
            return 0;
        }
    }
    *out = owner->Int_79c;
    return owner->Qword_7c0;
}
REIMPL_REPLACE(0x1403734d0, Read_79c_Or_Child_22c);

// ---- 0x1403736a0 ------------------------------------------------------------
// Original name unknown. Returns value / divisor, where value is the float at
// +0x3b0 (or 0x140372560(self) when that is not above zero) and divisor is the
// float at +0x388. Returns 1.0 unless both are above zero.
struct Ratio3b0 {
    std::uint8_t Pad0[0x388];
    float Float_388;
    std::uint8_t Pad38c[0x3b0 - 0x38c];
    float Float_3b0;
};
static_assert(offsetof(Ratio3b0, Float_388) == 0x388);
static_assert(offsetof(Ratio3b0, Float_3b0) == 0x3b0);

float Ratio_3b0_Over_388(void* self) {
    auto* owner = static_cast<Ratio3b0*>(self);
    float value = owner->Float_3b0;
    if (!(value > 0.0f)) {
        value = leaf::Scaled_Field_38C_By_Mode(self);
    }
    const float divisor = owner->Float_388;
    if (divisor > 0.0f && value > 0.0f) {
        return value / divisor;
    }
    return 1.0f;
}
REIMPL_REPLACE(0x1403736a0, Ratio_3b0_Over_388);

// ---- 0x140373ac0 ------------------------------------------------------------
// Original name unknown. Reads an int at +0x1c of the record returned by
// 0x14025e500 (given a 48-byte scratch buffer). Returns 0 when that int is zero;
// otherwise 2 when it is at least self->+0x17bc and 0x14025de50() is non-zero,
// and 1 in all other cases.
struct CountRecord {
    std::uint8_t Pad0[0x1c];
    std::int32_t Int_1c;
};
static_assert(offsetof(CountRecord, Int_1c) == 0x1c);

struct CountOwner {
    std::uint8_t Pad0[0x17bc];
    std::int32_t Int_17bc;
};
static_assert(offsetof(CountOwner, Int_17bc) == 0x17bc);

std::uint32_t Classify_Count_Against_Limit(void* self) {
    std::uint8_t scratch[48];
    auto* record = static_cast<CountRecord*>(static_cast<void*>(leaf::Get_Current_Graphics_Detail_VR(scratch)));
    if (record->Int_1c == 0) {
        return 0;
    }
    if (static_cast<CountOwner*>(self)->Int_17bc <= record->Int_1c &&
        leaf::Check_Byte_Or_Forward() != 0) {
        return 2;
    }
    return 1;
}
REIMPL_REPLACE(0x140373ac0, Classify_Count_Against_Limit);

}  // namespace

namespace leaf {

std::int32_t Classify_Model_Shadow_AC(void* self) { return static_cast<std::int32_t>(::Classify_Count_Against_Limit(self)); }

// Entry point for other groups (0x1403722a0 is registered above).
float Scale_By_Lookup_Or_One(void* self, std::uint64_t arg2) {
    return ::Scale_By_Lookup_Or_One(self, arg2);
}

}  // namespace leaf

namespace leaf {
void Invoke_Callback_If_Flagged(void* self, std::uint64_t flag, std::uint64_t r8, std::uint64_t r9) { ::Invoke_Callback_If_Flagged(self, flag, r8, r9); }
}

namespace leaf {
std::int32_t Find_First_Mask_Hit(void* self, std::uint64_t mask) { return ::Find_First_Mask_Hit(self, mask); }
}

namespace leaf {
std::int32_t Find_Last_Mask_Hit(void* self, std::uint64_t mask) { return ::Find_Last_Mask_Hit(self, mask); }
}
namespace leaf { void Reset_Record_Strings_Entry(void* self) { Reset_Record_Strings(self); } }  // 0x14028c640
namespace leaf { std::int32_t Index_Result_Minus_Clamped_Entry(void* self, std::int32_t index) { return Index_Result_Minus_Clamped(self, index); } }  // 0x1402acb10
namespace leaf { std::uint64_t Read_Political_Control_AC(void* type,std::int32_t* out,void* source) { return ::Read_79c_Or_Child_22c(type,out,source); } }

void* players::Find_First_Player_With_Flag(void* list) { return Find_First_Item_With_Flag(list); }
