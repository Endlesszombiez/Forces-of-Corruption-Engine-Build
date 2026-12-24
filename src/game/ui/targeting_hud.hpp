#pragma once
#include <cstddef>
#include <cstdint>
#include <type_traits>
namespace engine::ui {
inline constexpr std::size_t kTargetingHUDBytes=0x980;
enum class HUD_Vector { Draw, Objects, Lines, Textures, Reticles };
void Install_HUD_Vector(void*,HUD_Vector) noexcept;
void Destroy_HUD_Hash(void*);
int Initialize_Targeting_HUD();
void* Targeting_HUD();
void* Peek_Targeting_HUD() noexcept;
void Shutdown_Targeting_HUD() noexcept;
void Set_Input_Mode(void*,std::uint8_t);
// Existing recovered HF dispatcher; raw camera-byte comparison remains exact.
void Update_Targeting_HUD(void*);
template<class T,std::size_t Offset=0>T* HUD_Field(){
 if constexpr(!std::is_void_v<T>)static_assert(Offset+sizeof(T)<=kTargetingHUDBytes);
 return reinterpret_cast<T*>(static_cast<unsigned char*>(Targeting_HUD())+Offset);
}
}
