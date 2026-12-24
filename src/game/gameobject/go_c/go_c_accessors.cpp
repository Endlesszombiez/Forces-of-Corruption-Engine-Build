#include "game/config/game_constants.hpp"
// GameObjectClass accessors (round go_c). Each function was checked against
// its disassembly (tools/disasm.py). Type records (GameObjectTypeClass),
// special ability / locomotor fields and hard point records are not declared
// yet, so their offsets are byte offsets with a comment.

#include "game/gameobject/go_c/go_c.hpp"

#include <cstdint>

#include "core/hook.hpp"
#include "game/datapack/dp_f/special_ability_data_pack.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/io/dynamic_vector.hpp"

namespace gameobject {

// 0x140398440: writes three position components and returns out.
// Preserve the recovered load/store order when output overlaps object or type.
float* Get_Position_With_Type_Offset(GameObjectClass* object, float* out) {
    auto* type = static_cast<std::uint8_t*>(object->Type);
    out[1] = object->PositionY;
    const float height = *reinterpret_cast<float*>(type + 0x4dc);
    const float x = object->PositionX;
    const float z = height + object->PositionZ;
    out[0] = x;
    out[2] = z;
    return out;
}
REIMPL_REPLACE(0x140398440, Get_Position_With_Type_Offset);

// 0x14039a600: true when the type record bytes +0x13 or +0x14 are non-zero.
// A null type returns false.
bool Has_Type_Flags_13_14(GameObjectClass* object) {
    auto* type = static_cast<std::uint8_t*>(object->Type);
    if (type == nullptr) {
        return false;
    }
    return type[0x14] != 0 || type[0x13] != 0;
}
REIMPL_REPLACE(0x14039a600, Has_Type_Flags_13_14);

// 0x14039ae20: byte +0x28d of the locomotor pack (object +0xa8). The code is
// movzx eax, so the result is a zero-extended 32-bit value. Returns 0 when the
// pack is absent.
std::uint32_t Get_Locomotor_Byte_28D(GameObjectClass* object) {
    auto* data = reinterpret_cast<std::uint8_t*>(object->LocomotorData);
    if (data == nullptr) {
        return 0;
    }
    return data[0x28d];
}
REIMPL_REPLACE(0x14039ae20, Get_Locomotor_Byte_28D);

// 0x140395830: float at special ability pack +0x8c (object +0x100). Returns
// +0.0f when the pack is absent (the original returns through xmm0).
float Get_Special_Ability_Value_8C(GameObjectClass* object) {
    SpecialAbilityDataPackClass* data = object->SpecialAbilityData;
    if (data == nullptr) {
        return 0.0f;
    }
    return *reinterpret_cast<float*>(reinterpret_cast<std::uint8_t*>(data) + 0x8c);
}
REIMPL_REPLACE(0x140395830, Get_Special_Ability_Value_8C);

// 0x1403978e0: float at special ability pack +0x94 (object +0x100). Returns
// +0.0f when the pack is absent.
float Get_Special_Ability_Value_94(GameObjectClass* object) {
    SpecialAbilityDataPackClass* data = object->SpecialAbilityData;
    if (data == nullptr) {
        return 0.0f;
    }
    return *reinterpret_cast<float*>(reinterpret_cast<std::uint8_t*>(data) + 0x94);
}
REIMPL_REPLACE(0x1403978e0, Get_Special_Ability_Value_94);

// 0x1403972a0: float at type record +0x3c8, raised to the constant at
// 0x140b16c90 (movss then maxss). maxss returns its second operand when the
// comparison is unordered, so the NaN case returns the constant.
float Get_Type_Value_3C8_Clamped_Floor(GameObjectClass* object) {
    auto* type = static_cast<std::uint8_t*>(object->Type);
    float value = *reinterpret_cast<float*>(type + 0x3c8);
    float floor = *engine::config::Game_Constants_Field<float,0x1490>();
    return value > floor ? value : floor;
}
REIMPL_REPLACE(0x1403972a0, Get_Type_Value_3C8_Clamped_Floor);

// 0x140394e60: the first hard point (object +0x2d0) whose info object (hard
// point +0x20) has the byte +0x50 equal to 1, or null. A null hard point is
// tested as a no-match (not dereferenced).
std::uint8_t* Find_First_Hard_Point_Flag_50(GameObjectClass* object) {
    auto* points = static_cast<DynamicVectorClass<std::uint8_t*>*>(object->HardPoints);
    if (points == nullptr) {
        return nullptr;
    }
    int active = points->Count();
    for (int i = 0; i < active; ++i) {
        std::uint8_t* hard_point = points->Vector[i];
        if (hard_point != nullptr) {
            std::uint8_t* info = *reinterpret_cast<std::uint8_t**>(hard_point + 0x20);
            if (info[0x50] == 1) {
                return hard_point;
            }
        }
    }
    return nullptr;
}
REIMPL_REPLACE(0x140394e60, Find_First_Hard_Point_Flag_50);

// 0x140395af0: pointer table at object +0x278 (Unknown278, which points at
// Unknown280 at construction). Entries are 8-byte pointers indexed by a signed
// byte; no bounds check (the count byte is at +0x288).
void* Get_Pointer_Table_Entry(GameObjectClass* object, std::int8_t index) {
    auto** table = reinterpret_cast<void**>(object->Unknown278);
    return table[index];
}
REIMPL_REPLACE(0x140395af0, Get_Pointer_Table_Entry);

// 0x14038dff0: counts the hard points (object +0x2d0, a DynamicVectorClass of
// hard point pointers) whose info object (hard point +0x20) has the byte +0x4d
// equal to 1. A null hard point is skipped.
int Count_Hard_Points_With_Flag_4D(GameObjectClass* object) {
    auto* points = static_cast<DynamicVectorClass<std::uint8_t*>*>(object->HardPoints);
    if (points == nullptr) {
        return 0;
    }
    int count = 0;
    int active = points->Count();
    for (int i = 0; i < active; ++i) {
        std::uint8_t* hard_point = points->Vector[i];
        if (hard_point == nullptr) {
            continue;
        }
        std::uint8_t* info = *reinterpret_cast<std::uint8_t**>(hard_point + 0x20);
        if (info[0x4d] == 1) {
            ++count;
        }
    }
    return count;
}
REIMPL_REPLACE(0x14038dff0, Count_Hard_Points_With_Flag_4D);

// 0x140397b00: counts the hard points whose info object (+0x20) has the
// uint32 kind at +0x48 equal to kind. Kinds above 12 return 0. There is no
// null check on the hard point or its info object (the original crashes on
// them too).
int Count_Hard_Points_Of_Kind(GameObjectClass* object, std::uint32_t kind) {
    if (kind > 0xc) {
        return 0;
    }
    auto* points = static_cast<DynamicVectorClass<std::uint8_t*>*>(object->HardPoints);
    if (points == nullptr) {
        return 0;
    }
    int matches = 0;
    int active = points->Count();
    for (int i = 0; i < active; ++i) {
        std::uint8_t* hard_point = points->Vector[i];
        std::uint8_t* info = *reinterpret_cast<std::uint8_t**>(hard_point + 0x20);
        if (*reinterpret_cast<std::uint32_t*>(info + 0x48) == kind) {
            ++matches;
        }
    }
    return matches;
}
REIMPL_REPLACE(0x140397b00, Count_Hard_Points_Of_Kind);

// 0x140397c10: like Count_Hard_Points_Of_Kind, with two more tests per hard
// point. It counts a match when kind equals and either the info object is
// not flagged (+0x4d != 1) or the hard point float +0x28 is not <= 0 (the
// comparison is 0.0f >= value, so NaN counts), AND the hard point byte +0x6e
// is zero. The original unrolls the loop by four; the result is the same as a
// single loop over every hard point.
int Count_Eligible_Hard_Points_Of_Kind(GameObjectClass* object, std::uint32_t kind) {
    if (kind > 0xc) {
        return 0;
    }
    auto* points = static_cast<DynamicVectorClass<std::uint8_t*>*>(object->HardPoints);
    if (points == nullptr) {
        return 0;
    }
    int matches = 0;
    int active = points->Count();
    for (int i = 0; i < active; ++i) {
        std::uint8_t* hard_point = points->Vector[i];
        std::uint8_t* info = *reinterpret_cast<std::uint8_t**>(hard_point + 0x20);
        if (*reinterpret_cast<std::uint32_t*>(info + 0x48) != kind) {
            continue;
        }
        bool passes_flag = info == nullptr || info[0x4d] != 1 ||
                           !(0.0f >= *reinterpret_cast<float*>(hard_point + 0x28));
        if (passes_flag && hard_point[0x6e] == 0) {
            ++matches;
        }
    }
    return matches;
}
REIMPL_REPLACE(0x140397c10, Count_Eligible_Hard_Points_Of_Kind);

}  // namespace gameobject
