#include "game/application/development_session.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/leaf/leaf_o/leaf_api_o.hpp"
#include "game/modes/galactic_pathfinder.hpp"
#include "game/events/ev_b/attack_event.hpp"
#include "game/leaf/leaf_ad/leaf_api_ad.hpp"
#include "game/collision/collision_common.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_eh/leaf_api_eh.hpp"
#include "game/ai/selection_cache.hpp"
#include "game/ai/property_lists.hpp"
#include "game/players/control_source_query.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/vectors/cluster_pointer_vector.hpp"
#include "game/render/geometry_triangle_count.hpp"
#include "game/foundation/trivial_tree28.hpp"
#include "game/players/player_lifetime.hpp"
#include "game/players/index_lookup.hpp"
#include "game/modes/mode_dispatch.hpp"
#include "game/leaf/leaf_abd/leaf_api_abd.hpp"
#include "game/video/playback.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/render/weather_system.hpp"
#include "game/lua/script/target_recovery.hpp"
#include "game/lua/cleanup.hpp"
#include "game/ai/scoring_manager.hpp"
#include "game/ability/callbacks.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/leaf/leaf_zo/leaf_api_zo.hpp"
#include "game/render/galactic_camera.hpp"
#include "game/config/game_constants.hpp"
#include "game/ai/data_manager.hpp"
#include "game/simulation/random_state.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/mode_storage.hpp"
#include "game/modes/manager.hpp"
#include "game/modes/action_settings.hpp"
#include "game/foundation/byte_calculation.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/text/startup_fonts.hpp"
#include "game/input/cursor_manager.hpp"
#include "game/render/global_colors.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/renderable_mesh_type.hpp"
#include "game/render/texture_policy.hpp"
#include "game/render/model_access.hpp"
#include "game/localization/database.hpp"
#include "game/players/registry_access.hpp"
#include "game/net/float_quantizer.hpp"
#include "game/leaf/leaf_ach/leaf_api_ach.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_tj/leaf_api_tj.hpp"
#include "game/leaf/leaf_yp/leaf_api_yp.hpp"
#include "game/leaf/leaf_zj/leaf_api_zj.hpp"
#include "game/leaf/leaf_zy/leaf_api_zy.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_xp/leaf_api_xp.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_s/leaf_api_s.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_za/leaf_api_za.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_ci/leaf_api_ci.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include <windows.h>
#include "game/core/debug.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/leaf/leaf_aak/leaf_api_aak.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_tk/leaf_api_tk.hpp"
#include "game/leaf/leaf_tt/leaf_api_tt.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_vy/leaf_api_vy.hpp"
#include "game/leaf/leaf_xx/leaf_api_xx.hpp"
#include "game/leaf/leaf_yy/leaf_api_yy.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
#include "game/leaf/leaf_qs/leaf_api_qs.hpp"
#include "game/leaf/leaf_qr/leaf_api_qr.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include <bit>
#include "game/leaf/leaf_aac/leaf_api_aac.hpp"
#include "game/leaf/leaf_aad/leaf_api_aad.hpp"
#include "game/leaf/leaf_aab/leaf_api_aab.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_mt/leaf_api_mt.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_tf/leaf_api_tf.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_zl/leaf_api_zl.hpp"
#include "game/leaf/leaf_zf/leaf_api_zf.hpp"
#include "game/leaf/leaf_zt/leaf_api_zt.hpp"
#include "game/leaf/leaf_aaa/leaf_api_aaa.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
#include "game/leaf/leaf_zh/leaf_api_zh.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_j/leaf_api_j.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include <intrin.h>
#include "core/hook.hpp"
#include "game/leaf/leaf_aah/leaf_api_aah.hpp"
#include "game/leaf/leaf_aae/leaf_api_aae.hpp"
#include "game/leaf/leaf_aaf/leaf_api_aaf.hpp"
#include "game/leaf/leaf_yq/leaf_api_yq.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_or/leaf_api_or.hpp"
#include "game/leaf/leaf_zz/leaf_api_zz.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include <cstddef>
#include <cstdint>
#include <cmath>
#include <cstring>

namespace {
// TheGameScoringManagerClass: script and state bytes used at 486690/4868e0.
struct Scoring_Manager_AAH {
 std::uint8_t Padding[0x10]; void* Script; std::uint8_t Loaded; std::uint8_t Suppress_Reset;
};
static_assert(offsetof(Scoring_Manager_AAH,Script)==0x10);
static_assert(offsetof(Scoring_Manager_AAH,Loaded)==0x18);
static_assert(offsetof(Scoring_Manager_AAH,Suppress_Reset)==0x19);
struct Bombing_Event_AAH {
 std::uint8_t Padding[0x24]; std::int32_t Player; std::uint8_t Padding28[0x20]; float Position[3];
};
static_assert(offsetof(Bombing_Event_AAH,Player)==0x24);
static_assert(offsetof(Bombing_Event_AAH,Position)==0x48);
struct Mode_AAH { std::uint8_t Padding[0x38]; void* Bombing; };
static_assert(offsetof(Mode_AAH,Bombing)==0x38);
// A script's std::string at +0x88 (245690 is Field_Address<0x88>).
struct Script_Name_AAH { std::uint8_t Padding[0x88]; game_stl::String Name; };
static_assert(offsetof(Script_Name_AAH,Name)==0x88);
void Log_Scoring_AAH() {
 reimpl::original<void(*)(std::uint32_t,const char*,...)>(0x14027d370)(8,"%s -- \n","TheGameScoringManagerClass::Load");
}
void Drop_Scoring_Script_AAH(Scoring_Manager_AAH* manager) {engine::ai::Drop_Scoring_Script(manager);}
void Cache_Scoring_Name_AAH(Scoring_Manager_AAH* manager) {
 if(manager->Script && static_cast<Script_Name_AAH*>(manager->Script)->Name.Size) {
  auto* name=&static_cast<Script_Name_AAH*>(manager->Script)->Name;
  auto* cache=engine::ai::Get_Data_Manager();
  leaf::Cache_File_Timestamp_QQ(cache,name);
 }
}
}
namespace leaf {
// Pure forward; the target's public declaration fixes its signature.
void Cull_Excess_Controlled_Objects_AAH(void* self) { Cull_Excess_Controlled_Objects_ZZ(self); }
REIMPL_REPLACE(0x1405358f0,leaf::Cull_Excess_Controlled_Objects_AAH);

bool Reset_Scoring_Player_List_AAH(void* self) {return engine::ai::Reset_Scoring_Script(self);}
REIMPL_REPLACE(0x1404868e0,leaf::Reset_Scoring_Player_List_AAH);

void Reload_Scoring_Script_AAH(void* self,void* names) {engine::ai::Reload_Scoring_Script(self,names);}
REIMPL_REPLACE(0x1404876e0,leaf::Reload_Scoring_Script_AAH);

std::uint8_t Initialize_Scoring_Script_AAH(void* self) {return engine::ai::Initialize_Scoring_Script(self);}
REIMPL_REPLACE(0x1404889d0,leaf::Initialize_Scoring_Script_AAH);

void Execute_Bombing_Run_Event_AAH(void* self) {
 auto* event=static_cast<Bombing_Event_AAH*>(self);
 for(std::int32_t i=0;i<3;++i) event->Position[i]=net::Quantize_Range(net::Event_Quantizers().data(),event->Position[i],i+1);
 if(static_cast<float>(foundation::Absolute(static_cast<double>(event->Position[2])))<0.0001f) event->Position[2]=0.0f;
 void* bombing=(*engine::modes::Manager_Field<Mode_AAH*,0x38>())->Bombing;
 if(bombing && Position_Is_Outside_Protection_OR(bombing,event->Player,event->Position)) Request_Bombing_Run_ZZ(bombing,event->Player,event->Position);
}
REIMPL_REPLACE(0x1405246d0,leaf::Execute_Bombing_Run_Event_AAH);

static std::uint32_t Load_Scoring_Manager_Impl_AAH(void* self,void* reader) {
 auto* manager=static_cast<Scoring_Manager_AAH*>(self);
 game_stl::String name; game_stl::Construct_Empty(&name); name.Pointer=nullptr;
 return engine::lua::With_Cleanup(&name,engine::lua::Tidy_String,[&]()->std::uint32_t{
 std::uint8_t success=1;
 while(static_cast<ChunkReaderClass*>(reader)->Open_Chunk()) {
  const auto chunk=static_cast<ChunkReaderClass*>(reader)->Cur_Chunk_Id();
  if(chunk==0) success &= static_cast<std::uint8_t>(static_cast<ChunkReaderClass*>(reader)->Read_String(reinterpret_cast<std::string*>(&name),nullptr));
  else if(chunk==1) {
   Drop_Scoring_Script_AAH(manager); Log_Scoring_AAH();
   Attach_Scoring_Script_AAE(self,name.c_str(),1,0);
   if(engine::ai::Scoring_Retiring(self))return 0;
   if(manager->Script){auto* script=manager->Script;auto* state=*reinterpret_cast<lua50::lua_State**>(static_cast<char*>(script)+0x58);
    engine::lua::With_Target_Recovery(state,[&]{success &= Load_Script_ZF(script,reader);});
   }else success=0;
  } else if(chunk==2) {
   while(static_cast<ChunkReaderClass*>(reader)->Open_Micro_Chunk()) {
    const auto micro=static_cast<ChunkReaderClass*>(reader)->Cur_Micro_Chunk_Id();
    if(micro==3) static_cast<ChunkReaderClass*>(reader)->Read(&manager->Loaded,1,nullptr);
    else if(micro==4) {
     std::uint64_t id=0;
     success &= static_cast<std::uint8_t>(static_cast<ChunkReaderClass*>(reader)->Read(&id,8,nullptr));
     foundation::register_saved_identity(id,reinterpret_cast<std::uint64_t>(self));
    }
    static_cast<ChunkReaderClass*>(reader)->Close_Micro_Chunk();
   }
  }
  static_cast<ChunkReaderClass*>(reader)->Close_Chunk();
 }
 return success;
 });
}
std::uint32_t Load_Scoring_Manager_AAH(void* self,void* reader){
 struct Context{void* Self;void* Reader;} context{self,reader};
 return engine::ai::Run_Scoring_Operation(self,+[](void* p)->std::uint32_t{auto& c=*static_cast<Context*>(p);return Load_Scoring_Manager_Impl_AAH(c.Self,c.Reader);},&context,false);
}
REIMPL_REPLACE(0x140486690,leaf::Load_Scoring_Manager_AAH);
}

namespace {
#define FIELD_AAH(T,F,O) static_assert(offsetof(T,F)==O)
template<class F> F Slot_AAH(void* p,std::size_t slot) {return (*static_cast<F**>(p))[slot];}
// LandModeClass member lifetimes, evidenced by 3b58b0.
struct Land_Storage_AAH {
 std::uint8_t Pad[0x328]; void* Fog;void* Secondary;void* Weather;std::uint64_t Unused340;
 std::uint8_t Collections[0x40];void* Formation;void* Collision;void* Waypoints;
 game_stl::Vector<void*> References;std::uint8_t Regions[0x40];std::uint8_t HeroClash[0x38];
};
FIELD_AAH(Land_Storage_AAH,Fog,0x328);FIELD_AAH(Land_Storage_AAH,Secondary,0x330);FIELD_AAH(Land_Storage_AAH,Weather,0x338);
FIELD_AAH(Land_Storage_AAH,Collections,0x348);FIELD_AAH(Land_Storage_AAH,Formation,0x388);FIELD_AAH(Land_Storage_AAH,Collision,0x390);FIELD_AAH(Land_Storage_AAH,Waypoints,0x398);FIELD_AAH(Land_Storage_AAH,References,0x3a0);FIELD_AAH(Land_Storage_AAH,Regions,0x3b8);FIELD_AAH(Land_Storage_AAH,HeroClash,0x3f8);
void Release_AAH(void* p) {if(p) Slot_AAH<void(*)(void*)>(p,1)(p);}
// Signature from call sites 3b593d/3b596b/3b5999, rcx receiver and edx flags=1.
void Delete_Virtual_AAH(void* p) {if(p) Slot_AAH<void*(*)(void*,std::uint32_t)>(p,0)(p,1);}
struct Script_References_AAH {std::uint8_t Pad[0x138];game_stl::Vector<void*> Values;};
FIELD_AAH(Script_References_AAH,Values,0x138);
struct Owner_AAH {std::uint8_t Pad[0x28];GameObjectClass* Object;};
FIELD_AAH(Owner_AAH,Object,0x28);
struct Locomotor_AAH {std::uint8_t Pad[0x1f0];void* Queue;};
FIELD_AAH(Locomotor_AAH,Queue,0x1f0);
struct Position_AAH {float X,Y,Z;};
// DestinationClass stack object at 63d2e0: 0x68 bytes, three vector triples then metadata.
struct Destination_AAH {
 Position_AAH Position,Facing,Offset;std::uint32_t Kind;void* Target;std::uintptr_t Auxiliary;
 std::uint32_t Value;Position_AAH Direction;std::uint32_t Flags,Extra4c,Extra50;float Weight;
 std::uint32_t Extra58,Options,Extra60,Padding;
};
FIELD_AAH(Destination_AAH,Position,0);FIELD_AAH(Destination_AAH,Facing,0xc);FIELD_AAH(Destination_AAH,Offset,0x18);FIELD_AAH(Destination_AAH,Kind,0x24);FIELD_AAH(Destination_AAH,Target,0x28);FIELD_AAH(Destination_AAH,Auxiliary,0x30);FIELD_AAH(Destination_AAH,Value,0x38);FIELD_AAH(Destination_AAH,Direction,0x3c);FIELD_AAH(Destination_AAH,Flags,0x48);FIELD_AAH(Destination_AAH,Extra4c,0x4c);FIELD_AAH(Destination_AAH,Extra50,0x50);FIELD_AAH(Destination_AAH,Weight,0x54);FIELD_AAH(Destination_AAH,Extra58,0x58);FIELD_AAH(Destination_AAH,Options,0x5c);FIELD_AAH(Destination_AAH,Extra60,0x60);static_assert(sizeof(Destination_AAH)==0x68);
Destination_AAH Make_Destination_AAH() {
 Destination_AAH d;d.Position={0,0,0};d.Facing={0,0,0};
 d.Offset={std::bit_cast<float>(0x5d5e0b6bu),std::bit_cast<float>(0x5d5e0b6bu),std::bit_cast<float>(0x5d5e0b6bu)};d.Kind=3;d.Value=0;d.Direction={0,0,0};d.Flags=0;d.Extra4c=0x3f;d.Extra50=0;d.Weight=std::bit_cast<float>(0x5d5e0b6bu);d.Extra58=0;d.Options=0;d.Extra60=0x1000001;return d;
}
}
namespace leaf {
void* Destroy_Land_Mode_AAH(void* self,std::uint32_t flags) {
 auto* mode=static_cast<Land_Storage_AAH*>(self);*static_cast<const void**>(self)=engine::modes::Native_Mode_Table(engine::modes::Mode_Kind::Land).data();
 // Signature from call sites 3b58df,3b5906,3b59e1/3/5: slot 1, rcx only.
 if(mode->Fog) {Release_AAH(mode->Fog);mode->Fog=nullptr;}
 Set_Weather_Source_ZT(static_cast<void*>(&engine::graphics::Weather_System()),nullptr);
 if(mode->Weather) {Release_AAH(mode->Weather);mode->Weather=nullptr;}
 engine::modes::Clear_Land_Player_Settings(self);
 if(mode->Formation) {Clear_Formation_Vector_AAB(mode->Formation);Delete_Virtual_AAH(mode->Formation);mode->Formation=nullptr;}
 if(mode->Waypoints) {Clear_Waypoint_Collections_VV(mode->Waypoints);Delete_Virtual_AAH(mode->Waypoints);mode->Waypoints=nullptr;}
 if(mode->Collision) {Clear_Collision_System_RC(mode->Collision);Delete_Virtual_AAH(mode->Collision);mode->Collision=nullptr;}
 engine::modes::Destroy_Land_Mode_Collections(self);
 Release_AAH(mode->Weather);Release_AAH(mode->Secondary);Release_AAH(mode->Fog);
 GameModeClass_Destroy_RO(self);if(flags&1) game_stl::Game_Delete(self,0x430);return self;
}
REIMPL_REPLACE(0x1403b58b0,leaf::Destroy_Land_Mode_AAH);

std::uint32_t Load_Script_References_AAH(void* self,void* input,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
 auto* reader=static_cast<ChunkReaderClass*>(input);auto* vector=&static_cast<Script_References_AAH*>(self)->Values;
 std::int32_t count=0,index=0;std::uint64_t identity;std::uint8_t success=1;
 Resize_Reference_Vector_TX(vector,0,pass_r8,pass_r9);
 while(reader->Open_Chunk()) {
  const auto chunk=reader->Cur_Chunk_Id();
  if(chunk==0) {
   while(reader->Open_Micro_Chunk()) {
    const auto micro=reader->Cur_Micro_Chunk_Id();
    if(micro==1) {identity=0;success &= static_cast<std::uint8_t>(reader->Read(&identity,8,nullptr));foundation::register_saved_identity(identity,reinterpret_cast<std::uint64_t>(self));}
    else if(micro==3) reader->Read(&count,4,nullptr);
    reader->Close_Micro_Chunk();
   }
   const auto size=vector->size();const auto wanted=static_cast<std::uint64_t>(static_cast<std::int64_t>(count));
   if(wanted<size) {
    void** end=vector->First+wanted;
    // Signature from call site 68f1db: rcx only, slot 1; result unused.
    for(void** p=end;p!=vector->Last;++p) Release_AAH(*p);
    vector->Last=end;
   } else if(size<wanted) {
    if(vector->capacity()<wanted) Grow_Reference_Vector_TC(vector,wanted);
    else {auto* end=vector->Last;if(wanted!=size) {std::memset(end,0,(wanted-size)*8);end+=wanted-size;}vector->Last=end;}
   }
  } else if(chunk==2) success &= static_cast<std::uint8_t>(Load_Saved_Script_State_AAC(self,reader));
  else if(chunk==4) {success &= Load_Lua_Value_VO(reader,vector->First+index,nullptr);++index;}
  reader->Close_Chunk();
 }
 return success;
}
REIMPL_REPLACE(0x14068f090,leaf::Load_Script_References_AAH);

bool Queue_Target_Destination_AAH(void* self,void* target,std::uintptr_t auxiliary) {
 auto* object=static_cast<Owner_AAH*>(self)->Object;if(!object) return false;if(!target) return true;
 auto* locomotor=reinterpret_cast<Locomotor_AAH*>(object->LocomotorData);void* queue=locomotor->Queue;
 if(!queue || Find_Queued_Target_CF(queue,nullptr,-1)==target) return false;
 float range;const auto result=Query_Order_Range_TF(queue,object,target,&range);if(!result)return false;
 auto destination=Make_Destination_AAH();auto* goal=static_cast<GameObjectClass*>(target);
 destination.Target=gameobject::Has_Link_Object_With_Byte_348(goal)?goal->Unknown2B0:goal;destination.Auxiliary=auxiliary;
 if(result!=1) {Queue_Formation_Command_Members_AAB(queue,&destination);return true;}
 // Signature from call site 63d3e4: rcx game mode, slot 69; only rax is used.
 void* game=*engine::modes::Manager_Field<void*,0x38>();void* system=Slot_AAH<void*(*)(void*)>(game,69)(game);
 if(!system)return false;void* coordinator=Create_Movement_Coordinator_UA(system);if(!coordinator)return false;
 Remove_Object_From_Coordinators_NM(system,static_cast<Owner_AAH*>(self)->Object);
 // Signature from call site 63d41b: rcx coordinator, rdx object, r8d=0; r9 is the vtable scratch.
 Slot_AAH<void(*)(void*,void*,std::uint32_t)>(coordinator,3)(coordinator,static_cast<Owner_AAH*>(self)->Object,0);
 Set_Movement_Destination_ZL(coordinator,&destination);return true;
}
REIMPL_REPLACE(0x14063d2e0,leaf::Queue_Target_Destination_AAH);
}

namespace {
// Planet row stride 0x188; GUI controls are retained at these pointer slots.
struct Planet_Row_AAH {
 GameObjectClass* Object;std::uint8_t Pad08[0x18];void* Status[3];std::uint8_t Pad38[0x10];
 void* Main;void* Secondary;std::uint8_t Pad58[8];void* Economy[5];std::uint8_t Pad88[0x10];
 void* Details[9];std::uint8_t Pade0[8];void* Extra[9];void* Marker;void* Badge;void* ExtraBadge;void* Pair[2];
 void* Overlay;void* Icon;void* Label;void* Border;void* Bar;std::uint8_t Pad180;std::uint8_t Hidden;std::uint8_t Pad182[6];
};
FIELD_AAH(Planet_Row_AAH,Object,0);FIELD_AAH(Planet_Row_AAH,Status,0x20);FIELD_AAH(Planet_Row_AAH,Main,0x48);FIELD_AAH(Planet_Row_AAH,Secondary,0x50);FIELD_AAH(Planet_Row_AAH,Economy,0x60);FIELD_AAH(Planet_Row_AAH,Details,0x98);FIELD_AAH(Planet_Row_AAH,Extra,0xe8);FIELD_AAH(Planet_Row_AAH,Marker,0x130);FIELD_AAH(Planet_Row_AAH,Badge,0x138);FIELD_AAH(Planet_Row_AAH,ExtraBadge,0x140);FIELD_AAH(Planet_Row_AAH,Pair,0x148);FIELD_AAH(Planet_Row_AAH,Overlay,0x158);FIELD_AAH(Planet_Row_AAH,Icon,0x160);FIELD_AAH(Planet_Row_AAH,Label,0x168);FIELD_AAH(Planet_Row_AAH,Border,0x170);FIELD_AAH(Planet_Row_AAH,Bar,0x178);FIELD_AAH(Planet_Row_AAH,Hidden,0x181);static_assert(sizeof(Planet_Row_AAH)==0x188);
struct Planet_UI_AAH {
 std::uint8_t Pad[0xde0];Planet_Row_AAH* Rows;std::int32_t Count;std::uint8_t Padec[0x16];
 std::uint8_t Extra_Visible;std::uint8_t Badges_Visible;std::uint8_t Pade04[0x1318];std::int32_t Mode;
};
FIELD_AAH(Planet_UI_AAH,Rows,0xde0);FIELD_AAH(Planet_UI_AAH,Count,0xde8);FIELD_AAH(Planet_UI_AAH,Extra_Visible,0xe02);FIELD_AAH(Planet_UI_AAH,Badges_Visible,0xe03);FIELD_AAH(Planet_UI_AAH,Mode,0x211c);
struct Planet_State_AAH {std::uint8_t Pad[0x2c9];std::uint8_t Owned;};FIELD_AAH(Planet_State_AAH,Owned,0x2c9);
struct Fade_AAH {std::uint8_t Pad[0x44];std::int32_t State;};FIELD_AAH(Fade_AAH,State,0x44);
// Signature from call sites 3ddbc0..3dde90: slot 4 receives rcx and edx alpha;
// slot 13 receives rcx only after the preceding call clobbers volatile arguments.
void Set_Alpha_AAH(void* control,std::uint32_t alpha) {Slot_AAH<void(*)(void*,std::uint32_t)>(control,4)(control,alpha);}
void Refresh_Control_AAH(void* control) {Slot_AAH<void(*)(void*)>(control,13)(control);}
void Alpha_And_Refresh_AAH(void*& control,std::uint32_t alpha) {Set_Alpha_AAH(control,alpha);Refresh_Control_AAH(control);}
struct Group_Query_AAH {std::uint8_t Pad[0x40];std::uint8_t Empty;std::uint8_t Pad41[0x14];std::uint8_t Needs_Update;};FIELD_AAH(Group_Query_AAH,Empty,0x40);FIELD_AAH(Group_Query_AAH,Needs_Update,0x55);
}
namespace leaf {
void Update_Planet_Control_Alpha_AAH(void* self) {
 auto* ui=static_cast<Planet_UI_AAH*>(self);
 if(ui->Mode!=1 || leaf::Mode_Allows_Action_O(self))return;
 Update_Planet_Rows_AAD(self);
 const auto special=static_cast<std::uint8_t>(tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>()));
 void* fade=engine::graphics::Galactic_Camera<void>();const auto state=static_cast<Fade_AAH*>(fade)->State;std::uint32_t alpha=0xffffffff;
 if(state==1 || state==2) {
  const float progress=leaf::Float_3c_If_Int_44_Nonzero_AD(fade);
  const float value=state==1?1.0f-progress*10.0f:(progress-0.9f)*10.0f;
  // maxss takes its second operand on NaN, as the original does.
  const float clamped=value<0.0f?0.0f:value;
  alpha=static_cast<std::uint32_t>(_mm_cvttss_si32(_mm_set_ss(clamped*255.0f)));
 } else if(state==3) alpha=0;
 if(special)alpha=0;
 for(std::int32_t i=0;i<ui->Count;++i) {
  auto* row=ui->Rows+i;if(!row || !row->Object || row->Hidden || !row->Object->PlanetaryData)continue;
  const bool owned=reinterpret_cast<Planet_State_AAH*>(row->Object->PlanetaryData)->Owned!=0;
  Set_Alpha_AAH(row->Main,special?255:alpha);Set_Alpha_AAH(row->Overlay,alpha);
  Refresh_Control_AAH(row->Overlay);Refresh_Control_AAH(row->Main);
  // The corruption label and icon are absent from the base campaign.
  if(row->Border) Alpha_And_Refresh_AAH(row->Border,alpha);
  Alpha_And_Refresh_AAH(row->Secondary,alpha);
  if(ui->Badges_Visible) Alpha_And_Refresh_AAH(row->Badge,owned?255:128);
  Alpha_And_Refresh_AAH(row->Icon,alpha);Alpha_And_Refresh_AAH(row->Label,alpha);
  if(row->Bar) Alpha_And_Refresh_AAH(row->Bar,alpha);
  if(!owned)continue;
  for(auto& control:row->Status) Alpha_And_Refresh_AAH(control,alpha);
  for(auto& control:row->Pair) Alpha_And_Refresh_AAH(control,alpha);
  Alpha_And_Refresh_AAH(row->Marker,alpha);
  for(auto& control:row->Economy) Alpha_And_Refresh_AAH(control,alpha);
  for(auto& control:row->Details) Alpha_And_Refresh_AAH(control,alpha);
  if(ui->Extra_Visible) {for(auto& control:row->Extra)Alpha_And_Refresh_AAH(control,alpha);Alpha_And_Refresh_AAH(row->ExtraBadge,alpha);}
 }
}
REIMPL_REPLACE(0x1403dda70,leaf::Update_Planet_Control_Alpha_AAH);

void* Query_Group_Empty_AAH(void* self) {
 void* group=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(self));
 auto* boolean=static_cast<luascript::LuaBool*>(game_stl::Game_New(0x18));if(!boolean)return nullptr;
 auto* wrapper=static_cast<Group_Query_AAH*>(self);if(wrapper->Needs_Update)Recompute_Group_Path_AAF(self,0);
 const bool value=wrapper->Empty || TaskForce_Get_Unit_Count_SF(group)==0;
 boolean->RefCount=0;engine::lua::Initialize_Bool_Header(boolean);boolean->Value=value;
 auto* table=luascript::Alloc_Lua_Table();
 // LuaValue<bool> slots 0/1 are AddRef/Release, as in lua_script.hpp; 73cb5f/74/81/ab.
 luascript::Push(table,boolean);return table;
}
REIMPL_REPLACE(0x14073cae0,leaf::Query_Group_Empty_AAH);
}

namespace {
struct Game_AAH {void** Vtable;std::uint8_t Pad08[8];std::int32_t Frame;std::uint32_t Pad14;void* Registry;};
FIELD_AAH(Game_AAH,Frame,0x10);FIELD_AAH(Game_AAH,Registry,0x18);
Game_AAH* Game_AAH_Instance() {return *engine::modes::Manager_Field<Game_AAH*,0x38>();}
void* Lookup_AAH(std::uint32_t id) {return collision::Find_Object_By_Id(Game_AAH_Instance()->Registry,id);}
struct Named_Ability_AAH {std::uint8_t Pad[0x18];std::string Name;std::uint8_t Pad38[0x158];std::int32_t Animation;float Threshold;};
FIELD_AAH(Named_Ability_AAH,Name,0x18);FIELD_AAH(Named_Ability_AAH,Animation,0x190);FIELD_AAH(Named_Ability_AAH,Threshold,0x194);
struct Animation_State_AAH {std::uint8_t Pad[0x158];game_stl::String Ability;std::uint32_t Target;std::uint8_t Pending;};
FIELD_AAH(Animation_State_AAH,Ability,0x158);FIELD_AAH(Animation_State_AAH,Target,0x178);FIELD_AAH(Animation_State_AAH,Pending,0x17c);
// Signature from 719f78/719ff2/71a0b7/71a175 and 71d624: rcx object, edx behavior id, rax pointer.
void* Behavior_AAH(void* p,std::uint32_t id) {return Slot_AAH<void*(*)(void*,std::uint32_t)>(p,2)(p,id);}
// Signature from 71a0c5/71a0e5/71a183/71a1a2/71d632: rcx only, result unused, slot 23.
void Stop_Behavior_AAH(void* p) {if(p)Slot_AAH<void(*)(void*)>(p,23)(p);}
void Finish_Named_Animation_AAH(GameObjectClass* object) {
 Stop_Behavior_AAH(Behavior_AAH(object,9));Stop_Behavior_AAH(Behavior_AAH(object,1));
 leaf::Lock_Current_Orders_ZH(object,0);
 leaf::Dispatch_Optional_Signal_UB(statics::Signal_Generator(),static_cast<SignalGeneratorClass*>(object),0x29,0);
}
struct Cable_Path_AAH {std::uint8_t Pad[0xd8];game_stl::Vector<void*> Points;};FIELD_AAH(Cable_Path_AAH,Points,0xd8);
struct Cable_State_AAH {std::uint8_t Pad[0x138];std::int32_t State,Remaining,Target;std::uint32_t Pad144;Cable_Path_AAH* Path;std::uint8_t Attach;};
FIELD_AAH(Cable_State_AAH,State,0x138);FIELD_AAH(Cable_State_AAH,Remaining,0x13c);FIELD_AAH(Cable_State_AAH,Target,0x140);FIELD_AAH(Cable_State_AAH,Path,0x148);FIELD_AAH(Cable_State_AAH,Attach,0x150);
struct Key_Result_AAH {void** First;std::uint64_t Count;};FIELD_AAH(Key_Result_AAH,First,0);FIELD_AAH(Key_Result_AAH,Count,8);
struct Key_Target_AAH {std::uint8_t Pad[0x10];std::uint32_t Id;};FIELD_AAH(Key_Target_AAH,Id,0x10);
}
namespace leaf {
void Update_Named_Animation_AAH(void* self,void* input) {
 auto* object=static_cast<GameObjectClass*>(input);if(!object || !object->SpecialAbilityData)return;
 auto* ability=static_cast<Named_Ability_AAH*>(self);auto* state=reinterpret_cast<Animation_State_AAH*>(object->SpecialAbilityData);
 if(state->Ability.Size!=ability->Name.size() || std::memcmp(state->Ability.c_str(),ability->Name.data(),state->Ability.Size))return;
 if(state->Pending) {
  void* behavior=Behavior_AAH(object,1);if(!behavior)return;
  // Signature from 719f92/719fa2/719fb2: only rcx; AL tested, slots 53/54/55.
  bool busy=Slot_AAH<bool(*)(void*)>(behavior,53)(behavior);
  if(!busy)busy=Slot_AAH<bool(*)(void*)>(behavior,54)(behavior);
  if(!busy)busy=Slot_AAH<bool(*)(void*)>(behavior,55)(behavior);
  // Signature from 719fcc: rcx and edx=0, AL tested (slot 56).
  const bool blocked=Slot_AAH<bool(*)(void*,std::uint32_t)>(behavior,56)(behavior,0);
  if(blocked||busy)return;state->Pending=0;
  behavior=Behavior_AAH(object,1);if(behavior)Slot_AAH<void(*)(void*)>(behavior,24)(behavior); // signature from 71a000, rcx only.
  if(ability->Animation==-1) {void* target=Lookup_AAH(state->Target);if(target)Spawn_Named_Projectile_AAF(self,object,target);}
  else Change_Object_Animation_YF(object,ability->Animation,0xffff,0,0.1f,1.0f,0,0,0,0);
 }
 const auto animation=::gameobject::Get_Unknown2A0_Int_Or_Minus_One(object);
 if(animation!=ability->Animation) {
  state->Ability.Size=0;const_cast<char*>(state->Ability.c_str())[0]=0;state->Target=0x3fffff;Finish_Named_Animation_AAH(object);return;
 }
 const auto progress=::gameobject::Get_Unknown2A0_Float_Or_Minus_One(object);
 if(progress>=ability->Threshold && state->Target!=0x3fffff) {
  void* target=Lookup_AAH(state->Target);if(target)Spawn_Named_Projectile_AAF(self,object,target);state->Target=0x3fffff;
 }
 if(Is_Animation_At_End_ST(object)) {Finish_Named_Animation_AAH(object);state->Ability.Size=0;const_cast<char*>(state->Ability.c_str())[0]=0;}
}
REIMPL_REPLACE(0x140719ee0,leaf::Update_Named_Animation_AAH);

void Update_Cable_Ability_AAH(void* self,void* input,std::uint32_t frame) {
 auto* object=static_cast<GameObjectClass*>(input);if(!object || !object->SpecialAbilityData)return;
 auto* initial=reinterpret_cast<Cable_State_AAH*>(object->SpecialAbilityData);
 if(initial->Attach) {
  void* path=initial->Path;auto* render=reinterpret_cast<void*>(GameObjectClass_Get_Render_Scene_OZ(object));
  // Signature from 6f2dad: rcx render only (r8 is vtable scratch), rax used.
  if(render) {void* scene=Slot_AAH<void*(*)(void*)>(render,15)(render);if(scene)Slot_AAH<void(*)(void*,void*)>(scene,21)(scene,path);} // 6f2dbf: rcx scene, rdx path, r8 scratch.
  initial->Attach=0;
 }
 bool again=true;
 while(again) {
  auto* state=reinterpret_cast<Cable_State_AAH*>(object->SpecialAbilityData);bool changed=false;
  switch(initial->State) {
   case 0: {
    void* target=reimpl::original<void*(*)(void*,void*)>(0x1406f2ad0)(self,object);
    // Signature from 6f312d: rcx self, rdx object, r8 target; r9 is scratch. Slot 31, result unused.
    if(target)Slot_AAH<void(*)(void*,void*,void*)>(self,31)(self,object,target);return;
   }
   case 1: {
    if(!state)break;
    auto* found=static_cast<Key_Result_AAH*>(Find_Crc_Keyed_Entry(state,static_cast<Named_Ability_AAH*>(self)->Name));
    const auto id=found->Count?static_cast<Key_Target_AAH*>(*found->First)->Id:static_cast<std::uint32_t>(state->Target);
    if(found->Count || state->Target>=0) {void* target=Lookup_AAH(id);if(target){if(CableAttackAbilityClass_Range_Clear_OJ(self,object,target)){state->State=2;changed=true;}break;}}
    state->Path=nullptr;state->State=0;state->Target=-1;break;
   }
   case 2: changed=Initialize_Cable_TY(self,object);break;
   case 3: changed=Advance_Cable_State_QS(self,object);break;
   case 4: changed=Advance_Cable_Capture_AAD(self,object);break;
   case 5: case 6: {
    if(!state)break;
    const bool retract=initial->State==5;
    if(!state->Path) {state->Remaining=-1;state->State=7;state->Target=-1;changed=true;break;}
    if(state->Target<0)break;
    void* target=Lookup_AAH(static_cast<std::uint32_t>(state->Target));
    if(target) {
     Set_Cable_Collision_PH(self,state->Path,retract?1:0,target,0);
     Advance_Path_Position_QR(self,object,target,state,0);
     Advance_Path_Position_QR(self,object,target,state,static_cast<std::int32_t>(state->Path->Points.size())-1);
     if(!retract && !Is_Animation_At_End_ST(target))break;
    }
    if(retract) {
     --state->Remaining;if(state->Remaining<=0){Lock_Current_Orders_ZH(target,0);
      // Signature from 6f30d7: rcx self, rdx object, r8 target (slot 31).
      Slot_AAH<void(*)(void*,void*,void*)>(self,31)(self,object,target);changed=true;}
    } else {
     leaf::Set_Cable_Particle_Fixed_ACH(state->Path,0,0);
     leaf::Set_Cable_Particle_Fixed_ACH(state->Path,static_cast<std::int32_t>(state->Path->Points.size())-1,0);
     state->Path=nullptr;state->Target=-1;state->State=7;state->Remaining=-1;changed=true;
    }
    break;
   }
   case 7: if(state){state->Remaining=-1;state->State=0;changed=true;}break;
   default:continue; // Original unknown state repeats without changing the continuation byte.
  }
  again=again&&changed;
 }
 (void)frame; // Original forwards r8d to state helpers which do not consume it in their recovered signatures.
}
REIMPL_REPLACE(0x1406f2d50,leaf::Update_Cable_Ability_AAH);
}

namespace {
void* Process_Heap_AAH(){return (*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();}
void* Heap_Allocate_AAH(std::uint64_t bytes){return (*reimpl::at<void*(*)(void*,std::uint32_t,std::uint64_t)>(reimpl::Import::KERNEL32_HeapAlloc))(Process_Heap_AAH(),0,bytes);}
void Heap_Free_AAH(void* p){(*reimpl::at<std::int32_t(*)(void*,std::uint32_t,void*)>(reimpl::Import::KERNEL32_HeapFree))(Process_Heap_AAH(),0,p);}
struct Dynamic_Pointers_AAH {void* Vtable;void** Data;std::int32_t Count;std::uint32_t Capacity;};
FIELD_AAH(Dynamic_Pointers_AAH,Vtable,0);FIELD_AAH(Dynamic_Pointers_AAH,Data,8);FIELD_AAH(Dynamic_Pointers_AAH,Count,0x10);FIELD_AAH(Dynamic_Pointers_AAH,Capacity,0x14);static_assert(sizeof(Dynamic_Pointers_AAH)==0x18);
Dynamic_Pointers_AAH Player_Vector_AAH(){Dynamic_Pointers_AAH v;v.Vtable=engine::players::Player_Vector_Table(0x1408159c8);v.Capacity=0x80000000;v.Data=static_cast<void**>(Heap_Allocate_AAH(0x40));v.Count=0;v.Capacity=(v.Capacity&0x80000008)|8;return v;}
void Free_Dynamic_AAH(Dynamic_Pointers_AAH& v){if(v.Data){if(v.Capacity&0x80000000)Heap_Free_AAH(v.Data);else game_stl::Game_Delete(v.Data,0);}}
struct Player_Id_AAH {std::uint8_t Pad[0x4c];std::int32_t Id;};FIELD_AAH(Player_Id_AAH,Id,0x4c);
// GameObject status bytes read at 71d5f5 and 6309ab.
struct Object_Status_AAH {std::uint8_t Pad[0x33a];std::uint8_t Active;std::uint8_t Pad33b[0x3d];std::uint8_t Self_Destruct;};
FIELD_AAH(Object_Status_AAH,Active,0x33a);FIELD_AAH(Object_Status_AAH,Self_Destruct,0x378);
struct Corrupt_Ability_AAH {std::uint8_t Pad[0xa8];float Radius;};FIELD_AAH(Corrupt_Ability_AAH,Radius,0xa8);
struct Corrupt_Settings_AAH {std::uint8_t Pad[0x128];void* Effect;game_stl::Vector<game_stl::String> Bones;std::uint8_t Pad148[0x38];float Duration;std::uint32_t Value;std::uint32_t Extra;};
FIELD_AAH(Corrupt_Settings_AAH,Effect,0x128);FIELD_AAH(Corrupt_Settings_AAH,Bones,0x130);FIELD_AAH(Corrupt_Settings_AAH,Duration,0x180);FIELD_AAH(Corrupt_Settings_AAH,Value,0x184);FIELD_AAH(Corrupt_Settings_AAH,Extra,0x188);
struct Corrupt_Data_AAH {std::uint8_t Pad[8];std::uint32_t Value,Effect_Id;std::int32_t Frames;std::uint32_t Extra;};FIELD_AAH(Corrupt_Data_AAH,Value,8);FIELD_AAH(Corrupt_Data_AAH,Effect_Id,0xc);FIELD_AAH(Corrupt_Data_AAH,Frames,0x10);FIELD_AAH(Corrupt_Data_AAH,Extra,0x14);
struct Self_Destruct_AAH {std::uint8_t Pad[0x28];float Seconds;std::uint8_t Pad2c[0x34];void* Effect;std::uint8_t Pad68[0xa8];game_stl::Vector<game_stl::String> Bones;std::uint8_t Pad128[0x89];std::uint8_t Stop;};
FIELD_AAH(Self_Destruct_AAH,Seconds,0x28);FIELD_AAH(Self_Destruct_AAH,Effect,0x60);FIELD_AAH(Self_Destruct_AAH,Bones,0x110);FIELD_AAH(Self_Destruct_AAH,Stop,0x1b1);
struct Model_AAH {std::uint8_t Pad[0xb0];void* Animation;};FIELD_AAH(Model_AAH,Animation,0xb0);
struct Self_Destruct_Type_AAH {std::uint8_t Pad[0x1300];void* SFX;};FIELD_AAH(Self_Destruct_Type_AAH,SFX,0x1300);
struct Weapon_Data_AAH {std::uint8_t Pad[0xc];std::int32_t Activated_Frame;std::uint8_t Pad10[0x14];std::int32_t Firing_Frame;};FIELD_AAH(Weapon_Data_AAH,Activated_Frame,0xc);FIELD_AAH(Weapon_Data_AAH,Firing_Frame,0x24);
struct Weapon_Target_AAH {std::uint8_t Pad[0x30];Position_AAH Position;std::uint8_t Ready,Fired;};FIELD_AAH(Weapon_Target_AAH,Position,0x30);FIELD_AAH(Weapon_Target_AAH,Ready,0x3c);FIELD_AAH(Weapon_Target_AAH,Fired,0x3d);
struct Weapon_Type_AAH {std::uint8_t Pad[0x8b];std::uint8_t Requires_Protection;std::uint8_t Pad8c[0x1284];void* Start_SFX;std::uint8_t Pad1318[0xfe8];void* Effect;game_stl::String Bone;void* Fire_SFX;std::uint8_t Pad2330[8];void* End_SFX;std::uint8_t Pad2340[8];std::int32_t Delay;};
FIELD_AAH(Weapon_Type_AAH,Requires_Protection,0x8b);FIELD_AAH(Weapon_Type_AAH,Start_SFX,0x1310);FIELD_AAH(Weapon_Type_AAH,Effect,0x2300);FIELD_AAH(Weapon_Type_AAH,Bone,0x2308);FIELD_AAH(Weapon_Type_AAH,Fire_SFX,0x2328);FIELD_AAH(Weapon_Type_AAH,End_SFX,0x2338);FIELD_AAH(Weapon_Type_AAH,Delay,0x2348);
std::int32_t Current_Frame_AAH(){auto* game=Game_AAH_Instance();return game?game->Frame:0;}
}
namespace leaf {
bool Apply_Area_Corruption_AAH(void* self,void* source,const float* position){
 auto* object=static_cast<GameObjectClass*>(source);if(!object)return false;
 auto* definition=static_cast<Corrupt_Ability_AAH*>(Scan_Records_From_Index_Entry(object,0x4a));if(!definition)return false;
 const float radius=definition->Radius;auto players=Player_Vector_AAH();Collect_Players_With_Flag_BT(::players::Primary_Field<void>(),object->OwnerIndex,&players);
 auto* settings=static_cast<Corrupt_Settings_AAH*>(self);
 for(std::int32_t i=0;i<players.Count;++i){
  float center[3]={position[0],position[1],position[2]};
  auto* found=static_cast<Dynamic_Pointers_AAH*>(Query_Radius_Objects_VY(Game_AAH_Instance()->Registry,1,static_cast<Player_Id_AAH*>(players.Data[i])->Id,center,radius,0x7fffffff,0));
  if(!found)continue;const auto count=found->Count;
  for(std::int32_t j=0;j<count;++j){auto* target=static_cast<GameObjectClass*>(found->Data[j]);if(target==object||!target||reinterpret_cast<Object_Status_AAH*>(target)->Active!=0xff)continue;
   void* behavior=Behavior_AAH(target,0x58);
   if(behavior)Stop_Behavior_AAH(behavior);
   else {
    game_stl::String name;game_stl::Construct_Empty(&name);std::memcpy(name.Buffer,"CORRUPT_SYSTEMS",15);name.Size=15;
    behavior=Create_Named_Behavior_NL(&name);game_stl::Tidy(&name);
    if(behavior){Attach_Behavior_PU(target,behavior,0);Stop_Behavior_AAH(behavior);}
   }
   auto* data=reinterpret_cast<Corrupt_Data_AAH*>(target->CorruptSystemsData);if(!data)continue;
   data->Value=settings->Value;data->Extra=settings->Extra;
   auto frames=_mm_cvttss_si32(_mm_set_ss(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*settings->Duration));if(frames<=0)frames=1;data->Frames=frames;
   game_stl::String name;Select_Hierarchy_Name_ST(self,&name,target,&settings->Bones);
   auto* effect=static_cast<GameObjectClass*>(Create_Attached_Effect_AAA(target,settings->Effect,name.Size?name.c_str():nullptr));if(effect)data->Effect_Id=static_cast<std::uint32_t>(effect->Unknown50);
   if(name.Capacity>=16)game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
  }
 }
 players.Vtable=engine::players::Player_Vector_Table(0x1408159c8);Free_Dynamic_AAH(players);return true;
}
REIMPL_REPLACE(0x14071d4a0,leaf::Apply_Area_Corruption_AAH);

void Activate_Self_Destruct_AAH(void* self){
 auto* owner=static_cast<Owner_AAH*>(self);auto* ability=static_cast<Self_Destruct_AAH*>(Scan_Records_From_Index_Entry(owner->Object,0x27));
 if(!ability){Log_Warn_Message_Popup("Object is trying to activate SELF_DESTRUCT behavior but does not have SELF_DESTRUCT unit ability!",0,0);return;}
 // comiss zero, seconds; jb includes unordered, so NaN proceeds.
 if(0.0f>=ability->Seconds){Log_Warn_Message_Popup("Object is trying to activate SELF_DESTRUCT behavior but its SELF_DESTRUCT unit ability does not have \"expiration_seconds\"!",0,0);return;}
 if(reinterpret_cast<Object_Status_AAH*>(owner->Object)->Self_Destruct==0xff){Log_Warn_Message_Popup("Object is trying to activate SELF_DESTRUCT behavior but does not have ABILITY_COUNTDOWN behavior!",0,0);return;}
 if(reimpl::original<bool(*)(void*)>(0x14039b000)(owner->Object))return;
 auto* object=owner->Object;
 if(object){auto* config=static_cast<Self_Destruct_AAH*>(Scan_Records_From_Index_Entry(object,0x27));if(config){
  std::int32_t animation=0;auto* model=static_cast<Model_AAH*>(object->Unknown2A0);
  if(model&&model->Animation){void* controller=Slot_Pointer_At_Or_Null(model->Animation,0x4c,0);if(controller){
   // Signature from 630a5c/630a67: rcx only, slot 5 returns eax and slot 7 returns float xmm0.
   const auto current=Slot_AAH<std::int32_t(*)(void*)>(controller,5)(controller);const float rate=Slot_AAH<float(*)(void*)>(controller,7)(controller);
   animation=_mm_cvttss_si32(_mm_set_ss((static_cast<float>(current)-rate*config->Seconds)+0.5f));if(animation<0)animation=0;
  }}
  Change_Object_Animation_YF(object,0x4c,0,0,0.0f,1.0f,animation,0,0,0);gameobject::Set_Light_Effect_State(object,2);
  const std::int32_t color[3]={0x40400000,0,0};gameobject::Set_Light_Effect_Chunk1(object,color);
  gameobject::Set_Light_Effect_Float_24(object,config->Seconds*2.0f);
  reimpl::original<void(*)(void*,std::int32_t)>(0x1403a8bc0)(object,1);Ensure_Holder_And_Set_Ratio_Entry(object);
 }}
 void* sfx=static_cast<Self_Destruct_Type_AAH*>(owner->Object->Type)->SFX;if(sfx)Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<void,0x0>(),sfx,owner->Object,0.0f,0);
 if(ability->Stop){Refresh_Object_Then_Forward(owner->Object);Lock_Current_Orders_ZH(owner->Object,1);}
 if(ability->Effect){const char* bone=nullptr;const auto count=ability->Bones.size();if(count){const auto i=foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(),0,static_cast<std::int32_t>(count)-1);bone=ability->Bones.First[i].c_str();}Create_Attached_Effect_AAA(owner->Object,ability->Effect,bone);}
 reimpl::original<std::uint32_t(*)(void*)>(0x1404c30a0)(self);
}
REIMPL_REPLACE(0x140630950,leaf::Activate_Self_Destruct_AAH);

std::uint32_t Update_Special_Weapon_AAH(void* self,void* input,std::uint32_t frame){
 static_cast<::BehaviorClass*>(self)->BehaviorClass::Update(static_cast<::GameObjectClass*>(input), static_cast<std::int32_t>(frame));
 auto* target=static_cast<GameObjectClass*>(input);auto* combat=reinterpret_cast<Weapon_Target_AAH*>(target->TacticalCombatantData);if(!combat)return 0x650000;
 auto* owner=static_cast<Owner_AAH*>(self);auto* weapon=reinterpret_cast<Weapon_Data_AAH*>(owner->Object->SpecialWeaponData);if(!weapon)return 0x650000;
 if(weapon->Activated_Frame==Current_Frame_AAH()){
  const auto player=target->OwnerIndex;
  if(player==Current_Pointer_Field_4C(::players::Primary_Field<void>())){auto* type=static_cast<Weapon_Type_AAH*>(target->Type);bool play=true;
   if(type->Requires_Protection==1){void* game=Game_AAH_Instance();void* protection=Slot_AAH<void*(*)(void*,std::int32_t)>(game,68)(game,player); // signature from 4ea780: rcx game, edx player, rax pointer.
    if(protection&&!engine::calculation::Player_Eligibility(protection))play=false;}
   if(play)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),type->Start_SFX,0.0f,0,0);
  }
 }
 if(combat->Ready==1&&weapon->Firing_Frame==0){
  void* behavior=Behavior_AAH(owner->Object,0xb);if(!behavior||reimpl::original<std::uint8_t(*)(void*,const Position_AAH*)>(0x140631fe0)(behavior,&combat->Position)!=1)return 0x650000;
  auto* type=static_cast<Weapon_Type_AAH*>(target->Type);Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<void,0x0>(),type->Fire_SFX,target,0.0f,0);
  type=static_cast<Weapon_Type_AAH*>(target->Type);if(type->Effect)Create_Attached_Effect_AAA(target,type->Effect,type->Bone.c_str());weapon->Firing_Frame=Current_Frame_AAH();
 }
 if(weapon->Firing_Frame!=0){auto* type=static_cast<Weapon_Type_AAH*>(target->Type);
  const auto deadline=static_cast<std::int32_t>(static_cast<std::uint32_t>(type->Delay)+static_cast<std::uint32_t>(weapon->Firing_Frame));
  if(deadline<=Current_Frame_AAH()){Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<void,0x0>(),type->End_SFX,target,0.0f,0);combat->Fired=1;weapon->Firing_Frame=0;}
 }
 return 0x650000;
}
REIMPL_REPLACE(0x1404ea6f0,leaf::Update_Special_Weapon_AAH);
}

namespace {
struct Goal_Object_AAH {std::uint8_t Pad[0x58];void* Target;std::uint8_t Pad60[0x18];std::uint32_t X,Y;};FIELD_AAH(Goal_Object_AAH,Target,0x58);FIELD_AAH(Goal_Object_AAH,X,0x78);FIELD_AAH(Goal_Object_AAH,Y,0x7c);
struct Goal_Entry_AAH {std::uint8_t Pad[0x4a];std::uint8_t Special;};FIELD_AAH(Goal_Entry_AAH,Special,0x4a);
struct Goal_Definition_AAH {std::uint8_t Pad[0x28];game_stl::Vector<Goal_Entry_AAH*> Entries;std::uint8_t Pad40[0x60];float Base,Maximum;std::uint8_t Pada8[2];std::uint8_t Immediate;std::uint8_t Padab[0x29];float Scale;};
FIELD_AAH(Goal_Definition_AAH,Entries,0x28);FIELD_AAH(Goal_Definition_AAH,Base,0xa0);FIELD_AAH(Goal_Definition_AAH,Maximum,0xa4);FIELD_AAH(Goal_Definition_AAH,Immediate,0xaa);FIELD_AAH(Goal_Definition_AAH,Scale,0xd4);
struct Goal_Context_AAH {std::uint8_t Pad[0x20];Goal_Object_AAH* Object;void* Mode;std::uint8_t Pad30[0x14];std::uint32_t X,Y;std::uint8_t Active,Refresh;std::uint8_t Pad4e[2];Goal_Definition_AAH* Definition;game_stl::Vector<void*> Objects;std::uint8_t Pad70[0x90];std::uint8_t Initialized;std::uint8_t Pad101[0x97];std::int32_t Category;std::uint8_t Pad19c[0xc];std::int32_t Count;};
FIELD_AAH(Goal_Context_AAH,Object,0x20);FIELD_AAH(Goal_Context_AAH,Mode,0x28);FIELD_AAH(Goal_Context_AAH,X,0x44);FIELD_AAH(Goal_Context_AAH,Y,0x48);FIELD_AAH(Goal_Context_AAH,Active,0x4c);FIELD_AAH(Goal_Context_AAH,Refresh,0x4d);FIELD_AAH(Goal_Context_AAH,Definition,0x50);FIELD_AAH(Goal_Context_AAH,Objects,0x58);FIELD_AAH(Goal_Context_AAH,Initialized,0x100);FIELD_AAH(Goal_Context_AAH,Category,0x198);FIELD_AAH(Goal_Context_AAH,Count,0x1a8);
struct Child_Goal_AAH {std::uint8_t Pad[0x58];void* Context;};FIELD_AAH(Child_Goal_AAH,Context,0x58);
struct Fill_Rect_Storage_AAH {std::uint8_t Storage[0x50];};
struct Draw_Text_Storage_AAH {std::uint8_t Storage[0xd0];};
}
namespace leaf {
std::uint32_t Evaluate_Goal_Context_AAH(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9){
 auto* goal=static_cast<Goal_Context_AAH*>(self);if(!goal->Active)return 0;
 if(!goal->Initialized){Initialize_Property_Lists_TK();engine::ai::Property_Estimate_Mode()=0;Select_Production_Candidates_YY(self);
  if(goal->Active){goal->Object->Y=goal->Y;goal->Object->X=goal->X;
   for(std::uint32_t i=0;i<goal->Objects.size();++i){void* object=goal->Objects.First[i];if(object)goal->Count+=Field_Pair_By_Index(object,goal->Category);}
  }
 } else {
  const bool active=Check_Goal_Reservations_TT(self,pass_rdx,pass_r8,pass_r9);goal->Active=static_cast<std::uint8_t>(active);
  if(goal->Definition->Immediate || !goal->Refresh)return static_cast<std::uint32_t>(active);
  if(!goal->Object->Target){*engine::ai::Selection_Cache_Value<std::uint8_t>(engine::ai::Selection_Value::Special)=0;*engine::ai::Selection_Cache_Value<float>(engine::ai::Selection_Value::Tolerance)=0;Resize_Zero_Records24_UC(engine::ai::Selection_Cache_Buffer<void>(engine::ai::Selection_Buffer::PrimaryValues),0);Resize_Zero_Records24_UC(engine::ai::Selection_Cache_Buffer<void>(engine::ai::Selection_Buffer::SecondaryValues),0);}
  else {
   auto* child=static_cast<Child_Goal_AAH*>(Find_Current_Global_Child_ST(goal->Mode,goal->Category));
   const auto count=static_cast<std::int32_t>(Count_Empty_Low_Target_Entries_OV(child->Context,reinterpret_cast<std::uintptr_t>(goal->Definition),goal->Object->Target));
   auto* definition=goal->Definition;const float scaled=static_cast<float>(count)*definition->Scale;
   *engine::ai::Selection_Cache_Value<float>(engine::ai::Selection_Value::Tolerance)=1.0f-(scaled+definition->Base)/(scaled+definition->Maximum);
   if(goal->Category==0){Build_Income_Records_AAE(goal->Mode,goal->Object->Target,goal->Definition,engine::ai::Selection_Cache_Buffer<void>(engine::ai::Selection_Buffer::PrimaryValues));Resize_Zero_Records24_UC(engine::ai::Selection_Cache_Buffer<void>(engine::ai::Selection_Buffer::SecondaryValues),0);*engine::ai::Selection_Cache_Value<std::uint8_t>(engine::ai::Selection_Value::Special)=0;}
   else {
    *engine::ai::Selection_Cache_Value<std::uint8_t>(engine::ai::Selection_Value::Special)=0;Resize_Zero_Records24_UC(engine::ai::Selection_Cache_Buffer<void>(engine::ai::Selection_Buffer::SecondaryValues),0);
    definition=goal->Definition;auto* begin=definition->Entries.First;
    for(std::int32_t i=0;i<static_cast<std::int32_t>(definition->Entries.Last-begin);++i)if(begin[i]->Special){*engine::ai::Selection_Cache_Value<std::uint8_t>(engine::ai::Selection_Value::Special)=1;break;}
    Build_Mode_Perception_Records_AAB(goal->Mode,goal->Object->Target,goal->Definition,engine::ai::Selection_Cache_Buffer<void>(engine::ai::Selection_Buffer::PrimaryValues),0);
    if(*engine::ai::Selection_Cache_Value<std::uint8_t>(engine::ai::Selection_Value::Special))Build_Mode_Perception_Records_AAB(goal->Mode,goal->Object->Target,goal->Definition,engine::ai::Selection_Cache_Buffer<void>(engine::ai::Selection_Buffer::SecondaryValues),1);
   }
  }
  Recompute_Category_Modifiers_XX(self);void* manager=engine::ai::Contrast_Marshaller_Instance();
  // Signature from call site 6c4a37: rcx manager and rdx self, slot 6; return unused.
  Slot_AAH<void(*)(void*,void*)>(manager,6)(manager,self);
 }
 return goal->Active;
}
REIMPL_REPLACE(0x1406c47c0,leaf::Evaluate_Goal_Context_AAH);

bool Display_Loading_And_Play_Logo_AAH(){
 void* cursor=engine::input::Get_Cursor_Manager();Request_Cursor_Visibility_OS(cursor,0);
 float black[4],blue[4],color[4];engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(black,0,0,0,255);
 Copy_Float4(color,black);Fill_Rect_Storage_AAH rectangle;FillRect_Construct_JK(&rectangle,0,0,1.0f,1.0f,color);
 bool draw_constructed=false;Draw_Text_Storage_AAH draw;
 try {
 engine::ui::Append_UI_Primitive(engine::ui::Primary_UI_Scene<void*>(),&rectangle);
 engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(blue,40,160,255,255);
 Copy_Float4(color,blue);void* text=Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_SAVELOAD_LOADING_MSG");
 Construct_Positioned_Draw_Text_TZ(&draw,text,0.01f,0.97f,color,engine::text::Startup_Font(engine::text::Startup_Font_Kind::Status),0,0);draw_constructed=true;
 engine::ui::Append_UI_Primitive(engine::ui::Primary_UI_Scene<void*>(),&draw);
 for(int i=0;i<2;++i) {
  if(!leaf::Begin_Render_Frame_ZO(nullptr,nullptr,1,1,1,0)) continue;
  Draw_All_Group_Members_UB(engine::ui::Primary_UI_Scene<void*>());
  End_Scene_Forward_RW();
  Advance_Frame_Time_AAK();
 }
 }catch(...){if(draw_constructed)DrawTextClass_Destroy_PE(&draw);Destroy_Fill_Rect_QP(&rectangle);throw;}
 DrawTextClass_Destroy_PE(&draw);Destroy_Fill_Rect_QP(&rectangle);
 return Play_Movie_WI(engine::video::Field<void,0x140b306dd>(),"Logo3",0,&Return_To_Main_Menu_ABD,1,0);
}
REIMPL_REPLACE(0x140066140,leaf::Display_Loading_And_Play_Logo_AAH);
}

namespace {
// ReferenceListClass<GameObjectClass>, RTTI 85b948; membership subobject is object+18.
struct Reference_Node_AAH {Reference_Node_AAH* Previous;Reference_Node_AAH* Next;void* Unknown;void* Member;};
struct Reference_List_AAH {void* Vtable;Reference_Node_AAH Head;void* Unknown28;std::int32_t Count,One,Tag;std::uint32_t Padding;void* Tail;};
FIELD_AAH(Reference_Node_AAH,Member,0x18);FIELD_AAH(Reference_List_AAH,Head,8);FIELD_AAH(Reference_List_AAH,Count,0x30);static_assert(sizeof(Reference_List_AAH)==0x48);
struct Distract_Type_AAH {std::uint8_t Pad[0xf8];game_stl::String Name;std::uint8_t Pad118[0x1530];std::uint64_t Categories;std::uint8_t Pad1650[0x8a4];float Radius;std::uint8_t Pad1ef8[8];void* Attached;std::uint64_t Allowed;};
FIELD_AAH(Distract_Type_AAH,Name,0xf8);FIELD_AAH(Distract_Type_AAH,Categories,0x1648);FIELD_AAH(Distract_Type_AAH,Radius,0x1ef4);FIELD_AAH(Distract_Type_AAH,Attached,0x1f00);FIELD_AAH(Distract_Type_AAH,Allowed,0x1f08);
struct Distract_Combat_AAH {std::uint8_t Pad[0x18];std::int32_t State;};FIELD_AAH(Distract_Combat_AAH,State,0x18);
struct Player_Flags_AAH {std::uint8_t Pad[0x62];std::uint8_t Disabled;};FIELD_AAH(Player_Flags_AAH,Disabled,0x62);
}
namespace leaf {
void Distract_Nearby_Objects_AAH(void* self,void* definition){
 if(!definition||!leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(definition),8,-1))return;
 auto* owner=static_cast<Owner_AAH*>(self);auto* type=static_cast<Distract_Type_AAH*>(definition);
 if(!owner->Object||owner->Object->Type!=definition||!(type->Radius>0.0f))return;
 const float radius=type->Radius;auto players=Player_Vector_AAH();Collect_Players_With_Flag_BT(::players::Primary_Field<void>(),owner->Object->OwnerIndex,&players);
 Position_AAH origin={owner->Object->PositionX,owner->Object->PositionY,owner->Object->PositionZ};
 for(std::int32_t i=0;i<players.Count;++i){
  float center[3]={owner->Object->PositionX,owner->Object->PositionY,owner->Object->PositionZ};
  auto* found=static_cast<Dynamic_Pointers_AAH*>(Query_Radius_Objects_VY(Game_AAH_Instance()->Registry,-1,static_cast<Player_Id_AAH*>(players.Data[i])->Id,center,radius,0x7fffffff,0));
  if(!found||found->Count<=0)continue;
  Reference_List_AAH list;list.Vtable=reimpl::at<void>(0x14085b948);list.Head.Previous=&list.Head;list.Head.Next=&list.Head;list.Head.Unknown=nullptr;list.Head.Member=nullptr;list.Unknown28=nullptr;list.Count=0;list.One=1;list.Tag=-999;list.Tail=nullptr;
  Dynamic_Pointers_AAH copy;Copy_Pointer_Vector_BS(&copy,found);const auto count=copy.Count;auto** objects=copy.Data;
  for(std::int32_t j=0;j<count;++j){auto* object=static_cast<GameObjectClass*>(objects[j]);auto* object_type=static_cast<Distract_Type_AAH*>(object->Type);
   if(!(object_type->Categories&static_cast<Distract_Type_AAH*>(owner->Object->Type)->Allowed))continue;
   auto* combat=reinterpret_cast<Distract_Combat_AAH*>(object->TacticalCombatantData);
   if(combat&&Find_Attached_Target_BQ(object,nullptr)){const auto state=combat->State;const bool allowed=static_cast<std::uint32_t>(state)-3u>1u;Debug_Printf("%s: Distractble object targeting state = %d, is distractable = %d\012",object_type->Name.c_str(),state,static_cast<std::uint32_t>(allowed));if(!allowed)continue;}
   if(type->Attached)Create_Attached_Object_AAD(object,type->Attached);
   if(Attach_Intrusive_Membership_BP(&list,static_cast<MultiLinkedListMember*>(object),1)){
    // Signature from call site 4cac65: slot 0 AddRef, rcx object only; result unused.
    Slot_AAH<void(*)(void*)>(object,0)(object);
   }
   auto* player=::players::Native_Index_Lookup<Player_Flags_AAH*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),object->OwnerIndex);
   if( ::players::Control_Source_Present<std::uint8_t, void*>(player)==1&&!player->Disabled)Dispatch_Optional_Signal_UB(statics::Signal_Generator(),static_cast<SignalGeneratorClass*>(object),0xb,0);
  }
  if(list.Count>0){auto destination=Make_Destination_AAH();destination.Position=origin;destination.Kind=1;destination.Target=nullptr;destination.Auxiliary=0;Move_Object_List_ZL(Game_AAH_Instance()->Registry,&list,&origin.X,&destination,0,0);}
  Free_Dynamic_AAH(copy);list.Vtable=reimpl::at<void>(0x14085b948);
  while(list.Head.Next!=&list.Head){void* member=list.Head.Next->Member;if(!member||reinterpret_cast<std::uintptr_t>(member)==0x18)break;void* out;void* popped=Take_First_Membership(&list,&out);if(popped&&reinterpret_cast<std::uintptr_t>(popped)!=0x18){
   // Signature from call site 4cadef: slot 1 Release, rcx complete object only.
   Release_AAH(static_cast<std::uint8_t*>(popped)-0x18);
  }}
  Set_Generic_Multi_Linked_List_Vtable_RW(&list);
 }
 players.Vtable=engine::players::Player_Vector_Table(0x1408159c8);Free_Dynamic_AAH(players);
}
REIMPL_REPLACE(0x1404ca930,leaf::Distract_Nearby_Objects_AAH);
}

namespace {
struct Area_Ability_AAH {std::uint8_t Pad[0x20];float Radius;std::uint8_t Pad24[0x3c];void* Effect;};FIELD_AAH(Area_Ability_AAH,Radius,0x20);FIELD_AAH(Area_Ability_AAH,Effect,0x60);
struct Area_Data_AAH {std::uint8_t Pad[0x180];game_stl::Vector<std::uint32_t> Ids;std::uint32_t Effect_Id;};FIELD_AAH(Area_Data_AAH,Ids,0x180);FIELD_AAH(Area_Data_AAH,Effect_Id,0x198);
struct Area_Player_AAH {std::uint8_t Pad[0x20];std::int32_t Id;};FIELD_AAH(Area_Player_AAH,Id,0x20);
struct Area_Holder_AAH {std::uint8_t Pad[0x20];Area_Player_AAH* Player;};FIELD_AAH(Area_Holder_AAH,Player,0x20);
struct Area_Owner_AAH {std::uint8_t Pad[8];Area_Holder_AAH* Holder;};FIELD_AAH(Area_Owner_AAH,Holder,8);
struct Area_Settings_AAH {std::uint8_t Pad[0x128];void* Effect_Type;std::uint8_t Pad130[0x40];Area_Owner_AAH* Owner;float First,Second;std::int32_t Index;};FIELD_AAH(Area_Settings_AAH,Effect_Type,0x128);FIELD_AAH(Area_Settings_AAH,Owner,0x170);FIELD_AAH(Area_Settings_AAH,First,0x178);FIELD_AAH(Area_Settings_AAH,Second,0x17c);FIELD_AAH(Area_Settings_AAH,Index,0x180);
struct Area_Modifiers_AAH {std::uint8_t First[0xa0];std::uint8_t Second[0xa0];};FIELD_AAH(Area_Modifiers_AAH,First,0);FIELD_AAH(Area_Modifiers_AAH,Second,0xa0);
struct Area_Combat_AAH {std::uint8_t Pad[0x138];Area_Modifiers_AAH* Modifiers;};FIELD_AAH(Area_Combat_AAH,Modifiers,0x138);
struct Attached_Target_AAH {std::uint8_t Pad[0x2e0];void* Target;};FIELD_AAH(Attached_Target_AAH,Target,0x2e0);
void Append_Area_Target_AAH(Dynamic_Pointers_AAH& list,void* object){
 const auto capacity=static_cast<std::int32_t>(list.Capacity<<1)>>1;
 if(list.Count>=capacity){const auto size=capacity+((capacity/10<10)?10:capacity/10);auto** data=static_cast<void**>(game_stl::Game_New(static_cast<std::uint64_t>(static_cast<std::int64_t>(size))*8));
  if(list.Data){for(std::int32_t i=0;i<capacity&&i<size;++i)data[i]=list.Data[i];game_stl::Game_Delete(list.Data,0);}list.Data=data;list.Capacity=static_cast<std::uint32_t>(size);if(list.Count>size)list.Count=size;
 }
 list.Data[list.Count++]=object;
}
}
namespace leaf {
void Apply_Area_Ability_AAH(void* self,void* source,void* destination){
 Apply_Named_Object_Effect(self,source,destination,0,0);auto* object=static_cast<GameObjectClass*>(source);auto* target=static_cast<GameObjectClass*>(destination);
 auto* data=reinterpret_cast<Area_Data_AAH*>(object->SpecialAbilityData);if(!data)return;data->Ids.Last=data->Ids.First;
 auto* ability=static_cast<Area_Ability_AAH*>(Scan_Records_From_Index_Entry(object,0x25));if(!ability)return;
 float center[3]={target->PositionX,target->PositionY,target->PositionZ};auto* found=static_cast<Dynamic_Pointers_AAH*>(Filter_Objects_KX(Game_AAH_Instance()->Registry,9,object->OwnerIndex,-1,center,ability->Radius,0x7fffffff,-1));
 Dynamic_Pointers_AAH targets;engine::modes::Install_Vector_Table(&targets,engine::modes::Vector_Kind::Object_Pointers);targets.Data=nullptr;targets.Count=0;targets.Capacity=0;
 if(found->Count==0){
  // Signature from call site 6f566d: slot 31, rcx self, rdx source, r8 target; no return used.
  Slot_AAH<void(*)(void*,void*,void*)>(self,31)(self,source,destination);
 } else {
  for(std::int32_t i=0;i<found->Count;++i){auto* candidate=static_cast<GameObjectClass*>(found->Data[i]);if(candidate==object)continue;if(gameobject::Has_Link_Object_With_Byte_348(candidate))candidate=static_cast<GameObjectClass*>(candidate->Unknown2B0);if(GameObject_Has_Active_Locomotion_PF(candidate))continue;
   const auto id=static_cast<std::uint32_t>(candidate->Unknown50);if(data->Ids.Last==data->Ids.End)Insert_Dword_Reallocate_TA(&data->Ids,data->Ids.Last,&id);else *data->Ids.Last++=id;
   Append_Area_Target_AAH(targets,candidate);Dispatch_Optional_Signal_UB(statics::Signal_Generator(),static_cast<SignalGeneratorClass*>(candidate),0xb,0);
  }
  auto* settings=static_cast<Area_Settings_AAH*>(self);
  if(targets.Count>0){const auto player=settings->Owner->Holder?settings->Owner->Holder->Player->Id:0;void* memory=game_stl::Game_New(0x258);void* event=memory?events::Construct_Attack_Event(memory):nullptr;
   // Signatures from 6f5922/6f5954/6f595d: rcx event only, slots 0 AddRef, 4 Execute, 1 Release.
   if(event)Slot_AAH<void(*)(void*)>(event,0)(event);Set_Command_Objects_CI(event,static_cast<std::int32_t>(target->Unknown50),player,1,1,&targets,0);Slot_AAH<void(*)(void*)>(event,4)(event);Release_AAH(event);
  }
  float zero[3]={0,0,0};Perform_Ability_ZH(object,0x25,1,zero,-1,0x3fffff);
  // Signature from 6f599e: GameObject slot 2, rcx object and edx behavior id 46, rax pointer.
  void* behavior=Behavior_AAH(object,0x46);
  if(behavior){reimpl::original<void(*)(void*,std::uint32_t)>(0x14042fde0)(behavior,0x25);auto* modifiers=reinterpret_cast<Area_Combat_AAH*>(target->TacticalCombatantData)->Modifiers;
   if(modifiers){for(int i=0;i<2;++i){float value=std::bit_cast<float>(std::bit_cast<std::uint32_t>(i?settings->First:settings->Second)^0x80000000u);game_stl::String bone;auto* name=Copy_Stored_Name_CA(object->Type,reinterpret_cast<std::string*>(&bone));
     struct Key_Storage_AAH {std::uint8_t Bytes[0x30];} key;void* result=Init_Object_Key_From_Name(self,&key,object,0);Set_Keyed_Modifier_UA(i?modifiers->First:modifiers->Second,reinterpret_cast<std::uint32_t*>(&value),&settings->Index,result,reinterpret_cast<game_stl::String*>(name)->c_str(),-1.0f);Clear_Object_Key_Record(&key);if(bone.Capacity>=16)game_stl::Deallocate_Bytes(bone.Pointer,bone.Capacity+1);
   }}
   Apply_Light_Configuration_CA(self,target);Create_Attached_Effect_AAA(target,ability->Effect,nullptr);data->Effect_Id=0x3fffff;
   if(settings->Effect_Type){auto* matches=static_cast<Dynamic_Pointers_AAH*>(Collect_Objects_Of_Type_BQ(Game_AAH_Instance()->Registry,settings->Effect_Type,nullptr));if(matches){const auto count=matches->Count;auto** objects=matches->Data;for(std::int32_t i=0;i<count;++i){auto* candidate=static_cast<GameObjectClass*>(objects[i]);if(candidate&&static_cast<Attached_Target_AAH*>(objects[i])->Target==target){data->Effect_Id=static_cast<std::uint32_t>(candidate->Unknown50);break;}}}}
  }
 }
 engine::modes::Install_Vector_Table(&targets,engine::modes::Vector_Kind::Object_Pointers);Free_Dynamic_AAH(targets);
}
REIMPL_REPLACE(0x1406f5550,leaf::Apply_Area_Ability_AAH);
}

namespace {
struct Sabotage_Type_AAH {std::uint8_t Pad[0x140];game_stl::WString Display_Name;std::uint8_t Pad160[0x710];std::int32_t Cost;};FIELD_AAH(Sabotage_Type_AAH,Display_Name,0x140);FIELD_AAH(Sabotage_Type_AAH,Cost,0x870);
struct Sabotage_Player_Type_AAH {std::uint8_t Pad[0x760];void* SFX;};FIELD_AAH(Sabotage_Player_Type_AAH,SFX,0x760);
struct Sabotage_Player_AAH {std::uint8_t Pad[0x62];std::uint8_t Disabled;std::uint8_t Pad63[5];Sabotage_Player_Type_AAH* Type;float Limit;std::uint8_t Pad74[8];float Money;};FIELD_AAH(Sabotage_Player_AAH,Disabled,0x62);FIELD_AAH(Sabotage_Player_AAH,Type,0x68);FIELD_AAH(Sabotage_Player_AAH,Limit,0x70);FIELD_AAH(Sabotage_Player_AAH,Money,0x7c);
struct Sabotage_Settings_AAH {std::uint8_t Pad[0x18c];float Cost_Multiplier;};FIELD_AAH(Sabotage_Settings_AAH,Cost_Multiplier,0x18c);
struct Sabotage_Planet_AAH {std::uint8_t Pad[0x130];std::uint32_t Ground_Limit;std::uint8_t Pad134[0x14];std::uint32_t Space_Limit;std::uint8_t Pad14c[0xc];GameObjectClass** Ground;std::int32_t Ground_Count;std::uint8_t Pad164[0xc];GameObjectClass** Space;std::int32_t Space_Count;std::uint8_t Pad17c[0x14d];std::uint8_t Reveal;std::uint8_t Pad2ca[0x86];std::int32_t Count;};FIELD_AAH(Sabotage_Planet_AAH,Ground_Limit,0x130);FIELD_AAH(Sabotage_Planet_AAH,Space_Limit,0x148);FIELD_AAH(Sabotage_Planet_AAH,Ground,0x158);FIELD_AAH(Sabotage_Planet_AAH,Ground_Count,0x160);FIELD_AAH(Sabotage_Planet_AAH,Space,0x170);FIELD_AAH(Sabotage_Planet_AAH,Space_Count,0x178);FIELD_AAH(Sabotage_Planet_AAH,Reveal,0x2c9);FIELD_AAH(Sabotage_Planet_AAH,Count,0x350);
struct Sabotage_Candidate_AAH {GameObjectClass* Object;std::uint8_t Ground;std::uint8_t Padding[7];};static_assert(sizeof(Sabotage_Candidate_AAH)==0x10);
struct Sabotage_Owner_AAH {std::uint32_t Unknown;std::int32_t Id;};FIELD_AAH(Sabotage_Owner_AAH,Id,4);
Sabotage_Player_AAH* Sabotage_Player_For_AAH(std::int32_t id){return ::players::Native_Index_Lookup<Sabotage_Player_AAH*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),id);}
std::int32_t Sabotage_Cost_AAH(Sabotage_Settings_AAH* settings,GameObjectClass* planet,Sabotage_Type_AAH* type){
 if(type->Cost<=0||!planet->PlanetaryData)return -1;
 const auto* data=reinterpret_cast<const Sabotage_Planet_AAH*>(planet->PlanetaryData);
 const float power=std::pow(settings->Cost_Multiplier,static_cast<float>(data->Count));
 const float cost=power*static_cast<float>(type->Cost);
 return 0.0f>cost?-1:leaf::Round_Float_To_Int(cost);
}
void Notify_Sabotage_AAH(GameObjectClass* source,Sabotage_Type_AAH* selected,GameObjectClass* planet,bool ally){
 const auto notify=engine::abilities::Callbacks().Notification;
 if(!notify)return;
 const char* name=ally?"TEXT_SABOTAGE_ACCOMPLISHED_ALLY":"TEXT_SABOTAGE_ACCOMPLISHED_ENEMY";
 game_stl::String key{};
 game_stl::Construct_Empty(&key);
 leaf::Assign_String_TA(&key,name,std::strlen(name));
 game_stl::WString wide{};
 wide.Capacity=7;
 const bool found=leaf::Find_Or_Add_Localized_Text_UU(localization::Master_As<void>(),&key,&wide,0);
 game_stl::Tidy(&key);
 if(found){leaf::Replace_Format_Marker_UQ(&wide,&static_cast<Sabotage_Type_AAH*>(source->Type)->Display_Name,1);leaf::Replace_Format_Marker_UQ(&wide,&selected->Display_Name,2);leaf::Replace_Format_Marker_UQ(&wide,&static_cast<Sabotage_Type_AAH*>(planet->Type)->Display_Name,3);float color[4];leaf::Copy_Float4(color,engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Notification_Text));
  // Signature from call sites 5b3834/5b39c2: rcx wide, rdx color, r8d/r9d zero, stack qword zero.
  notify(&wide,color,nullptr,nullptr,nullptr);
  if(engine::development::Background())
   std::fprintf(stderr,"Fork sabotage notice: key=%s owner=%d planet=%u base_cost=%d\n",
                name,source->OwnerIndex,static_cast<unsigned>(planet->Unknown50),selected->Cost);
 }
 game_stl::Tidy(&wide);
}
}
namespace leaf {
std::uint8_t Sabotage_Planet_Production_AAH(void* self,void* actor,void* destination){
 auto* source=static_cast<GameObjectClass*>(actor);auto* planet=static_cast<GameObjectClass*>(destination);if(!source||!planet||!planet->PlanetaryData||!Target_Field_2f4_Not_Minus_One(planet))return 0;
 auto* data=reinterpret_cast<Sabotage_Planet_AAH*>(planet->PlanetaryData);auto* player=Sabotage_Player_For_AAH(source->OwnerIndex);
 if(player==Current_Pointer(::players::Primary_Field<void>())){if(! ::players::Control_Source_Present<bool, void*>(Sabotage_Player_For_AAH(source->OwnerIndex))||Sabotage_Player_For_AAH(source->OwnerIndex)->Disabled){Open_Sabotage_Menu_ZA(engine::ui::Command_Bar_At<void,0x140b27f60>(),static_cast<std::int32_t>(source->Unknown50),0.0f,planet);return 0;}}
 game_stl::Vector<Sabotage_Candidate_AAH> choices={nullptr,nullptr,nullptr};const float limit=Sabotage_Player_For_AAH(source->OwnerIndex)->Limit;auto* settings=static_cast<Sabotage_Settings_AAH*>(self);
 for(int group=0;group<2;++group){for(std::int32_t i=0;i<(group?data->Space_Count:data->Ground_Count);++i){auto* object=(group?data->Space:data->Ground)[i];if(!object||(object->Flags3A0&0x42))continue;const float cost=static_cast<float>(Sabotage_Cost_AAH(settings,planet,static_cast<Sabotage_Type_AAH*>(object->Type)));if(cost>limit)continue;Sabotage_Candidate_AAH entry;entry.Object=object;entry.Ground=static_cast<std::uint8_t>(!group);if(choices.Last==choices.End)Insert_Words16_SW(&choices,choices.Last,&entry);else{std::memcpy(choices.Last,&entry,16);++choices.Last;}}}
 std::uint8_t result=0;
 if(choices.First!=choices.Last){const auto index=foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(),0,static_cast<std::int32_t>(choices.Last-choices.First)-1);auto* selected_type=static_cast<Sabotage_Type_AAH*>(choices.First[index].Object->Type);
  if(selected_type){const float cost=static_cast<float>(Sabotage_Cost_AAH(settings,planet,selected_type));
   // Signature from call site 5b367a: GameObject slot 2, rcx planet and edx=6; rax behavior.
   void* behavior=Behavior_AAH(planet,6);const auto& selected=choices.First[index];if(selected.Ground==1){result=static_cast<std::uint8_t>(Set_Sub_150_Object_Value(data,selected.Object,planet,source->OwnerIndex));if(behavior)Reevaluate_Ground_Production_UT(behavior,planet,data->Ground_Limit);}else{result=static_cast<std::uint8_t>(Set_Sub_168_Object_Value(data,selected.Object,planet,source->OwnerIndex));if(behavior)Reevaluate_Space_Production_UU(behavior,planet,data->Space_Limit);}
   if(result==1){const auto current=Current_Pointer_Field_4C(::players::Primary_Field<void>());if(source->OwnerIndex==current)Notify_Sabotage_AAH(source,selected_type,planet,true);else{auto* owner=static_cast<Sabotage_Owner_AAH*>(Get_Cached_Owner_Value_KR(planet));if(owner->Id==Current_Pointer_Field_4C(::players::Primary_Field<void>()))Notify_Sabotage_AAH(source,selected_type,planet,false);}
    if(data->Reveal){void* effect=Find_Name_Record_String_BX(foundation::Type_Directory_Field<void,0x0>(),engine::config::Game_Constants_Field<std::string,0x12050>());if(effect)Create_Attached_Effect_AAA(planet,effect,nullptr);auto* owner=Sabotage_Player_For_AAH(source->OwnerIndex);auto* type=owner?owner->Type:nullptr;if(type&&type->SFX)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),type->SFX,0.0f,0,0);}
    ++data->Count;auto* owner=Sabotage_Player_For_AAH(source->OwnerIndex);owner->Money-=cost;
   }
  }
 }
 if(choices.First)game_stl::Deallocate_Bytes(choices.First,static_cast<std::uint64_t>(choices.End-choices.First)*16);return result;
}
REIMPL_REPLACE(0x1405b32c0,leaf::Sabotage_Planet_Production_AAH);
}

namespace {
struct Corruption_Line_AAH {void* Effect;std::uint32_t Object_Id,Unknown;float Time;std::uint8_t Flag;std::uint8_t Padding[3];};static_assert(sizeof(Corruption_Line_AAH)==0x18);FIELD_AAH(Corruption_Line_AAH,Object_Id,8);FIELD_AAH(Corruption_Line_AAH,Time,0x10);FIELD_AAH(Corruption_Line_AAH,Flag,0x14);
struct Connection_Holder_AAH {void* Vtable;void* Manager;void* Line;};FIELD_AAH(Connection_Holder_AAH,Manager,8);FIELD_AAH(Connection_Holder_AAH,Line,0x10);
struct Connection_AAH {Connection_Holder_AAH* Holder;std::uint32_t Object_Id;std::uint32_t Padding;};static_assert(sizeof(Connection_AAH)==0x10);
struct Corruption_Planet_AAH {std::uint8_t Pad[0x2e2];std::uint8_t Special,Other;std::uint8_t Pad2e4[0x10];std::int32_t Owner;std::uint8_t Pad2f8[8];GameObjectClass* Effect;float Color[6];game_stl::Vector<Corruption_Line_AAH> Corruption_Lines;game_stl::Vector<Connection_AAH> Connections;};FIELD_AAH(Corruption_Planet_AAH,Special,0x2e2);FIELD_AAH(Corruption_Planet_AAH,Other,0x2e3);FIELD_AAH(Corruption_Planet_AAH,Owner,0x2f4);FIELD_AAH(Corruption_Planet_AAH,Effect,0x300);FIELD_AAH(Corruption_Planet_AAH,Color,0x308);FIELD_AAH(Corruption_Planet_AAH,Corruption_Lines,0x320);FIELD_AAH(Corruption_Planet_AAH,Connections,0x338);
void Drop_Connection_AAH(Connection_AAH* entry){auto* holder=entry->Holder;if(!holder)return;
 // Signatures from 3ffa06/3ffb0e: slot 6, rcx manager and rdx line. 3ffa15/3ffb1d: slot 1, rcx line only.
 if(holder->Line&&holder->Manager)Slot_AAH<void(*)(void*,void*)>(holder->Manager,6)(holder->Manager,holder->Line);if(holder->Line){Release_AAH(holder->Line);holder->Line=nullptr;}holder->Manager=nullptr;if(entry->Holder)leaf::Delete_Line_Holder_PG(entry->Holder,1);entry->Holder=nullptr;
}
void Append_Corruption_Line_AAH(game_stl::Vector<Corruption_Line_AAH>& lines,void* effect,std::uint32_t id){Corruption_Line_AAH entry;entry.Effect=effect;entry.Object_Id=id;entry.Unknown=0;entry.Time=-1.0f;entry.Flag=0;if(lines.Last==lines.End)leaf::Insert_Record24_TC(&lines,lines.Last,&entry);else{std::memcpy(lines.Last,&entry,24);++lines.Last;}}
bool Has_Connection_AAH(const game_stl::Vector<Connection_AAH>& connections,std::uint32_t id){for(std::uint32_t i=0;i<connections.size();++i)if(connections.First[i].Object_Id==id)return true;return false;}
}
namespace leaf {
void Update_Planet_Corruption_Links_AAH(void* self,void* input,void* planetary_data){
 auto* object=static_cast<GameObjectClass*>(input);auto* data=static_cast<Corruption_Planet_AAH*>(planetary_data);if(!object||!data)return;
 if(data->Owner==-1&&!data->Special&&!data->Other){if(data->Effect){void* effect=data->Effect;data->Effect=nullptr;Destroy_Object_ZI(effect,1);}}
 else{void* type=*engine::config::Game_Constants_Field<void*,0x11f38>();bool create=true;if(data->Effect){if(data->Effect->Type==type)create=false;else{void* effect=data->Effect;data->Effect=nullptr;Destroy_Object_ZI(effect,1);}}if(type&&create)data->Effect=static_cast<GameObjectClass*>(Create_Attached_Effect_AAA(object,type,nullptr));}
 if(data->Effect){const auto owner=data->Owner;const auto selected=leaf::Get_Committed_Or_Pending_Value_Entry(data);const float a=statics::Float_Pair_Select<0x11ef0>(static_cast<const std::uint8_t*>(engine::config::Game_Constants_Field<void,0x0>()),owner);const float b=statics::Float_Pair_Select<0x11f08>(static_cast<const std::uint8_t*>(engine::config::Game_Constants_Field<void,0x0>()),owner);const float c=statics::Float_Pair_Select<0x11f20>(static_cast<const std::uint8_t*>(engine::config::Game_Constants_Field<void,0x0>()),owner);const float d=statics::Float_Pair_Select<0x11ef0>(static_cast<const std::uint8_t*>(engine::config::Game_Constants_Field<void,0x0>()),selected);const float e=statics::Float_Pair_Select<0x11f08>(static_cast<const std::uint8_t*>(engine::config::Game_Constants_Field<void,0x0>()),selected);const float f=statics::Float_Pair_Select<0x11f20>(static_cast<const std::uint8_t*>(engine::config::Game_Constants_Field<void,0x0>()),selected);data->Color[0]=a;data->Color[2]=b;data->Color[4]=c;data->Color[5]=f;data->Color[1]=d;data->Color[3]=e;}
 if(data->Owner!=-1||data->Special==1){void* game=Game_AAH_Instance();
  // Signature from call site 3ff425: GameMode slot 35, rcx game only; pointer rax.
  void* mode=Slot_AAH<void*(*)(void*)>(game,35)(game);
  if(data->Corruption_Lines.First==data->Corruption_Lines.Last&&mode){float zero[3]={0,0,0};auto* found=static_cast<Dynamic_Pointers_AAH*>(Filter_Objects_KX(Game_AAH_Instance()->Registry,3,-1,-1,zero,0.0f,0x7fffffff,-1));
   for(std::int32_t i=0;i<found->Count;++i){void** entries=found->Data;if(entries[i]==object)continue;
    void* pathfinder=engine::modes::Get_Galactic_Pathfinder();
    if(!engine::modes::Galactic_Pathfinder_Has_Keyed_Member(pathfinder,object,entries[i]))continue;auto* other=static_cast<GameObjectClass*>(found->Data[i]);auto* other_data=reinterpret_cast<Corruption_Planet_AAH*>(other->PlanetaryData);
    if(other_data->Owner!=-1&&!data->Special&&!data->Other){void* type=*engine::config::Game_Constants_Field<void*,0x11f48>();auto* source_data=reinterpret_cast<Corruption_Planet_AAH*>(object->PlanetaryData);if(type){const float scale=1.0f/2.0f;float center[3]={(other->PositionX+object->PositionX)*scale,(other->PositionY+object->PositionY)*scale,(other->PositionZ+object->PositionZ)*scale};float orientation[3]={0,0,0};auto* current=static_cast<Player_Id_AAH*>(::collision::Find_Flagged_Owner(::players::Primary_Field<void>()));void* effect=Create_Object_ZI(Game_AAH_Instance()->Registry,type,current->Id,center,orientation,0,0);if(effect){Append_Corruption_Line_AAH(source_data->Corruption_Lines,effect,static_cast<std::uint32_t>(other->Unknown50));Append_Corruption_Line_AAH(reinterpret_cast<Corruption_Planet_AAH*>(other->PlanetaryData)->Corruption_Lines,nullptr,static_cast<std::uint32_t>(object->Unknown50));Debug_Printf("Corruption line between %s and %s\012",static_cast<Distract_Type_AAH*>(object->Type)->Name.c_str(),static_cast<Distract_Type_AAH*>(other->Type)->Name.c_str());}}}
    if(other_data->Owner==-1&&!other_data->Special)continue;
    if(!data->Special&&!data->Other){if(Has_Connection_AAH(reinterpret_cast<Corruption_Planet_AAH*>(object->PlanetaryData)->Connections,static_cast<std::uint32_t>(other->Unknown50)))continue;if(Has_Connection_AAH(reinterpret_cast<Corruption_Planet_AAH*>(other->PlanetaryData)->Connections,static_cast<std::uint32_t>(object->Unknown50)))continue;}
    Create_Connection_Line_XP(self,object,other);
   }
  }
 }
 if(data->Owner==-1){void* game=Game_AAH_Instance();
  // Signature from call site 3ff848: GameMode slot 35, rcx game only; pointer rax.
  void* mode=Slot_AAH<void*(*)(void*)>(game,35)(game);auto* begin=data->Corruption_Lines.First;
  if(begin!=data->Corruption_Lines.Last&&mode){for(std::uint32_t i=0;i<data->Corruption_Lines.size();++i){auto* other=static_cast<GameObjectClass*>(collision::Find_Object_By_Id(Game_AAH_Instance()->Registry,begin[i].Object_Id));if(other){Debug_Printf("Removing corruption line between %s and %s\012",static_cast<Distract_Type_AAH*>(object->Type)->Name.c_str(),static_cast<Distract_Type_AAH*>(other->Type)->Name.c_str());auto* other_data=reinterpret_cast<Corruption_Planet_AAH*>(other->PlanetaryData);auto* lines=&other_data->Corruption_Lines;for(auto* p=lines->First;p!=lines->Last;++p){void* match=collision::Find_Object_By_Id(Game_AAH_Instance()->Registry,p->Object_Id);if(match&&match==object){if(p->Effect){Destroy_Object_ZI(p->Effect,1);p->Effect=nullptr;}std::memmove(p,p+1,reinterpret_cast<std::uint8_t*>(lines->Last)-reinterpret_cast<std::uint8_t*>(p+1));--lines->Last;break;}}
     if(!data->Special&&!data->Other){auto* connections=&reinterpret_cast<Corruption_Planet_AAH*>(other->PlanetaryData)->Connections;for(auto* p=connections->First;p!=connections->Last;++p){void* match=collision::Find_Object_By_Id(Game_AAH_Instance()->Registry,p->Object_Id);if(match&&match==object){Drop_Connection_AAH(p);std::memmove(p,p+1,reinterpret_cast<std::uint8_t*>(connections->Last)-reinterpret_cast<std::uint8_t*>(p+1));--connections->Last;break;}}}
    }if(begin[i].Effect){Destroy_Object_ZI(begin[i].Effect,1);begin[i].Effect=nullptr;}begin=data->Corruption_Lines.First;}data->Corruption_Lines.Last=begin;}
  if(!data->Special&&!data->Other&&data->Connections.First!=data->Connections.Last&&mode){for(auto* p=data->Connections.First;p!=data->Connections.Last;++p)Drop_Connection_AAH(p);data->Connections.Last=data->Connections.First;}
 }
}
REIMPL_REPLACE(0x1403ff230,leaf::Update_Planet_Corruption_Links_AAH);
}

namespace {
// std::set<GameObjectTypeClass*>: x64 MSVC node, verified by 29dc98..29dca3 and 29df26..29df35.
struct Batch_Tree_Node_AAH {Batch_Tree_Node_AAH* Left;Batch_Tree_Node_AAH* Parent;Batch_Tree_Node_AAH* Right;std::uint8_t Color,Nil;std::uint8_t Padding[6];void* Type;};
FIELD_AAH(Batch_Tree_Node_AAH,Left,0);FIELD_AAH(Batch_Tree_Node_AAH,Parent,8);FIELD_AAH(Batch_Tree_Node_AAH,Right,0x10);FIELD_AAH(Batch_Tree_Node_AAH,Color,0x18);FIELD_AAH(Batch_Tree_Node_AAH,Nil,0x19);FIELD_AAH(Batch_Tree_Node_AAH,Type,0x20);static_assert(sizeof(Batch_Tree_Node_AAH)==0x28);
struct Batch_Tree_AAH {Batch_Tree_Node_AAH* Head;std::uint64_t Size;};FIELD_AAH(Batch_Tree_AAH,Head,0);FIELD_AAH(Batch_Tree_AAH,Size,8);
struct Batch_Location_AAH {Batch_Tree_Node_AAH* Parent;std::uint32_t Left;std::uint32_t Padding;};FIELD_AAH(Batch_Location_AAH,Left,8);static_assert(sizeof(Batch_Location_AAH)==0x10);
struct Batch_Registry_AAH {std::uint8_t Pad[0x40];Reference_Node_AAH Head;std::uint8_t Pad60[0x3f0];Dynamic_Pointers_AAH Objects;};FIELD_AAH(Batch_Registry_AAH,Head,0x40);FIELD_AAH(Batch_Registry_AAH,Objects,0x450);
struct Batch_Type_AAH {std::uint8_t Pad[0x3b];std::uint8_t Enabled,Merge;};FIELD_AAH(Batch_Type_AAH,Enabled,0x3b);FIELD_AAH(Batch_Type_AAH,Merge,0x3c);
struct Batch_Geometry_State_AAH {std::uint8_t Pad[0x24];std::int32_t Kind;};FIELD_AAH(Batch_Geometry_State_AAH,Kind,0x24);
struct Batch_Resource_AAH {void* Geometry;Batch_Geometry_State_AAH* State;};FIELD_AAH(Batch_Resource_AAH,Geometry,0);FIELD_AAH(Batch_Resource_AAH,State,8);
struct Batch_Mesh_AAH {void* Vtable;std::uint8_t Pad08[0x28];std::int8_t Attachment;std::uint8_t Flags;std::uint8_t Pad32[0xbe];Batch_Resource_AAH* Resource;std::int32_t Resource_Count;};FIELD_AAH(Batch_Mesh_AAH,Attachment,0x30);FIELD_AAH(Batch_Mesh_AAH,Flags,0x31);FIELD_AAH(Batch_Mesh_AAH,Resource,0xf0);FIELD_AAH(Batch_Mesh_AAH,Resource_Count,0xf8);
struct Batch_Renderable_AAH {std::uint8_t Pad[0x68];void* Reference;};FIELD_AAH(Batch_Renderable_AAH,Reference,0x68);
struct Batch_Cluster_AAH {game_stl::Vector<GameObjectClass*> Objects;std::uint8_t Pad18[0x10];};static_assert(sizeof(Batch_Cluster_AAH)==0x28);FIELD_AAH(Batch_Cluster_AAH,Objects,0);
std::int32_t Batch_Mesh_Count_AAH(void* model){return engine::graphics::Hierarchy_Count_As<std::int32_t>(model);}
bool Batch_Mesh_Type_AAH(Batch_Mesh_AAH* mesh){
 // Signature from call sites 29de41/29e10f: render object slot 4, rcx mesh only, rax descriptor; rdx vtable scratch.
 auto* descriptor=Slot_AAH<game::RenderTypeDescriptor*(*)(void*)>(mesh,4)(mesh);for(;descriptor;descriptor=descriptor->Parent)if(descriptor==engine::graphics::Mesh_Type<game::RenderTypeDescriptor>())return true;return false;
}
void Append_Batch_Pointer_AAH(game_stl::Vector<void*>& vector,void* value){if(vector.Last==vector.End){const auto bits=reinterpret_cast<std::uint64_t>(value);leaf::Insert_Qword_Vector_TB(&vector,vector.Last,&bits);}else *vector.Last++=value;}
void Submit_Batch_AAH(void* registry,std::int32_t mode,game_stl::Vector<void*>& meshes,game_stl::Vector<void*>& references,Batch_Type_AAH* type,std::int32_t owner,std::int32_t attachment,std::int32_t index){
 if(mode==1){static_cast<Batch_Mesh_AAH*>(meshes.First[0])->Flags&=0x7f;for(std::uint32_t i=1;i<meshes.size();++i)static_cast<Batch_Mesh_AAH*>(meshes.First[i])->Flags|=0x80;}
 else leaf::Combine_Objects_ZY(registry,&meshes,&references,type,owner,static_cast<std::uint8_t>(attachment==-1&&type->Merge==1),static_cast<std::uint8_t>(attachment==index));
 if(meshes.First!=meshes.Last)meshes.Last=meshes.First;if(references.First!=references.Last)references.Last=references.First;
}
void Free_Batch_Vector_AAH(game_stl::Vector<void*>& vector){if(vector.First)game_stl::Deallocate_Bytes(vector.First,static_cast<std::uint64_t>(vector.End-vector.First)*8);}
}
namespace leaf {
void Batch_Registry_Objects_AAH(void* self,std::int32_t mode){
 if(static_cast<std::uint8_t>(engine::graphics::Low_Memory_Mode()))return;auto* registry=static_cast<Batch_Registry_AAH*>(self);
 Batch_Tree_AAH tree;tree.Size=0;tree.Head=static_cast<Batch_Tree_Node_AAH*>(game_stl::Game_New(0x28));tree.Head->Left=tree.Head;tree.Head->Parent=tree.Head;tree.Head->Right=tree.Head;tree.Head->Color=1;tree.Head->Nil=1;
 registry->Objects.Count=0;
 for(auto* node=registry->Head.Next;node!=&registry->Head;node=node->Next){auto* object=node->Member?reinterpret_cast<GameObjectClass*>(static_cast<std::uint8_t*>(node->Member)-0x18):nullptr;if(object->OwnerIndex==-1)continue;const auto capacity=static_cast<std::int32_t>(registry->Objects.Capacity<<1)>>1;if(registry->Objects.Count>=capacity){const auto increment=capacity/10<10?10:capacity/10;Resize_Pointer_Vector_BV(&registry->Objects,static_cast<std::uint32_t>(capacity+increment),0,1);}registry->Objects.Data[registry->Objects.Count++]=object;if(registry->Objects.Count>=0x7fffffff)break;}
 for(std::int32_t i=0;i<registry->Objects.Count;++i){auto* object=static_cast<GameObjectClass*>(registry->Objects.Data[i]);auto* type=static_cast<Batch_Type_AAH*>(object->Type);auto* candidate=tree.Head;auto* node=tree.Head->Parent;
  while(!node->Nil){if(reinterpret_cast<std::uintptr_t>(node->Type)<reinterpret_cast<std::uintptr_t>(type))node=node->Right;else{candidate=node;node=node->Left;}}
  if(!candidate->Nil&&reinterpret_cast<std::uintptr_t>(type)>=reinterpret_cast<std::uintptr_t>(candidate->Type)&&candidate!=tree.Head)continue;if(!type->Enabled)continue;
  void* game=Game_AAH_Instance();
  // Signature from call site 29ddd2: GameMode slot 28, rcx game only, eax mode.
  const auto kind=Slot_AAH<std::int32_t(*)(void*)>(game,28)(game);void* renderable=Get_Type_Model_YP(type,kind,nullptr);if(!renderable)continue;void* model=game::Get_Hierarchy_Model(renderable);if(!model)continue;bool rejected=false;
  for(std::int32_t j=0;j<Batch_Mesh_Count_AAH(model);++j){if(rejected)break;auto* mesh=static_cast<Batch_Mesh_AAH*>(Pair16_Value_At(model,j));if(!mesh||!Batch_Mesh_Type_AAH(mesh)||mesh->Resource_Count!=1){rejected=true;continue;}auto* state=mesh->Resource->State;if(!state||state->Kind==3)rejected=true;if(!state||state->Kind==2)rejected=true;}
  if(rejected)continue;
  Batch_Location_AAH location;location.Parent=tree.Head->Parent;location.Left=0;node=tree.Head->Parent;candidate=tree.Head;while(!node->Nil){location.Parent=node;if(reinterpret_cast<std::uintptr_t>(node->Type)<reinterpret_cast<std::uintptr_t>(type)){node=node->Right;location.Left=0;}else{candidate=node;node=node->Left;location.Left=1;}}
  if(candidate->Nil||reinterpret_cast<std::uintptr_t>(type)<reinterpret_cast<std::uintptr_t>(candidate->Type)){if(tree.Size==0x666666666666666ull)Throw_Vector_Too_Long_RZ();auto* entry=static_cast<Batch_Tree_Node_AAH*>(game_stl::Game_New(0x28));entry->Type=type;entry->Left=tree.Head;entry->Parent=tree.Head;entry->Right=tree.Head;entry->Color=0;entry->Nil=0;Insert_Tree_Node_QI(&tree,&location,entry);}
 }
 Dynamic_Pointers_AAH clusters;foundation::Install_Cluster_Pointer_Vector_Table(&clusters);clusters.Data=nullptr;clusters.Count=0;clusters.Capacity=0;
 for(auto* node=tree.Head->Left;node!=tree.Head;){auto* type=static_cast<Batch_Type_AAH*>(node->Type);auto* found=static_cast<Dynamic_Pointers_AAH*>(Collect_Objects_Of_Type_BQ(self,type,nullptr));if(found->Count<300)Cluster_Nearby_Objects_TT(self,found,325.0f,&clusters);else Cluster_Nearby_Units_TJ(self,found,325.0f,&clusters);
  for(std::int32_t c=0;c<clusters.Count;++c){auto* cluster=static_cast<Batch_Cluster_AAH*>(clusters.Data[c]);void* model=game::Get_Hierarchy_Model(cluster->Objects.First[0]->Unknown2A0);std::int32_t attachment=-1;for(std::int32_t j=0;j<Batch_Mesh_Count_AAH(model);++j){auto* mesh=static_cast<Batch_Mesh_AAH*>(Pair16_Value_At(model,j));if(mesh->Attachment<0){attachment=j;break;}}
   game_stl::Vector<void*> meshes={nullptr,nullptr,nullptr},references={nullptr,nullptr,nullptr};std::int32_t vertices=0,triangles=0;const auto owner=cluster->Objects.First[0]->OwnerIndex;
   for(std::int32_t j=0;j<Batch_Mesh_Count_AAH(model);++j){for(std::uint32_t k=0;k<cluster->Objects.size();++k){auto* renderable=static_cast<Batch_Renderable_AAH*>(cluster->Objects.First[k]->Unknown2A0);void* hierarchy=game::Get_Hierarchy_Model(renderable);auto* mesh=static_cast<Batch_Mesh_AAH*>(Pair16_Value_At(hierarchy,j));if(!mesh||!Batch_Mesh_Type_AAH(mesh))continue;void* geometry=mesh->Resource->Geometry;vertices+=engine::graphics::Geometry_Count_As<std::int32_t>(geometry);triangles+=engine::graphics::Geometry_Triangle_Count(geometry);
     if(vertices>=0xffff||triangles>=0x5555){Submit_Batch_AAH(self,mode,meshes,references,type,owner,attachment,j);vertices=engine::graphics::Geometry_Count_As<std::int32_t>(geometry);triangles=engine::graphics::Geometry_Triangle_Count(geometry);}
     Append_Batch_Pointer_AAH(meshes,mesh);void* reference=renderable->Reference;if(reference){
      // Signatures from 29e293/29e29f: slots 0 AddRef and 1 Release, rcx reference only.
      Slot_AAH<void(*)(void*)>(reference,0)(reference);Release_AAH(reference);Append_Batch_Pointer_AAH(references,reference);
     }
    }
    if(meshes.First!=meshes.Last){Submit_Batch_AAH(self,mode,meshes,references,type,owner,attachment,j);vertices=0;triangles=0;}
   }
   if(mode==0){for(std::uint32_t j=0;j<cluster->Objects.size();++j){auto* object=static_cast<GameObjectClass*>(collision::Find_Object_By_Id(self,static_cast<std::uint32_t>(cluster->Objects.First[j]->Unknown50)));if(!object)continue;Mark_Object_For_Removal_ZJ(object);
     // Signatures from 29e455/29e46b: GameObject slots 0 AddRef and 1 Release, rcx only, rdx vtable scratch.
     Slot_AAH<void(*)(void*)>(object,0)(object);Remove_Registry_Object_AAA(self,object);Release_AAH(object);
   }}
   Free_Batch_Vector_AAH(references);references={nullptr,nullptr,nullptr};Free_Batch_Vector_AAH(meshes);
  }
  for(std::int32_t c=0;c<clusters.Count;++c){auto* cluster=static_cast<Batch_Cluster_AAH*>(clusters.Data[c]);if(!cluster)continue;if(cluster->Objects.First){game_stl::Deallocate_Bytes(cluster->Objects.First,static_cast<std::uint64_t>(cluster->Objects.End-cluster->Objects.First)*8);cluster->Objects={nullptr,nullptr,nullptr};}game_stl::Game_Delete(cluster,0x28);}
  if(clusters.Data){Free_Dynamic_AAH(clusters);clusters.Data=nullptr;clusters.Count=0;clusters.Capacity&=0x80000000;}
  if(!node->Right->Nil){node=node->Right;while(!node->Left->Nil)node=node->Left;}else{auto* parent=node->Parent;while(!parent->Nil&&node==parent->Right){node=parent;parent=parent->Parent;}node=parent;}
 }
 if(clusters.Data)Free_Dynamic_AAH(clusters);auto* node=tree.Head->Parent;while(!node->Nil){foundation::Erase_Trivial_Tree28(&tree,&tree,node->Right);auto* left=node->Left;game_stl::Game_Delete(node,0x28);node=left;}game_stl::Game_Delete(tree.Head,0x28);
}
REIMPL_REPLACE(0x14029dc30,leaf::Batch_Registry_Objects_AAH);
}
