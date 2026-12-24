#pragma once
#include <windows.h>
#include "game/statics/msvc_stl.hpp"
namespace engine::graphics {
enum class Instance_Parameter_Kind { Float, Vector2, Vector3, Vector4, Texture, Int };
// Complete recovered five-method ABI; values retain their original field layout.
struct Instance_Parameter_Methods {
    void* (*Delete)(void*,std::uint32_t);
    void* (*Clone)(void*);
    std::int32_t (*Type)(void*);
    HRESULT (*Apply)(void*,void*);
    void (*Set)(void*,const void*);
};
static_assert(sizeof(Instance_Parameter_Methods)==40);
struct Instance_Parameter { const Instance_Parameter_Methods* Methods;void* Handle;std::uint32_t Hash,Reserved; };
struct Instance_Texture_Parameter { Instance_Parameter Base;void* Texture;game_stl::String Name; };
static_assert(sizeof(Instance_Parameter)==0x18);
static_assert(sizeof(Instance_Texture_Parameter)==0x40&&offsetof(Instance_Texture_Parameter,Name)==0x20);
const Instance_Parameter_Methods* Instance_Parameter_Table(Instance_Parameter_Kind kind) noexcept;
std::size_t Instance_Parameter_Size(Instance_Parameter_Kind kind) noexcept;
// Initializes caller-owned recovered storage. Texture owns a reference and name.
void Construct_Instance_Parameter(void* storage,Instance_Parameter_Kind kind,void* handle,const char* name);
Instance_Parameter* New_Instance_Parameter(Instance_Parameter_Kind kind,void* handle,const char* name,const void* value=nullptr);
void Create_Instance_Parameters(void* instance,std::uint8_t unique);
void* Clone_Instance_Parameter(void* object) noexcept;
void Set_Instance_Texture_Name(void* object,const char* name);
void Set_Instance_Texture(void* object,void* texture);
}
