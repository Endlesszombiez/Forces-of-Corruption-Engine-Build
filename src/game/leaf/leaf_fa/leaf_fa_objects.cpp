#include "game/leaf/leaf_fa/leaf_api_fa.hpp"
#include "game/config/game_constants.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/foundation/math_runtime.hpp"
// Leaf group fa: small routines that other recovered code calls. Original names
// are unknown for all of them; the names describe what each routine does.
// Global float constants at 0x140b... are writable .data and are read at run time;
// 0x1407ffaf8 is .rdata (1.0f, checked against the image).

#include "game/players/registry_access.hpp"
#include "core/hook.hpp"

#include <cstddef>
#include <cstdint>

#include "game/collision/collision_common.hpp"
#include "game/core/debug.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_cq/leaf_api_cq.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_o/leaf_api_o.hpp"
#include "game/leaf/leaf_p/leaf_api_p.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/statics/singletons.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"

namespace leaf_fa {
namespace {

// ---- Shared object types used by several routines of this group ------------

// The object at +0x298 of an Entity: its name text, a pointer at +0x1440 and three
// fields that the routines of this group read.
struct Data298 {
    std::uint8_t Unknown00[0xf8];
    statics::GameString Name_F8;
    std::uint8_t Unknown118[0x1440 - 0x118];
    struct Sound1440* Ptr_1440;
    std::uint8_t Unknown1448[0x1e38 - 0x1448];
    float Float_1E38;
    float Float_1E3C;
    std::int32_t Int_1E40;
};
static_assert(offsetof(Data298, Name_F8) == 0xf8);
static_assert(offsetof(Data298, Ptr_1440) == 0x1440);
static_assert(offsetof(Data298, Float_1E38) == 0x1e38);
static_assert(offsetof(Data298, Float_1E3C) == 0x1e3c);
static_assert(offsetof(Data298, Int_1E40) == 0x1e40);

// The object at +0x1440 of Data298: two floats used when the sound state changes.
struct Sound1440 {
    std::uint8_t Unknown00[0xbc];
    float Float_BC;
    float Float_C0;
};
static_assert(offsetof(Sound1440, Float_BC) == 0xbc);
static_assert(offsetof(Sound1440, Float_C0) == 0xc0);

// An object reached through a pointer at +0x100 of an Entity. Its sub-object at
// +8 (address only; its extent is unknown) is passed to the callees, and a float
// sits at +0x88 of the same object.
struct Attached {
    std::uint8_t Unknown00[8];
    std::uint8_t Sub_08[0x80];
    float Float_88;
};
static_assert(offsetof(Attached, Sub_08) == 0x8);
static_assert(offsetof(Attached, Float_88) == 0x88);

// An object with an int at +8 (a count).
struct Counted {
    std::uint8_t Unknown00[8];
    std::int32_t Count_08;
};
static_assert(offsetof(Counted, Count_08) == 0x8);

// Node reached through a pointer at +0x1a8 of an Entity; its pointer at +0x30 is
// cleared when it equals the object being released.
struct Holder1A8 {
    std::uint8_t Unknown00[0x30];
    void* Ptr_30;
};
static_assert(offsetof(Holder1A8, Ptr_30) == 0x30);

// Child object at +0xa8 of an Entity: a flag byte at +0xd0 and a pointer at +0x1f0.
struct Child_A8 {
    std::uint8_t Unknown00[0xd0];
    std::uint8_t Flag_D0;
    std::uint8_t Unknown_D1[0x1f0 - 0xd1];
    void* Ptr_1F0;
};
static_assert(offsetof(Child_A8, Flag_D0) == 0xd0);
static_assert(offsetof(Child_A8, Ptr_1F0) == 0x1f0);

// Pointer vector at +0x2d0 of an Entity: element pointers at +8, count at +0x10.
struct ObjectList {
    std::uint8_t Unknown00[8];
    void** Items_08;
    std::int32_t Count_10;
};
static_assert(offsetof(ObjectList, Items_08) == 0x8);
static_assert(offsetof(ObjectList, Count_10) == 0x10);

// The entity that most of these routines work on. Only the fields they touch are
// named; its real type is unknown.
struct Entity {
    std::uint8_t Unknown00[0x38];
    std::uint8_t Field_38[0x20];  // address passed as this+0x38; extent unknown
    std::int32_t Int_58;
    std::uint8_t Unknown5C[0xa8 - 0x5c];
    Child_A8* Ptr_A8;
    std::uint8_t UnknownB0[0xf8 - 0xb0];
    void* Ptr_F8;
    Attached* Ptr_100;
    std::uint8_t Unknown108[0x1a8 - 0x108];
    Holder1A8* Ptr_1A8;
    std::uint8_t Unknown1B0[0x210 - 0x1b0];
    Counted* Ptr_210;
    std::uint8_t Unknown218[0x298 - 0x218];
    Data298* Ptr_298;
    void* Ptr_2A0;
    std::uint8_t Unknown2A8[0x2b0 - 0x2a8];
    Entity* Ptr_2B0;
    std::uint8_t Unknown2B8[0x2c0 - 0x2b8];
    void* Ptr_2C0;
    std::uint8_t Unknown2C8[0x2d0 - 0x2c8];
    ObjectList* Ptr_2D0;
    std::uint8_t Unknown2D8[0x2e0 - 0x2d8];
    void* Ptr_2E0;
    std::uint8_t Unknown2E8[0x335 - 0x2e8];
    std::uint8_t Byte_335;
    std::uint8_t Unknown336[0x383 - 0x336];
    std::uint8_t Byte_383;
    std::uint8_t Unknown384[0x3a0 - 0x384];
    std::uint8_t Byte_3A0;
    std::uint8_t Unknown3A1[0x3a7 - 0x3a1];
    std::uint8_t Byte_3A7;
    std::uint8_t Unknown3A8[0x3b7 - 0x3a8];
    std::uint8_t Byte_3B7;
};
static_assert(offsetof(Entity, Field_38) == 0x38);
static_assert(offsetof(Entity, Int_58) == 0x58);
static_assert(offsetof(Entity, Ptr_A8) == 0xa8);
static_assert(offsetof(Entity, Ptr_F8) == 0xf8);
static_assert(offsetof(Entity, Ptr_100) == 0x100);
static_assert(offsetof(Entity, Ptr_1A8) == 0x1a8);
static_assert(offsetof(Entity, Ptr_210) == 0x210);
static_assert(offsetof(Entity, Ptr_298) == 0x298);
static_assert(offsetof(Entity, Ptr_2A0) == 0x2a0);
static_assert(offsetof(Entity, Ptr_2B0) == 0x2b0);
static_assert(offsetof(Entity, Ptr_2C0) == 0x2c0);
static_assert(offsetof(Entity, Ptr_2D0) == 0x2d0);
static_assert(offsetof(Entity, Ptr_2E0) == 0x2e0);
static_assert(offsetof(Entity, Byte_335) == 0x335);
static_assert(offsetof(Entity, Byte_383) == 0x383);
static_assert(offsetof(Entity, Byte_3A0) == 0x3a0);
static_assert(offsetof(Entity, Byte_3A7) == 0x3a7);
static_assert(offsetof(Entity, Byte_3B7) == 0x3b7);

// Object at +0x88 of a lookup result (0x140397d90) with an int at +0x88.
struct Lookup {
    std::uint8_t Unknown00[0x88];
    std::int32_t Int_88;
};
static_assert(offsetof(Lookup, Int_88) == 0x88);

// ---- 0x140385590 -----------------------------------------------------------
// Original name unknown. Scales the float at +0x28 by the value of 0x140385ae0
// when that float lies in [0, 1]. Then, when the pointer at +0x40 and the count
// at +0x8c are both set, it looks up the object for them (0x140394e10) and keeps
// it at +0x48 only when its +0x10 pointer equals the one at +0x40. Finally it
// clears the count and calls 0x140386660 with (-1, true), then tail-calls 0x140387e60.
struct FractionOwner {
    std::uint8_t Unknown00[0x28];
    float Fraction_28;
    std::uint8_t Unknown2C[0x40 - 0x2c];
    void* Ptr_40;
    void* Ptr_48;
    std::uint8_t Unknown50[0x8c - 0x50];
    std::int32_t Count_8C;
};
static_assert(offsetof(FractionOwner, Fraction_28) == 0x28);
static_assert(offsetof(FractionOwner, Ptr_40) == 0x40);
static_assert(offsetof(FractionOwner, Ptr_48) == 0x48);
static_assert(offsetof(FractionOwner, Count_8C) == 0x8c);

struct FoundObject {
    std::uint8_t Unknown00[0x10];
    void* Ptr_10;
};
static_assert(offsetof(FoundObject, Ptr_10) == 0x10);

void Scale_Fraction_And_Reset_Target(FractionOwner* self) {
    if (self->Fraction_28 >= 0.0f && self->Fraction_28 <= 1.0f) {
        const float scale = static_cast<float>(leaf::Get_Modified_Mode_Value_RI(self));
        self->Fraction_28 = scale * self->Fraction_28;
    }
    if (self->Ptr_40 != nullptr && self->Count_8C != 0) {
        auto* found = static_cast<FoundObject*>(
            leaf::Find_Listed_Entry_By_Id(self->Ptr_40, self->Count_8C));
        self->Ptr_48 = found;
        if (found->Ptr_10 != self->Ptr_40) self->Ptr_48 = nullptr;
    }
    self->Count_8C = 0;
    leaf::Destroy_Hard_Point_ZI(self, std::int32_t{-1}, std::uint8_t{1});
    leaf::Apply_Named_Bone_Z_Rotation_CQ(self);
}

// ---- 0x140385620 -----------------------------------------------------------
// Original name unknown. Returns the byte at +0x3d5 of the object at +0x20. When
// the object at +0x10 has a record (0x140294bc0, keyed by the int at +0x58 of
// that object) with a non-null pointer at +0x360, the result is the flag when
// the float at +0x22c of the +0x20 object is above the threshold in 0x140b27048,
// otherwise 1. Returns a zero-extended byte, so the type is 32 bits wide.
struct Ident10 {
    std::uint8_t Unknown00[0x58];
    std::int32_t Id_58;
};
static_assert(offsetof(Ident10, Id_58) == 0x58);

struct Settings20 {
    std::uint8_t Unknown00[0x22c];
    float Float_22C;
    std::uint8_t Unknown230[0x3d5 - 0x230];
    std::uint8_t Flag_3D5;
};
static_assert(offsetof(Settings20, Float_22C) == 0x22c);
static_assert(offsetof(Settings20, Flag_3D5) == 0x3d5);

struct FlagOwner {
    std::uint8_t Unknown00[0x10];
    Ident10* Ptr_10;
    std::uint8_t Unknown18[0x8];
    Settings20* Ptr_20;
};
static_assert(offsetof(FlagOwner, Ptr_10) == 0x10);
static_assert(offsetof(FlagOwner, Ptr_20) == 0x20);

struct LookupRecord {
    std::uint8_t Unknown00[0x360];
    void* Ptr_360;
};
static_assert(offsetof(LookupRecord, Ptr_360) == 0x360);

std::uint32_t Flag_Or_One_By_Float_Threshold(FlagOwner* self) {
    const std::uint32_t flag = self->Ptr_20->Flag_3D5;
    if (self->Ptr_10 != nullptr) {
        auto* record = static_cast<LookupRecord*>(
            collision::Find_Owner_By_Index(::players::Primary_Field<void>(), self->Ptr_10->Id_58));
        if (record != nullptr && record->Ptr_360 != nullptr) {
            // cmova in the original: the flag when the threshold is below the value.
            const float threshold = *engine::config::Game_Constants_Field<float,0x11848>();
            return (threshold < self->Ptr_20->Float_22C) ? flag : 1u;
        }
    }
    return flag;
}

// ---- 0x140385730 -----------------------------------------------------------
// Original name unknown. Writes three floats to the out pointer: all zero when
// 0x14012d2c0 rejects the object at +0x2a0 of the +0x10 object with the int at
// +0x2c; otherwise the copied bone matrix first axis is scaled by the float
// at +0x448 of the +0x20 object. Returns the out pointer.
struct Holder10 {
    std::uint8_t Unknown00[0x2a0];
    void* Ptr_2A0;
};
static_assert(offsetof(Holder10, Ptr_2A0) == 0x2a0);

struct Settings448 {
    std::uint8_t Unknown00[0x448];
    float Float_448;
};
static_assert(offsetof(Settings448, Float_448) == 0x448);

struct VectorOwner {
    std::uint8_t Unknown00[0x10];
    Holder10* Ptr_10;
    std::uint8_t Unknown18[0x8];
    Settings448* Ptr_20;
    std::uint8_t Unknown28[0x4];
    std::int32_t Int_2C;
};
static_assert(offsetof(VectorOwner, Ptr_10) == 0x10);
static_assert(offsetof(VectorOwner, Ptr_20) == 0x20);
static_assert(offsetof(VectorOwner, Int_2C) == 0x2c);

float* Vector_From_Field_Or_Zero(VectorOwner* self, float* out) {
    float matrix[12];
    void* object = game::Get_Hierarchy_Model(self->Ptr_10->Ptr_2A0);
    const bool hit = static_cast<bool>(leaf::alHModel_Copy_Matrix_NF(object, self->Int_2C,
                                        matrix));
    if (!hit) {
        out[0] = 0.0f;
        out[1] = 0.0f;
        out[2] = 0.0f;
        return out;
    }
    const float fraction = self->Ptr_20->Float_448;
    out[0] = matrix[0] * fraction;
    out[1] = matrix[4] * fraction;
    out[2] = matrix[8] * fraction;
    return out;
}

// ---- 0x14038de00 -----------------------------------------------------------
// Original name unknown. Calls 0x1403a92f0 with 0x1b and the int, float and
// zero arguments taken from the Data298 object, then tail-calls 0x140265550 with
// the object at +0x2a0 and the float at +0x1e38 when the object at +0x2a0 is set.
void Apply_Effect_1B_Settings(Entity* self) {
    Data298* data = self->Ptr_298;
    leaf::Change_Object_Animation_YF(self, std::int32_t{0x1b}, data->Int_1E40, std::int32_t{0},
                       data->Float_1E3C, 1.0f, std::int32_t{0}, std::int32_t{0},
                       std::uint8_t{1}, std::uint8_t{0});
    void* object = self->Ptr_2A0;
    if (object != nullptr) {
        // The original reloads this->+0x298 after the call.
        const float value = self->Ptr_298->Float_1E38;
        tiny::Set_Float_Field<0xd4>(object, value);
    }
}

// ---- 0x14038f840 -----------------------------------------------------------
// Original name unknown. Counts the objects with 0x140294df0(this). For each
// index below that count it takes the element of the pointer vector at +0x2d0
// and, when the element is set, calls 0x140387b70(element, 0, 0). The count is
// re-read on each pass.
void Apply_Zero_To_Each_Listed_Object(Entity* self) {
    std::int32_t index = 0;
    // 0x140294df0 is statics::Field_Of_Member_Or_Zero<0x2d0, 0x10>: the count of the list.
    std::int32_t count = statics::Field_Of_Member_Or_Zero<0x2d0, 0x10>(
        reinterpret_cast<const std::uint8_t*>(self));
    if (0 < count) {
        std::int64_t slot = 0;
        do {
            ObjectList* list = self->Ptr_2D0;
            if (list != nullptr && slot >= 0 && index < list->Count_10) {
                void* item = list->Items_08[slot];
                if (item != nullptr) {
                    leaf::Set_Target_State_KR(item, nullptr, nullptr);
                }
            }
            ++index;
            ++slot;
            count = statics::Field_Of_Member_Or_Zero<0x2d0, 0x10>(
                reinterpret_cast<const std::uint8_t*>(self));
        } while (index < count);
    }
}

// ---- 0x1403920c0 -----------------------------------------------------------
// Original name unknown. Forwards the object to the callees at +0xf8 and +0x100,
// then clears each of the pointers at +0x2b0, +0x2c0, +0x1a8->+0x30 and (through
// 0x140391310 with true) +0x2e0 that equals it.
void Clear_Object_References(Entity* self, void* object) {
    if (self->Ptr_F8 != nullptr) {
        static_cast<void>(leaf::Remove_Pointer_From_Vector_18(self->Ptr_F8, self, reinterpret_cast<std::uintptr_t>(object)));
    }
    if (self->Ptr_100 != nullptr) {
        leaf::Notify_Filtered_Events_UP(self->Ptr_100->Sub_08, object);
    }
    if (object == self->Ptr_2B0) self->Ptr_2B0 = nullptr;
    if (self->Ptr_2C0 == object) self->Ptr_2C0 = nullptr;
    Holder1A8* holder = self->Ptr_1A8;
    if (holder != nullptr && holder->Ptr_30 == object) holder->Ptr_30 = nullptr;
    if (self->Ptr_2E0 == object) leaf::Destroy_Object_ZI(self, std::uint8_t{1});
}

// ---- 0x1403924f0 -----------------------------------------------------------
// Original name unknown. Releases the child at +0xa8 (0x1405545a0, then 0x140422040
// on its +0x1f0 pointer when set), runs 0x140220ed0 with the field at +0x38, sets
// 0x1403a7e30 with 0 and tail-calls 0x1403a7cf0 with 0.
void Release_Child_Then_Set_State_0(Entity* self, std::uint8_t flag, float, float scale) {
    if (self->Ptr_A8 != nullptr) {
        // dl and xmm2 are passed through untouched (fixed in review).
        leaf::Update_Scaled_Timer_Max(self->Ptr_A8, flag, scale);
        if (self->Ptr_A8 != nullptr && self->Ptr_A8->Ptr_1F0 != nullptr) {
            leaf::Reset_State_If_Last_Item_Unready(self->Ptr_A8->Ptr_1F0);
        }
    }
    void* owner = statics::Signal_Generator();
    leaf::Dispatch_Optional_Signal_UB(owner, self->Field_38, std::int32_t{0x16}, std::uintptr_t{0});
    leaf::Set_Engine_Moving_Audio_BU(self, std::uint8_t{0});
    leaf::Set_Engine_Idle_Audio_XJ(self, std::uint8_t{0});
}

// ---- 0x140393980 -----------------------------------------------------------
// Original name unknown. Same shape as Release_Child_Then_Set_State_0 but it
// returns at once when the child at +0xa8 has flag 1 at +0xd0, uses 0x17 for
// 0x140220ed0 and calls 0x1403a7cf0 with 1 (not a tail call).
void Release_Child_Then_Set_State_1(Entity* self) {
    Child_A8* child = self->Ptr_A8;
    if (child != nullptr) {
        if (child->Flag_D0 == 1) return;
        reinterpret_cast<LocomotorDataPackClass*>(child)->Reset_Path_Timer();
        if (child->Ptr_1F0 != nullptr) {
            leaf::Reset_State_If_Last_Item_Unready(child->Ptr_1F0);
        }
    }
    void* owner = statics::Signal_Generator();
    leaf::Dispatch_Optional_Signal_UB(owner, self->Field_38, std::int32_t{0x17}, std::uintptr_t{0});
    leaf::Set_Engine_Idle_Audio_XJ(self, std::uint8_t{1});
}

// ---- 0x1403952a0 -----------------------------------------------------------
// Original name unknown. Looks up a record (0x140397d90) and, when it and the
// object at +0x100 are set, returns 0x14037bd50(+0x100 object + 8, record +0x88)
// as a 64-bit value. The index argument (edx) is passed through to the lookup
// unchanged. Without a record the result is 0; without the +0x100 object it is
// the record pointer (rax at the ret).
std::uint64_t Get_Lookup_Value(Entity* self, std::int32_t index) {
    auto* lookup = static_cast<Lookup*>(leaf::Scan_Records_From_Index_Entry(self, index));
    if (lookup == nullptr) return 0;
    if (self->Ptr_100 == nullptr) return reinterpret_cast<std::uint64_t>(lookup);
    return reinterpret_cast<std::uint64_t>(leaf::Find_Entry_By_Id_38(self->Ptr_100->Sub_08, lookup->Int_88));
}

// ---- 0x1403969b0 -----------------------------------------------------------
// Original name unknown. Calls 0x140396850 with the three entry arguments
// unchanged, then returns 0x140776d48(a*a + b*b) for the two float pointers.
float Length_Of_Float_Pair(void* self, float* a, float* b) {
    collision::Collision_Object_Dimensions(self, a, b);
    const float square_a = *a * *a;
    const float square_b = *b * *b;
    const float sum = square_a + square_b;
    return foundation::Square_Root(sum);
}

// ---- 0x140396fe0 -----------------------------------------------------------
// Original name unknown. Returns true when the entity has no active link count.
// Byte +0x3a7 must be set; then, when the byte at +0x383 is -1 the test uses the
// object at +0x2b0 (true if that is missing, flagged, has no +0x210 object or its
// count is zero), otherwise the object at +0x210 (true if missing or count zero).
bool Linked_Count_Is_Zero_Or_Missing(Entity* self) {
    if (self->Byte_3A7 == 0) return false;
    if (self->Byte_383 == 0xff) {
        Entity* link = self->Ptr_2B0;
        if (link == nullptr || link->Byte_383 == 0xff) return true;
        Counted* count = link->Ptr_210;
        if (count == nullptr) return true;
        return count->Count_08 == 0;
    }
    Counted* count = self->Ptr_210;
    if (count == nullptr) return true;
    return count->Count_08 == 0;
}

// ---- 0x14039a100 -----------------------------------------------------------
// Original name unknown. Returns 1 when 0x140370320 (object at +0x298, id, -1)
// holds for ids 0x5c, 0x5b, 0x60 or 0x5f in that order, otherwise 0. The 0 path
// returns the last call's byte, which is 0.
std::uint8_t Has_Any_Of_Four_Ids(Entity* self) {
    static constexpr std::uint32_t kIds[] = {0x5c, 0x5b, 0x60, 0x5f};
    for (const std::uint32_t id : kIds) {
        if (leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(self->Ptr_298),
                                   static_cast<std::int32_t>(id), std::int32_t{-1})) {
            return 1;
        }
    }
    return 0;
}

// ---- 0x14039fe00, 0x1403a00f0, 0x1403a0110 ---------------------------------
// Original names unknown. Each one forwards the object (rdx, passed unchanged) to
// a callee with the sub-object at +0x100 + 8, and returns false when the object
// is null or the +0x100 pointer is null. The callee returns a bool (al), which is
// passed through. The early exit of 0x14039fe00 has no meaningful rax; false is
// used there.
bool Forward_To_Sub_Object_A(Entity* self, void* object) {
    if (object == nullptr || self->Ptr_100 == nullptr) return false;
    return leaf::Object_Typed_Check_8(self->Ptr_100->Sub_08, object);
}

bool Forward_To_Sub_Object_B(Entity* self, void* object) {
    if (object == nullptr || self->Ptr_100 == nullptr) return false;
    return leaf::Object_Typed_Check_7(self->Ptr_100->Sub_08, object);
}

bool Forward_To_Sub_Object_C(Entity* self, void* object) {
    if (object == nullptr || self->Ptr_100 == nullptr) return false;
    return leaf::Object_Typed_Check_7_If_Kind(self->Ptr_100->Sub_08, object);
}

// ---- 0x1403a0500 -----------------------------------------------------------
// Original name unknown. Prints the "has terminated a credit siphon effect"
// message when the other object's byte at +0x335 is not -1, 0x140294a70 for the
// global at 0x140a16fd0 equals this object's int at +0x58, and both objects have a
// +0x298 data object. The message text is 0x140866640; Debug_Printf is a no-op in
// retail, but the call and its arguments are kept.
void Report_Siphon_Ended(Entity* self, Entity* other) {
    if (other == nullptr || other->Byte_335 == 0xff) return;
    if (leaf::Current_Pointer_Field_4C(::players::Primary_Field<void>()) != self->Int_58) {
        return;
    }
    Data298* self_data = self->Ptr_298;
    if (self_data == nullptr) return;
    Data298* other_data = other->Ptr_298;
    if (other_data == nullptr) return;
    Debug_Printf("%s has terminated a credit siphon effect on %s!\012", self_data->Name_F8.c_str(),
                 other_data->Name_F8.c_str());
}

// ---- 0x1403a0b70 -----------------------------------------------------------
// Original name unknown. Returns true (no detection) unless both objects have
// their +0x298 data objects, this object has a +0x100 object and 0x1405324d0 (this,
// other) is below that object's float at +0x88. In that case it prints the
// "narrowly evaded detection" message (0x1408665c8) and returns false.
bool Check_Narrow_Evasion(Entity* self, Entity* other) {
    if (self->Ptr_298 == nullptr || other == nullptr || other->Ptr_298 == nullptr ||
        self->Ptr_100 == nullptr) {
        return true;
    }
    // 0x1405324d0 is leaf_h::Random_Unit, a random value in [0, 1] (not a distance).
    const float roll = leaf_h::Random_Unit();
    if (!(self->Ptr_100->Float_88 > roll)) return true;
    Debug_Printf("%s has narrowly evaded detection by %s!\012", self->Ptr_298->Name_F8.c_str(),
                 other->Ptr_298->Name_F8.c_str());
    return false;
}

// ---- 0x1403a7af0 -----------------------------------------------------------
// Original name unknown. Unless the flag bit 8 at +0x3a0 is set and the flag
// argument is zero, calls 0x140265490 with the object at +0x2a0 when set, the
// 8-byte argument unchanged and the float (int at 0x140b0a320 as uint32) /
// (int at 0x140b0a340) (both read at run time).
void Call_Fade_With_Inverse_Ratio(Entity* self, std::uintptr_t arg, std::uint8_t flag) {
    if ((self->Byte_3A0 & 8) != 0 && flag == 0) return;
    void* object = self->Ptr_2A0;
    if (object == nullptr) return;
    const float numerator =
        static_cast<float>(static_cast<std::int64_t>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()));
    const float denominator = static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    leaf::Set_Animation_Frame_Integer_ML(object, static_cast<std::int32_t>(arg), numerator / denominator);
}

// ---- 0x1403a8080 -----------------------------------------------------------
// Original name unknown. Does nothing when bit 2 of +0x3a0 is set. A flag argument
// of 1 with the byte at +0x3b7 clear calls 0x1402d5320 (global, object at +0x1440,
// this, float at +0xbc, 0) when the object is set, then sets +0x3b7. A flag
// argument of 0 with +0x3b7 set calls 0x1402d5c00 (global, object, this, float at
// +0xc0) when the object is set, then clears +0x3b7.
void Set_Flag_3B7_Notify(Entity* self, std::uint8_t on) {
    if ((self->Byte_3A0 & 2) != 0) return;
    Sound1440* sound = self->Ptr_298->Ptr_1440;
    if (on == 1) {
        if (self->Byte_3B7 != 0) return;
        if (sound != nullptr) {
            leaf::Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<void,0x0>(), sound, self,
                               sound->Float_BC, std::uint8_t{0});
        }
        self->Byte_3B7 = 1;
        return;
    }
    if (on == 0 && self->Byte_3B7 == 1) {
        if (sound != nullptr) {
            leaf::Stop_Owner_Key_Sounds_TX(audio::Primary_Sound_Manager_Field<void,0x0>(), sound, self,
                               sound->Float_C0);
        }
        self->Byte_3B7 = 0;
    }
}

}  // namespace
// Typed native entry for standalone callers. Keep the registered byte-returning
// implementation and its range/owner policy as the single source of behavior.
bool Weapon_Autotarget_Allowed(void* weapon) {
    return Flag_Or_One_By_Float_Threshold(static_cast<FlagOwner*>(weapon)) != 0;
}

void Clear_Object_References_Entry(void* self,void* object){Clear_Object_References(static_cast<Entity*>(self),object);}
void Scale_Fraction_And_Reset_Target_Entry(void* self) {
    Scale_Fraction_And_Reset_Target(static_cast<FractionOwner*>(self));
}
}  // namespace leaf_fa

REIMPL_REPLACE(0x140385590, leaf_fa::Scale_Fraction_And_Reset_Target);
REIMPL_REPLACE(0x140385620, leaf_fa::Flag_Or_One_By_Float_Threshold);
REIMPL_REPLACE(0x140385730, leaf_fa::Vector_From_Field_Or_Zero);
REIMPL_REPLACE(0x14038de00, leaf_fa::Apply_Effect_1B_Settings);
REIMPL_REPLACE(0x14038f840, leaf_fa::Apply_Zero_To_Each_Listed_Object);
REIMPL_REPLACE(0x1403920c0, leaf_fa::Clear_Object_References);
REIMPL_REPLACE(0x1403924f0, leaf_fa::Release_Child_Then_Set_State_0);
REIMPL_REPLACE(0x140393980, leaf_fa::Release_Child_Then_Set_State_1);
REIMPL_REPLACE(0x1403952a0, leaf_fa::Get_Lookup_Value);
REIMPL_REPLACE(0x1403969b0, leaf_fa::Length_Of_Float_Pair);
REIMPL_REPLACE(0x140396fe0, leaf_fa::Linked_Count_Is_Zero_Or_Missing);
REIMPL_REPLACE(0x14039a100, leaf_fa::Has_Any_Of_Four_Ids);
REIMPL_REPLACE(0x14039fe00, leaf_fa::Forward_To_Sub_Object_A);
REIMPL_REPLACE(0x1403a00f0, leaf_fa::Forward_To_Sub_Object_B);
REIMPL_REPLACE(0x1403a0110, leaf_fa::Forward_To_Sub_Object_C);
REIMPL_REPLACE(0x1403a0500, leaf_fa::Report_Siphon_Ended);
REIMPL_REPLACE(0x1403a0b70, leaf_fa::Check_Narrow_Evasion);
REIMPL_REPLACE(0x1403a7af0, leaf_fa::Call_Fade_With_Inverse_Ratio);
REIMPL_REPLACE(0x1403a8080, leaf_fa::Set_Flag_3B7_Notify);
namespace leaf_fa { float Length_Of_Float_Pair_Entry(void* self, float* width, float* height) { return Length_Of_Float_Pair(self, width, height); } } // 0x1403969b0

namespace leaf_fa {
bool Linked_Count_Is_Zero_Or_Missing_Entry(void* self) {
    return Linked_Count_Is_Zero_Or_Missing(static_cast<Entity*>(self));
}
}
