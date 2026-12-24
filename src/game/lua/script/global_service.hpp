#pragma once
#include <cstdint>
namespace engine::lua {
void*& Global_Service_Script();
std::uint8_t& Global_Service_Enabled();
std::int32_t Initialize_Global_Service();
void Release_Global_Service();
}
