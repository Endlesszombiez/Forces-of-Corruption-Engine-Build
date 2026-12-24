#pragma once
#include <cstdint>
namespace engine::saves {
using Save_Command_Callback=void(*)(std::int32_t,void*);
using Invasion_Save_Callback=void(*)();
Save_Command_Callback& Save_Command_Handler() noexcept;
Invasion_Save_Callback& Invasion_Save_Handler() noexcept;
void Initialize_Command_Callbacks() noexcept;
}
