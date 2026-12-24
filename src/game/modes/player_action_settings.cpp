#include "action_settings.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_tw/leaf_api_tw.hpp"
#include "game/leaf/leaf_tm/leaf_api_tm.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
#include "game/leaf/leaf_wu/leaf_api_wu.hpp"
#include <bit>
#include <memory>
namespace {
using Map=foundation::UInt32PointerMap;
struct SettingsDelete {void operator()(engine::modes::ActionSettings* p)const{if(p){leaf::Destroy_Container_Owner_WU(p);game_stl::Game_Delete(p,0x2f8);}}};
struct RawDelete {void operator()(void* p)const{game_stl::Game_Delete(p,0x2f8);}};
void* Acquire(Map* map,std::int32_t key){
    if(key==-1)return nullptr;
    if(auto* node=foundation::Find_Int32_Pointer_Map(map,key))return reinterpret_cast<void*>(node->Value);
    std::unique_ptr<void,RawDelete> raw(game_stl::Game_New(0x2f8));
    auto* value=static_cast<engine::modes::ActionSettings*>(leaf::Construct_Action_Settings_SY(raw.get()));
    raw.release();std::unique_ptr<engine::modes::ActionSettings,SettingsDelete> owned(value);
    foundation::UInt32PointerResult result;leaf::Insert_Signed_Zero_QP(map,&result,&key);
    result.Node->Value=reinterpret_cast<std::uint64_t>(value);return owned.release();
}
void Clear(Map* map){
    for(auto* node=map->Head->Next;node!=map->Head;node=node->Next){if(node->Value)SettingsDelete{}(reinterpret_cast<engine::modes::ActionSettings*>(node->Value));node->Value=0;}
    foundation::clear_identity_map(reinterpret_cast<foundation::IdentityMap*>(map));
}
}
void* leaf::Insert_Signed_Zero_QP(void* self,void* output,const void* key){foundation::Insert_Int32_Pointer_Map(static_cast<Map*>(self),static_cast<foundation::UInt32PointerResult*>(output),*static_cast<const std::int32_t*>(key));return output;}
REIMPL_REPLACE(0x140253fe0,leaf::Insert_Signed_Zero_QP);
void* leaf::Find_Or_Create_Action_Settings_TW(void* self,std::int32_t key){return Acquire(reinterpret_cast<Map*>(static_cast<std::uint8_t*>(self)+0x348),key);}
REIMPL_REPLACE(0x1403b7d40,leaf::Find_Or_Create_Action_Settings_TW);
void* leaf::Find_Or_Create_Action_Settings_TM(void* self,std::uint32_t key){return Acquire(reinterpret_cast<Map*>(static_cast<std::uint8_t*>(self)+0x340),std::bit_cast<std::int32_t>(key));}
REIMPL_REPLACE(0x1404d7610,leaf::Find_Or_Create_Action_Settings_TM);
namespace engine::modes {
void Clear_Land_Player_Settings(void* mode){Clear(reinterpret_cast<Map*>(static_cast<std::uint8_t*>(mode)+0x348));}
void Clear_Space_Player_Settings(void* mode){Clear(reinterpret_cast<Map*>(static_cast<std::uint8_t*>(mode)+0x340));}
}
REIMPL_REPLACE(0x1403b74c0,engine::modes::Clear_Land_Player_Settings);
REIMPL_REPLACE(0x1404d74c0,engine::modes::Clear_Space_Player_Settings);
