#pragma once
#include <cstdint>
namespace engine::lua {
const void* Story_Event_Wrapper_Type() noexcept;
void* Construct_Story_Event_Value(void*);
void* New_Story_Event_Value(void* event,void* script);
void* Delete_Story_Event_Value(void*,std::uint32_t flags);
}
