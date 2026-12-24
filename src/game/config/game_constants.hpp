#pragma once
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
namespace engine::config {
inline constexpr std::size_t Game_Constants_Extent=0x12200;
void* Game_Constants();
void* Peek_Game_Constants() noexcept;
void Initialize_Game_Constants();
const game_stl::String& Splash_Name(void* constants,std::uint32_t locale,std::int32_t region);
void Destroy_Empty_Splash_Name();
void Shutdown_Game_Constants();
game_stl::String& Game_Constants_Filename();
void Initialize_Game_Constants_Filename();
void Destroy_Game_Constants_Filename();
void Construct_Constants_Hash(void*);
void Destroy_Constants_Hash(void*) noexcept;
template<class T,std::size_t Offset=0> T* Game_Constants_Field(){
 static_assert(Offset<Game_Constants_Extent);
 return reinterpret_cast<T*>(static_cast<unsigned char*>(Game_Constants())+Offset);
}
template<class T> T* Game_Constants_Offset(std::size_t offset){
 return reinterpret_cast<T*>(static_cast<unsigned char*>(Game_Constants())+offset);
}
template<std::size_t Offset> float Game_Constants_Float(){return *Game_Constants_Field<float,Offset>();}
}
namespace leaf {
// Direct allocation-free member cleanup;also handles initialized unpublished storage.
void Destroy_Game_Constants_Members_UR(void*);
void Tidy_Owned_Name_Vector_II(void*);
}
