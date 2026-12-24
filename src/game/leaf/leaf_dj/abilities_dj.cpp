#include "game/ability/galactic_sabotage_runtime.hpp"
#include "game/ability/remove_corruption_runtime.hpp"
#include "core/hook.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>

namespace game {
// 0x14048c780 (ability/special_ability.cpp): the base constructor of the ability classes.
void* Construct_Special_Ability(void* self);
}  // namespace game

namespace leaf_dj {
namespace {

// Vtables of the ability classes (both vptrs are written by each constructor:
// the first at +0 and a secondary one at +8). The class names come from RTTI.
constexpr std::uintptr_t kGalacticSabotageVtable0 = 0x1408a3fb8;  // GalacticSabotageAbilityClass
constexpr std::uintptr_t kGalacticSabotageVtable8 = 0x1408a40c0;

// RemoveCorruptionAbilityClass fields set by its constructor; the base
// constructor 0x14048c780 runs first through the existing owned base.
struct RemoveCorruptionAbility {
    void* Vtable_00;
    void* Vtable_08;
    std::uint8_t Unknown10[0x168];
    std::int32_t Field_178;   // 1
    float Scale_17c;          // 1.0f
    float Field_180;          // 10.0f
};
static_assert(offsetof(RemoveCorruptionAbility, Vtable_08) == 0x08);
static_assert(offsetof(RemoveCorruptionAbility, Field_178) == 0x178);
static_assert(offsetof(RemoveCorruptionAbility, Scale_17c) == 0x17c);
static_assert(offsetof(RemoveCorruptionAbility, Field_180) == 0x180);

// GalacticSabotageAbilityClass fields set by its constructor.
struct GalacticSabotageAbility {
    void* Vtable_00;
    void* Vtable_08;
    std::uint8_t Unknown10[0x2c];
    std::int32_t Field_3c;      // 6
    std::uint16_t Field_40;     // 0x101
    std::uint8_t Unknown42[0x136];
    std::int32_t Field_178;     // 0
    std::uint8_t Flag_17c;      // 0
    std::uint8_t Unknown17d[0x3];
    std::int32_t Field_180;     // 0
    std::uint8_t Unknown184[0x8];
    std::int32_t Field_18c;     // 2.0f (raw bits 0x40000000)
};
static_assert(offsetof(GalacticSabotageAbility, Field_3c) == 0x3c);
static_assert(offsetof(GalacticSabotageAbility, Field_40) == 0x40);
static_assert(offsetof(GalacticSabotageAbility, Field_178) == 0x178);
static_assert(offsetof(GalacticSabotageAbility, Flag_17c) == 0x17c);
static_assert(offsetof(GalacticSabotageAbility, Field_180) == 0x180);
static_assert(offsetof(GalacticSabotageAbility, Field_18c) == 0x18c);

// Constructor for RemoveCorruptionAbilityClass: runs the base constructor,
// installs both vtables, sets the fields and returns the object.
RemoveCorruptionAbility* Construct_Remove_Corruption_Ability(RemoveCorruptionAbility* self) {
    game::Construct_Special_Ability(self);  // base constructor 0x14048c780
    self->Field_178 = 1;
    engine::abilities::Install_Remove_Corruption_Table(self);
    self->Scale_17c = std::bit_cast<float>(std::uint32_t{0x3f800000});  // 1.0f
    self->Field_180 = std::bit_cast<float>(std::uint32_t{0x41200000});  // 10.0f
    return self;
}
REIMPL_REPLACE(0x1405b1310, Construct_Remove_Corruption_Ability);

// Constructor for GalacticSabotageAbilityClass (same pattern as above).
GalacticSabotageAbility* Construct_Galactic_Sabotage_Ability(GalacticSabotageAbility* self) {
    game::Construct_Special_Ability(self);  // base constructor 0x14048c780
    self->Field_178 = 0;
    engine::abilities::Install_Galactic_Sabotage_Table(self);
    self->Flag_17c = 0;
    self->Field_180 = 0;
    self->Field_18c = 0x40000000;  // 2.0f as raw bits
    self->Field_40 = 0x101;
    self->Field_3c = 6;
    return self;
}
REIMPL_REPLACE(0x1405b1840, Construct_Galactic_Sabotage_Ability);

}  // namespace
void* Construct_Remove_Corruption(void* self) {return Construct_Remove_Corruption_Ability(static_cast<RemoveCorruptionAbility*>(self));}
void* Construct_Galactic_Sabotage(void* self) {return Construct_Galactic_Sabotage_Ability(static_cast<GalacticSabotageAbility*>(self));}
}  // namespace leaf_dj
