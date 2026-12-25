#include "game/modes/collision_scratch.hpp"
#include "game/ui/enhancements.hpp"
#include "game/net/packet_port.hpp"
#include "game/ui/story_summary.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/collision/collision_common.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/lua/script/wrapped_object_value.hpp"
#include "game/leaf/leaf_l/keyed_lookup.hpp"
#include "game/saves/metadata_storage.hpp"
#include "game/render/model_link.hpp"
#include "game/ui/named_category_count.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/players/index_lookup.hpp"
#include "game/render/game_scene.hpp"
#include "game/players/required_players.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/audio/music_database.hpp"
#include "game/ui/radio.hpp"
#include "game/ui/checkbox.hpp"
#include "game/ui/gameplay_resources.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/config/game_constants.hpp"
#include "game/ai/targeting_priority_manager.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/foundation/bitfield_enums.hpp"
#include "game/lua/script/diagnostics.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/signals/runtime.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/profile/network_profile.hpp"
#include "game/ui/layout.hpp"
#include "game/ui/dialog_frame.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/render/teletype_text.hpp"
#include "game/input/cursor_manager.hpp"
#include "game/render/color_conversion.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/foundation/processor_power.hpp"
#include "game/localization/database.hpp"
// Leaf UZ: original names unknown; names describe the recovered behavior.
#include "game/players/registry_access.hpp"
#include "game/events/event_wire.hpp"
#include <bit>
#include <stdexcept>
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_uf/leaf_api_uf.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
namespace {
using String=game_stl::String;
using WString=game_stl::WString;
// Story event dispatcher embedded in the current game mode at +a0 (28ba6f/3c3c54).
struct Story_Mode_UZ {std::uint8_t Unknown00[0xa0];std::uint8_t Events[1];};
struct Connection_Key_UZ {std::uint8_t Unknown00[0x40];std::uint64_t Key;};
static_assert(offsetof(Story_Mode_UZ,Events)==0xa0);
static_assert(offsetof(Connection_Key_UZ,Key)==0x40);
// Connection queue: pointer array +8, count +10, pending item +30.
struct Queue_UZ { std::uint8_t Unknown00[8]; void** Items; std::int32_t Count; std::uint8_t Unknown14[0x1c]; void* Pending; };
static_assert(offsetof(Queue_UZ,Items)==8);
static_assert(offsetof(Queue_UZ,Count)==0x10);
static_assert(offsetof(Queue_UZ,Pending)==0x30);
// Texture-derived assignment: scalar copies and embedded virtual member at +120.
struct Texture_UZ {
 std::uint8_t Unknown00[0xc8]; std::uint32_t ValueC8,ValueCC; std::uint8_t FlagD0;
 std::uint8_t UnknownD1[3]; std::uint32_t ValueD4,ValueD8;
 std::uint8_t BlockDC[16],BlockEC[16],UnknownFC[4]; WString Text;
 std::uint8_t Member120[0x40]; std::uint8_t Flag160;
};
static_assert(offsetof(Texture_UZ,ValueC8)==0xc8);
static_assert(offsetof(Texture_UZ,ValueCC)==0xcc);
static_assert(offsetof(Texture_UZ,FlagD0)==0xd0);
static_assert(offsetof(Texture_UZ,ValueD4)==0xd4);
static_assert(offsetof(Texture_UZ,ValueD8)==0xd8);
static_assert(offsetof(Texture_UZ,BlockDC)==0xdc);
static_assert(offsetof(Texture_UZ,BlockEC)==0xec);
static_assert(offsetof(Texture_UZ,Text)==0x100);
static_assert(offsetof(Texture_UZ,Member120)==0x120);
static_assert(offsetof(Texture_UZ,Flag160)==0x160);
void* Diagnostics_UZ() { return engine::ai::Get_Diagnostics_Manager(); }
void Print_UZ(const String* text) { leaf::Append_Console_Line_UT(Diagnostics_UZ(),text); }
}
namespace leaf {
void Print_Collision_System_UZ() {
 String text; text.Pointer=static_cast<char*>(game_stl::Game_New(0x20));text.Size=0x10;text.Capacity=0x1f;
 // RIP target 1405057ee + 7 + 3760d3; checked text in image.
 std::memcpy(text.Pointer,"Collision System",16);text.Pointer[16]=0;
 Print_UZ(&text);game_stl::Tidy(&text);
}
REIMPL_REPLACE(0x1405057e0,leaf::Print_Collision_System_UZ);
// Entry implemented by game/net/connection_manager.cpp.

void* Assign_Texture_Extension_UZ(void* self,const void* source) {return engine::graphics::Assign_Teletype_Text(self,source);}
REIMPL_REPLACE(0x140278280,leaf::Assign_Texture_Extension_UZ);
void Play_Current_Environment_UZ() {
 auto* mode=*engine::modes::Manager_Field<std::uint8_t*,0x38>();
 Dispatch_Or_Queue_Story_Event_TY(static_cast<void*>(reinterpret_cast<Story_Mode_UZ*>(mode)->Events),0x30,nullptr,nullptr,nullptr);
 const auto state=*audio::Music_Field<std::uint32_t,0xc>();
 if(state==8||state-11<=1||*engine::modes::Manager_Field<std::uint8_t,0x1e4>()==1)return;
 mode=*engine::modes::Manager_Field<std::uint8_t*,0x38>();if(!mode)return;
 // signature from call sites 14028bab5/14028bae0: rcx=mode; only al is read.
 using Predicate=std::uint8_t(*)(void*);
 if((*reinterpret_cast<Predicate**>(mode))[31](mode)==1){Queue_Player_Playback_US(engine::modes::Manager_Field<void,0x0>(),0);return;}
 mode=*engine::modes::Manager_Field<std::uint8_t*,0x38>();
 if(mode&&(*reinterpret_cast<Predicate**>(mode))[30](mode)==1)Play_Tactical_Environment_UF(engine::modes::Manager_Field<void,0x0>(),0);
}
REIMPL_REPLACE(0x14028ba60,leaf::Play_Current_Environment_UZ);
}

namespace {
struct Named_Connection_UZ { std::uint8_t Unknown00[0x90]; String Name; };
struct Connection_Holder_UZ { std::uint8_t Unknown00[0x28]; Named_Connection_UZ* Connection; };
static_assert(offsetof(Named_Connection_UZ,Name)==0x90);
static_assert(offsetof(Connection_Holder_UZ,Connection)==0x28);
struct Mask_Node_UZ { std::uint8_t Unknown00[0x30]; std::uint64_t Mask; };
struct Mask_Map_UZ { std::uint8_t Hasher[8]; Mask_Node_UZ* Head; std::uint8_t Unknown10[0x30]; };
struct Mask_Owner_UZ { std::uint8_t Unknown00[0x48]; Mask_Map_UZ Map; };
struct Lookup_Result_UZ { void* Bucket; Mask_Node_UZ* Node; };
static_assert(offsetof(Mask_Node_UZ,Mask)==0x30);
static_assert(offsetof(Mask_Map_UZ,Head)==8);
static_assert(offsetof(Mask_Owner_UZ,Map)==0x48);
static_assert(sizeof(Lookup_Result_UZ)==0x10);
struct Template_Node_UZ { Template_Node_UZ* Next; Template_Node_UZ* Prev; String* Name; };
struct Template_List_Owner_UZ { std::uint8_t Unknown00[0x38]; Template_Node_UZ* Head; };
struct Template_Command_UZ { void* VTable; Template_List_Owner_UZ* Owner; };
static_assert(offsetof(Template_Node_UZ,Next)==0);
static_assert(offsetof(Template_Node_UZ,Name)==0x10);
static_assert(offsetof(Template_List_Owner_UZ,Head)==0x38);
static_assert(offsetof(Template_Command_UZ,Owner)==8);
String* Append_Text_UZ(String* text,const String* source){
 const auto length=source->Size;const auto* data=source->c_str();
 if(length<=text->Capacity-text->Size){const auto old=text->Size;text->Size+=length;std::memmove(text->Buffer+old,data,static_cast<std::size_t>(length));text->Buffer[text->Size]=0;return text;}
 return static_cast<String*>(leaf::Grow_String_Append_SW(text,length,0,data,length));
}
}
namespace leaf {
void Print_Connection_Target_UZ(void* self){
 auto* owner=static_cast<Connection_Holder_UZ*>(self);String text{};
 std::memcpy(text.Buffer,"Connects to: ",13);text.Buffer[13]=0;text.Size=13;text.Capacity=15;
 auto* result=Append_Text_UZ(&text,&owner->Connection->Name);String moved=*result;game_stl::Construct_Empty(result);
 Print_UZ(&moved);game_stl::Tidy(&moved);game_stl::Tidy(&text);
}
REIMPL_REPLACE(0x1406df410,leaf::Print_Connection_Target_UZ);
std::uint32_t Parse_Named_Mask_UZ(void* self,const void* input,std::uint64_t* mask){return foundation::Parse_UInt64_Mask(self,input,mask);}
REIMPL_REPLACE(0x14046e680,leaf::Parse_Named_Mask_UZ);
void Print_Active_Templates_UZ(void* self){
 String text;
 // signature from call site 1406bbad8: rcx=self, rdx=32-byte string result; rax is the result pointer.
 using Describe=String*(*)(void*,String*);
 auto* description=(*reinterpret_cast<Describe**>(self))[4](self,&text);Print_UZ(description);game_stl::Tidy(&text);
 game_stl::Construct_Empty(&text);text.Buffer[0]=' ';text.Buffer[1]=0;text.Size=1;Print_UZ(&text);game_stl::Tidy(&text);
 text.Pointer=static_cast<char*>(game_stl::Game_New(0x20));text.Size=17;text.Capacity=31;
 std::memcpy(text.Pointer,"Active templates:\000",18);Print_UZ(&text);game_stl::Tidy(&text);
 auto* owner=static_cast<Template_Command_UZ*>(self)->Owner;
 for(auto* node=owner->Head->Next;node!=owner->Head;node=node->Next){
  String prefix{};std::memcpy(prefix.Buffer,"   ",4);prefix.Size=3;prefix.Capacity=15;
  auto* combined=Append_Text_UZ(&prefix,node->Name);String moved=*combined;game_stl::Construct_Empty(combined);
  Print_UZ(&moved);game_stl::Tidy(&moved);game_stl::Tidy(&prefix);
 }
}
REIMPL_REPLACE(0x1406bbac0,leaf::Print_Active_Templates_UZ);
}

#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_lw/leaf_api_lw.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
namespace {
struct Statistic_Node_UZ { Statistic_Node_UZ* Next;void* Prev;std::uint32_t Id;std::int32_t Numerator,Denominator; };
struct Statistics_UZ {std::uint8_t Unknown00[0x210];Statistic_Node_UZ* Head;std::uint64_t Count;};
struct Statistics_Command_UZ {std::uint8_t Unknown00[8];Statistics_UZ* Owner;};
struct Statistic_Record_UZ {std::uint8_t Unknown00[0xf8];String Name;};
static_assert(offsetof(Statistic_Node_UZ,Next)==0);static_assert(offsetof(Statistic_Node_UZ,Id)==0x10);static_assert(offsetof(Statistic_Node_UZ,Numerator)==0x14);static_assert(offsetof(Statistic_Node_UZ,Denominator)==0x18);
static_assert(offsetof(Statistics_UZ,Head)==0x210);static_assert(offsetof(Statistics_UZ,Count)==0x218);static_assert(offsetof(Statistics_Command_UZ,Owner)==8);static_assert(offsetof(Statistic_Record_UZ,Name)==0xf8);
struct Scene_Owner_UZ {std::uint8_t Unknown00[0x320];void* Scene;void* Layers[3];};
static_assert(offsetof(Scene_Owner_UZ,Scene)==0x320);static_assert(offsetof(Scene_Owner_UZ,Layers)==0x328);
void Reference_Assign_UZ(void*& dest,void* value){if(dest==value)return;using Ref=void(*)(void*);if(dest)(*reinterpret_cast<Ref**>(dest))[1](dest);dest=value;if(value)(*reinterpret_cast<Ref**>(value))[0](value);}
void Set_Scene_Float_UZ(void* scene,std::int32_t property,float value,std::int32_t state){engine::graphics::Set_Game_Scene_Light_Intensity(scene,property,value,state);}
struct Panel_UZ {std::uint32_t Id;std::uint8_t Unknown04[0xb4];float X,Y;};
struct Text_Style_UZ {std::uint8_t Unknown00[0x20];void* Source;std::uint8_t Unknown28[4];float Color[4];float SecondaryColor[4];std::uint8_t Image,Flag;};
static_assert(offsetof(Panel_UZ,Id)==0);static_assert(offsetof(Panel_UZ,X)==0xb8);static_assert(offsetof(Panel_UZ,Y)==0xbc);
static_assert(offsetof(Text_Style_UZ,Source)==0x20);static_assert(offsetof(Text_Style_UZ,Color)==0x2c);static_assert(offsetof(Text_Style_UZ,SecondaryColor)==0x3c);static_assert(offsetof(Text_Style_UZ,Image)==0x4c);static_assert(offsetof(Text_Style_UZ,Flag)==0x4d);
struct Label_UZ {std::uint8_t Unknown00[0x10];String Name;std::int32_t Style;std::uint8_t Unknown34[0x10];float X,Y;std::uint8_t Unknown4C[0x2d];std::uint8_t Enabled;std::uint8_t Unknown7A[6];Panel_UZ* Panel;std::uint8_t Unknown88[0x18];std::uint8_t Widget[0x90];std::uint8_t Text[0xc8];};
struct Label2_UZ {std::uint8_t Unknown00[0x10];String Name;std::int32_t Style;std::uint8_t Unknown34[0x10];float X,Y;std::uint8_t Unknown4C[0x34];Panel_UZ* Panel;std::uint8_t Unknown88[0x18];std::uint8_t Centered;std::uint8_t UnknownA1[7];std::uint8_t Widget[0x90];std::uint8_t Text[0xc8];};
#define UZ_OFF(T,F,O) static_assert(offsetof(T,F)==O)
UZ_OFF(Label_UZ,Name,0x10);UZ_OFF(Label_UZ,X,0x44);UZ_OFF(Label_UZ,Y,0x48);UZ_OFF(Label_UZ,Enabled,0x79);UZ_OFF(Label_UZ,Panel,0x80);UZ_OFF(Label_UZ,Widget,0xa0);UZ_OFF(Label_UZ,Text,0x130);
UZ_OFF(Label2_UZ,Name,0x10);UZ_OFF(Label2_UZ,Style,0x30);UZ_OFF(Label2_UZ,X,0x44);UZ_OFF(Label2_UZ,Y,0x48);UZ_OFF(Label2_UZ,Panel,0x80);UZ_OFF(Label2_UZ,Centered,0xa0);UZ_OFF(Label2_UZ,Widget,0xa8);UZ_OFF(Label2_UZ,Text,0x138);
void Make_Label_Text_UZ(void* dest,const void* text,Text_Style_UZ* style){
 // DrawTextClass is 0xc8; original stack regions 0x100/0xf0 include ample padding.
 alignas(16) std::uint8_t temporary[0x100];float color[4];auto* copied=leaf::Copy_Float4(color,style->Color);
 auto* result=leaf::Construct_Positioned_Draw_Text_TZ(temporary,text,0.0f,0.0f,copied,style->Source,style->Image,style->Flag);
 leaf::Assign_Texture_With_Owned_Rect_UT(dest,result);leaf::DrawTextClass_Destroy_PE(temporary);
 // signature from call sites 1401f11ee/1401f11fe and 1401f214e/1401f215e: rcx=text, rdx=color; returns ignored.
 using Set=void(*)(void*,const float*);
 (*reinterpret_cast<Set**>(dest))[24](dest,style->Color);(*reinterpret_cast<Set**>(dest))[25](dest,style->SecondaryColor);
}
float Widget_Extent_UZ(void* widget,std::size_t slot){using Extent=float(*)(void*);return (*reinterpret_cast<Extent**>(widget))[slot](widget);}
}
namespace leaf {
void Print_Statistic_Ratios_UZ(void* self){
 auto* command=static_cast<Statistics_Command_UZ*>(self);String text{};
 if(command->Owner->Count==0){std::memcpy(text.Buffer,"EMPTY\000",6);text.Size=5;text.Capacity=15;Print_UZ(&text);game_stl::Tidy(&text);return;}
 for(auto* node=command->Owner->Head->Next;node!=command->Owner->Head;node=node->Next){
  auto* record=static_cast<Statistic_Record_UZ*>(Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0x0>(),node->Id));if(!record)continue;
  char buffer[64];Format_Narrow_Unbounded_Flagged_IY(buffer,"%30s  %.2f",record->Name.c_str(),static_cast<double>(static_cast<float>(node->Numerator)/static_cast<float>(node->Denominator)));
  game_stl::Construct_Empty(&text);Assign_String_TA(&text,buffer,std::strlen(buffer));Print_UZ(&text);game_stl::Tidy(&text);
 }
}
REIMPL_REPLACE(0x1405882d0,leaf::Print_Statistic_Ratios_UZ);
void Initialize_Scene_Layers_UZ(void* self){
 auto* owner=static_cast<Scene_Owner_UZ*>(self);void* storage=game_stl::Game_New(0x140);void* scene=storage?Construct_Rts_Scene_US(storage):nullptr;
 // signature from call sites 1404b1da7..1404b1e95: reference-count slots 1 (release) and 0 (retain), rcx only.
 Reference_Assign_UZ(owner->Scene,scene);
 for(auto& layer:owner->Layers){Reference_Assign_UZ(layer,engine::graphics::Create_Simple_Game_Scene());}
 const float ambient[3]={0.05f,0.05f,0.05f};engine::graphics::Set_Game_Scene_Ambient(owner->Scene,ambient,-1);
 // Original mul/div order: (2*pi / 360) * angle, separately for each component.
 const float radians=((0x1.921fb6p+1f)* (2.0f))/ (360.0f);
 Set_Light_Direction_Angles_BW(owner->Scene,0,radians* *engine::config::Game_Constants_Field<float,0x5e8>(),radians* *engine::config::Game_Constants_Field<float,0x5ec>(),-1);
 Set_Scene_Float_UZ(owner->Scene,0,0.5f,-1);const float white[3]={1,1,1};engine::graphics::Set_Game_Scene_Light_Color(owner->Scene,0,white,-1);
 Set_Scene_Float_UZ(owner->Scene,1,0,-1);Set_Scene_Float_UZ(owner->Scene,2,0,-1);
}
REIMPL_REPLACE(0x1404b1d60,leaf::Initialize_Scene_Layers_UZ);
void Update_Enabled_Label_UZ(void* self,const void* text){engine::ui::Set_Checkbox_Caption(self,text);}
REIMPL_REPLACE(0x1401f1120,leaf::Update_Enabled_Label_UZ);
std::uintptr_t Update_Aligned_Label_UZ(void* self,const void* text){engine::ui::Set_Radio_Caption(self,text);return 0;}
REIMPL_REPLACE(0x1401f2090,leaf::Update_Aligned_Label_UZ);
}

#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_pk/leaf_api_pk.hpp"
#include "game/io/dynamic_vector.hpp"
#include <windows.h>
#include <cwchar>
namespace {
struct Story_Event_UZ {std::uint8_t Unknown00[0xa8];std::int32_t Kind;};
struct Bribe_Planet_UZ {void* Object;void* Fleets[3];std::uint8_t Rest[0x168];};
struct Bribe_Owner_UZ {std::uint8_t Unknown00[0xde0];Bribe_Planet_UZ* Planets;std::int32_t Count;};
struct Money_UZ {std::uint8_t Unknown00[0x70];float Credits;};
UZ_OFF(Story_Event_UZ,Kind,0xa8);UZ_OFF(Bribe_Planet_UZ,Object,0);UZ_OFF(Bribe_Planet_UZ,Fleets,8);UZ_OFF(Bribe_Owner_UZ,Count,0xde8);static_assert(sizeof(Bribe_Planet_UZ)==0x188);UZ_OFF(Bribe_Owner_UZ,Planets,0xde0);UZ_OFF(Money_UZ,Credits,0x70);
// Virtual GUI calls: signatures from call sites 1403e15d6..1403e16e9.
// rcx=control; byte flags use dl/r8b/r9b, pointer text/texture in rdx.
void Gui_Flag_UZ(void* control,std::size_t slot,std::uint8_t flag){using Fn=void(*)(void*,std::uint8_t);(*reinterpret_cast<Fn**>(control))[slot](control,flag);}
void Gui_Text_UZ(void* control,const void* text,std::uint8_t first,std::uint32_t last){using Fn=void(*)(void*,const void*,std::uint8_t,std::uint32_t);(*reinterpret_cast<Fn**>(control))[41](control,text,first,last);}
void Gui_Texture_UZ(void* control,const void* texture,std::uint32_t flag){using Fn=void(*)(void*,const void*,std::uint32_t);(*reinterpret_cast<Fn**>(control))[20](control,texture,flag);}
void Gui_Color_UZ(void* control,std::uint8_t r,std::uint8_t g,std::uint8_t b,std::uint8_t a,std::uint8_t flag){using Fn=void(*)(void*,std::uint8_t,std::uint8_t,std::uint8_t,std::uint8_t,std::uint8_t);(*reinterpret_cast<Fn**>(control))[37](control,r,g,b,a,flag);}
void* Control_UZ(std::int32_t id){return engine::ui::Named_Binding(id);}
}
namespace leaf {
void Set_Load_Game_Title_UZ(std::int32_t index){
 String name{};std::memcpy(name.Buffer,"IDC_LOAD_GAME\000",14);name.Size=13;name.Capacity=15;
 if(index==-1){auto* title=Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_LOAD_GAME_TITLE");Set_Gadget_Text_NY(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x1409cf0b8),reinterpret_cast<const std::string*>(&name),title);game_stl::Tidy(&name);}
 else{
  WString indexed;std::uint8_t bounds[16];Copy_Indexed_Name_And_Bounds_UA(&engine::saves::Metadata(),&indexed,index,bounds);
  WString title{};title.Capacity=7;Assign_Wide_Text_TC(&title,indexed.c_str(),std::wcslen(indexed.c_str()));
  Set_Gadget_Text_NY(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x1409cf0b8),reinterpret_cast<const std::string*>(&name),&title);
  game_stl::Tidy(&name);game_stl::Tidy(&title);game_stl::Tidy(&indexed);
 }
 if(!*reimpl::at<std::uint8_t>(0x140a60db1)){
  std::memcpy(name.Buffer,"IDC_LOAD_GAME\000",14);name.Size=13;name.Capacity=15;
  Invoke_Named_Control_Slot12_RD(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x1409cf0b8),reinterpret_cast<const std::string*>(&name));game_stl::Tidy(&name);
 }
}
REIMPL_REPLACE(0x14002b3d0,leaf::Set_Load_Game_Title_UZ);
std::int32_t Bribe_Display_Amount_UZ(void* self, void* event) {
    auto* owner = static_cast<Bribe_Owner_UZ*>(self);
    auto* e = static_cast<Story_Event_UZ*>(event);
    if (!owner || !owner->Planets || !e || (e->Kind != 0x1f2 && e->Kind != 0x202)) return 0;
    auto* widget = static_cast<leaf_c::ParentSlotNode*>(event);
    const auto index = static_cast<std::int32_t>(leaf_c::Root_Slot(widget, 0));
    if (index < 0 || index >= owner->Count) return 0;
    const auto& row = owner->Planets[index];
    // These are the same direct members used for the movement order.
    void* selected = nullptr;
    if (e->Kind == 0x1f2) {
        const auto slot = static_cast<std::int32_t>(leaf_c::Root_Slot(widget, 1));
        if (slot < 0 || slot >= 3 || !row.Fleets[slot]) return 0;
        selected = ::statics::Field_Subobject_Or_Null<0xc0, 8>(row.Fleets[slot]);
    } else if (row.Object) {
        selected = ::statics::Field_Subobject_Or_Null<0xb8, 0xd8>(row.Object);
    }
    return selected ? Story_Sum_Selected_Population_PK(self, selected) : 0;
}

void Update_Bribe_Display_UZ(void* self,void* event) {
    auto* control = Control_UZ(0x339);
    if (!control) return;
    Gui_Flag_UZ(control, 15, 1);
    const auto amount = Bribe_Display_Amount_UZ(self, event);
    if (amount <= 0) return;
    auto* money = static_cast<Money_UZ*>(Current_Pointer(::players::Primary_Field<void>()));
    if (!money) return;
    const std::uint8_t color = static_cast<float>(amount) > money->Credits ? 0 : 255;
    WString text;
    Copy_Construct_WString(&text, Find_Localized_Text_UP(localization::Master_As<void>(), "TEXT_BRIBE_DISPLAY_TEXT"));
    Gui_Text_UZ(control, &text, 1, 0);
    wchar_t buffer[32];
    Format_Wide_Counted_IY(buffer, 32, L"%d", amount);
    Assign_Wide_Text_TC(&text, buffer, std::wcslen(buffer));
    Gui_Text_UZ(control, &text, 0, 0);
    Gui_Flag_UZ(control, 15, 0);
    Gui_Texture_UZ(control, ::statics::String_Field_Or_Null<0x70>(reinterpret_cast<const std::uint8_t*>(control)), 0);
    Gui_Color_UZ(control, 255, color, color, 255, 0);
    game_stl::Tidy(&text);
}
REIMPL_REPLACE(0x1403e1500,leaf::Update_Bribe_Display_UZ);
}

#include "game/chunk/chunk_reader.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/foundation/reference_fixups.hpp"
namespace {
// Serialized object properties: micro-chunk IDs determine field meaning; original class unknown.
struct Saved_Properties_UZ {
 std::uint8_t Unknown0[8];
 void* Referenced;
 void* Runtime;
 std::uint32_t Value18;
 std::uint32_t Value1C;
 std::uint32_t Value20;
 std::uint32_t Value24;
 std::uint32_t Value28;
 std::uint32_t Value2C;
 std::uint32_t Value30;
 std::uint32_t Value34;
 std::uint32_t Value38;
 std::uint8_t Flag3C;
 std::uint8_t Flag3D;
 std::uint8_t Unknown3E[2];
 std::uint32_t Value40;
 std::uint32_t Value44;
 float Vector48[3];
 float Vector54[3];
 float Vector60[3];
 std::uint8_t Unknown6C[132];
 std::uint32_t ValueF0;
 std::uint8_t UnknownF4[1];
 std::uint8_t FlagF5;
 std::uint8_t FlagF6;
 std::uint8_t UnknownF7[1];
 std::uint32_t ValueF8;
 std::uint32_t ValueFC;
 std::uint32_t Value100;
 std::uint32_t Value104;
 std::uint32_t Value108;
 std::uint32_t Value10C;
 std::uint32_t Value110;
 std::uint32_t Value114;
 std::uint32_t Value118;
 std::uint8_t Unknown11C[20];
 std::uint8_t Flag130;
 std::uint8_t Flag131;
 std::uint8_t Flag132;
 std::uint8_t Unknown133[13];
 std::uint8_t Flag140;
 std::uint8_t Unknown141[3];
 std::uint32_t Value144;
 void* Reference148;
 std::uint32_t Value150;
 std::uint32_t Value154;
 std::uint32_t Value158;
 std::uint8_t Unknown15C[4];
 void* Resolved;
 String Name;
 std::uint32_t Value188;
 std::uint32_t Value18C;
 std::uint32_t Value190;
 std::uint32_t Value194;
 std::uint32_t Value198;
 std::uint32_t Value19C;
};
UZ_OFF(Saved_Properties_UZ,Referenced,0x8);
UZ_OFF(Saved_Properties_UZ,Runtime,0x10);
UZ_OFF(Saved_Properties_UZ,Value18,0x18);
UZ_OFF(Saved_Properties_UZ,Value1C,0x1c);
UZ_OFF(Saved_Properties_UZ,Value20,0x20);
UZ_OFF(Saved_Properties_UZ,Value24,0x24);
UZ_OFF(Saved_Properties_UZ,Value28,0x28);
UZ_OFF(Saved_Properties_UZ,Value2C,0x2c);
UZ_OFF(Saved_Properties_UZ,Value30,0x30);
UZ_OFF(Saved_Properties_UZ,Value34,0x34);
UZ_OFF(Saved_Properties_UZ,Value38,0x38);
UZ_OFF(Saved_Properties_UZ,Flag3C,0x3c);
UZ_OFF(Saved_Properties_UZ,Flag3D,0x3d);
UZ_OFF(Saved_Properties_UZ,Value40,0x40);
UZ_OFF(Saved_Properties_UZ,Value44,0x44);
UZ_OFF(Saved_Properties_UZ,Vector48,0x48);
UZ_OFF(Saved_Properties_UZ,Vector54,0x54);
UZ_OFF(Saved_Properties_UZ,Vector60,0x60);
UZ_OFF(Saved_Properties_UZ,ValueF0,0xf0);
UZ_OFF(Saved_Properties_UZ,FlagF5,0xf5);
UZ_OFF(Saved_Properties_UZ,FlagF6,0xf6);
UZ_OFF(Saved_Properties_UZ,ValueF8,0xf8);
UZ_OFF(Saved_Properties_UZ,ValueFC,0xfc);
UZ_OFF(Saved_Properties_UZ,Value100,0x100);
UZ_OFF(Saved_Properties_UZ,Value104,0x104);
UZ_OFF(Saved_Properties_UZ,Value108,0x108);
UZ_OFF(Saved_Properties_UZ,Value10C,0x10c);
UZ_OFF(Saved_Properties_UZ,Value110,0x110);
UZ_OFF(Saved_Properties_UZ,Value114,0x114);
UZ_OFF(Saved_Properties_UZ,Value118,0x118);
UZ_OFF(Saved_Properties_UZ,Flag130,0x130);
UZ_OFF(Saved_Properties_UZ,Flag131,0x131);
UZ_OFF(Saved_Properties_UZ,Flag132,0x132);
UZ_OFF(Saved_Properties_UZ,Flag140,0x140);
UZ_OFF(Saved_Properties_UZ,Value144,0x144);
UZ_OFF(Saved_Properties_UZ,Reference148,0x148);
UZ_OFF(Saved_Properties_UZ,Value150,0x150);
UZ_OFF(Saved_Properties_UZ,Value154,0x154);
UZ_OFF(Saved_Properties_UZ,Value158,0x158);
UZ_OFF(Saved_Properties_UZ,Resolved,0x160);
UZ_OFF(Saved_Properties_UZ,Name,0x168);
UZ_OFF(Saved_Properties_UZ,Value188,0x188);
UZ_OFF(Saved_Properties_UZ,Value18C,0x18c);
UZ_OFF(Saved_Properties_UZ,Value190,0x190);
UZ_OFF(Saved_Properties_UZ,Value194,0x194);
UZ_OFF(Saved_Properties_UZ,Value198,0x198);
UZ_OFF(Saved_Properties_UZ,Value19C,0x19c);
struct Zoom_Model_UZ {std::uint8_t Unknown00[0xc4];std::uint32_t Hidden;};
struct Zoom_Source_UZ {std::uint8_t Unknown00[0x2a0];void* Model;};
struct Zoom_UZ {std::uint8_t Unknown00[0x20];Zoom_Source_UZ* Source;std::uint8_t Unknown28[0x10];std::uint32_t Start;float Fraction,Distance;std::uint32_t State;std::uint8_t Unknown48[0x10];void(*Complete)(std::uint32_t);std::uint32_t Argument;};
UZ_OFF(Zoom_Model_UZ,Hidden,0xc4);UZ_OFF(Zoom_Source_UZ,Model,0x2a0);UZ_OFF(Zoom_UZ,Source,0x20);UZ_OFF(Zoom_UZ,Start,0x38);UZ_OFF(Zoom_UZ,Fraction,0x3c);UZ_OFF(Zoom_UZ,Distance,0x40);UZ_OFF(Zoom_UZ,State,0x44);UZ_OFF(Zoom_UZ,Complete,0x58);UZ_OFF(Zoom_UZ,Argument,0x60);
}
namespace leaf {
std::uint32_t Read_Saved_Properties_UZ(void* self,void* input){
 if(!input)return 0;auto* object=static_cast<Saved_Properties_UZ*>(self);auto* reader=static_cast<ChunkReaderClass*>(input);
 String name{};game_stl::Construct_Empty(&name);std::uint8_t success=1;
 // Jump table at 1403810ac decoded as 49 image-relative dword targets.
 while(reader->Open_Micro_Chunk()){
  switch(reader->Cur_Micro_Chunk_Id()){
   case 1:reader->Read(&object->FlagF5,1,nullptr);break;
   case 2:reader->Read(&object->Value1C,4,nullptr);break;
   case 3:reader->Read(&object->Value20,4,nullptr);break;
   case 4:reader->Read(&object->Value24,4,nullptr);break;
   case 5:reader->Read(&object->Value28,4,nullptr);break;
   case 6:reader->Read(&object->Value2C,4,nullptr);break;
   case 7:reader->Read(&object->Value18,4,nullptr);break;
   case 8:reader->Read(&object->Value40,4,nullptr);break;
   case 9:reader->Read(&object->Value44,4,nullptr);break;
   case 10:reader->Read(&object->FlagF6,1,nullptr);break;
   case 11:reader->Read(&object->Vector48,12,nullptr);break;
   case 12:reader->Read(&object->Vector54,12,nullptr);break;
   case 13:reader->Read(&object->Vector60,12,nullptr);break;
   case 15:reader->Read(&object->ValueF8,4,nullptr);break;
   case 16:reader->Read(&object->ValueFC,4,nullptr);break;
   case 17:reader->Read(&object->Flag130,1,nullptr);break;
   case 18:reader->Read(&object->Flag131,1,nullptr);break;
   case 19:reader->Read(&object->Value144,4,nullptr);break;
   case 20:reader->Read(&object->ValueF0,4,nullptr);break;
   case 24:reader->Read(&object->Flag3C,1,nullptr);break;
   case 26:reader->Read(&object->Flag3D,1,nullptr);break;
   case 27:reader->Read(&object->Flag140,1,nullptr);break;
   case 29:reader->Read(&object->Value150,4,nullptr);break;
   case 30:reader->Read(&object->Value100,4,nullptr);break;
   case 31:reader->Read(&object->Value104,4,nullptr);break;
   case 32:reader->Read(&object->Value108,4,nullptr);break;
   case 33:reader->Read(&object->Value158,4,nullptr);break;
   case 36:reader->Read(&object->Value10C,4,nullptr);break;
   case 37:reader->Read(&object->Flag132,1,nullptr);break;
   case 38:reader->Read(&object->Value154,4,nullptr);break;
   case 39:reader->Read(&object->Value110,4,nullptr);break;
   case 40:reader->Read(&object->Value194,4,nullptr);break;
   case 42:reader->Read(&object->Value188,4,nullptr);break;
   case 43:reader->Read(&object->Value18C,4,nullptr);break;
   case 44:reader->Read(&object->Value190,4,nullptr);break;
   case 45:reader->Read(&object->Value118,4,nullptr);break;
   case 46:reader->Read(&object->Value114,4,nullptr);break;
   case 47:reader->Read(&object->Value198,4,nullptr);break;
   case 48:reader->Read(&object->Value19C,4,nullptr);break;
   case 0:success&=static_cast<std::uint8_t>(reader->Read(&object->Referenced,8,nullptr));if(object->Referenced)foundation::enqueue_reference_fixup(reinterpret_cast<std::uintptr_t>(&object->Referenced),reinterpret_cast<std::uintptr_t>(object->Referenced),0,0);break;
   case 25:success&=static_cast<std::uint8_t>(reader->Read(&object->Value30,4,nullptr));success&=static_cast<std::uint8_t>(reader->Read(&object->Value34,4,nullptr));success&=static_cast<std::uint8_t>(reader->Read(&object->Value38,4,nullptr));break;
   case 28:success&=static_cast<std::uint8_t>(reader->Read(&object->Reference148,8,nullptr));if(object->Reference148)foundation::enqueue_reference_fixup(reinterpret_cast<std::uintptr_t>(&object->Reference148),reinterpret_cast<std::uintptr_t>(object->Reference148),0,0);break;
   case 34:reader->Read_String(reinterpret_cast<std::string*>(&name),nullptr);break;
   case 41:reader->Read_String(reinterpret_cast<std::string*>(&object->Name),nullptr);break;
   default:break;
  }
  reader->Close_Micro_Chunk();
 }
 object->Runtime=nullptr;if(name.Size)object->Resolved=Find_Uppercase_Name_UU(*&engine::ai::Targeting_Priority_Registry_Slot(),&name);game_stl::Tidy(&name);return success;
}
REIMPL_REPLACE(0x140380cc0,leaf::Read_Saved_Properties_UZ);
void Update_Zoom_Transition_UZ(void* self,std::uint32_t time){
 auto* zoom=static_cast<Zoom_UZ*>(self);if(zoom->State-1>1)return;if(!zoom->Start)zoom->Start=time;
 const float outYaw=*engine::config::Game_Constants_Field<float,0x5e8>(),outPitch=*engine::config::Game_Constants_Field<float,0x5ec>(),inYaw=*engine::config::Game_Constants_Field<float,0x5dc>(),inPitch=*engine::config::Game_Constants_Field<float,0x5e0>();
 float t=(static_cast<float>(static_cast<std::uint32_t>(time-zoom->Start))/1000.0f)/ *engine::config::Game_Constants_Field<float,0x1b8>();zoom->Fraction=0.0f>t?0.0f:(t>1.0f?1.0f:t);
 void* mode=*engine::modes::Manager_Field<void*,0x38>();
 // signature from call site 1403c3c92: rcx=mode, rax=scene pointer.
 using Scene=void*(*)(void*);void* scene=(*reinterpret_cast<Scene**>(mode))[32](mode);
 const float radians=(3.1415927410125732f*2.0f)/360.0f;
 if(zoom->Fraction==1.0f){
  if(zoom->State==2){zoom->State=0;Set_Scene_Float_UZ(scene,0,zoom->Distance,-1);Set_Light_Direction_Angles_BW(scene,0,radians*outYaw,radians*outPitch,-1);
   auto* model=(+[](void* owner)->Zoom_Model_UZ*{return static_cast<Zoom_Model_UZ*>(::game::Get_Hierarchy_Model(owner));})(zoom->Source->Model);model->Hidden=0;
   Post_Generic_Story_Trigger_UR(static_cast<void*>((*engine::modes::Manager_Field<Story_Mode_UZ*,0x38>())->Events),"zoomed_out");
  }else{Set_Scene_Float_UZ(scene,0,*engine::config::Game_Constants_Field<float,0x5d4>(),-1);Set_Light_Direction_Angles_BW(scene,0,radians*inYaw,radians*inPitch,-1);zoom->State=3;
   // signature from call site 1403c3da0: ecx=completion argument, no return read.
   if(zoom->Complete)zoom->Complete(zoom->Argument);
   Post_Generic_Story_Trigger_UR(static_cast<void*>((*engine::modes::Manager_Field<Story_Mode_UZ*,0x38>())->Events),"zoomed_in");
  }
 }else{
  const float amount=(zoom->Distance- *engine::config::Game_Constants_Field<float,0x5d4>())*zoom->Fraction;float yaw,pitch;
  if(zoom->State==2){Set_Scene_Float_UZ(scene,0,amount+ *engine::config::Game_Constants_Field<float,0x5d4>(),-1);pitch=(outPitch-inPitch)*zoom->Fraction+inPitch;yaw=inYaw+(outYaw-inYaw)*zoom->Fraction;}
  else{Set_Scene_Float_UZ(scene,0,zoom->Distance-amount,-1);yaw=outYaw+(inYaw-outYaw)*zoom->Fraction;pitch=(inPitch-outPitch)*zoom->Fraction+outPitch;}
  Set_Light_Direction_Angles_BW(scene,0,radians*yaw,radians*pitch,-1);
 }
}
REIMPL_REPLACE(0x1403c3bf0,leaf::Update_Zoom_Transition_UZ);
}

#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_tr/leaf_api_tr.hpp"
#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
namespace {
// InternetPlayerStruct: 0x1d8-byte lobby records, evidenced by 14007ae70 and the 1d8 strides.
struct Internet_Player_UZ {
 WString Name,Password,Description;std::uint32_t Value60;std::uint8_t Unknown64[4];std::uint64_t Handle,LocalAddress,RemoteAddress,Value80,AddressKey;
 std::uint32_t Color,Faction,Team,Value9C,Slot,Rank,ValueA8,ValueAC,ValueB0;std::uint16_t FlagsB4;std::uint8_t UnknownB6[2];std::uint32_t ValueB8;
 std::uint8_t FlagBC,FlagBD,FlagBE,FlagBF,AI,FlagC1,FlagC2,Local,FlagC4,FlagC5,FlagC6,UnknownC7;
 WString Clan,Address;std::uint32_t Value108,Value10C,Value110;std::int32_t Ping,Cpu;std::uint32_t Fps;
 std::uint8_t Clans[0x18];std::uint32_t Value138;std::uint8_t Unknown13C[4];game_stl::Vector<std::uint64_t> Records;std::int32_t Difficulty;std::uint32_t Value15C,Value160;std::uint8_t Flags164[2],Unknown166[2];
 String Text168,Text188;std::uint8_t Flags1A8[3],Unknown1AB;std::uint32_t Value1AC;std::uint8_t Flag1B0,Unknown1B1[7];DynamicVectorClass<std::uint64_t> Points;std::uint32_t Values1D0[2];
};
UZ_OFF(Internet_Player_UZ,Name,0x0);
UZ_OFF(Internet_Player_UZ,Password,0x20);
UZ_OFF(Internet_Player_UZ,Description,0x40);
UZ_OFF(Internet_Player_UZ,Value60,0x60);
UZ_OFF(Internet_Player_UZ,Handle,0x68);
UZ_OFF(Internet_Player_UZ,LocalAddress,0x70);
UZ_OFF(Internet_Player_UZ,RemoteAddress,0x78);
UZ_OFF(Internet_Player_UZ,Value80,0x80);
UZ_OFF(Internet_Player_UZ,AddressKey,0x88);
UZ_OFF(Internet_Player_UZ,Color,0x90);
UZ_OFF(Internet_Player_UZ,Faction,0x94);
UZ_OFF(Internet_Player_UZ,Team,0x98);
UZ_OFF(Internet_Player_UZ,Value9C,0x9c);
UZ_OFF(Internet_Player_UZ,Slot,0xa0);
UZ_OFF(Internet_Player_UZ,Rank,0xa4);
UZ_OFF(Internet_Player_UZ,ValueA8,0xa8);
UZ_OFF(Internet_Player_UZ,ValueAC,0xac);
UZ_OFF(Internet_Player_UZ,ValueB0,0xb0);
UZ_OFF(Internet_Player_UZ,FlagsB4,0xb4);
UZ_OFF(Internet_Player_UZ,ValueB8,0xb8);
UZ_OFF(Internet_Player_UZ,AI,0xc0);
UZ_OFF(Internet_Player_UZ,FlagC1,0xc1);
UZ_OFF(Internet_Player_UZ,FlagC2,0xc2);
UZ_OFF(Internet_Player_UZ,Local,0xc3);
UZ_OFF(Internet_Player_UZ,FlagC4,0xc4);
UZ_OFF(Internet_Player_UZ,FlagC6,0xc6);
UZ_OFF(Internet_Player_UZ,Clan,0xc8);
UZ_OFF(Internet_Player_UZ,Address,0xe8);
UZ_OFF(Internet_Player_UZ,Value108,0x108);
UZ_OFF(Internet_Player_UZ,Ping,0x114);
UZ_OFF(Internet_Player_UZ,Cpu,0x118);
UZ_OFF(Internet_Player_UZ,Fps,0x11c);
UZ_OFF(Internet_Player_UZ,Clans,0x120);
UZ_OFF(Internet_Player_UZ,Value138,0x138);
UZ_OFF(Internet_Player_UZ,Records,0x140);
UZ_OFF(Internet_Player_UZ,Difficulty,0x158);
UZ_OFF(Internet_Player_UZ,Text168,0x168);
UZ_OFF(Internet_Player_UZ,Text188,0x188);
UZ_OFF(Internet_Player_UZ,Points,0x1b8);
static_assert(sizeof(Internet_Player_UZ)==0x1d8);
struct Player_Tooltip_UZ {std::uint8_t Unknown00[8];String Name;std::uint8_t Unknown28[0x38];WString* Text;std::uint32_t* Flag;};
struct Lobby_Tooltip_UZ {std::uint8_t Unknown00[0x2d0];game_stl::Vector<Internet_Player_UZ> Players;};
UZ_OFF(Player_Tooltip_UZ,Name,8);UZ_OFF(Player_Tooltip_UZ,Text,0x60);UZ_OFF(Player_Tooltip_UZ,Flag,0x68);UZ_OFF(Lobby_Tooltip_UZ,Players,0x2d0);
struct Goal_Param_UZ {std::int32_t Kind;std::uint8_t Unknown04[4];void* Value;};
UZ_OFF(Goal_Param_UZ,Kind,0);UZ_OFF(Goal_Param_UZ,Value,8);
void Color_From_Bytes_UZ(float* color,std::int32_t r,std::int32_t g,std::int32_t b,std::int32_t a){engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(color,r,g,b,a);}

}
namespace leaf {
void Update_Player_Tooltip_UZ(void* self,void* input){
 auto* owner=static_cast<Lobby_Tooltip_UZ*>(self);auto* tip=static_cast<Player_Tooltip_UZ*>(input);const auto capacity=tip->Name.Capacity;
 for(std::int32_t slot=0;slot<9;++slot){const char* name=reimpl::at<const char*>(0x140a12080)[slot];const auto length=std::strlen(name);const char* key=capacity>=16?tip->Name.Pointer:tip->Name.Buffer;
  if(tip->Name.Size!=length||std::memcmp(key,name,length)||!tip->Text||!tip->Flag)continue;
  const auto count=owner->Players.Last-owner->Players.First;Internet_Player_UZ* player=nullptr;
  for(std::int32_t i=0;i<static_cast<std::int32_t>(count);++i){if(static_cast<std::uint64_t>(i)>=static_cast<std::uint64_t>(count))reimpl::original<void(*)()>(0x140025860)();if(owner->Players.First[i].Slot==static_cast<std::uint32_t>(slot)){player=owner->Players.First+i;break;}}
  if(!player)continue;
  const bool nat=!Equal_Qword_Values_RV(&player->LocalAddress,&player->RemoteAddress)&&static_cast<std::int32_t>(player->RemoteAddress)!=0;
  std::int32_t ping=player->Ping<0?0:player->Ping;float cpu=static_cast<float>(player->Cpu)*0.1f;std::uint32_t fps=player->Fps;
  if(player->Local){cpu=static_cast<float>((static_cast<std::int32_t>(foundation::Processor().Maximum_MHz)+50)/100)*0.1f;ping=0;fps=*engine::simulation::Synchronizer_Field<std::uint32_t,0x44>();}
  const wchar_t* hint=nat?static_cast<WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_NAT_HINT"))->c_str():reimpl::at<const wchar_t>(0x1407ff7e8);
  const auto* fpsLabel=static_cast<WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_MULTIPLAYER_FPS"))->c_str();
  const auto* cpuLabel=static_cast<WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_CPU_SPEED"))->c_str();
  const auto* pingLabel=static_cast<WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_INTERNET_PING_BUTTON"))->c_str();
  wchar_t buffer[520];Format_Wide_Counted_IY(buffer,512,L"%s\012%s: %dms %s\012%s: %0.1fGHz\012%s: %d",player->Name.c_str(),pingLabel,ping,hint,cpuLabel,static_cast<double>(cpu),fpsLabel,fps);
  Assign_Wide_Text_TC(tip->Text,buffer,std::wcslen(buffer));*tip->Flag=0;return;
 }
}
REIMPL_REPLACE(0x14006ed80,leaf::Update_Player_Tooltip_UZ);
void Rebuild_Goal_List_UZ(){
 float normal[4],muted[4],highlight[4];Color_From_Bytes_UZ(normal,128,128,255,255);Color_From_Bytes_UZ(muted,128,128,128,255);Color_From_Bytes_UZ(highlight,172,172,255,255);
 String control{};std::memcpy(control.Buffer,"IDC_GOAL_LIST\000",14);control.Size=13;control.Capacity=15;
 engine::ui::Clear_Named_Listbox_Rows(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Story_Summary().Dialog,reinterpret_cast<const std::string*>(&control),1);game_stl::Tidy(&control);
 std::int32_t row=0;
 const auto& goals=engine::ui::Story_Summary().Goals->Records;
 for(std::int32_t i=0;i<goals.Count;++i){auto* goal=goals.Data+i;
  if((goal->Flags[0]!=0)==(engine::ui::Story_Summary().Active_Filter!=0))continue;
  auto* params=static_cast<game_stl::Vector<Goal_Param_UZ*>*>(Find_Named_Resource_TE(goal->Text.c_str(),goal->ID));if(!params)continue;
  for(std::uint32_t k=0;k<params->size();++k){auto* param=params->First[k];if(param->Kind==11){auto* rgba=static_cast<std::int32_t*>(param->Value);
    engine::graphics::Set_Color_From_Bytes(normal,static_cast<std::uint8_t>(rgba[0]),static_cast<std::uint8_t>(rgba[1]),static_cast<std::uint8_t>(rgba[2]),static_cast<std::uint8_t>(rgba[3]));
    engine::graphics::Set_Color_From_Bytes(muted,static_cast<std::uint8_t>(static_cast<std::int32_t>(static_cast<float>(rgba[0])*0.66f)),static_cast<std::uint8_t>(static_cast<std::int32_t>(static_cast<float>(rgba[1])*0.66f)),static_cast<std::uint8_t>(static_cast<std::int32_t>(static_cast<float>(rgba[2])*0.66f)),static_cast<std::uint8_t>(static_cast<std::int32_t>(static_cast<float>(rgba[3])*0.66f)));
   }else if(param->Kind==7){
    auto* localized=static_cast<WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),static_cast<const char*>(param->Value)));WString text;Copy_Construct_WString(&text,localized);
    std::memcpy(control.Buffer,"IDC_GOAL_LIST\000",14);control.Size=13;control.Capacity=15;
    float* first=goal->Flags[0]||goal->Flags[1]?muted:normal;float* second=goal->Flags[0]?muted:(goal->Flags[1]?highlight:normal);
    Dispatch_Named_Dialog_Entry_Thunk(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Story_Summary().Dialog,reinterpret_cast<const std::string*>(&control),&text,static_cast<std::uint32_t>(row),first,second,0,0,1,0);
    game_stl::Tidy(&control);++row;game_stl::Tidy(&text);break;
   }
  }
 }

}
REIMPL_REPLACE(0x140107f00,leaf::Rebuild_Goal_List_UZ);
}

#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
namespace {
struct Lobby_Player_UZ {std::uint8_t Unknown00[0x54];std::uint32_t Team;std::uint8_t Unknown58[9];std::uint8_t Flag61;std::uint8_t Unknown62[0x120];std::uint8_t AI;std::uint8_t Unknown183[0x211];std::uint32_t Rank;std::uint8_t Unknown398[0x24];std::int32_t Difficulty;std::uint8_t Unknown3C0[0xc4];std::uint32_t Value484;};
UZ_OFF(Lobby_Player_UZ,Team,0x54);UZ_OFF(Lobby_Player_UZ,Flag61,0x61);UZ_OFF(Lobby_Player_UZ,AI,0x182);UZ_OFF(Lobby_Player_UZ,Rank,0x394);UZ_OFF(Lobby_Player_UZ,Difficulty,0x3bc);UZ_OFF(Lobby_Player_UZ,Value484,0x484);
struct Player_List_UZ {Lobby_Player_UZ** First;Lobby_Player_UZ** Last;std::uint8_t Unknown10[0x20];std::int32_t Local;};
UZ_OFF(Player_List_UZ,First,0);UZ_OFF(Player_List_UZ,Last,8);UZ_OFF(Player_List_UZ,Local,0x30);
struct Faction_UZ {String Name;std::uint8_t Unknown20[0x2088];std::uint8_t Hidden;std::uint8_t Unknown20A9[0xe37];std::uint8_t AddPlayer;};
UZ_OFF(Faction_UZ,Name,0);UZ_OFF(Faction_UZ,Hidden,0x20a8);UZ_OFF(Faction_UZ,AddPlayer,0x2ee0);
void* Find_Faction_UZ(std::uint32_t index){return reimpl::original<void*(*)(void*,std::uint32_t)>(0x140331d10)((&engine::factions::Primary()),index);}
void Append_Wide_UZ(WString* text,const WString* suffix){reimpl::original<void*(*)(void*,const wchar_t*,std::uint64_t)>(0x14002d480)(text,suffix->c_str(),suffix->Size);}
}
namespace leaf {
void Rebuild_Lobby_Players_UZ(void* self){
 auto* output=static_cast<Player_List_UZ*>(self);auto* players=static_cast<DynamicVectorClass<Internet_Player_UZ>*>(::players::Required_Players());if(!players)return;const std::int32_t count=players->ActiveCount;
 for(std::int32_t i=0;i<count;++i){auto* player=players->Vector+i;if(player->AI){const char* key = player->Difficulty == 0 ? "TEXT_AI_EASY_PLAYER_NAME" :
       player->Difficulty == 1 ? "TEXT_AI_MEDIUM_PLAYER_NAME" :
       player->Difficulty == 2 ? "TEXT_AI_HARD_PLAYER_NAME" : "TEXT_AI_PLAYER_NAME";
   auto* text=static_cast<WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),key));if(&player->Name!=text)Assign_Wide_Text_TC(&player->Name,text->c_str(),text->Size);
   WString suffix{};suffix.Capacity=7;Format_Wide_String_TZ(&suffix,L" %d",player->Slot);Append_Wide_UZ(&player->Name,&suffix);players=static_cast<DynamicVectorClass<Internet_Player_UZ>*>(::players::Required_Players());const bool allocated=suffix.Capacity>=8;game_stl::Tidy(&suffix);if(allocated)players=static_cast<DynamicVectorClass<Internet_Player_UZ>*>(::players::Required_Players());
  }}
 const bool byFaction=*engine::modes::Manager_Field<std::uint32_t,0x20>()==1;
 for(std::int32_t pass=0;pass<count;++pass){for(std::int32_t i=0;i<count-1;++i){auto* a=players->Vector+i;auto* b=a+1;
   bool swap=byFaction?static_cast<std::int32_t>(b->Faction)<static_cast<std::int32_t>(a->Faction):static_cast<std::int32_t>(b->Slot)<static_cast<std::int32_t>(a->Slot);
   if(swap){Internet_Player_UZ saved;Copy_Internet_Player_UP(&saved,a);players=static_cast<DynamicVectorClass<Internet_Player_UZ>*>(::players::Required_Players());Assign_Configuration_TR(players->Vector+i,players->Vector+i+1);players=static_cast<DynamicVectorClass<Internet_Player_UZ>*>(::players::Required_Players());Assign_Configuration_TR(players->Vector+i+1,&saved);Destroy_Internet_Player_KO(&saved);players=static_cast<DynamicVectorClass<Internet_Player_UZ>*>(::players::Required_Players());}
  }}
 for(std::int32_t i=0;i<players->ActiveCount;++i){auto* local=players->Vector+i;if(local->Local!=1||local->AI)continue;
  auto* faction=static_cast<String*>(Find_Faction_UZ(local->Faction));Create_Player_TR(self,local,1,i,local->Color,faction->c_str(),nullptr);
  output->First[output->Local]->Rank=local->Rank;output->First[output->Local]->Flag61=local->FlagC4;output->First[output->Local]->Team=local->Team;output->First[output->Local]->Value484=local->Value138;
  players=static_cast<DynamicVectorClass<Internet_Player_UZ>*>(::players::Required_Players());std::int32_t next=players->ActiveCount;const auto others=players->ActiveCount;
  for(std::int32_t j=0;j<others;++j){auto* player=players->Vector+j;if(player!=local){faction=static_cast<String*>(Find_Faction_UZ(player->Faction));Create_Player_TR(self,player,player->AI==0,j,player->Color,faction->c_str(),&player->AddressKey);
    output->Last[-1]->Flag61=player->FlagC4;output->Last[-1]->AI=player->AI;output->Last[-1]->Difficulty=player->Difficulty;output->Last[-1]->Rank=player->Rank;output->Last[-1]->Value484=player->Value138;output->Last[-1]->Team=player->Team;players=static_cast<DynamicVectorClass<Internet_Player_UZ>*>(::players::Required_Players());
   }}
  for(std::int32_t j=0;j<engine::factions::Primary().Objects.ActiveCount;++j){auto* f=(reinterpret_cast<Faction_UZ**>(engine::factions::Primary().Objects.Vector))[j];if(f&&f->AddPlayer==1&&f->Hidden!=1){WString name;Construct_Wide_From_UTF8_BP(&name,reinterpret_cast<const std::string*>(&f->Name));Create_Player_TR(self,&name,0,next,9,f->Name.c_str(),nullptr);++next;output->Last[-1]->Flag61=0;output->Last[-1]->Team=0xffffffff;game_stl::Tidy(&name);}}
  ::players::Rebuild_Index(self);return;
 }
}
REIMPL_REPLACE(0x1402926c0,leaf::Rebuild_Lobby_Players_UZ);
}

#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
namespace {
struct Market_Item_UZ {std::uint8_t Unknown00[0x98];String Texture;std::uint32_t Id;std::uint8_t UnknownBC[4];String Description;};
struct Market_Offer_UZ {Market_Item_UZ* Item;float Price;std::uint8_t Purchased;std::uint8_t Unknown0D[3];};
struct Market_UZ {std::uint8_t Unknown00[0x28e8];game_stl::Vector<Market_Offer_UZ> Offers;std::uint8_t Unknown2900[8];void* Active;};
UZ_OFF(Market_Item_UZ,Texture,0x98);UZ_OFF(Market_Item_UZ,Id,0xb8);UZ_OFF(Market_Item_UZ,Description,0xc0);UZ_OFF(Market_Offer_UZ,Item,0);UZ_OFF(Market_Offer_UZ,Price,8);UZ_OFF(Market_Offer_UZ,Purchased,0xc);static_assert(sizeof(Market_Offer_UZ)==0x10);UZ_OFF(Market_UZ,Offers,0x28e8);UZ_OFF(Market_UZ,Active,0x2908);
void Copy_String_Value_UZ(String* dest,const String* source){const auto size=source->Size;const auto* data=source->c_str();if(size<16){std::memcpy(dest->Buffer,data,16);dest->Capacity=15;}else{auto capacity=size|std::uint64_t{15};if(capacity>0x7fffffffffffffffULL)capacity=0x7fffffffffffffffULL;dest->Pointer=static_cast<char*>(game_stl::Allocate_Bytes(capacity+1));std::memmove(dest->Pointer,data,static_cast<std::size_t>(size+1));dest->Capacity=capacity;}dest->Size=size;}
void Gui_Set_Color_UZ(void* control,float* color){using Fn=void(*)(void*,float*);(*reinterpret_cast<Fn**>(control))[2](control,color);}
}
namespace leaf {
void Update_Black_Market_UZ(void* self){
 auto* market=static_cast<Market_UZ*>(self);
 // Category counts require a live binding. The base game has no market controls.
 if(!market->Active||!Control_UZ(0x33a)||!Control_UZ(0x346))return;
 auto count=static_cast<std::uint32_t>(Owned_Named_Category_Count(0x346));
 // GUI signatures from call sites 1403e5b34..1403e61b3: byte flags, text, texture and color slots.
 for(std::int32_t i=0;i<static_cast<std::int32_t>(count);++i){auto* icon=Control_UZ(0x346+i);if(!icon)continue;Gui_Flag_UZ(icon,16,1);Set_Pointer_Slot_RX(icon,reinterpret_cast<void*>(~std::uintptr_t{}),0);Gui_Flag_UZ(icon,15,1);auto* title=Control_UZ(0x34b+i);if(!title)continue;Gui_Flag_UZ(title,16,1);Gui_Text_UZ(title,nullptr,1,0);Gui_Flag_UZ(title,15,1);auto* price=Control_UZ(0x350+i);if(!price)continue;Gui_Flag_UZ(price,16,1);Gui_Text_UZ(price,nullptr,1,0);Gui_Flag_UZ(price,15,1);}
 const auto credits=static_cast<std::int32_t>(static_cast<Money_UZ*>(Current_Pointer(::players::Primary_Field<void>()))->Credits+0.5f);
 const auto offers=static_cast<std::uint32_t>(market->Offers.size());if(offers<count)count=offers;
 for(std::uint32_t i=0;i<count;++i){auto* item=market->Offers.First[i].Item;const auto index=leaf::Select_Int_58_Or_118_Entry(item,0);auto* icon=Control_UZ(index+0x345);item=market->Offers.First[i].Item;
  Gui_Texture_UZ(icon,item->Texture.Size?item->Texture.c_str():reimpl::at<const char>(0x140800888),0);Gui_Flag_UZ(icon,15,0);Set_Pointer_Slot_RX(icon,reinterpret_cast<void*>(static_cast<std::uintptr_t>(market->Offers.First[i].Item->Id)),0);Set_Pointer_Slot_RX(icon,reinterpret_cast<void*>(static_cast<std::intptr_t>(static_cast<std::int32_t>(i))),1);
  auto* title=Control_UZ(index+0x34a);WString name{};name.Capacity=7;String key;Copy_String_Value_UZ(&key,&market->Offers.First[i].Item->Description);Find_Or_Add_Localized_Text_UU(localization::Master_As<void>(),&key,&name,1);Gui_Text_UZ(title,&name,1,0);Gui_Flag_UZ(title,15,0);
  auto* price=static_cast<void*>(nullptr);WString amount{};amount.Capacity=7;
  if(!market->Offers.First[i].Purchased){price=Control_UZ(index+0x34f);const auto cost=static_cast<std::int32_t>(market->Offers.First[i].Price+0.5f);float color[4];
   if(credits<cost){Gui_Flag_UZ(icon,16,1);Color_From_Bytes_UZ(color,128,128,128,255);Gui_Set_Color_UZ(icon,color);Gui_Color_UZ(icon,128,128,128,255,1);Gui_Color_UZ(title,192,192,192,255,1);Gui_Color_UZ(price,192,192,192,255,1);}
   else{Gui_Color_UZ(icon,50,255,100,255,1);Gui_Color_UZ(title,255,255,255,255,1);Gui_Color_UZ(price,255,255,255,255,1);Gui_Flag_UZ(icon,16,0);Color_From_Bytes_UZ(color,255,255,255,255);Gui_Set_Color_UZ(icon,color);}
   Format_Wide_String_TZ(&amount,reimpl::at<const wchar_t>(0x14085cff0),cost);Gui_Text_UZ(price,&amount,1,0);Gui_Flag_UZ(price,15,0);Gui_Flag_UZ(price,16,0);Gui_Texture_UZ(price,nullptr,0);game_stl::Tidy(&amount);
  }else{Gui_Flag_UZ(icon,16,1);price=Control_UZ(index+0x34f);Find_Or_Add_Narrow_Localization_UR(localization::Master_As<void>(),reimpl::at<const char>(0x140868080),&amount);Gui_Text_UZ(price,&amount,1,0);Gui_Flag_UZ(price,15,0);Gui_Color_UZ(price,255,16,16,255,1);Gui_Color_UZ(title,192,192,192,255,1);game_stl::Tidy(&amount);}
  game_stl::Tidy(&key);game_stl::Tidy(&name);
 }
}
REIMPL_REPLACE(0x1403e5aa0,leaf::Update_Black_Market_UZ);
}

#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
namespace {
struct Signal_List_UZ {std::uint8_t Unknown00[0x10];void** First;void** Last;};
struct Signal_Owner_UZ {std::uint8_t Unknown00[0x30];std::uint8_t Listener[0x10];std::uint8_t Empty;std::uint8_t Unknown41[7];Signal_List_UZ* List;};
struct Signal_Source_UZ {std::uint8_t Unknown00[0x38];std::uint8_t Generator;};
struct Signal_Type_UZ {void* Vtable;Signal_Type_UZ* Parent;};
struct Signal_Object_UZ {std::uint8_t Unknown00[0x3a0];std::uint8_t Flags;};
UZ_OFF(Signal_List_UZ,First,0x10);UZ_OFF(Signal_List_UZ,Last,0x18);UZ_OFF(Signal_Owner_UZ,Listener,0x30);UZ_OFF(Signal_Owner_UZ,Empty,0x40);UZ_OFF(Signal_Owner_UZ,List,0x48);UZ_OFF(Signal_Source_UZ,Generator,0x38);UZ_OFF(Signal_Type_UZ,Parent,8);UZ_OFF(Signal_Object_UZ,Flags,0x3a0);
void Signal_Release_UZ(void* p){using Fn=void(*)(void*);(*reinterpret_cast<Fn**>(p))[1](p);}
}
namespace leaf {
void Remove_Object_Subscriptions_UZ(void* self,void* source){
 auto* owner=static_cast<Signal_Owner_UZ*>(self);auto* object=static_cast<Signal_Source_UZ*>(source);
 for(const std::uint32_t kind:{9u,10u,11u,16u,26u}){auto* manager=engine::signals::Get_Dispatcher();Find_Dword_Key_Or_Return_Self_JZ(manager,object?&object->Generator:nullptr,owner?owner->Listener:nullptr,kind);}
 if(!owner->List){owner->Empty=1;return;}
 for(std::int32_t i=0;i<static_cast<std::int32_t>(owner->List->Last-owner->List->First);++i){void* entry=owner->List->First[i];bool keep=false,erase=false;
  if(entry){
   // Signature from call site 1406adfd3: rcx receiver; full rax type-chain pointer.
   using TypeFn=Signal_Type_UZ*(*)(void*);auto* type=(*reinterpret_cast<TypeFn**>(entry))[4](entry);
   for(;type;type=type->Parent)if(engine::lua::Type_Matches(type,0x140a43b18)){
    auto unwrap=::engine::lua::Wrapped_Object_Value<Signal_Object_UZ*>;
    if(unwrap(entry)&&!(unwrap(entry)->Flags&2)){if(unwrap(entry)!=source)keep=true;else erase=true;}break;
   }
  }
  if(keep)continue;
  if(erase){void* result;Erase_Reference_Vector_OU(&owner->List->First,&result,owner->List->First+i);}
  else{auto* list=owner->List;auto** stop=list->Last;
   // Signatures from call sites 1406ae02b/03d/05b: rcx only, return ignored; smart reference slots 1/0.
   for(auto** next=list->First+i+1;next!=stop;++next){if(next[-1]!=*next){if(next[-1])Signal_Release_UZ(next[-1]);next[-1]=*next;if(*next){using Fn=void(*)(void*);(*reinterpret_cast<Fn**>(*next))[0](*next);}}}
   if(list->Last[-1])Signal_Release_UZ(list->Last[-1]);--list->Last;
  }
  --i;
 }
 if(owner->List->Last==owner->List->First){owner->Empty=1;Queue_Sole_Reference_UQ(&owner->List,0,0,0);if(owner->List){Signal_Release_UZ(owner->List);owner->List=nullptr;}}
}
REIMPL_REPLACE(0x1406ade90,leaf::Remove_Object_Subscriptions_UZ);
}

#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/core/debug.hpp"
#include <Windows.h>
namespace {
struct Broadcast_UZ {std::uint8_t Unknown00[0xd0];Internet_Player_UZ* Players;std::int32_t Count;std::uint8_t UnknownDC[0x54];HANDLE Mutex;const char* LockOwner;std::uint8_t Unknown140[0x78];void(*Added)(void*);void(*Removed)(void*);void(*Changed)(void*);};
UZ_OFF(Broadcast_UZ,Players,0xd0);UZ_OFF(Broadcast_UZ,Count,0xd8);UZ_OFF(Broadcast_UZ,Mutex,0x130);UZ_OFF(Broadcast_UZ,LockOwner,0x138);UZ_OFF(Broadcast_UZ,Added,0x1b8);UZ_OFF(Broadcast_UZ,Removed,0x1c0);UZ_OFF(Broadcast_UZ,Changed,0x1c8);
}
namespace leaf {
bool Handle_Player_Transition_UZ(void* self,void* input,std::int32_t state,const void* name,const void* description){
 auto* owner=static_cast<Broadcast_UZ*>(self);auto* player=static_cast<Internet_Player_UZ*>(input);auto* newName=static_cast<const WString*>(name);
 // Callback signatures from call sites 140335d8c/f0c/fc5/14033609c: rcx player; no consumed return.
 auto clear=[&](){player->ValueB8=0;Assign_Wide_Text_TC(&player->Password,L"",0);if(owner->Removed)owner->Removed(player);};
 auto change=[&](){player->ValueB8=1;Assign_Wide_String_TX(&player->Password,name);Assign_Wide_String_TX(&player->Description,description);};
 auto notify=[](void(*callback)(void*),void* row){if(callback)callback(row);};
 if(player->ValueB8==0){
  if(state==3){Remove_LAN_Player_UQ(self,input);return true;}
  if(state==1){change();player->FlagC6=1;notify(owner->Changed,player);}
  else if(state==2){player->ValueB8=2;Assign_Wide_String_TX(&player->Password,name);player->FlagC6=0;notify(owner->Added,player);}
  return false;
 }
 if(player->ValueB8==1){
  if(owner->Removed){
   if(WaitForSingleObject(owner->Mutex,10000)==0)owner->LockOwner="BroadcasterClass::Handle_Transition";
   else Debug_Printf("ThreadLockMutexClass -- %s failed to obtain mutex within 10 seconds (current owner is %s)\n","BroadcasterClass::Handle_Transition",owner->LockOwner?owner->LockOwner:"Unknown");
   for(std::int32_t i=0;i<owner->Count;++i){auto* row=owner->Players+i;if(row->ValueB8==2&&row->Password.Size==player->Password.Size&&std::memcmp(row->Password.c_str(),player->Password.c_str(),static_cast<std::size_t>(row->Password.Size*2))==0){row->ValueB8=0;Assign_Wide_Text_TC(&owner->Players[i].Password,L"",0);owner->Removed(owner->Players+i);}}
   const char* prior=owner->LockOwner;owner->LockOwner=nullptr;if(!ReleaseMutex(owner->Mutex))Debug_Printf("ReleaseMutex failed with error code %d - %s (mutex owner is %s)\n",GetLastError(),"RunDebugBuild",prior);
  }
  if(state==3)return true;
  if(state==0){clear();return false;}
  if(state==2){clear();player->ValueB8=2;if(&player->Password!=newName)Assign_Wide_Text_TC(&player->Password,newName->c_str(),newName->Size);player->FlagC6=0;notify(owner->Added,player);}
  return false;
 }
 if(player->ValueB8==2){if(state==3){Remove_LAN_Player_UQ(self,input);return true;}if(state==0){clear();}else if(state==1){clear();change();notify(owner->Changed,player);}}
 return false;
}
REIMPL_REPLACE(0x140335d00,leaf::Handle_Player_Transition_UZ);
}

#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
namespace {
struct Timer_Mode_UZ {void* Vtable;std::uint8_t Unknown08[0x28];void* Session;std::uint8_t Unknown38[0x60];std::uint8_t Active;};
struct Timer_Player_UZ {std::uint8_t Unknown00[0x68];void* Faction;};
struct Timer_Faction_UZ {std::uint8_t Unknown00[0x20d0];float LandColor[4];String LandText;std::uint8_t Unknown2100[0x9c];float SpaceColor[4];std::uint8_t Unknown21AC[4];String SpaceText;};
struct Timer_Output_UZ {std::uint8_t Unknown00[0x18];DynamicVectorClass<void*> Items;};
UZ_OFF(Timer_Mode_UZ,Session,0x30);UZ_OFF(Timer_Mode_UZ,Active,0x98);UZ_OFF(Timer_Player_UZ,Faction,0x68);UZ_OFF(Timer_Faction_UZ,LandColor,0x20d0);UZ_OFF(Timer_Faction_UZ,LandText,0x20e0);UZ_OFF(Timer_Faction_UZ,SpaceColor,0x219c);UZ_OFF(Timer_Faction_UZ,SpaceText,0x21b0);UZ_OFF(Timer_Output_UZ,Items,0x18);
std::uint8_t Timer_Predicate_UZ(void* p,std::size_t slot){using Fn=std::uint8_t(*)(void*);return (*reinterpret_cast<Fn**>(p))[slot](p);}
}
namespace leaf {
float Draw_Tactical_Timer_UZ(void* self,float y){
 auto mode=[](){return *engine::modes::Manager_Field<Timer_Mode_UZ*,0x38>();};auto* m=mode();
 // Signatures from 14003cea0/d0f8/d11b: rcx only, al predicate; session slots 6/7 likewise at cf22/cf5a.
 if(!m||!m->Active||!Timer_Predicate_UZ(m,30)||tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>())==1)return y;
 void* session=m->Session;if((+[](void* receiver) -> std::uint8_t { return static_cast<std::uint8_t>(::collision::Session_Has_Owner(receiver)); })(session)!=1)return y;
 auto* player=reimpl::original<Timer_Player_UZ*(*)(void*)>(0x140340060)(session);auto* faction=static_cast<Timer_Faction_UZ*>(player->Faction);
 WString text{};text.Capacity=7;float color[4];Float4_Set_One(color);String* key=nullptr;float* source=nullptr;
 if(Timer_Predicate_UZ(session,6)==1){source=faction->LandColor;key=&faction->LandText;}
 else if(Timer_Predicate_UZ(session,7)==1){source=faction->SpaceColor;key=&faction->SpaceText;}
 if(key){float copy[4];Copy_Float4(copy,source);std::memcpy(color,copy,16);auto* label=static_cast<WString*>(Find_Localized_Name_UQ(localization::Master_As<void>(),key,1));if(&text!=label)Assign_Wide_Text_TC(&text,label->c_str(),label->Size);}
 const float time=reimpl::original<float(*)(void*)>(0x140340030)(session);const auto whole=static_cast<std::int32_t>(time);
 // Two signed int32 fields need at most25bytes including separators and NUL.
 char buffer[32]{};Format_Narrow_Unbounded_Flagged_IY(buffer," %03d.%03d",whole,static_cast<std::int32_t>((time-static_cast<float>(whole))*1000.0f));
 String narrow{};narrow.Capacity=15;Assign_String_TA(&narrow,buffer,std::strlen(buffer));WString wide;Construct_Wide_From_UTF8_BP(&wide,reinterpret_cast<const std::string*>(&narrow));Append_Wide_UZ(&text,&wide);game_stl::Tidy(&wide);game_stl::Tidy(&narrow);
 float x=0;if(mode()){if(Timer_Predicate_UZ(mode(),31)==1)x=*engine::config::Game_Constants_Field<float,0x1234>();else if(mode()&&Timer_Predicate_UZ(mode(),30)==1)x=*engine::config::Game_Constants_Field<float,0x1228>();}
 void* draw=nullptr;if(auto* memory=game_stl::Game_New(0xc8)){float copy[4];Copy_Float4(copy,color);draw=Construct_Positioned_Draw_Text_TZ(memory,&text,x,y,copy,engine::ui::Gameplay_Font(1),0,1);}
 auto* out=static_cast<Timer_Output_UZ*>(self);auto capacity=static_cast<std::int32_t>(static_cast<std::uint32_t>(out->Items.VectorMax)*2)>>1;
 if(out->Items.ActiveCount>=capacity){auto growth=capacity/10;if(growth<10)growth=10;Resize_Pointer_Vector_BV(&out->Items,static_cast<std::uint32_t>(capacity+growth),0,1);}
 out->Items.Vector[out->Items.ActiveCount++]=draw;engine::ui::Append_UI_Primitive(engine::ui::Primary_UI_Scene<void*>(),draw);
 if(mode()){if(Timer_Predicate_UZ(mode(),31)==1)y+=*engine::config::Game_Constants_Field<float,0x123c>();else if(mode()&&Timer_Predicate_UZ(mode(),30)==1)y+=*engine::config::Game_Constants_Field<float,0x1230>();}
 game_stl::Tidy(&text);return y;
}
REIMPL_REPLACE(0x14003ce60,leaf::Draw_Tactical_Timer_UZ);
}

#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_ch/leaf_api_ch.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/render/model_hierarchy.hpp"
namespace {
template<class Fn> Fn Slot_UZ(void* p,std::size_t index){return (*reinterpret_cast<Fn**>(p))[index];}
struct Preview_Type_UZ {std::uint8_t Unknown00[0x140];WString Name;};
struct Preview_Object_UZ {std::uint8_t Unknown00[0x298];Preview_Type_UZ* Type;void* Model;};
struct Preview_Component_UZ {std::uint8_t Unknown00[0x28];void* Owner;};
struct Preview_Record_UZ {void* Object;WString Name;void* Texture;float Value;};
struct Preview_Model_UZ {std::uint8_t Unknown00[0xc4];std::uint32_t State;};
UZ_OFF(Preview_Type_UZ,Name,0x140);UZ_OFF(Preview_Object_UZ,Type,0x298);UZ_OFF(Preview_Object_UZ,Model,0x2a0);UZ_OFF(Preview_Component_UZ,Owner,0x28);UZ_OFF(Preview_Record_UZ,Object,0);UZ_OFF(Preview_Record_UZ,Name,8);UZ_OFF(Preview_Record_UZ,Texture,0x28);UZ_OFF(Preview_Record_UZ,Value,0x30);UZ_OFF(Preview_Model_UZ,State,0xc4);
void Preview_Retain_UZ(void* p){Slot_UZ<void(*)(void*)>(p,0)(p);}
}
namespace leaf {
void Create_Object_Preview_UZ(void* self,void* output){
 auto* obj=static_cast<Preview_Object_UZ*>(self);auto* result=static_cast<Preview_Record_UZ*>(output);auto* type=obj->Type;
 // Signatures from call sites ab92/ac10/ac90/ae91/afbb/afc7/b031: explicit rcx/edx or rdx, full pointer return where consumed.
 auto* component=Slot_UZ<Preview_Component_UZ*(*)(void*,std::uint32_t)>(self,2)(self,3);result->Object=self;
 if(&result->Name!=&type->Name)Assign_Wide_Text_TC(&result->Name,type->Name.c_str(),type->Name.Size);
 result->Value=reimpl::original<float(*)(void*,void*)>(0x1403f9610)(component,component->Owner);
 void* scene=nullptr;if(auto* memory=game_stl::Game_New(0x140)){scene=Construct_Rts_Scene_US(memory);if(scene)Preview_Retain_UZ(scene);}
 auto* model=Slot_UZ<void*(*)(void*,std::uint32_t)>(obj->Model,4)(obj->Model,0);if(model)Preview_Retain_UZ(model);
 Set_Model_Animation_State_RO(model,0,0,1,0,0,0,0);static_cast<Preview_Model_UZ*>(game::Get_Hierarchy_Model(model))->State=1;
 void* camera=nullptr;if(auto* memory=game_stl::Game_New(0x48)){camera=Construct_Camera_BT(memory);if(camera)Preview_Retain_UZ(camera);}
 float matrix[12];std::memcpy(matrix,Slot_UZ<const float*(*)(void*)>(model,7)(model),sizeof(matrix));
 const float radians=((0x1.921fb6p+1f)*2.0f)/360.0f;const float angle=radians*150.0f;
 const float sine=foundation::Sine(angle);const float cosine=foundation::Cosine(angle);
 for(std::size_t row=0;row<3;++row){const auto a=matrix[row*4],b=matrix[row*4+1];matrix[row*4]=a*cosine+b*sine;matrix[row*4+1]=b*cosine-a*sine;}
 float center[3]={matrix[3],matrix[7],matrix[11]};Slot_UZ<void(*)(void*,const float*)>(model,5)(model,matrix);
 float eye[3]={center[0]+0.0f,center[1]+35.5f,center[2]+15.0f};Translate_Camera_Local_BT(camera,eye);
 // Original stack region is 0x90 bytes; Look_At_Matrix writes a 48-byte matrix.
 float view[36];Look_At_Matrix_CH(view,eye,center,0);Copy_Block48_LS_Entry(camera,reinterpret_cast<const std::uint32_t*>(view));
 Set_Scene_Float_UZ(scene,0,0.5f,-1);Set_Scene_Float_UZ(scene,1,0,-1);Set_Scene_Float_UZ(scene,2,0,-1);
 float ambient[3]={0.05f,0.05f,0.07f};engine::graphics::Set_Game_Scene_Ambient(scene,ambient,-1);Set_Light_Direction_Angles_BW(scene,0,radians*-30.0f,radians*45.0f,-1);
 Slot_UZ<void(*)(void*,void*)>(scene,8)(scene,camera);Slot_UZ<void(*)(void*,void*)>(scene,5)(scene,model);
 if(reimpl::original<bool(*)(void*,void*,std::uint32_t,std::uint8_t,std::uint8_t)>(0x14013ce10)(*reimpl::at<void*>(0x140a62550),*reimpl::at<void*>(0x140a62388),1,1,1)){
  Slot_UZ<void(*)(void*,std::uint32_t)>(scene,10)(scene,0);End_Scene_RW();void* texture=reimpl::original<void*(*)(void*)>(0x14013d250)(*reimpl::at<void*>(0x140a62550));texture=Copy_Texture_For_Format_PS(texture,0);void* wrapped=nullptr;if(auto* memory=game_stl::Game_New(0x20))wrapped=TextureClass_Construct_OZ(memory,texture);
  if(result->Texture!=wrapped){if(result->Texture)Signal_Release_UZ(result->Texture);result->Texture=wrapped;if(wrapped)Preview_Retain_UZ(wrapped);}
 }
 // Smart reference slots 0/1: call-site signatures rcx only, return ignored (abfa/ac21/ac83/b088/b09a/b0a2/b0c8/b0d1).
 Signal_Release_UZ(scene);if(camera)Signal_Release_UZ(camera);Signal_Release_UZ(model);
}
REIMPL_REPLACE(0x14010ab40,leaf::Create_Object_Preview_UZ);
}

#include "game/leaf/leaf_kp/leaf_api_kp.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_tg/leaf_api_tg.hpp"
#include "game/leaf/leaf_tq/leaf_api_tq.hpp"
#include "game/leaf/leaf_tu/leaf_api_tu.hpp"
#include "game/statics/static_templates.hpp"
namespace {
struct Dialog_Node_UZ {Dialog_Node_UZ* Next;Dialog_Node_UZ* Prev;void* Value;};
struct Dialog_List_UZ {Dialog_Node_UZ* Head;std::uint64_t Size;};
struct Dialog_UZ {std::uint32_t Id;std::uint8_t Unknown04[4];String Name;WString Text;std::uint32_t Rectangle[4];std::uint8_t NamedRecord[0x60];float X,Y,Width,Height;Dialog_List_UZ Children;void* D8;std::uint8_t FlagE0;std::uint8_t UnknownE1[7];void* Context;std::uint8_t FlagF0;std::uint8_t UnknownF1[0xf];float Scale;std::uint32_t Position;std::uint8_t Unknown108[4];float Top,Left;std::uint8_t Unknown114[0x24];float Fade;};
struct Dialog_Manager_UZ {std::uint8_t Unknown00[0x80];Dialog_List_UZ Templates,Dialogs;std::uint8_t UnknownA0[0x1258];void(*Callback)();};
struct Dialog_Child_UZ {std::uint8_t Unknown00[0x34];std::int32_t X,Y;std::uint8_t Unknown3C[0x1c];String TextKey;};
struct Dialog_Event_UZ {std::uint32_t Kind,Value,Value08;std::uint8_t Flag;std::uint8_t Padding0D[3];std::uint64_t Value10;std::uint32_t Value18;std::uint8_t Padding1C[4];WString Text;};
UZ_OFF(Dialog_UZ,Id,0);UZ_OFF(Dialog_UZ,Name,8);UZ_OFF(Dialog_UZ,Text,0x28);UZ_OFF(Dialog_UZ,Rectangle,0x48);UZ_OFF(Dialog_UZ,NamedRecord,0x58);UZ_OFF(Dialog_UZ,X,0xb8);UZ_OFF(Dialog_UZ,Y,0xbc);UZ_OFF(Dialog_UZ,Width,0xc0);UZ_OFF(Dialog_UZ,Height,0xc4);UZ_OFF(Dialog_UZ,Children,0xc8);UZ_OFF(Dialog_UZ,D8,0xd8);UZ_OFF(Dialog_UZ,FlagE0,0xe0);UZ_OFF(Dialog_UZ,Context,0xe8);UZ_OFF(Dialog_UZ,FlagF0,0xf0);UZ_OFF(Dialog_UZ,Scale,0x100);UZ_OFF(Dialog_UZ,Position,0x104);UZ_OFF(Dialog_UZ,Top,0x10c);UZ_OFF(Dialog_UZ,Left,0x110);UZ_OFF(Dialog_UZ,Fade,0x138);UZ_OFF(Dialog_Manager_UZ,Templates,0x80);UZ_OFF(Dialog_Manager_UZ,Dialogs,0x90);UZ_OFF(Dialog_Manager_UZ,Callback,0x12f8);UZ_OFF(Dialog_Child_UZ,X,0x34);UZ_OFF(Dialog_Child_UZ,Y,0x38);UZ_OFF(Dialog_Child_UZ,TextKey,0x58);UZ_OFF(Dialog_Event_UZ,Kind,0);UZ_OFF(Dialog_Event_UZ,Text,0x20);static_assert(sizeof(Dialog_Event_UZ)==0x40);
void Append_Dialog_Node_UZ(Dialog_List_UZ* list,void* value){if(list->Size==0xaaaaaaaaaaaaaaaULL)throw std::length_error("list too long");auto* node=static_cast<Dialog_Node_UZ*>(game_stl::Game_New(0x18));node->Value=value;++list->Size;node->Prev=list->Head->Prev;node->Next=list->Head;list->Head->Prev=node;node->Prev->Next=node;}
}
namespace leaf {
std::uint32_t Create_Named_Dialog_UZ(void* self,const void* input,void* context,std::uint32_t position,std::uint8_t flag,float scale,std::uint8_t reverse){
 auto* manager=static_cast<Dialog_Manager_UZ*>(self);auto* name=static_cast<const String*>(input);if(!manager->Templates.Size)return 0xffffffff;

 Dialog_UZ* source=nullptr;for(auto* node=manager->Templates.Head->Next;node!=manager->Templates.Head;node=node->Next){auto* item=static_cast<Dialog_UZ*>(node->Value);if(_stricmp(item->Name.c_str(),name->c_str())==0){source=item;break;}}if(!source)return 0xffffffff;
 auto owned=engine::ui::Create_Dialog(self);auto* dialog=reinterpret_cast<Dialog_UZ*>(owned.get());
 dialog->Id=source->Id;if(&dialog->Name!=&source->Name)Assign_String_TA(&dialog->Name,source->Name.c_str(),source->Name.Size);if(&dialog->Text!=&source->Text)Assign_Wide_Text_TC(&dialog->Text,source->Text.c_str(),source->Text.Size);
 engine::ui::Assign_Dialog_Style(dialog->NamedRecord,source->NamedRecord);std::memcpy(dialog->Rectangle,source->Rectangle,16);dialog->X=source->X;dialog->Y=source->Y;dialog->Width=source->Width;dialog->Height=source->Height;
 dialog->Rectangle[2]=static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<float>(static_cast<std::int32_t>(dialog->Rectangle[2]))*scale));dialog->Height=scale*dialog->Height;dialog->Rectangle[3]=static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<float>(static_cast<std::int32_t>(dialog->Rectangle[3]))*scale));dialog->Width=scale*dialog->Width;dialog->Position=position;Resize_Dialog_Layout_TU(dialog,0);
 std::int32_t x=0,y=0;switch(position){
 case 1:dialog->X=dialog->Left+0.008f;dialog->Y=dialog->Top+0.006f;break;
 case 2:
  dialog->X=1.0f-dialog->Width;
  dialog->Y=dialog->Top;
  // Front-end templates place their button columns in the bottom third
  // of a 768-unit canvas, sometimes outside the declared frame rectangle.
  if(!engine::ui::Layout_Mode() && engine::ui::Reference_Height()!=768.f) {
   for(auto* node=source->Children.Head->Next;node!=source->Children.Head;node=node->Next) {
    if(static_cast<Dialog_Child_UZ*>(node->Value)->Y>=512) {
     dialog->Y+=1.f-768.f/engine::ui::Reference_Height();
     break;
    }
   }
  }
  break;
 case 3:dialog->X=dialog->Left+0.008f;dialog->Y=0.994f-dialog->Height;break;
 case 4:dialog->X=0.992f-dialog->Width;dialog->Y=0.994f-dialog->Height;break;
 case 5:dialog->X=(1.0f-dialog->Width)*0.5f;dialog->Y=(dialog->Top+0.006f)+0.02625f;break;
 case 6:dialog->X=(1.0f-dialog->Width)*0.5f;dialog->Y=0.994f-dialog->Height;break;
 case 7:dialog->X=dialog->Left+0.008f;dialog->Y=(1.0f-dialog->Height)*0.5f;break;
 case 8:dialog->X=0.992f-dialog->Width;dialog->Y=(1.0f-dialog->Height)*0.5f;break;
 case 9:{dialog->X=0;dialog->Y=0;float w=dialog->Width,h=dialog->Height;dialog->Width=1;dialog->Height=1;x=static_cast<std::int32_t>((1.0f-w)*engine::ui::Reference_Width()*.5f);y=static_cast<std::int32_t>((1.0f-h)*engine::ui::Reference_Height()*.5f);break;}
 default:dialog->X=(1.0f-dialog->Width)*0.5f;dialog->Y=(1.0f-dialog->Height)*0.5f;break;}
 const bool fitted=engine::ui::Fit_Loading_Dialog(*owned);
 dialog->FlagF0=flag;Rebuild_Dialog_Frame_TQ(dialog);
 for(auto* node=source->Children.Head->Next;node!=source->Children.Head;node=node->Next){
  // Signature from call site 1401c19ac: rcx only, full rax clone; 1401c1a14 passes rcx clone and rdx parent.
  auto* child=Slot_UZ<Dialog_Child_UZ*(*)(void*)>(node->Value,8)(node->Value);
  auto destroyChild=[](Dialog_Child_UZ* p){if(p)Slot_UZ<void*(*)(void*,std::uint32_t)>(p,0)(p,1);};
  std::unique_ptr<Dialog_Child_UZ,decltype(destroyChild)> childOwner(child,destroyChild);child->X+=x;child->Y+=y;engine::ui::Refresh_Dialog_Child(*owned,child,fitted,0);Append_Dialog_Node_UZ(&dialog->Children,child);childOwner.release();Slot_UZ<void(*)(void*,void*)>(child,6)(child,dialog);
 }
 if (std::strcmp(name->c_str(),"IDD_MAIN_OPTIONS_DIALOG") == 0 ||
     std::strcmp(name->c_str(),"IDD_IN_GAME_OPTIONS_DIALOG") == 0)
     engine::ui::enhancements::Add_Button(*owned);
 dialog->D8=nullptr;dialog->FlagE0=0;dialog->Context=context;dialog->Scale=scale;dialog->FlagF0=flag;Append_Dialog_Node_UZ(&manager->Dialogs,dialog);owned.release();
 dialog=static_cast<Dialog_UZ*>(engine::ui::Find_Open_Dialog(self,input));if(!dialog)return 0xffffffff;
 for(auto* node=dialog->Children.Head->Next;node!=dialog->Children.Head;node=node->Next){auto* child=static_cast<Dialog_Child_UZ*>(node->Value);
  // Signatures from call sites 1401c1ada (rcx), 1401c1b11/b49 (rcx,rdx); returns unused.
  Slot_UZ<void(*)(void*)>(child,9)(child);WString text{};text.Capacity=7;if(child->TextKey.Size){Find_Or_Add_Wide_Localization_UR(localization::Master_As<void>(),&child->TextKey,&text);Slot_UZ<void(*)(void*,void*)>(child,20)(child,&text);}
  Dialog_Event_UZ event{};event.Kind=14;event.Text.Capacity=7;Slot_UZ<void(*)(void*,void*)>(child,14)(child,&event);event.Kind=0xffffffff;event.Value=0;event.Value08=0;event.Flag=0;event.Value10=0;event.Value18=0;event.Text.Size=0;(event.Text.Capacity>=8?event.Text.Pointer:event.Text.Buffer)[0]=0;game_stl::Tidy(&event.Text);game_stl::Tidy(&text);
 }
 float point[2]={0,0};Dispatch_Window_Input_TG(dialog,14,point,0,0);
 void* cursor=engine::input::Get_Cursor_Manager();Select_Cursor_PO(cursor,0,0);dialog->Fade=reverse?-1.0f:1.0f;Update_Dialog_Fade_OQ(dialog);
 // Signature from call site 1401c1cdb: no defined argument registers remain after fade update; return ignored.
 if(manager->Callback)manager->Callback();return dialog->Id;
}
REIMPL_REPLACE(0x1401c1570,leaf::Create_Named_Dialog_UZ);
}

#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
namespace {
// Named override record, copied field by field at 1400cef39..1400cef7f.
struct Network_Style_UZ {WString Text;std::uint64_t Value20;std::uint32_t Value28;float First[4],Second[4];std::uint8_t Flag4C,Flag4D,Padding4E[2];std::uint32_t Value50,Value54;};
struct Network_Faction_UZ {std::uint8_t Unknown00[0x68];WString Name;};
UZ_OFF(Network_Style_UZ,Text,0);UZ_OFF(Network_Style_UZ,Value20,0x20);UZ_OFF(Network_Style_UZ,Value28,0x28);UZ_OFF(Network_Style_UZ,First,0x2c);UZ_OFF(Network_Style_UZ,Second,0x3c);UZ_OFF(Network_Style_UZ,Flag4C,0x4c);UZ_OFF(Network_Style_UZ,Flag4D,0x4d);UZ_OFF(Network_Style_UZ,Value50,0x50);UZ_OFF(Network_Style_UZ,Value54,0x54);UZ_OFF(Network_Faction_UZ,Name,0x68);
String Network_Key_UZ(const char* text,std::size_t size=0){String result{};result.Capacity=15;leaf::Assign_String_TA(&result,text,size?size:std::strlen(text));return result;}
}
namespace leaf {
void Populate_Network_Options_UZ(){
 const auto port=network_profile::Global().InternetPort;auto* localized=static_cast<WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_DEFAULT_VALUE"));WString value;Copy_Construct_WString(&value,localized);
 auto gui=[](){return engine::ui::Primary_GUI_Field<void,0>();};auto id=[](){return *reimpl::at<std::int32_t>(0x140a11b38);};
 auto check=[&](const char* key,std::uint8_t flag){auto text=Network_Key_UZ(key);Dispatch_Gadget_Flag22_BS(gui(),id(),reinterpret_cast<std::string*>(&text),flag);game_stl::Tidy(&text);};
 if(port!=net::Packet_Port()){wchar_t number[128];Format_Wide_Counted_IY(number,128,L"%d",static_cast<std::uint32_t>(port));Assign_Wide_Text_TC(&value,number,std::wcslen(number));check("IDC_CHECK_USE_DEFAULT_PORT",0);}else check("IDC_CHECK_USE_DEFAULT_PORT",1);
 auto key=Network_Key_UZ("IDC_NETWORK_PORT_NUMBER");Set_Named_Control_Text_UC(gui(),id(),&key,&value);game_stl::Tidy(&key);
 check("IDC_ALLOW_NAT_NEGOTIATION",network_profile::Global().AllowNAT);key=Network_Key_UZ("IDC_DIALOG_CLOSE_BUTTON");Set_Gadget_Visible_NY(gui(),id(),reinterpret_cast<std::string*>(&key),0);game_stl::Tidy(&key);
 check("IDC_ALLOW_WINDOWS_FIREWALL_BYPASS",network_profile::Global().AllowWindowsFirewall);check("IDC_ALLOW_UPNP",network_profile::Global().AllowUPnP);
 // Control keys use the exact compiled character counts.
 auto control=[](const char* name){return Network_Key_UZ(name,std::strlen(name));};
 key=control("IDC_NETWORK_QUICKMATCH_DEFAULT");auto* source=static_cast<Network_Style_UZ*>(Find_Override_Record_KW(gui(),static_cast<std::uint32_t>(id()),&key,12));Network_Style_UZ style;Copy_Construct_WString(&style.Text,&source->Text);style.Value20=source->Value20;style.Value28=source->Value28;Copy_Float4(style.First,source->First);Copy_Float4(style.Second,source->Second);style.Flag4C=source->Flag4C;style.Flag4D=source->Flag4D;style.Value50=source->Value50;style.Value54=source->Value54;game_stl::Tidy(&key);
 auto clear=[&](const char* name){auto text=control(name);engine::ui::Clear_Named_Combobox_Items(gui(),id(),&text);game_stl::Tidy(&text);};
 auto select=[&](const char* name,std::uint32_t index){auto text=control(name);engine::ui::Select_Named_Combobox_Item(gui(),id(),&text,index);game_stl::Tidy(&text);};
 auto add=[&](const char* name,const char* label,std::uint32_t index,std::uint8_t flag){auto text=control(name);void* display=Find_Localized_Text_UP(localization::Master_As<void>(),label);engine::ui::Add_Named_Combobox_Item(gui(),id(),&text,display,index,style.First,style.Second,0,flag);game_stl::Tidy(&text);};
 clear("IDC_NETWORK_QUICKMATCH_DEFAULT");add("IDC_NETWORK_QUICKMATCH_DEFAULT",reimpl::at<const char>(0x140816020),0,1);add("IDC_NETWORK_QUICKMATCH_DEFAULT",reimpl::at<const char>(0x140816040),1,1);add("IDC_NETWORK_QUICKMATCH_DEFAULT",reimpl::at<const char>(0x140816060),2,1);select("IDC_NETWORK_QUICKMATCH_DEFAULT",network_profile::Global().QuickMatchDefault);
 clear("IDC_INTERNET_PREFERRED_QUICKMATCH_FACTION");add("IDC_INTERNET_PREFERRED_QUICKMATCH_FACTION",reimpl::at<const char>(0x1408160b0),0,1);
 for(std::int32_t i=0;i<engine::factions::Primary().Objects.ActiveCount;){auto* faction=static_cast<Network_Faction_UZ*>(Find_Faction_UZ(static_cast<std::uint32_t>(i)));if(!faction)break;WString display{};display.Capacity=7;Assign_Wide_Text_TC(&display,faction->Name.c_str(),std::wcslen(faction->Name.c_str()));key=control("IDC_INTERNET_PREFERRED_QUICKMATCH_FACTION");++i;engine::ui::Add_Named_Combobox_Item(gui(),id(),&key,&display,static_cast<std::uint32_t>(i),style.First,style.Second,0,1);game_stl::Tidy(&key);game_stl::Tidy(&display);}
 select("IDC_INTERNET_PREFERRED_QUICKMATCH_FACTION",network_profile::Global().QuickmatchFaction);clear("IDC_INTERNET_CONNECTION_SPEED_COMBO");add("IDC_INTERNET_CONNECTION_SPEED_COMBO",reimpl::at<const char>(0x1408160f8),0,1);add("IDC_INTERNET_CONNECTION_SPEED_COMBO",reimpl::at<const char>(0x140816120),1,1);select("IDC_INTERNET_CONNECTION_SPEED_COMBO",network_profile::Global().ConnectionSpeed);
 auto locale=static_cast<std::int32_t>(network_profile::Global().LobbyLocale);if(locale==-1){locale=localization::Region_As<std::int32_t>();network_profile::Global().LobbyLocale=locale;network_profile::Global().Save();}
 clear("IDC_INTERNET_PREFERRED_LOCALE");for(std::uint32_t i=0;i<9;++i)add("IDC_INTERNET_PREFERRED_LOCALE",reimpl::at<const char*>(0x140a13ee0)[i],i,0);select("IDC_INTERNET_PREFERRED_LOCALE",static_cast<std::uint32_t>(locale));game_stl::Tidy(&style.Text);game_stl::Tidy(&value);
}
REIMPL_REPLACE(0x1400ce980,leaf::Populate_Network_Options_UZ);
}

#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include <new>
namespace {
struct Config_Event_UZ {void* Vtable;std::uint8_t Unknown08[8];Config_Event_UZ* Next;Config_Event_UZ* Prev;};
struct Config_UZ {std::uint8_t Unknown00[0x28];Config_Event_UZ* First;Config_Event_UZ* Last;std::int32_t Count;std::uint8_t Unknown3C[0x4c];DynamicVectorClass<std::int32_t> Array88,ArrayA0;std::uint32_t State;std::uint8_t FlagBC;std::uint8_t UnknownBD[3];String Name,PartialName;std::uint8_t Unknown100[0x20];std::uint32_t Value120,Value124;std::uint8_t Unknown128[0x20];std::uint32_t Value148;std::uint8_t Unknown14C[4];DynamicVectorClass<Internet_Player_UZ> Players;std::uint8_t Flag168;};
struct Config_Packet_UZ {std::uint8_t Unknown00[0x74];std::int32_t Length;std::uint8_t Unknown78[0x30];void* Buffer;std::uint8_t UnknownB0[8];};
struct Config_Render_UZ {std::uint32_t Values[9];};
UZ_OFF(Config_UZ,First,0x28);UZ_OFF(Config_UZ,Last,0x30);UZ_OFF(Config_UZ,Count,0x38);UZ_OFF(Config_UZ,Array88,0x88);UZ_OFF(Config_UZ,ArrayA0,0xa0);UZ_OFF(Config_UZ,State,0xb8);UZ_OFF(Config_UZ,FlagBC,0xbc);UZ_OFF(Config_UZ,Name,0xc0);UZ_OFF(Config_UZ,PartialName,0xe0);UZ_OFF(Config_UZ,Value120,0x120);UZ_OFF(Config_UZ,Value124,0x124);UZ_OFF(Config_UZ,Value148,0x148);UZ_OFF(Config_UZ,Players,0x150);UZ_OFF(Config_UZ,Flag168,0x168);UZ_OFF(Config_Event_UZ,Next,0x10);UZ_OFF(Config_Event_UZ,Prev,0x18);UZ_OFF(Config_Packet_UZ,Length,0x74);UZ_OFF(Config_Packet_UZ,Buffer,0xa8);static_assert(sizeof(Config_Packet_UZ)==0xb8);static_assert(sizeof(Config_Render_UZ)==0x24);
void Resize_Config_Array_UZ(DynamicVectorClass<std::int32_t>* array,std::int32_t count){
 if(!count)return;auto* old=array->Vector;std::int32_t* replacement=nullptr;const auto bytes=static_cast<std::uint64_t>(static_cast<std::int64_t>(count))*4;
 if(array->IsAllocated){if(old)replacement=static_cast<std::int32_t*>(HeapReAlloc(GetProcessHeap(),0,old,static_cast<SIZE_T>(bytes)));else replacement=static_cast<std::int32_t*>(HeapAlloc(GetProcessHeap(),0,static_cast<SIZE_T>(bytes)));}
 else{const auto size=static_cast<std::uint64_t>(static_cast<std::int64_t>(count));const auto allocation=size>UINT64_MAX/4?UINT64_MAX:size*4;replacement=reimpl::original<std::int32_t*(*)(std::uint64_t)>(0x140769c9c)(allocation);
  if(old){auto copy=array->VectorMax;if(count<copy)copy=count;for(std::int32_t i=0;i<copy;++i)replacement[i]=array->Vector[i];reimpl::original<void(*)(void*,std::uint64_t)>(0x140769c94)(array->Vector,0);}
 }
 array->Vector=replacement;if(!old)array->ActiveCount=0;else if(count<array->ActiveCount)array->ActiveCount=count;array->VectorMax=count;
}
}
namespace leaf {
std::uint8_t Read_Configuration_UZ(void* self,const void* filename,std::uint8_t namesOnly,std::uint8_t valueOnly){
 auto* config=static_cast<Config_UZ*>(self);alignas(FileClass) std::uint8_t fileMemory[0x90];auto* file=::new(fileMemory) FileClass(*static_cast<const std::string*>(filename));bool foundValue=false;std::uint8_t success=1;
 if(!namesOnly&&!valueOnly){config->Flag168=0;config->Value120=0;config->State=0;config->FlagBC=0;
  // Signature from call site 1402c12ea: rcx only, return ignored (queue reset slot 0).
  Slot_UZ<void(*)(void*)>(self,0)(self);
 }
 String name{};name.Capacity=15;std::uint32_t value=0;
 if(file->FileClass::Open(0,false)){
  auto* readerMemory=game_stl::Game_New(0x38);auto* reader=readerMemory?::new(readerMemory) ChunkReaderClass(file):nullptr;
  while(reader->Open_Chunk()){
   if(reader->Cur_Chunk_Id()==0){while(reader->Open_Chunk()){
    if((namesOnly&&reader->Cur_Chunk_Id()!=0x32)||(valueOnly&&reader->Cur_Chunk_Id()!=0x32)){reader->Close_Chunk();continue;}
    auto chunk=reader->Cur_Chunk_Id();
    if(chunk==0x32){std::int32_t index=-1;if(!namesOnly&&!valueOnly&&config->Players.Vector){if(config->Players.IsAllocated)HeapFree(GetProcessHeap(),0,config->Players.Vector);else Delete_Internet_Player_PC(config->Players.Vector,3);config->Players.VectorMax=0;config->Players.Vector=nullptr;config->Players.ActiveCount=0;}
     Config_Render_UZ render;Snapshot_Render_Selection_BX(&render);
     while(reader->Open_Micro_Chunk()){
      if((namesOnly&&reader->Cur_Micro_Chunk_Id()!=100)||(valueOnly&&reader->Cur_Micro_Chunk_Id()!=0x75)){reader->Close_Micro_Chunk();continue;}
      if(valueOnly)foundValue=true;void* target=nullptr;std::int32_t bytes=4;
      switch(reader->Cur_Micro_Chunk_Id()){
      case 100:reader->Read_String(reinterpret_cast<std::string*>(&name),nullptr);break;
      case 0x65:target=&config->Value148;break;
      case 0x66:++index;Resize_Internet_Players_UP(&config->Players,index+1,1,1);reader->Read_WString(reinterpret_cast<std::wstring*>(&config->Players.Vector[index].Name),nullptr);break;
      case 0x67:target=&config->Players.Vector[index].Value60;break;
      case 0x68:target=&config->Players.Vector[index].LocalAddress;bytes=8;break;
      case 0x69:target=&config->Players.Vector[index].RemoteAddress;bytes=8;break;
      case 0x6a:target=&config->Players.Vector[index].Local;bytes=1;break;
      case 0x6b:target=&config->Players.Vector[index].FlagC4;bytes=1;break;
      case 0x6c:target=&config->Players.Vector[index].Faction;break;
      case 0x6d:target=&config->Players.Vector[index].Color;break;
      case 0x6e:target=&config->Players.Vector[index].AI;bytes=1;break;
      case 0x6f:target=&config->Players.Vector[index].FlagC2;bytes=1;break;
      case 0x70:target=&config->Players.Vector[index].Slot;break;
      case 0x71:target=&config->Players.Vector[index].FlagC1;bytes=1;break;
      case 0x72:target=&config->Players.Vector[index].Value9C;break;
      case 0x73:target=&config->Players.Vector[index].Rank;break;
      case 0x74:target=&config->Flag168;bytes=1;break;
      case 0x75:target=&value;break;
      case 0x76:target=&render;bytes=0x24;break;
      case 0x77:target=&config->Players.Vector[index].Team;break;
      default:break;
      }
      if(target)reader->Read(target,bytes,nullptr);reader->Close_Micro_Chunk();
     }
     std::memcpy(engine::modes::Manager_Field<Config_Render_UZ,0xbc>(),&render,0x24);
    }else if(chunk==0x33){while(reader->Open_Chunk()){
      if(reader->Cur_Chunk_Id()==0x97){const auto bytes=reader->Cur_Chunk_Length();Config_Packet_UZ packet;Construct_Packet_KQ(&packet,static_cast<std::int32_t>(bytes+8),nullptr);success&=static_cast<std::uint8_t>(reader->Read(packet.Buffer,static_cast<std::int32_t>(bytes),nullptr));packet.Length=static_cast<std::int32_t>(bytes);std::uint32_t type=0xffffffff;success&=static_cast<std::uint8_t>(events::Read_Event_Type(reinterpret_cast<BitStreamClass*>(&packet),&type));
       if(success&&type<0x3b){auto* event=static_cast<Config_Event_UZ*>(Create_Event_By_Type_OZ(nullptr,static_cast<std::int32_t>(type)));
        // Signature from call site 1402c1879: rcx event, rdx packet, al result; slot 0 at 18b2 retains.
        if(event&&Slot_UZ<bool(*)(void*,void*)>(event,6)(event,&packet)){auto* last=config->Last;if(last){last->Next=event;last=config->Last;}event->Prev=last;event->Next=nullptr;config->Last=event;if(!config->First)config->First=event;++config->Count;Preview_Retain_UZ(event);}
       }Destroy_Packet_LT(&packet);
      }reader->Close_Chunk();
     }
    }else if(chunk==0x34||chunk==0x35){std::int32_t count=0;success&=static_cast<std::uint8_t>(reader->Read(&count,4,nullptr));auto* array=chunk==0x34?&config->Array88:&config->ArrayA0;array->ActiveCount=0;
     if(count){Resize_Config_Array_UZ(array,count);success&=static_cast<std::uint8_t>(reader->Read(array->Vector,static_cast<std::int32_t>(static_cast<std::uint32_t>(count)*4),nullptr));array->ActiveCount=count;}
    }
    reader->Close_Chunk();if((namesOnly&&name.Size)||(valueOnly&&foundValue))break;
   }}
   reader->Close_Chunk();
  }
  file->FileClass::Close();
 }
 auto* destination=namesOnly?&config->PartialName:&config->Name;if(destination!=&name)Assign_String_TA(destination,name.c_str(),name.Size);if(valueOnly)config->Value124=value;else config->Value120=value;game_stl::Tidy(&name);file->FileClass::~FileClass();return success;
}
REIMPL_REPLACE(0x1402c1270,leaf::Read_Configuration_UZ);
}

#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_jm/leaf_api_jm.hpp"
#include "game/leaf/leaf_kn/leaf_api_kn.hpp"
#include "game/leaf/leaf_nb/leaf_api_nb.hpp"
#include "game/leaf/leaf_nr/leaf_api_nr.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_px/leaf_api_px.hpp"
#include "game/leaf/leaf_si/leaf_api_si.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_tt/leaf_api_tt.hpp"
#include "game/leaf/leaf_ts/leaf_api_ts.hpp"
#include <intrin.h>
namespace {
struct Collision_Path_Point_UZ {float Position[3];std::uint8_t Unknown0C[0x28];};
struct Collision_Path_UZ {Collision_Path_Point_UZ* First;Collision_Path_Point_UZ* Last;Collision_Path_Point_UZ* End;};
struct Collision_Movement_UZ {std::uint8_t Unknown00[0x200];Collision_Path_UZ Path;std::uint8_t Unknown218[0x5c];std::int8_t CollisionDelay,PathDelay;};
struct Collision_Type_UZ {std::uint8_t Unknown00[0x74];std::uint8_t CheckDisabled;std::uint8_t Unknown75[0x1627];std::int32_t Kind;};
struct Collision_Link_UZ {void* Unknown;void* First;void* Second;};
struct Collision_Object_UZ {std::uint8_t Unknown00[0x18];std::uint8_t ListMember[8];std::uint8_t Unknown20[0x30];std::int32_t Id;std::uint8_t Unknown54[4];std::int32_t OwnerId;std::uint8_t Unknown5C[0x1c];float X,Y;std::uint8_t Unknown80[0x28];Collision_Movement_UZ* Movement;std::uint8_t UnknownB0[0xa0];Collision_Link_UZ* Link;std::uint8_t Unknown158[0x140];Collision_Type_UZ* Type;std::uint8_t Unknown2A0[0x107];std::uint8_t Disabled;};
struct Collision_Node_UZ {Collision_Node_UZ* Next;Collision_Node_UZ* Prev;std::int32_t Key;std::uint8_t Unknown14[4];game_stl::Vector<std::uint32_t> Exclusions;};
struct Collision_Bucket_UZ {Collision_Node_UZ* First;Collision_Node_UZ* Last;};
struct Collision_List_Node_UZ {std::uint8_t Unknown00[8];Collision_List_Node_UZ* Next;Collision_List_Node_UZ* Prev;void* Member;};
struct Collision_List_UZ {std::uint8_t Unknown00[8];Collision_List_Node_UZ Sentinel;};
struct Collision_Line_UZ {void* Line;void* Scene;void* Model;std::uint8_t Added;std::uint8_t Unknown19[7];};
struct Collision_System_UZ {std::uint8_t Unknown00[0x80];Collision_Node_UZ* Head;std::uint8_t Unknown88[8];Collision_Bucket_UZ* Buckets;std::uint8_t Unknown98[0x10];std::uint64_t Mask;std::uint8_t UnknownB0[8];std::int32_t Count;std::uint8_t UnknownBC[4];game_stl::Vector<Collision_Line_UZ*> Lines;Collision_List_UZ* Objects;};
struct Collision_Mode_UZ {std::uint8_t Unknown00[0x338];void* Terrain;};
UZ_OFF(Collision_Path_Point_UZ,Position,0);static_assert(sizeof(Collision_Path_Point_UZ)==0x34);UZ_OFF(Collision_Path_UZ,First,0);UZ_OFF(Collision_Path_UZ,Last,8);UZ_OFF(Collision_Movement_UZ,Path,0x200);UZ_OFF(Collision_Movement_UZ,CollisionDelay,0x274);UZ_OFF(Collision_Movement_UZ,PathDelay,0x275);UZ_OFF(Collision_Type_UZ,CheckDisabled,0x74);UZ_OFF(Collision_Type_UZ,Kind,0x169c);UZ_OFF(Collision_Object_UZ,ListMember,0x18);UZ_OFF(Collision_Object_UZ,Id,0x50);UZ_OFF(Collision_Object_UZ,OwnerId,0x58);UZ_OFF(Collision_Object_UZ,X,0x78);UZ_OFF(Collision_Object_UZ,Y,0x7c);UZ_OFF(Collision_Object_UZ,Movement,0xa8);UZ_OFF(Collision_Object_UZ,Link,0x150);UZ_OFF(Collision_Object_UZ,Type,0x298);UZ_OFF(Collision_Object_UZ,Disabled,0x3a7);UZ_OFF(Collision_Link_UZ,First,8);UZ_OFF(Collision_Link_UZ,Second,0x10);UZ_OFF(Collision_Node_UZ,Prev,8);UZ_OFF(Collision_Node_UZ,Key,0x10);UZ_OFF(Collision_Node_UZ,Exclusions,0x18);UZ_OFF(Collision_Bucket_UZ,First,0);UZ_OFF(Collision_Bucket_UZ,Last,8);UZ_OFF(Collision_List_UZ,Sentinel,8);UZ_OFF(Collision_List_Node_UZ,Next,8);UZ_OFF(Collision_List_Node_UZ,Prev,0x10);UZ_OFF(Collision_List_Node_UZ,Member,0x18);UZ_OFF(Collision_Line_UZ,Line,0);UZ_OFF(Collision_Line_UZ,Scene,8);UZ_OFF(Collision_Line_UZ,Model,0x10);UZ_OFF(Collision_Line_UZ,Added,0x18);UZ_OFF(Collision_System_UZ,Head,0x80);UZ_OFF(Collision_System_UZ,Buckets,0x90);UZ_OFF(Collision_System_UZ,Mask,0xa8);UZ_OFF(Collision_System_UZ,Count,0xb8);UZ_OFF(Collision_System_UZ,Lines,0xc0);UZ_OFF(Collision_System_UZ,Objects,0xd8);UZ_OFF(Collision_Mode_UZ,Terrain,0x338);
void* Movement_Component_UZ(void* object){return Slot_UZ<void*(*)(void*,std::uint32_t)>(object,2)(object,1);}
bool Movement_Active_UZ(void* component){return Timer_Predicate_UZ(component,53)!=0||Timer_Predicate_UZ(component,54)!=0;}
bool Collision_Disabled_UZ(Collision_Object_UZ* object){if(!object->Type->CheckDisabled)return false;void* component=Movement_Component_UZ(object);return component&&Timer_Predicate_UZ(component,72)!=0;}
void Assign_Collision_Ref_UZ(void** destination,void* value){if(*destination!=value){if(*destination)Signal_Release_UZ(*destination);*destination=value;if(value)Preview_Retain_UZ(value);}}
void Draw_Collision_Path_UZ(Collision_System_UZ* system,Collision_Object_UZ* object){
 auto* mode=*engine::modes::Manager_Field<Collision_Mode_UZ*,0x38>();auto* movement=object->Movement;if(!movement)return;auto* path=&movement->Path;
 if(Slot_UZ<std::int32_t(*)(void*)>(mode,28)(mode)!=1||!mode->Terrain)return;void* terrain=mode->Terrain;void* scene=Slot_UZ<void*(*)(void*)>(mode,32)(mode);float color[4];Color_From_Bytes_UZ(color,255,0,0,255);
 for(std::uint32_t i=1;i<static_cast<std::uint32_t>(path->Last-path->First);++i){float start[3];std::memcpy(start,leaf::Get_Entry_Clamped(path,i-1),12);auto* end=static_cast<float*>(leaf::Get_Entry_Clamped(path,i));float difference[3]={end[0]-start[0],end[1]-start[1],end[2]-start[2]};leaf::Normalize_Vector3_Fast_BP(difference);
  const float dx=start[0]-end[0],dy=start[1]-end[1],dz=start[2]-end[2];const float length=foundation::Square_Root((dy*dy+dx*dx)+dz*dz);
  if(!(length>0))continue;float distance=0;
  do{const float step=distance+20.0f;const float next=step<length?step:length;float first[3]={start[0]+difference[0]*distance,start[1]+difference[1]*distance,start[2]+difference[2]*distance};float second[3]={start[0]+difference[0]*next,start[1]+difference[1]*next,start[2]+difference[2]*next};first[2]=leaf::Terrain_Bilinear_Height_CE(terrain,first[0],first[1])+1.0f;second[2]=leaf::Terrain_Bilinear_Height_CE(terrain,second[0],second[1])+1.0f;
   auto* line=static_cast<Collision_Line_UZ*>(game_stl::Game_New(0x20));if(line){line->Line=nullptr;line->Model=nullptr;line->Added=0;line->Scene=nullptr;void* render=nullptr;if(auto* memory=game_stl::Game_New(0x990))render=leaf::Construct_Line_Sub_NB(memory,0);Assign_Collision_Ref_UZ(&line->Line,render);}
   void* oldScene=line->Scene;if(oldScene&&oldScene!=scene&&line->Model)Slot_UZ<void(*)(void*,void*)>(oldScene,6)(oldScene,line->Model);line->Scene=scene;
   if(leaf::Create_Line_SI(line->Line,first,second,engine::config::Game_Constants_Field<String,0x70>()->c_str(),color,2.0f,nullptr,1)&&(!line->Added||oldScene!=line->Scene)){
    line->Added=1;void* model=nullptr;if(auto* memory=game_stl::Game_New(0x150))model=leaf::ModelClass_Construct_RO(memory);Assign_Collision_Ref_UZ(&line->Model,model);auto set=engine::graphics::Set_Model_Renderable;set(line->Model,nullptr);set(line->Model,line->Line);Slot_UZ<void(*)(void*,void*)>(line->Scene,5)(line->Scene,line->Model);
   }
   if(system->Lines.Last==system->Lines.End)leaf::Insert_Qword_Vector_TB(&system->Lines,system->Lines.Last,reinterpret_cast<const std::uint64_t*>(&line));else *system->Lines.Last++=line;distance=next;
  }while(distance<length);
 }

}
}
namespace leaf {
void Update_Object_Collisions_UZ(void* self){
 auto* system=static_cast<Collision_System_UZ*>(self);auto mode=[](){return *engine::modes::Manager_Field<void*,0x38>();};
 // Signatures from call sites 140508194/388/3b2/949: rcx only, pointer/int32/pointer/pointer results.
 if(!Slot_UZ<void*(*)(void*)>(mode(),69)(mode()))return;
 engine::modes::Collision_Scratch<Collision_Object_UZ*> scratch;
 auto* nearby=&scratch.Values;
 Clear_Collision_Attachments_PN(self);auto* sentinel=&system->Objects->Sentinel;
 for(auto* node=sentinel->Next;node!=sentinel;node=node->Next){auto* object=node->Member?reinterpret_cast<Collision_Object_UZ*>(static_cast<std::uint8_t*>(node->Member)-offsetof(Collision_Object_UZ,ListMember)):nullptr;
  if(!object)continue;auto* movement=object->Movement;if(!movement||!object->Type||Collision_Disabled_UZ(object))continue;
  bool rebuilt=false;if(movement->PathDelay<1){Build_Movement_Preview_TT(object,&movement->Path,0);movement->PathDelay=*engine::config::Game_Constants_Field<std::int8_t,0x14ac>();rebuilt=true;}else{--movement->PathDelay;Advance_Movement_Path_UC(object);}
  if(engine::modes::Draw_Collision_Paths)Draw_Collision_Path_UZ(system,object);
  if(movement->CollisionDelay>0&&!rebuilt){--movement->CollisionDelay;continue;}movement->CollisionDelay=*engine::config::Game_Constants_Field<std::int8_t,0x14a8>();
  void* component=Movement_Component_UZ(object);if(!component)continue;const auto id=object->Id;const bool moving=Movement_Active_UZ(component);
  const auto value=(static_cast<std::uint32_t>(id)^0xdeadbeefu)&0x7fffffffu;const auto hash=static_cast<std::int32_t>((value%0x1f31d)*0x41a7-(value/0x1f31d)*0xb14);const auto adjusted=hash<0?static_cast<std::int32_t>(static_cast<std::uint32_t>(hash)+0x7fffffff):hash;auto bucket=system->Buckets[static_cast<std::uint64_t>(static_cast<std::int64_t>(adjusted))&system->Mask];auto* found=bucket.Last;
  if(found!=system->Head){while(found->Key>id){if(found==bucket.First){found=nullptr;break;}found=found->Prev;}if(found&&found->Key<id)found=nullptr;}else found=nullptr;
  auto* exclusions=found&&found!=system->Head?&found->Exclusions:nullptr;float rectangle[4]={object->X-80.0f,object->Y-80.0f,160.0f,160.0f};if(nearby->Last!=nearby->First)nearby->Last=nearby->First;
  void* broadphase=Slot_UZ<void*(*)(void*)>(mode(),71)(mode());if(broadphase){broadphase=::leaf::Find_Element_By_Key_Int_20_Entry(broadphase,0x10);if(broadphase)reimpl::original<std::uintptr_t(*)(void*,const float*,void*)>(0x1405d7a00)(broadphase,rectangle,nearby);}
  for(std::uint32_t i=0;i<nearby->size();++i){auto* other=nearby->First[i];if(!other||other==object||!other->Type||Collision_Disabled_UZ(other))continue;
   const auto kind=object->Type->Kind,otherKind=other->Type->Kind;void* a=Movement_Component_UZ(object);void* b=Movement_Component_UZ(other);if((!a&&!b)||object->Disabled||other->Disabled)continue;
   bool compatible=true;
   if(kind==1||otherKind==1){if(kind==1){if(!b)continue;void* owner=::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),other->OwnerId);void* own=::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),object->OwnerId);compatible=!Flag_Table_Is_Clear_For_Entry(own,owner);}
    else{if(!a)continue;void* owner=::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),object->OwnerId);void* own=::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),other->OwnerId);compatible=!Flag_Table_Is_Clear_For_Entry(own,owner);}}
   else{if((object->Link&&(object->Link->First==other||object->Link->Second==other))||(other->Link&&(other->Link->First==object||other->Link->Second==object)))continue;
    if(kind==2)compatible=otherKind==5;else if(otherKind==2)compatible=kind==5;else if(kind==3)compatible=static_cast<std::uint32_t>(otherKind-5)<=3;else if(otherKind==3)compatible=static_cast<std::uint32_t>(kind-5)<=3;else if(kind==4)compatible=static_cast<std::uint32_t>(otherKind-5)<=4;else if(otherKind==4)compatible=static_cast<std::uint32_t>(kind-5)<=4;
   }
   if(!compatible)continue;bool excluded=false;if(exclusions)for(std::uint32_t j=0;j<exclusions->size();++j){void* group=Find_Int_Keyed_Value_JM(self,exclusions->First[j]);if(group&&reimpl::original<bool(*)(void*,void*)>(0x1405c7900)(group,other))excluded=true;}if(excluded)continue;
   void* otherComponent=Movement_Component_UZ(other);bool otherMoving=otherComponent&&Movement_Active_UZ(otherComponent);void* collision=nullptr;
   if(moving){if(otherMoving){if(!Moving_Paths_Intersect_NR(object,other,*engine::config::Game_Constants_Field<float,0x14e0>(),0))continue;const auto old=system->Count++;collision=Create_Moving_Collision_KN(object,other,old);}
    else{if(!Collision_Within_Time_UT(object,other))continue;const auto old=system->Count++;collision=reimpl::original<void*(*)(void*,void*,std::int32_t)>(0x1406843b0)(object,other,old);reimpl::original<void(*)(void*,void*)>(0x140685480)(collision,object);}}
   else{if(otherMoving||!Objects_Can_Separate_PX(object,other))continue;const auto old=system->Count++;collision=reimpl::original<void*(*)(void*,void*,std::int32_t)>(0x140686de0)(object,other,old);}
   Index_Referenced_Objects_TS(self,collision);
  }
 }
 // Other virtual signatures: slot 2 rcx,edx=1 -> pointer (82ef/87ff/89db/a1e/a36/c26);
 // slots 72/53/54 rcx only -> al (82fd/8818/8828/89e9/c37/c47);
 // scene slots 6/5 rcx,rdx -> ignored (865f/8712); reference slots 1/0 rcx -> ignored (860e/861f/86dc/86ee).
}
REIMPL_REPLACE(0x140508170,leaf::Update_Object_Collisions_UZ);
}

namespace engine::ui {
std::int32_t Create_Named_Dialog_Signed(void* manager,const void* name,void* context,std::int32_t position,std::uint8_t flag,float scale,std::uint8_t reverse) {
    return std::bit_cast<std::int32_t>(leaf::Create_Named_Dialog_UZ(manager,name,context,std::bit_cast<std::uint32_t>(position),flag,scale,reverse));
}
}
