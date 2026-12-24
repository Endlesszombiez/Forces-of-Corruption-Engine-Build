#pragma once
#include <cstdint>
namespace leaf {
void Populate_Object_Tooltip_AAO(void* self, void* object, std::uint8_t alternate); // 0x1402e2910
bool Select_Campaign_Planet_AAO(void* self, void* object, std::uint8_t delayed); // 0x1403de570
void Refresh_Campaign_Selection_AAO(void* self); // 0x1403e4660
}
