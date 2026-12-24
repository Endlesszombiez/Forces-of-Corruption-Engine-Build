// GameObjectClass accessors (round go_d). Each function was checked against
// its disassembly (tools/disasm.py); offsets without a named field are
// byte offsets with a comment.

#include "game/gameobject/go_d/go_d.hpp"

#include <cstdint>
#include <cstddef>

#include "core/hook.hpp"
#include "game/datapack/dp_c/selection_data_pack.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/io/dynamic_vector.hpp"

namespace gameobject {

// 0x1403a8f80: stores the second argument at object +0x2b0 (a linked object,
// read by Confuse). Callers pass a plain 0 as the pointer for "no link".
void Set_Linked_Object(GameObjectClass* object, GameObjectClass* linked) {
    object->Unknown2B0 = linked;
}
REIMPL_REPLACE(0x1403a8f80, Set_Linked_Object);

// 0x14039b070: true when the object has a selection pack (+0xb0) whose
// Flag38 byte is non-zero.
bool Is_Selection_Flag_Set(GameObjectClass* object) {
    SelectionDataPackClass* data = object->SelectionData;
    if (data == nullptr) {
        return false;
    }
    // Load copies this byte verbatim; normalize its representation as the original does.
    const auto* bytes = reinterpret_cast<const std::uint8_t*>(data);
    return bytes[offsetof(SelectionDataPackClass, Flag38)] != 0;
}
REIMPL_REPLACE(0x14039b070, Is_Selection_Flag_Set);

// 0x14039a320: byte at type record +0xd0 (type = object->Type, +0x298).
// When `masked` is true the byte is ANDed with the byte at +0xd1.
// The result is built with movzx eax, so it is returned as a zero-extended
// 32-bit value. A null type returns 0 (the original leaves the upper bits of
// eax as they were; they are cleared here).
std::uint32_t Get_Type_Flag_Byte(GameObjectClass* object, bool masked) {
    auto* type = static_cast<std::uint8_t*>(object->Type);
    if (type == nullptr) {
        return 0;
    }
    std::uint32_t value = type[0xd0];
    if (masked) {
        value &= type[0xd1];
    }
    return value;
}
REIMPL_REPLACE(0x14039a320, Get_Type_Flag_Byte);

// 0x14038ccf0: byte +0xd1 of the locomotor pack (object +0xa8). That byte is
// the high byte of LocomotorDataPackClass::Value_d0 (little endian). Returns
// 0 when the locomotor pack is absent.
std::uint32_t Get_Locomotor_Value_D0_High_Byte(GameObjectClass* object) {
    LocomotorDataPackClass* data = object->LocomotorData;
    if (data == nullptr) {
        return 0;
    }
    return static_cast<std::uint32_t>(data->Value_d0 >> 8);
}
REIMPL_REPLACE(0x14038ccf0, Get_Locomotor_Value_D0_High_Byte);

// 0x14038ecf0: special ability pack (object +0x100); true when the int32 at
// +0x378 of that pack is greater than zero (signed compare, setg).
bool Has_Special_Ability_Count_Positive(GameObjectClass* object) {
    auto* data = reinterpret_cast<std::uint8_t*>(object->SpecialAbilityData);
    if (data == nullptr) {
        return false;
    }
    return 0 < *reinterpret_cast<std::int32_t*>(data + 0x378);
}
REIMPL_REPLACE(0x14038ecf0, Has_Special_Ability_Count_Positive);

// 0x1403956a0: object +0x2a0 is a sub-record X (field name unknown). -1 when
// X is null or X+0xb8 is null; otherwise the int32 at X+0xc4 (the original
// tail-jumps to 0x140264840 with the same logic).
std::int32_t Get_Unknown2A0_Int_Or_Minus_One(GameObjectClass* object) {
    auto* record = static_cast<std::uint8_t*>(object->Unknown2A0);
    if (record == nullptr) {
        return -1;
    }
    if (*reinterpret_cast<void**>(record + 0xb8) == nullptr) {
        return -1;
    }
    return *reinterpret_cast<std::int32_t*>(record + 0xc4);
}
REIMPL_REPLACE(0x1403956a0, Get_Unknown2A0_Int_Or_Minus_One);

// 0x140395550: same record X as above. -1.0f when X is null or X+0xb8 is
// null (0x1402647a0 returns the same -1.0f constant); otherwise the float
// at X+0xd0.
float Get_Unknown2A0_Float_Or_Minus_One(GameObjectClass* object) {
    auto* record = static_cast<std::uint8_t*>(object->Unknown2A0);
    if (record == nullptr) {
        return -1.0f;
    }
    if (*reinterpret_cast<void**>(record + 0xb8) == nullptr) {
        return -1.0f;
    }
    return *reinterpret_cast<float*>(record + 0xd0);
}
REIMPL_REPLACE(0x140395550, Get_Unknown2A0_Float_Or_Minus_One);

// 0x1403a7b70: writes `value` to record X+0xd4 where X = object +0x2a0.
// Skipped when object flags3A0 bit 0x08 is set and `force` is false.
void Set_Unknown2A0_Value_D4(GameObjectClass* object, float value, std::uint8_t force) {
    if ((object->Flags3A0 & 0x08) != 0 && !force) {
        return;
    }
    auto* record = static_cast<std::uint8_t*>(object->Unknown2A0);
    if (record == nullptr) {
        return;
    }
    *reinterpret_cast<float*>(record + 0xd4) = value;
}
REIMPL_REPLACE(0x1403a7b70, Set_Unknown2A0_Value_D4);

// 0x140393b20: for each hard point in object +0x2d0 (DynamicVectorClass of
// hard point pointers), if the int at (hard point +0x20)+0x48 minus 5 is
// unsigned <= 5 (kinds 5..10), sets the byte at hard point +0x6c to 1.
// Hard point fields are not declared yet, hence the byte offsets.
void Mark_Hard_Points_Kind_Range(GameObjectClass* object) {
    auto* points = static_cast<DynamicVectorClass<std::uint8_t*>*>(object->HardPoints);
    if (points == nullptr) {
        return;
    }
    int count = points->Count();
    for (int i = 0; i < count; ++i) {
        std::uint8_t* hard_point = points->Vector[i];
        auto* info = *reinterpret_cast<std::uint8_t**>(hard_point + 0x20);
        std::uint32_t kind = static_cast<std::uint32_t>(*reinterpret_cast<std::int32_t*>(info + 0x48));
        if (kind - 5U < 6U) {
            hard_point[0x6c] = 1;
        }
    }
}
REIMPL_REPLACE(0x140393b20, Mark_Hard_Points_Kind_Range);

}  // namespace gameobject
