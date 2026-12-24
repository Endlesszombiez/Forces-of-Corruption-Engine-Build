// GameObjectClass setters and the tactical combatant creator (round go_c). Each
// function was checked against its disassembly (tools/disasm.py).

#include "game/gameobject/tactical_data.hpp"
#include "game/gameobject/go_c/go_c.hpp"

#include "game/statics/msvc_stl.hpp"
#include <bit>
#include <cstdint>

#include "core/hook.hpp"
#include "game/datapack/dp_b/gui_data_pack.hpp"
#include "game/datapack/dp_c/light_effect_data_pack.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/datapack/dp_f/special_ability_data_pack.hpp"
#include "game/gameobject/behavior_data.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"

namespace gameobject {

// 0x140390fc0: fills object +0xf0 (TacticalCombatantDataPackClass) on demand.
// Owned 0x1a0 storage; publish only after the recovered constructor succeeds.
// Freeing unpublished storage on exceptions improves the original ownership.
// Like every data-pack creator it returns the pack (existing or new, or null
// when the allocation fails); callers use the return value.
TacticalCombatantDataPackClass* Create_Tactical_Combatant_Data(GameObjectClass* object) {
    if (object->TacticalCombatantData != nullptr) {
        return object->TacticalCombatantData;
    }
    void* memory = game_stl::Game_New(0x1a0);
    if (memory != nullptr) {
        try {
            object->TacticalCombatantData = reinterpret_cast<TacticalCombatantDataPackClass*>(
                leaf::Construct_Tactical_Combatant_Data_QK(memory));
        } catch (...) { game_stl::Game_Delete(memory,0x1a0); throw; }
        return object->TacticalCombatantData;
    }
    object->TacticalCombatantData = nullptr;
    return nullptr;
}
REIMPL_REPLACE(0x140390fc0, Create_Tactical_Combatant_Data);

// 0x1403a87c0: GUI index of the object (GUIDataPackClass::Field_08, the pack at
// +0x1b0). -1 only updates an existing pack and never creates one. Any other
// value creates the pack through Create_Set_GUI_Index_Event_Data when it is
// missing, then stores the value. A failed allocation leaves the slot null and
// the store then faults, as the original does.
void Set_GUI_Index(GameObjectClass* object, std::int32_t index) {
    if (index == -1) {
        if (object->GUIData != nullptr) {
            object->GUIData->Field_08 = -1;
        }
        return;
    }
    if (object->GUIData == nullptr) {
        Create_Set_GUI_Index_Event_Data(object);
    }
    object->GUIData->Field_08 = index;
}
REIMPL_REPLACE(0x1403a87c0, Set_GUI_Index);

// 0x1403a8bc0: stores the int32 argument at light effect pack +0x2c (Value2C,
// object +0x1a8). No-op when the pack is absent.
void Set_Light_Effect_Value_2C(GameObjectClass* object, std::int32_t value) {
    LightEffectDataPackClass* data = object->LightEffectData;
    if (data != nullptr) {
        data->Value2C = value;
    }
}
REIMPL_REPLACE(0x1403a8bc0, Set_Light_Effect_Value_2C);

// 0x1403a92d0: stores one byte at special ability pack +0x98 (object +0x100).
// The field Value_98 is declared uint16; the original writes only its low
// byte, so this stores a byte through the same address. No-op when absent.
void Set_Special_Ability_Value_98(GameObjectClass* object, std::uint8_t value) {
    SpecialAbilityDataPackClass* data = object->SpecialAbilityData;
    if (data != nullptr) {
        *reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uint8_t*>(data) + 0x98) = value;
    }
}
REIMPL_REPLACE(0x1403a92d0, Set_Special_Ability_Value_98);

// 0x1403a8c90: the locomotor pack (object +0xa8) gets the float argument stored
// as its raw 32-bit pattern at +0x2a0 (the header calls it Value_2a0 uint32;
// the original stores a float), then the byte at +0x29c is set to 1. No-op when
// the pack is absent.
void Set_Locomotor_Value_2A0(GameObjectClass* object, float value) {
    LocomotorDataPackClass* data = object->LocomotorData;
    if (data != nullptr) {
        data->Value_2a0 = std::bit_cast<std::uint32_t>(value);
        data->Value_29c = 1;
    }
}
REIMPL_REPLACE(0x1403a8c90, Set_Locomotor_Value_2A0);

}  // namespace gameobject
