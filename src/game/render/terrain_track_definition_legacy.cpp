#include "terrain_track_definitions.hpp"
#include "game/leaf/leaf_zp/leaf_api_zp.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "core/hook.hpp"
namespace {
struct Graphics_Detail {std::byte Reserved[0x20];float Detail;std::byte Tail[12];};
static_assert(sizeof(Graphics_Detail)==0x30&&offsetof(Graphics_Detail,Detail)==0x20);
}
namespace leaf {
void* Find_Terrain_Track_ZP(void* self,const void* text){
 const auto& registry=*static_cast<const engine::graphics::Track_Effect_Registry*>(self);const auto& name=*static_cast<const game_stl::String*>(text);
 const std::string_view key{name.c_str(),std::size_t(name.Size)};
 if(!engine::graphics::Find_Terrain_Track_Definition(registry,key))return nullptr;
 // Settings composition and profile lookup are native. The legacy adapter still
 // reads the player profile and captures live hardware if none is selected.
 Graphics_Detail detail;const auto* current=static_cast<const Graphics_Detail*>(Get_Current_Graphics_Detail_VR(&detail));
 return engine::graphics::Create_Terrain_Track_Effect(registry,key,current->Detail);
}
}
REIMPL_REPLACE(0x14046fe30,leaf::Find_Terrain_Track_ZP);
