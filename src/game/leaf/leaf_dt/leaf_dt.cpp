#include "game/ability/ability_runtime.hpp"
#include "game/modes/manager.hpp"
// Leaf group dt: small original virtual methods (VIRTUAL_ROUND.txt). Every
// function takes `this` first, except where the original never reads rcx; those
// take the object from rdx as the original does. Class names come from RTTI;
// the helper names describe what the code does because the original names are
// unknown.
#include <cstddef>
#include <cstdint>
#include <string>

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_abr/leaf_api_abr.hpp"

namespace leaf_dt {

// ---- Shared helpers ----------------------------------------------------------

// Layout of a std::string stored inline at +0x18 of an ability (MSVC layout:
// buffer or pointer, size at +0x10, capacity at +0x18 within the string).
inline const std::string& Name_Of(const std::uint8_t* storage) {
    return *reinterpret_cast<const std::string*>(storage);
}

// Formats the ability name into a template at `format_va` (0x140048ec0) and
// shows it in the warning popup (0x1402149d0).
inline void Popup_Name_Message(const std::string& name, std::uintptr_t format_va) {
    char buffer[256];
    static_cast<std::int32_t>(leaf::Format_Narrow_Unbounded_Flagged_IY(buffer, reimpl::at<const char>(format_va), name.c_str()));
    leaf::Log_Warn_Message_Popup(buffer);
}

// ---- FillRectClass ----------------------------------------------------------

// 0x14026ef80: FillRectClass slot 19. Original name unknown. Writes default
// output values through four pointers: 0 to a, 1.0f to b, 0 to c and 1.0f to
// the fifth argument (on the stack), then returns that fifth pointer.
float* FillRectClass_Set_Default_Outputs(void* /*self*/, std::uint32_t* zero_a, float* one_b,
                                         std::uint32_t* zero_c, float* one_d) {
    *zero_a = 0;
    *one_b = 1.0f;
    *zero_c = 0;
    *one_d = 1.0f;
    return one_d;
}
REIMPL_REPLACE(0x14026ef80, leaf_dt::FillRectClass_Set_Default_Outputs);

// ---- GUIGadgetClass ---------------------------------------------------------

struct GUIGadgetClassFields {
    std::uint8_t Pad_00[0x78];
    std::uint8_t Flag_78;
    std::uint8_t Flag_79;
};
static_assert(offsetof(GUIGadgetClassFields, Flag_78) == 0x78);
static_assert(offsetof(GUIGadgetClassFields, Flag_79) == 0x79);

// 0x1401e3f30: GUIGadgetClass slot 10. Original name unknown. Stores the byte
// argument at +0x79. Only when it is zero is it also stored at +0x78.


// ---- GalacticSabotageAbilityClass -------------------------------------------

// 0x1405b2430: GalacticSabotageAbilityClass slot 31. Original name unknown.
// Both source and target must be non-null, otherwise the result is false.
// Otherwise it tail-calls Remove_Named_Object_Effect with quiet = 0.
bool GalacticSabotageAbilityClass_Remove_Named_Effect_Checked(void* self, void* source, void* target) {
    if (source == nullptr || target == nullptr) {
        return false;
    }
    return leaf::Remove_Named_Object_Effect(self, source, target, 0);
}
REIMPL_REPLACE(0x1405b2430, leaf_dt::GalacticSabotageAbilityClass_Remove_Named_Effect_Checked);

// ---- GalaxyWideUpgradeAbilityClass ------------------------------------------

struct GalaxyWideUpgradeAbilityFields {
    std::uint8_t Pad_00[0x18];
    std::uint8_t Name_18[0x20];       // std::string: the ability name used in messages
    std::uint8_t Pad_38[0x3c - 0x38];
    std::int32_t State_3c;            // 3 once the validation message has been shown
    std::uint8_t Pad_40[0x41 - 0x40];
    std::uint8_t Flag_41;             // cleared together with State_3c
    std::uint8_t Pad_42[0xb8 - 0x42];
    void* Child_b8;                   // object checked by slot 5
    std::uint8_t Pad_c0[0x335 - 0xc0];
    std::uint8_t Byte_335;            // 0xff means no value
};
static_assert(offsetof(GalaxyWideUpgradeAbilityFields, Name_18) == 0x18);
static_assert(offsetof(GalaxyWideUpgradeAbilityFields, State_3c) == 0x3c);
static_assert(offsetof(GalaxyWideUpgradeAbilityFields, Flag_41) == 0x41);
static_assert(offsetof(GalaxyWideUpgradeAbilityFields, Child_b8) == 0xb8);
static_assert(offsetof(GalaxyWideUpgradeAbilityFields, Byte_335) == 0x335);

struct UpgradeChildFields {
    std::uint8_t Pad_00[0x2c8];
    std::uint8_t Flag_2c8;  // when 1 the child is not usable
};
static_assert(offsetof(UpgradeChildFields, Flag_2c8) == 0x2c8);

// 0x1406ffae0: GalaxyWideUpgradeAbilityClass slot 29. Original name unknown.
// Runs the base validator 0x14048f2c0 first. If the state is not 3, it shows
// the "only currently supported Activation_Style" error and sets the state to 3.
void GalaxyWideUpgradeAbilityClass_Validate_Activation_Style(void* self) {
    leaf::Validate_Special_Ability_NT(self);
    auto* fields = static_cast<GalaxyWideUpgradeAbilityFields*>(self);
    if (fields->State_3c == 3) {
        return;
    }
    engine::abilities::Warn("Error: (%s) The only currently supported Activation_Style is Galactic_Automatic.", Name_Of(fields->Name_18).c_str());
    fields->State_3c = 3;
    fields->Flag_41 = 0;
}
REIMPL_REPLACE(0x1406ffae0, leaf_dt::GalaxyWideUpgradeAbilityClass_Validate_Activation_Style);

// 0x1406ff760: GalaxyWideUpgradeAbilityClass slot 5. Original name unknown.
// Reads only its two pointer arguments (rcx is unused). Returns false when
// either is null, when the byte at +0x335 is 0xff, or when they differ. For
// the same object it returns true unless its child at +0xb8 exists and has the
// flag at +0x2c8 set.
bool GalaxyWideUpgradeAbilityClass_Check_Owner_Flag_2c8(void* /*self*/, void* owner, void* target) {
    if (owner == nullptr || target == nullptr) {
        return false;
    }
    auto* fields = static_cast<GalaxyWideUpgradeAbilityFields*>(owner);
    if (fields->Byte_335 == 0xff) {
        return false;
    }
    if (owner != target) {
        return false;
    }
    if (fields->Child_b8 == nullptr) {
        return true;
    }
    return static_cast<UpgradeChildFields*>(fields->Child_b8)->Flag_2c8 != 1;
}
REIMPL_REPLACE(0x1406ff760, leaf_dt::GalaxyWideUpgradeAbilityClass_Check_Owner_Flag_2c8);

// ---- GarrisonUpgradeAbilityClass --------------------------------------------

struct GarrisonUpgradeAbilityFields {
    std::uint8_t Pad_00[0x18];
    std::uint8_t Name_18[0x20];  // std::string: the ability name used in messages
    std::uint8_t Pad_38[0x190 - 0x38];
    std::int32_t Additional_Units_190;  // zero means no value was given
};
static_assert(offsetof(GarrisonUpgradeAbilityFields, Name_18) == 0x18);
static_assert(offsetof(GarrisonUpgradeAbilityFields, Additional_Units_190) == 0x190);

// 0x1406fffa0: GarrisonUpgradeAbilityClass slot 29. Original name unknown.
// Runs the base validator, then shows the Additional_Garrison_Units warning
// (0x1408c8050) when the value at +0x190 is zero. Nothing is changed.
void GarrisonUpgradeAbilityClass_Warn_Missing_Additional_Units(void* self) {
    leaf::Validate_Special_Ability_NT(self);
    auto* fields = static_cast<GarrisonUpgradeAbilityFields*>(self);
    if (fields->Additional_Units_190 != 0) {
        return;
    }
    engine::abilities::Warn("Warning: (%s) You should really specify a value for Additional_Garrison_Units\n otherwise this ability has no effect.",Name_Of(fields->Name_18).c_str());
}
REIMPL_REPLACE(0x1406fffa0, leaf_dt::GarrisonUpgradeAbilityClass_Warn_Missing_Additional_Units);

// 0x1406ffdb0: GarrisonUpgradeAbilityClass slot 5. Original name unknown.
// Requires a non-null source and the global check 0x14028afb0 on the object at
// 0x140b153e0 (passed as this). Then the target must be null or equal to the
// source. Reads no fields of its own (rcx is unused).
bool GarrisonUpgradeAbilityClass_Check_Global_And_Target(void* /*self*/, void* source, void* target) {
    if (source == nullptr) {
        return false;
    }
    if (!static_cast<bool>(leaf::Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>()))) {
        return false;
    }
    if (target == nullptr) {
        return true;
    }
    return target == source;
}
REIMPL_REPLACE(0x1406ffdb0, leaf_dt::GarrisonUpgradeAbilityClass_Check_Global_And_Target);

// ---- HackSuperWeaponAbilityClass --------------------------------------------

struct HackSuperWeaponAbilityFields {
    std::uint8_t Pad_00[0x18];
    std::uint8_t Name_18[0x20];  // std::string: the ability name used in messages
    std::uint8_t Pad_38[0x3c - 0x38];
    std::int32_t State_3c;       // 6 once the validation message has been shown
};
static_assert(offsetof(HackSuperWeaponAbilityFields, Name_18) == 0x18);
static_assert(offsetof(HackSuperWeaponAbilityFields, State_3c) == 0x3c);

// 0x14061bc80: HackSuperWeaponAbilityClass slot 29. Original name unknown.
// Runs the base validator, then (when the state is not 6) shows the
// "only currently supported Activation_Style is Ground_Activated" error
// (0x1408a4100) and sets the state to 6.
void HackSuperWeaponAbilityClass_Validate_Activation_Style(void* self) {
    leaf::Validate_Special_Ability_NT(self);
    auto* fields = static_cast<HackSuperWeaponAbilityFields*>(self);
    if (fields->State_3c == 6) {
        return;
    }
    engine::abilities::Warn("Error: (%s) The only currently supported Activation_Style is Ground_Activated.",Name_Of(fields->Name_18).c_str());
    fields->State_3c = 6;
}
REIMPL_REPLACE(0x14061bc80, leaf_dt::HackSuperWeaponAbilityClass_Validate_Activation_Style);

// ---- GenericAttackAbilityClass ----------------------------------------------

struct GenericAttackAbilityFields {
    std::uint8_t Pad_00[0x100];
    void* Child_100;  // linked object (checked and cleared by slot 13)
};
static_assert(offsetof(GenericAttackAbilityFields, Child_100) == 0x100);

struct GenericAttackChildFields {
    std::uint8_t Pad_00[0x208];
    void* Link_208;     // compared with the expected pointer
    std::uint8_t Flag_210;
};
static_assert(offsetof(GenericAttackChildFields, Link_208) == 0x208);
static_assert(offsetof(GenericAttackChildFields, Flag_210) == 0x210);

// 0x1407002f0: GenericAttackAbilityClass slot 13. Original name unknown.
// rcx is unused; the object is rdx. If the object's child at +0x100 still
// links to `expected` at +0x208, that link is cleared and the byte at +0x210
// is set to 0. Otherwise nothing changes.
void GenericAttackAbilityClass_Clear_Child_Link_If_Equal(void* /*self*/, void* owner, void* expected) {
    if (owner == nullptr || expected == nullptr) {
        return;
    }
    void* child = static_cast<GenericAttackAbilityFields*>(owner)->Child_100;
    if (child == nullptr) {
        return;
    }
    auto* link = static_cast<GenericAttackChildFields*>(child);
    if (link->Link_208 != expected) {
        return;
    }
    link->Link_208 = nullptr;
    link->Flag_210 = 0;
}
REIMPL_REPLACE(0x1407002f0, leaf_dt::GenericAttackAbilityClass_Clear_Child_Link_If_Equal);

// ---- GalacticGoalSystemClass ------------------------------------------------

struct GalacticGoalSystemFields {
    std::uint8_t Pad_00[0x38];
    std::uint8_t Sub_38[0xd8 - 0x38];   // subobject cleared together with the one at +0x190
    std::uint8_t Sub_d8[0x190 - 0xd8];  // subobject cleared last
    std::uint8_t Sub_190[0x10];         // subobject cleared first
};
static_assert(offsetof(GalacticGoalSystemFields, Sub_38) == 0x38);
static_assert(offsetof(GalacticGoalSystemFields, Sub_d8) == 0xd8);
static_assert(offsetof(GalacticGoalSystemFields, Sub_190) == 0x190);

// 0x1406cafb0: GalacticGoalSystemClass slot 7. Original name unknown. Calls
// 0x140615680 on +0x190, 0x140721820 on +0x38, then tail-calls 0x140721820 on
// +0xd8. Void under CODEX_INDIRECT rule 15: the forwarded rax is only the residual
// of void 0x1400db9f0 (a derived slot 7, 0x1406b8860, tail-jumps here).
void GalacticGoalSystemClass_Clear_Subobjects_190_38_D8(void* self) {
    auto* fields = static_cast<GalacticGoalSystemFields*>(self);
    leaf::AIBudgetClass_Clear_Categories_OY(static_cast<void*>(fields->Sub_190));
    leaf::Clear_Goal_Reference_Maps_ABR(static_cast<void*>(fields->Sub_38));
    leaf::Clear_Goal_Reference_Maps_ABR(static_cast<void*>(fields->Sub_d8));
}
REIMPL_REPLACE(0x1406cafb0, leaf_dt::GalacticGoalSystemClass_Clear_Subobjects_190_38_D8);

struct DiagnosticsNodeFields {
    void* Vtable_00;   // AIGoalSystemDiagnosticsNodeClass (RTTI at 0x1408bf680)
    void* Field_08;
    void* Field_10;
    void* Field_18;
    void* Field_20;
    void* Owner_28;    // the GalacticGoalSystemClass object that created the node
};
static_assert(offsetof(DiagnosticsNodeFields, Owner_28) == 0x28);
static_assert(sizeof(DiagnosticsNodeFields) == 0x30);

// 0x1406c86c0: GalacticGoalSystemClass slot 1. Original name unknown. Allocates
// a 0x30-byte node, sets its vtable, clears four fields and stores `self` at
// +0x28. Returns null when the allocation fails.
void* GalacticGoalSystemClass_Create_Diagnostics_Node(void* self) {
    auto* node = static_cast<DiagnosticsNodeFields*>(reimpl::call<void*>(0x140769c58, std::uint64_t{0x30}));
    if (node == nullptr) {
        return nullptr;
    }
    reimpl::use_original_vtable(node, 0x1408bf680);
    node->Field_08 = nullptr;
    node->Field_10 = nullptr;
    node->Field_18 = nullptr;
    node->Field_20 = nullptr;
    node->Owner_28 = self;
    return node;
}
REIMPL_REPLACE(0x1406c86c0, leaf_dt::GalacticGoalSystemClass_Create_Diagnostics_Node);

// ---- GameObjectClass --------------------------------------------------------

struct GameObjectTableFields {
    std::uint8_t Pad_00[0x278];
    void** Object_Table_278;     // table of object pointers indexed by Index_Byte_332
    std::uint8_t Pad_280[0x332 - 0x280];
    std::int8_t Index_Byte_332[1];  // indexed by the 32-bit argument; -1 means no object
};
static_assert(offsetof(GameObjectTableFields, Object_Table_278) == 0x278);
static_assert(offsetof(GameObjectTableFields, Index_Byte_332) == 0x332);

// 0x140395ac0: GameObjectClass slot 2. Original name unknown. Index 0 returns
// the object itself. Otherwise the signed byte at +0x332 + index selects an
// entry in the table at +0x278; 0xff (-1) gives null.
void* GameObjectClass_Lookup_Slot_Object_Or_Self(void* self, std::int32_t index) {
    if (index == 0) {
        return self;
    }
    auto* fields = static_cast<GameObjectTableFields*>(self);
    const std::int8_t slot = fields->Index_Byte_332[index];
    if (slot == -1) {
        return nullptr;
    }
    return fields->Object_Table_278[slot];
}
REIMPL_REPLACE(0x140395ac0, leaf_dt::GameObjectClass_Lookup_Slot_Object_Or_Self);

}  // namespace leaf_dt
