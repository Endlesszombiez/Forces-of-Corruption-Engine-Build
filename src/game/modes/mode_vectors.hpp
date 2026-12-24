#pragma once
#include <cstdint>
namespace engine::modes {
enum class Vector_Kind { Indices, Positions, Delayed_Events, Objectives, Object_Pointers, Object_Groups, Strings, Bomber_States, Player_Runs };
// Complete one-slot deleting tables. Does not initialize count/storage fields.
void Install_Vector_Table(void* self,Vector_Kind kind) noexcept;
void Destroy_Player_Runs(void* self);
void Destroy_Bomber_States(void* self);
void Destroy_Indices(void* self);
void Destroy_Positions(void* self);
void Destroy_Delayed_Events(void* self);
void Destroy_Objectives(void* self);
void Destroy_Object_Groups(void* self);
void* Delete_Object_Pointers(void* self,std::uint32_t flags);
}
