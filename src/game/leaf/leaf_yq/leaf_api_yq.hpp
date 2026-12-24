#pragma once
#include <cstdint>
namespace leaf {
void** Invoke_Script_Callback_YQ(void* self, void** result, void* callback, void* arguments, std::uint8_t map); // 0x140243640
void Shutdown_Script_YQ(void* self); // 0x1402488e0
void Purge_Stale_Scripts_YQ(void* self); // 0x1402479a0
std::uint32_t Save_Script_Value_YQ(void* writer, void* value, void* script); // 0x14024b650
}
