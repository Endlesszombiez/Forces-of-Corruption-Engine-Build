// GameObjectClass leaf routines. Names are by use (original names unknown).
#include <cstdint>

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/datapack/dp_f/special_ability_data_pack.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/leaf/leaf_x/leaf_api_x.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_xk/leaf_api_xk.hpp"

namespace leaf_d {

// 1403a8f90. Writes the world position (+0x78, +0x7c, +0x80) from `position`.
// Without `refresh`, the write happens only when a component differs (a NaN
// component always counts as different, as ucomiss with jp does), and the
// object is then marked dirty (bit 0 of Flags3A1). A nonzero `refresh` always
// writes and then passes the object and the flag byte to 0x1403ac530 (not
// recovered; it rebuilds the object's transform state from its angles).
// Callers reach this with (object, position, false) and with true.
// Not registered: landing_behavior and debris_behavior forward to 0x1403a8f90
// through reimpl::call, which progress.py reports as a problem.
void Set_Position_Refresh_Impl(GameObjectClass* self, const float* position, std::uint8_t refresh) {
    if (refresh != 0 || self->PositionX != position[0] || self->PositionY != position[1] ||
        self->PositionZ != position[2]) {
        self->PositionX = position[0];
        self->PositionY = position[1];
        self->PositionZ = position[2];
        if (refresh != 0) {
            leaf::Update_Object_Transform_XK(self, refresh);
            return;
        }
        self->Flags3A1 |= 1;
    }
}

// 1403a9760. Returns a gate byte (zero-extended to 32 bits in the original,
// since the last path is movzx eax). Bit 1 of Flags3A0 forces 1. Otherwise the
// interface 4 object's 0x1404357d0 result is returned, then the interface 5
// object's 0x1404f4610 result (both called with (interface, object)). With no
// interface, the byte at +0x98 of the special-ability data pack (+0x100) is
// returned, or 0 without a pack. Callers use the result as a boolean. Original
// name unknown.
std::uint32_t Get_Object_Gate(GameObjectClass* self) {
    if ((self->Flags3A0 & 2) != 0) return 1;
    if (void* interface4 = self->Get_Interface(4)) {
        return static_cast<std::uint8_t>(leaf::All_Collected_Object_Gates_CA(reinterpret_cast<std::uintptr_t>(interface4), self));
    }
    if (void* interface5 = self->Get_Interface(5)) {
        return static_cast<std::uint8_t>(leaf::All_Pointer_Items_Pass_Predicate(interface5, self));
    }
    if (self->SpecialAbilityData == nullptr) return 0;
    // The byte at +0x98 is the low byte of Value_98 (uint16, little endian).
    return static_cast<std::uint8_t>(self->SpecialAbilityData->Value_98);
}

// 1403a9840. When the byte at +0x378 is not 0xff (the low byte of
// Unknown330[36], an int16 array of -1 in the constructor), passes `value` to
// 0x14042fb70 with the object's interface 0x46. Not registered: corrupt_systems_behavior
// forwards to 0x1403a9840 through reimpl::call.
void Set_Interface_46_Value_Impl(GameObjectClass* self, std::int32_t value) {
    if (static_cast<std::uint8_t>(self->Unknown330[36]) != 0xff) {
        if (void* interface46 = self->Get_Interface(0x46)) {
            leaf::Arm_Modified_Recharge_VV(interface46, value);
        }
    }
}

}  // namespace leaf_d

void leaf::Set_Position_Refresh(GameObjectClass* object, const float* position, std::uint8_t refresh) {
    leaf_d::Set_Position_Refresh_Impl(object, position, refresh);
}
void leaf::Set_Interface_46_Value(GameObjectClass* object, std::int32_t value) {
    leaf_d::Set_Interface_46_Value_Impl(object, value);
}

REIMPL_REPLACE(0x1403a9760, leaf_d::Get_Object_Gate);
REIMPL_REPLACE(0x1403a8f90, leaf::Set_Position_Refresh);
REIMPL_REPLACE(0x1403a9840, leaf::Set_Interface_46_Value);

// Untyped entry point for other groups (leaf_api.hpp).
std::uint32_t leaf::Get_Object_Gate(void* object) {
    return leaf_d::Get_Object_Gate(static_cast<GameObjectClass*>(object));
}
