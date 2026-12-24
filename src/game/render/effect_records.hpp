#pragma once
#include "game/statics/msvc_stl.hpp"
namespace engine::graphics {
struct Effect_Texture_Record {
    void* Reference; game_stl::String Name; std::uint64_t Value;
    std::int32_t Index; std::uint8_t Flags; std::uint8_t Padding[3];
};
static_assert(sizeof(Effect_Texture_Record)==0x38);
static_assert(offsetof(Effect_Texture_Record,Flags)==0x34);
struct Effect_Texture_Vector {
    void* Vtable; Effect_Texture_Record* Data; std::int32_t Count; std::uint32_t Capacity;
};
static_assert(sizeof(Effect_Texture_Vector)==0x18);
std::int32_t Find_Effect_Texture_Index(void* effect,const char* name);
void* Effect_Texture_Vector_Vtable() noexcept;
std::uintptr_t Destroy_Effect_Texture_Record(void* record);
void* Delete_Effect_Texture_Records(void* records,std::uint32_t flags);
void Clear_Effect_Texture_Vector(void* vector);
void Destroy_Effect_Texture_Vector(void* vector);
void Resize_Effect_Texture_Vector(void* vector,std::uint32_t capacity,std::uint8_t activate,std::uint8_t preserve);
void Clear_Effect_Bindings(void* effect);
}
