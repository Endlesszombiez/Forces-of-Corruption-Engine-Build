#include "terrain_track_definitions.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_wo/leaf_api_wo.hpp"
#include "game/leaf/leaf_vp/leaf_api_vp.hpp"
#include "game/leaf/leaf_wr/leaf_api_wr.hpp"
#include "game/leaf/leaf_ki/leaf_api_ki.hpp"
#include "game/leaf/leaf_adb/leaf_api_adb.hpp"
namespace leaf {
std::uint64_t Dispatch_Terrain_Track_Property(void*,std::uint64_t key,std::uint64_t value,std::uint64_t target,std::uint64_t,bool){
 const auto& k=*reinterpret_cast<const game_stl::String*>(key);const auto& v=*reinterpret_cast<const game_stl::String*>(value);
 return engine::graphics::Assign_Terrain_Track_Property(*reinterpret_cast<engine::graphics::Terrain_Track_Effect*>(target),{k.c_str(),std::size_t(k.Size)},{v.c_str(),std::size_t(v.Size)});
}
void* Construct_Fx_Definition_WO(void* memory,void* cursor){return engine::graphics::Construct_Terrain_Track_Definition(memory,static_cast<engine_xml::Document*>(cursor));}
void Parse_Fx_Database_Entry_VP(void* definition,void* cursor){if(cursor)engine::graphics::Parse_Terrain_Track_Definition(*static_cast<engine::graphics::Terrain_Track_Effect*>(definition),*static_cast<engine_xml::Document*>(cursor));}
bool Load_Dynamic_Track_Fx_WR(void* registry,const void* filename){return engine::graphics::Load_Terrain_Track_Definitions(*static_cast<engine::graphics::Track_Effect_Registry*>(registry),*static_cast<const game_stl::String*>(filename));}
std::int32_t Initialize_String_Map_A_KI(){engine::graphics::Track_Effects().Reset();return 0;}
void Destroy_Named_Reference_Registry_ADB(){engine::graphics::Destroy_Track_Effects();}
}
namespace leaf_ep {void Destroy_Record_List(void* registry){static_cast<engine::graphics::Track_Effect_Registry*>(registry)->Clear();}}
REIMPL_REPLACE(0x1405eb4b0,leaf::Construct_Fx_Definition_WO);
REIMPL_REPLACE(0x1405eb7d0,leaf::Parse_Fx_Database_Entry_VP);
REIMPL_REPLACE(0x14046ffe0,leaf::Load_Dynamic_Track_Fx_WR);
REIMPL_REPLACE(0x140018c90,leaf::Initialize_String_Map_A_KI);
REIMPL_REPLACE(0x1407f1cf0,leaf::Destroy_Named_Reference_Registry_ADB);
REIMPL_REPLACE(0x140470430,leaf_ep::Destroy_Record_List);
REIMPL_REPLACE(0x1405185c0,leaf::Dispatch_Terrain_Track_Property);
