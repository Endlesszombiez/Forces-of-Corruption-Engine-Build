#include "game/io/verbose_log.hpp"
#include "game/application/content_title.hpp"
#include "game/saves/metadata_storage.hpp"
#include "game/leaf/leaf_ax/leaf_api_ax.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/foundation/bitfield_enums.hpp"
#include "game/foundation/byte_memory.hpp"
#include "game/leaf/leaf_ak/leaf_api_ak.hpp"
#include "game/leaf/leaf_v/configuration_flags.hpp"
#include "game/leaf/leaf_abd/leaf_api_abd.hpp"
#include "game/leaf/leaf_ar/object_list_finalization.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/maps/load_progress.hpp"
#include "game/ui/menu_background.hpp"
#include "game/players/index_lookup.hpp"
#include "game/modes/mode_dispatch.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/players/ship_names.hpp"
#include "game/players/deferred_players.hpp"
#include "game/core/debug.hpp"
#include "game/maps/art_source.hpp"
#include "game/foundation/story_flags.hpp"
#include "game/ui/targeting_lines.hpp"
#include "game/application/demo_timer.hpp"
#include "game/video/playback.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/players/required_players.hpp"
#include "game/players/player_colors.hpp"
#include "game/ui/notifications.hpp"
#include "game/audio/weather_audio.hpp"
#include "game/ai/scoring_manager.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/ai/the_ai.hpp"
#include "game/audio/sfx_conversation.hpp"
#include "game/audio/speech_database.hpp"
#include "game/audio/music_database.hpp"
#include "game/render/radar_database.hpp"
#include "game/config/game_constants.hpp"
#include "game/application/runtime.hpp"
#include "game/application/demo_state.hpp"
#include "game/ui/targeting_hud.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/simulation/random_state.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/save_load_state.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/camera/random.hpp"
#include "game/application/startup_settings.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/text/startup_fonts.hpp"
#include "game/input/cursor_manager.hpp"
#include "game/foundation/string_case.hpp"
#include "game/profile/player_profile.hpp"
#include "game/render/callback_queue.hpp"
#include "game/localization/database.hpp"
// Original names unknown except Start_Interesting_Object_Cinematic (debug string).
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_aap/leaf_api_aap.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bf/leaf_api_bf.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_xm/leaf_api_xm.hpp"
#include "game/leaf/leaf_xn/leaf_api_xn.hpp"
#include "game/leaf/leaf_yz/leaf_api_yz.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/statics/msvc_stl.hpp"
#include <windows.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_th/leaf_api_th.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include "game/leaf/leaf_wp/leaf_api_wp.hpp"
#include "game/leaf/leaf_xa/leaf_api_xa.hpp"

#include "game/io/file_class.hpp"
#include "game/ramfile/ram_file_class.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/leaf/leaf_mz/leaf_api_mz.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
#include "game/leaf/leaf_qd/leaf_api_qd.hpp"
#include "game/leaf/leaf_tq/leaf_api_tq.hpp"
#include "game/leaf/leaf_wv/leaf_api_wv.hpp"
#include "game/leaf/leaf_wu/leaf_api_wu.hpp"
#include "game/leaf/leaf_yx/leaf_api_yx.hpp"
#include "game/leaf/leaf_zj/leaf_api_zj.hpp"

#include "game/leaf/leaf_aak/leaf_api_aak.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_fw/leaf_api_fw.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_jq/leaf_api_jq.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_ns/leaf_api_ns.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_wd/leaf_api_wd.hpp"
#include "game/leaf/leaf_yl/leaf_api_yl.hpp"

#include "game/anim/animation_bits.hpp"
#include "game/leaf/leaf_bg/leaf_api_bg.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_kk/leaf_api_kk.hpp"
#include "game/leaf/leaf_sp/leaf_api_sp.hpp"
#include "game/leaf/leaf_tr/leaf_api_tr.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_aai/leaf_api_aai.hpp"
#include "game/leaf/leaf_aag/leaf_api_aag.hpp"
#include "game/leaf/leaf_aah/leaf_api_aah.hpp"
#include "game/leaf/leaf_aab/leaf_api_aab.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_cc/leaf_api_cc.hpp"
#include "game/leaf/leaf_oe/leaf_api_oe.hpp"
#include "game/leaf/leaf_og/leaf_api_og.hpp"
#include "game/leaf/leaf_pj/leaf_api_pj.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
namespace {
template<class F> F Slot_AAP(void* p, std::size_t n) { return (*static_cast<F**>(p))[n]; }
// Camera owner fields: 2cd010/2cd930/2cca80 and 4a53f0.
struct Camera_AAP {
 std::uint8_t Pad000[0x315]; std::uint8_t ObjectCinematic;
 std::uint8_t Pad316[0x32]; std::uint8_t CursorActive; std::uint8_t Pad349; std::uint8_t Active;
 std::uint8_t Pad34B[5]; std::uint8_t CursorTracking; std::uint8_t Pad351[7]; void* Selection;
 void* Object; std::uint8_t Pad368[8]; void* Type; std::int32_t Child; std::uint32_t State;
 std::uint8_t Pad380[0x10]; float CursorX,CursorY,StartX,StartY;
 std::uint8_t Pad3A0[8]; std::uint8_t Flag;
};
static_assert(offsetof(Camera_AAP,ObjectCinematic)==0x315);
static_assert(offsetof(Camera_AAP,CursorActive)==0x348);
static_assert(offsetof(Camera_AAP,Active)==0x34a);
static_assert(offsetof(Camera_AAP,CursorTracking)==0x350);
static_assert(offsetof(Camera_AAP,Selection)==0x358);
static_assert(offsetof(Camera_AAP,Object)==0x360);
static_assert(offsetof(Camera_AAP,Type)==0x370);
static_assert(offsetof(Camera_AAP,Child)==0x378);
static_assert(offsetof(Camera_AAP,State)==0x37c);
static_assert(offsetof(Camera_AAP,CursorX)==0x390);
static_assert(offsetof(Camera_AAP,CursorY)==0x394);
static_assert(offsetof(Camera_AAP,StartX)==0x398);
static_assert(offsetof(Camera_AAP,StartY)==0x39c);
static_assert(offsetof(Camera_AAP,Flag)==0x3a8);
struct Registry_AAP { std::uint8_t Pad000[0x618]; std::int32_t Selected; };
static_assert(offsetof(Registry_AAP,Selected)==0x618);
struct Mode_AAP { void* Vtable; std::uint8_t Pad08[0x10]; Registry_AAP* Objects; };
static_assert(offsetof(Mode_AAP,Objects)==0x18);
struct Object_Type_AAP { std::uint8_t Pad000[0xf8]; game_stl::String Name; std::uint8_t Pad118[0xca8]; float SpawnPosition[3]; std::uint8_t PadDCC[0x87c]; std::uint64_t Categories; std::uint8_t Pad1650[0x3b0]; float FactionRadius; };
static_assert(offsetof(Object_Type_AAP,Name)==0xf8);
static_assert(offsetof(Object_Type_AAP,Categories)==0x1648);
static_assert(offsetof(Object_Type_AAP,SpawnPosition)==0xdc0);
static_assert(offsetof(Object_Type_AAP,FactionRadius)==0x1a00);
struct Object_AAP { void* Vtable; std::uint8_t Pad008[0x20]; void* PositionProvider; std::uint8_t Pad030[0x20]; std::uint32_t Id; std::uint8_t Pad054[0x24]; float Position[3]; std::uint8_t Pad084[0x214]; Object_Type_AAP* Type; std::uint8_t Pad2A0[0x93]; std::uint8_t Locomotor; };
static_assert(offsetof(Object_AAP,PositionProvider)==0x28);
static_assert(offsetof(Object_AAP,Id)==0x50);
static_assert(offsetof(Object_AAP,Type)==0x298);
static_assert(offsetof(Object_AAP,Position)==0x78);
static_assert(offsetof(Object_AAP,Locomotor)==0x333);
struct Object_List_AAP { void* Vtable; void** Data; std::int32_t Count; };
static_assert(offsetof(Object_List_AAP,Data)==8);
static_assert(offsetof(Object_List_AAP,Count)==0x10);
struct Entry_AAP { std::uint8_t Pad00[0x30]; std::int32_t Count; };
static_assert(offsetof(Entry_AAP,Count)==0x30);
struct Selection_AAP { std::uint8_t Pad00[0x10]; void* Object; };
static_assert(offsetof(Selection_AAP,Object)==0x10);
struct Selection_List_AAP { void* Unused; Selection_AAP** Data; std::uint64_t Count; };
static_assert(offsetof(Selection_List_AAP,Data)==8);
static_assert(offsetof(Selection_List_AAP,Count)==0x10);
struct Bounds_AAP { float Center[3]; float Extent[3]; };
static_assert(offsetof(Bounds_AAP,Extent)==0xc);
void Capture_Cursor_AAP(Camera_AAP* self) {
 CURSORINFO cursor; cursor.cbSize=0x18; cursor.flags=0;
 const bool ok=(*reimpl::at<BOOL (WINAPI*)(PCURSORINFO)>(reimpl::Import::USER32_GetCursorInfo))(&cursor)!=0;
 self->CursorX=static_cast<float>(ok?cursor.ptScreenPos.x:0);
 self->CursorY=static_cast<float>(ok?cursor.ptScreenPos.y:0);
 self->StartX=self->CursorX; self->StartY=self->CursorY;
}
std::int32_t Random_AAP(std::int32_t hi) { return foundation::random_integer((&engine::camera::Random_State()),0,hi); }
}
namespace leaf {
bool Start_Group_Cinematic_AAP(void* self) {
 auto* mode=*engine::modes::Manager_Field<Mode_AAP*,0x38>();
 // signature from call site 1402cc7a1: rcx receiver, AL predicate, slot 31.
 if(!mode || !Slot_AAP<bool(*)(void*)>(mode,31)(mode) || mode->Objects->Selected!=-1) return false;
 float point[3]={0,0,0};
 auto* objects=static_cast<Object_List_AAP*>(Filter_Objects_KX((*engine::modes::Manager_Field<Mode_AAP*,0x38>())->Objects,3,-1,-1,point,0,0x7fffffff,-1));
 if(!objects || !objects->Data || objects->Count<=0) return false;
 return Start_Group_Track_XM(self,mode,objects->Data,objects->Count);
}
REIMPL_REPLACE(0x1402cc780,leaf::Start_Group_Cinematic_AAP);
void Begin_Cursor_Cinematic_AAP(void* self,std::uint8_t flag) {
 auto* camera=static_cast<Camera_AAP*>(self); camera->CursorTracking=1; camera->Flag=flag;
 Capture_Cursor_AAP(camera);
 if(Start_Group_Cinematic_AAP(self)) { camera->State=3; camera->Active=1; camera->CursorActive=1; }
}
REIMPL_REPLACE(0x1402cd010,leaf::Begin_Cursor_Cinematic_AAP);
bool Start_Object_Cinematic_AAP(void* self,void* mode,void* object,std::int32_t child) {
 auto* camera=static_cast<Camera_AAP*>(self); auto* obj=static_cast<Object_AAP*>(object);
 if(!obj) return false;
 Reset_Camera_Track_PU(self); const auto id=obj->Id;
 if(Initialize_File_Camera_XN(self,mode,id)) return true;
 camera->ObjectCinematic=1;
 if(child>=0) {
  void* part=Vector_Element_Or_Null(obj,child);
  auto* target=static_cast<Object_AAP*>(Select_Owner_Object_AK(part));
  if(target && Set_Two_Object_Camera_XM(self,mode,id,static_cast<std::uint32_t>(child),target->Id)) return true;
 }
 std::uint64_t masks[6];
 const char* names[]={"Fighter","Bomber","Frigate","Corvette","Infantry","Vehicle"};
 // signature from call sites 1404a54d7/5553/55d9/564b/56bd/5743:
 // EnumConversionClass<GameObjectCategoryType> slot 1; rcx registry,
 // rdx MSVC string, r8 output qword. Missing-name output is deliberately not initialized.
 for(std::size_t i=0;i<6;++i) {
  game_stl::String text; text.Pointer=nullptr; text.Size=std::strlen(names[i]); text.Capacity=15;
  std::memcpy(text.Buffer,names[i],text.Size+1);
  void* registry=foundation::Object_Bitfield_Slot(foundation::Object_Bitfield::Category);
  Slot_AAP<void(*)(void*,const void*,void*)>(registry,1)(registry,&text,&masks[i]);
  game_stl::Tidy(&text);
 }
 const auto category=obj->Type->Categories;
 if((category&masks[0]) && Initialize_Shake_Camera_XN(self,mode,id)) return true;
 if((category&masks[4]) && Set_Object_Flyby_Camera_XM(self,mode,id)) return true;
 if(!Random_AAP(3) && Set_Random_Object_Orbit_XM(self,mode,id)) return true;
 if(category&(masks[3]|masks[1])) {
  if(Random_AAP(1)) { if(Initialize_Shake_Camera_XN(self,mode,id)) return true; }
  else if(Initialize_Approach_Camera_XN(self,mode,id)) return true;
 }
 if((category&masks[2]) && Initialize_Approach_Camera_XN(self,mode,id)) return true;
 if((category&masks[5]) && Initialize_Flyby_Camera_XN(self,mode,id)) return true;
 if(obj->Locomotor==0xff) { if(Initialize_Target_Camera_XN(self,mode,id)) return true; }
 else {
  // signature from call sites 1404a58b1/58ba: slot 2 takes rcx/edx=1,
  // slot 8 takes only rcx (rdx is the vtable scratch), returns name in rax.
  void* behavior=Slot_AAP<void*(*)(void*,std::uint32_t)>(obj,2)(obj,1);
  const char* name=Slot_AAP<const char*(*)(void*)>(behavior,8)(behavior);
  if(!foundation::Compare_Strings(name,"FlyingLocomotorBehaviorClass") && Initialize_Model_Camera_XN(self,mode,id)) return true;
  // signature from call site 1404a58e8: rcx mode, eax mode kind, slot 28.
  if(Slot_AAP<std::int32_t(*)(void*)>(mode,28)(mode)==1) {
   // signature from call site 1404a58fb: rcx member +0x28, rax bounds pointer.
   auto* bounds=Slot_AAP<Bounds_AAP*(*)(void*)>(&obj->PositionProvider,1)(&obj->PositionProvider);
   const float radius=foundation::Vector_Length3(bounds->Extent);
   if(30.0f>radius) { if(Set_Object_Flyby_Camera_XM(self,mode,id)) return true; }
   else if(Initialize_Flyby_Camera_XN(self,mode,id)) return true;
  }
 }
 return Random_AAP(1)?Set_Object_Sweep_Camera_XM(self,mode,id):Initialize_Distant_Camera_XN(self,mode,id);
}
REIMPL_REPLACE(0x1404a53f0,leaf::Start_Object_Cinematic_AAP);
bool Start_Interesting_Object_Cinematic_AAP(void* self,std::uint8_t random) {
 auto* camera=static_cast<Camera_AAP*>(self); auto* mode=*engine::modes::Manager_Field<Mode_AAP*,0x38>();
 bool chosen=false;
 if(mode && random) {
  const auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>());
  auto* entry=reinterpret_cast<Entry_AAP*>(leaf_c::Entry72_At(reinterpret_cast<leaf_c::Entry72Owner*>(mode->Objects),player));
  if(entry && entry->Count>0) {
   auto* object=static_cast<Object_AAP*>(Get_Cached_Linked_Object(entry,Random_AAP(entry->Count-1)));
   camera->Object=object; camera->Type=object->Type; camera->Child=-1; chosen=true;
  }
 }
 if(!chosen && !(Select_Camera_Object_YZ(self)&0xff)) return false;
 if(camera->Type) {
  auto* type=static_cast<Object_Type_AAP*>(camera->Type);
  Debug_Printf("Start_Interesting_Object_Cinematic: Type %s\n",type->Name.c_str());
 }
 return Start_Object_Cinematic_AAP(self,mode,camera->Object,camera->Child);
}
REIMPL_REPLACE(0x1402cd930,leaf::Start_Interesting_Object_Cinematic_AAP);
bool Start_Cinematic_AAP(void* self,std::uint8_t flag) {
 auto* camera=static_cast<Camera_AAP*>(self); camera->Flag=flag; Capture_Cursor_AAP(camera);
 if(camera->State>1) { Reset_State_Block(self); return true; }
 if(!Start_Group_Cinematic_AAP(self)) {
  Reset_State_Block(self); auto* mode=*engine::modes::Manager_Field<Mode_AAP*,0x38>(); bool selected=false;
  if(mode) {
   // signature from call site 1402ccb45: rcx mode, full rax selection list, slot 66.
   auto* list=Slot_AAP<Selection_List_AAP*(*)(void*)>(mode,66)(mode);
   if(list && list->Count && list->Data[0]->Object) {
    camera->Selection=list->Data[0]->Object;
    selected=Set_Selected_Object_Camera_XM(self,mode,camera->Selection);
   }
  }
  if(!selected && !Initialize_Chase_Camera_XN(self,*engine::modes::Manager_Field<void*,0x38>())) {
   Reset_State_Block(self); camera->Object=nullptr; camera->Type=nullptr; camera->Child=0;
   if(!Start_Interesting_Object_Cinematic_AAP(self,1)) return false;
  }
 }
 camera->State=3; camera->Active=1; return true;
}
REIMPL_REPLACE(0x1402cca80,leaf::Start_Cinematic_AAP);
}

namespace {
// PlayerListClass: owned pointer vector, indexed pointer dynamic vector, current index.
struct Player_AAP {
 std::uint8_t Pad00[0x18]; void* RefVtable; std::uint8_t Pad20[0x2c]; std::int32_t Id;
 std::uint8_t Pad50[4]; std::uint32_t Color; std::uint8_t Pad58[9]; std::uint8_t Local; std::uint8_t Pad62[6]; game_stl::String* Faction; std::uint8_t Pad70[0x112]; std::uint8_t AI; std::uint8_t Pad183[5]; std::uint64_t StartingPlanet; std::uint8_t Pad190[0x204]; std::uint32_t Value394; std::uint8_t Pad398[0x24]; std::uint32_t Value3BC; std::uint8_t Pad3C0[0xc4]; std::uint32_t Value484;
};
static_assert(offsetof(Player_AAP,RefVtable)==0x18);
static_assert(offsetof(Player_AAP,Id)==0x4c);
static_assert(offsetof(Player_AAP,Faction)==0x68);
static_assert(offsetof(Player_AAP,StartingPlanet)==0x188);
static_assert(offsetof(Player_AAP,Color)==0x54);
static_assert(offsetof(Player_AAP,Local)==0x61);
static_assert(offsetof(Player_AAP,AI)==0x182);
static_assert(offsetof(Player_AAP,Value394)==0x394);
static_assert(offsetof(Player_AAP,Value3BC)==0x3bc);
static_assert(offsetof(Player_AAP,Value484)==0x484);
struct Player_List_AAP { game_stl::Vector<Player_AAP*> Owned; void* Vtable; Player_AAP** Indexed; std::int32_t Count; std::uint32_t Capacity; std::int32_t Current; };
static_assert(offsetof(Player_List_AAP,Vtable)==0x18);
static_assert(offsetof(Player_List_AAP,Indexed)==0x20);
static_assert(offsetof(Player_List_AAP,Count)==0x28);
static_assert(offsetof(Player_List_AAP,Capacity)==0x2c);
static_assert(offsetof(Player_List_AAP,Current)==0x30);
struct Required_Type_AAP { std::uint64_t Key; Object_Type_AAP* Type; };
static_assert(sizeof(Required_Type_AAP)==0x10);
static_assert(offsetof(Required_Type_AAP,Type)==8);
struct Battle_AAP { std::uint8_t Pad000[0x128]; Required_Type_AAP* Types; std::int32_t Count; };
static_assert(offsetof(Battle_AAP,Types)==0x128);
static_assert(offsetof(Battle_AAP,Count)==0x130);
struct Settings_AAP { std::uint8_t Pad00[0x20]; std::uint8_t Flags; };
static_assert(offsetof(Settings_AAP,Flags)==0x20);
struct Dynamic_Objects_AAP { void* Vtable; Object_AAP** Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(Dynamic_Objects_AAP,Data)==8);
static_assert(offsetof(Dynamic_Objects_AAP,Count)==0x10);
static_assert(offsetof(Dynamic_Objects_AAP,Capacity)==0x14);
struct Color_AAP { std::uint32_t Channels[4]; };
static_assert(sizeof(Color_AAP)==0x10);
struct Color_Array_AAP { void* Vtable; Color_AAP* Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(Color_Array_AAP,Data)==8);
static_assert(offsetof(Color_Array_AAP,Count)==0x10);
static_assert(offsetof(Color_Array_AAP,Capacity)==0x14);
void Free_Dynamic_AAP(void* p,std::uint32_t capacity) {
 if(capacity&0x80000000u) {
  HANDLE heap=(*reimpl::at<HANDLE(WINAPI*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
  (*reimpl::at<BOOL(WINAPI*)(HANDLE,DWORD,LPVOID)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,p);
 } else game_stl::Game_Delete(p,0); // sized delete ignores residual rdx (rule 8).
}
}
namespace leaf {
void Initialize_Galactic_Players_AAP(void* self,std::uint32_t /*kind*/,void* battle,void* settings) {
 auto* players=static_cast<Player_List_AAP*>(self); auto* data=static_cast<Battle_AAP*>(battle);
 void* mode=*engine::modes::Manager_Field<void*,0x38>();
 // signature from call site 14029207d: rcx mode, eax mode kind, slot 28.
 const auto kind=mode?Slot_AAP<std::int32_t(*)(void*)>(mode,28)(mode):*engine::modes::Manager_Field<std::int32_t,0x1c>();
 if(kind) return;
 void* faction=First_Element_With_Flag_108((&engine::factions::Primary()));
 Player_AAP* player=nullptr;
 const auto playerCount=players->Count;
 for(std::int32_t i=0;i<playerCount;++i) if(players->Indexed[i]->Faction==faction) { player=players->Indexed[i]; break; }
 for(std::int32_t i=0;i<data->Count;++i) {
  float orientation[3]={0,0,0}; auto* type=data->Types[i].Type;
  Create_Object_ZI((*engine::modes::Manager_Field<Mode_AAP*,0x38>())->Objects,type,player->Id,type->SpawnPosition,orientation,1,0);
 }
 for(std::int32_t i=0;i<data->Count;++i) {
  auto* list=static_cast<Object_List_AAP*>(Collect_Secondary_Objects_By_Type((*engine::modes::Manager_Field<Mode_AAP*,0x38>())->Objects,data->Types[i].Type));
  if(!list || list->Count<=0) continue;
  auto* object=static_cast<Object_AAP*>(list->Data[0]);
  // byte +335 is the behavior discriminator checked at 1402921b3.
  struct Discriminator { std::uint8_t Pad000[0x335]; std::uint8_t Value; };
  static_assert(offsetof(Discriminator,Value)==0x335);
  if(!object || reinterpret_cast<Discriminator*>(object)->Value==0xff) continue;
  // signature from call site 1402921c7: rcx object, edx=3, rax interface (slot 2).
  void* iface=Slot_AAP<void*(*)(void*,std::uint32_t)>(object,2)(object,3);
  Apply_Planet_Type_Lists_AAG(iface,object,battle);
 }
 float point[3]={0,0,0};
 void* list=Filter_Objects_KX((*engine::modes::Manager_Field<Mode_AAP*,0x38>())->Objects,3,-1,-1,point,0,0x7fffffff,-1);
 Dynamic_Objects_AAP copy; Copy_Pointer_Vector_BS(&copy,list);
 const auto count=copy.Count; Object_AAP** first=copy.Data;
 for(std::int32_t i=0;i<count;++i) if(auto* object=first[i]) {
  // signature from call site 14029226b: rcx object, edx=3, rax interface, slot 2.
  void* iface=Slot_AAP<void*(*)(void*,std::uint32_t)>(object,2)(object,3);
  if(iface) Update_Planet_Faction_AAB(iface,object);
 }
 for(std::int32_t i=0;i<players->Count;++i) if(auto* p=players->Indexed[i]) Update_Query_Time_PJ(p);
 for(std::int32_t i=0;i<players->Count;++i) {
  Player_AAP** indexed=players->Indexed; auto* p=indexed[i];
  if(p->Faction) {
   const auto planet=leaf::Campaign_Start_Planet(battle,p->Faction);
   indexed[i]->StartingPlanet=planet;
  }
 }
 if(leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>())) {
  const auto flags=static_cast<Settings_AAP*>(settings)->Flags;
  if(!(flags&0x20) || (flags&1)) for(std::int32_t i=0;i<players->Count;++i) if(auto* p=players->Indexed[i]) Ensure_Player_Construction_AAI(p);
 }
 for(std::int32_t i=0;i<count;++i) if(auto* object=first[i]) {
  const float radius=object->Type->FactionRadius;
  // comiss 0,radius; jb: unordered follows the radius-query path too.
  if(!(0.0f>=radius)) {
   std::memcpy(point,object->Position,sizeof point);
   auto* nearby=static_cast<Object_List_AAP*>(Filter_Objects_KX((*engine::modes::Manager_Field<Mode_AAP*,0x38>())->Objects,3,-1,-1,point,radius,0x7fffffff,-1));
   for(std::int32_t j=0;j<nearby->Count;++j) if(void* other=nearby->Data[j]) {
    // signature from call site 140292436: rcx other, edx=3, rax interface, slot 2.
    void* iface=Slot_AAP<void*(*)(void*,std::uint32_t)>(other,2)(other,3);
    if(iface) Append_Unteamed_Object_CC(iface,object);
   }
  } else {
   // signature from call site 140292387: rcx object, edx=3, rax interface, slot 2.
   void* iface=Slot_AAP<void*(*)(void*,std::uint32_t)>(object,2)(object,3);
   if(iface) Append_Unteamed_Object_CC(iface,object);
  }
 }
 if(copy.Data) Free_Dynamic_AAP(copy.Data,copy.Capacity);
}
REIMPL_REPLACE(0x140292050,leaf::Initialize_Galactic_Players_AAP);
void Reset_Players_And_Colors_AAP(void* self,std::uint8_t preserveScoring) {
 ::players::Clear_List(self,false);
 if(!preserveScoring) {
  Reset_Scoring_Player_List_AAH(engine::ai::Get_Scoring_Manager());
 }
 ::players::Reset_Colors();
}
REIMPL_REPLACE(0x140297630,leaf::Reset_Players_And_Colors_AAP);
}

namespace {
struct Dynamic_AAP { void* Vtable; void* Data; std::uint32_t Count,Capacity; };
static_assert(offsetof(Dynamic_AAP,Data)==8);
static_assert(offsetof(Dynamic_AAP,Count)==0x10);
static_assert(offsetof(Dynamic_AAP,Capacity)==0x14);
// InternetPlayerStruct, 0x1d8-byte records: 293390 and the copy constructor 07ae70.
struct Internet_Player_AAP {
 game_stl::WString Name,Password,Description;
 std::uint8_t Pad060[0x10]; std::uint8_t AddressData[0x18]; std::uint64_t Peer;
 std::uint32_t Color; std::int32_t FactionIndex; std::uint32_t PlayerColor;
 std::uint8_t Pad09C[4]; std::int32_t Order; std::uint32_t ValueA4;
 std::uint8_t Pad0A8[0x18]; std::uint8_t AI; std::uint8_t Pad0C1[2]; std::uint8_t Local,FlagC4;
 std::uint8_t Pad0C5[3]; game_stl::WString Clan,Address;
 std::uint8_t Pad108[0x18]; Dynamic_AAP Clans; std::uint32_t Value138; std::uint8_t Pad13C[4];
 game_stl::Vector<Color_AAP> Records; std::uint32_t Value158; std::uint8_t Pad15C[0xc];
 game_stl::String Text168,Text188; std::uint8_t Pad1A8[0x10]; Dynamic_AAP Points; std::uint8_t Pad1D0[8];
};
static_assert(sizeof(Internet_Player_AAP)==0x1d8);
static_assert(offsetof(Internet_Player_AAP,Name)==0);
static_assert(offsetof(Internet_Player_AAP,Password)==0x20);
static_assert(offsetof(Internet_Player_AAP,Description)==0x40);
static_assert(offsetof(Internet_Player_AAP,AddressData)==0x70);
static_assert(offsetof(Internet_Player_AAP,Peer)==0x88);
static_assert(offsetof(Internet_Player_AAP,Color)==0x90);
static_assert(offsetof(Internet_Player_AAP,FactionIndex)==0x94);
static_assert(offsetof(Internet_Player_AAP,PlayerColor)==0x98);
static_assert(offsetof(Internet_Player_AAP,Order)==0xa0);
static_assert(offsetof(Internet_Player_AAP,ValueA4)==0xa4);
static_assert(offsetof(Internet_Player_AAP,AI)==0xc0);
static_assert(offsetof(Internet_Player_AAP,Local)==0xc3);
static_assert(offsetof(Internet_Player_AAP,FlagC4)==0xc4);
static_assert(offsetof(Internet_Player_AAP,Clan)==0xc8);
static_assert(offsetof(Internet_Player_AAP,Address)==0xe8);
static_assert(offsetof(Internet_Player_AAP,Clans)==0x120);
static_assert(offsetof(Internet_Player_AAP,Value138)==0x138);
static_assert(offsetof(Internet_Player_AAP,Records)==0x140);
static_assert(offsetof(Internet_Player_AAP,Value158)==0x158);
static_assert(offsetof(Internet_Player_AAP,Text168)==0x168);
static_assert(offsetof(Internet_Player_AAP,Text188)==0x188);
static_assert(offsetof(Internet_Player_AAP,Points)==0x1b8);
struct Internet_List_AAP { void* Vtable; Internet_Player_AAP* Data; std::int32_t Count; };
static_assert(offsetof(Internet_List_AAP,Data)==8);
static_assert(offsetof(Internet_List_AAP,Count)==0x10);
struct Faction_Table_AAP { std::uint8_t Pad00[0x10]; game_stl::String** Factions; std::int32_t Count; };
static_assert(offsetof(Faction_Table_AAP,Factions)==0x10);
static_assert(offsetof(Faction_Table_AAP,Count)==0x18);
struct Faction_AAP { game_stl::String Name; std::uint8_t Pad20[0x48]; std::uint8_t PlayerName[0x20]; };
static_assert(offsetof(Faction_AAP,PlayerName)==0x68);
void Destroy_Required_Player_AAP(Internet_Player_AAP* p) {
 reimpl::use_original_vtable(&p->Points,0x1407ff920);
 if(p->Points.Data) { Free_Dynamic_AAP(p->Points.Data,p->Points.Capacity); p->Points.Capacity&=0x80000000u; p->Points.Data=nullptr; p->Points.Count=0; }
 game_stl::Tidy(&p->Text188); game_stl::Tidy(&p->Text168);
 if(p->Records.First) game_stl::Free_Storage(&p->Records);
 reimpl::use_original_vtable(&p->Clans,0x1407ff910);
 if(p->Clans.Data) {
  if(p->Clans.Capacity&0x80000000u) Free_Dynamic_AAP(p->Clans.Data,p->Clans.Capacity);
  else leaf::Destroy_Record28_Vector(p->Clans.Data,3);
  p->Clans.Capacity&=0x80000000u; p->Clans.Data=nullptr; p->Clans.Count=0;
 }
 leaf::Tidy_WString_Member_Entry(&p->Address); leaf::Tidy_WString_Member_Entry(&p->Clan);
 leaf::Tidy_WString_Member_Entry(&p->Description); leaf::Tidy_WString_Member_Entry(&p->Password); leaf::Tidy_WString_Member_Entry(&p->Name);
}
game_stl::String* Faction_Name_AAP(std::int32_t index) { return reimpl::original<game_stl::String*(*)(void*,std::int32_t)>(0x140331d10)((&engine::factions::Primary()),index); }
void Mark_Faction_AAP(AnimationBits* used,const game_stl::String* name) {
 const auto index=static_cast<std::int32_t>(leaf::Find_Lobby_Pointer_Index((&engine::factions::Primary()),name));
 used->Data[index>>3]|=static_cast<std::uint8_t>(1u<<(index&7));
}
}
namespace leaf {
void Create_Default_Players_AAP(void* self,std::uint8_t defaultsOnly) {
 auto* players=static_cast<Player_List_AAP*>(self);
 Reset_Players_And_Colors_AAP(self,defaultsOnly);
 auto* factions=reinterpret_cast<Faction_Table_AAP*>(&engine::factions::Primary());
 AnimationBits used; construct_animation_bits(&used,factions->Count);
 struct Used_Bits_Cleanup{AnimationBits* Value;~Used_Bits_Cleanup(){clear_animation_auxiliary_storage(Value);}} usedCleanup{&used};
 Fill_Bit_Array_KK(&used,0);
 std::int32_t nextId=0;
 auto* required=static_cast<Internet_List_AAP*>(::players::Required_Players());
 if(required && !defaultsOnly) {
  const auto count=required->Count;
  const bool sortByFaction=*engine::modes::Manager_Field<std::int32_t,0x20>()==1;
  for(std::int32_t pass=0;pass<count;++pass) for(std::int32_t i=0;i<count-1;++i) {
   auto* data=required->Data;
   const bool swap=sortByFaction?data[i+1].FactionIndex<data[i].FactionIndex:data[i+1].Order<data[i].Order;
   if(swap) {
    Internet_Player_AAP temp; Copy_Internet_Player_UP(&temp,&data[i]);
    required=static_cast<Internet_List_AAP*>(::players::Required_Players());
    Assign_Configuration_TR(&required->Data[i],&required->Data[i+1]);
    required=static_cast<Internet_List_AAP*>(::players::Required_Players());
    Assign_Configuration_TR(&required->Data[i+1],&temp); Destroy_Required_Player_AAP(&temp);
    required=static_cast<Internet_List_AAP*>(::players::Required_Players());
   }
  }
  for(std::int32_t i=0;i<required->Count;++i) {
   auto* p=&required->Data[i]; auto* faction=Faction_Name_AAP(p->FactionIndex);
   const char* address=reimpl::original<const char*(*)(const void*)>(0x140202430)(p->AddressData);
   Debug_Printf("PlayerListClass::Create_Default_Players -- RequiredPlayer: %d, %ls(%s), Local: %d, %s\n",i,p->Name.c_str(),faction->c_str(),p->Local!=0,address);
   required=static_cast<Internet_List_AAP*>(::players::Required_Players());
  }
  Internet_Player_AAP* local=nullptr; std::int32_t localIndex=0;
  for(std::int32_t i=0;i<required->Count;++i) if(required->Data[i].Local && !required->Data[i].AI) { local=&required->Data[i]; localIndex=i; break; }
  if(local) {
   auto* faction=Faction_Name_AAP(local->FactionIndex);
   // Index lookup occurs before creating the player, just like 140293b50.
   const auto factionIndex=static_cast<std::int32_t>(Find_Lobby_Pointer_Index((&engine::factions::Primary()),faction));
   Create_Player_TR(self,local,1,localIndex,local->Color,faction->c_str(),nullptr);
   players->Owned.First[players->Current]->Value394=local->ValueA4;
   players->Owned.First[players->Current]->Local=local->FlagC4;
   players->Owned.First[players->Current]->Color=local->PlayerColor;
   players->Owned.First[players->Current]->Value484=local->Value138;
   used.Data[factionIndex>>3]|=static_cast<std::uint8_t>(1u<<(factionIndex&7));
   required=static_cast<Internet_List_AAP*>(::players::Required_Players());
   const auto total=required->Count;
   for(std::int32_t i=0;i<total;++i) {
    auto* p=&required->Data[i];
    if(p && p!=local) {
     faction=Faction_Name_AAP(p->FactionIndex); Mark_Faction_AAP(&used,faction);
     Create_Player_TR(self,p,p->AI==0,i,p->Color,faction->c_str(),&p->Peer);
     players->Owned.Last[-1]->Local=0; players->Owned.Last[-1]->AI=p->AI;
     players->Owned.Last[-1]->Value3BC=p->Value158; players->Owned.Last[-1]->Value394=p->ValueA4;
     players->Owned.Last[-1]->Value484=p->Value138; players->Owned.Last[-1]->Color=p->PlayerColor;
     required=static_cast<Internet_List_AAP*>(::players::Required_Players());
    }
   }
   nextId=required->Count;
  }
 }
 std::uint8_t bit=1;
 for(std::int32_t i=0;i<factions->Count;++i) {
  if(!(used.Data[i>>3]&bit)) {
   auto* faction=reinterpret_cast<Faction_AAP*>(factions->Factions[i]);
   if(faction) {
    const auto color=*engine::modes::Manager_Field<std::uint8_t,0xb0>()?-1:i+10;
    Create_Player_TR(self,faction->PlayerName,0,nextId,static_cast<std::uint32_t>(color),faction->Name.c_str(),nullptr); ++nextId;
   }
  }
  bit=static_cast<std::uint8_t>((bit<<1)|(bit>>7));
 }
 ::players::Rebuild_Index(self); Set_Player_Relations_SP(self);
}
REIMPL_REPLACE(0x140293390,leaf::Create_Default_Players_AAP);
}

namespace {
// GameModeManagerClass fields touched by Start_Game (28e890).
struct Mode_Manager_AAP {
 std::uint8_t Pad00[0x18]; std::uint32_t GameKind; std::int32_t ModeKind;
 std::uint8_t Pad20[0xc]; std::uint32_t Counter; std::uint8_t Pad30[8]; void* Active;
 Dynamic_AAP Modes; std::uint8_t Pad58[0x59]; std::uint8_t Starting;
 std::uint8_t PadB2[0xa]; std::uint8_t Options[0x24]; std::uint32_t Seed,AlternateSeed;
 std::uint8_t UseAlternate; std::uint8_t PadE9[7]; std::uint8_t Pending[0x90]; std::uint8_t Vote[0x50];
 std::uint64_t Value1D0; std::uint8_t Flag1D8; std::uint8_t Pad1D9[3]; std::uint32_t Value1DC;
 std::uint8_t Flag1E0; std::uint8_t Flags1E1[2]; std::uint8_t Pad1E3; std::uint8_t Flag1E4;
 std::uint8_t Pad1E5[3]; std::uint32_t StartedAt,Elapsed; std::uint8_t Pad1F0[4]; std::int32_t SavedMode;
};
static_assert(offsetof(Mode_Manager_AAP,GameKind)==0x18);
static_assert(offsetof(Mode_Manager_AAP,ModeKind)==0x1c);
static_assert(offsetof(Mode_Manager_AAP,Counter)==0x2c);
static_assert(offsetof(Mode_Manager_AAP,Active)==0x38);
static_assert(offsetof(Mode_Manager_AAP,Modes)==0x40);
static_assert(offsetof(Mode_Manager_AAP,Starting)==0xb1);
static_assert(offsetof(Mode_Manager_AAP,Options)==0xbc);
static_assert(offsetof(Mode_Manager_AAP,Seed)==0xe0);
static_assert(offsetof(Mode_Manager_AAP,AlternateSeed)==0xe4);
static_assert(offsetof(Mode_Manager_AAP,UseAlternate)==0xe8);
static_assert(offsetof(Mode_Manager_AAP,Pending)==0xf0);
static_assert(offsetof(Mode_Manager_AAP,Vote)==0x180);
static_assert(offsetof(Mode_Manager_AAP,Value1D0)==0x1d0);
static_assert(offsetof(Mode_Manager_AAP,Flag1D8)==0x1d8);
static_assert(offsetof(Mode_Manager_AAP,Value1DC)==0x1dc);
static_assert(offsetof(Mode_Manager_AAP,Flag1E0)==0x1e0);
static_assert(offsetof(Mode_Manager_AAP,Flags1E1)==0x1e1);
static_assert(offsetof(Mode_Manager_AAP,Flag1E4)==0x1e4);
static_assert(offsetof(Mode_Manager_AAP,StartedAt)==0x1e8);
static_assert(offsetof(Mode_Manager_AAP,Elapsed)==0x1ec);
static_assert(offsetof(Mode_Manager_AAP,SavedMode)==0x1f4);
struct Galactic_Mode_AAP { std::uint8_t Pad000[0x340]; std::uint8_t Flag; std::uint8_t Pad341[7]; game_stl::String Name; };
static_assert(offsetof(Galactic_Mode_AAP,Flag)==0x340);
static_assert(offsetof(Galactic_Mode_AAP,Name)==0x348);
struct Battle_Name_AAP { game_stl::String Name; std::uint8_t Pad020[0xab]; std::uint8_t Flag; };
static_assert(offsetof(Battle_Name_AAP,Flag)==0xcb);
}
namespace leaf {
void Start_Game_Mode_AAP(void* self,std::int32_t modeKind,void* battle) {
 auto* manager=static_cast<Mode_Manager_AAP*>(self); manager->Starting=1;
 ::players::Reset_Deferred_Players();
 manager->Value1D0=0; manager->Flag1D8=0; manager->Value1DC=0;
 manager->Flags1E1[0]=0; manager->Flags1E1[1]=0; manager->Flag1E0=0; manager->Flag1E4=0;
 void* statistics=::players::ship_names::Get();
 ::players::ship_names::Reset_Cursors(statistics);
 const char* battleName="NULL";
 if(battle) { engine::saves::Invasion_Notification_Flag()=0; battleName=static_cast<game_stl::String*>(battle)->c_str(); }
 game_stl::String text;
 void* conversion=foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Subgame_Mode);
 // signature from call site 14028e921: rcx registry, rdx output string,
 // r8 sign-extended mode, full rax string result; slot 2.
 auto* name=Slot_AAP<game_stl::String*(*)(void*,void*,std::int64_t)>(conversion,2)(conversion,&text,modeKind);
 engine::verbose::Log("mode", "starting %s name=%s", name->c_str(), battleName);
 Debug_Printf("GameModeManagerClass::Start_Game -- Starting %s Mode: %s.\n",name->c_str(),battleName);
 // The original only frees text here; it does not reset the dead local.
 if(text.Capacity>=16) game_stl::Deallocate_Bytes(text.Pointer,text.Capacity+1);
 if(manager->SavedMode==-1) {
  audio::Reset_Speech_Conversation(); audio::Cancel_SFX_Conversation();
  Kill_All_Active_Speech_WD(audio::Speech_Field<void,0x0>(),0);
 }
 Weather_Fade_Out_Active_Loop_BZ(static_cast<void*>(&audio::Weather_Audio())); Clear_Radar_Entries_PA(engine::graphics::Radar_Field<void,0x0>());
 const bool first=manager->Modes.Count==0;
 if(first) {
  if(*engine::video::Field<void*,0x140b30690>()) Stop_Movie_Rendering_RN();
  Set_Grid_Dims_From_Mode(engine::simulation::Synchronizer_Field<void,0x0>());
  engine::simulation::Seed_From_Mode_Manager(manager);
  manager->Counter=0;
  void* flags=engine::ai::Get_The_AI(); tiny::Store_Dword_Field<0x8,0x01010101>(flags);
  Create_Default_Players_AAP(::players::Primary_Field<void>(),0);
  Set_Name_And_Player_Records_TZ(manager->Vote,"PENDING_TACTICAL_BATTLE_VOTE");
  tiny::Store_Byte_Field<0x44,0>(manager->Vote);
 } else {
  // signature from call site 14028ea5b: rcx active mode; slot 10; no return read.
  Slot_AAP<void(*)(void*)>(manager->Active,10)(manager->Active);
 }
 void* mode=nullptr;
 if(modeKind==0) {
  void* storage=game_stl::Game_New(0x378);
  if(storage) mode=engine::modes::Construct_Galactic_Mode(storage);
 } else if(modeKind==1 || modeKind==2) {
  mode=engine::modes::Allocate_Mode(modeKind==1?engine::modes::Mode_Kind::Land:engine::modes::Mode_Kind::Space);
  manager->Elapsed=0; manager->StartedAt=engine::timing::Clock_Ticks();
 }
 if(mode) {
  const auto capacity=static_cast<std::int32_t>(manager->Modes.Capacity<<1)>>1;
  if(capacity<=static_cast<std::int32_t>(manager->Modes.Count)) {
   const auto growth=capacity/10<10?10:capacity/10;
   Resize_Pointer_Vector_BV(&manager->Modes,static_cast<std::uint32_t>(capacity+growth),0,1);
  }
  if(static_cast<std::int32_t>(manager->Modes.Count)>0) Move_Qword_Range_JK(&manager->Modes,1,0,manager->Modes.Count);
  *static_cast<void**>(manager->Modes.Data)=mode; ++manager->Modes.Count;
  // signatures from 14028eb59/66/6f: rcx mode, edx game kind, r8d mode
  // for slot 1; rcx only for slots 3 and 6, all results ignored.
  Slot_AAP<void(*)(void*,std::uint32_t,std::int32_t)>(mode,1)(mode,manager->GameKind,modeKind);
  manager->Active=mode;
  Slot_AAP<void(*)(void*)>(mode,3)(mode); Slot_AAP<void(*)(void*)>(mode,6)(mode);
  Refresh_Cursor_PS(engine::input::Get_Cursor_Manager()); manager->ModeKind=modeKind;
  if(battle && !modeKind) {
   auto* galactic=static_cast<Galactic_Mode_AAP*>(mode); galactic->Flag=static_cast<Battle_Name_AAP*>(battle)->Flag;
   auto* source=static_cast<game_stl::String*>(battle);
   if(&galactic->Name!=source) Assign_String_TA(&galactic->Name,source->c_str(),source->Size);
  }
 }
 if(first && modeKind) {
  void* players=::players::Primary_Field<void>();
  Initialize_Galactic_Players_AAP(players,manager->GameKind,battle,manager->Options);
  Refresh_Income_Values_NF(players,manager->GameKind,battle,manager->Options);
  Update_Player_Technology_YL(players,reinterpret_cast<void*>(static_cast<std::uintptr_t>(manager->GameKind)),battle,manager->Options);
  Apply_AI_Player_Names_AAK(players,reinterpret_cast<void*>(static_cast<std::uintptr_t>(manager->GameKind)),battle);
  Notify_Mode_Objects((*engine::modes::Manager_Field<Mode_AAP*,0x38>())->Objects,battle);
  const auto kind=manager->GameKind;
  if(((kind-1u)&0xfffffffcu) || kind==3) Select_Named_Item_SW(players,kind,battle,nullptr);
 }
 const auto kind=manager->GameKind;
 if(((kind-1u)&0xfffffffcu) || kind==3) Set_Mode_Difficulty_NS(engine::simulation::Synchronizer_Field<void,0x0>(),*player_profile::Field<std::uint32_t>(&PlayerProfileClass::TacticalGameSpeed),*player_profile::Field<std::uint32_t>(&PlayerProfileClass::StrategicGameSpeed));
 Select_Mode_Value_NA(engine::simulation::Synchronizer_Field<void,0x0>()); *engine::simulation::Synchronizer_Field<std::uint8_t,0x34>()=0;
 manager->Starting=0; Reset_Record_Strings_Entry(manager->Pending);
}
REIMPL_REPLACE(0x14028e890,leaf::Start_Game_Mode_AAP);
}

namespace {
// Extended GameMode fields consumed by map loading.
struct Map_Mode_AAP { void* Vtable; std::uint8_t Pad008[0x10]; void* Objects; void* Secondary; std::uint8_t Pad028[0x1d8]; engine::maps::Load_Progress_Callback LoadContext; };
static_assert(offsetof(Map_Mode_AAP,Objects)==0x18);
static_assert(offsetof(Map_Mode_AAP,Secondary)==0x20);
static_assert(offsetof(Map_Mode_AAP,LoadContext)==0x200);
struct Weapon_Type_AAP { std::uint8_t Pad000[0xf8]; game_stl::String Name; std::uint8_t Pad118[0x1ccc]; std::int32_t WeaponIndex; };
static_assert(offsetof(Weapon_Type_AAP,Name)==0xf8);
static_assert(offsetof(Weapon_Type_AAP,WeaponIndex)==0x1de4);
struct Weapon_Faction_AAP { game_stl::String Name; std::uint8_t Pad020[0x2088]; std::uint8_t Active; std::uint8_t Pad20A9[0xa5f]; Weapon_Type_AAP* WeaponA; std::uint8_t Pad2B10[8]; Weapon_Type_AAP* WeaponB; };
static_assert(offsetof(Weapon_Faction_AAP,Active)==0x20a8);
static_assert(offsetof(Weapon_Faction_AAP,WeaponA)==0x2b08);
static_assert(offsetof(Weapon_Faction_AAP,WeaponB)==0x2b18);
struct Map_Player_AAP { std::uint8_t Pad00[0x28]; game_stl::WString Name; std::uint8_t Pad48[4]; std::int32_t Id; std::uint8_t Pad50[0x18]; Weapon_Faction_AAP* Faction; };
static_assert(offsetof(Map_Player_AAP,Name)==0x28);
static_assert(offsetof(Map_Player_AAP,Id)==0x4c);
static_assert(offsetof(Map_Player_AAP,Faction)==0x68);
struct Map_Object_AAP { std::uint8_t Pad00[0x78]; float Position[3],Angles[3]; std::uint8_t Pad090[0x208]; Object_Type_AAP* Type; };
static_assert(offsetof(Map_Object_AAP,Position)==0x78);
static_assert(offsetof(Map_Object_AAP,Angles)==0x84);
static_assert(offsetof(Map_Object_AAP,Type)==0x298);
std::int32_t Map_Player_Count_AAP() {
 auto* players=::players::Primary_Field<game_stl::Vector<void*>>();
 return static_cast<std::int32_t>((reinterpret_cast<std::intptr_t>(players->Last)-reinterpret_cast<std::intptr_t>(players->First))>>3);
}
Map_Player_AAP* Map_Player_At_AAP(std::int32_t i) { return ::players::Native_Index_Lookup<Map_Player_AAP*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),i); }
game_stl::String Small_String_AAP(const char* source,std::size_t count) {
 game_stl::String text; text.Pointer=nullptr; text.Size=count; text.Capacity=15; std::memcpy(text.Buffer,source,count); text.Buffer[count]=0; return text;
}
}
namespace leaf {
bool Load_Map_AAP(const void* filename,std::int32_t requested,std::uint32_t player,std::uint32_t gameKind,std::uint8_t standalone) {
 auto* name=static_cast<const game_stl::String*>(filename);
 std::int32_t limit=requested>-1?requested:5;
 std::int32_t values[8]={0,-1,1,1,1,0,0,0};
 game_stl::WString wide[3];
 for(auto& text:wide) { text.Pointer=nullptr; text.Size=0; text.Capacity=7; }
 std::uint8_t flag=0;
 std::uint64_t* storage=nullptr; std::uint32_t capacity=0;
 *engine::application::Startup_Field<std::uint8_t >(&engine::application::Startup().Recording_Auxiliary)=0;
 engine::maps::Prepare_Map_Art();
 foundation::reset_reference_fixups();
 Debug_Printf("SaveLoadManagerClass::Load_Map - file name is '%s'\n",name->c_str());
 bool result=false;
 {
  FileClass file(name->c_str());
  if(file.FileClass::Open(0,false)) {
   {
    RAMFileClass ram(name->c_str()); ram.Copy_From_File(&file); file.FileClass::Close();
    Debug_Printf("::: Loading map '%s' :::\n",name->c_str());
    void* allocation=game_stl::Game_New(0x38);
    auto* reader=allocation?::new(allocation) ChunkReaderClass(&ram):nullptr;
    while(reader->ChunkReaderClass::Open_Chunk()) {
     switch(reader->ChunkReaderClass::Cur_Chunk_Id()) {
      case 0:
       while(reader->ChunkReaderClass::Open_Micro_Chunk()) {
        const auto id=reader->ChunkReaderClass::Cur_Micro_Chunk_Id();
        if(id<8) reader->ChunkReaderClass::Read(&values[id],4,nullptr);
        else if(id>=8 && id<=10) reader->ChunkReaderClass::Read_WString(reinterpret_cast<std::wstring*>(&wide[id-8]),nullptr);
        else if(id==18) reader->ChunkReaderClass::Read(&flag,1,nullptr);
        reader->ChunkReaderClass::Close_Micro_Chunk();
       }
       break;
      case 1: {
       const auto kind=*engine::modes::Manager_Field<void*,0x38>()?*engine::modes::Manager_Field<std::uint32_t,0x18>():gameKind;
       Initialize_Editor_Context_WU(engine::modes::Manager_Field<void,0x0>(),kind,engine::text::Startup_Font(engine::text::Startup_Font_Kind::Object_Name));
       Start_Game_Mode_AAP(engine::modes::Manager_Field<void,0x0>(),values[1],nullptr);
       engine::ui::Release_Menu_Background();
       auto* mode=*engine::modes::Manager_Field<Map_Mode_AAP*,0x38>();
       if(mode) {
        Set_Weather_Choice_YX(mode,static_cast<std::uint32_t>(values[6]),1);
        if(limit>values[3]) limit=values[3];
        if(values[5]!=3) player=0xffffffffu;
        if(const auto context=engine::maps::Load_Progress()) mode->LoadContext=context;
        // signature from call site 140056ad4: slot 15, rcx mode, rdx reader,
        // r8d=0, r9d limit, stack dword player. Return unused.
        Slot_AAP<void(*)(void*,void*,std::uint32_t,std::int32_t,std::uint32_t)>(mode,15)(mode,reader,0,limit,player);
        // signature from 140056add: rcx mode only, slot 73; no return read.
        Slot_AAP<void(*)(void*)>(mode,73)(mode); Rebuild_Mode_Shared_Mask_MZ(mode);
        if(standalone) {
         // signature from 140056afe: rcx mode only, slot 84; result ignored.
         Slot_AAP<void(*)(void*)>(mode,84)(mode);
        } else {
         // signature from 140056b06: slot 28, rcx mode, eax mode kind.
         const auto kindNow=Slot_AAP<std::int32_t(*)(void*)>(mode,28)(mode);
         if(kindNow==1 || kindNow==2) engine::graphics::Enqueue_Before(+[](void* object) { (void)leaf::GameMode_Post_Load_RV(object,0,0,0); },mode);
        }
       }
       break;
      }
      case 3: {
       std::int32_t count=0; reader->ChunkReaderClass::Read(&count,4,nullptr);
       if(count) {
        // Capacity's high bit starts clear and remains clear after the btr at
        // 140056a1b. Consequently the HeapAlloc branches are unreachable here.
        const auto n=static_cast<std::uint64_t>(static_cast<std::int64_t>(count));
        const auto bytes=n>~std::uint64_t{0}/8?~std::uint64_t{0}:n*8;
        auto* fresh=static_cast<std::uint64_t*>(reimpl::original<void*(*)(std::uint64_t)>(0x140769c9c)(bytes));
        if(fresh) for(std::uint64_t i=0;i<n;++i) fresh[i]=0;
        if(storage) {
         const auto oldCount=static_cast<std::int32_t>(capacity<<1)>>1;
         const auto copyCount=count<oldCount?count:oldCount;
         for(std::int32_t i=0;i<copyCount;++i) fresh[i]=storage[i];
         game_stl::Game_Delete(storage,0);
        }
        storage=fresh;
        reader->ChunkReaderClass::Read(storage,static_cast<std::int32_t>(static_cast<std::uint32_t>(count)*8),nullptr);
        capacity=(capacity&0x80000000u)|(static_cast<std::uint32_t>(count)&0x7fffffffu);
       }
       break;
      }
      case 0x201: {
       Initialize_Editor_Context_WU(engine::modes::Manager_Field<void,0x0>(),3,engine::text::Startup_Font(engine::text::Startup_Font_Kind::Object_Name));
       Start_Game_Mode_AAP(engine::modes::Manager_Field<void,0x0>(),1,nullptr); engine::ui::Release_Menu_Background();
       void* mode=*engine::modes::Manager_Field<void*,0x38>();
       if(mode) {
        if(limit>values[3]) limit=values[3];
        // signature from call site 1400567e3: slot 15, rcx mode, rdx reader,
        // r8b=1, r9d limit, stack dword player. Return unused.
        Slot_AAP<void(*)(void*,void*,std::uint8_t,std::int32_t,std::uint32_t)>(mode,15)(mode,reader,1,limit,player);
       }
       break;
      }
      default: break;
     }
     reader->ChunkReaderClass::Close_Chunk();
    }
    if(reader) {
     // ChunkReaderClass deleting destructor, slot 0 at 140056b5f.
     Slot_AAP<void*(*)(void*,std::uint32_t)>(reader,0)(reader,1);
    }
    ram.RAMFileClass::Close();
   }
   if(Find_Text_TQ(name->c_str(),"Skirmish_Demo_",1,1)!=-1) {
    for(std::int32_t i=0;i<Map_Player_Count_AAP();++i) {
     auto* p=Map_Player_At_AAP(i); game_stl::String text;
     auto* converted=static_cast<game_stl::String*>(Construct_Utf8_From_Wide_BV(&text,p->Name.c_str()));
     const bool empire=foundation::Compare_Case_Insensitive("Empire",converted->c_str())==0;
     if(text.Capacity>=16) game_stl::Deallocate_Bytes(text.Pointer,text.Capacity+1);
     if(empire) {
      auto ai=Small_String_AAP("BasicEmpire",11); Set_AI_Player_Name_AAB(p,&ai);
      if(ai.Capacity>=16) game_stl::Deallocate_Bytes(ai.Pointer,ai.Capacity+1);
     }
    }
   }
   Complete_Reference_Fixups_PH();
   if(standalone) {
    // Cross-group 28bc80 reads only rcx, all return paths leave no value used here.
    Reset_Mode_Visibility_ABD(engine::modes::Manager_Field<void,0x0>());
    Release_Object_List_Elements_AR((*engine::modes::Manager_Field<Map_Mode_AAP*,0x38>())->Objects);
    Batch_Registry_Objects_AAH((*engine::modes::Manager_Field<Map_Mode_AAP*,0x38>())->Secondary,0);
    Update_Shadow_Graphics_WV(engine::modes::Manager_Field<void,0x0>());
   }
   auto* active=*engine::modes::Manager_Field<Map_Mode_AAP*,0x38>();
   // signature from 140056d56: rcx active, eax mode kind; slot 28.
   if(Is_Tactical_Mode_Ready_OY(engine::modes::Manager_Field<void,0x0>()) && Slot_AAP<std::int32_t(*)(void*)>(active,28)(active)==2) {
    float point[3]={0,0,0};
    auto* objects=static_cast<Object_List_AAP*>(Filter_Objects_KX((*engine::modes::Manager_Field<Map_Mode_AAP*,0x38>())->Objects,99,-1,-1,point,0,0x7fffffff,-1));
    if(objects && objects->Count>0 && objects->Data[0]) {
     auto* anchor=static_cast<Map_Object_AAP*>(objects->Data[0]); float position[3],angles[3];
     std::memcpy(position,anchor->Position,sizeof position); std::memcpy(angles,anchor->Angles,sizeof angles);
     for(std::int32_t i=0;i<Map_Player_Count_AAP();++i) {
      auto* p=Map_Player_At_AAP(i); auto* faction=p->Faction;
      if(faction->Active!=1) continue;
      for(std::size_t j=0;j<2;++j) if(auto* weapon=j?faction->WeaponB:faction->WeaponA) {
       void* object=Create_Object_ZI((*engine::modes::Manager_Field<Map_Mode_AAP*,0x38>())->Objects,weapon,p->Id,position,angles,1,0);
       if(weapon->WeaponIndex>=0) {
        Register_Stacked_Object_ZJ(active,object);
        Debug_Printf((j?"Setting standalone space special weapon B '%s' at object '%s' for faction %s\n":"Setting standalone space special weapon A '%s' at object '%s' for faction %s\n"),weapon->Name.c_str(),anchor->Type->Name.c_str(),faction->Name.c_str());
       }
      }
     }
    }
   }
   result=true;
  }
 }
 if(storage) Free_Dynamic_AAP(storage,capacity);
 game_stl::Tidy(&wide[2]); game_stl::Tidy(&wide[1]); game_stl::Tidy(&wide[0]);
 return result;
}
REIMPL_REPLACE(0x140056480,leaf::Load_Map_AAP);
}

namespace {
struct Demo_State_AAP { std::int32_t Index; std::uint32_t Started,Previous; std::uint8_t Active,Pending; std::uint8_t Pad0E[2]; std::uint32_t SavedState; };
static_assert(offsetof(Demo_State_AAP,Index)==0);
static_assert(offsetof(Demo_State_AAP,Started)==4);
static_assert(offsetof(Demo_State_AAP,Active)==0xc);
static_assert(offsetof(Demo_State_AAP,SavedState)==0x10);
struct Hash_Node_AAP { Hash_Node_AAP* Next; Hash_Node_AAP* Previous; std::uint8_t Payload[0x28]; };
static_assert(sizeof(Hash_Node_AAP)==0x38);
static_assert(offsetof(Hash_Node_AAP,Next)==0);
static_assert(offsetof(Hash_Node_AAP,Previous)==8);
struct Hash_AAP { std::uint64_t LoadFactor; Hash_Node_AAP* Head; std::uint64_t Count; Hash_Node_AAP** First; Hash_Node_AAP** Last; Hash_Node_AAP** End; std::uint64_t Mask,MaxIndex; };
static_assert(offsetof(Hash_AAP,Head)==8);
static_assert(offsetof(Hash_AAP,Count)==0x10);
static_assert(offsetof(Hash_AAP,First)==0x18);
static_assert(offsetof(Hash_AAP,Last)==0x20);
static_assert(offsetof(Hash_AAP,MaxIndex)==0x38);
struct Demo_Mode_AAP { std::uint8_t Pad00[0x18]; void* Objects; void* Secondary; std::uint8_t Pad28[0x68]; void* Camera; };
static_assert(offsetof(Demo_Mode_AAP,Objects)==0x18);
static_assert(offsetof(Demo_Mode_AAP,Secondary)==0x20);
static_assert(offsetof(Demo_Mode_AAP,Camera)==0x90);
struct Demo_Object_AAP { std::uint8_t Pad000[0x3cb]; std::uint8_t Demo; };
static_assert(offsetof(Demo_Object_AAP,Demo)==0x3cb);
void* Create_Background_AAP(const char* name) {
 void* texture=leaf::Load_Texture_Wrapper_BT(name,1,0);
 // signature from 140023029 / 1400c6d7f: rcx texture, slot 0 AddRef;
 // no other defined argument and result ignored.
 if(texture) Slot_AAP<void(*)(void*)>(texture,0)(texture);
 void* storage=game_stl::Game_New(0x90);
 void* result=storage?leaf::Construct_Texture_Rect_OW(storage,0,0,1.0f,1.0f,texture):nullptr;
 // signature from 140023069 / 1400c6dd2: rcx texture, slot 1 Release.
 if(texture) Slot_AAP<void(*)(void*)>(texture,1)(texture);
 return result;
}
}
namespace leaf {
void Advance_Demo_Map_AAP(void* self) {
 if(!*engine::config::Game_Constants_Field<std::int32_t,0x117c0>()) return;
 auto* state=static_cast<Demo_State_AAP*>(self); state->Active=1;
 state->SavedState=*engine::application::Startup_Field<std::uint32_t >(&engine::application::Startup().Sync_Filter);
 *audio::Music_Field<std::uint8_t,0x80>()=1; *audio::Primary_Sound_Manager_Field<std::uint8_t,0x94>()=1;
 *engine::application::Startup_Field<std::uint32_t >(&engine::application::Startup().Sync_Filter)=0; ++state->Index;
 if(state->Index>=*engine::config::Game_Constants_Field<std::int32_t,0x117c0>()) state->Index=0;
 game_stl::String map;
 Copy_String_Construct(&map,*engine::config::Game_Constants_Field<game_stl::String*,0x117b8>()+state->Index);
 if(map.Size) {
  void* background=nullptr;
  if(!*engine::ui::Primary_GUI_Field<std::uint64_t,0x98>()) {
   const void* selected=&engine::config::Splash_Name(engine::config::Game_Constants_Field<void,0x0>(),localization::Current_As<std::uint32_t>(),localization::Region_As<std::uint32_t>());
   game_stl::String splash; Copy_String_Construct(&splash,selected);
   if(!splash.Size) Assign_String_TA(&splash,"Splash.TGA",10);
   // Keep texture release after constructing the rectangle and before string tidy.
   background=Create_Background_AAP(splash.c_str()); game_stl::Tidy(&splash);
  }
  Clear_Targeting_Reticles_RV(engine::ui::HUD_Field<void,0x0>());
  engine::ui::Clear_Targeting_HUD_Lines(engine::ui::HUD_Field<void,0x0>());
  Clear_All_Game_Modes_WP(engine::modes::Manager_Field<void,0x0>()); Reset_Players_And_Colors_AAP(::players::Primary_Field<void>(),0);
  ::players::Required_Players()=nullptr; Clear_Link_SB(engine::ui::HUD_Field<void,0x0>());
  Clear_Draw_Queue_OE(engine::ui::Notifications(engine::ui::Notification_Kind::Chat)); Clear_Draw_Queue_OE(engine::ui::Notifications(engine::ui::Notification_Kind::Status));
  Reset_Interface_Resources_WL(engine::ui::Command_Bar_At<void,0x140b27f60>());
  story::Clear();
  audio::Reset_Speech_Conversation(); audio::Cancel_SFX_Conversation(); Kill_All_Active_Speech_WD(audio::Speech_Field<void,0x0>(),1);
  Clear_Stream_Entry_List(audio::Music_Field<void,0x0>()); Clear_Active_Sfx_UA(audio::Primary_Sound_Manager_Field<void,0x0>()); Weather_Fade_Out_Active_Loop_BZ(static_cast<void*>(&audio::Weather_Audio()));
  // Base GameConstants names the recording. Map geometry is the sibling
  // .ted in Maps.meg. Retain the original key for scheduled playback.
  std::string path=".\\Data\\Art\\Maps\\";
  path.append(map.c_str(),map.Size);
  if(engine::application::Base_Title()&&path.size()>=4&&
     foundation::Compare_Case_Insensitive(path.c_str()+path.size()-4,".rec")==0){
   path.replace(path.size()-4,4,".ted");
   std::fprintf(stderr,"Fork base menu map: recording=%s map=%s\n",map.c_str(),path.c_str());
  }
  foundation::set_load_flag(1);
  game_stl::String filename; filename.Pointer=nullptr; filename.Size=0; filename.Capacity=15;
  Assign_String_TA(&filename,path.c_str(),path.size());
  const bool loaded=Load_Map_AAP(&filename,0,0xffffffff,3,1);
  game_stl::Tidy(&filename);
  foundation::set_load_flag(0);
  Clear_Queue_Owner_TH(events::Scheduled_Field<void,0x0>());
  leaf::Set_Flag_If_Ok_V_Entry(events::Scheduled_Field<void,0x0>(),&map,0);
  if(background) {
   // signature from 140023357: deleting destructor slot 0, rcx/edx=1.
   Slot_AAP<void*(*)(void*,std::uint32_t)>(background,0)(background,1);
  }
  if(!loaded||!*engine::modes::Manager_Field<Demo_Mode_AAP*,0x38>()){
   game_stl::Tidy(&map);
   throw std::runtime_error("Could not load the menu scene "+path);
  }
  Set_Contained_Render_Color_XA((*engine::modes::Manager_Field<Demo_Mode_AAP*,0x38>())->Objects,0);
  Set_Contained_Render_Color_XA((*engine::modes::Manager_Field<Demo_Mode_AAP*,0x38>())->Secondary,0);
  if(void* mode=*engine::modes::Manager_Field<void*,0x38>()) {
   void* camera=static_cast<Demo_Mode_AAP*>(mode)->Camera;
   // signature from 140023393: rcx mode, full rax interface, slot 61.
   void* iface=Slot_AAP<void*(*)(void*)>(mode,61)(mode);
   if(camera && iface) Apply_Tactical_Camera_RP(iface,camera);
  }
  auto rebel=Small_String_AAP("BasicRebel",10);
  Set_AI_Player_Name_AAB(Map_Player_At_AAP(0),&rebel); if(rebel.Capacity>=16) game_stl::Deallocate_Bytes(rebel.Pointer,rebel.Capacity+1);
  game_stl::String underworld; underworld.Pointer=static_cast<char*>(game_stl::Game_New(0x20)); underworld.Size=20; underworld.Capacity=31;
  std::memcpy(underworld.Pointer,"AI_Player_Underworld\000",21);
  Set_AI_Player_Name_AAB(Map_Player_At_AAP(6),&underworld); if(underworld.Capacity>=16) game_stl::Deallocate_Bytes(underworld.Pointer,underworld.Capacity+1);
  float point[3]={0,0,0}; auto* objects=static_cast<Object_List_AAP*>(Filter_Objects_KX((*engine::modes::Manager_Field<Demo_Mode_AAP*,0x38>())->Objects,0x1a,-1,-1,point,0,0x7fffffff,-1));
  for(std::int32_t i=0;i<objects->Count;++i) static_cast<Demo_Object_AAP*>(objects->Data[i])->Demo=1;
  *engine::modes::Manager_Field<std::uint8_t,0x1e4>()=1; Start_Cinematic_AAP(engine::camera::Motion_Field<void,0x0>(),1);
  Setup_Main_Menu_AAP();
  state->Started=engine::timing::Clock_Ticks()-engine::timing::Clock_Origin();
 }
 if(map.Capacity>=16) game_stl::Deallocate_Bytes(map.Pointer,map.Capacity+1);
}
REIMPL_REPLACE(0x140022f10,leaf::Advance_Demo_Map_AAP);
void Setup_Main_Menu_AAP() {
 game_stl::String music; music.Pointer=static_cast<char*>(game_stl::Game_New(0x20)); music.Size=21; music.Capacity=31;
 std::memcpy(music.Pointer,"Main_Menu_Music_Event\000",22);
 Play_Named_Music_Event_UR(audio::Music_Field<void,0x0>(),&music,13,0,0);
 if(music.Capacity>=16) game_stl::Deallocate_Bytes(music.Pointer,music.Capacity+1);
 if(*engine::config::Game_Constants_Field<std::uint8_t,0x11e2c>()==1 && !*engine::application::Demo_Field<std::uint8_t,0xc>()) {
  engine::application::Reset_Demo_Timer(engine::application::Demo_Field<void,0x0>()); Advance_Demo_Map_AAP(engine::application::Demo_Field<void,0x0>());
 }
 engine::ui::Ensure_Menu_Background(+[]()->void* {
  game_stl::String name;game_stl::Construct_Empty(&name);
  try {
   Copy_String_Construct(&name,Type_String_Or_Default_LU(engine::config::Game_Constants_Field<void,0x0>(),localization::Current_As<std::uint32_t>()));
   if(!name.Size){const char* fallback=*reimpl::at<const char*>(0x140a118e0);Assign_String_TA(&name,fallback,std::strlen(fallback));}
   void* texture=Load_Texture_Wrapper_BT(name.c_str(),1,0);game_stl::Tidy(&name);return texture;
  }catch(...){game_stl::Tidy(&name);throw;}
 });
}
REIMPL_REPLACE(0x1400c6c30,leaf::Setup_Main_Menu_AAP);
}
