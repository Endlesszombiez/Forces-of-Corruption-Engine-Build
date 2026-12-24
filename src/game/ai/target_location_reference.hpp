#pragma once
#include <cstdint>
namespace engine::ai {
void* Construct_Target_Location_Reference(void* self,void* borrowed_owner);
void* New_Target_Location_Reference(void* borrowed_owner,void* target);
void* Delete_Target_Location_Reference(void* self,std::uint32_t flags);
void* Delete_Target_Location_Listener(void* listener,std::uint32_t flags);
}
