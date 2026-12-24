#include "game/modes/mode_vectors.hpp"
#include "game/leaf/leaf_l/flag_value_positive.hpp"
#include "game/leaf/leaf_jh/leaf_api_jh.hpp"
#include "game/ai/hint_sets.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/behaviors/locomotor_runtime.hpp"
#include "game/ai/perception_manager.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_gy/rectangle_cells.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/ai/area_match_scratch.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/modes/formation_altitude.hpp"
#include "game/leaf/leaf_ae/entry12_lookup.hpp"
#include "game/leaf/leaf_ai/partner_limit.hpp"
#include "game/leaf/leaf_k/scaled_field_3a0.hpp"
#include "game/foundation/modifier_literals.hpp"
#include "game/foundation/angle_wrap.hpp"
#include "game/pathfinding/space_pathfinder.hpp"
#include "game/ai/learning_system.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/players/index_lookup.hpp"
#include "game/modes/fighter_cells.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ai/perceptual_wrappers.hpp"
#include "game/ai/perception_runtime.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/render/lightning.hpp"
#include "game/foundation/hardpoint_database.hpp"
#include "game/ui/control_notification.hpp"
#include "game/config/game_constants.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include <cstdint>
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include <string>
std::int64_t Name_Hash_Schrage(std::uint64_t,const std::string*);
#include "game/ai/difficulty_manager.hpp"
#include <memory>
#include "game/foundation/enum_conversion.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/lua/cleanup.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/foundation/property_registry.hpp"
#include "game/ability/registry.hpp"
#include "game/modes/perception_grid.hpp"
#include "game/lua/script/find_commands.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/foundation/string_container_cleanup.hpp"
#include "game/foundation/integer_parsing.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/cull_tree.hpp"
#include "game/render/cubic_spline.hpp"
#include "game/xml/document.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "core/hook.hpp"
#include "game/ui/listbox.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_wv/leaf_api_wv.hpp"
#include "game/leaf/leaf_wm/leaf_api_wm.hpp"
#include "game/leaf/leaf_wg/leaf_api_wg.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/leaf/leaf_vy/leaf_api_vy.hpp"
#include "game/leaf/leaf_wo/leaf_api_wo.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include "game/leaf/leaf_we/leaf_api_we.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_wn/leaf_api_wn.hpp"
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cmath>
#include <cstring>
namespace {
// Original names unknown except where RTTI is noted. Every used member is checked.
struct Diagnostics_WV { void* VTable; std::uint64_t Unknown; void* Primary; void* Secondary; };
static_assert(offsetof(Diagnostics_WV,Primary)==0x10);
static_assert(offsetof(Diagnostics_WV,Secondary)==0x18);
struct Player_Input_WV { std::uint8_t Pad[0x58]; std::int32_t Player; };
static_assert(offsetof(Player_Input_WV,Player)==0x58);
struct Position_WV { std::uint8_t Pad[0x78]; float XYZ[3]; };
static_assert(offsetof(Position_WV,XYZ)==0x78);
struct Area_WV { void** VTable; std::uint8_t Pad[0xa0]; Position_WV* Source; std::uint8_t PadB0[0x40]; void* Area; };
static_assert(offsetof(Area_WV,Source)==0xa8);
static_assert(offsetof(Area_WV,Area)==0xf0);
struct Graphics_WV { std::uint8_t Pad[0x8c]; std::uint8_t Enabled; };
static_assert(offsetof(Graphics_WV,Enabled)==0x8c);
struct Shadow_Entry_WV { std::uint8_t Pad[0x18]; void* First; void* Second; };
static_assert(offsetof(Shadow_Entry_WV,First)==0x18);
static_assert(offsetof(Shadow_Entry_WV,Second)==0x20);
struct Shadow_Manager_WV { std::uint8_t Pad[0x38]; void* Graphics; std::uint64_t Unknown; Shadow_Entry_WV** Entries; std::int32_t Count; };
static_assert(offsetof(Shadow_Manager_WV,Graphics)==0x38);
static_assert(offsetof(Shadow_Manager_WV,Entries)==0x48);
static_assert(offsetof(Shadow_Manager_WV,Count)==0x50);
// LuaMemberFunctionWrapper<FindTargetClass>, constructor stores +28/+30/+38.
struct Lua_Member_WV { std::uint8_t Base[0x28]; void* Method; void* Owner; std::uint8_t Flag; std::uint8_t Tail[7]; };
static_assert(offsetof(Lua_Member_WV,Method)==0x28);
static_assert(offsetof(Lua_Member_WV,Owner)==0x30);
static_assert(offsetof(Lua_Member_WV,Flag)==0x38);
static_assert(sizeof(Lua_Member_WV)==0x40);
// AILearningSystemClass: hash maps (40 bytes) and reference vectors (18 bytes).
struct Learning_WV { std::uint8_t Base[0x38]; void* ListenerVTable; std::uint64_t ListenerLinks;
 std::uint8_t Map48[0x40],Map88[0x40],MapC8[0x40],Map108[0x40],Map148[0x40],Map188[0x40],Map1C8[0x40],Map208[0x40];
 std::uint8_t Vector248[0x18],Vector260[0x18],Vector278[0x18],Vector290[0x18],Vector2A8[0x18]; };
static_assert(offsetof(Learning_WV,ListenerVTable)==0x38);
static_assert(offsetof(Learning_WV,Map48)==0x48);
static_assert(offsetof(Learning_WV,Map88)==0x88);
static_assert(offsetof(Learning_WV,MapC8)==0xc8);
static_assert(offsetof(Learning_WV,Map108)==0x108);
static_assert(offsetof(Learning_WV,Map148)==0x148);
static_assert(offsetof(Learning_WV,Map188)==0x188);
static_assert(offsetof(Learning_WV,Map1C8)==0x1c8);
static_assert(offsetof(Learning_WV,Map208)==0x208);
static_assert(offsetof(Learning_WV,Vector248)==0x248);
static_assert(offsetof(Learning_WV,Vector260)==0x260);
static_assert(offsetof(Learning_WV,Vector278)==0x278);
static_assert(offsetof(Learning_WV,Vector290)==0x290);
static_assert(offsetof(Learning_WV,Vector2A8)==0x2a8);
struct Hint_Player_WV { std::uint8_t Pad[0x68]; game_stl::String* Name; };
static_assert(offsetof(Hint_Player_WV,Name)==0x68);
}
namespace leaf {
void Update_Global_Selected_Object_WV(void* input) { Update_Selected_Object_WM(engine::ui::Command_Bar_At<void,0x140b27f60>(),input,0); }
REIMPL_REPLACE(0x140346950,leaf::Update_Global_Selected_Object_WV);
extern "C" void* Owned_Named_Method_140346950() noexcept {return reinterpret_cast<void*>(&leaf::Update_Global_Selected_Object_WV);}
std::uint32_t Evaluate_Global_Key_WV(void* self,void* request,double* output) { return Evaluate_Normalized_Tokens_WG(self,request,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43d0c>(),output); }
REIMPL_REPLACE(0x1406dbd40,leaf::Evaluate_Global_Key_WV);
std::uint8_t Evaluate_Enabled_Ratio_WV(void* self,void* input,double* output) { return Evaluate_State_Ratio_WI(self,input,output,1); }
REIMPL_REPLACE(0x1407357c0,leaf::Evaluate_Enabled_Ratio_WV);
void* Destroy_Diagnostics_WV(void* self,std::uint32_t flags) {
 auto* d=static_cast<Diagnostics_WV*>(self);engine::ai::Install_Diagnostics_Table(d);
 Remove_Diagnostics_Node_VX(statics::AI_Diagnostics_Manager(),self);
 // signature from call site 1405f65da: rcx member, edx=1; result ignored.
 if(d->Primary) {using F=void(*)(void*,std::uint32_t);(*reinterpret_cast<F**>(d->Primary))[1](d->Primary,1);d->Primary=nullptr;}
 // signature from call site 1405f65f1: only rcx is defined after previous call.
 if(d->Secondary) {using F=void(*)(void*);(*reinterpret_cast<F**>(d->Secondary))[1](d->Secondary);}
 if(flags&1) game_stl::Game_Delete(self,0x28);return self;
}
REIMPL_REPLACE(0x1405f65a0,leaf::Destroy_Diagnostics_WV);
std::uint32_t Remove_Player_Effect_WV(void* self,void* input,void* target) {
 if(!input||!target)return 0;
 void* player=::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),static_cast<Player_Input_WV*>(input)->Player);
 return Remove_Effect_From_Player_VY(self,input,player,target);
}
REIMPL_REPLACE(0x14070fb20,leaf::Remove_Player_Effect_WV);
bool Evaluate_Source_Area_WV(void* self,void* request,double* output,std::uint8_t relation) {
 auto* a=static_cast<Area_WV*>(self);
 if(a->Source) {void* manager=Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),1);if(!manager)return false;
 // signature from call site 1406d56e2: rcx manager, rdx source position, rax result.
 using Find=void*(*)(void*,float*);void* area=(*reinterpret_cast<Find**>(manager))[0x180/8](manager,a->Source->XYZ);
 if(area&&area!=a->Area) { // signature from call site 1406d56ff: rcx self, rdx area; r8 vtable is scratch.
 using Set=void(*)(void*,void*);reinterpret_cast<Set*>(a->VTable)[0x68/8](self,area);}
 if(!a->Area){*output=0.0;return true;}}
 return Evaluate_Area_Threat_WO(self,request,output,relation);
}
REIMPL_REPLACE(0x1406d5690,leaf::Evaluate_Source_Area_WV);
void Update_Shadow_Graphics_WV(void* self) {
 auto* m=static_cast<Shadow_Manager_WV*>(self);if(m->Graphics) {
 // signature from call sites 14028a4ec/14028a4fd: rcx receiver; full rax result.
 using F=Graphics_WV*(*)(void*);auto* g=m->Graphics;
 if((*reinterpret_cast<F**>(g))[0x1e8/8](g))Set_Graphics_Override_WE((*reinterpret_cast<F**>(g))[0x1e8/8](g)->Enabled);}
 for(std::int32_t i=0;i<m->Count;++i){auto* e=m->Entries[i];if(e&&e->First){Update_Shadow_Selection_WL(e->First);Update_Shadow_Selection_WL(e->Second);}}
}
REIMPL_REPLACE(0x14028a4d0,leaf::Update_Shadow_Graphics_WV);
void* Construct_Find_Target_WV(void* self) {return engine::lua::Construct_Find_Command(self,engine::lua::Find_Command::Target);}
REIMPL_REPLACE(0x140697370,leaf::Construct_Find_Target_WV);
void* Destroy_Learning_System_WV(void* self,std::uint32_t flags) {return engine::ai::Delete_Learning_System(self,flags);}
REIMPL_REPLACE(0x1405864c0,leaf::Destroy_Learning_System_WV);
void Load_Player_Hints_WV(void* input) {
 auto* v=static_cast<game_stl::Vector<game_stl::String>*>(input);
 auto count=[](){return static_cast<std::int32_t>((*::players::Primary_Field<std::intptr_t, 0x8>()-*::players::Primary_Field<std::intptr_t>())>>3);};
 Resize_Strings_UA(static_cast<void*>(engine::ai::Player_Hint_Names_Vector()),static_cast<std::uint64_t>(static_cast<std::int64_t>(count())));
 leaf::Resize_Player_Hint_Maps_JH(static_cast<void*>(engine::ai::Player_Hint_Maps_Vector()),static_cast<std::uint64_t>(static_cast<std::int64_t>(count())));
 for(std::int32_t i=0;i<count();++i){auto* p=static_cast<Hint_Player_WV*>(::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),i));if(!p)continue;
 for(std::uint32_t j=0;static_cast<std::uint64_t>(j+1)<static_cast<std::uint64_t>(v->Last-v->First);j+=2){
 if(foundation::Compare_Case_Insensitive(v->First[j].c_str(),p->Name->c_str())==0){Load_Galactic_Hints_WN(v->First+j+1,p);break;}}}
}
REIMPL_REPLACE(0x1404e3670,leaf::Load_Player_Hints_WV);
}

#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_wh/leaf_api_wh.hpp"
#include "game/leaf/leaf_nv/leaf_api_nv.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_qm/leaf_api_qm.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_wj/leaf_api_wj.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_tq/leaf_api_tq.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_qr/leaf_api_qr.hpp"
#include "game/leaf/leaf_pj/leaf_api_pj.hpp"
namespace {
struct Bounds_WV {float Center[3],Extent[3];};
static_assert(offsetof(Bounds_WV,Extent)==0xc);
struct Spatial_WV { Bounds_WV Bounds; game_stl::Vector<void*> Entries; Spatial_WV* Children[2]; Spatial_WV* Parent; std::int16_t Embedded; std::uint8_t Pad[6]; };
static_assert(offsetof(Spatial_WV,Entries)==0x18);
static_assert(offsetof(Spatial_WV,Children)==0x30);
static_assert(offsetof(Spatial_WV,Parent)==0x40);
static_assert(offsetof(Spatial_WV,Embedded)==0x48);
static_assert(sizeof(Spatial_WV)==0x50);
struct Box_Entry_WV {std::uint8_t Pad[0x2c];Bounds_WV Bounds;};
static_assert(offsetof(Box_Entry_WV,Bounds)==0x2c);
struct Dynamic_Pointers_WV {void* VTable;void** Data;std::int32_t Count,Capacity;};
static_assert(offsetof(Dynamic_Pointers_WV,Data)==8);
static_assert(offsetof(Dynamic_Pointers_WV,Count)==0x10);
static_assert(offsetof(Dynamic_Pointers_WV,Capacity)==0x14);
struct Collision_WV {std::uint8_t Pad[0x38];std::uint32_t Player;std::uint8_t Pad3C[0x3c];std::uint32_t State,Source,Target;float Speed,TargetSpeed;std::uint8_t Pad8C[0x31];std::uint8_t Blocked;};
static_assert(offsetof(Collision_WV,Player)==0x38);
static_assert(offsetof(Collision_WV,State)==0x78);
static_assert(offsetof(Collision_WV,Source)==0x7c);
static_assert(offsetof(Collision_WV,Target)==0x80);
static_assert(offsetof(Collision_WV,Speed)==0x84);
static_assert(offsetof(Collision_WV,TargetSpeed)==0x88);
static_assert(offsetof(Collision_WV,Blocked)==0xbd);
struct Game_WV {std::uint8_t Pad[0x18];void* Objects;};
static_assert(offsetof(Game_WV,Objects)==0x18);
struct Typed_Object_WV { std::uint8_t Pad[0x298];void* Type;};
static_assert(offsetof(Typed_Object_WV,Type)==0x298);
// Correct stack text starts rbp-1: relative to rbp-41 is +40, with four bytes between.
struct Label_Notice_WV {std::int32_t Kind;std::uint32_t Pad;game_stl::String Name;std::uint8_t Flag;std::uint8_t Gap[3];std::uint32_t Values[4];std::uint32_t Gap3C;game_stl::WString Text;std::uint64_t Tail[2];};
static_assert(offsetof(Label_Notice_WV,Values)==0x2c);
static_assert(offsetof(Label_Notice_WV,Text)==0x40);
static_assert(sizeof(Label_Notice_WV)==0x70);
struct Label_WV {std::uint8_t Pad[0x10];game_stl::String Name;std::uint8_t Pad30[0x50];void** Callbacks;std::uint8_t Pad88[0x10];game_stl::WString Text;std::uint8_t First[16],Second[16];std::uint32_t Value;std::uint32_t PadDC;void* Control;std::uint8_t Dirty;};
static_assert(offsetof(Label_WV,Name)==0x10);
static_assert(offsetof(Label_WV,Callbacks)==0x80);
static_assert(offsetof(Label_WV,Text)==0x98);
static_assert(offsetof(Label_WV,First)==0xb8);
static_assert(offsetof(Label_WV,Second)==0xc8);
static_assert(offsetof(Label_WV,Value)==0xd8);
static_assert(offsetof(Label_WV,Control)==0xe0);
static_assert(offsetof(Label_WV,Dirty)==0xe8);
struct Area_Query_WV {std::uint8_t Pad[0x98];float Rect[4];Position_WV* Source;std::uint8_t Grid[0x40];void* Area;};
static_assert(offsetof(Area_Query_WV,Rect)==0x98);
static_assert(offsetof(Area_Query_WV,Source)==0xa8);
static_assert(offsetof(Area_Query_WV,Grid)==0xb0);
static_assert(offsetof(Area_Query_WV,Area)==0xf0);
struct Request_Player_WV {std::uint8_t Pad[0x50];void* Player;};
static_assert(offsetof(Request_Player_WV,Player)==0x50);
struct Query_Request_WV {std::uint8_t Pad[0x58];Request_Player_WV* Context;};
static_assert(offsetof(Query_Request_WV,Context)==0x58);
}
namespace leaf {
// Adaptive Simpson integration; constants 6/2/4 and tolerance 1e-6 checked in image.
float Integrate_Spline_Speed_WV(void* self,float start,float end,std::int32_t limit) {
 auto speed=[&](float t){return engine::graphics::Cubic_Spline_Speed(*static_cast<engine::graphics::Cubic_Spline*>(self),engine::graphics::Current_Cubic_Spline_Segment(),t);};
 float h=(end-start)/6.0f;float endpoints=speed(start);endpoints=endpoints+speed(end);
 float half=(end-start)/2.0f;float odd=speed(half+start),even=0.0f;
 float value=((even*2.0f+endpoints)+odd*4.0f)*h;float previous=value*2.0f;std::int32_t n=1;
 if(n>=limit)return value;
 for(;;){if(!(static_cast<double>(value)>1e-6))return value;
 float relative=(value-previous)/value;if(relative<0.0f)relative=-(value-previous)/value;else relative=(value-previous)/value;
 if(!(static_cast<double>(relative)>1e-6))return value;
 n=static_cast<std::int32_t>(static_cast<std::uint32_t>(n)*2);even=even+odd;half=half/2.0f;h=h/2.0f;previous=value;odd=0.0f;
 float step=half/(static_cast<float>(n)*2.0f);const auto twice=static_cast<std::int32_t>(static_cast<std::uint32_t>(n)*2);
 for(std::int32_t j=1;j<twice;j+=2)odd=odd+speed(static_cast<float>(j)*step+start);
 value=((even*2.0f+endpoints)+odd*4.0f)*h;if(n>=limit)return value;}
}
REIMPL_REPLACE(0x140230e60,leaf::Integrate_Spline_Speed_WV);
std::int32_t Split_Spatial_Tree_WV(void* self,void* bounds,std::int32_t depth) {return engine::graphics::Split_Cull_Tree(self,bounds,depth);}
void Sort_Object_Set_WV(void*,void* input) {
 auto* v=static_cast<Dynamic_Pointers_WV*>(input);game_stl::Vector<void*> copy{};float center[3]{};
 if(v->Count){if(static_cast<std::uint64_t>(static_cast<std::int64_t>(v->Count))>0x1fffffffffffffff)leaf::Throw_Bad_Array_New_Length_Entry();Reserve_Copy_Qword_Memcpy_LL_Entry(&copy,static_cast<std::uint64_t>(static_cast<std::int64_t>(v->Count)));}
 bool valid=true;for(std::int32_t i=0;i<v->Count;++i){void* object=v->Data[i];if(!object){valid=false;break;}auto* p=static_cast<Position_WV*>(object);for(int j=0;j<3;++j)center[j]=center[j]+p->XYZ[j];
 if(copy.Last!=copy.End)*copy.Last++=object;else {auto value=reinterpret_cast<std::uint64_t>(object);Insert_Qword_Vector_TB(&copy,copy.Last,&value);}}
 if(valid&&copy.First!=copy.Last){float factor=1.0f/static_cast<float>(v->Count);for(float& f:center)f=f*factor;Sort_Objects_By_Distance_VV(copy.First,copy.Last,copy.Last-copy.First,center);v->Count=0;
 std::int32_t count=0;for(auto* i=copy.First;i!=copy.Last;++i){std::int32_t capacity=static_cast<std::int32_t>(static_cast<std::uint32_t>(v->Capacity)*2)>>1;
 if(count>=capacity){std::int32_t extra=capacity/10;if(extra<10)extra=10;Resize_Pointer_Vector_BV(v,static_cast<std::uint32_t>(capacity+extra),0,1);}
 v->Data[v->Count]=*i;++v->Count;count=v->Count;}}
 if(copy.First)game_stl::Free_Storage(&copy);
}
REIMPL_REPLACE(0x1402b5130,leaf::Sort_Object_Set_WV);
bool Update_Moving_Collision_WV(void* self) {
 auto* c=static_cast<Collision_WV*>(self);reimpl::original<void(*)(void*)>(0x14067f080)(self);
 if(Check_Object_Pair_WH(self,0,0,0))return true;if(c->Source==0x3fffff||c->Target==0x3fffff){c->State=0;return true;}
 auto lookup=[](std::uint32_t id){return ::collision::Find_Object_By_Id((*engine::modes::Manager_Field<Game_WV*,0x38>())->Objects,id);};
 void* source=lookup(c->Source);void* target=lookup(c->Target);if(!source||!target){c->State=0;return true;}
 reimpl::original<void(*)(void*)>(0x14067f080)(self);bool matched=reimpl::original<bool(*)(void*,void*)>(0x1405c8900)(source,target);
 c->Speed=matched?collision::Collision_Type_Speed(static_cast<Typed_Object_WV*>(source)->Type,source):Movement_Alignment_Speed_QM(self,source,target);
 c->TargetSpeed=Path_Adjusted_Speed_OW(self,target);
 // signature from call site 1406825fb: rcx target, edx=1; full rax result.
 using Query=void*(*)(void*,std::uint32_t);void* behavior=(*reinterpret_cast<Query**>(target))[2](target,1);
 if(!behavior){c->State=9;return true;}if(MovingVsMovingCollisionClass_Try_Clear_NV(self))return true;
 std::uint32_t plane[4]{};if(Copy_Unused_Ticket_Record_KT(self,target,plane)) {
 // signature from call site 140682647: rcx behavior, edx player; al predicate.
 using Check=bool(*)(void*,std::uint32_t);if(!(*reinterpret_cast<Check**>(behavior))[0x1c0/8](behavior,c->Player)){c->State=8;return true;}}
 float f[4];std::memcpy(f,plane,sizeof f);if(f[2]==0.0f&&f[3]==0.0f)return true;
 auto* pos=static_cast<Position_WV*>(source);float dot=f[3]*(pos->XYZ[1]-f[1])+(pos->XYZ[0]-f[0])*f[2];
 // comisd constant (-0.001) > dot returns early; unordered proceeds.
 if(-0.001>static_cast<double>(dot)||matched)return true;c->Speed=0.0f;c->Blocked=1;return true;
}
REIMPL_REPLACE(0x140682510,leaf::Update_Moving_Collision_WV);
void Set_Label_Value_WV(void* self,std::uint32_t value,void* text,const void* first,const void* second) {
 auto* l=static_cast<Label_WV*>(self);auto* wide=static_cast<game_stl::WString*>(text);
 // signature from call site 1401e9186: rcx control, edx=0, entry r8 text/r9 first.
 using Clear=void(*)(void*,std::uint32_t,void*,const void*);(*reinterpret_cast<Clear**>(l->Control))[10](l->Control,0,text,first);l->Dirty=0;
 auto notify=[&](std::int32_t kind,std::uint32_t previous){Label_Notice_WV e{};engine::ui::Control_Message_Guard owned(e.Name,e.Text);e.Kind=kind;
 leaf::Assign_String_TA(&e.Name,l->Name.c_str(),l->Name.Size);
 if(kind==7){e.Values[0]=value;e.Values[1]=previous;leaf::Assign_Wide_Text_TC(&e.Text,wide->c_str(),wide->Size);}
 // signature from call sites 1401e9200/1401e93cf: rcx event; callback table +e8, no receiver.
 engine::ui::Notify_Control(l->Callbacks,&e);
 e.Kind=-1;e.Name.Size=0;const_cast<char*>(e.Name.c_str())[0]=0;e.Flag=0;std::memset(e.Values,0,sizeof e.Values);e.Gap3C=0;e.Tail[0]=e.Tail[1]=0;e.Text.Size=0;const_cast<wchar_t*>(e.Text.c_str())[0]=0;
 };
 notify(9,0);const auto previous=l->Value;if(&l->Text!=wide)leaf::Assign_Wide_Text_TC(&l->Text,wide->c_str(),wide->Size);
 l->Value=value;std::memcpy(l->First,first,16);std::memcpy(l->Second,second,16);Refresh_Label_Text_WH(self);notify(7,previous);
}
REIMPL_REPLACE(0x1401e9150,leaf::Set_Label_Value_WV);
bool Count_Area_Matches_WV(void* self,void* request,double* output,std::uint8_t flag) {
 auto* q=static_cast<Area_Query_WV*>(self);if(q->Source&&!q->Area){void* source=q->Source;float radius=Get_Object_Scale_WI(GameObject_Get_Effective_Type_OV(source),source);q->Rect[2]=radius*2.0f;
 source=q->Source;radius=Get_Object_Scale_WI(GameObject_Get_Effective_Type_OV(source),source);q->Rect[3]=radius*2.0f;q->Rect[0]=q->Source->XYZ[0]-q->Rect[2]/2.0f;q->Rect[1]=q->Source->XYZ[1]-q->Rect[3]/2.0f;}
 alignas(8) std::uint8_t types[0x50];Construct_Weighted_Type_List_WJ(types);
 auto* strings=&engine::ai::Area_Match_Strings();
 if(strings->Last!=strings->First){for(auto* i=strings->First;i!=strings->Last;++i)game_stl::Tidy(i);strings->Last=strings->First;}
 Gather_Script_Strings_TX(request,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c68>(),strings);
 for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(strings->Last-strings->First);++i){void* type=Find_Name_Record_String_BX(foundation::Type_Directory_Field<void,0x0>(),reinterpret_cast<const std::string*>(strings->First+i));if(type)Append_Weighted_Reference_UC(types,type,0.0);}
 auto* keys=&engine::ai::Area_Match_Keys();if(keys->Last!=keys->First)keys->Last=keys->First;
 Collect_Void_Pointers_TQ(request,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c60>(),keys);
 for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(keys->Last-keys->First);++i)Append_Weighted_Key_TX(types,keys->First[i],0.0);
 void* player=static_cast<Query_Request_WV*>(request)->Context->Player;std::uint32_t count;
 if(q->Area)count=Match_Grid_List_PJ(*engine::modes::Tactical_Perception_Grid_Field<void*>(),q->Grid,types,player,flag,q->Source);
 else count=Visit_Grid_Cells_Overlapping_Rect_GY(*engine::modes::Tactical_Perception_Grid_Field<void*>(),q->Rect,types,player,flag,q->Source);
 // Original movsxd followed by movsd stores the integer bits, with no conversion.
 auto bits=static_cast<std::int64_t>(static_cast<std::int32_t>(count));std::memcpy(output,&bits,8);Destroy_Weighted_Type_List_QR(types);return true;
}
REIMPL_REPLACE(0x14072ebc0,leaf::Count_Area_Matches_WV);
}

#include "game/foundation/identity_map.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_ti/leaf_api_ti.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_mp/leaf_api_mp.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_vt/leaf_api_vt.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
namespace {
struct Perception_Node_WV {Perception_Node_WV* Next;std::uint8_t Pad[0x28];void* Function;};
static_assert(offsetof(Perception_Node_WV,Function)==0x30);
struct Frame_WV {void** VTable;std::uint8_t Pad08[0x10];void* Objects;std::uint8_t Pad20[0x10];void* Session;};
static_assert(offsetof(Frame_WV,Objects)==0x18);
static_assert(offsetof(Frame_WV,Session)==0x30);
struct Player_Update_WV {std::uint8_t Pad[0x24];std::int32_t Player;std::uint8_t Pad28[0x20];std::int32_t Ids[127];std::int32_t Count;};
static_assert(offsetof(Player_Update_WV,Player)==0x24);
static_assert(offsetof(Player_Update_WV,Ids)==0x48);
static_assert(offsetof(Player_Update_WV,Count)==0x244);
struct Player_Flag_WV {std::uint8_t Pad[0x62];std::uint8_t Suppressed;};
static_assert(offsetof(Player_Flag_WV,Suppressed)==0x62);
struct Movement_Diagnostic_WV {void* VTable;Collision_WV* Movement;};
static_assert(offsetof(Movement_Diagnostic_WV,Movement)==8);
}
namespace leaf {
std::uint32_t Initialize_Perception_Functions_WV() {
 engine::ai::Clear_Perception_Evaluators();
 // Game import slots: PerceptionFunctionManager Get_Iterator / Get_Iterator_End.
 using Iter=Perception_Node_WV**(*)(void*,Perception_Node_WV**);
 void* manager=engine::ai::Perception_Manager_Slot();Perception_Node_WV* current;Perception_Node_WV* end;
 engine::ai::Perception_Iterator_Begin(manager,&current);
 manager=engine::ai::Perception_Manager_Slot();engine::ai::Perception_Iterator_End(manager,&end);
 bool success=true;
 while(current!=end){void* function=current->Function;if(!function)success=false;else {
 std::int32_t token=-1;using Name=void*(*)(void*);void* name=engine::ai::Get_Perception_Function_Token_String(function);
 void* database=*reinterpret_cast<void**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));
 // signature from call site 1404dd103: rcx database, rdx name, r8 token output; r9 is vtable scratch.
 using Find=bool(*)(void*,void*,std::int32_t*);
 if(!(*reinterpret_cast<Find**>(database))[4](database,name,&token))success=false;
 else {if(!engine::ai::Publish_New_Evaluator(static_cast<std::uint32_t>(token),engine::ai::New_Function_Evaluator(function)))success=false;}}
 current=current->Next;}
 if(!Initialize_Type_Evaluators_UQ())success=false;if(!Register_Perception_Scripts_TI())success=false;return success?1u:0u;
}
REIMPL_REPLACE(0x1404dd050,leaf::Initialize_Perception_Functions_WV);
void Update_Player_Objects_WV(void* self) {
 auto* s=static_cast<Player_Update_WV*>(self);auto frame=[](){return *engine::modes::Manager_Field<Frame_WV*,0x38>();};
 if(frame()){
 // signature from call site 1403acc08: rcx frame; eax state read.
 using State=std::int32_t(*)(void*);if((*reinterpret_cast<State**>(frame()))[0xe0/8](frame())==0&&*engine::modes::Manager_Field<std::int32_t,0x2c>()>0){auto* p=static_cast<Player_Flag_WV*>(::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),s->Player));if(p&&p->Suppressed)return;}}
 Drain_Player_Object_List_MP(frame()->Objects,s->Player);void* session=frame()->Session;
 for(std::int32_t i=0;i<s->Count;++i)if(!session||!collision::Session_Contains_Object_Id(session,s->Ids[i]))Lookup_And_Attach_Entry(frame()->Objects,static_cast<std::uint32_t>(s->Ids[i]),s->Player);
 if(Current_Pointer_Field_4C(::players::Primary_Field<void>())==s->Player){
 // signature from call site 1403accdc: rcx frame; full rax object pointer.
 using Get=void*(*)(void*);void* display=(*reinterpret_cast<Get**>(frame()))[0x238/8](frame());if(display)Update_Path_Displays_VT(display);}
 Clear_Owning_References_UR(engine::pathfinding::Get_Space_Pathfinder());
}
REIMPL_REPLACE(0x1403acbf0,leaf::Update_Player_Objects_WV);
void Print_Moving_Collision_WV(void* self) {
 Print_Collision_Diagnostics_VV(self);auto* s=static_cast<Movement_Diagnostic_WV*>(self);
 std::uintptr_t address=0;std::uint64_t length=0;
 // Image-relative switch table at 140683e74: cases 0,1,2,3,default,5,6,7.
 switch(s->Movement->State){case 0:address=0x1408b5170;length=11;break;case 1:address=0x1408b5180;length=18;break;case 2:address=0x1408b53c8;length=16;break;case 3:address=0x1408b53e0;length=20;break;case 5:address=0x1408b5208;length=15;break;case 6:address=0x1408b5218;length=19;break;case 7:address=0x1408b5230;length=22;break;default:break;}
 if(address){game_stl::String text;game_stl::Construct_Empty(&text);if(length>15){text.Pointer=static_cast<char*>(reimpl::call<void*>(0x140769c58,std::uint64_t{32}));text.Capacity=31;}text.Size=length;std::memcpy(const_cast<char*>(text.c_str()),reimpl::at<char>(address),length+1);Append_Console_Line_UT(statics::AI_Diagnostics_Manager(),&text);game_stl::Tidy(&text);}
 game_stl::String text;game_stl::Construct_Empty(&text);Format_String_UA(&text,"Mover: %d",s->Movement->Source);Append_Console_Line_UT(statics::AI_Diagnostics_Manager(),&text);
 // The diagnostic interprets the byte at +84 as a boolean, rather than the float used by movement.
 std::uint8_t low;std::memcpy(&low,&s->Movement->Speed,1);
 Format_String_UA(&text,"Stop immediately: %s",reimpl::at<char>(low?0x14084ec54:0x140853b28));Append_Console_Line_UT(statics::AI_Diagnostics_Manager(),&text);
 if(s->Movement->State==7){Format_String_UA(&text,"Try again in: %d",s->Movement->Target-*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>());Append_Console_Line_UT(statics::AI_Diagnostics_Manager(),&text);}game_stl::Tidy(&text);
}
REIMPL_REPLACE(0x140683940,leaf::Print_Moving_Collision_WV);
}

#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
namespace {
struct Enum_Node_WV {Enum_Node_WV* Next;Enum_Node_WV* Previous;std::uint8_t Value[0x28];};
static_assert(sizeof(Enum_Node_WV)==0x38);
struct Enum_Map_WV {std::uint32_t Flags;float Load;Enum_Node_WV* Head;std::uint64_t Count;game_stl::Vector<Enum_Node_WV*> Buckets;std::uint64_t Mask,Maximum;};
static_assert(offsetof(Enum_Map_WV,Load)==4);
static_assert(offsetof(Enum_Map_WV,Head)==8);
static_assert(offsetof(Enum_Map_WV,Count)==0x10);
static_assert(offsetof(Enum_Map_WV,Buckets)==0x18);
static_assert(offsetof(Enum_Map_WV,Mask)==0x30);
static_assert(offsetof(Enum_Map_WV,Maximum)==0x38);
static_assert(sizeof(Enum_Map_WV)==0x40);
struct Enum_Conversion_WV {void* VTable;Enum_Map_WV Values,Names;std::uint64_t Maximum;};
static_assert(offsetof(Enum_Conversion_WV,Values)==8);
static_assert(offsetof(Enum_Conversion_WV,Names)==0x48);
static_assert(offsetof(Enum_Conversion_WV,Maximum)==0x88);
static_assert(sizeof(Enum_Conversion_WV)==0x90);
void Construct_Enum_Map_WV(Enum_Map_WV& m){reinterpret_cast<std::uint8_t*>(&m.Flags)[0]=0;m.Load=0;m.Head=nullptr;m.Count=0;auto* n=static_cast<Enum_Node_WV*>(reimpl::call<void*>(0x140769c58,std::uint64_t{0x38}));n->Next=n;n->Previous=n;m.Head=n;m.Buckets={};m.Mask=7;m.Maximum=8;m.Load=1.0f;leaf::Assign_Qword_Storage_KO(&m.Buckets,16,reinterpret_cast<std::uint64_t>(m.Head));}
}
namespace leaf {
void* Create_Goal_Application_Conversion_WV(){return foundation::Create_Fixed_Enum(foundation::Fixed_Enum::Goal_Application);}
REIMPL_REPLACE(0x1405e4f20,leaf::Create_Goal_Application_Conversion_WV);
}

#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
namespace {
struct Crossing_Config_WV {std::uint8_t Pad[8];std::int32_t Mode;std::uint8_t Enabled;};
static_assert(offsetof(Crossing_Config_WV,Mode)==8);
static_assert(offsetof(Crossing_Config_WV,Enabled)==0xc);
struct Crossing_Owner_WV {std::uint8_t Pad[0x1c8];Crossing_Config_WV* Config;};
static_assert(offsetof(Crossing_Owner_WV,Config)==0x1c8);
struct Crossing_Behavior_WV {std::uint8_t Pad[0x28];Crossing_Owner_WV* Owner;};
static_assert(offsetof(Crossing_Behavior_WV,Owner)==0x28);
struct Crossing_Type_WV {std::uint8_t Pad[0x21f4];float Radius;};
static_assert(offsetof(Crossing_Type_WV,Radius)==0x21f4);
struct Crossing_Object_WV {void** VTable;std::uint8_t Pad08[0x10];std::uint8_t Link[0x20];std::uint8_t Pad38[0xd];std::uint8_t Disabled;std::uint8_t Pad46[0x32];float XYZ[3];std::uint8_t Pad84[0x214];Crossing_Type_WV* Type;std::uint8_t Pad2A0[0xcb];std::uint8_t Inactive;};
static_assert(offsetof(Crossing_Object_WV,Link)==0x18);
static_assert(offsetof(Crossing_Object_WV,Disabled)==0x45);
static_assert(offsetof(Crossing_Object_WV,XYZ)==0x78);
static_assert(offsetof(Crossing_Object_WV,Type)==0x298);
static_assert(offsetof(Crossing_Object_WV,Inactive)==0x36b);
struct Crossing_Node_WV {Crossing_Node_WV* Next;Crossing_Node_WV* Previous;std::uint64_t Unknown;void* EmbeddedObject;};
static_assert(offsetof(Crossing_Node_WV,Previous)==8);
static_assert(offsetof(Crossing_Node_WV,EmbeddedObject)==0x18);
struct Crossing_List_WV {std::uint8_t Pad[0x2f0];Crossing_Node_WV Head;};
static_assert(offsetof(Crossing_List_WV,Head)==0x2f0);
struct Crossing_Filter_WV {std::uint8_t Pad[0x18];Crossing_List_WV* List;};
static_assert(offsetof(Crossing_Filter_WV,List)==0x18);
}
namespace leaf {
bool Crosses_Object_Radius_WV(void* self,void* source,void* target,const float* start,const float* end,void* player,std::uint8_t relation,float margin){
 bool active=false;if(source&&target){game_stl::Vector<void*> entries{};engine::lua::With_Cleanup(&entries,+[](void* p) noexcept{game_stl::Free_Storage(static_cast<game_stl::Vector<void*>*>(p));},[&]{Collect_Firing_Entries_WO(source,&entries,target);const auto count=static_cast<std::int32_t>(entries.Last-entries.First);for(std::int32_t i=0;i<count;++i){auto* p=static_cast<Crossing_Object_WV*>(entries.First[i]);if(p&&!p->Disabled){active=true;break;}}});}
 auto* head=&static_cast<Crossing_Filter_WV*>(self)->List->Head;
 for(auto* n=head->Previous;n!=head;n=n->Previous){auto* object=n->EmbeddedObject?reinterpret_cast<Crossing_Object_WV*>(static_cast<std::uint8_t*>(n->EmbeddedObject)-offsetof(Crossing_Object_WV,Link)):nullptr;if(!object||object->Inactive==0xff)continue;
 // signature from call site 1403b5c70: rcx object, edx=0x39; full rax behavior pointer.
 using Query=Crossing_Behavior_WV*(*)(void*,std::uint32_t);auto* behavior=reinterpret_cast<Query*>(object->VTable)[2](object,0x39);if(!behavior||!behavior->Owner||!behavior->Owner->Config)continue;auto* config=behavior->Owner->Config;if(config->Mode!=1||(!config->Enabled&&active))continue;
 float radius=object->Type->Radius-margin;if(0.0f>=radius)continue;if(player&&static_cast<std::uint8_t>(Child_Id_Lookup_Then_Flag_Clear(object,player,0))!=relation)continue;
 float x=start[0]-object->XYZ[0],y=start[1]-object->XYZ[1],z=start[2]-object->XYZ[2];float radius2=radius*radius;float first=(y*y+x*x)+z*z-radius2;
 x=end[0]-object->XYZ[0];y=end[1]-object->XYZ[1];z=end[2]-object->XYZ[2];float second=(y*y+x*x)+z*z-radius2;
 if((first<0.0f)!=(second<0.0f))return true;}
 return false;
}
REIMPL_REPLACE(0x1403b5ad0,leaf::Crosses_Object_Radius_WV);
}

#include "game/io/file_class.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_fz/leaf_api_fz.hpp"
#include "game/leaf/leaf_vq/leaf_api_vq.hpp"
#include "game/leaf/leaf_to/leaf_api_to.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
namespace {
struct Xml_Cursor_WV {void* Current;void* Tree;game_stl::String Text;void* Buffer;std::uint8_t Tail[0x20];};
static_assert(offsetof(Xml_Cursor_WV,Tree)==8);
static_assert(offsetof(Xml_Cursor_WV,Text)==0x10);
static_assert(offsetof(Xml_Cursor_WV,Buffer)==0x30);
static_assert(sizeof(Xml_Cursor_WV)==0x58);
void Initialize_Cursor_WV(Xml_Cursor_WV* c){c->Current=nullptr;c->Tree=nullptr;game_stl::Construct_Empty(&c->Text);c->Buffer=nullptr;}
void Tidy_Cursor_WV(Xml_Cursor_WV* c){if(c->Tree)leaf::Delete_XML_Node_VN(c->Tree,1);if(c->Buffer)reimpl::call<void>(0x140769c94,c->Buffer,std::uint64_t{0});game_stl::Tidy(&c->Text);}
void Assign_String_WV(game_stl::String* s,const char* text,std::uint64_t length){leaf::Assign_String_TA(s,text,length);}
struct Lightning_WV {game_stl::String Filename;std::uint64_t Timestamp;std::uint8_t Loaded;std::uint8_t Pad[7];game_stl::String Name;};
static_assert(offsetof(Lightning_WV,Timestamp)==0x20);
static_assert(offsetof(Lightning_WV,Loaded)==0x28);
static_assert(offsetof(Lightning_WV,Name)==0x30);
struct Difficulty_WV {void* VTable;Enum_Map_WV Entries;game_stl::String Filename;std::uint64_t Timestamp;};
static_assert(offsetof(Difficulty_WV,Entries)==8);
static_assert(offsetof(Difficulty_WV,Filename)==0x48);
static_assert(offsetof(Difficulty_WV,Timestamp)==0x68);
struct Difficulty_Record_WV {game_stl::String Name;float Adjustments[14];};
static_assert(offsetof(Difficulty_Record_WV,Adjustments)==0x20);
static_assert(sizeof(Difficulty_Record_WV)==0x58);
struct String_Pointer_Node_WV {void* Next;void* Previous;game_stl::String Key;Difficulty_Record_WV* Value;};
static_assert(offsetof(String_Pointer_Node_WV,Value)==0x30);
struct Find_Result_WV {void* Unknown;String_Pointer_Node_WV* Node;};
static_assert(offsetof(Find_Result_WV,Node)==8);
struct String_Pointer_Pair_WV {game_stl::String Key;void* Value;};
static_assert(offsetof(String_Pointer_Pair_WV,Value)==0x20);
String_Pointer_Node_WV* Find_Difficulty_WV(Enum_Map_WV* map,void* key){auto hash=Name_Hash_Schrage(reinterpret_cast<std::uint64_t>(map),reinterpret_cast<const std::string*>(key));Find_Result_WV result;leaf::Find_String_Hash_Position_KO(map,&result,key,hash);return result.Node?result.Node:reinterpret_cast<String_Pointer_Node_WV*>(map->Head);}
}
namespace leaf {
bool Load_Lightning_Types_WV(void* self,const void* filename,std::uint8_t reload){return engine::graphics::Load_Lightning_Templates(*static_cast<engine::graphics::Lightning_Manager*>(self),*static_cast<const game_stl::String*>(filename),reload);}
REIMPL_REPLACE(0x140482490,leaf::Load_Lightning_Types_WV);
bool Load_Difficulty_Adjustments_WV(void* self,const void* filename,std::uint8_t reload){
 auto* s=static_cast<engine::ai::Difficulty_Manager*>(self);auto* name=static_cast<const game_stl::String*>(filename);if(!name->Size)return false;
 Debug_Printf("Creating difficulty adjustment objects from XML database file %s...\n",name->c_str());
 if(&s->Filename!=name)Assign_String_WV(&s->Filename,name->c_str(),name->Size);
 FileClass file(*reinterpret_cast<const std::string*>(&s->Filename));if(!file.FileClass::Open(0,false))return false;
 auto timestamp=file.FileClass::Get_Date_Time();file.FileClass::Close();if(reload&&timestamp<=s->Timestamp)return true;
 s->Timestamp=timestamp; // Recovered publication precedes parsing,including failure.
 Debug_Printf("Creating difficulty adjustment objects from database file %s\n",s->Filename.c_str());
 engine_xml::Document cursor;struct DocumentGuard{engine_xml::Document& Value;~DocumentGuard(){engine_xml::Clear(Value);}}document{cursor};
 if(static_cast<std::int32_t>(Parse_Xml_File_WI(&cursor,&s->Filename,1))<0){Debug_Printf("Error: Can't create difficulty adjustment objects from database file %s\n",s->Filename.c_str());return false;}
 do{
  std::string attribute;engine_xml::Lookup(&cursor,"Name",&attribute);
  auto* key=reinterpret_cast<game_stl::String*>(&attribute);
  auto* record=static_cast<engine::ai::Difficulty_Record*>(Find_Uppercase_Name_UU(self,key));
  if(!record){
   std::unique_ptr<void,void(*)(void*)> pending(engine::ai::New_Difficulty_Record(key),[](void* p){engine::ai::Release_Difficulty_Record(nullptr,p);});
   // Keep unpublished ownership through both recheck and guarded map insertion.
   record=static_cast<engine::ai::Difficulty_Record*>(Find_Uppercase_Name_UU(self,key));
   if(!record&&engine::ai::Insert_Proposal_Value(self,key,pending.get()))record=static_cast<engine::ai::Difficulty_Record*>(pending.release());
   if(!record)record=static_cast<engine::ai::Difficulty_Record*>(Find_Uppercase_Name_UU(self,key));
  }
  if(static_cast<std::int32_t>(engine_xml::Enter(&cursor))>=0){
   do{
    std::string tag,value;
    if(static_cast<std::int32_t>(Xml_Cursor_Get_Name(&cursor,&tag))>=0&&static_cast<std::int32_t>(Xml_Cursor_Get_Text(&cursor,&value))>=0)
     statics::Script_Dispatch_Thunk<0x140a40a30,0x250,14>(static_cast<void*>(foundation::Property_Indexes()),reinterpret_cast<std::uint64_t>(&tag),reinterpret_cast<std::uint64_t>(&value),reinterpret_cast<std::uint64_t>(record),reinterpret_cast<std::uint64_t>(&cursor),false);
   }while(static_cast<std::int32_t>(Xml_Cursor_Next_Sibling(&cursor))>=0);
   engine_xml::Leave(&cursor);
  }
 }while(static_cast<std::int32_t>(Xml_Cursor_Next_Sibling(&cursor))>=0);
 return true;
}
REIMPL_REPLACE(0x140484e30,leaf::Load_Difficulty_Adjustments_WV);
}

#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
namespace {
struct String_Dword_Pair_WV {game_stl::String Key;std::uint32_t Value;std::uint32_t Pad;};
static_assert(offsetof(String_Dword_Pair_WV,Value)==0x20);
struct Dword_String_Pair_WV {std::uint32_t Key;std::uint32_t Pad;game_stl::String Value;};
static_assert(offsetof(Dword_String_Pair_WV,Value)==8);
struct Enum_Integer_Node_WV {Enum_Integer_Node_WV* Next;Enum_Integer_Node_WV* Previous;std::int32_t Key;std::uint32_t Pad;game_stl::String Value;};
static_assert(offsetof(Enum_Integer_Node_WV,Key)==0x10);
static_assert(offsetof(Enum_Integer_Node_WV,Value)==0x18);
}
namespace leaf {
void* Create_Weather_Conversion_WV(const void* prefix,const void* name){return foundation::Load_UInt_Enum(static_cast<const game_stl::String*>(prefix),static_cast<const game_stl::String*>(name));}
REIMPL_REPLACE(0x14046c8f0,leaf::Create_Weather_Conversion_WV);
}

#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
namespace {
struct Ability_Type_WV {std::uint8_t Pad[0xf8];game_stl::String Name;};
static_assert(offsetof(Ability_Type_WV,Name)==0xf8);
struct Ability_Object_WV {void** VTable;std::uint8_t Pad08[0x290];Ability_Type_WV* Type;std::uint8_t Pad2A0[0x10];Ability_Object_WV* Owner;std::uint8_t Pad2B8[0x7d];std::uint8_t Planet,Orbit;};
static_assert(offsetof(Ability_Object_WV,Type)==0x298);
static_assert(offsetof(Ability_Object_WV,Owner)==0x2b0);
static_assert(offsetof(Ability_Object_WV,Planet)==0x335);
static_assert(offsetof(Ability_Object_WV,Orbit)==0x336);
struct Ability_Wrapper_WV {std::uint8_t Pad[0x60];Ability_Object_WV* Object;};
static_assert(offsetof(Ability_Wrapper_WV,Object)==0x60);
struct Lua_Type_WV {void* Unknown;Lua_Type_WV* Base;};
static_assert(offsetof(Lua_Type_WV,Base)==8);
struct Lua_Argument_WV {void** VTable;std::uint64_t Unknown;game_stl::String Text;};
static_assert(offsetof(Lua_Argument_WV,Text)==0x10);
struct Lua_Arguments_WV {std::uint8_t Pad[0x10];game_stl::Vector<Lua_Argument_WV*> Values;};
static_assert(offsetof(Lua_Arguments_WV,Values)==0x10);
struct Ability_Behavior_WV {std::uint8_t Pad[0x28];void* Owner;};
static_assert(offsetof(Ability_Behavior_WV,Owner)==0x28);
Lua_Argument_WV* Cast_Lua_Argument_WV(Lua_Argument_WV* p,std::uintptr_t type){if(!p)return nullptr;
 // signature from call sites 1405706e8/14057071e: only rcx argument, full rax type-chain pointer.
 using Type=Lua_Type_WV*(*)(void*);for(auto* t=reinterpret_cast<Type*>(p->VTable)[4](p);t;t=t->Base)if(engine::lua::Type_Matches(t,type)){
 // signature from call sites 1405707bc/1405707c9: only rcx argument; ignored return.
 reinterpret_cast<void(*)(void*)>(p->VTable[0])(p);return p;}return nullptr;}
void Release_Lua_Argument_WV(Lua_Argument_WV* p){if(p){
 // signature from call sites 140570764/140570772/140570816: only rcx argument; ignored return.
 reinterpret_cast<void(*)(void*)>(p->VTable[1])(p);}}
Ability_Behavior_WV* Query_Ability_WV(Ability_Object_WV* p){
 // signature from call sites 1405708df/1405708f2/1405709c4/1405709d9: rcx object, edx=5, full rax.
 using Query=Ability_Behavior_WV*(*)(void*,std::uint32_t);return reinterpret_cast<Query*>(p->VTable)[2](p,5);}
}
namespace leaf {
std::uint64_t Activate_Galactic_Ability_WV(void* self,void* script,void* arguments){auto* wrapper=static_cast<Ability_Wrapper_WV*>(self);if(!wrapper->Object)return 0;auto* args=static_cast<Lua_Arguments_WV*>(arguments);const auto count=static_cast<std::uint64_t>(args->Values.Last-args->Values.First);if(count>1){Script_Error_VR(script,reimpl::at<char>(0x14089fc10),count);return 0;}
 void* filter=nullptr;if(count){auto* type=Cast_Lua_Argument_WV(*args->Values.First,0x140a44270);auto* text=Cast_Lua_Argument_WV(*args->Values.First,0x140a157d0);if(type)filter=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(type));else if(text){filter=Find_Name_Record_String_BX(foundation::Type_Directory_Field<void,0x0>(),reinterpret_cast<const std::string*>(&text->Text));if(!filter){Script_Error_VR(script,reimpl::at<char>(0x14089fc80),text->Text.c_str());Release_Lua_Argument_WV(text);return 0;}}else{Script_Error_VR(script,reimpl::at<char>(0x14089fcd0));return 0;}Release_Lua_Argument_WV(text);Release_Lua_Argument_WV(type);}
 auto* object=wrapper->Object;auto* planet=object->Owner;if(!planet){Script_Error_VR(script,reimpl::at<char>(0x14089fd40),object->Type->Name.c_str());return 0;}
 auto count_children=[](Ability_Behavior_WV* b){return reimpl::original<std::int32_t(*)(void*,void*)>(0x1404f3ba0)(b,b->Owner);};
 auto child=[](Ability_Behavior_WV* b,void* owner,std::int32_t i){return reimpl::original<void*(*)(void*,void*,std::int32_t)>(0x1404f3b80)(b,owner,i);};
 if(planet->Planet!=0xff){if(object->Orbit==0xff){Script_Error_VR(script,reimpl::at<char>(0x14089fd90),object->Type->Name.c_str());return 0;}Dynamic_Pointers_WV contents;engine::modes::Install_Vector_Table(&contents,engine::modes::Vector_Kind::Object_Pointers);contents.Data=nullptr;contents.Count=0;contents.Capacity=0;Append_Contained_Objects_CF(object,&contents,0);
 for(std::int32_t i=0;i<contents.Count;++i){auto* entry=static_cast<Ability_Object_WV*>(contents.Data[i]);if(!entry||(filter&&GameObject_Get_Effective_Type_OV(entry)!=filter))continue;if(Query_Ability_WV(entry)){auto* b=Query_Ability_WV(entry);for(std::int32_t j=0;j<count_children(b);++j)Check_Target_100_Key_Entry(child(b,entry,j),reinterpret_cast<std::uint64_t>(planet));}else Check_Target_100_Key_Entry(entry,reinterpret_cast<std::uint64_t>(planet));}
 engine::modes::Install_Vector_Table(&contents,engine::modes::Vector_Kind::Object_Pointers);if(contents.Data){if(static_cast<std::uint32_t>(contents.Capacity)&0x80000000){::HeapFree(::GetProcessHeap(),0,contents.Data);}else reimpl::call<void>(0x140769c94,contents.Data,std::uint64_t{0});}}
 else{if(planet->Orbit==0xff)return 0;auto* outer=planet->Owner;if(!outer){Script_Error_VR(script,reimpl::at<char>(0x14089fd40),wrapper->Object->Type->Name.c_str());return 0;}if(Query_Ability_WV(object)){auto* b=Query_Ability_WV(wrapper->Object);for(std::int32_t j=0;j<count_children(b);++j)Check_Target_100_Key_Entry(child(b,wrapper->Object,j),reinterpret_cast<std::uint64_t>(outer));}else Check_Target_100_Key_Entry(wrapper->Object,reinterpret_cast<std::uint64_t>(outer));}return 0;
}
REIMPL_REPLACE(0x140570670,leaf::Activate_Galactic_Ability_WV);
}

#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_qh/leaf_api_qh.hpp"

namespace leaf {
bool Load_Hardpoint_Database_WV(void* self,const void* filename,std::uint8_t reload){
 return engine::resources::Load_Hardpoint_Database(*static_cast<engine::resources::Hardpoint_Manager*>(self),*static_cast<const game_stl::String*>(filename),reload!=0);
}
REIMPL_REPLACE(0x1404738b0,leaf::Load_Hardpoint_Database_WV);
}

#include "game/foundation/string_vector_storage.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include <Windows.h>
namespace {
struct Replay_Row_WV {game_stl::WString Text;std::uint8_t Color[16],SelectedColor[16];std::uint32_t Value;std::uint32_t Pad;void* Owner;};
static_assert(offsetof(Replay_Row_WV,Value)==0x40);
static_assert(offsetof(Replay_Row_WV,Owner)==0x48);
static_assert(sizeof(Replay_Row_WV)==0x50);
void Construct_Heap_Text_WV(game_stl::String* text,std::uintptr_t address,std::uint64_t length){text->Pointer=static_cast<char*>(reimpl::call<void*>(0x140769c58,std::uint64_t{32}));text->Size=length;text->Capacity=31;std::memcpy(text->Pointer,reimpl::at<char>(address),length+1);}
}
namespace leaf {
void Initialize_Replay_Dialog_WV(){if(*reimpl::at<std::uint8_t>(0x140a61f82)==1)return;game_stl::String name;Construct_Heap_Text_WV(&name,0x140815610,22);*reimpl::at<std::int32_t>(0x140a11810)=static_cast<std::int32_t>(Create_Named_Dialog_UZ(engine::ui::Primary_GUI_Field<void,0>(),&name,reimpl::at<void>(0x1400c16d0),0,1,1.0f,1));game_stl::Tidy(&name);Construct_Heap_Text_WV(&name,0x1407ffb28,23);Set_Gadget_Visible_NY(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11810),reinterpret_cast<std::string*>(&name),0);game_stl::Tidy(&name);
 char pattern[272];std::strcpy(pattern,reimpl::at<char>(0x140802d28));std::strcat(pattern,reimpl::at<char>(0x140815480));WIN32_FIND_DATAA data;using First=HANDLE(*)(const char*,WIN32_FIND_DATAA*);using Next=BOOL(*)(HANDLE,WIN32_FIND_DATAA*);using Close=BOOL(*)(HANDLE);HANDLE search=(*reimpl::at<First>(reimpl::Import::KERNEL32_FindFirstFileA))(pattern,&data);std::int32_t index=0;
 while(search!=INVALID_HANDLE_VALUE){if(std::strcmp(data.cFileName,".")==0||std::strcmp(data.cFileName,"..")==0)continue; // Original skips without advancing the iterator.
 char path[272];std::strcpy(path,reimpl::at<char>(0x140802d28));std::strcat(path,data.cFileName);game_stl::String input;game_stl::Construct_Empty(&input);Assign_String_WV(&input,path,std::strlen(path));auto* title=static_cast<game_stl::String*>(Get_Configuration_Result_VS(events::Scheduled_Field<void,0x0>(),&input));game_stl::Tidy(&input);
 game_stl::Vector<Replay_Row_WV> rows{};Replay_Row_WV row;engine::ui::Construct_Listbox_Column(&row);char formatted[272];Format_Narrow_Unbounded_Flagged_IY(formatted,"%d : %s",index,title->c_str());game_stl::Construct_Empty(&input);Assign_String_WV(&input,formatted,std::strlen(formatted));game_stl::WString wide;auto* result=static_cast<game_stl::WString*>(Construct_Wide_From_UTF8_BP(&wide,reinterpret_cast<std::string*>(&input)));if(&row.Text!=result){game_stl::Tidy(&row.Text);row.Text=*result;result->Size=0;result->Capacity=7;result->Buffer[0]=0;}game_stl::Tidy(&wide);game_stl::Tidy(&input);row.Value=0;Insert_Record80_SU(&rows,rows.Last,&row);
 Construct_Heap_Text_WV(&name,0x140815540,19);engine::ui::Add_Named_Listbox_Row(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11810),&name,&rows,index,0,0,1,nullptr);++index;game_stl::Tidy(&name);
 game_stl::Construct_Empty(&input);Assign_String_WV(&input,path,std::strlen(path));auto* files=reimpl::at<DynamicVectorClass<std::string>>(0x140a11818);const auto capacity=static_cast<std::int32_t>(static_cast<std::uint32_t>(files->VectorMax)*2)>>1;if(files->ActiveCount>=capacity){auto extra=capacity/10;if(extra<10)extra=10;foundation::set_string_vector_capacity(files,static_cast<std::uint32_t>(capacity+extra),0,1);}auto* destination=reinterpret_cast<game_stl::String*>(files->Vector)+files->ActiveCount++;if(destination!=&input)Assign_String_WV(destination,input.c_str(),input.Size);game_stl::Tidy(&input);
 if(!(*reimpl::at<Next>(reimpl::Import::KERNEL32_FindNextFileA))(search,&data)){(*reimpl::at<Close>(reimpl::Import::KERNEL32_FindClose))(search);search=INVALID_HANDLE_VALUE;}
 engine::ui::Destroy_Listbox_Column(&row);if(rows.First){for(auto* r=rows.First;r!=rows.Last;++r)engine::ui::Destroy_Listbox_Column(r);game_stl::Free_Storage(&rows);}}
 Construct_Heap_Text_WV(&name,0x140815540,19);engine::ui::Refresh_Named_Listbox(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11810),&name);game_stl::Tidy(&name);*reimpl::at<std::int32_t>(0x140a11814)=-1;*reimpl::at<std::uint8_t>(0x140a61f82)=1;
}
REIMPL_REPLACE(0x1400c0e60,leaf::Initialize_Replay_Dialog_WV);
}

#include "game/leaf/leaf_kk/leaf_api_kk.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
namespace {
struct Perception_Edge_WV {std::uint32_t Index;std::uint8_t Pad[12];};
static_assert(sizeof(Perception_Edge_WV)==16);
struct Perception_Graph_Node_WV {void* Object;game_stl::Vector<Perception_Edge_WV> Edges;};
static_assert(offsetof(Perception_Graph_Node_WV,Edges)==8);
struct Perception_Visit_WV {void* Object;std::uint64_t Unknown;std::uint32_t Index;std::uint32_t Pad;};
static_assert(offsetof(Perception_Visit_WV,Index)==0x10);
static_assert(sizeof(Perception_Visit_WV)==24);
struct Perception_Search_WV {std::uint8_t Pad[0x40];game_stl::Vector<Perception_Graph_Node_WV*> Nodes;std::uint8_t Pad58[0x40];game_stl::Vector<Perception_Visit_WV> Visits;std::uint32_t Used;std::uint8_t PadB4[0x1c];std::uint32_t* Visited;std::uint8_t PadD8[0x18];std::uint32_t* Generations;std::uint8_t PadF8[0x10];void* Criterion;std::uint8_t Pad110[0x18];std::uint32_t Generation;};
static_assert(offsetof(Perception_Search_WV,Nodes)==0x40);
static_assert(offsetof(Perception_Search_WV,Visits)==0x98);
static_assert(offsetof(Perception_Search_WV,Used)==0xb0);
static_assert(offsetof(Perception_Search_WV,Visited)==0xd0);
static_assert(offsetof(Perception_Search_WV,Generations)==0xf0);
static_assert(offsetof(Perception_Search_WV,Criterion)==0x108);
static_assert(offsetof(Perception_Search_WV,Generation)==0x128);
struct Output_Bits_WV {void* VTable;std::uint8_t* Data;};
static_assert(offsetof(Output_Bits_WV,Data)==8);
void* Query_Perception_WV(void* object){
 // signature from call sites 1403f0fac/1403f1002: rcx object, edx=3; full rax behavior pointer.
 using Query=void*(*)(void*,std::uint32_t);return (*reinterpret_cast<Query**>(object))[2](object,3);}
}
namespace leaf {
std::uint32_t Collect_Perception_Reachable_WV(void* self,void* initial,std::uint32_t index,std::uint8_t require_behavior,void* output,void* bits,std::uint8_t append) {
    auto* s=static_cast<Perception_Search_WV*>(self);
    s->Visited[index>>5]|=1u<<(index&31);
    s->Generations[index]=s->Generation;
    s->Used=0;
    // Build_Object_Connection_Graph_UH reserves three records per node.
    // Each index is marked before enqueueing, so the existing visit records
    // already form a FIFO in exactly the two frontiers' breadth-first order.
    auto enqueue=[&](void* object,std::uint32_t id) {
        auto& visit=s->Visits.First[s->Used++];
        visit.Object=object;
        visit.Index=id;
    };
    enqueue(*static_cast<void**>(initial),index);
    if(!append) {
        Resize_Qwords_Zero_TY(output,0);
        Fill_Bit_Array_KK(bits,0);
    }
    std::uint32_t count=0;
    for(std::uint32_t cursor=0;cursor<s->Used;++cursor) {
        const auto id=s->Visits.First[cursor].Index;
        auto* node=id<s->Nodes.size()?s->Nodes.First[id]:nullptr;
        // Consume cached owner data before any behavior query can refresh it.
        bool matched=leaf::Flag_Clear_And_Value_Positive_Entry(Get_Cached_Owner_Value_KR(node->Object),s->Criterion);
        if(matched&&require_behavior) {
            void* object=node->Object;
            void* b=Query_Perception_WV(object);
            matched=reimpl::original<std::int32_t(*)(void*,void*)>(0x1403f8b30)(b,object)!=0;
            if(!matched)matched=reimpl::original<std::int32_t(*)(void*,void*)>(0x1403f8aa0)(b,object)!=0;
        }
        if(matched) {
            ++count;
            auto* v=static_cast<game_stl::Vector<void*>*>(output);
            if(v->Last!=v->End)*v->Last++=node->Object;
            else {
                auto value=reinterpret_cast<std::uint64_t>(node->Object);
                Insert_Qword_Vector_TB(v,v->Last,&value);
            }
            auto bit=gameobject::Planetary_Index(Query_Perception_WV(node->Object));
            static_cast<Output_Bits_WV*>(bits)->Data[static_cast<std::int64_t>(bit)>>3]|=static_cast<std::uint8_t>(1u<<(bit&7));
        }
        const auto edge_count=static_cast<std::uint32_t>(node->Edges.Last-node->Edges.First);
        for(std::uint32_t e=0;e<edge_count;++e) {
            const auto next=e<node->Edges.size()?node->Edges.First[e].Index:0xffffffffu;
            const auto mask=1u<<(next&31);
            if(s->Generations[next]==s->Generation&&(s->Visited[next>>5]&mask))continue;
            s->Visited[next>>5]|=mask;
            s->Generations[next]=s->Generation;
            auto* next_node=next<s->Nodes.size()?s->Nodes.First[next]:nullptr;
            if(Filter_Perception_Owner_WO(self,reinterpret_cast<void**>(next_node)))enqueue(next_node->Object,next);
        }
    }
    return count;
}
REIMPL_REPLACE(0x1403f0ce0,leaf::Collect_Perception_Reachable_WV);
}

#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
#include "game/leaf/leaf_jn/leaf_api_jn.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_wd/leaf_api_wd.hpp"
namespace {
struct Move_Type_WV {std::uint8_t Pad[0x384];float Linear;std::uint8_t Pad388[0x1ac];float Near;std::uint8_t Pad538[0x8a8];std::uint32_t Modifier;std::uint8_t PadDE4[0x18];float Speed;};
static_assert(offsetof(Move_Type_WV,Linear)==0x384);
static_assert(offsetof(Move_Type_WV,Near)==0x534);
static_assert(offsetof(Move_Type_WV,Modifier)==0xde0);
static_assert(offsetof(Move_Type_WV,Speed)==0xdfc);
struct Move_Data_WV {std::uint8_t Pad[8];float Target[3],Velocity[3];std::uint8_t Pad20[0x28];std::uint32_t Mode;std::uint8_t Pad4C[0x178];std::int32_t Cell[2];std::uint8_t Pad1CC[0xc];std::uint8_t Timer[8];void* TargetObject;std::uint8_t Pad1E8[8];void* Queue;};
static_assert(offsetof(Move_Data_WV,Target)==8);
static_assert(offsetof(Move_Data_WV,Velocity)==0x14);
static_assert(offsetof(Move_Data_WV,Mode)==0x48);
static_assert(offsetof(Move_Data_WV,Cell)==0x1c4);
static_assert(offsetof(Move_Data_WV,Timer)==0x1d8);
static_assert(offsetof(Move_Data_WV,TargetObject)==0x1e0);
static_assert(offsetof(Move_Data_WV,Queue)==0x1f0);
struct Move_Object_WV {void** VTable;std::uint8_t Pad08[0x10];std::uint8_t Link[0x20];std::uint8_t Listener[0x20];std::int32_t Player;std::uint8_t Pad5C[0x1c];float Position[3],Orientation[3];std::uint8_t Pad90[4];float Angle;std::uint8_t Pad98[0x10];Move_Data_WV* Data;std::uint8_t PadB0[0x40];void* Properties;std::uint8_t PadF8[0x18];void* Formation;std::uint8_t Pad118[0x180];Move_Type_WV* Type;std::uint8_t Pad2A0[0x10];Move_Object_WV* Owner;std::uint8_t Pad2B8[0x90];std::uint8_t Fleet;};
static_assert(offsetof(Move_Object_WV,Link)==0x18);
static_assert(offsetof(Move_Object_WV,Listener)==0x38);
static_assert(offsetof(Move_Object_WV,Player)==0x58);
static_assert(offsetof(Move_Object_WV,Position)==0x78);
static_assert(offsetof(Move_Object_WV,Orientation)==0x84);
static_assert(offsetof(Move_Object_WV,Angle)==0x94);
static_assert(offsetof(Move_Object_WV,Data)==0xa8);
static_assert(offsetof(Move_Object_WV,Properties)==0xf0);
static_assert(offsetof(Move_Object_WV,Formation)==0x110);
static_assert(offsetof(Move_Object_WV,Type)==0x298);
static_assert(offsetof(Move_Object_WV,Owner)==0x2b0);
static_assert(offsetof(Move_Object_WV,Fleet)==0x348);
struct Move_Controller_WV {std::uint8_t Pad[0x18];std::uint8_t Listener[0x10];Move_Object_WV* Object;};
static_assert(offsetof(Move_Controller_WV,Listener)==0x18);
static_assert(offsetof(Move_Controller_WV,Object)==0x28);
struct Formation_Destination_WV {std::uint8_t Pad[0xa4];float Position[3];std::uint8_t PadB0[0xc];std::uint8_t Set;};
static_assert(offsetof(Formation_Destination_WV,Position)==0xa4);
static_assert(offsetof(Formation_Destination_WV,Set)==0xbc);
struct Modifier_Owner_WV {std::uint8_t Pad[0x138];void* Modifiers;};
static_assert(offsetof(Modifier_Owner_WV,Modifiers)==0x138);
struct Queued_Object_Flags_WV {std::uint8_t Pad[0x3a0];std::uint8_t Flags;};
static_assert(offsetof(Queued_Object_Flags_WV,Flags)==0x3a0);
void* Query_Move_WV(Move_Object_WV* object,std::uint32_t kind){
 // signature from call site 1405cd948 and 1405cea6c/1405cec4c/1405cedc5: rcx object, edx kind; rax pointer.
 using Query=void*(*)(void*,std::uint32_t);return reinterpret_cast<Query*>(object->VTable)[2](object,kind);}
float Movement_Speed_WV(void* self){return ::leaf::Clamp_To_Half_Of_Partner_Limit(self);}
float Movement_Yaw_WV(void* type){return ::leaf::Scaled_Field_3A0_By_Mode(type);}
}
namespace leaf {
void Update_Formation_Movement_WV(void* self){auto* s=static_cast<Move_Controller_WV*>(self);auto* owner=s->Object->Owner;auto* data=s->Object->Data;void* fleet=nullptr;if(owner&&owner->Fleet!=0xff)fleet=Query_Move_WV(owner,0x16);
 auto* properties=static_cast<Modifier_Owner_WV*>(s->Object->Properties);if(properties){auto* type=static_cast<Move_Type_WV*>(GameObject_Get_Effective_Type_OV(s->Object));std::uint32_t value=type->Modifier;std::uint8_t key[0x20];void* initialized=Key_Init_From_Source(key,s->Object,~std::uint64_t{0},0);Set_Keyed_Modifier_UA(properties->Modifiers,&value,&engine::modifiers::Formation_Category_Key,initialized,engine::modifiers::Empty_Label,-1.0f);Clear_Object_Key_Record(key);}
 float angular=Scaled_Field_38C_By_Mode(s->Object->Type);float linear=s->Object->Type->Linear;float yaw=Movement_Yaw_WV(s->Object->Type);auto* leader=owner?static_cast<Move_Object_WV*>(Get_First_Node_Link(owner->Formation)):s->Object;float target[3];std::memcpy(target,data->Target,12);float speed=Movement_Speed_WV(self);
 if(fleet){auto* destination=static_cast<Formation_Destination_WV*>(s->Object->Owner->Formation);std::memcpy(destination->Position,data->Target,12);static_cast<Formation_Destination_WV*>(s->Object->Owner->Formation)->Set=0;std::memcpy(target,leader->Data->Target,12);float dx=s->Object->Position[0]-target[0],dy=s->Object->Position[1]-target[1],dz=0.0f;if(dx==0.0f&&dy==0.0f){dx=1.0f;dy=0.0f;}float length=foundation::Square_Root((dx*dx+dy*dy)+0.0f*0.0f);if(length>0.0f){float reciprocal=1.0f/length;dx=dx*reciprocal;dy=dy*reciprocal;dz=reciprocal*0.0f;}
 float x=leader->Position[0]-target[0],y=leader->Position[1]-target[1];float distance=foundation::Square_Root(x*x+y*y);float divisor=distance; // maxss(1,distance) selects distance for unordered input.
 if(distance<1.0f)divisor=1.0f;if(90.0f>divisor){speed=(length/divisor)*0.5f;if(s->Object==leader){float angle=10.0f/length;std::uint32_t bits;std::memcpy(&bits,&angle,4);float sine=angle,cosine=1.0f;if((bits&0x7f800000)>0x1d000000)sine=foundation::Sine(angle);if((bits&0x7f800000)>0x1d000000)cosine=foundation::Cosine(angle);
 float a=cosine*0.0f,b=cosine*0.0f,c=cosine*0.0f,d=sine*0.0f,e=sine*0.0f,f=sine*0.0f;
 float outx=((a-sine)*dy+(e+cosine)*dx)+dz*0.0f;
 float outy=((cosine-d)*dy+(c+sine)*dx)+dz*0.0f;
 float outz=((cosine*0.0f-sine*0.0f)*dy+(b+f)*dx)+dz;
 target[1]=target[1]+outy*60.0f;target[0]=target[0]+outx*60.0f;target[2]=target[2]+outz*60.0f;}}
 if(s->Object!=leader){auto* p=static_cast<float*>(::leaf::Find_Entry12_For_Key(fleet,leader));float offset[3];std::memcpy(offset,p,12);p=static_cast<float*>(::leaf::Find_Entry12_For_Key(fleet,s->Object));for(int i=0;i<3;++i)target[i]=(leader->Data->Velocity[i]*40.0f+leader->Position[i])+(p[i]-offset[i])*0.75f;}
 if(engine::modes::Hold_Current_Altitude_Flag())target[2]=s->Object->Position[2];if(!Avoid_Collision_WD(self,target,angular,linear,yaw))Advance_Movement_Toward_Point_UB(self,target,speed,&angular,&linear,&yaw);
 }else{float target_speed=*engine::config::Game_Constants_Field<float,0x1554>();
 // signature from call site 1405cdeb5: rcx frame; eax state.
 using State=std::int32_t(*)(void*);void* frame=*engine::modes::Manager_Field<void*,0x38>();if((*reinterpret_cast<State**>(frame))[0xe0/8](frame)==1)target_speed=speed;if(!reimpl::original<bool(*)(const float*,float)>(0x14059e5b0)(s->Object->Position,0.0f))target_speed=0.0f;Advance_Pitch_Yaw_LA(self,0.0f,&angular);float angle=::Wrap_Degrees_180(s->Object->Angle);Advance_Angle_Residual_JN(self,-angle,&yaw);Advance_Velocity_LA(self,target_speed,&linear);}
 float position[3];for(int i=0;i<3;++i)position[i]=s->Object->Position[i]+data->Velocity[i];float output[3];void* adjusted=Adjust_Camera_Terrain_Height_TD(self,output,position);Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(s->Object),static_cast<float*>(adjusted),0);
 auto* final_data=owner?owner->Data:data;if(final_data&&final_data->Queue){auto* queued=static_cast<Queued_Object_Flags_WV*>(Find_Queued_Target_CF(final_data->Queue,nullptr,-1));if(queued&&!(queued->Flags&2))tiny::Set_Dword_Field<0x48>(data,0x1e);}
}
REIMPL_REPLACE(0x1405cd8e0,leaf::Update_Formation_Movement_WV);
}

#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/statics/singletons.hpp"
namespace {
struct Move_Grid_Node_WV {Move_Grid_Node_WV* Next;Move_Grid_Node_WV* Previous;std::uint64_t Unknown;void* ObjectLink;};
static_assert(offsetof(Move_Grid_Node_WV,ObjectLink)==0x18);
struct Move_Grid_Cell_WV {std::uint64_t Unknown;Move_Grid_Node_WV Head;};
static_assert(offsetof(Move_Grid_Cell_WV,Head)==8);
void* Movement_Grid_WV(){return engine::modes::fighter_cells::Get();}
float Object_Move_Speed_WV(Move_Object_WV* object){return collision::Collision_Type_Speed(object->Type,object);}
bool Move_Timer_Expired_WV(void* timer){return leaf_h::Span_Sum_Within_Global_Limit(static_cast<const leaf_h::IntSpan*>(timer));}
}
namespace leaf {
void Update_Movement_Target_WV(void* self,void* target_object){auto* s=static_cast<Move_Controller_WV*>(self);auto* target=static_cast<Move_Object_WV*>(target_object);auto* leader=s->Object;auto* owner=s->Object->Owner;if(owner)leader=static_cast<Move_Object_WV*>(Get_First_Node_Link(owner->Formation));float angular=Scaled_Field_38C_By_Mode(s->Object->Type),linear=s->Object->Type->Linear,yaw=Movement_Yaw_WV(s->Object->Type);std::int32_t cell[2];std::memcpy(cell,target->Data->Cell,8);float position[3];std::memcpy(position,target->Position,12);
 auto advance=[&](float speed){Advance_Movement_Toward_Point_UB(self,position,speed,&angular,&linear,&yaw);};
 auto team=[&](float speed,float altitude){Advance_Team_Movement_WJ(self,speed,altitude);};
 auto write_cell=[&](){std::memcpy((owner?owner:s->Object)->Data->Cell,cell,8);};
 if(cell[0]<0&&cell[1]<0){void* grid=Movement_Grid_WV();auto* chosen=static_cast<std::int32_t*>(Select_Static_Grid_Position_TX(grid,target));std::memcpy(cell,chosen,8);if(s->Object==leader){grid=Movement_Grid_WV();Detach_Cell_Element_SG(grid,owner?owner:s->Object);write_cell();advance(Object_Move_Speed_WV(s->Object));}else team(Object_Move_Speed_WV(s->Object),target->Position[2]);return;}
 auto* object=s->Object;void* grid=Movement_Grid_WV();auto* point=engine::modes::fighter_cells::Cell_Center_Point(grid,object,cell[0],cell[1]);std::memcpy(position,point,12);float x=object->Position[0]-position[0],y=object->Position[1]-position[1];float distance=x*x+y*y;
 if(distance>(400.0f*400.0f)/2.0f){grid=Movement_Grid_WV();Detach_Cell_Element_SG(grid,owner?owner:object);grid=Movement_Grid_WV();Add_Object_To_Grid_RV(grid,owner?owner:s->Object,cell[0],cell[1]);write_cell();if(s->Object==leader)advance(Object_Move_Speed_WV(s->Object));else{float speed=Object_Move_Speed_WV(s->Object);team(speed,s->Object->Type->Speed);}return;}
 grid=Movement_Grid_WV();Detach_Cell_Element_SG(grid,owner?owner:object);write_cell();auto* attached=target->Formation?static_cast<Move_Object_WV*>(Get_First_Node_Link(target->Formation)):target;auto* attached_target=static_cast<Move_Object_WV*>(Find_Attached_Target_BQ(target,nullptr));
 if(attached&&attached->Data->Mode!=0x1b&&(!attached_target||attached_target->Fleet==0xff)&&!Is_Unit_Ability_Enabled_VU(target,0x29,1)&&!Is_Unit_Ability_Enabled_VU(target,0x22,1))Dispatch_Attack_WB(target,owner?owner:leader,0,0,0,0xffffffff,0);
 if(target->Data->Cell[0]!=-1){grid=Movement_Grid_WV();Add_Object_To_Grid_RV(grid,owner?owner:s->Object,cell[0],cell[1]);}
 auto* data=s->Object->Data;auto* previous=static_cast<Move_Object_WV*>(data->TargetObject);float out_yaw,out_pitch;
 auto facing=[&](Move_Object_WV* candidate){float radius=Get_Object_Scale_WI(s->Object->Type,s->Object);return Is_Point_Within_Facing_LA(self,candidate->Position,s->Object->Position,s->Object->Orientation,90.0f,90.0f,radius*radius,&out_yaw,&out_pitch);};
 auto steer=[&](Move_Object_WV* candidate){if(linear==0.0f||angular==0.0f)return;Advance_Pitch_Yaw_LA(self,out_yaw,&angular);Advance_Angle_Residual_JN(self,out_pitch,&yaw);if(!candidate->Data)return;float dx=candidate->Position[0]-s->Object->Position[0],dy=candidate->Position[1]-s->Object->Position[1],dz=candidate->Position[2]-s->Object->Position[2];float distance2=(dx*dx+dy*dy)+dz*dz;float radius=s->Object->Type->Near;float speed;if(radius*radius>distance2)speed=Movement_Speed_WV(self);else speed=foundation::Vector_Length3(candidate->Data->Velocity);Advance_Velocity_LA(self,speed,&linear);};
 if(previous&&!Move_Timer_Expired_WV(data->Timer)){if(facing(previous)){steer(previous);return;}std::memcpy(position,previous->Position,12);if(Avoid_Collision_WD(self,position,angular,linear,yaw))return;advance(behaviors::Locomotor_Commanded_Speed(self));return;}
 if(Move_Timer_Expired_WV(data->Timer)){grid=Movement_Grid_WV();auto* grid_cell=static_cast<Move_Grid_Cell_WV*>(engine::modes::fighter_cells::Cell_At(grid,cell));auto* head=&grid_cell->Head;
 for(auto* n=head->Previous;n!=head;n=n->Previous){auto* candidate=n->ObjectLink?reinterpret_cast<Move_Object_WV*>(static_cast<std::uint8_t*>(n->ObjectLink)-offsetof(Move_Object_WV,Link)):nullptr;void* player=::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),s->Object->Player);if(!Child_Id_Lookup_Then_Check(candidate,player,0))continue;void* fleet=Query_Move_WV(candidate,0x16);
 auto try_candidate=[&](Move_Object_WV* c){auto* other=c->Data;if(!Move_Timer_Expired_WV(other->Timer)||!facing(c))return false;void* generator=statics::Signal_Generator();Attach_Signal_If_Present_QP(generator,c?c->Listener:nullptr,s->Listener,0x28);if(other->TargetObject){void* behavior=Query_Move_WV(c,1);struct Behavior_Link_WV{std::uint8_t Pad[0x18];std::uint8_t Link[1];};static_assert(offsetof(Behavior_Link_WV,Link)==0x18);auto* old=static_cast<Move_Object_WV*>(other->TargetObject);generator=statics::Signal_Generator();Find_Dword_Key_Or_Return_Self_JZ(generator,old?old->Listener:nullptr,behavior?static_cast<Behavior_Link_WV*>(behavior)->Link:nullptr,0x28);}data->TargetObject=c;Set_Registry_Value_And_Scaled(data->Timer,10.0f);other->TargetObject=nullptr;Set_Registry_Value_And_Scaled(other->Timer,10.0f);steer(c);return true;};
 if(!fleet){if(try_candidate(candidate))return;}else{for(std::int32_t i=0;i<collision::Interface_Member_Count(fleet);++i){auto* child=static_cast<Move_Object_WV*>(collision::Interface_Member_At(fleet,i));if(try_candidate(child))return;}}}}
 if(s->Object==leader)advance(Object_Move_Speed_WV(s->Object));else{float speed=Object_Move_Speed_WV(s->Object);team(speed,s->Object->Type->Speed);}
}
REIMPL_REPLACE(0x1405ce4f0,leaf::Update_Movement_Target_WV);
}

#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
namespace {
// Object overlay fields established by 1402e7fd0; original class name unknown.
struct Overlay_Type_WV {std::uint8_t Pad[0x1b38];float Scale;};
static_assert(offsetof(Overlay_Type_WV,Scale)==0x1b38);
struct Overlay_Properties_WV {std::uint8_t Pad[0x168];game_stl::String Name;};
static_assert(offsetof(Overlay_Properties_WV,Name)==0x168);
struct Overlay_Object_WV {void** VTable;std::uint8_t Pad8[0x70];float Position[3];std::uint8_t Pad84[0x6c];Overlay_Properties_WV* Properties;std::uint8_t PadF8[0x1a0];Overlay_Type_WV* Type;void* Visual;std::uint8_t Pad2A8[8];Overlay_Object_WV* Owner;std::uint8_t Pad2B8[0x79];std::int8_t Label;std::uint8_t Pad332[0x16];std::uint8_t Fleet;std::uint8_t Pad349[0x59];std::uint8_t Flags;std::uint8_t Pad3A3[0x29];std::uint8_t Special;};
static_assert(offsetof(Overlay_Object_WV,Position)==0x78);
static_assert(offsetof(Overlay_Object_WV,Properties)==0xf0);
static_assert(offsetof(Overlay_Object_WV,Type)==0x298);
static_assert(offsetof(Overlay_Object_WV,Visual)==0x2a0);
static_assert(offsetof(Overlay_Object_WV,Owner)==0x2b0);
static_assert(offsetof(Overlay_Object_WV,Label)==0x331);
static_assert(offsetof(Overlay_Object_WV,Fleet)==0x348);
static_assert(offsetof(Overlay_Object_WV,Flags)==0x3a2);
static_assert(offsetof(Overlay_Object_WV,Special)==0x3cc);
struct Overlay_View_WV {std::uint8_t Pad[0xfc0];void* Camera;std::uint8_t PadFC8[0x40];float Width,Height;};
static_assert(offsetof(Overlay_View_WV,Camera)==0xfc0);
static_assert(offsetof(Overlay_View_WV,Width)==0x1008);
static_assert(offsetof(Overlay_View_WV,Height)==0x100c);
struct Overlay_Frame_WV {std::uint8_t Pad[0x90];void* Camera;};
static_assert(offsetof(Overlay_Frame_WV,Camera)==0x90);
struct Overlay_Widgets_WV {std::uint8_t Pad[0x10];void* Label;void* Ability;void* Status;std::uint8_t Pad28[0x10];void* Special;void* Other;void* Name;};
static_assert(offsetof(Overlay_Widgets_WV,Label)==0x10);
static_assert(offsetof(Overlay_Widgets_WV,Ability)==0x18);
static_assert(offsetof(Overlay_Widgets_WV,Status)==0x20);
static_assert(offsetof(Overlay_Widgets_WV,Special)==0x38);
static_assert(offsetof(Overlay_Widgets_WV,Other)==0x40);
static_assert(offsetof(Overlay_Widgets_WV,Name)==0x48);
struct Overlay_Bounds_WV {float Center[3],Extent[3];};
static_assert(offsetof(Overlay_Bounds_WV,Extent)==0xc);
struct Overlay_Icon_State_WV {std::uint8_t Pad[0x30];float Alpha;};
static_assert(offsetof(Overlay_Icon_State_WV,Alpha)==0x30);
// Signatures from call sites 1402e8757/87bc/890b/899a/89c1/8a0a/8bb5/8f64:
// rcx widget, rdx text pointer, r8d zero. Slots d8: rcx widget, rdx text.
void Overlay_Text_WV(void* widget,const char* text){using F=void(*)(void*,const char*,std::uint32_t);(*reinterpret_cast<F**>(widget))[0xa0/8](widget,text,0);}
void Overlay_Secondary_WV(void* widget,const char* text){using F=void(*)(void*,const char*);(*reinterpret_cast<F**>(widget))[0xd8/8](widget,text);}
}
namespace leaf {
std::uintptr_t Update_Object_Overlay_WV(void* self,float* viewport,void* object,void* widgets,bool* front){
 auto* s=static_cast<Overlay_View_WV*>(self);auto* o=static_cast<Overlay_Object_WV*>(object);auto* w=static_cast<Overlay_Widgets_WV*>(widgets);void* camera=(*engine::modes::Manager_Field<Overlay_Frame_WV*,0x38>())->Camera;
 float matrix[12];reimpl::original<void(*)(void*,float*)>(0x1402619f0)(camera,matrix);
 float forward[3]={matrix[1],matrix[5],matrix[9]};float length=foundation::Square_Root((forward[0]*forward[0]+forward[1]*forward[1])+forward[2]*forward[2]);if(length>0.0f){float reciprocal=1.0f/length;for(float& f:forward)f*=reciprocal;}
 float center[3];std::memcpy(center,o->Position,12);const float scale=o->Type->Scale;float radius=0.0f,offset=0.0f;
 if(o->Fleet!=0xff)offset=*engine::config::Game_Constants_Field<float,0x11860>();
 else if(o->Visual){void* renderable=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(o->Visual));Overlay_Bounds_WV bounds;Update_Renderable_Bounds_OW(renderable,&bounds);std::memcpy(center,bounds.Center,12);radius=foundation::Square_Root((bounds.Extent[1]*bounds.Extent[1]+bounds.Extent[0]*bounds.Extent[0])+bounds.Extent[2]*bounds.Extent[2]);offset=radius;
 // 1408007a8 = 0.01; 14080080c = -1.0. MAXSS(candidate, previous) retains previous for NaN.
 if(scale-1.0f<0.01f&&1.0f-scale<0.01f){offset=0.0f;for(unsigned mask=0;mask<8;++mask){float x=bounds.Extent[0],y=bounds.Extent[1],z=bounds.Extent[2];if(mask&1)x*=-1.0f;if(mask&2)y*=-1.0f;if(mask&4)z*=-1.0f;float candidate=(forward[0]*x+forward[1]*y)+forward[2]*z;if(candidate>offset)offset=candidate;}}}
 offset*=scale;float edge[3]={matrix[0]*radius,matrix[4]*radius,matrix[8]*radius};for(int i=0;i<3;++i)center[i]+=forward[i]*offset;
 float screen[2]{};Project_World_Point_BW(camera,center,&screen[0],&screen[1],front);screen[0]*=s->Width;screen[1]*=s->Height;
 // Original local rbp-10 has 0xb0 bytes available; ray helper writes three floats.
 float direction[44];Camera_Pixel_Ray_RY(s->Camera,_mm_cvttss_si32(_mm_set_ss(screen[0])),_mm_cvttss_si32(_mm_set_ss(screen[1])),viewport,direction);
 float positive[3];for(int i=0;i<3;++i){positive[i]=center[i]+edge[i];center[i]-=edge[i];}float other[2]{};Project_World_Point_BW(camera,center,&screen[0],&screen[1],nullptr);Project_World_Point_BW(camera,positive,&other[0],&other[1],nullptr);screen[0]*=s->Width;screen[1]*=s->Height;other[0]*=s->Width;other[1]*=s->Height;
 auto label=o->Label;if(o->Owner&&o->Owner->Fleet!=0xff)label=o->Owner->Label;
 // signature from 1402e85aa/861a: rcx widget, rdx WString/null, r8b=1, r9d=0.
 using Label=void(*)(void*,const void*,std::uint8_t,std::uint32_t);
 if(label<0)(*reinterpret_cast<Label**>(w->Label))[0x148/8](w->Label,nullptr,1,0);
 else{wchar_t text[16];Format_Wide_Counted_IY(text,16,L"%d",static_cast<int>(label));game_stl::WString wide{};wide.Capacity=7;Assign_Wide_Text_TC(&wide,text,std::wcslen(text));(*reinterpret_cast<Label**>(w->Label))[0x148/8](w->Label,&wide,1,0);game_stl::Tidy(&wide);}
 if(!Child_Id_Lookup_Then_Flag_Clear(object,Current_Pointer(::players::Primary_Field<void>()),0)){Overlay_Text_WV(w->Ability,nullptr);Overlay_Secondary_WV(w->Ability,nullptr);Overlay_Text_WV(w->Status,nullptr);}
 else{void* handle=nullptr;auto ability_status=[&](std::uint8_t secondary){auto ability=static_cast<std::int32_t>(Get_Usable_Unit_Ability_VX(self,object,&handle,secondary));std::int32_t status=0;if(ability&&GameObject_Get_Effective_Type_OV(object)&&Has_Unit_Ability_VO(object,ability)){if(!Get_Ability_Recharge_PB(self,object,ability,&status)){if(Can_Perform_Object_Action_VN(object,ability,0,1)){status=Is_Unit_Ability_Enabled_VU(object,ability,1)?2:1;Is_Ability_Available_VR(object,ability);}else status=0;}}return status;};
 bool first=ability_status(0)==2;game_stl::String name;if(first){auto* result=reinterpret_cast<game_stl::String*>(Construct_Behavior_Name_BX(engine::ability::Table_As<void>(),reinterpret_cast<std::string*>(&name),0,handle));Overlay_Text_WV(w->Ability,result->c_str());game_stl::Tidy(&name);Overlay_Secondary_WV(w->Ability,nullptr);}else Overlay_Text_WV(w->Ability,nullptr);
 if(ability_status(1)==2){auto* result=reinterpret_cast<game_stl::String*>(Construct_Behavior_Name_BX(engine::ability::Table_As<void>(),reinterpret_cast<std::string*>(&name),1,handle));if(first){Overlay_Secondary_WV(w->Ability,result->c_str());game_stl::Tidy(&name);
 // signature from 1402e88e8: rcx widget; rax state pointer.
 using State=Overlay_Icon_State_WV*(*)(void*);(*reinterpret_cast<State**>(w->Ability))[0x290/8](w->Ability)->Alpha=1.0f;
 }else{Overlay_Text_WV(w->Ability,result->c_str());game_stl::Tidy(&name);Overlay_Secondary_WV(w->Ability,nullptr);}}else Overlay_Secondary_WV(w->Ability,nullptr);
 auto current_text=[](void* widget){return ::statics::String_Field_Or_Null<0x70>(reinterpret_cast<const std::uint8_t*>(widget));};
 if(o->Flags&2){Overlay_Text_WV(w->Status,current_text(w->Status));
 // signature from 1402e898d: rcx widget, xmm1 scale; rax vtable scratch.
 using Scale=void(*)(void*,float);(*reinterpret_cast<Scale**>(w->Status))[0x40/8](w->Status,scale);
 }else Overlay_Text_WV(w->Status,nullptr);
 if(w->Special){
  Overlay_Text_WV(w->Special,o->Special?current_text(w->Special):nullptr);
  if(o->Special)Overlay_Secondary_WV(w->Special,nullptr);
 }
 if(w->Other){
  const bool show_other=reimpl::original<bool(*)(void*)>(0x14039b050)(object);
  Overlay_Text_WV(w->Other,show_other?current_text(w->Other):nullptr);
  if(show_other)Overlay_Secondary_WV(w->Other,nullptr);
 }
 }
 if(!w->Name)return reinterpret_cast<std::uintptr_t>(viewport);
 game_stl::String name;game_stl::Construct_Empty(&name);auto copy_name=[&](Overlay_Properties_WV* properties){if(!properties)return false;game_stl::String copy;leaf::Copy_String_Construct(&copy,&properties->Name);bool found=copy.Size!=0;if(found)Assign_String_WV(&name,copy.c_str(),copy.Size);game_stl::Tidy(&copy);return found;};bool found=copy_name(o->Properties);
 if(o->Fleet!=0xff&&!found){
 // signature from 1402e8b01: rcx object, edx=0x16; rax fleet behavior.
 using Query=void*(*)(void*,std::uint32_t);void* fleet=reinterpret_cast<Query*>(o->VTable)[2](object,0x16);for(std::int32_t i=0;i<collision::Interface_Member_Count(fleet);++i){auto* child=static_cast<Overlay_Object_WV*>(collision::Interface_Member_At(fleet,i));if(child&&copy_name(child->Properties)){found=true;break;}}}
 Overlay_Text_WV(w->Name,found?name.c_str():nullptr);if(found)Overlay_Secondary_WV(w->Name,nullptr);
 // signature from 1402e8bc4: rcx widget, dl hidden flag; return ignored.
 using Hidden=void(*)(void*,std::uint8_t);(*reinterpret_cast<Hidden**>(w->Name))[0x78/8](w->Name,found?0:1);game_stl::Tidy(&name);return reinterpret_cast<std::uintptr_t>(viewport);
}
REIMPL_REPLACE(0x1402e7fd0,leaf::Update_Object_Overlay_WV);
}

namespace engine::ai {
bool Planet_Callback_6dbd40(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Global_Key_WV(self,context,const_cast<double*>(output)))!=0;}
}
