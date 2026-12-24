// Leaf group eu: small original virtual methods (VIRTUAL_ROUND.txt). Every
// function takes `this` first. Class names come from RTTI. The original method
// names are unknown, so each function is named <Class>_<What it does>.
// Calls to recovered functions go to their recovered entry points; calls to
// unrecovered original code are not made in this group.
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"

namespace leaf_eu {

// Calls the virtual at byte offset `slot` of `object`. The arguments are the
// registers the original leaves set (for example rdx and r8 passed through
// untouched), so their types follow the callee's disassembly.
template <class R, class... Args>
R Call_Virtual_Slot(void* object, std::size_t slot, Args... args) {
    void** vtable = *static_cast<void***>(object);
    return reinterpret_cast<R (*)(void*, Args...)>(vtable[slot / sizeof(void*)])(object, args...);
}

// ---- GalacticStealthAbilityClass ----------------------------------------------

struct GalacticStealthAbilityFields {
    std::uint8_t Pad_00[0x178];
    float Scale_178;
};
static_assert(offsetof(GalacticStealthAbilityFields, Scale_178) == 0x178);

// 0x1406ff260: GalacticStealthAbilityClass slot 30. Original name unknown.
// Slot 5 of this is called with (this, first, second) and its bool result is
// returned as is when false. When true: first gets the special ability value 1,
// its float is set from this+0x178 (clamped to 0..1), the named effect is
// applied as (this, first, first, quiet 0, skip_visuals 1), the two-object
// effect is applied as (this, first, second), and the result is true.
bool GalacticStealthAbilityClass_Apply_Effect_If_Slot5(void* self, void* first, void* second) {
    if (!Call_Virtual_Slot<bool>(self, 0x28, first, second)) {
        return false;
    }
    auto* target = reinterpret_cast<GameObjectClass*>(first);
    gameobject::Set_Special_Ability_Value_98(target, 1);
    gameobject::Set_Special_Ability_Float_88_Clamped(target, static_cast<GalacticStealthAbilityFields*>(self)->Scale_178);
    leaf::Apply_Named_Object_Effect(self, first, first, 0, 1);
    leaf::Apply_Effect_To_Two_Objects_CG(self, first, second);
    return true;
}
REIMPL_REPLACE(0x1406ff260, leaf_eu::GalacticStealthAbilityClass_Apply_Effect_If_Slot5);

// 0x1406ff330: GalacticStealthAbilityClass slot 31. Original name unknown.
// Slot 5 of this is called with (this, first, second) as in slot 30; a false
// result is returned as is. When true: first's float is set to 0.0, its special
// ability value is set to 0, the named effect is removed as (this, first,
// first, quiet 0), and the result is true.
bool GalacticStealthAbilityClass_Remove_Effect_If_Slot5(void* self, void* first, void* second) {
    if (!Call_Virtual_Slot<bool>(self, 0x28, first, second)) {
        return false;
    }
    auto* target = reinterpret_cast<GameObjectClass*>(first);
    gameobject::Set_Special_Ability_Float_88_Clamped(target, 0.0f);
    gameobject::Set_Special_Ability_Value_98(target, 0);
    leaf::Remove_Named_Object_Effect(self, first, first, 0);
    return true;
}
REIMPL_REPLACE(0x1406ff330, leaf_eu::GalacticStealthAbilityClass_Remove_Effect_If_Slot5);

// ---- HackAbilityClass ---------------------------------------------------------

// Pointer array at +0x10 with an int count at +0x18.
struct HackAbilityChildListFields {
    std::uint8_t Pad_00[0x10];
    void** Data_10;
    std::int32_t Count_18;
};
static_assert(offsetof(HackAbilityChildListFields, Data_10) == 0x10);
static_assert(offsetof(HackAbilityChildListFields, Count_18) == 0x18);

struct HackAbilityChildFields {
    std::uint8_t Pad_00[0x298];
    void* Key_298;
};
static_assert(offsetof(HackAbilityChildFields, Key_298) == 0x298);

struct HackAbilityTargetFields {
    std::uint8_t Pad_00[0x110];
    HackAbilityChildListFields* List_110;
    std::uint8_t Pad_118[0x348 - 0x118];
    std::uint8_t Byte_348;  // 0xff marks an invalid target
};
static_assert(offsetof(HackAbilityTargetFields, List_110) == 0x110);
static_assert(offsetof(HackAbilityTargetFields, Byte_348) == 0x348);

// 0x140701ad0: HackAbilityClass slot 11. Original name unknown.
// Slot 10 of this is called with (this, target); the register rdx still holds
// target at that call. Slot 10 returns this+0x1f0 when target is valid, otherwise
// null. The function returns null when target is null or marked 0xff, when the
// slot-10 value is null, when target has no list at +0x110 or the count is below
// 1, or when a list entry is null (the search stops there). Otherwise it returns
// the first list entry whose +0x298 equals the slot-10 value.
void* HackAbilityClass_Find_List_Entry_Matching_Slot10(void* self, void* target) {
    if (target == nullptr || static_cast<HackAbilityTargetFields*>(target)->Byte_348 == 0xff) {
        return nullptr;
    }
    void* key = Call_Virtual_Slot<void*>(self, 0x50, target);
    if (key == nullptr) {
        return nullptr;
    }
    HackAbilityChildListFields* list = static_cast<HackAbilityTargetFields*>(target)->List_110;
    if (list == nullptr) {
        return nullptr;
    }
    for (std::int32_t i = 0; i < list->Count_18; ++i) {
        auto* entry = static_cast<HackAbilityChildFields*>(list->Data_10[i]);
        if (entry == nullptr) {
            return nullptr;
        }
        if (entry->Key_298 == key) {
            return entry;
        }
    }
    return nullptr;
}
REIMPL_REPLACE(0x140701ad0, leaf_eu::HackAbilityClass_Find_List_Entry_Matching_Slot10);

}  // namespace leaf_eu
