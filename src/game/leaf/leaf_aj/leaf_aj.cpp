#include "game/lua/script/blocking_status.hpp"
#include "game/lua/script/weighted_type_list.hpp"
#include "game/leaf/leaf_aj/index_record.hpp"
#include "game/ability/perceptual_evaluator.hpp"
// Leaf group aj: small original routines called from many places. Each struct
// below declares only the fields the disassembly touches, at the offsets the
// original uses. Original names are unknown unless noted. Routines that could
// not be reproduced exactly are listed in the group report, not written here.
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/ai/target_location_reference.hpp"
#include "game/ai/perceptual_wrappers.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_cd/leaf_api_cd.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"

namespace {

// ---- 0x14066fcb0 ------------------------------------------------------------
// Original name unknown. Returns the address of the 0x20-byte header's
// successor (+0x20) of the item at index `index` in the pointer array at
// self->+0x10.
struct Item20 {
    std::uint8_t Header_0[0x20];
    std::uint8_t Body_20;
};
static_assert(offsetof(Item20, Body_20) == 0x20);

struct ItemTable10 {
    std::uint8_t Pad0[0x10];
    Item20** Items_10;
};
static_assert(offsetof(ItemTable10, Items_10) == 0x10);

void* Item_Body_At_Index(void* self, std::int32_t index) {
    auto* table = static_cast<ItemTable10*>(self);
    return &table->Items_10[index]->Body_20;
}
REIMPL_REPLACE(0x14066fcb0, Item_Body_At_Index);

// ---- 0x14067a030 ------------------------------------------------------------
// Original name unknown. Releases every non-null pointer in the vector at
// self->+0x148 (begin) / +0x150 (end): calls 0x140428680 on each element, then
// sized-deletes it (0x18 bytes). Leaves end equal to begin. Element type
// unknown.
struct PointerVector148 {
    std::uint8_t Pad0[0x148];
    void** Begin_148;
    void** End_150;
};
static_assert(offsetof(PointerVector148, Begin_148) == 0x148);
static_assert(offsetof(PointerVector148, End_150) == 0x150);

void Release_Pointer_Vector_Elements(void* self) {
    auto* owner = static_cast<PointerVector148*>(self);
    void** begin = owner->Begin_148;
    if (owner->End_150 - begin == 0) {
        owner->End_150 = begin;
        return;
    }
    std::uint32_t index = 0;
    do {
        void* element = begin[index];
        if (element != nullptr) {
            leaf::Destroy_Waypoint_Holder_PE(element);
            reimpl::call<void>(0x140769c94, element, std::uint64_t{0x18});
        }
        begin = owner->Begin_148;
        ++index;
    } while (static_cast<std::uint64_t>(index) <
             static_cast<std::uint64_t>(owner->End_150 - begin));
    owner->End_150 = begin;
}
REIMPL_REPLACE(0x14067a030, Release_Pointer_Vector_Elements);

// ---- 0x1406834d0 ------------------------------------------------------------
// Writes four 4-byte words from `words` into a micro chunk of ChunkWriterClass
// `self`: Begin_Micro_Chunk(flag) (0x14021ffa0), Write(words + 0/4/8/0xc, 4)
// (0x1402200b0), then End_Micro_Chunk (0x140220030). Returns the AND of all six
// results; every call is made even after a failure.
bool Write_Four_Dwords_In_Micro_Chunk(void* self, std::uint8_t flag, void* words) {
    auto* writer = static_cast<ChunkWriterClass*>(self);
    const bool begin = writer->Begin_Micro_Chunk(flag);
    const bool first = writer->Write(words, 4, nullptr);
    const bool second = writer->Write(static_cast<std::uint8_t*>(words) + 4, 4, nullptr);
    const bool third = writer->Write(static_cast<std::uint8_t*>(words) + 8, 4, nullptr);
    const bool fourth = writer->Write(static_cast<std::uint8_t*>(words) + 0xc, 4, nullptr);
    const bool end = writer->End_Micro_Chunk();
    return begin && first && second && third && fourth && end;
}
REIMPL_REPLACE(0x1406834d0, Write_Four_Dwords_In_Micro_Chunk);

// ---- 0x14068dc80 ------------------------------------------------------------
// Original name unknown. Returns the double at +0 of entry `index` of the
// 0x28-byte entry array at self->+0x28.
struct Entry28 {
    double Value_0;
    std::uint8_t Pad8[0x10];
    std::uint64_t Flag_18;
    std::uint8_t Pad20[8];
};
static_assert(sizeof(Entry28) == 0x28);
static_assert(offsetof(Entry28, Flag_18) == 0x18);

struct EntryOwner28 {
    std::uint8_t Pad0[0x28];
    Entry28* Entries_28;
};
static_assert(offsetof(EntryOwner28, Entries_28) == 0x28);

double Entry_Value_0_At(void* self, std::int32_t index) {
    auto* owner = static_cast<EntryOwner28*>(self);
    return owner->Entries_28[index].Value_0;
}
REIMPL_REPLACE(0x14068dc80, Entry_Value_0_At);

// ---- 0x14068dcd0 ------------------------------------------------------------
// Original name unknown. True when the qword at +0x18 of entry `index` (same
// 0x28-byte array as above) is zero.
bool Entry_Flag_18_Is_Zero(void* self, std::int32_t index) {
    auto* owner = static_cast<EntryOwner28*>(self);
    return owner->Entries_28[index].Flag_18 == 0;
}
REIMPL_REPLACE(0x14068dcd0, Entry_Flag_18_Is_Zero);

// ---- 0x140691370 ------------------------------------------------------------
// Original name unknown. Calls 0x140691250(self, 0, 1000) and returns its low
// 16 bits divided by 10 (float).
float Low16_Of_Range_Query_Over_10(void* self) {
    const std::uint32_t packed =
        static_cast<std::uint32_t>(leaf::Sum_Histogram_Range_BX(self, std::uint32_t{0}, std::uint32_t{1000}));
    return static_cast<float>(static_cast<std::uint16_t>(packed)) / 10.0f;
}
REIMPL_REPLACE(0x140691370, Low16_Of_Range_Query_Over_10);

// ---- 0x1406913a0 ------------------------------------------------------------
// Original name unknown. Calls 0x140691250(self, a, b). True when the value of
// the high 16 bits times 100 is less than or equal to `threshold`.
bool High16_Times100_At_Most(void* self, float threshold, std::uint32_t a, std::uint32_t b) {
    const std::uint32_t packed = static_cast<std::uint32_t>(leaf::Sum_Histogram_Range_BX(self, a, b));
    return static_cast<float>((packed >> 16) * 100u) <= threshold;
}
REIMPL_REPLACE(0x1406913a0, High16_Times100_At_Most);

// ---- 0x1406927f0 ------------------------------------------------------------
// Original name unknown. Returns the float at +0x50, raised by
// (1 - (v - 0.01) / (40 - 0.01)) * 1.6 when the int at +0x74 is at least 1 and
// 0.01 < v < 40. Otherwise returns v unchanged.
struct RampObject {
    std::uint8_t Pad0[0x50];
    float Value_50;
    std::uint8_t Pad54[0x74 - 0x54];
    std::int32_t Int_74;
};
static_assert(offsetof(RampObject, Value_50) == 0x50);
static_assert(offsetof(RampObject, Int_74) == 0x74);

float Ramp_Value_50(void* self) {
    auto* obj = static_cast<RampObject*>(self);
    float value = obj->Value_50;
    if (obj->Int_74 >= 1 && 0.01f < value && value < 40.0f) {
        value = value + (1.0f - (value - 0.01f) / (40.0f - 0.01f)) * 1.6f;
    }
    return value;
}
REIMPL_REPLACE(0x1406927f0, Ramp_Value_50);

// ---- 0x140692860 ------------------------------------------------------------
// Original name unknown. When the child at +0x68 exists, returns
// (child_sum(child) + add) * P->Q->F34, where child_sum is 0x1406c0450 and
// P = +0x48 and Q = *P. Otherwise returns add + Q->F30.
struct FloatHolder30 {
    std::uint8_t Pad0[0x30];
    float F_30;
    float F_34;
};
static_assert(offsetof(FloatHolder30, F_34) == 0x34);

struct FloatPointer48 {
    FloatHolder30* Holder_0;
};

struct FloatOwner48 {
    std::uint8_t Pad0[0x48];
    FloatPointer48* Pointer_48;
    std::uint8_t Pad50[0x68 - 0x50];
    void* Child_68;
};
static_assert(offsetof(FloatOwner48, Pointer_48) == 0x48);
static_assert(offsetof(FloatOwner48, Child_68) == 0x68);

float Scaled_Sum_With_Child(void* self, float add) {
    auto* owner = static_cast<FloatOwner48*>(self);
    if (owner->Child_68 != nullptr) {
        const float child_sum = static_cast<float>(leaf::Sum_Adjusted_Type_Cost_CD(owner->Child_68));
        return (child_sum + add) * owner->Pointer_48->Holder_0->F_34;
    }
    return add + owner->Pointer_48->Holder_0->F_30;
}
REIMPL_REPLACE(0x140692860, Scaled_Sum_With_Child);

// ---- 0x1406afec0 ------------------------------------------------------------
// Original name: ExploreAreaBlockStatus constructor (vtable at +0 and at +0x30,
// both RTTI ExploreAreaBlockStatus). Calls the base constructor 0x1407d8d80
// first, then clears the two qwords, word and dword after the vtables.
struct ExploreAreaBlockStatus {
    void* Vtable_0;
    std::uint8_t Pad8[0x30 - 0x8];
    void* Vtable_30;
    std::uint64_t Q_38;
    std::uint64_t Q_40;
    std::uint64_t Q_48;
    std::uint16_t W_50;
    std::uint32_t D_54;
};
static_assert(offsetof(ExploreAreaBlockStatus, Vtable_30) == 0x30);
static_assert(offsetof(ExploreAreaBlockStatus, Q_38) == 0x38);
static_assert(offsetof(ExploreAreaBlockStatus, W_50) == 0x50);
static_assert(offsetof(ExploreAreaBlockStatus, D_54) == 0x54);

void* Construct_ExploreAreaBlockStatus(void* self) {
    return engine::lua::Construct_Explore_Status(self);
}
REIMPL_REPLACE(0x1406afec0, Construct_ExploreAreaBlockStatus);

// ---- 0x1406b0d70 ------------------------------------------------------------
// Original name unknown. Zeroes a 0x2c-byte record: four qwords at +0, a dword
// at +0x20, and the qword -1 at +0x24 (both dwords). Returns the record.
struct IndexRecord {
    std::uint64_t Q_0;
    std::uint64_t Q_8;
    std::uint64_t Q_10;
    std::uint64_t Q_18;
    std::uint32_t D_20;
    std::uint32_t Minus1_24;
    std::uint32_t Minus1_28;
};
static_assert(offsetof(IndexRecord, D_20) == 0x20);
static_assert(offsetof(IndexRecord, Minus1_24) == 0x24);
static_assert(offsetof(IndexRecord, Minus1_28) == 0x28);

void* Init_Empty_Index_Record(void* self) {
    auto* rec = static_cast<IndexRecord*>(self);
    rec->Minus1_24 = 0xffffffffu;
    rec->Minus1_28 = 0xffffffffu;
    rec->Q_0 = 0;
    rec->Q_8 = 0;
    rec->Q_10 = 0;
    rec->Q_18 = 0;
    rec->D_20 = 0;
    return self;
}
REIMPL_REPLACE(0x1406b0d70, Init_Empty_Index_Record);

// ---- 0x1406df790 ------------------------------------------------------------
// Original name: RootLookupPerceptualEvaluatorClass factory. Allocates 0xb0
// bytes (0x140769c58), runs the base constructor 0x14064c900, then sets the
// two vtables (+0 and +0x18), the int at +0x88 to -1, and the qwords at +0x90,
// +0xa0 (zero) and +0xa8 (15). Returns null when the allocation fails.
struct RootLookupEvaluator {
    void* Vtable_0;
    std::uint8_t Pad8[0x18 - 0x8];
    void* Vtable_18;
    std::uint8_t Pad20[0x88 - 0x20];
    std::int32_t Int_88;
    std::uint8_t Pad8c[0x90 - 0x8c];
    std::uint64_t Q_90;
    std::uint8_t Pad98[0xa0 - 0x98];
    std::uint64_t Q_a0;
    std::uint64_t Q_a8;
};
static_assert(offsetof(RootLookupEvaluator, Vtable_18) == 0x18);
static_assert(offsetof(RootLookupEvaluator, Int_88) == 0x88);
static_assert(offsetof(RootLookupEvaluator, Q_90) == 0x90);
static_assert(offsetof(RootLookupEvaluator, Q_a0) == 0xa0);
static_assert(offsetof(RootLookupEvaluator, Q_a8) == 0xa8);

void* Create_RootLookupEvaluator() {
    return engine::ai::New_Root_Lookup_Evaluator();
}
REIMPL_REPLACE(0x1406df790, Create_RootLookupEvaluator);

// ---- 0x1406dfac0 ------------------------------------------------------------
// Original name: PlayerPerceptualEvaluatorClass constructor. Runs the base
// constructor 0x14064c900, stores the argument at +0xa0, sets three vtables
// (+0, +0x18, +0x88) and zeroes the qwords at +0x90 and +0x98.
struct PlayerPerceptualEvaluator {
    void* Vtable_0;
    std::uint8_t Pad8[0x18 - 0x8];
    void* Vtable_18;
    std::uint8_t Pad20[0x88 - 0x20];
    void* Vtable_88;
    std::uint64_t Q_90;
    std::uint64_t Q_98;
    void* Param_a0;
};
static_assert(offsetof(PlayerPerceptualEvaluator, Vtable_88) == 0x88);
static_assert(offsetof(PlayerPerceptualEvaluator, Param_a0) == 0xa0);

void* Construct_PlayerPerceptualEvaluator(void* self, void* param) {
    game::Construct_Perceptual_Evaluator(self);
    auto* obj = static_cast<PlayerPerceptualEvaluator*>(self);
    obj->Param_a0 = param;
    engine::ai::Install_Player_Evaluator_Tables(obj);
    obj->Q_90 = 0;
    obj->Q_98 = 0;
    return self;
}
REIMPL_REPLACE(0x1406dfac0, Construct_PlayerPerceptualEvaluator);

// ---- 0x140724c40 ------------------------------------------------------------
// Original name: TacticalUnitAITargetLocationClass factory. Returns null when
// the argument is null. Otherwise allocates 0x38 bytes (0x140769c58) and
// initializes the object (null-safe: the init is skipped when the allocation
// fails), then calls 0x1407251f0(object, argument) either way.
struct TargetLocation {
    void* Vtable_0;
    std::uint32_t Int_8;
    std::uint8_t Pad_c[4];
    void* Owner_10;
    void* Vtable_18;
    std::uint64_t Q_20;
    std::uint64_t Q_28;
    std::int32_t I_30;
    std::int32_t I_34;
};
static_assert(sizeof(TargetLocation) == 0x38);
static_assert(offsetof(TargetLocation, Owner_10) == 0x10);
static_assert(offsetof(TargetLocation, Vtable_18) == 0x18);
static_assert(offsetof(TargetLocation, I_30) == 0x30);
static_assert(offsetof(TargetLocation, I_34) == 0x34);

void* Create_TargetLocation(void* owner, void* argument) {
    return engine::ai::New_Target_Location_Reference(owner,argument);
}
// 724c40 registration is owned by the native TargetLocation reference.

// ---- 0x1407304d0 ------------------------------------------------------------
// Original name unknown. Replaces the pointer at self->+0xa8 with `next`: the
// old target (when set) and the new target (when non-null) are each passed
// with the 0x10-byte block at self->+0x88 to the helpers 0x140220eb0 and
// 0x140220e90, using the manager returned by 0x140058570.
struct LinkTarget38 {
    std::uint8_t Pad0[0x38];
    std::uint8_t Node_38;
};
static_assert(offsetof(LinkTarget38, Node_38) == 0x38);

struct LinkOwnerA8 {
    std::uint8_t Pad0[0x88];
    std::uint8_t Block_88[0x10];
    std::uint8_t Pad98[0xa8 - 0x98];
    LinkTarget38* Target_A8;
};
static_assert(offsetof(LinkOwnerA8, Block_88) == 0x88);
static_assert(offsetof(LinkOwnerA8, Target_A8) == 0xa8);

void Replace_Link_Target_A8(void* self, void* next) {
    auto* owner = static_cast<LinkOwnerA8*>(self);
    LinkTarget38* old_target = owner->Target_A8;
    if (old_target != nullptr) {
        void* manager = statics::Signal_Generator();
        leaf::Find_Dword_Key_Or_Return_Self_JZ_Call(manager, &old_target->Node_38, &owner->Block_88,
                           std::uint64_t{0x10});
    }
    auto* new_target = static_cast<LinkTarget38*>(next);
    if (new_target != nullptr) {
        void* manager = statics::Signal_Generator();
        leaf::Attach_Signal_If_Present_QP(manager, &new_target->Node_38, &owner->Block_88,
                           std::uint64_t{0x10});
    }
    owner->Target_A8 = new_target;
}


}  // namespace

namespace engine::ai {
void Set_Location_Target(void* self,void* next) { ::Replace_Link_Target_A8(self,next); }
}
REIMPL_REPLACE(0x1407304d0,engine::ai::Set_Location_Target);

namespace leaf {
bool Write_Four_Dwords_In_Micro_Chunk(void* self, std::uint8_t flag, void* words) {
    return ::Write_Four_Dwords_In_Micro_Chunk(self, flag, words);
}
}

namespace leaf { void* Construct_PlayerPerceptualEvaluator(void* self,void* player) { return ::Construct_PlayerPerceptualEvaluator(self,player); } }
namespace leaf { void* Construct_ExploreAreaBlockStatus_Entry(void* self) { return Construct_ExploreAreaBlockStatus(self); } }  // 0x1406afec0
namespace leaf { void* Item_Body_At_Index_Entry(void* self, std::int32_t index) { return ::Item_Body_At_Index(self, index); } }  // 0x14066fcb0
namespace leaf { double Entry_Value_0_At_KT_Entry(void* self, std::int32_t index) { return ::Entry_Value_0_At(self, index); } } // 0x14068dc80
namespace leaf { void Release_Pointer_Vector_Elements_LB_Entry(void* self) { Release_Pointer_Vector_Elements(self); } } // 0x14067a030
namespace leaf { void* Init_Empty_Index_Record_AJ_Entry(void* self) { return ::Init_Empty_Index_Record(self); } } // 0x1406b0d70
namespace engine::lua { bool Weighted_Type_List_Is_Special(void* self,std::int32_t index) { return ::Entry_Flag_18_Is_Zero(self,index); } }
