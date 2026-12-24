#pragma once
#include <cstdint>

namespace leaf {
void Handle_Disconnect_Dialog_ACC(void* event); // 0x14009bba0
void Update_Object_Registry_ACC(void* self, std::uint32_t frame); // 0x1402be640
bool Handle_Console_Key_ACC(void* self, std::uint32_t key, std::int32_t state); // 0x14007d500
void* Delete_AI_Goal_System_ACC(void* self, std::uint32_t flags); // 0x1406c7b60
void Reload_Object_Types_On_Accept_ACC(std::int32_t result); // 0x140065ca0
}
