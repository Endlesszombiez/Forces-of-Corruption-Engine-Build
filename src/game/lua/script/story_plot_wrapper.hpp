#pragma once
#include <cstdint>
namespace engine::lua {
const void* Story_Plot_Wrapper_Type() noexcept;
void* Construct_Story_Plot_Value(void*);
void* New_Story_Plot_Value(void* plot,void* script);
void* Delete_Story_Plot_Value(void*,std::uint32_t flags);
}
