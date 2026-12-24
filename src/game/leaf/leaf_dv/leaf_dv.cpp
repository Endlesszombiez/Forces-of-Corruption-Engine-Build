#include "game/behaviors/spawn_squadron_callbacks.hpp"
#include "game/simulation/frame_synchronizer.hpp"
// Leaf group dv: small original virtual methods (VIRTUAL_ROUND.txt). Every
// function takes `this` first. Class names come from RTTI. The original
// method names are unknown, so each function is named <Class>_<What it does>.
// Untouched argument registers that flow into a call or a tail jump are passed
// through as parameters, so the callee sees the same values as in the original.
// Calls to `ret 0` stubs (0x14001fa90, the CFG guard-check no-op) are dropped.
#include "game/players/registry_access.hpp"
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_w/leaf_api_w.hpp"

namespace leaf_dv {

// Vtable slot N of an object is the pointer at byte 8 * N of its vtable.
template <class Fn>
Fn Virtual_Slot(void* self, std::size_t slot) {
    return reinterpret_cast<Fn>((*static_cast<void***>(self))[slot]);
}

// ---- SpecialAbilityActionClass ----------------------------------------------

struct SpecialAbilityActionFields {
    std::uint8_t Pad_00[0xa0];
    void* Ptr_a0;
    void* Ptr_a8;
    std::uint8_t Pad_b0[0xe8 - 0xb0];
    float Float_e8;
    std::int32_t Int_ec;
    std::uint8_t Byte_f0;
};
static_assert(offsetof(SpecialAbilityActionFields, Ptr_a0) == 0xa0);
static_assert(offsetof(SpecialAbilityActionFields, Ptr_a8) == 0xa8);
static_assert(offsetof(SpecialAbilityActionFields, Float_e8) == 0xe8);
static_assert(offsetof(SpecialAbilityActionFields, Int_ec) == 0xec);
static_assert(offsetof(SpecialAbilityActionFields, Byte_f0) == 0xf0);

// 0x14071f5a0: SpecialAbilityActionClass slot 7. Original name unknown.
// Does nothing unless both pointers at +0xa0 and +0xa8 are set and the byte at
// +0xf0 is not 1. Then it subtracts the result of this object's slot 6 from the
// int at +0xec. When the counter is no longer positive, it sets the byte at +0xf0.
void SpecialAbilityActionClass_Subtract_Slot6_Cost_Then_Flag(void* self) {
    auto* f = static_cast<SpecialAbilityActionFields*>(self);
    if (f->Ptr_a0 == nullptr || f->Ptr_a8 == nullptr || f->Byte_f0 == 1) {
        return;
    }
    auto slot6 = Virtual_Slot<std::int32_t (*)(void*)>(self, 6);
    // Subtraction is done unsigned so that overflow wraps as the original sub does.
    std::int32_t cost = slot6(self);
    f->Int_ec = static_cast<std::int32_t>(static_cast<std::uint32_t>(f->Int_ec) -
                                          static_cast<std::uint32_t>(cost));
    if (f->Int_ec <= 0) {
        f->Byte_f0 = 1;
    }
}
REIMPL_REPLACE(0x14071f5a0, leaf_dv::SpecialAbilityActionClass_Subtract_Slot6_Cost_Then_Flag);

// 0x14071f5f0: SpecialAbilityActionClass slot 12. Original name unknown.
// Converts the int32 global at 0x140b0a340 to float, multiplies it by the float
// at +0xe8, and stores the rounded-to-int result (helper 0x14022f9c0) in the int
// at +0xec. The guard-check call at the start is a no-op and is dropped.
void SpecialAbilityActionClass_Set_Slot_EC_From_Scaled_Global(void* self) {
    auto* f = static_cast<SpecialAbilityActionFields*>(self);
    float scale = static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    float value = scale * f->Float_e8;
    f->Int_ec = leaf::Round_Float_To_Int(value);  // 0x14022f9c0
}
REIMPL_REPLACE(0x14071f5f0, leaf_dv::SpecialAbilityActionClass_Set_Slot_EC_From_Scaled_Global);

// ---- SpecialAbilityClass ----------------------------------------------------

struct SpecialAbilityFields {
    std::uint8_t Pad_00[0x48];
    std::uint64_t Qword_48;
    std::uint32_t Dword_50;
};
static_assert(offsetof(SpecialAbilityFields, Qword_48) == 0x48);
static_assert(offsetof(SpecialAbilityFields, Dword_50) == 0x50);

// 0x14048d320: SpecialAbilityClass slot 7. Original name unknown.
// Five parameters: the fourth (r9) and the fifth (first stack slot) are output
// pointers. rdx and r8 are not read. Stores the qword at +0x48 through the fourth
// pointer and the dword at +0x50 through the fifth.
void SpecialAbilityClass_Get_Qword_48_And_Dword_50(void* self, std::uintptr_t /*unused rdx*/,
                                                   std::uintptr_t /*unused r8*/,
                                                   std::uint64_t* out_qword,
                                                   std::uint32_t* out_dword) {
    auto* f = static_cast<SpecialAbilityFields*>(self);
    *out_qword = f->Qword_48;
    *out_dword = f->Dword_50;
}
REIMPL_REPLACE(0x14048d320, leaf_dv::SpecialAbilityClass_Get_Qword_48_And_Dword_50);

// ---- StarbaseUpgradeAbilityClass --------------------------------------------

// 0x14070ebf0: StarbaseUpgradeAbilityClass slot 30. Original name unknown.
// Tail-free forward: calls this object's slot 5 with the same rdx and r8 and
// returns its result as a bool (test al / setne al).
bool StarbaseUpgradeAbilityClass_Slot5_Passthrough(void* self, void* a2, std::uintptr_t a3) {
    auto slot5 = Virtual_Slot<bool (*)(void*, void*, std::uintptr_t)>(self, 5);
    return slot5(self, a2, a3);
}
REIMPL_REPLACE(0x14070ebf0, leaf_dv::StarbaseUpgradeAbilityClass_Slot5_Passthrough);

// ---- SpawnSquadronBehaviorClass ---------------------------------------------

struct SpawnSquadronOwnerFields {
    std::uint8_t Pad_00[0x118];
    void* Ptr_118;  // target record; only its dword at +0x60 is written
};
static_assert(offsetof(SpawnSquadronOwnerFields, Ptr_118) == 0x118);

struct SpawnSquadronTargetFields {
    std::uint8_t Pad_00[0x60];
    std::uint32_t Dword_60;
};
static_assert(offsetof(SpawnSquadronTargetFields, Dword_60) == 0x60);

struct SpawnSquadronEntryFields {
    std::uint8_t Pad_00[0x48];
    std::uint32_t Dword_48;
};
static_assert(offsetof(SpawnSquadronEntryFields, Dword_48) == 0x48);

// 0x1405944b0: SpawnSquadronBehaviorClass slot 18. Original name unknown.
// Takes the object in rdx (rcx is not used) and the index in r9d. If the object's
// target at +0x118 is set, it looks up the index in the global list at
// 0x140a16fd0 (0x140294bc0, which returns null when out of range). When the entry
// is found, the dword at +0x48 of the entry is copied to the target's +0x60.
void SpawnSquadronBehaviorClass_Copy_Lookup_Dword_To_Target(void* /*self*/, void* obj,
                                                           std::uintptr_t /*unused r8*/,
                                                           std::int32_t index) {
    auto* owner = static_cast<SpawnSquadronOwnerFields*>(obj);
    auto* target = static_cast<SpawnSquadronTargetFields*>(owner->Ptr_118);
    if (target == nullptr) {
        return;
    }
    void* entry = collision::Find_Owner_By_Index(::players::Primary_Field<void>(), index);  // 0x140294bc0
    if (entry == nullptr) {
        return;
    }
    target->Dword_60 = static_cast<SpawnSquadronEntryFields*>(entry)->Dword_48;
}
REIMPL_REPLACE(0x1405944b0, leaf_dv::SpawnSquadronBehaviorClass_Copy_Lookup_Dword_To_Target);

// ---- SystemSpyAbilityClass --------------------------------------------------

struct SystemSpyFields {
    std::uint8_t Pad_00[0x3c];
    std::int32_t Int_3c;
};
static_assert(offsetof(SystemSpyFields, Int_3c) == 0x3c);

struct SpyTargetFields {
    std::uint8_t Pad_00[0xb8];
    void* Ptr_b8;  // owner whose byte at +0x2c8 is checked
    std::uint8_t Pad_c0[0x335 - 0xc0];
    std::uint8_t Byte_335;  // 0xff means "not set"
};
static_assert(offsetof(SpyTargetFields, Ptr_b8) == 0xb8);
static_assert(offsetof(SpyTargetFields, Byte_335) == 0x335);

struct SpyOwnerFields {
    std::uint8_t Pad_00[0x2c8];
    std::uint8_t Byte_2c8;
};
static_assert(offsetof(SpyOwnerFields, Byte_2c8) == 0x2c8);

// 0x14070f8e0: SystemSpyAbilityClass slot 5. Original name unknown.
// Returns false when either target is null. Returns true when the first target
// is not marked 0xff and both targets are the same. When this object's int at
// +0x3c is 6, it tail-jumps to 0x14048e070 with the same arguments. Otherwise it
// returns false only when the first target's owner has the byte at +0x2c8 equal to 1.
bool SystemSpyAbilityClass_Slot5_Target_Check(void* self, void* a2, void* a3) {
    if (a2 == nullptr || a3 == nullptr) {
        return false;
    }
    auto* target = static_cast<SpyTargetFields*>(a2);
    if (target->Byte_335 != 0xff && a2 == a3) {
        return true;
    }
    if (static_cast<SystemSpyFields*>(self)->Int_3c == 6) {
        return leaf::Owner_Entity_Field_Check(self, a2, a3);
    }
    auto* owner = static_cast<SpyOwnerFields*>(target->Ptr_b8);
    if (owner == nullptr) {
        return true;
    }
    return owner->Byte_2c8 != 1;
}
REIMPL_REPLACE(0x14070f8e0, leaf_dv::SystemSpyAbilityClass_Slot5_Target_Check);

// ---- TacticalRegionAITargetLocationClass ------------------------------------

// 0x140725730: TacticalRegionAITargetLocationClass slot 4. Original name unknown.
// Returns false when bit 4 of the flags argument is set. Otherwise returns bit 9.
// The original returns through al on the first path and through movzx eax on the
// second; callers read only al, so the result is declared bool.
bool TacticalRegionAITargetLocationClass_Get_Bit9_Unless_Bit4(void* /*self*/, std::uint32_t flags) {
    if ((flags & 0x10) != 0) {
        return false;
    }
    return ((flags >> 9) & 1) != 0;
}
REIMPL_REPLACE(0x140725730, leaf_dv::TacticalRegionAITargetLocationClass_Get_Bit9_Unless_Bit4);

// ---- TargetingBehaviorClass -------------------------------------------------

struct TargetingBehaviorFields {
    std::uint8_t Pad_00[0x28];
    void* Ptr_28;  // owner object
};
static_assert(offsetof(TargetingBehaviorFields, Ptr_28) == 0x28);

struct TargetingOwnerFields {
    std::uint8_t Pad_00[0xf0];
    void* Ptr_f0;  // entry whose byte at +0xf4 is set
    std::uint8_t Pad_f8[0x298 - 0xf8];
    void* Ptr_298;  // list object with a count at +0xc48
};
static_assert(offsetof(TargetingOwnerFields, Ptr_f0) == 0xf0);
static_assert(offsetof(TargetingOwnerFields, Ptr_298) == 0x298);

struct TargetingEntryFields {
    std::uint8_t Pad_00[0x8];
    void* Ptr_08;  // checked against null
    std::uint8_t Pad_10[0xf4 - 0x10];
    std::uint8_t Byte_f4;
};
static_assert(offsetof(TargetingEntryFields, Ptr_08) == 0x8);
static_assert(offsetof(TargetingEntryFields, Byte_f4) == 0xf4);

struct TargetingListFields {
    std::uint8_t Pad_00[0xc48];
    std::int32_t Int_c48;  // element count
};
static_assert(offsetof(TargetingListFields, Int_c48) == 0xc48);

// 0x140568c30: TargetingBehaviorClass slot 32. Original name unknown.
// Returns the entry at owner+0xf0 (or null when the owner or the entry is null).
// The byte at +0xf4 is written unless the entry's pointer at +0x8 is null and the
// argument is nonzero. The original returns the same entry pointer on every path
// (rax holds it), so the function returns it.
void* TargetingBehaviorClass_Store_Byte_F4_Unless_Set(void* self, std::uint8_t value) {
    auto* behavior = static_cast<TargetingBehaviorFields*>(self);
    auto* owner = static_cast<TargetingOwnerFields*>(behavior->Ptr_28);
    if (owner == nullptr) {
        return nullptr;
    }
    auto* entry = static_cast<TargetingEntryFields*>(owner->Ptr_f0);
    if (entry == nullptr) {
        return nullptr;
    }
    if (entry->Ptr_08 != nullptr || value == 0) {
        entry->Byte_f4 = value;
    }
    return entry;
}
REIMPL_REPLACE(0x140568c30, leaf_dv::TargetingBehaviorClass_Store_Byte_F4_Unless_Set);

// 0x140566c80: TargetingBehaviorClass slot 42. Original name unknown.
// Returns null when the owner at +0x28 is null. Otherwise, when the list count at
// +0xc48 of the owner's list (+0x298) is greater than the index (signed compare),
// it tail-jumps to 0x140373670 (list element lookup), which returns the element.
// Otherwise it returns null.
void* TargetingBehaviorClass_Get_Element_If_Index_Below_Count(void* self, std::int32_t index) {
    auto* behavior = static_cast<TargetingBehaviorFields*>(self);
    auto* owner = static_cast<TargetingOwnerFields*>(behavior->Ptr_28);
    if (owner == nullptr) {
        return nullptr;
    }
    auto* list = static_cast<TargetingListFields*>(owner->Ptr_298);
    if (list->Int_c48 > index) {
        return leaf::Entry_Value_At_Or_Null(static_cast<void*>(list), index);  // 0x140373670
    }
    return nullptr;
}
REIMPL_REPLACE(0x140566c80, leaf_dv::TargetingBehaviorClass_Get_Element_If_Index_Below_Count);

// ---- VehicleThiefAbilityClass -----------------------------------------------

// 0x140711650: VehicleThiefAbilityClass slot 31. Original name unknown.
// Returns false when either pointer argument is null. Otherwise it calls
// 0x14048e920 with the same rdx and r8, and r9b = 0, ignores its result and
// returns true.
bool VehicleThiefAbilityClass_Slot31_Call_Helper(void* self, void* a2, void* a3) {
    if (a2 == nullptr || a3 == nullptr) {
        return false;
    }
    leaf::Remove_Named_Object_Effect(self, a2, a3, 0);  // 0x14048e920, r9b = 0
    return true;
}
REIMPL_REPLACE(0x140711650, leaf_dv::VehicleThiefAbilityClass_Slot31_Call_Helper);

// ---- StoryEventElapsedClass -------------------------------------------------

struct StoryEventElapsedFields {
    std::uint8_t Pad_00[0x4d];
    std::uint8_t Byte_4d;
    std::uint8_t Pad_4e[0x338 - 0x4e];
    std::int32_t Int_338;
    std::uint8_t Pad_33c[0x364 - 0x33c];
    std::uint32_t Dword_364;
    std::uint8_t Pad_368[0x36c - 0x368];
    std::uint8_t Byte_36c;
};
static_assert(offsetof(StoryEventElapsedFields, Byte_4d) == 0x4d);
static_assert(offsetof(StoryEventElapsedFields, Int_338) == 0x338);
static_assert(offsetof(StoryEventElapsedFields, Dword_364) == 0x364);
static_assert(offsetof(StoryEventElapsedFields, Byte_36c) == 0x36c);

// 0x14045e550: StoryEventElapsedClass slot 4. Original name unknown.
// When the int at +0x338 is positive, clears the byte at +0x4d. Then the dword at
// +0x364 and the byte at +0x36c are cleared on every path. The comparison of the
// float at +0x308 chooses between two paths that differ only in a no-op guard
// call (0x14001fa90), so the comparison is not needed.
void StoryEventElapsedClass_Clear_Elapsed_State(void* self) {
    auto* f = static_cast<StoryEventElapsedFields*>(self);
    if (f->Int_338 > 0) {
        f->Byte_4d = 0;
    }
    f->Byte_36c = 0;
    f->Dword_364 = 0;
}
REIMPL_REPLACE(0x14045e550, leaf_dv::StoryEventElapsedClass_Clear_Elapsed_State);

}  // namespace leaf_dv
