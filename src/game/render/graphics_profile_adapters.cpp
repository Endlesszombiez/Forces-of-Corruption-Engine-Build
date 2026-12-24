#include "graphics_profiles.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_wm/leaf_api_wm.hpp"
#include "game/leaf/leaf_vq/leaf_api_vq.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_vy/leaf_api_vy.hpp"
#include "game/leaf/leaf_vp/leaf_api_vp.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_uv/leaf_api_uv.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_ade/leaf_api_ade.hpp"
#include "game/leaf/leaf_adb/leaf_api_adb.hpp"
#include <cstring>
namespace g=engine::graphics;
namespace leaf {
bool Load_Graphic_Detail_WM(void* db,const void* filename,std::uint8_t newer){return g::Load_Graphics_Profiles(*static_cast<g::Graphics_Profile_Database*>(db),*static_cast<const game_stl::String*>(filename),newer!=0);}
void Parse_Graphic_Detail_Entries_VQ(void* entry,void* cursor){if(cursor)g::Parse_Graphics_Profile(g::Graphics_Profiles(),*static_cast<g::Graphics_Profile_Entry*>(entry),*static_cast<engine_xml::Document*>(cursor));}
void Reset_Graphic_Detail_QQ(void* entry,void* cursor){g::Reset_Graphics_Detail(*static_cast<g::Graphics_Detail*>(entry));if(cursor)Parse_Graphic_Detail_Entries_VQ(entry,cursor);}
void Parse_Graphic_Detail_Entry_VP(void* entry,void* cursor){if(cursor)g::Parse_Hardware_Configuration(*static_cast<g::Hardware_Configuration*>(entry),*static_cast<engine_xml::Document*>(cursor));}
void Reset_Graphic_Detail_VY(void* entry,void* cursor){
 // Constructor initializes only owning fields;never read its unset metrics.
 auto& raw_name=*static_cast<game_stl::String*>(entry);g::Hardware_Configuration next;next.Name.Assign({raw_name.c_str(),std::size_t(raw_name.Size)});
 if(cursor)g::Parse_Hardware_Configuration(next,*static_cast<engine_xml::Document*>(cursor));next.Profile.Name=next.Name;
 std::byte prior[sizeof next];std::memcpy(prior,entry,sizeof next);std::memcpy(entry,&next,sizeof next);std::memcpy(&next,prior,sizeof next);
}
std::uintptr_t Append_Global_Named_Record_SU(std::uintptr_t,void* value){auto& db=g::Graphics_Profiles();const bool grew=db.Hardware.size()==db.Hardware.capacity();g::Append_Hardware_Profile(db,value);const auto& last=db.Hardware.back();if(grew)return reinterpret_cast<std::uintptr_t>(&last);return last.Devices.empty()?std::uint32_t(last.Vendor):reinterpret_cast<std::uintptr_t>(last.Devices.data()+last.Devices.size());}
void Set_U32_Matrix_Map_TD(const std::uint32_t* key,const void* value){g::Graphics_Detail detail;std::memcpy(&detail,value,sizeof detail);g::Graphics_Profiles().Details.insert_or_assign(*key,detail);}
bool Match_Hardware_Profile_UV(void* hardware){return g::Match_Hardware_Profile(g::Graphics_Profiles(),hardware);}
void Clear_Global_Tree_LT(){if(auto* db=g::Existing_Graphics_Profiles())db->Details.clear();}
void Clear_Global_Objects_And_Flag_QQ(void* db){static_cast<g::Graphics_Profile_Database*>(db)->Clear();}
void Destroy_Static_Object_Records_ADE(){if(auto* db=g::Existing_Graphics_Profiles())db->Release_Hardware();}
void Destroy_Tree80_ADB(){g::Destroy_Graphics_Profiles();}
}
namespace {
int Initialize_Graphics_Profiles(){g::Graphics_Profiles();return 0;}
void Clear_Graphics_Hardware(){if(auto* db=g::Existing_Graphics_Profiles())db->Clear_Hardware();}
void Clear_Captured_Hardware(){if(auto* db=g::Existing_Graphics_Profiles()){g::Hardware_Profile empty;std::swap(db->Captured,empty);}}
bool Find_Graphics_Key(std::uint32_t* key,std::uint64_t* out){g::Graphics_Detail detail;if(!g::Find_Graphics_Profile(g::Graphics_Profiles(),*key,detail))return false;std::memcpy(out,&detail,sizeof detail);return true;}
std::uint64_t Dispatch_Graphics(bool hardware,std::uint64_t key,std::uint64_t value,std::uint64_t target,bool replace){const auto& k=*reinterpret_cast<const game_stl::String*>(key);const auto& v=*reinterpret_cast<const game_stl::String*>(value);const std::string_view name{k.c_str(),std::size_t(k.Size)},text{v.c_str(),std::size_t(v.Size)};return hardware?g::Assign_Hardware_Property(*reinterpret_cast<g::Hardware_Configuration*>(target),name,text,replace):g::Assign_Graphics_Detail_Property(*reinterpret_cast<g::Graphics_Detail*>(target),name,text);}
std::uint64_t Dispatch_Graphics_Detail(void*,std::uint64_t key,std::uint64_t value,std::uint64_t target,std::uint64_t,bool replace){return Dispatch_Graphics(false,key,value,target,replace);}
std::uint64_t Dispatch_Graphics_Hardware(void*,std::uint64_t key,std::uint64_t value,std::uint64_t target,std::uint64_t,bool replace){return Dispatch_Graphics(true,key,value,target,replace);}
}
REIMPL_REPLACE(0x14048aa00,leaf::Load_Graphic_Detail_WM);
REIMPL_REPLACE(0x140606780,leaf::Parse_Graphic_Detail_Entries_VQ);
REIMPL_REPLACE(0x140606750,leaf::Reset_Graphic_Detail_QQ);
REIMPL_REPLACE(0x140607260,leaf::Parse_Graphic_Detail_Entry_VP);
REIMPL_REPLACE(0x1406071a0,leaf::Reset_Graphic_Detail_VY);
REIMPL_REPLACE(0x14025d770,leaf::Append_Global_Named_Record_SU);
REIMPL_REPLACE(0x14025d660,leaf::Set_U32_Matrix_Map_TD);
REIMPL_REPLACE(0x14025f650,leaf::Match_Hardware_Profile_UV);
REIMPL_REPLACE(0x14025fa40,leaf::Clear_Global_Tree_LT);
REIMPL_REPLACE(0x14048aff0,leaf::Clear_Global_Objects_And_Flag_QQ);
REIMPL_REPLACE(0x1407ee410,leaf::Destroy_Static_Object_Records_ADE);
REIMPL_REPLACE(0x1407ee3a0,leaf::Destroy_Tree80_ADB);
REIMPL_REPLACE(0x1400158a0,Initialize_Graphics_Profiles);
REIMPL_REPLACE(0x14025fab0,Clear_Graphics_Hardware);
REIMPL_REPLACE(0x1407ee390,Clear_Captured_Hardware);
REIMPL_REPLACE(0x14025e6c0,Find_Graphics_Key);
REIMPL_REPLACE(0x140518d90,Dispatch_Graphics_Detail);
REIMPL_REPLACE(0x140518d40,Dispatch_Graphics_Hardware);
