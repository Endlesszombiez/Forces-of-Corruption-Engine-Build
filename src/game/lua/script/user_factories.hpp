#pragma once
#include <cstdint>
namespace engine::lua {
void Register_User_Value_Factory(std::uint32_t,void*);
void* Create_Registered_User_Value(std::uint32_t);
}
