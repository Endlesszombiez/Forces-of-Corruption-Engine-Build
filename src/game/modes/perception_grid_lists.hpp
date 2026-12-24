#pragma once
#include <cstdint>
namespace engine::modes {
enum class Perception_List_Kind {Entries,Objects};
void* Construct_Perception_List(void*,Perception_List_Kind) noexcept;
void* New_Perception_List(Perception_List_Kind);
void* Delete_Perception_Entry_List(void*,std::uint32_t);
void* Delete_Perception_Object_List(void*,std::uint32_t);
}
