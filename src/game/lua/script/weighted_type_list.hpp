#pragma once
#include <cstdint>
namespace engine::lua {
const void* Weighted_Type_List_Type() noexcept;
void* Construct_Weighted_Type_List(void*);
void* New_Weighted_Type_List(std::uint32_t kind=0x813);
void* Delete_Weighted_Type_List(void*,std::uint32_t);
void Publish_Weighted_Type_List(void*);
bool Weighted_Type_List_Is_Special(void*,std::int32_t);
}
