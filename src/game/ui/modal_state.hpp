#pragma once
#include <cstddef>
#include <cstdint>
namespace engine::ui {
void* Modal_State_Pointer() noexcept;
template<class T=void> T* Modal_State() noexcept {return static_cast<T*>(Modal_State_Pointer());}
template<class T,std::size_t Offset> T* Modal_Field() noexcept {
 static_assert(Offset+sizeof(T)<=0x88);
 return reinterpret_cast<T*>(static_cast<unsigned char*>(Modal_State_Pointer())+Offset);
}
void Reset_Modal_State();
int Fade_On_Command();
int Fade_Off_Command();
int Letter_Box_On_Command();
int Letter_Box_Off_Command();
}
