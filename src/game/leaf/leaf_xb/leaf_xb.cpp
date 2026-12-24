#include "game/modes/galactic_pathfinder.hpp"
#include "game/behaviors/locomotor_runtime.hpp"
#include "game/gameobject/team_types.hpp"
#include "game/leaf/leaf_t/leaf_api_t.hpp"
#include "game/leaf/leaf_l/keyed_lookup.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_k/scaled_field_3a0.hpp"
#include "game/foundation/modifier_literals.hpp"
#include "game/pathfinding/space_pathfinder.hpp"
#include "game/ai/perception_lifetime.hpp"
#include "game/gameobject/movement_layer.hpp"
#include "game/modes/fighter_cells.hpp"
#include "game/maps/markers.hpp"
#include "game/ai/targeting_priority_manager.hpp"
#include "game/config/game_constants.hpp"
#include "game/ai/data_manager.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/render/texture_references.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/lua/script/thread_command.hpp"
#include "game/lua/script/startup_builtins.hpp"
#include "game/foundation/behavior_registry.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/input/cursor_manager.hpp"
#include "game/foundation/string_container_cleanup.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/render_features.hpp"
#include "game/io/content.hpp"
#include "game/io/archive_manager.hpp"
#include "game/players/registry_access.hpp"
#include "game/collision/collision_common.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_xb/leaf_api_xb.hpp"
#include "game/leaf/leaf_ww/leaf_api_ww.hpp"
#include "game/leaf/leaf_wr/leaf_api_wr.hpp"
#include "game/leaf/leaf_ws/leaf_api_ws.hpp"
#include "game/leaf/leaf_wj/leaf_api_wj.hpp"
#include "game/leaf/leaf_wp/leaf_api_wp.hpp"
#include "game/leaf/leaf_wm/leaf_api_wm.hpp"
#include "game/leaf/leaf_mv/leaf_api_mv.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/io/file_class.hpp"
#include "game/core/debug.hpp"
#include <cstddef>
#include <cstdint>

namespace {
// Original class names unknown; layouts follow the assigned routines' member accesses.
struct Proxy_Owner { std::uint8_t Pad[0x38]; void* Script; std::uint8_t Gap[8]; std::uint8_t Flag; };
static_assert(offsetof(Proxy_Owner,Script)==0x38);
static_assert(offsetof(Proxy_Owner,Flag)==0x48);
struct Constants { std::uint8_t Enabled; std::uint8_t Pad[7]; std::uint64_t Timestamp; game_stl::String Filename; };
static_assert(offsetof(Constants,Enabled)==0);
static_assert(offsetof(Constants,Timestamp)==8);
static_assert(offsetof(Constants,Filename)==0x10);
struct GUI { std::uint8_t Pad[0xa8]; std::uint32_t Kind; };
static_assert(offsetof(GUI,Kind)==0xa8);
struct Space_Perception { void* VTable; std::uint8_t Pad[0xc8]; void* ListenerVTable; std::uint8_t Gap[8]; game_stl::Vector<void*> Objects; };
static_assert(offsetof(Space_Perception,ListenerVTable)==0xd0);
static_assert(offsetof(Space_Perception,Objects)==0xe0);
static_assert(sizeof(Space_Perception)==0xf8);
struct Target { float Position[3]; std::uint8_t Pad[0x18]; std::uint32_t Mode; };
static_assert(offsetof(Target,Position)==0);
static_assert(offsetof(Target,Mode)==0x24);
struct Bounds { float Center[3]; float Extent[3]; };
static_assert(sizeof(Bounds)==0x18);
struct Render_Info { std::uint8_t Pad[0x414]; std::uint8_t Enabled; };
static_assert(offsetof(Render_Info,Enabled)==0x414);
struct Render_Object { std::uint8_t Pad[0x118]; Render_Info* Info; };
static_assert(offsetof(Render_Object,Info)==0x118);
struct Render_Owner { std::uint8_t Pad[0xd0]; Render_Object** First; Render_Object** Last; };
static_assert(offsetof(Render_Owner,First)==0xd0);
static_assert(offsetof(Render_Owner,Last)==0xd8);
struct View { std::uint8_t Pad[0x18]; std::int32_t Kind; };
static_assert(offsetof(View,Kind)==0x18);
// MINSS returns its second operand on unordered/equal comparisons.
float Min_Second_XB(float first,float second) { return first<second?first:second; }
float Clamp_XB(float value,float low,float high) { return low>value?low:Min_Second_XB(high,value); }
void Read_Bounds_XB(Bounds* result) {
 void* mode=*engine::modes::Manager_Field<void*,0x38>();
 // Signature from call site 0x140583523: rcx receiver, rdx stack Bounds output.
 (*static_cast<void(***)(void*,Bounds*)>(mode))[0x208/8](mode,result);
}
}
namespace leaf {
void* Get_Owner_Script_Proxy_XB(void* self,void* key) {
 auto* s=static_cast<Proxy_Owner*>(self); return Get_Script_Proxy_WW(s->Script,key,s->Flag);
}
REIMPL_REPLACE(0x140258950,leaf::Get_Owner_Script_Proxy_XB);
void* Get_Script_Proxy_Enabled_XB(void* script,void* key) { return Get_Script_Proxy_WW(script,key,1); }
REIMPL_REPLACE(0x140247040,leaf::Get_Script_Proxy_Enabled_XB);
void Refresh_Game_Constants_XB(void* self) {
 auto* s=static_cast<Constants*>(self); if(!s->Enabled)return;
 FileClass file(s->Filename.c_str());
 if(file.FileClass::Open(0,false)) {
  const auto timestamp=file.FileClass::Get_Date_Time(); file.FileClass::Close();
  if(timestamp!=s->Timestamp) {
   Debug_Printf("Hot reloading TheGameConstants - %s\012",s->Filename.c_str());
   Load_Game_Constants_WR(s,&s->Filename);
  } else Debug_Printf("Skipping hot reloading TheGameConstants - %s (no changes in XML file)\012",s->Filename.c_str());
 }
}
REIMPL_REPLACE(0x1402c7870,leaf::Refresh_Game_Constants_XB);
void Drop_GUI_Unit_XB(void* destination,void* source,void* control) {
 if(!destination||!source||destination==source)return;
 void* object=reimpl::original<void*(*)(void*,std::int32_t)>(0x14034c770)(source,0);
 if(!object)return;
 if(static_cast<GUI*>(source)->Kind-0x74u<=3) {Transfer_GUI_Fleet_WJ(engine::ui::Command_Bar_At<void,0x140b27f60>(),destination,source);return;}
 Try_Drop_Fleet_Unit_WS(engine::ui::Command_Bar_At<void,0x140b27f60>(),destination,source,control,true);
}
REIMPL_REPLACE(0x1403465f0,leaf::Drop_GUI_Unit_XB);
extern "C" void* Owned_Named_Method_1403465f0() noexcept {return reinterpret_cast<void*>(&leaf::Drop_GUI_Unit_XB);}
void Drop_GUI_Unit_By_Type_XB(void* destination,void* source,void* control) {
 if(!destination||!source||destination==source)return;
 if(!reimpl::original<void*(*)(void*,std::int32_t)>(0x14034c770)(source,0))return;
 void* manager=engine::ui::Command_Bar_At<void,0x140b27f60>();
 if(static_cast<GUI*>(source)->Kind-0x74u<=3){Transfer_GUI_Fleet_WJ(manager,destination,source);return;}
 void* target=nullptr;
 switch(static_cast<GUI*>(destination)->Kind) {
 case 0x74:target=engine::ui::Named_Binding(0x79);break;
 case 0x75:target=engine::ui::Named_Binding(0x9c);break;
 case 0x76:target=engine::ui::Named_Binding(0xbf);break;
 case 0x77:
  target=engine::ui::Named_Binding(0x60);if(!target)return;
  if(!reimpl::original<void*(*)(void*,std::int32_t)>(0x14034c770)(source,0))return;
  if(static_cast<GUI*>(source)->Kind-0x74u<=2)reimpl::original<void(*)(void*,void*)>(0x1403d4460)(manager,source);
  else reimpl::original<void(*)(void*,void*,void*,std::uint32_t)>(0x1403d6c50)(manager,target,source,0);
  return;
 default:return;
 }
 if(target)Drop_Fleet_Unit_WS(manager,target,source,control);
}
REIMPL_REPLACE(0x140346690,leaf::Drop_GUI_Unit_By_Type_XB);
extern "C" void* Owned_Named_Method_140346690() noexcept {return reinterpret_cast<void*>(&leaf::Drop_GUI_Unit_By_Type_XB);}
void* Delete_Space_Perception_System_XB(void* self,std::uint32_t flags) {
 return engine::ai::Delete_Space_Perception(self,flags);
}
REIMPL_REPLACE(0x1406b9a80,leaf::Delete_Space_Perception_System_XB);
float* Clamp_Forecast_Target_XB(void* self,float* output,void* source) {
 auto* s=static_cast<Target*>(self);void* mode=*engine::modes::Manager_Field<void*,0x38>();
 // Signature from call site 0x14058340f: rcx mode, eax used, slot 28.
 const auto kind=(*static_cast<std::int32_t(***)(void*)>(mode))[28](mode);
 if(kind==2&&s->Mode!=1&&s->Mode!=2&&s->Mode!=4) {
  if(s->Mode==3) {
   float position[3];Forecast_Target_Position_WM(self,position,source);Bounds bounds;Read_Bounds_XB(&bounds);
   const float x=Clamp_XB(position[0],bounds.Center[0]-bounds.Extent[0],bounds.Center[0]+bounds.Extent[0]);
   const float y=Clamp_XB(position[1],bounds.Center[1]-bounds.Extent[1],bounds.Center[1]+bounds.Extent[1]);
   const float z=Clamp_XB(position[2],-5000.0f,5000.0f);
   output[2]=z+s->Position[2];output[1]=y+s->Position[1];output[0]=x+s->Position[0];
  } else {output[0]=0;output[1]=0;output[2]=0;}
 } else Clamp_Target_Position_WP(self,output,source);
 Bounds bounds;Read_Bounds_XB(&bounds);
 output[0]=Clamp_XB(output[0],bounds.Center[0]-bounds.Extent[0],bounds.Center[0]+bounds.Extent[0]);
 output[1]=Clamp_XB(output[1],bounds.Center[1]-bounds.Extent[1],bounds.Center[1]+bounds.Extent[1]);
 output[2]=Clamp_XB(output[2],-5000.0f,5000.0f);return output;
}
REIMPL_REPLACE(0x1405833e0,leaf::Clamp_Forecast_Target_XB);
void Draw_Enabled_Render_Objects_XB(void* self,void* view,std::int32_t buffer,std::uint32_t /*pass_r9*/) {
 auto* s=static_cast<Render_Owner*>(self);
 const bool all=engine::graphics::Render_Features().Bypass_Distortion!=0;
 const bool special=all?false:static_cast<View*>(view)->Kind==0xb;
 for(std::uint32_t i=0;i<static_cast<std::uint64_t>(s->Last-s->First);++i) {
  if(!all) {std::uint8_t property[16];Get_Render_Property_BY(s->First[i],0x3b,property);if(property[0]!=static_cast<std::uint8_t>(special))continue;}
  Render_Object* object=s->First[i];if(object->Info->Enabled)Draw_Pending_Primitives_WP(object,static_cast<const float* const*>(view),buffer);
 }
}
REIMPL_REPLACE(0x1401725c0,leaf::Draw_Enabled_Render_Objects_XB);
}

#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_wq/leaf_api_wq.hpp"
#include "game/leaf/leaf_ul/leaf_api_ul.hpp"
#include "game/leaf/leaf_uo/leaf_api_uo.hpp"
#include "game/leaf/leaf_wt/leaf_api_wt.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include <cstring>
namespace {
struct Deploy_Type { std::uint8_t Pad[0xf8]; game_stl::String Name; std::uint8_t Gap[0x620]; game_stl::String* Behaviors; std::int32_t Count; };
static_assert(offsetof(Deploy_Type,Name)==0xf8);
static_assert(offsetof(Deploy_Type,Behaviors)==0x738);
static_assert(offsetof(Deploy_Type,Count)==0x740);
struct Deploy_Info { std::uint8_t Pad[8]; std::uint8_t Enabled; };
static_assert(offsetof(Deploy_Info,Enabled)==8);
struct Deploy_Object { std::uint8_t Pad[0x58]; std::int32_t Player; std::uint8_t Gap[0x54]; Deploy_Info* Info; std::uint8_t Gap2[0x1e0]; Deploy_Type* Type; std::uint8_t Gap3[0x92]; std::uint8_t Behaviors[0x6a]; };
static_assert(offsetof(Deploy_Object,Player)==0x58);
static_assert(offsetof(Deploy_Object,Info)==0xb0);
static_assert(offsetof(Deploy_Object,Type)==0x298);
static_assert(offsetof(Deploy_Object,Behaviors)==0x332);
struct Behavior_Row { const char* Name; void* Factory; bool(*Matches)(std::int32_t); void* Reserved; };
static_assert(offsetof(Behavior_Row,Name)==0);
static_assert(offsetof(Behavior_Row,Matches)==0x10);
static_assert(sizeof(Behavior_Row)==0x20);
struct Mode_Player { std::uint8_t Pad[0x30]; std::int32_t Kind; };
static_assert(offsetof(Mode_Player,Kind)==0x30);
struct Mode_Managers { std::uint8_t Pad[0x18]; void* Players; };
static_assert(offsetof(Mode_Managers,Players)==0x18);
struct Mouse_Record { game_stl::String Name; std::uint8_t Pad[0x28]; std::int32_t A,B,C; };
static_assert(offsetof(Mouse_Record,A)==0x48);
static_assert(offsetof(Mouse_Record,B)==0x4c);
static_assert(offsetof(Mouse_Record,C)==0x50);
struct Mouse_Node { Mouse_Node* Next; Mouse_Node* Prev; std::uint32_t Key; std::uint32_t Pad; Mouse_Record* Record; };
static_assert(offsetof(Mouse_Node,Next)==0);
static_assert(offsetof(Mouse_Node,Prev)==8);
static_assert(offsetof(Mouse_Node,Key)==0x10);
static_assert(offsetof(Mouse_Node,Record)==0x18);
static_assert(sizeof(Mouse_Node)==0x20);
struct Mouse_Bucket { Mouse_Node* First; Mouse_Node* Last; };
static_assert(sizeof(Mouse_Bucket)==0x10);
struct Mouse_Database { std::uint8_t Loaded; std::uint8_t Pad[7]; game_stl::String Filename; void* Proxy; Mouse_Node* Head; std::uint64_t Size; Mouse_Bucket* Buckets; std::uint8_t Gap[0x10]; std::uint64_t Mask; std::uint8_t Gap2[8]; game_stl::Vector<Mouse_Record*> Records; };
static_assert(offsetof(Mouse_Database,Filename)==8);
static_assert(offsetof(Mouse_Database,Head)==0x30);
static_assert(offsetof(Mouse_Database,Size)==0x38);
static_assert(offsetof(Mouse_Database,Buckets)==0x40);
static_assert(offsetof(Mouse_Database,Mask)==0x58);
static_assert(offsetof(Mouse_Database,Records)==0x68);
struct Find_Data { std::uint8_t Metadata[0x2c]; char Name[0x114]; };
static_assert(offsetof(Find_Data,Name)==0x2c);
static_assert(sizeof(Find_Data)==0x140);
// Preserve the original singleton registry insertion, including failed allocations.
void Register_Singleton_XB(std::uintptr_t instance,std::uintptr_t descriptor,std::uint64_t size,std::uintptr_t constructor) {
 void* storage=game_stl::Game_New(size);
 *reimpl::at<void*>(instance)=storage?reimpl::original<void*(*)(void*)>(constructor)(storage):nullptr;
 void* entry=reimpl::at<void>(descriptor);
 auto* list=&foundation::Singleton_Registry();
 if(list->Last==list->End)foundation::Append_Singleton_Holder(entry);else *list->Last++=entry;
}
}
namespace leaf {
void Attach_Deployed_Behaviors_XB(void* self) {
 auto* s=static_cast<Deploy_Object*>(self);Deploy_Type* type=s->Type;if(!type)return;
 for(std::int32_t i=0;i<type->Count;++i) {
  auto* name=&type->Behaviors[i];auto* row=foundation::Behavior_Registrations().data();
  for(;row->Name;++row)if(foundation::Compare_Case_Insensitive(row->Name,name->c_str())==0) {
   for(std::int32_t k=0;k<0x6a;++k) {
    // Signature from call site 0x14039ff6b: ecx behavior index; AL tested.
    if(row->Accepts&&row->Accepts(k)) {
     if(s->Behaviors[k]==0xff)Attach_Behavior_PU(s,Create_Named_Behavior_NL(name),0);
     else if(leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(s->Type),k,-1)) {
      char message[0x100];Format_Narrow_Unbounded_Flagged_IY(message,"Object %s already has the %s behavior, it should not be specified as a Deployed_Behavior too!",s->Type->Name.c_str(),name->c_str());Log_Warn_Message_Popup(message,0,0);
     }
     break;
    }
   }
   break;
  }
 }
 const auto player=s->Player;
 if(player==Current_Pointer_Field_4C(::players::Primary_Field<void>())&&s->Behaviors[0x29]!=0xff) {
  auto* mode=*engine::modes::Manager_Field<Mode_Managers*,0x38>();
  auto* p=reimpl::original<Mode_Player*(*)(void*,std::int32_t)>(0x1402ad080)(mode->Players,player);
  if(p&&s->Info&&s->Info->Enabled&&p->Kind==1)Show_Production_Options_WR(engine::ui::Command_Bar_At<void,0x140b27f60>(),s);
 }
}
REIMPL_REPLACE(0x14039fec0,leaf::Attach_Deployed_Behaviors_XB);
std::uint32_t Load_AI_Template_Directory_XB(void* self,std::uint8_t reload) {
 auto* prefix=static_cast<char*>(game_stl::Game_New(0x20));std::memcpy(prefix,".\\Data\\XML\\AI\\Templates\\\000",0x19);
 game_stl::String pattern;pattern.Pointer=static_cast<char*>(game_stl::Game_New(0x20));pattern.Size=0x1d;pattern.Capacity=0x1f;
 std::memcpy(pattern.Pointer,prefix,0x18);std::memmove(pattern.Pointer+0x18,"*.XML",5);pattern.Pointer[0x1d]=0;
 Find_Data data;void* state=Find_First_Archive_File_UL(The_Archive_Manager(),pattern.c_str(),&data);
 std::uint8_t success=1;
 if(state==reinterpret_cast<void*>(~std::uintptr_t{0}))success=0;
 else {
  do {
   if(data.Name[0]=='.'&&(data.Name[1]==0||(data.Name[1]=='.'&&data.Name[2]==0)))continue;
   game_stl::String name;game_stl::Construct_Empty(&name);Assign_String_TA(&name,data.Name,std::strlen(data.Name));
   game_stl::String directory;directory.Pointer=static_cast<char*>(game_stl::Game_New(0x20));directory.Size=0x18;directory.Capacity=0x1f;std::memcpy(directory.Pointer,prefix,0x19);
   game_stl::String path;Concatenate_Moved_Strings_SV(&path,1,&directory,&name);game_stl::Tidy(&directory);game_stl::Tidy(&name);
   if(!reload||!Registry_File_Date_Matches_KZ(engine::ai::Get_Data_Manager(),&path)) {
    if(!Load_AI_Template_File_WT(self,&path,reload)){Debug_Printf("Unable to read AI template file %s!",path.c_str());success=0;}
    else Cache_File_Timestamp_QQ(engine::ai::Get_Data_Manager(),&path);
   }
   game_stl::Tidy(&path);
  } while(Find_Next_Archive_Or_Disk_File_UO(The_Archive_Manager(),state,&data));
  engine_io::Close_Search(The_Archive_Manager(),state);
 }
 game_stl::Tidy(&pattern);game_stl::Game_Delete(prefix,0x20);return success;
}
REIMPL_REPLACE(0x1404e94e0,leaf::Load_AI_Template_Directory_XB);
}

#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_wn/leaf_api_wn.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include <bit>
#include <cmath>
namespace {
// LuaUserVar subclasses from the vtables written by 0x1402567b0.
struct Lua_Value_XB { void* VTable; std::uint64_t RefCount; void* Members; void* Links; std::uint32_t Type; std::uint32_t Padding; };
static_assert(sizeof(Lua_Value_XB)==0x28);
static_assert(offsetof(Lua_Value_XB,Type)==0x20);
struct Lua_Member_XB { Lua_Value_XB Base; void* Function; void* Owner; std::uint8_t Flag; std::uint8_t Pad[7]; };
static_assert(offsetof(Lua_Member_XB,Function)==0x28);
static_assert(offsetof(Lua_Member_XB,Owner)==0x30);
static_assert(offsetof(Lua_Member_XB,Flag)==0x38);
static_assert(sizeof(Lua_Member_XB)==0x40);
struct Lua_Script_XB { std::uint8_t Pad[0xd8]; void* Event; std::uint8_t Gap[0x42]; std::uint8_t RegisterBuiltins; };
static_assert(offsetof(Lua_Script_XB,Event)==0xd8);
static_assert(offsetof(Lua_Script_XB,RegisterBuiltins)==0x122);
struct Arc_Target_XB { std::uint8_t Pad[0x4c]; std::int32_t HasObject; };
static_assert(offsetof(Arc_Target_XB,HasObject)==0x4c);
struct Arc_Query_XB { float RadiusX,RadiusY,Unit; std::uint32_t Zero; float StartX,StartY,EndX,EndY,TimeStart,TimeEnd; std::uint64_t Sentinel,Ignored;std::uint32_t Layer,Padding;std::uint64_t Tail; };
static_assert(sizeof(Arc_Query_XB)==0x48);
static_assert(offsetof(Arc_Query_XB,RadiusX)==0);
static_assert(offsetof(Arc_Query_XB,RadiusY)==4);
static_assert(offsetof(Arc_Query_XB,Unit)==8);
static_assert(offsetof(Arc_Query_XB,Zero)==0xc);
static_assert(offsetof(Arc_Query_XB,StartX)==0x10);
static_assert(offsetof(Arc_Query_XB,StartY)==0x14);
static_assert(offsetof(Arc_Query_XB,EndX)==0x18);
static_assert(offsetof(Arc_Query_XB,EndY)==0x1c);
static_assert(offsetof(Arc_Query_XB,TimeStart)==0x20);
static_assert(offsetof(Arc_Query_XB,TimeEnd)==0x24);
static_assert(offsetof(Arc_Query_XB,Ignored)==0x30);
static_assert(offsetof(Arc_Query_XB,Layer)==0x38);
void Init_Arc_Query_XB(Arc_Query_XB* query,void* object,float radius,std::uint64_t ignored) {
 leaf_h::Init_Sentinel_Record(reinterpret_cast<leaf_h::SentinelRecord*>(query));query->RadiusX=radius;query->RadiusY=radius;query->Unit=1;query->Zero=0;
 query->TimeStart=static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>());query->TimeEnd=4294967296.0f;
 query->Layer=static_cast<std::uint32_t>(static_cast<std::int32_t>(Get_Object_Movement_Layer(reinterpret_cast<GameObjectClass*>(object),static_cast<std::uint8_t>(0))));query->Ignored=ignored;
}
std::uint32_t Arc_Obstacles_XB(Arc_Query_XB* query,float yDelta,float z,float y,std::uintptr_t site) {
 void* mode=*engine::modes::Manager_Field<void*,0x38>();
 // Signatures from call sites 0x1405d0b1a / 0x1405d151d: rcx mode; xmm1 delta Y,
 // xmm2 candidate Z, xmm3 candidate Y are defined arithmetic results; slot 71 returns RAX.
 using Get=void*(*)(void*,float,float,float);
 void* service=(*static_cast<Get**>(mode))[71](mode,yDelta,z,y);(void)site;
 if(!service)return 0;
 auto first=static_cast<std::uint32_t>(leaf::Query_Collision_Mask_Entry(service,query));
 Arc_Query_XB second;leaf::Copy_Ellipse_Query_Record_T(&second,query);second.RadiusY+=*engine::config::Game_Constants_Field<float,0x1414>();second.Layer=8;
 return first|static_cast<std::uint32_t>(leaf::Query_Collision_Mask_Entry(service,&second));
}
float Arc_Cos_XB(float value){return (std::bit_cast<std::uint32_t>(value)&0x7f800000u)>0x1d000000u?foundation::Cosine(value):1.0f;}
float Arc_Sin_XB(float value){return (std::bit_cast<std::uint32_t>(value)&0x7f800000u)>0x1d000000u?foundation::Sine(value):value;}
float Abs_Angle_XB(float value){return static_cast<float>(foundation::Absolute(static_cast<double>(value)));}
bool Arc_Point_Allowed_XB(void* self,void* object,float* point,void* list) {
 engine::pathfinding::Get_Space_Pathfinder();
 return leaf::Point_Inside_Mode_Bounds_NF(point,0)&&leaf::Is_Clear_Of_Proximity_List_KT(self,object,point,list);
}
}
namespace leaf {
void Register_Script_Builtins_XB(void* self) {
 auto* script=static_cast<Lua_Script_XB*>(self);if(!script->RegisterBuiltins)return;
 auto add=[&](void* value,const char* name){engine::lua::Publish_Startup_Builtin(self,value,name);};
 add(engine::lua::New_Startup_Builtin(engine::lua::Startup_Builtin::StringCompare),"StringCompare");add(engine::lua::New_Startup_Builtin(engine::lua::Startup_Builtin::Exit),"_ScriptExit");
 add(engine::lua::New_Startup_Builtin(engine::lua::Startup_Builtin::Message),"_ScriptMessage");add(engine::lua::New_Startup_Builtin(engine::lua::Startup_Builtin::DebugBreak),"_DebugBreak");add(engine::lua::New_Startup_Builtin(engine::lua::Startup_Builtin::CustomMessage),"_CustomScriptMessage");
 add(Construct_Thread_Value_WR(0x41),"ThreadValue");
 auto* global=engine::lua::New_Startup_Builtin(engine::lua::Startup_Builtin::GlobalValue);
 add(global,"GlobalValue");add(engine::lua::New_Startup_Builtin(engine::lua::Startup_Builtin::MessagePopup),"_MessagePopup");add(engine::lua::New_Startup_Builtin(engine::lua::Startup_Builtin::DebugPrint),"_OuputDebug");
 add(engine::lua::New_Startup_Builtin(engine::lua::Startup_Builtin::GetThreadID),"GetThreadID");add(engine::lua::New_Startup_Builtin(engine::lua::Startup_Builtin::DumpCallStack),"DumpCallStack");
 add(engine::lua::New_Thread_Command(),"Create_Thread");
 add(engine::lua::New_Thread_Command(),"Thread");
 add(engine::lua::New_Startup_Builtin(engine::lua::Startup_Builtin::ConsolePrint),"lc");
 auto* event=static_cast<Lua_Value_XB*>(Create_Get_Event_WN(0x3d));add(event,"GetEvent");
 if(script->Event!=event) {
  // Signature from call site 0x140256cad: rcx old smart pointer, slot 1 release.
  if(script->Event)(*static_cast<void(***)(void*)>(script->Event))[1](script->Event);
  script->Event=event;
  // Signature from call site 0x140256cbd: rcx new event, slot 0 add reference.
  (*reinterpret_cast<void(***)(void*)>(event))[0](event);
 }
}
REIMPL_REPLACE(0x1402567b0,leaf::Register_Script_Builtins_XB);
float Find_Clear_Arc_Angle_XB(void* self,void* object,void* target,const float* destination,float distance,float angularStep,std::uint64_t ignored,void* exclusions) {
 if(!object)return 0;
 std::uint32_t mask=0;
 if(static_cast<Arc_Target_XB*>(target)->HasObject){float position[3];mask=Query_Movement_Mask_TE(self,object,Clamp_Position_To_Mode_PT(target,position,nullptr));}
 Arc_Query_XB query;Init_Arc_Query_XB(&query,object,std::fabs((distance*angularStep)/2.0f),ignored);
 float origin[3];Clamp_Target_Position_WP(target,origin,nullptr);
 float dx=destination[0]-origin[0],dy=destination[1]-origin[1],dz=destination[2]-origin[2];
 const float length=foundation::Square_Root((dx*dx+dy*dy)+dz*dz);
 if(length>0){const float inverse=1.0f/length;dx*=inverse;dy*=inverse;dz*=inverse;}
 const float step=((3.1415927410125732f*2.0f)/360.0f)*4.0f;
 dx*=distance;dy*=distance;dz*=distance;
 float angle=0;
 while(1.5707963267948966>static_cast<double>(Abs_Angle_XB(angle))) {
  const float cosine=Arc_Cos_XB(angle),sine=Arc_Sin_XB(angle);
  const float yDelta=dx*sine+cosine*dy;
  float point[3]={origin[0]+(dx*cosine-sine*dy),origin[1]+yDelta,origin[2]+dz};
  query.StartX=point[0];query.StartY=point[1];query.EndX=point[0];query.EndY=point[1];
  const auto bits=Arc_Obstacles_XB(&query,yDelta,point[2],point[1],0x1405d151d);
  if(!(mask&bits)&&Arc_Point_Allowed_XB(self,object,point,exclusions))return angle;
  if(angle==0)angle=std::fabs(step);else {const bool positive=angle>0;angle=-angle;if(!positive)angle+=std::fabs(step);}
 }
 return 0;
}
REIMPL_REPLACE(0x1405d11e0,leaf::Find_Clear_Arc_Angle_XB);
float Find_Clear_Arc_Midpoint_XB(void* self,void* object,void* target,const float* destination,float distance,float span,float required,std::uint64_t ignored,void* exclusions) {
 if(!object)return 0;
 float origin[3];Clamp_Target_Position_WP(target,origin,nullptr);
 float angle=(span>0?-required:required)*0.5f;
 float bestEnd=0,bestStart=0,runStart=angle;bool inRun=false;
 float dx=destination[0]-origin[0],dy=destination[1]-origin[1],dz=destination[2]-origin[2];
 const float length=foundation::Square_Root((dx*dx+dy*dy)+dz*dz);
 if(length>0){const float inverse=1.0f/length;dx*=inverse;dy*=inverse;dz*=inverse;}
 float step=((3.1415927410125732f*2.0f)/360.0f)*4.0f;if(!(span>0))step=-step;
 dx*=distance;dy*=distance;dz*=distance;
 Arc_Query_XB query;Init_Arc_Query_XB(&query,object,std::fabs((distance*span)/2.0f),ignored);
 std::uint32_t mask=0;
 if(static_cast<Arc_Target_XB*>(target)->HasObject){float position[3];mask=Query_Movement_Mask_TE(self,object,Clamp_Position_To_Mode_PT(target,position,nullptr));}
 do {
  const float cosine=Arc_Cos_XB(angle),sine=Arc_Sin_XB(angle);const float yDelta=dx*sine+cosine*dy;
  float point[3]={origin[0]+(dx*cosine-sine*dy),origin[1]+yDelta,origin[2]+dz};
  query.StartX=point[0];query.StartY=point[1];query.EndX=point[0];query.EndY=point[1];
  const auto bits=Arc_Obstacles_XB(&query,yDelta,point[2],point[1],0x1405d0b1a);
  if(!(mask&bits)&&Arc_Point_Allowed_XB(self,object,point,exclusions)) {
   if(!inRun){inRun=true;runStart=angle;}
   if(Abs_Angle_XB(angle-runStart)>=required)return (angle+runStart)*0.5f;
  } else if(inRun) {
   inRun=false;const float end=angle-span;
   if(Abs_Angle_XB(end-runStart)>Abs_Angle_XB(bestEnd-bestStart)){bestStart=runStart;bestEnd=end;}
  }
  angle+=step;
  if(step>0){if(!(static_cast<double>(angle)<=1.5707963267948966))break;}
  else if(!(-1.5707963267948966<=static_cast<double>(angle)))break;
 }while(true);
 return (bestEnd+bestStart)*0.5f;
}
REIMPL_REPLACE(0x1405d07e0,leaf::Find_Clear_Arc_Midpoint_XB);
}

#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include <windows.h>
#include <xmmintrin.h>
namespace {
struct Route_Object_XB { std::uint8_t Pad[0x78]; float Position[3]; std::uint8_t Gap[0x2b1]; std::uint8_t HasRoute; };
static_assert(offsetof(Route_Object_XB,Position)==0x78);
static_assert(offsetof(Route_Object_XB,HasRoute)==0x335);
struct Route_Mode_XB { void* VTable; std::uint8_t Pad[0x88]; void* Camera; };
static_assert(offsetof(Route_Mode_XB,Camera)==0x90);
struct Route_Info_XB {std::uint8_t Pad[0x108];std::uint8_t Always;};
static_assert(offsetof(Route_Info_XB,Always)==0x108);
struct Route_Player_XB {std::uint8_t Pad[0x68];Route_Info_XB* Info;};
static_assert(offsetof(Route_Player_XB,Info)==0x68);
struct Route_Request_XB {Route_Player_XB* Player;Route_Object_XB* Start;Route_Object_XB* End;std::uint8_t Flags[6];std::uint8_t Pad[2];};
static_assert(sizeof(Route_Request_XB)==0x20);
static_assert(offsetof(Route_Request_XB,Player)==0);
static_assert(offsetof(Route_Request_XB,Start)==8);
static_assert(offsetof(Route_Request_XB,End)==0x10);
static_assert(offsetof(Route_Request_XB,Flags)==0x18);
struct Route_Owner_XB {std::uint8_t Pad[0x68];void* Gate;Route_Object_XB* Start;Route_Object_XB* End;DynamicVectorClass<void*> Lines;void* LineKey;Route_Object_XB* Previous;float PreviousPosition[3];std::uint8_t Gap[4];game_stl::Vector<Route_Object_XB*> Path;};
static_assert(offsetof(Route_Owner_XB,Gate)==0x68);
static_assert(offsetof(Route_Owner_XB,Start)==0x70);
static_assert(offsetof(Route_Owner_XB,End)==0x78);
static_assert(offsetof(Route_Owner_XB,Lines)==0x80);
static_assert(offsetof(Route_Owner_XB,LineKey)==0x98);
static_assert(offsetof(Route_Owner_XB,Previous)==0xa0);
static_assert(offsetof(Route_Owner_XB,PreviousPosition)==0xa8);
static_assert(offsetof(Route_Owner_XB,Path)==0xb8);
struct Line_Holder_XB { void* Object; };
static_assert(offsetof(Line_Holder_XB,Object)==0);
void Clear_Route_Lines_XB(Route_Owner_XB* s) {
 for(std::int32_t i=0;i<s->Lines.ActiveCount;++i)if(s->Lines.Vector[i]){leaf::Delete_Line_Holder_PG(s->Lines.Vector[i],1);s->Lines.Vector[i]=nullptr;}
}
void Set_Line_Key_XB(void* holder,void* key) {
 auto* h=static_cast<Line_Holder_XB*>(holder);if(h->Object)reimpl::original<void(*)(void*,void*)>(0x140380170)(h->Object,key);
}
}
namespace leaf {
bool Update_Route_Preview_XB(void* self,const float* point) {
 auto* s=static_cast<Route_Owner_XB*>(self);auto* mode=*engine::modes::Manager_Field<Route_Mode_XB*,0x38>();
 float origin[3],direction[3];Camera_Pixel_Ray_RY(mode->Camera,_mm_cvtt_ss2si(_mm_set_ss(point[0])),_mm_cvtt_ss2si(_mm_set_ss(point[1])),origin,direction);
 float end[3]={origin[0]+direction[0]*10000.0f,origin[1]+direction[1]*10000.0f,origin[2]+direction[2]*10000.0f};
 float position[3]={((end[0]-origin[0])/(end[2]-origin[2]))*(0.0f-origin[2])+origin[0],((end[1]-origin[1])/(end[2]-origin[2]))*(0.0f-origin[2])+origin[1],0};
 float pixel[2]={point[0],point[1]};auto* picked=static_cast<Route_Object_XB*>(Pick_Object_At_Point_SO(self,pixel,nullptr));
 if(!picked)picked=reimpl::original<Route_Object_XB*(*)(void*)>(0x1403d1fd0)(engine::ui::Command_Bar_At<void,0x140b27f60>());
 if(picked&&picked->HasRoute!=0xff){s->End=picked;position[0]=picked->Position[0];position[1]=picked->Position[1];position[2]=picked->Position[2];*engine::ui::Command_Bar_At<void*,0x140b29f90>()=picked;}
 else s->End=nullptr;
 auto* start=s->Start;if(!start){s->End=nullptr;return true;}
 if(start==s->End) {
  Clear_Route_Lines_XB(s);
  if(s->Lines.Vector) {
   if(s->Lines.IsAllocated){auto heap=(*reimpl::at<HANDLE(WINAPI*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();(*reimpl::at<BOOL(WINAPI*)(HANDLE,DWORD,LPVOID)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,s->Lines.Vector);}
   else game_stl::Game_Delete(s->Lines.Vector,0);
   s->Lines.VectorMax=0;s->Lines.Vector=nullptr;s->Lines.ActiveCount=0;
  }
  return true;
 }
 float color[4];engine::graphics::Color_Constructor<void*(*)(void*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(color,0x80,0x80,0x80,0xff);

 mode=*engine::modes::Manager_Field<Route_Mode_XB*,0x38>();if(!mode){return true;}
 // Signature from call site 0x14003dc15: rcx mode, slot 32; RAX line owner.
 auto* lineOwner=(*reinterpret_cast<void*(***)(void*)>(mode))[32](mode);
 if(!lineOwner){return true;}
 if(start==s->Previous&&position[0]==s->PreviousPosition[0]&&position[1]==s->PreviousPosition[1]&&position[2]==s->PreviousPosition[2]){return true;}
 Clear_Route_Lines_XB(s);
 if(s->End) {
  Route_Request_XB request;reimpl::original<void*(*)(void*)>(0x1403eeff0)(&request);
  request.Player=static_cast<Route_Player_XB*>(Current_Pointer(::players::Primary_Field<void>()));request.Start=start;request.End=s->End;
  if(request.Player->Info->Always)request.Flags[0]=1;
  else request.Flags[0]=static_cast<std::uint8_t>(Get_Object_Gate(s->Gate))!=0;
  request.Flags[1]=static_cast<std::uint8_t>(Get_Object_Gate(s->Gate));request.Flags[4]=1;request.Flags[2]=static_cast<std::uint8_t>(Get_Object_Gate(s->Gate));
  void* paths=engine::modes::Get_Galactic_Pathfinder();
  if(!Find_Object_Path_WS(paths,&request,&s->Path)||!engine::modes::Validate_Galactic_Path(engine::modes::Get_Galactic_Pathfinder(),&s->Path)) {s->Path.Last=s->Path.First;return false;}
  Resize_Pointer_Vector_BV(&s->Lines,static_cast<std::uint32_t>(s->Path.Last-s->Path.First)-1,1,0);
  for(std::int32_t i=0;i<s->Lines.ActiveCount;++i) {
   void* storage=game_stl::Game_New(0x20);s->Lines.Vector[i]=storage?Construct_Line_Holder_OY(storage,0):nullptr;
   Set_Line_Key_XB(s->Lines.Vector[i],s->LineKey);
   const auto count=static_cast<std::uint64_t>(s->Path.Last-s->Path.First);
   auto* a=static_cast<std::uint64_t>(i)<count?s->Path.First[i]:nullptr;auto* b=static_cast<std::uint64_t>(i+1)<count?s->Path.First[i+1]:nullptr;
   // The original adds 0x78 even to a missing path entry.
   const float* pa=a?a->Position:reinterpret_cast<const float*>(0x78);const float* pb=b?b->Position:reinterpret_cast<const float*>(0x78);
   Create_Owned_Line_TC(s->Lines.Vector[i],lineOwner,pa,pb,engine::config::Game_Constants_Field<game_stl::String,0x70>()->c_str(),color,2.0f,nullptr,1);
  }
 } else {
  s->Lines.ActiveCount=0;float dy=position[1]-start->Position[1],dx=position[0]-start->Position[0],dz=position[2]-start->Position[2];
  const float length=foundation::Square_Root((dy*dy+dx*dx)+dz*dz);
  if(*engine::config::Game_Constants_Field<float,0x108>()>length) {
   float dark[4];engine::graphics::Color_Constructor<void*(*)(void*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(dark,0x32,0x32,0x32,0xff);
   void* storage=game_stl::Game_New(0x20);void* line=storage?Construct_Line_Holder_OY(storage,0):nullptr;Set_Line_Key_XB(line,s->LineKey);
   Create_Owned_Line_TC(line,lineOwner,start->Position,position,engine::config::Game_Constants_Field<game_stl::String,0x70>()->c_str(),dark,2.0f,nullptr,1);
   const auto capacity=s->Lines.VectorMax;
   if(s->Lines.ActiveCount>=capacity)Resize_Pointer_Vector_BV(&s->Lines,static_cast<std::uint32_t>(capacity+(capacity/10<10?10:capacity/10)),0,1);
   s->Lines.Vector[s->Lines.ActiveCount]=line;++s->Lines.ActiveCount;
  }
  s->Path.Last=s->Path.First;
 }
 s->Previous=start;s->PreviousPosition[0]=position[0];s->PreviousPosition[2]=position[2];s->PreviousPosition[1]=position[1];return true;
}
REIMPL_REPLACE(0x14003da30,leaf::Update_Route_Preview_XB);
}

#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/leaf/leaf_wd/leaf_api_wd.hpp"
#include "game/leaf/leaf_wv/leaf_api_wv.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
namespace {
struct Movement_Type_XB {std::uint8_t Pad[0x384];float Linear;std::uint8_t Gap[0xa74];float Height;std::uint8_t Gap2[0x1318];float Radius;};
static_assert(offsetof(Movement_Type_XB,Linear)==0x384);
static_assert(offsetof(Movement_Type_XB,Height)==0xdfc);
static_assert(offsetof(Movement_Type_XB,Radius)==0x2118);
struct Movement_Data_XB {std::uint8_t Pad[8];float Destination[3];float Offset[3];std::uint8_t Gap[0x18];std::uint32_t Facing[3];std::uint8_t Gap2[0x180];std::int32_t Cell[2];std::uint8_t Gap3[0x24];void* Queue;std::uint8_t Gap4[0x50];std::int32_t Force;};
static_assert(offsetof(Movement_Data_XB,Destination)==8);
static_assert(offsetof(Movement_Data_XB,Offset)==0x14);
static_assert(offsetof(Movement_Data_XB,Facing)==0x38);
static_assert(offsetof(Movement_Data_XB,Cell)==0x1c4);
static_assert(offsetof(Movement_Data_XB,Queue)==0x1f0);
static_assert(offsetof(Movement_Data_XB,Force)==0x248);
struct Movement_Object_XB {void* VTable;std::uint8_t Pad[0x50];std::int32_t Player;std::uint8_t Gap[0x1c];float Position[3];std::uint32_t Facing[3];std::uint8_t Gap2[0x18];Movement_Data_XB* Data;std::uint8_t Gap3[0x40];void* Modifiers;std::uint8_t Gap4[0x18];void* FormationLink;std::uint8_t Gap5[0x180];Movement_Type_XB* Type;std::uint8_t Gap6[0x10];Movement_Object_XB* Parent;std::uint8_t Gap7[0x90];std::uint8_t FormationBehavior;std::uint8_t Gap8[0x57];std::uint8_t Flags;};
static_assert(offsetof(Movement_Object_XB,Player)==0x58);
static_assert(offsetof(Movement_Object_XB,Position)==0x78);
static_assert(offsetof(Movement_Object_XB,Facing)==0x84);
static_assert(offsetof(Movement_Object_XB,Data)==0xa8);
static_assert(offsetof(Movement_Object_XB,Modifiers)==0xf0);
static_assert(offsetof(Movement_Object_XB,FormationLink)==0x110);
static_assert(offsetof(Movement_Object_XB,Type)==0x298);
static_assert(offsetof(Movement_Object_XB,Parent)==0x2b0);
static_assert(offsetof(Movement_Object_XB,FormationBehavior)==0x348);
static_assert(offsetof(Movement_Object_XB,Flags)==0x3a0);
struct Movement_XB {std::uint8_t Pad[0x28];Movement_Object_XB* Object;};
static_assert(offsetof(Movement_XB,Object)==0x28);
struct Modifier_Owner_XB {std::uint8_t Pad[0x138];void* Modifiers;};
static_assert(offsetof(Modifier_Owner_XB,Modifiers)==0x138);
struct Cell_Node_XB {void* Unused;Cell_Node_XB* Next;void* Previous;void* ObjectLink;};
static_assert(offsetof(Cell_Node_XB,Next)==8);
static_assert(offsetof(Cell_Node_XB,ObjectLink)==0x18);
struct Cell_XB {std::uint8_t Pad[8];Cell_Node_XB Head;};
static_assert(offsetof(Cell_XB,Head)==8);
void* Movement_Grid_XB(){return engine::modes::fighter_cells::Get();}
void* Last_Movement_Element_XB(void* data){return collision::Collision_Last_Ticket(data);}
bool Movement_Pending_XB(void* data){if(!Last_Movement_Element_XB(data))return false;return !leaf_h::Cursor_At_Last_Or_Empty(static_cast<leaf_h::Entries52Owner*>(Last_Movement_Element_XB(data)));}
std::int32_t Formation_Count_XB(void* group){return collision::Interface_Member_Count(group);}
Movement_Object_XB* Formation_At_XB(void* group,std::int32_t i){return static_cast<Movement_Object_XB*>(collision::Interface_Member_At(group,i));}
void Clear_Movement_Queue_XB(Movement_Data_XB* data,Movement_Object_XB* object){reinterpret_cast<LocomotorDataPackClass*>(data)->Clear_Queued_Elements(object,data->Force);}
void Set_Movement_Offset_XB(Movement_XB* self,Movement_Data_XB* data,bool reverseAdd) {
 auto* object=self->Object;float position[3];
 if(reverseAdd){position[0]=data->Offset[0]+object->Position[0];position[1]=data->Offset[1]+object->Position[1];position[2]=data->Offset[2]+object->Position[2];}
 else {position[0]=object->Position[0]+data->Offset[0];position[1]=object->Position[1]+data->Offset[1];position[2]=object->Position[2]+data->Offset[2];}
 leaf::Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(object),position,0);
}
}
namespace leaf {
void Update_Hero_Target_Movement_XB(void* self) {
 auto* s=static_cast<Movement_XB*>(self);auto* parent=s->Object->Parent;auto* data=s->Object->Data;
 void* formation=nullptr;Movement_Object_XB* leader=nullptr;
 if(parent&&parent->FormationBehavior!=0xff) {
  // Signature from call site 0x1405cc272: rcx parent, edx=0x16, RAX formation behavior, slot 2.
  using Get=void*(*)(void*,std::uint32_t);formation=(*reinterpret_cast<Get**>(parent))[2](parent,0x16);
  leader=static_cast<Movement_Object_XB*>(Get_First_Node_Link(parent->FormationLink));
 }
 if(s->Object->Modifiers) {
  auto* owner=static_cast<Modifier_Owner_XB*>(s->Object->Modifiers);std::uint32_t zero=0;leaf_h::RecordKey key;
  leaf_h::Key_Init_From_Source(&key,reinterpret_cast<leaf_h::RecordSource*>(s->Object),~std::uint64_t{0},0);
  Set_Keyed_Modifier_UA(owner->Modifiers,&zero,&engine::modifiers::Formation_Category_Key,&key,engine::modifiers::Empty_Label,-1.0f);Clear_Object_Key_Record(&key);
 }
 std::int32_t index=-1;auto* selectedData=parent?parent->Data:data;Movement_Object_XB* target=nullptr;
 if(selectedData->Queue) {
  target=static_cast<Movement_Object_XB*>(Find_Queued_Target_CF(selectedData->Queue,&index,-1));
  if(!target||(target->Flags&2)) {
   auto* owner=s->Object->Parent;target=nullptr;
   if(owner&&owner->Data&&owner->Data->Cell[0]>=0) {
    auto* cell=static_cast<Cell_XB*>(engine::modes::fighter_cells::Cell_At(Movement_Grid_XB(),owner->Data->Cell));
    auto* head=&cell->Head;
    for(auto* node=head->Next;node!=head;node=node->Next) {
     auto* candidate=node->ObjectLink?reinterpret_cast<Movement_Object_XB*>(static_cast<std::uint8_t*>(node->ObjectLink)-0x18):nullptr;
     if(candidate&&!(candidate->Flags&2)&&Relate_Related_Owner_Pair_Entry(owner,static_cast<std::uintptr_t>(static_cast<std::int64_t>(candidate->Player)),0)) {
      Dispatch_Attack_WB(owner,candidate,0,0,0,0xffffffffu,0);
      target=static_cast<Movement_Object_XB*>(Find_Attached_Target_BQ(owner,nullptr));if(target)break;
     }
    }
   }
  }
 }
 if(!target||(target->Flags&2)||Check_Mode_Grid_Points_PC(*engine::modes::Manager_Field<void*,0x38>(),s->Object->Player,target,1)) {
  if(Movement_Pending_XB(selectedData)){Update_Movement_Path_WW(self);return;}
  if(formation) {
   Detach_Cell_Element_SG(Movement_Grid_XB(),parent);
   if(s->Object==leader) {
    gameobject::Set_Team_Flag_45(formation,0);
    const float y=data->Offset[1]+s->Object->Position[1];const float x=s->Object->Position[0]+data->Offset[0];const float z=s->Object->Type->Height;
    for(std::int32_t i=0;i<Formation_Count_XB(formation);++i) {
     auto* object=Formation_At_XB(formation,i);object->Data->Destination[0]=x;object->Data->Destination[1]=y;object->Data->Destination[2]=z;
     auto* memberData=object->Data;memberData->Facing[0]=data->Facing[0];memberData->Facing[1]=data->Facing[1];memberData->Facing[2]=data->Facing[2];
     // Signature from call site 0x1405cc89b: rcx member, edx=1, r8=member (loaded at 0x1405cc85a).
     using Get=void*(*)(void*,std::uint32_t,void*);Update_Hero_Movement_UU((*reinterpret_cast<Get**>(object))[2](object,1,object));
    }
   }
  } else {
   data->Destination[2]=data->Offset[2]+s->Object->Position[2];data->Destination[1]=data->Offset[1]+s->Object->Position[1];data->Destination[0]=s->Object->Position[0]+data->Offset[0];
   auto* object=s->Object;data->Facing[0]=object->Facing[0];data->Facing[1]=object->Facing[1];data->Facing[2]=object->Facing[2];Update_Hero_Movement_UU(self);
  }
  Set_Movement_Offset_XB(s,data,true);return;
 }
 auto* targetData=target->Data;
 if(!targetData||selectedData->Cell[0]==-1||selectedData->Cell[0]!=targetData->Cell[0]||selectedData->Cell[1]!=targetData->Cell[1]) {
  float position[3]={target->Position[0],target->Position[1],target->Position[2]};
  if(index!=-1){float out[4];auto* result=static_cast<float*>(Get_Attachment_Position_BU(target,out,index));position[0]=result[0];position[1]=result[1];position[2]=result[2];}
  const float radius=s->Object->Type->Radius+GameObject_Get_Bounds_Radius_OV(target);
  auto* reference=leader?leader:s->Object;
  float angular=Scaled_Field_38C_By_Mode(s->Object->Type);float linear=s->Object->Type->Linear;
  float yaw=::leaf::Scaled_Field_3A0_By_Mode(s->Object->Type);
  const float dx=position[0]-reference->Position[0],dy=position[1]-reference->Position[1];
  if(dx*dx+dy*dy>radius*radius) {
   if(!parent)parent=s->Object;Detach_Cell_Element_SG(Movement_Grid_XB(),parent);
   if(Movement_Pending_XB(selectedData)){Update_Movement_Path_WW(self);return;}
   if(!Avoid_Collision_WD(self,position,angular,linear,yaw)) {
    const float velocity=behaviors::Locomotor_Commanded_Speed(self);Advance_Movement_Toward_Point_UB(self,position,velocity,&angular,&linear,&yaw);
   }
   Set_Movement_Offset_XB(s,data,true);return;
  }
 }
 if(s->Object==leader) {
  for(std::int32_t i=0;i<Formation_Count_XB(formation);++i){auto* object=Formation_At_XB(formation,i);Clear_Movement_Queue_XB(object->Data,object);}
  if(parent->Data)Clear_Movement_Queue_XB(parent->Data,parent);
 } else if(!parent)Clear_Movement_Queue_XB(selectedData,s->Object);
 if(target->FormationBehavior==0xff) {
  if(!parent)parent=s->Object;Detach_Cell_Element_SG(Movement_Grid_XB(),parent);Move_Toward_Target_WW(self,target,index);
 } else Update_Movement_Target_WV(self,target);
 Set_Movement_Offset_XB(s,data,false);
}
REIMPL_REPLACE(0x1405cc220,leaf::Update_Hero_Target_Movement_XB);
}

#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_sh/leaf_api_sh.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
namespace leaf {
bool Load_Targeting_Priority_Database_XB(void* self,const void* filename,std::uint8_t reload){
 return engine::ai::Load_Targeting_Priority_Database(*static_cast<engine::ai::Targeting_Priority_Manager*>(self),*static_cast<const game_stl::String*>(filename),reload!=0);
}
REIMPL_REPLACE(0x140483f10,leaf::Load_Targeting_Priority_Database_XB);
}

#include "game/leaf/leaf_kk/leaf_api_kk.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_py/leaf_api_py.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
namespace {
struct UI_Vector_XB {void* VTable;void* Buffer;std::uint32_t Count;std::uint32_t Capacity;};
static_assert(sizeof(UI_Vector_XB)==0x18);
static_assert(offsetof(UI_Vector_XB,Buffer)==8);
static_assert(offsetof(UI_Vector_XB,Count)==0x10);
static_assert(offsetof(UI_Vector_XB,Capacity)==0x14);
struct UI_Row_XB {UI_Vector_XB Quads[4];UI_Vector_XB Text;UI_Vector_XB LastQuad;};
static_assert(sizeof(UI_Row_XB)==0x90);
static_assert(offsetof(UI_Row_XB,Text)==0x60);
static_assert(offsetof(UI_Row_XB,LastQuad)==0x78);
struct UI_Node_XB {UI_Node_XB* Left;UI_Node_XB* Parent;UI_Node_XB* Right;std::uint8_t Color;std::uint8_t Nil;};
static_assert(offsetof(UI_Node_XB,Left)==0);
static_assert(offsetof(UI_Node_XB,Parent)==8);
static_assert(offsetof(UI_Node_XB,Right)==0x10);
static_assert(offsetof(UI_Node_XB,Nil)==0x19);
struct UI_Map_XB {UI_Node_XB* Head;std::uint64_t Size;};
static_assert(offsetof(UI_Map_XB,Head)==0);
struct UI_Deque_Record_XB {game_stl::WString Text;std::uint8_t Gap[8];std::uint8_t Value[0x10];};
static_assert(offsetof(UI_Deque_Record_XB,Value)==0x28);
static_assert(sizeof(UI_Deque_Record_XB)==0x38);
struct UI_Deque_XB {void* Proxy;UI_Deque_Record_XB** Map;std::uint64_t MapSize;std::uint64_t Offset;std::uint64_t Size;};
static_assert(offsetof(UI_Deque_XB,Proxy)==0);
static_assert(offsetof(UI_Deque_XB,Map)==8);
static_assert(offsetof(UI_Deque_XB,MapSize)==0x10);
static_assert(offsetof(UI_Deque_XB,Offset)==0x18);
static_assert(offsetof(UI_Deque_XB,Size)==0x20);
static_assert(sizeof(UI_Deque_XB)==0x28);
struct UI_Smart_Record_XB {void* Pointer;std::uint8_t Rest[0x60];};
static_assert(sizeof(UI_Smart_Record_XB)==0x68);
static_assert(offsetof(UI_Smart_Record_XB,Pointer)==0);
struct UI_Shared_XB {std::uint8_t Pad[0x40];void* ReferenceVTable;};
static_assert(offsetof(UI_Shared_XB,ReferenceVTable)==0x40);
// Command-bar owner, fields and aggregate spans from 0x1402dac80.
struct UI_Owner_XB {
 std::uint8_t Pad0[0x8];
 UI_Vector_XB BaseVector;
 std::uint8_t Pad20[0x28];
 std::uint8_t StringOwner[0x518];
 UI_Vector_XB Vector560;
 std::uint8_t Pad578[0x60];
 UI_Vector_XB Vector5D8;
 std::uint8_t Pad5F0[0x20];
 game_stl::String Name;
 UI_Map_XB Map630;
 UI_Map_XB Map640;
 game_stl::List List650;
 UI_Map_XB Map660;
 UI_Map_XB Map670;
 UI_Row_XB Rows[13];
 UI_Shared_XB* Shared;
 UI_Vector_XB VectorDD8;
 std::uint8_t PadDF0[0x1b8];
 void* ReferenceFA8;
 std::uint8_t PadFB0[0x8];
 void* ReferencesFB8[6];
 std::uint8_t PadFE8[0x58];
 void* References1040[16];
 std::uint8_t Pad10C0[0x50];
 UI_Vector_XB Vector1110;
 std::uint8_t Pad1128[0x8];
 UI_Vector_XB Vector1130;
 UI_Vector_XB Vector1148;
 std::uint8_t Pad1160[0x8];
 UI_Vector_XB Vector1168;
 std::uint8_t Pad1180[0x8];
 UI_Vector_XB ObjectsA[77];
 UI_Vector_XB ObjectsB[77];
 UI_Map_XB Maps1FF8[3];
 std::uint8_t Pad2028[0x98];
 void* Reference20C0;
 std::uint8_t Pad20C8[0x28];
 UI_Vector_XB Vector20F0;
 std::uint8_t Pad2108[0x60];
 UI_Vector_XB Vector2168;
 std::uint8_t Pad2180[0xa8];
 UI_Vector_XB Vector2228;
 std::uint8_t Pad2240[0x8];
 void* References2248[4];
 std::uint8_t Pad2268[0x10];
 void* Reference2278;
 std::uint8_t Pad2280[0x8];
 UI_Smart_Record_XB SmartRecords[10];
 std::uint8_t Pad2698[0x20];
 game_stl::String String26B8;
 std::uint8_t Pad26D8[0x10];
 game_stl::WString String26E8;
 game_stl::String Strings2708[3];
 UI_Vector_XB Models2768;
 UI_Vector_XB Models2780;
 std::uint8_t Pad2798[0x8];
 void* Reference27A0;
 UI_Vector_XB Models27A8;
 std::uint8_t Pad27C0[0x100];
 std::uint8_t Records28C0[0x18];
 std::uint8_t Pad28D8[0x10];
 std::uint8_t Records28E8[0x18];
 std::uint8_t Pad2900[0x10];
 std::uint8_t Records2910[0x18];
 std::uint8_t Pad2928[0x10];
 UI_Vector_XB Vector2938;
 UI_Vector_XB Vector2950;
 std::uint8_t Pad2968[0x8];
 UI_Deque_XB Deques[4];
 std::uint8_t Pad2A10[0x8];
 UI_Vector_XB Vector2A18;
 std::uint8_t Pad2A30[0x8];
 void* Reference2A38;
 UI_Map_XB Map2A40;
 UI_Vector_XB Vectors2A50[5];
 std::uint8_t Pad2AC8[0x20];
 void* Reference2AE8;
 std::uint8_t Pad2AF0[0x8];
 std::uint8_t List2AF8[0x10];
 std::uint8_t Pad2B08[0x20];
 UI_Vector_XB Choices;
 std::uint8_t Pad2B40[0x10];
 void* Reference2B50;
 std::uint8_t Pad2B58[0x8];
 void* References2B60[2];
};
static_assert(offsetof(UI_Owner_XB,BaseVector)==0x8);
static_assert(offsetof(UI_Owner_XB,StringOwner)==0x48);
static_assert(offsetof(UI_Owner_XB,Vector560)==0x560);
static_assert(offsetof(UI_Owner_XB,Vector5D8)==0x5d8);
static_assert(offsetof(UI_Owner_XB,Name)==0x610);
static_assert(offsetof(UI_Owner_XB,Map630)==0x630);
static_assert(offsetof(UI_Owner_XB,Map640)==0x640);
static_assert(offsetof(UI_Owner_XB,List650)==0x650);
static_assert(offsetof(UI_Owner_XB,Map660)==0x660);
static_assert(offsetof(UI_Owner_XB,Map670)==0x670);
static_assert(offsetof(UI_Owner_XB,Rows)==0x680);
static_assert(offsetof(UI_Owner_XB,Shared)==0xdd0);
static_assert(offsetof(UI_Owner_XB,VectorDD8)==0xdd8);
static_assert(offsetof(UI_Owner_XB,ReferenceFA8)==0xfa8);
static_assert(offsetof(UI_Owner_XB,ReferencesFB8)==0xfb8);
static_assert(offsetof(UI_Owner_XB,References1040)==0x1040);
static_assert(offsetof(UI_Owner_XB,Vector1110)==0x1110);
static_assert(offsetof(UI_Owner_XB,Vector1130)==0x1130);
static_assert(offsetof(UI_Owner_XB,Vector1148)==0x1148);
static_assert(offsetof(UI_Owner_XB,Vector1168)==0x1168);
static_assert(offsetof(UI_Owner_XB,ObjectsA)==0x1188);
static_assert(offsetof(UI_Owner_XB,ObjectsB)==0x18c0);
static_assert(offsetof(UI_Owner_XB,Maps1FF8)==0x1ff8);
static_assert(offsetof(UI_Owner_XB,Reference20C0)==0x20c0);
static_assert(offsetof(UI_Owner_XB,Vector20F0)==0x20f0);
static_assert(offsetof(UI_Owner_XB,Vector2168)==0x2168);
static_assert(offsetof(UI_Owner_XB,Vector2228)==0x2228);
static_assert(offsetof(UI_Owner_XB,References2248)==0x2248);
static_assert(offsetof(UI_Owner_XB,Reference2278)==0x2278);
static_assert(offsetof(UI_Owner_XB,SmartRecords)==0x2288);
static_assert(offsetof(UI_Owner_XB,String26B8)==0x26b8);
static_assert(offsetof(UI_Owner_XB,String26E8)==0x26e8);
static_assert(offsetof(UI_Owner_XB,Strings2708)==0x2708);
static_assert(offsetof(UI_Owner_XB,Models2768)==0x2768);
static_assert(offsetof(UI_Owner_XB,Models2780)==0x2780);
static_assert(offsetof(UI_Owner_XB,Reference27A0)==0x27a0);
static_assert(offsetof(UI_Owner_XB,Models27A8)==0x27a8);
static_assert(offsetof(UI_Owner_XB,Records28C0)==0x28c0);
static_assert(offsetof(UI_Owner_XB,Records28E8)==0x28e8);
static_assert(offsetof(UI_Owner_XB,Records2910)==0x2910);
static_assert(offsetof(UI_Owner_XB,Vector2938)==0x2938);
static_assert(offsetof(UI_Owner_XB,Vector2950)==0x2950);
static_assert(offsetof(UI_Owner_XB,Deques)==0x2970);
static_assert(offsetof(UI_Owner_XB,Vector2A18)==0x2a18);
static_assert(offsetof(UI_Owner_XB,Reference2A38)==0x2a38);
static_assert(offsetof(UI_Owner_XB,Map2A40)==0x2a40);
static_assert(offsetof(UI_Owner_XB,Vectors2A50)==0x2a50);
static_assert(offsetof(UI_Owner_XB,Reference2AE8)==0x2ae8);
static_assert(offsetof(UI_Owner_XB,List2AF8)==0x2af8);
static_assert(offsetof(UI_Owner_XB,Choices)==0x2b28);
static_assert(offsetof(UI_Owner_XB,Reference2B50)==0x2b50);
static_assert(offsetof(UI_Owner_XB,References2B60)==0x2b60);

void Release_UI_XB(void* pointer){
 // Signature from call sites 0x1402dacd9..0x1402db416: slot 1, only rcx is defined; result ignored.
 if(pointer){using Release=void(*)(void*);(*reinterpret_cast<Release**>(pointer))[1](pointer);}
}
void Release_UI_Shared_XB(UI_Shared_XB* pointer){
 // Signature from call sites 0x1402dacb7 and 0x1402db436: rcx is the +0x40 reference-count subobject, slot 1.
 if(pointer)Release_UI_XB(&pointer->ReferenceVTable);
}
void Tidy_UI_Vector_XB(UI_Vector_XB& vector,engine::ui::CommandVector kind){engine::ui::Destroy_Command_Vector(&vector,kind);}
void Tidy_UI_Map_XB(UI_Map_XB& map,std::uintptr_t /*helper*/,std::uint64_t size){
 foundation::Erase_Trivial_Tree_Storage(map.Head->Parent,size);game_stl::Game_Delete(map.Head,size);
}
void Tidy_UI_Choices_XB(void* self){
 auto& list=*static_cast<game_stl::List*>(self);auto* head=list.Head;head->Prev->Next=nullptr;
 for(auto* node=head->Next;node;){auto* next=node->Next;game_stl::Tidy(reinterpret_cast<game_stl::String*>(reinterpret_cast<unsigned char*>(node)+0x10));game_stl::Game_Delete(node,0x50);node=next;}
 game_stl::Game_Delete(head,0x50);
}
void Tidy_UI_Records_XB(void* self,unsigned stride,unsigned kind){
 auto& v=*static_cast<game_stl::Vector<unsigned char>*>(self);if(!v.First)return;
 for(auto* p=v.First;p!=v.Last;p+=stride){
  if(kind==0)leaf::Destroy_List_Record_KL(p);
  else if(kind==1){*reinterpret_cast<void**>(p)=nullptr;*reinterpret_cast<std::uint32_t*>(p+8)=0;p[12]=0;}
  else leaf::Clear_Qword_Pair_RV(p);
 }
 game_stl::Free_Storage(&v);
}
void Tidy_UI_Deque_XB(UI_Deque_XB& deque){
 while(deque.Size){auto* record=deque.Map[(deque.Size-1+deque.Offset)&(deque.MapSize-1)];leaf::Tidy_WString_Member_Entry(&record->Text);--deque.Size;if(!deque.Size)deque.Offset=0;}
 for(auto i=deque.MapSize;i;){auto* block=deque.Map[--i];if(block)game_stl::Game_Delete(block,0x38);}
 if(deque.Map)game_stl::Deallocate_Bytes(deque.Map,deque.MapSize*8);
 auto* proxy=deque.Proxy;deque.MapSize=0;deque.Map=nullptr;deque.Proxy=nullptr;game_stl::Game_Delete(proxy,0x10);
}
}
namespace leaf {
std::uintptr_t Destroy_Command_Bar_Owner_XB(void* self){
 engine::maps::Detach_Marker_Borrowers(self);
 auto* s=static_cast<UI_Owner_XB*>(self);
 Release_UI_Shared_XB(s->Shared);s->Shared=nullptr;Reset_Command_Bar_WR(self);
 Release_UI_XB(s->References2B60[1]);Release_UI_XB(s->References2B60[0]);Release_UI_XB(s->Reference2B50);
 // RTTI: DynamicVectorClass<CorruptionChoiceProperties>, SmartPtr<ModelClass>, GameObjectClass*, ComponentQuadStruct*, ComponentTextStruct*.
 engine::ui::Destroy_Command_Vector(&s->Choices,engine::ui::CommandVector::Corruption);
 Tidy_UI_Choices_XB(s->List2AF8);Release_UI_XB(s->Reference2AE8);
 for(int i=4;i>=0;--i)engine::ui::Destroy_Command_Vector(&s->Vectors2A50[i],engine::ui::CommandVector::Components);
 engine::maps::Clear_Marker_Payloads(self);
 Tidy_UI_Map_XB(s->Map2A40,0,0x38);Release_UI_XB(s->Reference2A38);
 engine::ui::Destroy_Command_Vector(&s->Vector2A18,engine::ui::CommandVector::Buttons);
 for(int i=3;i>=0;--i)Tidy_UI_Deque_XB(s->Deques[i]);
 engine::ui::Destroy_Command_Vector(&s->Vector2950,engine::ui::CommandVector::Buttons);engine::ui::Destroy_Command_Vector(&s->Vector2938,engine::ui::CommandVector::Buttons);
 Tidy_UI_Records_XB(s->Records2910,0x68,0);Tidy_UI_Records_XB(s->Records28E8,0x10,1);Tidy_UI_Records_XB(s->Records28C0,0x10,2);
 engine::graphics::Install_Texture_Reference_Table(&s->Models27A8);engine::graphics::Tidy_Texture_References(&s->Models27A8);Release_UI_XB(s->Reference27A0);
 engine::graphics::Install_Texture_Reference_Table(&s->Models2780);engine::graphics::Tidy_Texture_References(&s->Models2780);engine::graphics::Install_Texture_Reference_Table(&s->Models2768);engine::graphics::Tidy_Texture_References(&s->Models2768);
 for(int i=2;i>=0;--i)game_stl::Tidy(&s->Strings2708[i]);Tidy_WString_Member_Entry(&s->String26E8);game_stl::Tidy(&s->String26B8);
 for(int i=9;i>=0;--i)Release_UI_XB(s->SmartRecords[i].Pointer);
 Release_UI_XB(s->Reference2278);for(int i=3;i>=0;--i)Release_UI_XB(s->References2248[i]);
 engine::ui::Destroy_Command_Vector(&s->Vector2228,engine::ui::CommandVector::Blips);engine::ui::Destroy_Command_Vector(&s->Vector2168,engine::ui::CommandVector::Components);engine::ui::Destroy_Command_Vector(&s->Vector20F0,engine::ui::CommandVector::Buttons);Release_UI_XB(s->Reference20C0);
 for(int i=2;i>=0;--i)Tidy_UI_Map_XB(s->Maps1FF8[i],0,0x30);
 for(int i=76;i>=0;--i)Tidy_UI_Vector_XB(s->ObjectsB[i],engine::ui::CommandVector::Objects);
 for(int i=76;i>=0;--i)Tidy_UI_Vector_XB(s->ObjectsA[i],engine::ui::CommandVector::Objects);
 engine::ui::Destroy_Command_Vector(&s->Vector1168,engine::ui::CommandVector::Tutorials);engine::ui::Destroy_Command_Vector(&s->Vector1148,engine::ui::CommandVector::Components);engine::ui::Destroy_Command_Vector(&s->Vector1130,engine::ui::CommandVector::Components);engine::ui::Destroy_Command_Vector(&s->Vector1110,engine::ui::CommandVector::Types);
 for(int i=15;i>=0;--i)Release_UI_XB(s->References1040[i]);for(int i=5;i>=0;--i)Release_UI_XB(s->ReferencesFB8[i]);Release_UI_XB(s->ReferenceFA8);
 engine::ui::Destroy_Command_Vector(&s->VectorDD8,engine::ui::CommandVector::Planets);Release_UI_Shared_XB(s->Shared);
 for(int i=12;i>=0;--i){auto& row=s->Rows[i];Tidy_UI_Vector_XB(row.LastQuad,engine::ui::CommandVector::Quads);Tidy_UI_Vector_XB(row.Text,engine::ui::CommandVector::Text);for(int j=3;j>=0;--j)Tidy_UI_Vector_XB(row.Quads[j],engine::ui::CommandVector::Quads);}
 foundation::Erase_String_Tree50(&s->Map670,&s->Map670,s->Map670.Head->Parent);game_stl::Game_Delete(s->Map670.Head,0x50);
 Tidy_UI_Map_XB(s->Map660,0,0x30);
 s->List650.Head->Prev->Next=nullptr;auto* node=s->List650.Head->Next;while(node){auto* next=node->Next;game_stl::Game_Delete(node,0x18);node=next;}game_stl::Game_Delete(s->List650.Head,0x18);
 Tidy_UI_Map_XB(s->Map640,0,0x30);Tidy_UI_Map_XB(s->Map630,0,0x30);game_stl::Tidy(&s->Name);
 engine::ui::Destroy_Command_Vector(&s->Vector5D8,engine::ui::CommandVector::Buttons);engine::ui::Destroy_Command_Vector(&s->Vector560,engine::ui::CommandVector::Buttons);Destroy_Ten_String_Owner_KK(s->StringOwner);
 // Native destructor convention returns zero after storage cleanup.
 return engine::ui::Destroy_Command_Vector(&s->BaseVector,engine::ui::CommandVector::Buttons);
}
REIMPL_REPLACE(0x1402dac80,leaf::Destroy_Command_Bar_Owner_XB);
}
