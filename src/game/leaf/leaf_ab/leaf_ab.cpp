#include "game/modes/land_collisions.hpp"
#include "game/lua/script/movement_status.hpp"
#include "game/modes/perception_grid_lists.hpp"
#include "game/lua/script/blocking_status.hpp"
#include "game/gameobject/team_types.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/datapack/dp_c/tactical_build_objects_data_pack.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/ability/perceptual_evaluator.hpp"
#include "game/audio/sfx_event_reference.hpp"
#include "game/datapack/dp_g/proximity_mine_data_pack.hpp"
// Leaf group ab: small original routines called from many places. Each struct
// below declares only the fields the disassembly touches, at the offsets the
// original uses. Original names are unknown unless noted. Routines that could
// not be reproduced exactly are listed in the group report, not written here.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include "core/hook.hpp"
#include "game/ai/perceptual_wrappers.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/leaf/leaf_ab/leaf_api_ab.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jh/leaf_api_jh.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
#include "game/leaf/leaf_cj/leaf_api_cj.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_aae/leaf_api_aae.hpp"

namespace {

// Bit pattern 0x5d5e0b6b is the float (about 1.0e18) that the original loads
// from .rdata at 0x140800804 and that also appears as an integer sentinel in
// several constructors.
constexpr std::uint32_t kSentinelBits = 0x5d5e0b6b;

float Bits_To_Float(std::uint32_t bits) {
    float value;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

// ---- 0x1403f8b10 ------------------------------------------------------------
// Original name unknown. `rcx` is unused. The object's +0xb8 pointer leads to a
// record; returns its int at +0x178 when the int at +0x148 is positive, else 0.
struct SubB8 {
    std::uint8_t Pad0[0x148];
    std::int32_t Count_148;
    std::uint8_t Pad14c[0x178 - 0x14c];
    std::int32_t Value_178;
    std::uint8_t Pad17c[0x200 - 0x17c];
    std::int32_t Value_200;
};
static_assert(offsetof(SubB8, Count_148) == 0x148);
static_assert(offsetof(SubB8, Value_178) == 0x178);
static_assert(offsetof(SubB8, Value_200) == 0x200);

struct HasSubB8 {
    std::uint8_t Pad0[0xb8];
    SubB8* Sub_b8;
};
static_assert(offsetof(HasSubB8, Sub_b8) == 0xb8);

std::int32_t Sub_B8_Value_178_If_Count_148_Positive(void* /*rcx: unused*/, void* object) {
    SubB8* sub = static_cast<HasSubB8*>(object)->Sub_b8;
    if (0 < sub->Count_148) {
        return sub->Value_178;
    }
    return 0;
}
REIMPL_REPLACE(0x1403f8b10, Sub_B8_Value_178_If_Count_148_Positive);

// ---- 0x1403f94c0 ------------------------------------------------------------
// Original name unknown. Returns the int at +0x200 of the record at +0xb8 of the
// object at self->+0x28, or -1 when that record pointer is null (the +0x28
// object itself is not null-checked).
struct Holder28B8 {
    std::uint8_t Pad0[0x28];
    HasSubB8* Obj_28;
};
static_assert(offsetof(Holder28B8, Obj_28) == 0x28);

std::int32_t Obj28_Sub_B8_Value_200_Or_Minus1(void* self) {
    SubB8* sub = static_cast<Holder28B8*>(self)->Obj_28->Sub_b8;
    if (sub == nullptr) {
        return -1;
    }
    return sub->Value_200;
}
REIMPL_REPLACE(0x1403f94c0, Obj28_Sub_B8_Value_200_Or_Minus1);

// ---- 0x1404061f0 ------------------------------------------------------------
// Original name unknown. Stores `value` (one byte) at +0x44 of the record at
// +0x110 of the object at self->+0x28. Does nothing when that record is null.
struct Ext110Byte {
    std::uint8_t Pad0[0x44];
    std::uint8_t Byte_44;
};
static_assert(offsetof(Ext110Byte, Byte_44) == 0x44);

struct Data28Ext110 {
    std::uint8_t Pad0[0x110];
    Ext110Byte* Ext_110;
};
static_assert(offsetof(Data28Ext110, Ext_110) == 0x110);

struct Holder28Ext110 {
    std::uint8_t Pad0[0x28];
    Data28Ext110* Data_28;
};
static_assert(offsetof(Holder28Ext110, Data_28) == 0x28);

void Data28_Ext110_Set_Byte_44(void* self, std::uint8_t value) {
    Ext110Byte* ext = static_cast<Holder28Ext110*>(self)->Data_28->Ext_110;
    if (ext != nullptr) {
        ext->Byte_44 = value;
    }
}
REIMPL_REPLACE(0x1404061f0, Data28_Ext110_Set_Byte_44);

// ---- 0x140561270 (leaf::) ---------------------------------------------------
// Constructor of TacticalBuildObjectsDataPackClass (RTTI name from the vtable).
// Stores the vtable, sets +8, +0x10, +0x18 to 0, +0x20 to -1, zeroes +0x24
// (8 bytes) and +0x2c, returns `self`.
struct TacticalBuildObjectsDataPack {
    void* Vtable_00;
    std::uint64_t Zero_08;
    std::uint64_t Zero_10;
    std::uint64_t Zero_18;
    std::int32_t Minus1_20;
    std::uint8_t Zero_24[8];
    std::uint8_t Zero_2c;
};
static_assert(offsetof(TacticalBuildObjectsDataPack, Zero_08) == 0x08);
static_assert(offsetof(TacticalBuildObjectsDataPack, Minus1_20) == 0x20);
static_assert(offsetof(TacticalBuildObjectsDataPack, Zero_24) == 0x24);
static_assert(offsetof(TacticalBuildObjectsDataPack, Zero_2c) == 0x2c);

}  // namespace

namespace leaf {

void* Construct_TacticalBuildObjectsDataPack(void* self) {
    return gameobject::Construct_Tactical_Build_Data(self);
}

// ---- 0x140564230 (leaf::) ---------------------------------------------------
// Constructor of ProximityMineDataPackClass. Stores the vtable, zeroes +8,
// calls the sub-object constructor 0x1404c3ee0 with this+0x10 (its result is
// not used), zeroes the int at +0x20, returns `self`.
struct ProximityMineDataPack {
    void* Vtable_00;
    std::uint64_t Zero_08;
    std::uint8_t Sub_10[0x10];
    std::int32_t Zero_20;
};
static_assert(offsetof(ProximityMineDataPack, Zero_08) == 0x08);
static_assert(offsetof(ProximityMineDataPack, Sub_10) == 0x10);
static_assert(offsetof(ProximityMineDataPack, Zero_20) == 0x20);

void* Construct_ProximityMineDataPack(void* self) {
    return new (self) ProximityMineDataPackClass();
}

}  // namespace leaf

REIMPL_REPLACE(0x140561270, leaf::Construct_TacticalBuildObjectsDataPack);
REIMPL_REPLACE(0x140564230, leaf::Construct_ProximityMineDataPack);

namespace {

// ---- 0x1405c4720 ------------------------------------------------------------
// Original name unknown. Initializes a record: three pointer fields to 0, the
// sub-object at +0x18 through 0x14054e620 (called with rcx only; the callee
// reads no other argument), then +0x60 (8 bytes), +0x68 (4 bytes) and +0x6c
// (2 bytes) to 0. Returns `self`.
struct InitRecord18 {
    std::uint64_t Zero_00;
    std::uint64_t Zero_08;
    std::uint64_t Zero_10;
    std::uint8_t Sub_18[0x48];
    std::uint64_t Zero_60;
    std::uint32_t Zero_68;
    std::uint16_t Zero_6c;
};
static_assert(offsetof(InitRecord18, Sub_18) == 0x18);
static_assert(offsetof(InitRecord18, Zero_60) == 0x60);
static_assert(offsetof(InitRecord18, Zero_68) == 0x68);
static_assert(offsetof(InitRecord18, Zero_6c) == 0x6c);

void* Init_Record_Sub_18(void* self) {
    auto* record = static_cast<InitRecord18*>(self);
    record->Zero_00 = 0;
    record->Zero_08 = 0;
    record->Zero_10 = 0;
    static_cast<void*>(leaf::Init_Default_Record(static_cast<void*>(record->Sub_18)));
    record->Zero_60 = 0;
    record->Zero_68 = 0;
    record->Zero_6c = 0;
    return self;
}
REIMPL_REPLACE(0x1405c4720, Init_Record_Sub_18);

// ---- 0x1405c5f70 ------------------------------------------------------------
// Original name unknown: constructor of a CollisionClass object that also holds
// a SignalListenerClass base (primary vtable 0x1408a6088, second vtable
// 0x1408a6118 at +0x10). The +0x10 subobject is constructed by 0x1405f6520 and
// then overwritten by the second vtable pointer. Stores `value` at +0x38; the
// ints at +0x64 and +0x6c are copies of the global int at 0x140b0a320.
struct CollisionListenerObject {
    void* Vtable_00;
    std::uint64_t Zero_08;
    void* Vtable_10;
    std::uint8_t Base_18[0x20];
    std::int32_t Value_38;
    std::uint64_t Zero_40;
    std::uint64_t Zero_48;
    std::uint64_t Zero_50;
    std::uint64_t Zero_58;
    std::uint32_t Zero_60;
    std::int32_t Global_64;
    std::uint32_t Zero_68;
    std::int32_t Global_6c;
    std::uint32_t Zero_70;
};
static_assert(offsetof(CollisionListenerObject, Vtable_10) == 0x10);
static_assert(offsetof(CollisionListenerObject, Value_38) == 0x38);
static_assert(offsetof(CollisionListenerObject, Zero_40) == 0x40);
static_assert(offsetof(CollisionListenerObject, Zero_60) == 0x60);
static_assert(offsetof(CollisionListenerObject, Global_64) == 0x64);
static_assert(offsetof(CollisionListenerObject, Zero_68) == 0x68);
static_assert(offsetof(CollisionListenerObject, Global_6c) == 0x6c);
static_assert(offsetof(CollisionListenerObject, Zero_70) == 0x70);

void* Construct_Collision_Listener_Object(void* self, std::int32_t value) {
    auto* object = static_cast<CollisionListenerObject*>(self);
    object->Zero_08 = 0;
    static_cast<void*>(leaf::Construct_AIDiagnostics_Object21(static_cast<void*>(&object->Vtable_10)));
    engine::modes::Install_Collision_Tables(self,engine::modes::Collision_Kind::Base);
    const std::int32_t global = *engine::simulation::Synchronizer_Field<std::int32_t,0x0>();
    object->Zero_60 = 0;
    object->Global_64 = global;
    object->Zero_68 = 0;
    object->Global_6c = global;
    object->Zero_70 = 0;
    object->Zero_40 = 0;
    object->Zero_48 = 0;
    object->Zero_50 = 0;
    object->Zero_58 = 0;
    object->Value_38 = value;
    return self;
}
REIMPL_REPLACE(0x1405c5f70, Construct_Collision_Listener_Object);

// ---- 0x1405c6240 ------------------------------------------------------------
// Original name unknown. If `item` is not null: appends it to the pointer vector
// at self+0x40 (the vector insert helper 0x140045580 when the vector is full),
// then connects it through 0x140220e90 with the singleton from 0x140058570,
// the item's +0x38 field, `self` and int 0.
struct PtrVector {
    void** Begin_00;
    void** End_08;
    void** Cap_10;
};
static_assert(sizeof(PtrVector) == 0x18);

struct ItemVectorOwner {
    std::uint8_t Pad0[0x40];
    PtrVector Items_40;
};
static_assert(offsetof(ItemVectorOwner, Items_40) == 0x40);

void Signal_Add_Item_And_Connect(void* self, void* item) {
    if (item == nullptr) {
        return;
    }
    PtrVector* items = &static_cast<ItemVectorOwner*>(self)->Items_40;
    void** end = items->End_08;
    if (end == items->Cap_10) {
        // The insert helper takes the element by pointer (the original stores
        // the item in a stack slot and passes its address in r8).
        void* local = item;
        leaf::Insert_Qword_Vector_TB(static_cast<void*>(items), static_cast<void*>(end),
                           reinterpret_cast<const std::uint64_t*>(&local));
    } else {
        *end = item;
        items->End_08 = end + 1;
    }
    const std::uintptr_t source = reinterpret_cast<std::uintptr_t>(statics::Signal_Generator());
    leaf::Attach_Signal_If_Present_QP(reinterpret_cast<void*>(source), reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(item) + 0x38),
                       self, std::int32_t{0});
}
REIMPL_REPLACE(0x1405c6240, Signal_Add_Item_And_Connect);

// ---- 0x1405d7a50 ------------------------------------------------------------
// Original name unknown. Clears a vector of pointers to 0x30-byte elements:
// each non-null element is released through 0x1406b0d90 (tidies the element's
// own vector) and freed with size 0x30 through operator delete 0x140769c94; then
// the vector end is reset to its begin, +0x18 is set to -1 and the flag at +0x24
// to 1.
struct Elem30;

struct ElemVector {
    Elem30** Begin_00;
    Elem30** End_08;
    std::uint8_t Pad10[8];
    std::int64_t Int_18;
    std::uint8_t Pad20[4];
    std::uint8_t Byte_24;
};
static_assert(offsetof(ElemVector, End_08) == 0x08);
static_assert(offsetof(ElemVector, Int_18) == 0x18);
static_assert(offsetof(ElemVector, Byte_24) == 0x24);

struct Elem30 {
    void* Items_Begin;
    void* Items_End;
    void* Items_Cap;
    std::uint8_t Pad18[0x18];
};
static_assert(sizeof(Elem30) == 0x30);

std::ptrdiff_t Elem_Count(const ElemVector* vec) {
    return (vec->End_08 - vec->Begin_00);
}

void Delete_Elements_And_Clear_0x30(void* self) {
    auto* vec = static_cast<ElemVector*>(self);
    std::ptrdiff_t index = 0;
    if (Elem_Count(vec) != 0) {
        do {
            Elem30* element = vec->Begin_00[index];
            if (element != nullptr) {
                leaf::Clear_Then_Tidy_Byte_Vector_Entry(static_cast<void*>(element));
                reimpl::call<void>(0x140769c94, static_cast<void*>(element), std::uintptr_t{0x30});
            }
            ++index;
        } while (index < Elem_Count(vec));
    }
    vec->End_08 = vec->Begin_00;
    vec->Int_18 = -1;
    vec->Byte_24 = 1;
}
REIMPL_REPLACE(0x1405d7a50, Delete_Elements_And_Clear_0x30);

// ---- 0x140631cc0 ------------------------------------------------------------
// Original name unknown. Returns 0 for a null `key`. Otherwise resolves `key`
// into a 16-byte scratch record with 0x140398440 and returns
// 0x140631a00(object, the record pointer it returns).
std::uint64_t Lookup_Value_For_Key(void* object, std::uintptr_t key) {
    if (key == 0) {
        return 0;
    }
    std::uint32_t scratch[4];
    void* record = gameobject::Get_Position_With_Type_Offset(reinterpret_cast<GameObjectClass*>(key), reinterpret_cast<float*>(scratch));
    return static_cast<std::uint64_t>(leaf::Target_In_Weapon_Angles_CJ(object, static_cast<const float*>(record)));
}
REIMPL_REPLACE(0x140631cc0, Lookup_Value_For_Key);

// ---- 0x140673ac0 ------------------------------------------------------------
// Original name unknown. Initializes a record with zeroes, -1 at +0x20, the
// limit 0x3fffff at +0x24, +0x28 and +0x2c, a byte flag 1 at +0x38, a word 1 at
// +0x44. Returns `self`.
struct LimitRecord {
    std::uint64_t Zero_00;
    std::uint64_t Zero_08;
    std::uint64_t Zero_10;
    std::uint64_t Zero_18;
    std::int32_t Minus1_20;
    std::uint32_t Limit_24;
    std::uint32_t Limit_28;
    std::uint32_t Limit_2c;
    std::uint32_t Zero_30;
    std::uint32_t Zero_34;
    std::uint8_t Flag_38;
    std::uint8_t Pad39[3];
    std::uint8_t Zero_3c[8];
    std::uint16_t Word_44;
    std::uint8_t Pad46[2];
    std::uint32_t Zero_48;
};
static_assert(offsetof(LimitRecord, Minus1_20) == 0x20);
static_assert(offsetof(LimitRecord, Limit_24) == 0x24);
static_assert(offsetof(LimitRecord, Limit_2c) == 0x2c);
static_assert(offsetof(LimitRecord, Zero_34) == 0x34);
static_assert(offsetof(LimitRecord, Flag_38) == 0x38);
static_assert(offsetof(LimitRecord, Zero_3c) == 0x3c);
static_assert(offsetof(LimitRecord, Word_44) == 0x44);
static_assert(offsetof(LimitRecord, Zero_48) == 0x48);

void* Init_Record_Limits_3fffff(void* self) {
    auto* record = static_cast<LimitRecord*>(self);
    record->Zero_00 = 0;
    record->Zero_08 = 0;
    record->Zero_10 = 0;
    record->Zero_18 = 0;
    record->Minus1_20 = -1;
    record->Limit_24 = 0x3fffff;
    record->Limit_28 = 0x3fffff;
    record->Limit_2c = 0x3fffff;
    record->Zero_30 = 0;
    record->Zero_34 = 0;
    record->Flag_38 = 1;
    std::memset(record->Zero_3c, 0, sizeof(record->Zero_3c));
    record->Word_44 = 1;
    record->Zero_48 = 0;
    return self;
}
REIMPL_REPLACE(0x140673ac0, Init_Record_Limits_3fffff);

// ---- 0x14067c9f0 ------------------------------------------------------------
// Original name unknown. With a null `source` returns false and writes nothing.
// Otherwise stores the source pointer at +0x18, copies three ints from the
// source (+0x78, +0x7c, +0x80) to +0, +4, +8, clears the byte at +0x44 and
// returns true.
struct CopyOutRecord {
    std::int32_t X_00;
    std::int32_t Y_04;
    std::int32_t Z_08;
    std::uint8_t Pad0c[0x0c];
    void* Source_18;
    std::uint8_t Pad20[0x24];
    std::uint8_t Flag_44;
};
static_assert(offsetof(CopyOutRecord, Source_18) == 0x18);
static_assert(offsetof(CopyOutRecord, Flag_44) == 0x44);

struct CopySourceRecord {
    std::uint8_t Pad0[0x78];
    std::int32_t A_78;
    std::int32_t B_7c;
    std::int32_t C_80;
};
static_assert(offsetof(CopySourceRecord, C_80) == 0x80);

bool Copy_Triple_From_Source(void* out, void* source) {
    if (source == nullptr) {
        return false;
    }
    auto* record = static_cast<CopyOutRecord*>(out);
    auto* src = static_cast<CopySourceRecord*>(source);
    record->Source_18 = source;
    record->X_00 = src->A_78;
    record->Y_04 = src->B_7c;
    record->Z_08 = src->C_80;
    record->Flag_44 = 0;
    return true;
}
REIMPL_REPLACE(0x14067c9f0, Copy_Triple_From_Source);

// ---- 0x140693730 ------------------------------------------------------------
// Original name unknown. Stores `value` clamped to [0, 1.0e18] at +0x50. The
// upper bound is the float with bit pattern 0x5d5e0b6b (read from .rdata at
// 0x140800804). The comparisons mirror maxss/minss operand order, so a NaN input
// is stored unchanged.
struct ClampedFloatRecord {
    std::uint8_t Pad0[0x50];
    float Value_50;
};
static_assert(offsetof(ClampedFloatRecord, Value_50) == 0x50);

void Clamp_Store_Value_50(void* self, float value) {
    const float upper = Bits_To_Float(kSentinelBits);
    const float low_clamped = (0.0f > value) ? 0.0f : value;
    const float clamped = (upper < low_clamped) ? upper : low_clamped;
    static_cast<ClampedFloatRecord*>(self)->Value_50 = clamped;
}
REIMPL_REPLACE(0x140693730, Clamp_Store_Value_50);

// ---- 0x14069fbb0 ------------------------------------------------------------
// Original name unknown: factory for ReinforceBlockStatus. Allocates 0x68 bytes
// through operator new 0x140769c58, runs the BlockingStatus base constructor
// 0x1407d8d80, sets both vtables (0x1408b9990 at +0, 0x1408b9a40 at +0x30), the
// int at +0x20 to `value`, and the sentinels. When the allocation fails the
// original stores `value` through the null result pointer (rax + 0x20 with
// rax = 0), i.e. to address 0x20; that is reproduced below.
struct ReinforceBlockStatus {
    void* Vtable_00;
    std::uint8_t Pad08[0x18];
    std::int32_t Int_20;
    std::uint8_t Pad24[0x0c];
    void* Vtable_30;
    std::uint64_t Zero_38;
    std::uint32_t Zero_40;
    std::uint16_t Word_44;
    std::uint8_t Pad46[2];
    std::uint64_t Zero_48;
    std::uint64_t Zero_50;
    std::uint32_t Sentinel_58;
    std::uint32_t Sentinel_5c;
    std::uint32_t Sentinel_60;
    std::uint8_t Pad64[4];
};
static_assert(offsetof(ReinforceBlockStatus, Int_20) == 0x20);
static_assert(offsetof(ReinforceBlockStatus, Vtable_30) == 0x30);
static_assert(offsetof(ReinforceBlockStatus, Zero_40) == 0x40);
static_assert(offsetof(ReinforceBlockStatus, Word_44) == 0x44);
static_assert(offsetof(ReinforceBlockStatus, Zero_48) == 0x48);
static_assert(offsetof(ReinforceBlockStatus, Sentinel_58) == 0x58);
static_assert(sizeof(ReinforceBlockStatus) == 0x68);

void* Factory_ReinforceBlockStatus(std::int32_t value) {
    auto* object = static_cast<ReinforceBlockStatus*>(
        reimpl::call<void*>(0x140769c58, std::uintptr_t{0x68}));
    if (object != nullptr) {
        static_cast<void*>(leaf::Construct_Blocking_Status(static_cast<void*>(object)));
        object->Word_44 = 1;
        object->Zero_40 = 0;
        object->Vtable_00 = reimpl::at<void>(0x1408b9990);
        object->Vtable_30 = reimpl::at<void>(0x1408b9a40);
        object->Zero_38 = 0;
        object->Zero_48 = 0;
        object->Zero_50 = 0;
        object->Sentinel_58 = kSentinelBits;
        object->Sentinel_5c = kSentinelBits;
        object->Sentinel_60 = kSentinelBits;
        object->Int_20 = value;
        return object;
    }
    // Allocation failed: the original executes `mov [rax+0x20], edi` with rax = 0.
    *reinterpret_cast<volatile std::int32_t*>(std::uintptr_t{0x20}) = value;
    return nullptr;
}
REIMPL_REPLACE(0x14069fbb0, Factory_ReinforceBlockStatus);

// ---- 0x1406d7e50 ------------------------------------------------------------
// Constructor of GameObjectPerceptualEvaluatorClass (primary vtable 0x1408c1228,
// further vtables 0x1408c1288 at +0x18 and 0x1408c12a0 at +0x88). Runs the
// PerceptualEvaluatorClass base constructor 0x14064c900 first, then stores
// `owner` at +0xa0 and clears +0x90 and +0x98. Returns `self`.
struct PerceptualEvaluatorObject {
    void* Vtable_00;
    std::uint8_t Pad08[0x10];
    void* Vtable_18;
    std::uint8_t Pad20[0x68];
    void* Vtable_88;
    void* Zero_90;
    void* Child_98;
    void* Owner_a0;
};
static_assert(offsetof(PerceptualEvaluatorObject, Vtable_18) == 0x18);
static_assert(offsetof(PerceptualEvaluatorObject, Vtable_88) == 0x88);
static_assert(offsetof(PerceptualEvaluatorObject, Zero_90) == 0x90);
static_assert(offsetof(PerceptualEvaluatorObject, Child_98) == 0x98);
static_assert(offsetof(PerceptualEvaluatorObject, Owner_a0) == 0xa0);

void* Construct_GameObjectPerceptualEvaluator(void* self, void* owner) {
    game::Construct_Perceptual_Evaluator(self);
    auto* object = static_cast<PerceptualEvaluatorObject*>(self);
    engine::ai::Install_Game_Object_Evaluator_Tables(self);
    object->Owner_a0 = owner;
    object->Zero_90 = nullptr;
    object->Child_98 = nullptr;
    return self;
}
REIMPL_REPLACE(0x1406d7e50, Construct_GameObjectPerceptualEvaluator);

// ---- 0x1406d7eb0 ------------------------------------------------------------
// Destructor (complete object) of GameObjectPerceptualEvaluatorClass. Restores
// the vtables. If the child at +0x98 is set, removes this object's listener
// entry from the global singleton (0x140058570) through 0x140220eb0, calls
// 0x14064ed10 with the global uint at 0x140a43c74, and clears +0x98. Then sets
// the SignalListenerClass vtable at +0x88, destroys that listener through
// 0x14020a820, and tail-calls the base destructor 0x14064c9a0.
void Destroy_GameObjectPerceptualEvaluator(void* self) {
    engine::ai::Destroy_Game_Object_Evaluator_Contents(self);
}
REIMPL_REPLACE(0x1406d7eb0, Destroy_GameObjectPerceptualEvaluator);

// ---- 0x1406e6830 ------------------------------------------------------------
// Factory for TacticalBuildBlockStatus: allocates 0x48 bytes through 0x140769c58,
// runs the BlockingStatus constructor 0x1407d8d80, sets vtables 0x1408c1d58 (+0)
// and 0x1408c1e08 (+0x30), zeroes +0x38 and +0x40, and stores `value` at +0x20.
// On allocation failure it stores `value` to address 0x20, as the original does.
struct TacticalBuildBlockStatus {
    void* Vtable_00;
    std::uint8_t Pad08[0x18];
    std::int32_t Int_20;
    std::uint8_t Pad24[0x0c];
    void* Vtable_30;
    std::uint64_t Zero_38;
    std::uint64_t Zero_40;
};
static_assert(offsetof(TacticalBuildBlockStatus, Int_20) == 0x20);
static_assert(offsetof(TacticalBuildBlockStatus, Vtable_30) == 0x30);
static_assert(sizeof(TacticalBuildBlockStatus) == 0x48);

void* Factory_TacticalBuildBlockStatus(std::int32_t value) {
    return engine::lua::New_Tactical_Build_Status(value);
}
REIMPL_REPLACE(0x1406e6830, Factory_TacticalBuildBlockStatus);

// ---- 0x140738870 -----------------------------------------------------------
// Constructor of SpaceMovementBlockStatus: runs the BlockingStatus constructor
// 0x1407d8d80, sets vtables 0x1408cee80 (+0) and 0x1408cef30 (+0x30), then
// initializes the fields below and returns `self`.
struct SpaceMovementBlockStatus {
    void* Vtable_00;
    std::uint8_t Pad08[0x28];
    void* Vtable_30;
    std::uint64_t Zero_38;
    std::uint16_t Word_40;
    std::uint8_t Byte_42;
    std::uint8_t Pad43[5];
    std::uint64_t Zero_48;
    std::uint64_t Zero_50;
    std::uint64_t Zero_58;
    std::uint64_t Value_60;
    std::uint32_t Value_68;
    std::uint8_t Pad6c[4];
    std::uint64_t Zero_70;
    std::uint64_t Zero_78;
};
static_assert(offsetof(SpaceMovementBlockStatus, Vtable_30) == 0x30);
static_assert(offsetof(SpaceMovementBlockStatus, Word_40) == 0x40);
static_assert(offsetof(SpaceMovementBlockStatus, Byte_42) == 0x42);
static_assert(offsetof(SpaceMovementBlockStatus, Zero_48) == 0x48);
static_assert(offsetof(SpaceMovementBlockStatus, Value_60) == 0x60);
static_assert(offsetof(SpaceMovementBlockStatus, Value_68) == 0x68);
static_assert(offsetof(SpaceMovementBlockStatus, Zero_70) == 0x70);
static_assert(sizeof(SpaceMovementBlockStatus) == 0x80);

void* Construct_SpaceMovementBlockStatus(void* self) {
    static_cast<void*>(leaf::Construct_Blocking_Status(self));
    auto* object = static_cast<SpaceMovementBlockStatus*>(self);
    object->Zero_38 = 0;
    engine::lua::Install_Space_Movement_Status_Tables(self);
    object->Word_40 = 0;
    object->Byte_42 = 0;
    object->Zero_48 = 0;
    object->Zero_50 = 0;
    object->Zero_58 = 0;
    object->Value_60 = kSentinelBits;
    object->Value_68 = 0x3f;
    object->Zero_70 = 0;
    object->Zero_78 = 0;
    return self;
}
REIMPL_REPLACE(0x140738870, Construct_SpaceMovementBlockStatus);

// ---- 0x140739480 ------------------------------------------------------------
// Original name unknown. Returns the byte flag at +0x40. When the record at
// +0x58 exists, its child (at +0x20) is set with byte +0x4d == 1, and the float
// at +0x28 is <= 0: sets the flag to 1 if +0x42 is 0 (and returns it), otherwise
// calls 0x140738b90 (self, +0x50, 0, child's +0x48) and returns the flag.
struct FlagChildRecord {
    std::uint8_t Pad0[0x20];
    void* Child_20;
    float Value_28;
};
static_assert(offsetof(FlagChildRecord, Child_20) == 0x20);
static_assert(offsetof(FlagChildRecord, Value_28) == 0x28);

struct FlagChildOwner {
    std::uint8_t Pad0[0x40];
    std::uint8_t Flag_40;
    std::uint8_t Pad41;
    std::uint8_t Byte_42;
    std::uint8_t Pad43[7];
    std::uintptr_t Arg_50;
    FlagChildRecord* Record_58;
};
static_assert(offsetof(FlagChildOwner, Flag_40) == 0x40);
static_assert(offsetof(FlagChildOwner, Byte_42) == 0x42);
static_assert(offsetof(FlagChildOwner, Arg_50) == 0x50);
static_assert(offsetof(FlagChildOwner, Record_58) == 0x58);

struct FlagChildTarget {
    std::uint8_t Pad0[0x48];
    std::uint32_t Count_48;
    std::uint8_t Pad4c;
    std::uint8_t Byte_4d;
};
static_assert(offsetof(FlagChildTarget, Count_48) == 0x48);
static_assert(offsetof(FlagChildTarget, Byte_4d) == 0x4d);

std::uint32_t Flag_Check_Child_Record(void* self) {
    auto* owner = static_cast<FlagChildOwner*>(self);
    FlagChildRecord* record = owner->Record_58;
    if (record == nullptr) {
        return owner->Flag_40;
    }
    FlagChildTarget* child = static_cast<FlagChildTarget*>(record->Child_20);
    if (child != nullptr && child->Byte_4d == 1 && 0.0f >= record->Value_28) {
        if (owner->Byte_42 == 0) {
            owner->Flag_40 = 1;
            return owner->Flag_40;
        }
        leaf::Move_Selected_Behaviors_AAE(self, reinterpret_cast<void*>(owner->Arg_50), std::uint8_t{0}, child->Count_48);
    }
    return owner->Flag_40;
}
REIMPL_REPLACE(0x140739480, Flag_Check_Child_Record);

// ---- 0x14073ba00 ------------------------------------------------------------
// Original name unknown. If `item` is not null and the object's +0x40 pointer is
// set: connects the item through 0x140220e90 (singleton from 0x140058570, the
// item's +0x38, this+0x30, int 0x22) and then calls 0x14020a9b0 with the +0x40
// object, the item's +0x18 and byte 1.
struct ConnectHolder {
    std::uint8_t Pad0[0x30];
    std::uint8_t Sub_30[0x10];
    void* Obj_40;
};
static_assert(offsetof(ConnectHolder, Sub_30) == 0x30);
static_assert(offsetof(ConnectHolder, Obj_40) == 0x40);

void Connect_Item_To_Holder_40(void* self, void* item) {
    if (item == nullptr) {
        return;
    }
    auto* holder = static_cast<ConnectHolder*>(self);
    if (holder->Obj_40 == nullptr) {
        return;
    }
    const std::uintptr_t source = reinterpret_cast<std::uintptr_t>(statics::Signal_Generator());
    leaf::Attach_Signal_If_Present_QP(reinterpret_cast<void*>(source), reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(item) + 0x38),
                       static_cast<void*>(holder->Sub_30), std::int32_t{0x22});
    leaf::Attach_Intrusive_Membership_BP(holder->Obj_40, static_cast<std::uint8_t*>(item) + 0x18,
                       std::uint8_t{1});
}
REIMPL_REPLACE(0x14073ba00, Connect_Item_To_Holder_40);

// ---- 0x14073ba70 ------------------------------------------------------------
// Original name unknown. Runs 0x1407d9080 with (self, keep) first, then creates a
// 0x48-byte list object (vtable 0x14085b970, MultiLinkedListClass<GameObjectClass>)
// that has an empty sentinel node at +8 and stores it at self+0x40. Stores 0 at
// self+0x40 when the allocation fails.
struct ListHolder40 {
    std::uint8_t Pad0[0x40];
    void* List_40;
};
static_assert(offsetof(ListHolder40, List_40) == 0x40);

struct GameObjectListObject {
    void* Vtable_00;
    void* Sentinel_Next_08;
    void* Sentinel_Prev_10;
    std::uint64_t Zero_18;
    std::uint64_t Zero_20;
    std::uint64_t Zero_28;
    std::uint32_t Zero_30;
    std::int32_t One_34;
    std::uint32_t Sentinel_38;
    std::uint64_t Zero_40;
};
static_assert(offsetof(GameObjectListObject, Sentinel_Next_08) == 0x08);
static_assert(offsetof(GameObjectListObject, Zero_18) == 0x18);
static_assert(offsetof(GameObjectListObject, Zero_30) == 0x30);
static_assert(offsetof(GameObjectListObject, One_34) == 0x34);
static_assert(offsetof(GameObjectListObject, Sentinel_38) == 0x38);
static_assert(offsetof(GameObjectListObject, Zero_40) == 0x40);
static_assert(sizeof(GameObjectListObject) == 0x48);

void Attach_New_GameObject_List(void* self, void* keep) {
    leaf::Set_Ref_Field_28(self, keep);
    static_cast<ListHolder40*>(self)->List_40=engine::modes::New_Perception_List(engine::modes::Perception_List_Kind::Objects);
}
REIMPL_REPLACE(0x14073ba70, Attach_New_GameObject_List);

// ---- 0x14073baf0 ------------------------------------------------------------
// Constructor of LandMovementBlockStatus: runs the BlockingStatus constructor
// 0x1407d8d80, sets vtables 0x1408cf030 (+0) and 0x1408cf0e8 (+0x30), clears the
// fields below and returns `self`.
struct LandMovementBlockStatus {
    void* Vtable_00;
    std::uint8_t Pad08[0x28];
    void* Vtable_30;
    std::uint64_t Zero_38;
    std::uint8_t Zero_40;
    std::uint8_t Pad41[7];
    std::uint64_t Zero_48;
    std::uint32_t Sentinel_50;
    std::uint16_t Zero_54;
    std::uint8_t Zero_56;
    std::uint8_t Pad57;
    std::uint64_t Zero_58;
    std::uint64_t Zero_60;
    std::uint64_t Zero_68;
    std::uint32_t Zero_70;
    std::uint8_t Pad74[4];
    std::uint64_t Zero_78;
    std::uint64_t Zero_80;
    std::uint32_t Zero_88;
};
static_assert(offsetof(LandMovementBlockStatus, Vtable_30) == 0x30);
static_assert(offsetof(LandMovementBlockStatus, Zero_40) == 0x40);
static_assert(offsetof(LandMovementBlockStatus, Zero_48) == 0x48);
static_assert(offsetof(LandMovementBlockStatus, Sentinel_50) == 0x50);
static_assert(offsetof(LandMovementBlockStatus, Zero_54) == 0x54);
static_assert(offsetof(LandMovementBlockStatus, Zero_56) == 0x56);
static_assert(offsetof(LandMovementBlockStatus, Zero_58) == 0x58);
static_assert(offsetof(LandMovementBlockStatus, Zero_68) == 0x68);
static_assert(offsetof(LandMovementBlockStatus, Zero_70) == 0x70);
static_assert(offsetof(LandMovementBlockStatus, Zero_78) == 0x78);
static_assert(offsetof(LandMovementBlockStatus, Zero_88) == 0x88);

void* Construct_LandMovementBlockStatus(void* self) {
    static_cast<void*>(leaf::Construct_Blocking_Status(self));
    auto* object = static_cast<LandMovementBlockStatus*>(self);
    object->Zero_38 = 0;
    engine::lua::Install_Land_Movement_Status_Tables(self);
    object->Zero_40 = 0;
    object->Zero_48 = 0;
    object->Sentinel_50 = kSentinelBits;
    object->Zero_54 = 0;
    object->Zero_56 = 0;
    object->Zero_58 = 0;
    object->Zero_60 = 0;
    object->Zero_68 = 0;
    object->Zero_70 = 0;
    object->Zero_78 = 0;
    object->Zero_80 = 0;
    object->Zero_88 = 0;
    return self;
}
REIMPL_REPLACE(0x14073baf0, Construct_LandMovementBlockStatus);

}  // namespace

namespace leaf {

// Entry points for other groups (registered above).
void* Construct_Collision_Listener_Object(void* self, std::int32_t value) {  // 0x1405c5f70
    return ::Construct_Collision_Listener_Object(self, value);
}

void Signal_Add_Item_And_Connect(void* self, void* item) {  // 0x1405c6240
    ::Signal_Add_Item_And_Connect(self, item);
}

void* Construct_GameObjectPerceptualEvaluator(void* self, void* owner) {  // 0x1406d7e50
    return ::Construct_GameObjectPerceptualEvaluator(self, owner);
}

}  // namespace leaf

void leaf::Clamp_Store_Value_50(void* self, float value) { ::Clamp_Store_Value_50(self,value); }
namespace leaf { void Delete_Elements_And_Clear_0x30_Entry(void* self) { ::Delete_Elements_And_Clear_0x30(self); } }  // 0x1405d7a50
namespace leaf { void* Factory_ReinforceBlockStatus_Entry(std::int32_t value) { return ::Factory_ReinforceBlockStatus(value); } }  // 0x14069fbb0
namespace leaf { void* Factory_TacticalBuildBlockStatus_Entry(std::int32_t value) { return ::Factory_TacticalBuildBlockStatus(value); } }  // 0x1406e6830
namespace leaf { void* Construct_SpaceMovementBlockStatus_Entry(void* self) { return ::Construct_SpaceMovementBlockStatus(self); } }  // 0x140738870
namespace leaf { std::uint32_t Flag_Check_Child_Record_Entry(void* self) { return ::Flag_Check_Child_Record(self); } }  // 0x140739480
namespace leaf { void Connect_Item_To_Holder_40_Entry(void* self, void* item) { ::Connect_Item_To_Holder_40(self, item); } }  // 0x14073ba00
namespace leaf { void Attach_New_GameObject_List_Entry(void* self, void* keep) { ::Attach_New_GameObject_List(self, keep); } }  // 0x14073ba70
namespace leaf { void* Construct_LandMovementBlockStatus_Entry(void* self) { return ::Construct_LandMovementBlockStatus(self); } }  // 0x14073baf0
namespace leaf { void Destroy_GameObjectPerceptualEvaluator_LN_Entry(void* self) { ::Destroy_GameObjectPerceptualEvaluator(self); } }  // 0x1406d7eb0

void gameobject::Set_Team_Flag_44(void* team,std::uint8_t value){::Data28_Ext110_Set_Byte_44(team,value);}
