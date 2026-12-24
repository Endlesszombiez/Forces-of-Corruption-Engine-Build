#include "slot_flags.hpp"
// Slot state setter. Original name unknown.
#include <cstdint>

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_mf/leaf_api_mf.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"

// Stores `object` in slot `slot` through the original 0x140177c30, which reads
// only the slot and the object. Then records two channel values for the slot:
// channel 1 gets first*2+1 and channel 2 gets second*2+1, each through
// 0x140177b10. The flags are bytes; only the low 8 bits of each are used.
void Set_Slot_Object_Flags(std::int32_t slot, void* object, std::uint8_t first, std::uint8_t second) {
    leaf::Set_Texture_Cached_OV(slot, object);
    leaf::Cache_Sampler_State_MF(static_cast<std::uint32_t>(slot), 1,
                       static_cast<std::int32_t>(first) * 2 + 1);
    leaf::Cache_Sampler_State_MF(static_cast<std::uint32_t>(slot), 2,
                       static_cast<std::int32_t>(second) * 2 + 1);
}
REIMPL_REPLACE(0x14013d400, Set_Slot_Object_Flags);
