#pragma once
#include <cstdint>
namespace engine::modes {
void* Get_Galactic_Pathfinder();
void* Peek_Galactic_Pathfinder() noexcept;
void* Galactic_Pathfinder_Holder() noexcept;
void Destroy_Galactic_Pathfinder(void* self) noexcept;
void Release_Galactic_Pathfinder_Holder(void* self);
void* Delete_Galactic_Pathfinder_Holder(void* self,std::uint32_t flags);
void Reset_Galactic_Pathfinder_Holder() noexcept;
void Clear_Galactic_Pathfinder(void* owner);
bool Validate_Galactic_Path(void* ignored,const void* path);
void* Next_Galactic_Path_Record(void* owner);
std::uint64_t Galactic_Connection_Value(void* ignored,void* owner,std::uint64_t key);
void* Galactic_Search_Fallback_Scale() noexcept;
bool Galactic_Pathfinder_Has_Keyed_Member(void* owner,const void* identity,const void* member);
}
