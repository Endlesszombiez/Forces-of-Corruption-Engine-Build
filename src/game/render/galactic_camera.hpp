#pragma once
#include <cstdint>
#include <cstddef>
namespace engine::graphics {
struct Galactic_Camera_State {
 void** Vtable;float Current,Start[3];void* Camera;void* Focus;
 float Target[3],Scale,Time,Progress,Light;std::uint32_t Mode;
 std::uint8_t Dragging,Padding49[3];float Height,Angle;std::uint8_t Padding54[4];
 void* Callback;std::uint32_t Argument;std::uint8_t Padding64[4];
};
static_assert(sizeof(Galactic_Camera_State)==0x68 && offsetof(Galactic_Camera_State,Camera)==0x18 && offsetof(Galactic_Camera_State,Mode)==0x44 && offsetof(Galactic_Camera_State,Callback)==0x58);
void Pan_Galactic_View(void*,const float*);
void** Galactic_Camera_Table() noexcept;
void* Peek_Galactic_Camera() noexcept;
template<class T=void>T* Galactic_Camera() noexcept{return static_cast<T*>(Peek_Galactic_Camera());}
struct Galactic_Camera_Acquisition {void* Object=nullptr;std::uint64_t Generation=0;};
Galactic_Camera_Acquisition Acquire_Galactic_Camera();
void Release_Galactic_Camera_If(Galactic_Camera_Acquisition);
void Shutdown_Galactic_Camera();
// Retain incoming before releasing old; preserve old publication on failure.
std::uint32_t Replace_Galactic_Camera_Reference(void*& slot,void* replacement);
}
