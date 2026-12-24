#include "game/players/registry_access.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/leaf/sum_of_squares_sqrt.hpp"

#include <cstring>

#include "core/hook.hpp"
#include "game/datapack/dp_c/light_effect_data_pack.hpp"
#include "game/datapack/dp_c/selection_data_pack.hpp"
#include "game/datapack/dp_e/transport_data_pack.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/datapack/dp_f/special_ability_data_pack.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/leaf/leaf_api.hpp"

namespace gameobject {

// 0x140393970: clears byte +0x3b9 (the high byte of Unknown3B8). Callers
// test that byte against 1 (0x1403a7bd0), so the low byte is kept.
void Clear_Unknown3B9(GameObjectClass* object) {
    object->Unknown3B8 = static_cast<std::uint16_t>(object->Unknown3B8 & 0x00ffu);
}
REIMPL_REPLACE(0x140393970, Clear_Unknown3B9);

// 0x140397bf0: TransportDataPackClass +0x08 (its GameObjectVectorClass), or
// null when the object has no transport data.
GameObjectVectorClass* Get_Transport_Objects(GameObjectClass* object) {
    TransportDataPackClass* data = object->TransportData;
    if (data == nullptr) {
        return nullptr;
    }
    return &data->Objects;
}
REIMPL_REPLACE(0x140397bf0, Get_Transport_Objects);

// 0x14038f8b0: when the locomotor data exists, clears its byte at +0x29c and
// dword at +0x2a0. The original writes no other field.
void Reset_Locomotor_29C_2A0(GameObjectClass* object) {
    LocomotorDataPackClass* data = object->LocomotorData;
    if (data != nullptr) {
        data->Value_29c = 0;
        data->Value_2a0 = 0;
    }
}
REIMPL_REPLACE(0x14038f8b0, Reset_Locomotor_29C_2A0);

// 0x14038f8d0: resets the locomotor state. The original writes the 8-byte
// value 0xffff at +0x294, which sets Value_294 to 0xffff and Float_298 to
// +0.0f (all zero bits), then the byte at +0x28e to 0.
void Reset_Locomotor_State(GameObjectClass* object) {
    LocomotorDataPackClass* data = object->LocomotorData;
    if (data != nullptr) {
        data->Value_290 = -1;
        data->Value_294 = 0xffff;
        data->Float_298 = 0.0f;
        data->Value_28e = 0;
    }
}
REIMPL_REPLACE(0x14038f8d0, Reset_Locomotor_State);

// 0x1403a8e20: sets the locomotor state triple and the byte at +0x28e to 1.
void Set_Locomotor_State(GameObjectClass* object, std::int32_t value_290, std::uint32_t value_294, float float_298) {
    LocomotorDataPackClass* data = object->LocomotorData;
    if (data != nullptr) {
        data->Float_298 = float_298;
        data->Value_290 = value_290;
        data->Value_294 = value_294;
        data->Value_28e = 1;
    }
}
REIMPL_REPLACE(0x1403a8e20, Set_Locomotor_State);

// 0x1403971f0: outputs the locomotor state. Unless the special-ability data
// exists with its dword at +0x2cc nonzero, the values come from the locomotor
// data (outputs left untouched when it is absent). Otherwise the fixed values
// 0x68, 0xffff and 1.0f are written. Each output pointer may be null.
void Get_Locomotor_State(GameObjectClass* object, std::int32_t* value_290, std::uint32_t* value_294, float* float_298) {
    SpecialAbilityDataPackClass* special = object->SpecialAbilityData;
    if (special == nullptr || special->Value_2cc[0] == 0) {
        LocomotorDataPackClass* data = object->LocomotorData;
        if (data == nullptr) {
            return;
        }
        if (value_290 != nullptr) {
            *value_290 = data->Value_290;
        }
        if (value_294 != nullptr) {
            *value_294 = data->Value_294;
        }
        if (float_298 != nullptr) {
            *float_298 = data->Float_298;
        }
        return;
    }
    if (value_290 != nullptr) {
        *value_290 = 0x68;
    }
    if (value_294 != nullptr) {
        *value_294 = 0xffff;
    }
    if (float_298 != nullptr) {
        *float_298 = 1.0f;
    }
}
REIMPL_REPLACE(0x1403971f0, Get_Locomotor_State);

// 0x140396830: SpecialAbilityDataPackClass +0x90, read as a float (its low
// four bytes; the field is declared as a qword by the datapack header). 0.0f
// when the object has no special-ability data.
float Get_Special_Ability_Float_90(GameObjectClass* object) {
    SpecialAbilityDataPackClass* data = object->SpecialAbilityData;
    if (data == nullptr) {
        return 0.0f;
    }
    float value;
    std::memcpy(&value, &data->Value_90, sizeof value);
    return value;
}
REIMPL_REPLACE(0x140396830, Get_Special_Ability_Float_90);

// 0x140396520: distance from the object's position to a point (x, y, z).
// The squared distance is summed in x, y, z order and passed to the CRT
// sqrtf (0x140776d48), which returns in xmm0.
float Distance_To_Point(GameObjectClass* object, const float* point) {
    const float dx = object->PositionX - point[0];
    const float dy = object->PositionY - point[1];
    const float dz = object->PositionZ - point[2];
    const float sum = dx * dx + dy * dy + dz * dz;
    return leaf_math::Sqrt_Sum_Of_Squares( sum);
}
REIMPL_REPLACE(0x140396520, Distance_To_Point);

// 0x14039b090: SelectionDataPackClass::Flag08 (false without selection data).
bool Has_Selection_Flag(GameObjectClass* object) {
    SelectionDataPackClass* data = object->SelectionData;
    return data != nullptr && data->Flag08;
}
REIMPL_REPLACE(0x14039b090, Has_Selection_Flag);

// 0x14039b020: the object's OwnerIndex equals the local player id
// (0x140294a70 with the player list at 0x140a16fd0).
bool Is_Owned_By_Local_Player(GameObjectClass* object) {
    const std::int32_t local = static_cast<std::int32_t>(leaf::Current_Pointer_Field_4C(::players::Primary_Field<void>()));
    return object->OwnerIndex == local;
}
REIMPL_REPLACE(0x14039b020, Is_Owned_By_Local_Player);

// 0x1403a8b70: copies three dwords into LightEffectDataPackClass chunk 1
// (Value0C, Value10, Value14). Nothing happens without light-effect data.
void Set_Light_Effect_Chunk1(GameObjectClass* object, const std::int32_t* values) {
    LightEffectDataPackClass* data = object->LightEffectData;
    if (data != nullptr) {
        data->Value0C = values[0];
        data->Value10 = values[1];
        data->Value14 = values[2];
    }
}
REIMPL_REPLACE(0x1403a8b70, Set_Light_Effect_Chunk1);

}  // namespace gameobject
