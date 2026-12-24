#include "terrain_track_effect.hpp"
#include "dynamic_terrain_track.hpp"
#include "primitive_mode_name.hpp"
#include "asset_manager.hpp"
#include "asset_manager_state.hpp"
#include <cstring>
#include <new>
#include <stdexcept>
#include <string_view>
#include <utility>
namespace engine::graphics {
namespace {
void Copy(game_stl::String& to,const game_stl::String& from){
 game_stl::String fresh{{},from.Size,from.Size>15?from.Size:15};
 if(from.Size>15)fresh.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(from.Size+1));
 std::memcpy(fresh.Capacity>15?fresh.Pointer:fresh.Buffer,from.c_str(),std::size_t(from.Size+1));
 game_stl::Tidy(&to);to=fresh;
}
void Normalize(game_stl::String& text){
 // Original applies C-locale uppercase only below the 1024-byte buffer limit,
 // using C-string length (embedded NUL truncates the normalized value).
 if(text.Size>=1024)return;char* p=text.Capacity>15?text.Pointer:text.Buffer;
 std::size_t i=0;for(;p[i];++i)if(p[i]>='a'&&p[i]<='z')p[i]=char(p[i]-'a'+'A');text.Size=i;
}
}
Terrain_Track_Effect::~Terrain_Track_Effect(){if(Instance)Instance->Release();game_stl::Tidy(&Mode_Name);game_stl::Tidy(&Texture_Name);game_stl::Tidy(&Name);}
void Load_Dynamic_Track_Texture(Terrain_Ribbon& r,const game_stl::String& name){
 auto* manager=*Asset_Manager_Field<Asset_Manager*>();if(!manager)throw std::logic_error("Track texture requires asset manager");
 Terrain_Ribbon next;Copy(next.Texture_Name,name);
 auto* texture=manager->Textures.Find_Load(next.Texture_Name.c_str(),true,true,0);
 r.Set_Texture(texture);std::swap(r.Texture_Name,next.Texture_Name);
}
void* Construct_Terrain_Track_Effect(void* memory,const Terrain_Track_Effect& from){
 if(!memory||memory==&from)throw std::invalid_argument("Track effect requires distinct placement storage");
 auto* to=::new(memory)Terrain_Track_Effect;
 try{
  Copy(to->Name,from.Name);Copy(to->Texture_Name,from.Texture_Name);Copy(to->Mode_Name,from.Mode_Name);Normalize(to->Mode_Name);
  to->Path_Width=from.Path_Width;to->Opacity=from.Opacity;to->Spacing=from.Spacing;to->Detail=from.Detail;
  to->Fade_Start=from.Fade_Start;to->Fade_End=from.Fade_End;to->Speed=from.Speed;
  auto* track=static_cast<Terrain_Ribbon*>(Construct_Dynamic_Terrain_Track(game_stl::Game_New(sizeof(Terrain_Ribbon))));
  track->AddRef();to->Instance=track;Load_Dynamic_Track_Texture(*track,to->Texture_Name);
  track->Opacity=to->Opacity;track->Width=to->Spacing;track->Path_Width=to->Path_Width;
  // Newly constructed track is detached and empty; both original geometry
  // rebuilds return immediately. Attachment/emission builds actual geometry.
  track->Mode=int(Primitive_Mode_From_Name({to->Mode_Name.c_str(),std::size_t(to->Mode_Name.Size)}));
  track->Fade_Start=to->Fade_Start;track->Fade_End=to->Fade_End;track->Speed=to->Speed;
  return to;
 }catch(...){to->~Terrain_Track_Effect();throw;}
}
void Emit_Terrain_Track_Effect_Point(Terrain_Track_Effect& effect,const float* xyz){
 if(!effect.Instance)return;float copy[3];if(!xyz)throw std::invalid_argument("Missing effect point");std::memcpy(copy,xyz,sizeof copy);Emit_Dynamic_Terrain_Track_Point(*effect.Instance,copy);
}
}
