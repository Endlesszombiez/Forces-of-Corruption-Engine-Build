#include "game/ability/ability_runtime.hpp"
#include "game/render/scene_object_lists.hpp"
// Leaf group dw: small original virtual methods (VIRTUAL_ROUND.txt). Every
// function takes `this` first. Class names come from RTTI; the helper names
// describe what the code does because the original names are unknown.
// Untouched argument registers that flow into a call are passed through as
// parameters, so the callee sees the same values the original gives it.
#include <cstddef>
#include <cstdint>
#include <string>

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"

namespace leaf_dw {

// Vtable slot N of an object is the pointer at byte 8 * N of its vtable.
using VoidSlotFn = void (*)(void*);
using DeletingSlotFn = void (*)(void*, std::uint32_t);  // slot 0 with flags in edx

// Calls slot `slot` of the object's own vtable with only `this`; the result is
// ignored, as the original ignores it.
inline void Call_Slot_Void(void* object, std::size_t slot) {
    void** vtable = *static_cast<void***>(object);
    reinterpret_cast<VoidSlotFn>(vtable[slot])(object);
}

// ---- alBlob -----------------------------------------------------------------

struct AlBlobFields {
    std::uint8_t Pad_00[0x100];
    float Float_100;
    float Float_104;
    std::uint8_t Pad_108[0x10c - 0x108];
    std::uint32_t Dword_10c;
    std::uint32_t Dword_110;
    std::uint32_t Dword_114;
};
static_assert(offsetof(AlBlobFields, Float_100) == 0x100);
static_assert(offsetof(AlBlobFields, Float_104) == 0x104);
static_assert(offsetof(AlBlobFields, Dword_10c) == 0x10c);
static_assert(offsetof(AlBlobFields, Dword_110) == 0x110);
static_assert(offsetof(AlBlobFields, Dword_114) == 0x114);

// Output record written through the second argument (rdx), 0x18 bytes used.
struct AlBlobExtentRecord {
    std::uint32_t Word_00;
    std::uint32_t Word_04;
    std::uint32_t Word_08;
    float Float_0c;
    float Float_10;
    std::int32_t Int_14;
};
static_assert(offsetof(AlBlobExtentRecord, Word_08) == 0x08);
static_assert(offsetof(AlBlobExtentRecord, Float_0c) == 0x0c);
static_assert(offsetof(AlBlobExtentRecord, Float_10) == 0x10);
static_assert(offsetof(AlBlobExtentRecord, Int_14) == 0x14);

// 0x14013b1d0: alBlob slot 10. Original name unknown. Copies three dwords
// (+0x10c, +0x110, +0x114) to the record, stores max(+0x104, +0x100) into
// the two floats at +0x0c and +0x10 (MAXSS: first operand wins only when it is
// strictly greater, so NaN in +0x104 yields +0x100), and writes zero at +0x14.
void alBlob_Fill_Extent_Record(void* self, void* out) {
    auto* in = static_cast<AlBlobFields*>(self);
    auto* record = static_cast<AlBlobExtentRecord*>(out);
    record->Word_00 = in->Dword_10c;
    record->Word_04 = in->Dword_110;
    record->Word_08 = in->Dword_114;
    const float larger = (in->Float_104 > in->Float_100) ? in->Float_104 : in->Float_100;
    record->Float_0c = larger;
    record->Float_10 = larger;
    record->Int_14 = 0;
}
REIMPL_REPLACE(0x14013b1d0, leaf_dw::alBlob_Fill_Extent_Record);

// ---- alD3dDepthBuffer -------------------------------------------------------

struct AlD3dDepthBufferFields {
    std::uint8_t Pad_00[0x18];
    void* Object_18;  // sub-object released through its slot 2
};
static_assert(offsetof(AlD3dDepthBufferFields, Object_18) == 0x18);

// 0x140198bd0: alD3dDepthBuffer slot 1. Original name unknown. If the object
// at +0x18 exists, calls its slot 2 (with the object as the only argument),
// clears the pointer, and returns true.


// ---- alD3dRenderTarget ------------------------------------------------------

struct AlD3dRenderTargetFields {
    std::uint8_t Pad_00[0x18];
    void* Object_18;  // released through its slot 1
    void* Object_20;  // released through its slot 2 (first)
};
static_assert(offsetof(AlD3dRenderTargetFields, Object_18) == 0x18);
static_assert(offsetof(AlD3dRenderTargetFields, Object_20) == 0x20);

// 0x140198450: alD3dRenderTarget slot 1. Original name unknown. Releases the
// object at +0x20 through slot 2 and clears it, then the object at +0x18
// through slot 1 and clears it, and returns true.


// ---- alSimpleScene ----------------------------------------------------------

struct AlSimpleSceneFields {
    std::uint8_t Pad_00[0x220];
    std::uint8_t Range_220[0x10];  // embedded object, passed by address
    std::uintptr_t Value_230;      // copied into the iterator
};
static_assert(offsetof(AlSimpleSceneFields, Range_220) == 0x220);
static_assert(offsetof(AlSimpleSceneFields, Value_230) == 0x230);

// Iterator object allocated by alSimpleScene slot 23 (RTTI alSimpleSceneIterator,
// vtable 0x14081de28).
struct AlSimpleSceneIteratorFields {
    void* Vtable_00;
    void* Scene_08;
    void* Range_10;
    std::uintptr_t Value_18;
};
static_assert(sizeof(AlSimpleSceneIteratorFields) == 0x20);
static_assert(offsetof(AlSimpleSceneIteratorFields, Scene_08) == 0x08);
static_assert(offsetof(AlSimpleSceneIteratorFields, Range_10) == 0x10);
static_assert(offsetof(AlSimpleSceneIteratorFields, Value_18) == 0x18);

// 0x1401b3600: alSimpleScene slot 23. Original name unknown. Allocates a
// 0x20-byte iterator, sets its vtable, and stores the scene, the address of
// the scene's +0x220 range and the qword at +0x230. Returns null when the
// allocation fails.
void* alSimpleScene_Make_Iterator(void* self) {return engine::graphics::Create_Scene_Object_Iterator(self);}

// 0x1401b3650: alSimpleScene slot 24. Original name unknown. Deletes the
// argument through its own slot 0 with flags 1 (the deleting destructor)
// when it is not null. The original tail-jumps there, so the callee's result
// (the deleting destructor returns the object) is this function's result.
void* alSimpleScene_Delete_Object(void* /*self*/, void* object) {return engine::graphics::Delete_Scene_Iterator_Argument(nullptr,object);}

// ---- AILearningSystemClass --------------------------------------------------

// Object allocated by AILearningSystemClass slot 1 (RTTI
// AILearningSystemDiagnosticsNodeClass, vtable 0x1408a26a8).
struct AILearningSystemDiagnosticsNodeFields {
    void* Vtable_00;
    void* Owner_08;
    std::uintptr_t Zero_10;
    std::uintptr_t Zero_18;
    std::uintptr_t Zero_20;
    std::uintptr_t Zero_28;
    std::uintptr_t Zero_30;
};
static_assert(sizeof(AILearningSystemDiagnosticsNodeFields) == 0x38);
static_assert(offsetof(AILearningSystemDiagnosticsNodeFields, Owner_08) == 0x08);
static_assert(offsetof(AILearningSystemDiagnosticsNodeFields, Zero_30) == 0x30);

// 0x140588550: AILearningSystemClass slot 1. Original name unknown. Allocates
// a 0x38-byte node owned by this, with the other fields zeroed. Returns null
// when the allocation fails.
void* AILearningSystemClass_Make_Diagnostics_Node(void* self) {
    void* memory = reimpl::call<void*>(0x140769c58, std::size_t{0x38});
    if (memory == nullptr) {
        return nullptr;
    }
    reimpl::use_original_vtable(memory, 0x1408a26a8);
    auto* node = static_cast<AILearningSystemDiagnosticsNodeFields*>(memory);
    node->Owner_08 = self;
    node->Zero_10 = 0;
    node->Zero_18 = 0;
    node->Zero_20 = 0;
    node->Zero_28 = 0;
    node->Zero_30 = 0;
    return memory;
}
REIMPL_REPLACE(0x140588550, leaf_dw::AILearningSystemClass_Make_Diagnostics_Node);

// ---- AIPerceptionSystemDiagnosticsNodeClass ---------------------------------

struct AIPerceptionSystemDiagnosticsNodeFields {
    void* Vtable_00;
    std::uint8_t Pad_08[0x10 - 0x08];
    void* Child_10;  // owned object, deleted through its slot 0 with flags 1
};
static_assert(offsetof(AIPerceptionSystemDiagnosticsNodeFields, Child_10) == 0x10);

// 0x1404db240: AIPerceptionSystemDiagnosticsNodeClass slot 1 (scalar deleting
// destructor). Sets the vtable to this class, deletes the owned child (if
// any), sets the base vtable (AIDiagnosticsNodeClass, 0x1408736f8), then
// frees the 0x18-byte object when flags bit 0 is set. Returns this.
void* AIPerceptionSystemDiagnosticsNodeClass_Scalar_Deleting_Destructor(void* self, std::uint32_t flags) {
    auto* node = static_cast<AIPerceptionSystemDiagnosticsNodeFields*>(self);
    reimpl::use_original_vtable(self, 0x140879788);
    if (node->Child_10 != nullptr) {
        void** child_vtable = *static_cast<void***>(node->Child_10);
        reinterpret_cast<DeletingSlotFn>(child_vtable[0])(node->Child_10, std::uint32_t{1});
    }
    reimpl::use_original_vtable(self, 0x1408736f8);
    if ((flags & 1u) != 0) {
        reimpl::call<void>(0x140769c94, self, std::uintptr_t{0x18});
    }
    return self;
}
REIMPL_REPLACE(0x1404db240, leaf_dw::AIPerceptionSystemDiagnosticsNodeClass_Scalar_Deleting_Destructor);

// ---- AbsorbBlasterAbilityClass ----------------------------------------------

struct AbsorbBlasterPairFields {
    std::uint8_t Pad_00[0x33a];
    std::uint8_t Byte_33a;
};
static_assert(offsetof(AbsorbBlasterPairFields, Byte_33a) == 0x33a);

// 0x1406ee950: AbsorbBlasterAbilityClass slot 5. Original name unknown. `this`
// is unused. True only when both pointer arguments are non-null and the
// second object's byte at +0x33a is not 0xff.
bool AbsorbBlasterAbilityClass_Pair_Byte_33a_Not_FF(void* /*self*/, void* first, void* second) {
    if (first == nullptr || second == nullptr) {
        return false;
    }
    return static_cast<AbsorbBlasterPairFields*>(second)->Byte_33a != 0xff;
}
REIMPL_REPLACE(0x1406ee950, leaf_dw::AbsorbBlasterAbilityClass_Pair_Byte_33a_Not_FF);

// ---- ActionDrivenHeroClashClass ---------------------------------------------

struct ActionDrivenHeroClashFields {
    std::uint8_t Pad_00[0x30];
    void** Items_Begin_30;  // array of object pointers, [begin, end)
    void** Items_End_38;
    std::uint8_t Pad_40[0x48 - 0x40];
    void* Hero_48;
};
static_assert(offsetof(ActionDrivenHeroClashFields, Items_Begin_30) == 0x30);
static_assert(offsetof(ActionDrivenHeroClashFields, Items_End_38) == 0x38);
static_assert(offsetof(ActionDrivenHeroClashFields, Hero_48) == 0x48);

// 0x1406ab490: ActionDrivenHeroClashClass slot 3. Original name unknown. False
// for a null argument. True when the argument equals the field at +0x48,
// otherwise true when it is found in the pointer array [+0x30, +0x38).
// Quirk: the original starts with `mov rax, rcx` and its false path clears
// only al, so rax keeps `this` above the low byte; callers read only al.
bool ActionDrivenHeroClashClass_Contains_Pointer(void* self, void* object) {
    if (object == nullptr) {
        return false;
    }
    auto* fields = static_cast<ActionDrivenHeroClashFields*>(self);
    if (object == fields->Hero_48) {
        return true;
    }
    void** end = fields->Items_End_38;
    void** found = fields->Items_Begin_30;
    while (found != end && *found != object) {
        ++found;
    }
    return found != end;
}
REIMPL_REPLACE(0x1406ab490, leaf_dw::ActionDrivenHeroClashClass_Contains_Pointer);

// ---- ArcSweepAttackAbilityClass ---------------------------------------------

struct ArcSweepTargetFields {
    std::uint8_t Pad_00[0x100];
    void* Child_100;
};
static_assert(offsetof(ArcSweepTargetFields, Child_100) == 0x100);

struct ArcSweepChildFields {
    std::uint8_t Pad_00[0x212];
    std::uint8_t Flag_212;
};
static_assert(offsetof(ArcSweepChildFields, Flag_212) == 0x212);

// 0x1406eefa0: ArcSweepAttackAbilityClass slot 6. Original name unknown. True
// when the argument, its child at +0x100 and that child's byte at +0x212 == 1
// all exist as expected. `this` is unused.
bool ArcSweepAttackAbilityClass_Target_Child_212_Is_One(void* /*self*/, void* target) {
    if (target == nullptr) {
        return false;
    }
    void* child = static_cast<ArcSweepTargetFields*>(target)->Child_100;
    if (child == nullptr) {
        return false;
    }
    return static_cast<ArcSweepChildFields*>(child)->Flag_212 == 1;
}
REIMPL_REPLACE(0x1406eefa0, leaf_dw::ArcSweepAttackAbilityClass_Target_Child_212_Is_One);

// ---- AttackActionClass ------------------------------------------------------

struct AttackActionFields {
    std::uint8_t Pad_00[0xdc];
    std::int32_t Value_dc;
};
static_assert(offsetof(AttackActionFields, Value_dc) == 0xdc);

// 0x14071f1a0: AttackActionClass slot 12. Original name unknown. Calls
// 0x14001fa90 (a `ret 0` stub, so it does nothing; kept as in the original),
// then raises a negative int32 at +0xdc to 0xffff. Declared void: no path
// writes a result.
void AttackActionClass_Clamp_DC_Negative(void* self) {
    // 0x14001fa90(self): empty routine, omitted.
    auto* fields = static_cast<AttackActionFields*>(self);
    if (fields->Value_dc < 0) {
        fields->Value_dc = 0xffff;
    }
}
REIMPL_REPLACE(0x14071f1a0, leaf_dw::AttackActionClass_Clamp_DC_Negative);

// ---- BaseComponentClass -----------------------------------------------------

// 0x140351b90: BaseComponentClass slot 21. Original name unknown. Calls slot 1
// of the object referenced by the second argument (a pointer to a pointer)
// when it is not null, then returns false. `this` is unused.
bool BaseComponentClass_Release_Ref_Return_False(void* /*self*/, void** object_ref) {
    void* object = *object_ref;
    if (object != nullptr) {
        // rdx still holds object_ref at the call; pass it on unchanged.
        using SlotWithRdxFn = void (*)(void*, void**);
        reinterpret_cast<SlotWithRdxFn>((*static_cast<void***>(object))[1])(object, object_ref);
    }
    return false;
}
REIMPL_REPLACE(0x140351b90, leaf_dw::BaseComponentClass_Release_Ref_Return_False);
extern "C" void* Owned_Component_Method_140351b90() noexcept { return reinterpret_cast<void*>(&leaf_dw::BaseComponentClass_Release_Ref_Return_False); }

// ---- BattlefieldModifierAbilityClass ----------------------------------------

// 0x1406f1360: BattlefieldModifierAbilityClass slot 5. Original name unknown.
// `this` is unused. False for a null first argument, true for a null second
// argument, otherwise true only when both pointers are equal.
bool BattlefieldModifierAbilityClass_Same_Pointer_Or_Null(void* /*self*/, void* first, void* second) {
    if (first == nullptr) {
        return false;
    }
    if (second == nullptr) {
        return true;
    }
    return second == first;
}
REIMPL_REPLACE(0x1406f1360, leaf_dw::BattlefieldModifierAbilityClass_Same_Pointer_Or_Null);

// ---- CombatBonusAbilityClass ------------------------------------------------

struct CombatBonusFields {
    std::uint8_t Pad_00[0x60];
    std::uint64_t Pointer_60;
    std::uint8_t Pad_68[0x178 - 0x68];
    float Float_178;
    float Float_17c;
};
static_assert(offsetof(CombatBonusFields, Pointer_60) == 0x60);
static_assert(offsetof(CombatBonusFields, Float_178) == 0x178);
static_assert(offsetof(CombatBonusFields, Float_17c) == 0x17c);

// 0x1406f4bb0: CombatBonusAbilityClass slot 32. Original name unknown. Stores
// the qword at +0x60 through the fourth argument, then stores
// (float)(+0x17c + +0x178 + 1.0f) widened to double through the fifth
// argument (a stack argument, a pointer). The second and third arguments are
// not used. The constant 1.0f is read from 0x1407ffaf8.
void CombatBonusAbilityClass_Get_Bonus_Store_Pointer(void* self, void* /*unused_rdx*/, void* /*unused_r8*/,
                                                     std::uint64_t* out_pointer, double* out_bonus) {
    auto* fields = static_cast<CombatBonusFields*>(self);
    *out_pointer = fields->Pointer_60;
    const float sum = fields->Float_17c + fields->Float_178;
    const float bonus = sum + 1.0f;
    *out_bonus = static_cast<double>(bonus);
}
REIMPL_REPLACE(0x1406f4bb0, leaf_dw::CombatBonusAbilityClass_Get_Bonus_Store_Pointer);

// ---- BlastAbilityClass ------------------------------------------------------

struct BlastAbilityFields {
    std::uint8_t Pad_00[0x18];
    std::uint8_t Name_18[0x20];  // std::string: the ability name used in messages
    std::uint8_t Pad_38[0x178 - 0x38];
    float Charge_Up_Seconds_178;
};
static_assert(offsetof(BlastAbilityFields, Name_18) == 0x18);
static_assert(offsetof(BlastAbilityFields, Charge_Up_Seconds_178) == 0x178);

// 0x14071c2f0: BlastAbilityClass slot 29. Original name unknown. Calls the
// base validator 0x14048f2c0 on this, then, if Charge_Up_Seconds is less than
// or equal to zero (an unordered NaN is not an error, because the original
// uses comiss with a jb exit), formats an error naming the ability, shows it
// in the warning popup, and sets the value to 1.0.
void BlastAbilityClass_Validate_Charge_Up_Seconds(void* self) {
    leaf::Validate_Special_Ability_NT(self);
    auto* fields = static_cast<BlastAbilityFields*>(self);
    if (fields->Charge_Up_Seconds_178 <= 0.0f) {
        const std::string& name = *reinterpret_cast<const std::string*>(fields->Name_18);
        engine::abilities::Warn("Error: (%s) Charge_Up_Seconds cannot be less than or equal to zero.",name.c_str());
        fields->Charge_Up_Seconds_178 = 1.0f;
    }
}
REIMPL_REPLACE(0x14071c2f0, leaf_dw::BlastAbilityClass_Validate_Charge_Up_Seconds);

}  // namespace leaf_dw
