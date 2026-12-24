#include "game/ui/tooltip.hpp"
// Small GameObjectClass accessors recovered in go_b. Each one reads or writes a
// named field of GameObjectClass or of one of its data packs.
#include "game/gameobject/go_b/go_b.hpp"

#include <cstring>
#include <iterator>

#include "core/hook.hpp"
#include "game/collision/collision_common.hpp"
#include "game/datapack/dp_c/light_effect_data_pack.hpp"
#include "game/datapack/dp_f/special_ability_data_pack.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_t/leaf_api_t.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"

namespace gameobject {

// 0x140395b00. movsx eax, byte ptr [rcx + 0x288]: the signed low byte of the
// 16-bit Unknown288 field (0x100 at construction, so the byte starts at 0).
std::int32_t Get_Byte_288_Signed(GameObjectClass* object) {
    return static_cast<std::int32_t>(static_cast<std::int8_t>(object->Unknown288));
}
REIMPL_REPLACE(0x140395b00, Get_Byte_288_Signed);

// 0x1403a52e0. The original stores rdx unchanged; no other side effects.
void Set_Mode(GameObjectClass* object, void* mode) {
    object->Mode = mode;
}
REIMPL_REPLACE(0x1403a52e0, Set_Mode);

// 0x1403963f0. The marker byte at +0x335 is the high byte of Unknown330[2]
// (Unknown330 is an int16 array starting at +0x330). The original loops over
// Unknown2B0 without a visited set, so a cyclic link chain never ends; kept.
GameObjectClass* Find_Chain_Object_With_Marker(GameObjectClass* object) {
    while (object != nullptr) {
        // 0x1403963fc returns on JNE. A missing planet marker (0xff)
        // means a building, passenger or fleet must follow its parent.
        if (static_cast<std::uint8_t>(object->Unknown330[2] >> 8) != 0xff)
            return object;
        object = object->Unknown2B0;
    }
    return nullptr;
}
REIMPL_REPLACE(0x1403963f0, Find_Chain_Object_With_Marker);

// 0x14039b1a0. The byte at +0x348 is the low byte of Unknown330[12]. Returns
// a real bool (mov al, 1 / xor al, al).
bool Has_Link_Object_With_Byte_348(GameObjectClass* object) {
    GameObjectClass* linked = object->Unknown2B0;
    if (linked == nullptr) {
        return false;
    }
    return static_cast<std::uint8_t>(linked->Unknown330[12]) != 0xff;
}
REIMPL_REPLACE(0x14039b1a0, Has_Link_Object_With_Byte_348);

// 0x1403a44f0. movzx eax, byte ptr [SpecialAbilityData + 0x99]. The byte is the
// high byte of the 16-bit Value_98 field. Returns 0 when there is no data.
std::uint32_t Get_Special_Ability_Byte_99(GameObjectClass* object) {
    SpecialAbilityDataPackClass* data = object->SpecialAbilityData;
    if (data == nullptr) {
        return 0;
    }
    return static_cast<std::uint8_t>(data->Value_98 >> 8);
}
REIMPL_REPLACE(0x1403a44f0, Get_Special_Ability_Byte_99);

// 0x1403a8ba0. movss [LightEffectData + 0x24], xmm1. The field is declared as an
// int32 chunk in the datapack header, but the original stores the bits of a
// float there; memcpy writes the same 4 bytes.
void Set_Light_Effect_Float_24(GameObjectClass* object, float value) {
    LightEffectDataPackClass* data = object->LightEffectData;
    if (data != nullptr) {
        std::memcpy(&data->Value24, &value, sizeof value);
    }
}
REIMPL_REPLACE(0x1403a8ba0, Set_Light_Effect_Float_24);

// 0x1403ac0c0. The slot at LightEffect+0x30 is a 64-bit object reference that
// the original hands to 0x140391310 (GameObjectClass destruction, flag true).
void Release_Light_Effect_Object(GameObjectClass* object) {
    LightEffectDataPackClass* data = object->LightEffectData;
    if (data != nullptr && data->Value30 != 0) {
        leaf::Destroy_Object_ZI(reinterpret_cast<GameObjectClass*>(data->Value30), true);
        data->Value30 = 0;
    }
}
REIMPL_REPLACE(0x1403ac0c0, Release_Light_Effect_Object);

// 0x1403a86d0. comiss order: 0 > x gives 0; x > 1 gives 1; otherwise x (so NaN
// stays NaN). The result is stored as float bits in the uint64 field +0x88.
void Set_Special_Ability_Float_88_Clamped(GameObjectClass* object, float value) {
    float clamped;
    if (0.0f > value) {
        clamped = 0.0f;
    } else if (value > 1.0f) {
        clamped = 1.0f;
    } else {
        clamped = value;
    }
    SpecialAbilityDataPackClass* data = object->SpecialAbilityData;
    if (data != nullptr) {
        std::memcpy(&data->Value_88, &clamped, sizeof clamped);
    }
}
REIMPL_REPLACE(0x1403a86d0, Set_Special_Ability_Float_88_Clamped);

// Check both ability bindings before a weapon or hardpoint fires. Missing
// bindings resolve to slot zero. An invalid mod index must not address memory
// beyond this object's 77 runtime slots.
bool Check_Type_Slots(GameObjectClass* object, std::int32_t value) {
    if (!object || !object->Type) return false;
    for (int binding=0; binding<2; ++binding) {
        const auto index=collision::Type_Behavior_Index(object->Type,binding);
        if (index>=std::size(object->Slots)) return false;
        const auto& slot=object->Slots[index];
        if (!slot.Value || !static_cast<std::uint8_t>(slot.Flags)) continue;
        if (!(leaf::Byte_Table_Lookup_Or_One(reinterpret_cast<void*>(slot.Value),value)&1))
            return false;
    }
    return true;
}
REIMPL_REPLACE(0x140397f60, Check_Type_Slots);

// 0x1403a8ad0. Unknown5C holds a float here; the compare and clamp follow the
// asm operand order (maxss/minss), so NaN values pass through the same way.
void Update_Scaled_Unknown5C(GameObjectClass* object, float scale) {
    float base = static_cast<float>(leaf::Get_Modified_Speed_RJ(object->Type, object));
    float old_value;
    std::memcpy(&old_value, &object->Unknown5C, sizeof old_value);
    float product = base * scale;
    float upper = (0.0f > product) ? 0.0f : product;
    float value = (base < upper) ? base : upper;
    std::memcpy(&object->Unknown5C, &value, sizeof value);
    if (old_value != value &&
        object->Unknown50 == *engine::ui::Tooltip_Field<std::int32_t>()) {
        object->Flags3A0 |= 1;
    }
    static_cast<std::uint64_t>(leaf::Get_Speed_Fraction_RN(object));
}
REIMPL_REPLACE(0x1403a8ad0, Update_Scaled_Unknown5C);

// 0x1403a8bd0. The destroy path is the datapack destructor (0x1404ee450)
// followed by sized operator delete of 0x40 bytes, as in the original.
void Set_Light_Effect_State(GameObjectClass* object, std::int32_t state) {
    if (state == 0) {
        LightEffectDataPackClass* data = object->LightEffectData;
        if (data == nullptr) {
            return;
        }
        if (data->Value30 == 0 && data->Object == nullptr) {
            data->~LightEffectDataPackClass();
            ::operator delete(data, 0x40);
            object->LightEffectData = nullptr;
            return;
        }
        data->Value08 = 0;
        return;
    }
    if (object->LightEffectData == nullptr) {
        void* memory = ::operator new(0x40);
        object->LightEffectData = (memory != nullptr) ? ::new (memory) LightEffectDataPackClass() : nullptr;
    }
    object->LightEffectData->Value08 = state;
}
REIMPL_REPLACE(0x1403a8bd0, Set_Light_Effect_State);

}  // namespace gameobject
