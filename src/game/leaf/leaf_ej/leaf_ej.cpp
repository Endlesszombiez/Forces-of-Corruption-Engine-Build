#include "game/ai/selection_cache.hpp"
// Leaf group ej: small original virtual methods (VIRTUAL_ROUND.txt). Every
// function takes `this` first, except where the disassembly shows that the
// object is passed in another register (noted at each function). Class names
// come from RTTI. The original method names are unknown, so each function is
// named <Class>_<What it does>. Untouched argument registers that flow into a
// call or a tail jump are passed through as parameters.
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/leaf/leaf_it/leaf_api_it.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/statics/static_templates.hpp"

namespace leaf_ej {

// Vtable slot N of an object is the pointer at byte 8 * N of its vtable.
template <class Fn>
Fn Virtual_Slot(void* self, std::size_t slot) {
    return reinterpret_cast<Fn>((*static_cast<void***>(self))[slot]);
}

// ---- TransportBehaviorClass -------------------------------------------------

struct TransportBehaviorOwnerFields {
    std::uint8_t Pad_00[0xc8];
    void* Ptr_c8;  // holder of the list below
};
static_assert(offsetof(TransportBehaviorOwnerFields, Ptr_c8) == 0xc8);

struct TransportListHolderFields {
    std::uint8_t Pad_00[0x8];
    std::uint8_t Vector_08[0x10];  // pointer-vector object (passed as `this` to 0x1400475e0)
    std::int32_t Int_18;           // element count
};
static_assert(offsetof(TransportListHolderFields, Vector_08) == 0x8);
static_assert(offsetof(TransportListHolderFields, Int_18) == 0x18);

// 0x1404f45d0: TransportBehaviorClass slot 15. Original name unknown.
// The argument in rdx is the owner; rcx (this) is not read. While the holder's
// count at +0x18 is nonzero, the last element is erased (0x1400475e0 with index
// count - 1). The count is read again after each erase. An index that the erase
// rejects leaves the count unchanged, so the loop would not end; the original
// behaves the same way.
void TransportBehaviorClass_Erase_Holder_List_Until_Empty(void* /*self*/, void* owner) {
    auto* holder = static_cast<TransportListHolderFields*>(
        static_cast<TransportBehaviorOwnerFields*>(owner)->Ptr_c8);
    std::int32_t count = holder->Int_18;
    while (count != 0) {
        // Index is count - 1 in 32-bit arithmetic, as lea edx, [rax - 1] does.
        leaf::Erase_Pointer_Vector_BP(holder->Vector_08,
                                      static_cast<std::int32_t>(static_cast<std::uint32_t>(count) - 1));
        count = holder->Int_18;
    }
}
REIMPL_REPLACE(0x1404f45d0, leaf_ej::TransportBehaviorClass_Erase_Holder_List_Until_Empty);

// ---- SummonAbilityClass -----------------------------------------------------

struct SummonAbilityFields {
    std::uint8_t Pad_00[0x100];
    void* Ptr_100;  // record whose int at +0x39c is compared and set
};
static_assert(offsetof(SummonAbilityFields, Ptr_100) == 0x100);

struct SummonRecordFields {
    std::uint8_t Pad_00[0x39c];
    std::int32_t Int_39c;
};
static_assert(offsetof(SummonRecordFields, Int_39c) == 0x39c);

struct SummonRefFields {
    std::uint8_t Pad_00[0x50];
    std::int32_t Int_50;
};
static_assert(offsetof(SummonRefFields, Int_50) == 0x50);

// 0x14071cf60: SummonAbilityClass slot 13. Original name unknown.
// rcx is not read; rdx is the object and r8 the reference. When both are set and
// the object's record at +0x100 exists and its int at +0x39c equals the reference's
// int at +0x50, 0x1403a9840 (leaf::Set_Interface_46_Value) runs with value 0x49
// and the record's +0x39c becomes 0x3fffff.
void SummonAbilityClass_Clear_Record_Flag_On_Match(void* /*unused rcx*/, void* object, void* ref) {
    if (object == nullptr || ref == nullptr) {
        return;
    }
    auto* record = static_cast<SummonRecordFields*>(static_cast<SummonAbilityFields*>(object)->Ptr_100);
    if (record == nullptr) {
        return;
    }
    if (record->Int_39c != static_cast<SummonRefFields*>(ref)->Int_50) {
        return;
    }
    leaf::Set_Interface_46_Value(static_cast<GameObjectClass*>(object), 0x49);
    record->Int_39c = 0x3fffff;
}
REIMPL_REPLACE(0x14071cf60, leaf_ej::SummonAbilityClass_Clear_Record_Flag_On_Match);

// ---- TheAIGoalProposalFunctionSetManagerClass -------------------------------

// 0x1405e5e00: TheAIGoalProposalFunctionSetManagerClass slot 3. Original name
// unknown. Releases the object in rdx: when it is not null, it is deleted through
// its own slot 0 (the scalar deleting destructor) with edx = 1, which is a tail
// jump in the original. The result of that call is not used, so the function
// returns nothing. rcx (this) is not read.
// The tail call's rax is passed on.
void* TheAIGoalProposalFunctionSetManagerClass_Release_Object(void* /*self*/, void* object) {
    if (object == nullptr) {
        return nullptr;
    }
    // MSVC scalar deleting destructor: (this, flags); flag 1 means free the storage.
    auto deleting_dtor = Virtual_Slot<void* (*)(void*, std::int32_t)>(object, 0);
    return deleting_dtor(object, 1);
}
REIMPL_REPLACE(0x1405e5e00, leaf_ej::TheAIGoalProposalFunctionSetManagerClass_Release_Object);

// ---- TacticalAIManagerClass -------------------------------------------------

struct TacticalAIManagerFields {
    std::uint8_t Pad_00[0x34];
    std::int32_t Int_34;  // mode; modes 0, 1 and 2 build a helper object
};
static_assert(offsetof(TacticalAIManagerFields, Int_34) == 0x34);

// 0x1405f51e0: TacticalAIManagerClass slot 7. Original name unknown.
// For modes 0, 1 and 2, allocates 0x58 bytes through the game's operator new
// (0x140769c58) and constructs the helper there with the manager as its second
// argument (0x140524ce0 returns the new object). Returns the new object, or null
// for other modes or when the allocation fails.
void* TacticalAIManagerClass_Create_Mode_Helper(void* self) {
    auto* manager = static_cast<TacticalAIManagerFields*>(self);
    std::int32_t mode = manager->Int_34;
    if (mode < 0 || mode > 2) {
        return nullptr;
    }
    void* memory = game_stl::Game_New(std::size_t{0x58});
    if (memory == nullptr) {
        return nullptr;
    }
    try { return static_cast<void*>(leaf::Construct_AIExecutionSystem(memory, self)); }
    catch (...) { game_stl::Game_Delete(memory,0x58); throw; }
}
REIMPL_REPLACE(0x1405f51e0, leaf_ej::TacticalAIManagerClass_Create_Mode_Helper);

// ---- TechTreeInstantiationMarshallerClass -----------------------------------

struct TechMarshallerFields {
    std::uint8_t Pad_00[0x28];
    void* Ptr_28;  // first link
    std::uint8_t Pad_30[0xd0 - 0x30];
    void** Array_d0;  // array of record pointers, indexed by the int argument
    std::uint8_t Pad_d8[0x198 - 0xd8];
    std::int32_t Int_198;
};
static_assert(offsetof(TechMarshallerFields, Ptr_28) == 0x28);
static_assert(offsetof(TechMarshallerFields, Array_d0) == 0xd0);
static_assert(offsetof(TechMarshallerFields, Int_198) == 0x198);

struct TechLinkFields {
    std::uint8_t Pad_00[0x28];
    void* Ptr_28;  // next link
};
static_assert(offsetof(TechLinkFields, Ptr_28) == 0x28);

struct TechOwnerFields {
    std::uint8_t Pad_00[0x84];
    std::int32_t Int_84;
};
static_assert(offsetof(TechOwnerFields, Int_84) == 0x84);

struct TechRecordFields {
    std::uint8_t Pad_00[0x89c];
    std::int32_t Int_89c;
};
static_assert(offsetof(TechRecordFields, Int_89c) == 0x89c);

// Element of the global table at 0x140b3a558 (stride 0xb8); the int at +4 is
// compared with -1.
struct TechTableEntryFields {
    std::uint8_t Pad_00[0x4];
    std::int32_t Int_04;
};
static_assert(offsetof(TechTableEntryFields, Int_04) == 0x4);
constexpr std::int64_t kTechTableEntrySize = 0xb8;

// 0x140800804 is 1e18 as a float (bits 0x5d5e0b6b; the nearest single value).
constexpr float kTechUnsetFraction = 1.0e18f;

// 0x1408007d4 is 2.0f and 0x140803520 is 5.0f.
constexpr float kTechScaleDivisor = 5.0f;
constexpr float kTechScaleFactor = 2.0f;

// 0x140729190: TechTreeInstantiationMarshallerClass slot 1. Original name unknown.
// rcx is not read. r8 is the object and edx the index into its record array. The
// result is kTechUnsetFraction when the object's int at +0x198 is zero, the table
// entry's int at +4 is -1 and the record's int at +0x89c is greater than the int at
// +0x84 of the object two links away (+0x28 then +0x28). Otherwise it is
// (record count / 5) * 2, where the count is converted as an unsigned 32-bit value.
float TechTreeInstantiationMarshallerClass_Get_Progress_Or_Constant(void* /*unused rcx*/,
                                                                   std::int32_t index,
                                                                   void* self) {
    auto* marshaller = static_cast<TechMarshallerFields*>(self);
    auto* record = static_cast<TechRecordFields*>(marshaller->Array_d0[static_cast<std::int64_t>(index)]);
    if (marshaller->Int_198 == 0) {
        auto* table = *engine::ai::Selection_Cache_Buffer<std::uint8_t*>(engine::ai::Selection_Buffer::GoalRecords);
        auto* entry = reinterpret_cast<TechTableEntryFields*>(
            table + static_cast<std::int64_t>(index) * kTechTableEntrySize);
        if (entry->Int_04 == -1) {
            auto* first = static_cast<TechLinkFields*>(marshaller->Ptr_28);
            auto* second = static_cast<TechOwnerFields*>(first->Ptr_28);
            if (record->Int_89c > second->Int_84) {
                return kTechUnsetFraction;
            }
        }
    }
    float count = static_cast<float>(static_cast<std::uint32_t>(record->Int_89c));
    return (count / kTechScaleDivisor) * kTechScaleFactor;
}
REIMPL_REPLACE(0x140729190, leaf_ej::TechTreeInstantiationMarshallerClass_Get_Progress_Or_Constant);

}  // namespace leaf_ej
