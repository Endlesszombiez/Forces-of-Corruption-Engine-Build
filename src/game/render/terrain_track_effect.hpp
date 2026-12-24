#pragma once
#include "terrain_ribbon.hpp"
namespace engine::graphics {
// Recovered 0x88-byte surface-track definition/runtime holder. Scalars named
// from the destination fields in the dynamic-track factory, not old guesses.
struct Terrain_Track_Effect {
 game_stl::String Name{{},0,15};float Path_Width=20;std::byte Reserved24[4]{};
 game_stl::String Texture_Name{{},0,15};float Opacity=1,Spacing=10;
 game_stl::String Mode_Name{{'A','L','P','H','A'},5,15};float Detail=0;
 float Fade_Start=40,Fade_End=80,Speed=20;Terrain_Ribbon* Instance=nullptr;
 Terrain_Track_Effect()=default;
 Terrain_Track_Effect(const Terrain_Track_Effect&)=delete;
 Terrain_Track_Effect& operator=(const Terrain_Track_Effect&)=delete;
 ~Terrain_Track_Effect();
};
static_assert(sizeof(Terrain_Track_Effect)==0x88&&offsetof(Terrain_Track_Effect,Path_Width)==0x20&&offsetof(Terrain_Track_Effect,Texture_Name)==0x28&&offsetof(Terrain_Track_Effect,Opacity)==0x48&&offsetof(Terrain_Track_Effect,Spacing)==0x4c&&offsetof(Terrain_Track_Effect,Mode_Name)==0x50&&offsetof(Terrain_Track_Effect,Detail)==0x70&&offsetof(Terrain_Track_Effect,Fade_Start)==0x74&&offsetof(Terrain_Track_Effect,Fade_End)==0x78&&offsetof(Terrain_Track_Effect,Speed)==0x7c&&offsetof(Terrain_Track_Effect,Instance)==0x80);
// Placement copy constructor: destination is uninitialized, distinct storage.
// On failure all newly acquired resources are released; source stays intact.
void* Construct_Terrain_Track_Effect(void*,const Terrain_Track_Effect&);
void Emit_Terrain_Track_Effect_Point(Terrain_Track_Effect&,const float*);
// Assign name and load through the native manager. Failure preserves the owner.
void Load_Dynamic_Track_Texture(Terrain_Ribbon&,const game_stl::String&);
}
