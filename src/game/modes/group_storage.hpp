#pragma once
#include <cstdint>
namespace engine::modes {
// Same production insertion path; runtime supplies the actual object destruction
// entry. The callback is reached only when a duplicate has a live stack state.
using Destroy_Group_Object=void(*)(void*,std::uint8_t);
bool Register_Group_Object(void* mode,void* object,Destroy_Group_Object destroy);
void Reset_Mode_Groups_For_Load(void* groups,std::int32_t count);
}
