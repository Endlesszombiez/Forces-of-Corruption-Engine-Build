#pragma once
#include <cstdint>
namespace engine::ai {
void Install_Zone_Reachability_Table(void* self) noexcept;
void Install_Region_Target_Table(void* self) noexcept;
void* Construct_Region_Target(void* self,void* borrowed_owner);
void* New_Region_Target(void* borrowed_owner,const std::uint32_t* position,std::int32_t region);
void* Delete_Region_Target(void* self,std::uint32_t flags);
}
