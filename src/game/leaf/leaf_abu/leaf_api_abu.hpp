#pragma once
#include <cstdint>

namespace leaf {
void Update_Dialog_Tooltip_ABU(void* self, std::uint32_t ticks); // 0x1401c8420
void Create_Object_Ground_Displays_ABU(void* self, void* object, std::int32_t player); // 0x1403c1f90
bool Handle_Console_Character_ABU(void* self, std::int16_t character); // 0x14007e920
void Dispatch_Special_Choice_Callback_ABU(void* widget); // 0x140347720
}
