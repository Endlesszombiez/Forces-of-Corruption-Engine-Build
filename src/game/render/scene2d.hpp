#pragma once
#include "camera_object.hpp"
#include "game/io/dynamic_vector.hpp"
namespace engine::graphics {
struct Scene2D {void** Vtable;float Time;std::uint8_t Padding[4];DynamicVectorClass<void*> Layers[6];Camera_Object* Camera;};
static_assert(sizeof(Scene2D)==0xa8 && offsetof(Scene2D,Layers)==0x10 && offsetof(Scene2D,Camera)==0xa0);
void* Construct_Scene2D(void*);
void* Delete_Scene2D(void*,std::uint32_t);
std::uintptr_t Clear_Scene2D(void*);
void Update_Scene2D(void*,float);
void Draw_Scene2D(void*);
}
