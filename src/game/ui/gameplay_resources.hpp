#pragma once
#include "game/statics/msvc_stl.hpp"
#include <cstdint>
class RefCountClass;
namespace engine::ui {
void Prime_Gameplay_Resources();
void*& Gameplay_Font(unsigned);
void Initialize_Gameplay_Fonts();
void Release_Gameplay_Fonts();
game_stl::String* Empty_Gameplay_Texture_Name();
void Destroy_Empty_Gameplay_Texture_Name();
game_stl::String* Gameplay_Texture_Name(void*,unsigned bank,unsigned group,int index);
std::int32_t Gameplay_Texture_Count(void*,unsigned bank,unsigned group);
game_stl::String* Gameplay_Single_Texture_Name(void*,unsigned group,bool secondary);
void Replace_Gameplay_Texture(RefCountClass*&,RefCountClass*);
void Clear_Gameplay_Texture_Bank(void*);
void Register_Gameplay_Removal_Callback();
void Unregister_Gameplay_Removal_Callback();
struct Gameplay_Texture_Source {void* Context;void*(*Load)(void*,const char*);};
void Load_Gameplay_Textures_From(void*,const Gameplay_Texture_Source&);
void Load_Gameplay_Textures(void*);
using Battle_Summary=void(*)(void*,std::uint8_t);
Battle_Summary& Battle_Summary_Callback() noexcept;
}
