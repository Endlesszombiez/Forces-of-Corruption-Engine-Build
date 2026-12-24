#pragma once
#include <cstdint>

namespace leaf {
void Update_Detail_Tooltip_ACX(void* self, void* control); // 0x1402e0c20
void Update_Control_Help_ACX(void* self, void* control); // 0x1402e32f0
std::uint32_t Update_Encyclopedia_Help_ACX(); // 0x140037eb0
void Update_Mouse_Interface_ACX(void* self, std::int32_t time); // 0x14002ee40
}
