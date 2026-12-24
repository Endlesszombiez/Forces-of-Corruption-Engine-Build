#include "game/modes/land_search.hpp"
#include "game/net/packet_port.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include <cstring>
#include <bit>
#include "game/leaf/leaf_r/leaf_api_r.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"

#include "game/core/folded_stubs.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/ui/deferred_dialog.hpp"
#include "game/lua/script/wrapped_object_value.hpp"
#include "game/collision/object_extents.hpp"
#include "game/leaf/leaf_o/model_index_flag.hpp"
#include "game/ui/named_category_count.hpp"
#include "game/statics/static_templates.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/players/color_lookup.hpp"
#include "game/foundation/modifier_functors.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/application/development_session.hpp"
#include "game/config/game_constants.hpp"
#include "game/foundation/memory.hpp"
#include "game/ui/targeting_hud.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/story/name_registry.hpp"
#include "game/lua/script/instance_registry.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/render/model_asset_names.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/profile/network_profile.hpp"
#include "game/platform/steam_lobby.hpp"
#include "game/platform/steam_persona.hpp"
#include "game/audio/miles_samples.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/shader_quality.hpp"
#include "game/profile/player_profile.hpp"
#include "game/render/cull_tree.hpp"
#include "game/render/cull_queries.hpp"
#include "game/render/terrain_shadow_resources.hpp"
#include "game/render/effect_loading.hpp"
#include "game/render/effect_parameters.hpp"
#include "game/render/effect_compilation.hpp"
#include "game/render/effect_include.hpp"
#include "game/render/device_state.hpp"
#include "game/localization/database.hpp"
#include "game/io/archive_manager.hpp"
#include "game/net/primary_network.hpp"
#include "game/net/connection_manager.hpp"
#include "game/net/connection.hpp"
#include "game/net/packet_sender.hpp"
#include "game/timing/clock.hpp"
#include "game/net/packet_filter.hpp"
#include "game/net/packet_pool.hpp"
// Original names unknown; layouts and calls recovered from the assigned disassembly.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_uw/leaf_api_uw.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_bj/leaf_api_bj.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_qd/leaf_api_qd.hpp"
#include "game/leaf/leaf_tn/leaf_api_tn.hpp"
#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/net/bit_stream.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_og/leaf_api_og.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/io/file_class.hpp"
#include <unknwn.h>
#include "game/leaf/leaf_qh/leaf_api_qh.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_tr/leaf_api_tr.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_nq/leaf_api_nq.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_mg/leaf_api_mg.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include <intrin.h>
#include <cstddef>
#include <cstring>
#include <cwchar>
#include <algorithm>

namespace {
using U32=std::uint32_t;
using U64=std::uint64_t;
using I32=std::int32_t;
using String=game_stl::String;
using Wide=game_stl::WString;
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
// Evaluator owner: connection subobject +88 and observed object +98.
struct Evaluator { std::uint8_t Pad[0x88]; std::uint8_t Listener[0x10]; void* Object; };
FIELD(Evaluator,Listener,0x88); FIELD(Evaluator,Object,0x98);
struct SignalObject { std::uint8_t Pad[0x38]; std::uint8_t Generator[1]; };
FIELD(SignalObject,Generator,0x38);
struct ChildEffects { std::uint8_t Pad[0x40]; void** First; void** Last; };
FIELD(ChildEffects,First,0x40); FIELD(ChildEffects,Last,0x48);
struct Connections { void* Vtable; void** Data; I32 Count; std::uint8_t Pad[0x1c]; void* Pending; };
FIELD(Connections,Data,8); FIELD(Connections,Count,0x10); FIELD(Connections,Pending,0x30);
struct KeyedConnection { std::uint8_t Pad[0x40]; U64 Key; };
FIELD(KeyedConnection,Key,0x40);
struct Box { U32 Components[6]; };
struct CullEntry { void* Owner; void* Object; std::uint8_t Pad[0x10]; void* Next; U32 Flags; Box Bounds; U32 Tail; };
FIELD(CullEntry,Next,0x20); FIELD(CullEntry,Flags,0x28); FIELD(CullEntry,Bounds,0x2c); static_assert(sizeof(CullEntry)==0x48);
struct CullTree { std::uint8_t Pad[0x18]; void** First; void** Last; };
FIELD(CullTree,First,0x18); FIELD(CullTree,Last,0x20);
struct CullOwner { std::uint8_t Pad[0x10]; void* Tree; U32 Count; std::uint8_t Gap[4]; std::uint8_t NeedsSplit; };
FIELD(CullOwner,Tree,0x10); FIELD(CullOwner,Count,0x18); FIELD(CullOwner,NeedsSplit,0x20);
struct Transit { std::uint8_t Pad[0x30]; std::uint8_t Listener[0x18]; void* Fleet; void* Destination; void* Hop; float Timeout; };
FIELD(Transit,Listener,0x30); FIELD(Transit,Fleet,0x48); FIELD(Transit,Destination,0x50); FIELD(Transit,Hop,0x58); FIELD(Transit,Timeout,0x60);
// Win32 imports: GetProcessHeap, HeapFree, HeapReAlloc, HeapAlloc from the original IAT.
HANDLE ProcessHeap_UW() {return (*reimpl::at<HANDLE(WINAPI*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();}
BOOL FreeHeap_UW(HANDLE heap,DWORD flags,LPVOID memory) {return (*reimpl::at<BOOL(WINAPI*)(HANDLE,DWORD,LPVOID)>(reimpl::Import::KERNEL32_HeapFree))(heap,flags,memory);}
LPVOID ReallocateHeap_UW(HANDLE heap,DWORD flags,LPVOID memory,SIZE_T bytes) {return (*reimpl::at<LPVOID(WINAPI*)(HANDLE,DWORD,LPVOID,SIZE_T)>(reimpl::Import::KERNEL32_HeapReAlloc))(heap,flags,memory,bytes);}
LPVOID AllocateHeap_UW(HANDLE heap,DWORD flags,SIZE_T bytes) {return (*reimpl::at<LPVOID(WINAPI*)(HANDLE,DWORD,SIZE_T)>(reimpl::Import::KERNEL32_HeapAlloc))(heap,flags,bytes);}
template<class Fn> Fn Slot(void* object,std::size_t index) { return (*static_cast<Fn**>(object))[index]; }
void Empty(Wide& text) { text.Buffer[0]=0; text.Size=0; text.Capacity=7; }
void CopyWide(Wide& out,const Wide& source) {
 out.Size=0; out.Capacity=0; out.Pointer=nullptr;
 const auto n=source.Size; const auto* data=source.c_str();
 if(n<8) { std::memcpy(out.Buffer,data,16); out.Capacity=7; }
 else {const U64 capacity=(std::min)(n|7, U64{0x7ffffffffffffffe}); out.Pointer=static_cast<wchar_t*>(leaf::Allocate_Count_Wchars_IY(&out,capacity+1)); std::memmove(out.Pointer,data,n*2+2); out.Capacity=capacity;}
 out.Size=n;
}
void HeapText(String& text,const char* value,U64 length) { text.Pointer=static_cast<char*>(game_stl::Game_New(32)); text.Size=length; text.Capacity=31; std::memcpy(text.Pointer,value,length+1); }
}
namespace leaf {
void Reset_Shadow_References_UW(void* self) { engine::graphics::Reset_Shadow_Resources(self); }
REIMPL_REPLACE(0x14014e7f0,leaf::Reset_Shadow_References_UW);
void Set_Evaluator_Object_UW(void* self,void* object) {
 auto* owner=static_cast<Evaluator*>(self); auto* old=static_cast<SignalObject*>(owner->Object);
 if(old==object)return;
 if(old) { Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),old->Generator,owner->Listener,0); Erase_Int_Key_KT(self,*engine::ai::Perception_Token_Field<I32,0x140a43c74>()); }
 owner->Object=object;
 if(object) { Attach_Signal_If_Present_QP(statics::Signal_Generator(),static_cast<SignalObject*>(object)->Generator,owner->Listener,0); Insert_Object_Evaluator_UU(self); }
}
REIMPL_REPLACE(0x1406d8320,leaf::Set_Evaluator_Object_UW);
void Remove_Child_Surface_Effects_UW(void* self,void* object,U32,U32) {
 auto* owner=static_cast<ChildEffects*>(self); U32 i=0;
 if(owner->Last-owner->First==0)return;
 do { if(owner->First[i])Remove_Surface_Effect_UP(owner->First[i],object); ++i; } while(U64{i}<static_cast<U64>(owner->Last-owner->First));
}
REIMPL_REPLACE(0x140645020,leaf::Remove_Child_Surface_Effects_UW);
// Entry implemented by game/net/connection_manager.cpp.

void Add_Cull_Object_UW(void* self,void* object) {engine::graphics::Add_Cull_Object(self,object);}
bool Initialize_Transit_Status_UW(void* self,void* fleet,void* destination,void* hop,float timeout) {
 auto* state=static_cast<Transit*>(self);
 // Signatures from call sites 0x14071f9d7/9e9/9fc/fa0e: smart-pointer slots 1 release and 0 retain. Only RCX is consumed; RDX/R8/R9 are unused entry values or volatile.
 if(state->Fleet!=fleet) { if(state->Fleet)Slot<void(*)(void*)>(state->Fleet,1)(state->Fleet); state->Fleet=fleet; if(fleet)Slot<void(*)(void*)>(fleet,0)(fleet); }
 if(state->Destination!=destination) { if(state->Destination)Slot<void(*)(void*)>(state->Destination,1)(state->Destination); state->Destination=destination; if(destination)Slot<void(*)(void*)>(destination,0)(destination); }
 state->Timeout=timeout; state->Hop=hop;
 for(I32 signal:{9,10,11,17,18,19,20,16,27}) {
  auto* object=static_cast<SignalObject*>(::engine::lua::Wrapped_Object_Value<void*>(fleet));
  void* generator=statics::Signal_Generator(); Attach_Signal_If_Present_QP(generator,object?object->Generator:nullptr,state->Listener,signal);
 }
 return Get_Free_Store_Next_Hop_UQ(self);
}
REIMPL_REPLACE(0x14071f9a0,leaf::Initialize_Transit_Status_UW);
void Set_Caption_UW(void* text) {
 String name; std::memcpy(name.Buffer,"IDC_CAPTION",11);name.Buffer[11]=0; name.Size=11;name.Capacity=15;
 if(static_cast<Wide*>(text)->Size) {void* localized=Find_Or_Add_Wide_Text_UU(localization::Master_As<void>(),text); Set_Gadget_Text_NY(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Deferred_Dialog().Id,reinterpret_cast<const std::string*>(&name),localized); game_stl::Tidy(&name);}
 else { Wide empty;Empty(empty); Assign_Wide_Text_TC(&empty,L"",0); Set_Gadget_Text_NY(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Deferred_Dialog().Id,reinterpret_cast<const std::string*>(&name),&empty);game_stl::Tidy(&name);game_stl::Tidy(&empty); }
}
REIMPL_REPLACE(0x14009aae0,leaf::Set_Caption_UW);
void Reset_Network_Port_UW() {
 Wide value;Empty(value); auto* localized=static_cast<Wide*>(Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_DEFAULT_VALUE"));
 if(&value!=localized)Assign_Wide_Text_TC(&value,localized->c_str(),localized->Size);
 String name; HeapText(name,reimpl::at<const char>(0x140815f90),23);
 Set_Named_Control_Text_UC(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<I32>(0x140a11b38),&name,&value);game_stl::Tidy(&name);
 HeapText(name,reimpl::at<const char>(0x140815f70),26);
 Dispatch_Gadget_Flag22_BS(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<I32>(0x140a11b38),reinterpret_cast<const std::string*>(&name),1);game_stl::Tidy(&name);
 network_profile::Global().InternetPort=net::Packet_Port();network_profile::Global().DefaultInternetPort=1;game_stl::Tidy(&value);
}
REIMPL_REPLACE(0x1400d0ee0,leaf::Reset_Network_Port_UW);
void Append_Localized_Story_Text_UW(const char* key) {
 auto* source=static_cast<Wide*>(Find_Localized_Text_UP(localization::Master_As<void>(),key)); Wide text;CopyWide(text,*source);
 auto* argument=reimpl::at<Wide>(0x140a121f8);
 if(argument->Size) {wchar_t buffer[2048];leaf::Format_Wide_Counted_IY(buffer,2048,text.c_str(),argument->c_str());Assign_Wide_Text_TC(&text,buffer,std::wcslen(buffer));}
 Append_Story_Text_QI(&text);game_stl::Tidy(&text);
}
REIMPL_REPLACE(0x1401061d0,leaf::Append_Localized_Story_Text_UW);
}

namespace leaf {
void Set_Game_Type_Description_UW(I32 index) {
 if(index<0||index>=*reimpl::at<I32>(0x140a114ac))return;
 if(*reimpl::at<std::uint8_t>(0x140a61ed4)) {
  Wide empty;Empty(empty);Assign_Wide_Text_TC(&empty,L"",0);
  String name;HeapText(name,reimpl::at<const char>(0x1408062c8),30);
  Set_Gadget_Text_NY(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<I32>(0x140a114a8),reinterpret_cast<const std::string*>(&name),&empty);
  game_stl::Tidy(&name);game_stl::Tidy(&empty);
 } else {
  String key;game_stl::Construct_Empty(&key); const char* value=reimpl::at<const char*>(0x140a11488)[index];Assign_String_TA(&key,value,std::strlen(value));
  String name;HeapText(name,reimpl::at<const char>(0x1408062c8),30);
  void* text=Find_Localized_Name_UQ(localization::Master_As<void>(),&key,1);
  Set_Gadget_Text_NY(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<I32>(0x140a114a8),reinterpret_cast<const std::string*>(&name),text);
  game_stl::Tidy(&name);game_stl::Tidy(&key);
 }
}
REIMPL_REPLACE(0x1400a72e0,leaf::Set_Game_Type_Description_UW);
void Populate_Scenario_List_UW() {
 String name;HeapText(name,reimpl::at<const char>(0x1408000f0),20);
 engine::ui::Clear_Named_Listbox_Rows(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<I32>(0x140a11e28),&name,false);game_stl::Tidy(&name);
 for(I32 i=0;i<7;++i) {
  HeapText(name,reimpl::at<const char>(0x1408000f0),20);
  void* text=Find_Localized_Text_UP(localization::Master_As<void>(),reimpl::at<const char*>(0x140a11e38)[i]);
  Dispatch_Named_Dialog_Entry_CU(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<I32>(0x140a11e28),reinterpret_cast<const std::string*>(&name),text,static_cast<U32>(i),nullptr,nullptr,0,0,0,0);
  game_stl::Tidy(&name);
 }
 HeapText(name,reimpl::at<const char>(0x1408000f0),20);
 engine::ui::Refresh_Named_Listbox(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<I32>(0x140a11e28),&name);game_stl::Tidy(&name);
}
REIMPL_REPLACE(0x1400f4880,leaf::Populate_Scenario_List_UW);
void Print_Tactical_AI_Mode_UW(void* self) {
 struct Mode {std::uint8_t Pad[0x34];I32 Value;};FIELD(Mode,Value,0x34);
 struct Owner {void* Vtable;Mode* State;};FIELD(Owner,State,8);
 String title;HeapText(title,reimpl::at<const char>(0x1408a89d0),19);
 Append_Console_Line_UT(statics::AI_Diagnostics_Manager(),&title);game_stl::Tidy(&title);
 String mode;void* table=foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Subgame_Mode);
 // Signature from call site 0x1405f4eb8, slot 5: RCX enum table, RDX output string, R8D mode. R9 is the vtable-address scratch.
 Slot<void*(*)(void*,void*,I32)>(table,5)(table,&mode,static_cast<Owner*>(self)->State->Value);
 String prefix;std::memcpy(prefix.Buffer,"  Mode: ",9);prefix.Size=8;prefix.Capacity=15;
 String* result=&prefix;
 if(mode.Size<8) {prefix.Size=8+mode.Size;std::memmove(prefix.Buffer+8,mode.c_str(),mode.Size);prefix.Buffer[prefix.Size]=0;}
 else result=static_cast<String*>(Grow_String_Append_SW(&prefix,mode.Size,0,mode.c_str(),mode.Size));
 std::memcpy(&title,result,sizeof title);game_stl::Construct_Empty(result);
 Append_Console_Line_UT(statics::AI_Diagnostics_Manager(),&title);game_stl::Tidy(&title);game_stl::Tidy(&prefix);game_stl::Tidy(&mode);
}
REIMPL_REPLACE(0x1405f4e00,leaf::Print_Tactical_AI_Mode_UW);
}

namespace {
// MSVC ordered map node: RTTI-independent STL layout, key +20, count +28.
struct CountNode {CountNode* Left;CountNode* Parent;CountNode* Right;std::uint8_t Color,Nil;std::uint8_t Pad[6];void* Key;U32 Count;U32 Tail;};
FIELD(CountNode,Color,0x18);FIELD(CountNode,Nil,0x19);FIELD(CountNode,Key,0x20);FIELD(CountNode,Count,0x28);static_assert(sizeof(CountNode)==0x30);
struct CountTree {CountNode* Head;U64 Size;};FIELD(CountTree,Head,0);FIELD(CountTree,Size,8);
struct Location {CountNode* Parent;U32 Left;U32 Pad;};FIELD(Location,Parent,0);FIELD(Location,Left,8);
CountTree NewTree() {auto* node=static_cast<CountNode*>(game_stl::Game_New(0x30));node->Left=node;node->Parent=node;node->Right=node;node->Color=1;node->Nil=1;return {node,0};}
CountNode* Next(CountNode* node) {if(!node->Right->Nil){node=node->Right;while(!node->Left->Nil)node=node->Left;return node;}auto* parent=node->Parent;while(!parent->Nil&&node==parent->Right){node=parent;parent=parent->Parent;}return parent;}
CountNode* CountEntry(CountTree& tree,void* key) {
 auto* node=tree.Head->Parent;auto* candidate=tree.Head;Location place{node,0,0};
 while(!node->Nil) {place.Parent=node;place.Left=reinterpret_cast<std::uintptr_t>(key)<=reinterpret_cast<std::uintptr_t>(node->Key);if(place.Left){candidate=node;node=node->Left;}else node=node->Right;}
 if(candidate->Nil||reinterpret_cast<std::uintptr_t>(key)<reinterpret_cast<std::uintptr_t>(candidate->Key)) {
  if(tree.Size==0x555555555555555)leaf::Throw_Vector_Too_Long_RZ();
  node=static_cast<CountNode*>(game_stl::Game_New(0x30));node->Key=key;node->Count=0;node->Left=tree.Head;node->Parent=tree.Head;node->Right=tree.Head;node->Color=0;node->Nil=0;
  candidate=static_cast<CountNode*>(leaf::Insert_Tree_Node_QI(&tree,&place,node));
 }
 return candidate;
}
void DeleteTree(CountTree& tree) {auto* node=tree.Head->Parent;while(!node->Nil){reimpl::original<void(*)(void*,void*,void*)>(0x14006c2e0)(&tree,&tree,node->Right);auto* left=node->Left;game_stl::Game_Delete(node,0x30);node=left;}game_stl::Game_Delete(tree.Head,0x30);}
struct ObjectType {std::uint8_t Pad[0x140];Wide Name;};FIELD(ObjectType,Name,0x140);
struct FleetName {std::uint8_t Pad[0x10];void** Children;I32 Count;std::uint8_t Gap[4];Wide Name;};FIELD(FleetName,Children,0x10);FIELD(FleetName,Count,0x18);FIELD(FleetName,Name,0x20);
struct FleetObject {std::uint8_t Pad[0x58];I32 Owner;float Health;std::uint8_t Gap[0x60];FleetName* Fleet;FleetName* Alternate;std::uint8_t GapD0[0x1c8];ObjectType* Type;std::uint8_t Gap2a0[0x96];std::int8_t State;};
FIELD(FleetObject,Owner,0x58);FIELD(FleetObject,Health,0x5c);FIELD(FleetObject,Fleet,0xc0);FIELD(FleetObject,Alternate,0xc8);FIELD(FleetObject,Type,0x298);FIELD(FleetObject,State,0x336);
void AppendWide(Wide& out,const Wide& text) {leaf::Append_WString_ST(&out,text.c_str(),text.Size);}
void GuardWide(std::uintptr_t guard,std::uintptr_t value,std::uintptr_t destructor) {
 auto** tls=reinterpret_cast<std::uint8_t**>(__readgsqword(0x58));const auto index=*reimpl::at<U32>(0x140b3b9a0);
 struct Epoch {std::uint8_t Pad[0xd4];I32 Value;};FIELD(Epoch,Value,0xd4);
 if(*reimpl::at<I32>(guard)>reinterpret_cast<Epoch*>(tls[index])->Value) {reimpl::call<void>(0x14076a054,reimpl::at<void>(guard));if(*reimpl::at<I32>(guard)==-1){auto* text=reimpl::at<Wide>(value);text->Pointer=nullptr;text->Size=0;text->Capacity=7;reimpl::call<int>(0x140769ee4,reimpl::at<void>(destructor));reimpl::call<void>(0x140769ff4,reimpl::at<void>(guard));}}
}
U32 HashKey(U32 key) {U32 v=(key^0xdeadbeef)&0x7fffffff;I32 hash=static_cast<I32>((v%0x1f31d)*0x41a7-(v/0x1f31d)*0xb14);return hash<0?static_cast<U32>(hash)+0x7fffffff:static_cast<U32>(hash);}
struct HashNode {HashNode* Next;HashNode* Previous;I32 Key;U32 Pad;void* Value;};FIELD(HashNode,Previous,8);FIELD(HashNode,Key,0x10);FIELD(HashNode,Value,0x18);
struct Bucket {HashNode* First;HashNode* Last;};FIELD(Bucket,First,0);FIELD(Bucket,Last,8);
struct HashMap {U64 Traits;HashNode* Head;U64 Size;Bucket* Buckets;void* End;void* Capacity;U64 Mask;};FIELD(HashMap,Head,8);FIELD(HashMap,Buckets,0x18);FIELD(HashMap,Mask,0x30);
HashNode* HashFind(HashMap& map,I32 key) {auto& bucket=map.Buckets[HashKey(static_cast<U32>(key))&map.Mask];auto* node=bucket.Last;if(node==map.Head)return node;while(key<node->Key){if(node==bucket.First)return map.Head;node=node->Previous;}return node->Key<key?map.Head:node;}
}
namespace leaf {
void Add_Contained_Type_Tooltips_UW(void*,void* tooltip,void* objects) {
 if(!objects)return;auto* list=static_cast<Connections*>(objects);auto tree=NewTree();
 for(I32 i=0;i<list->Count;++i)if(list->Data[i])++CountEntry(tree,static_cast<FleetObject*>(list->Data[i])->Type)->Count;
 for(auto* node=tree.Head->Left;node!=tree.Head;node=Next(node)) {
  auto* localized=static_cast<Wide*>(Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_CONTAINS"));Wide line;CopyWide(line,*localized);AppendWide(line,static_cast<ObjectType*>(node->Key)->Name);
  if(static_cast<I32>(node->Count)>1){wchar_t buffer[32];leaf::Format_Wide_Counted_IY(buffer,32,reimpl::at<const wchar_t>(0x140866318),node->Count);Append_WString_ST(&line,buffer,std::wcslen(buffer));}
  Add_Tooltip_Line_UR(tooltip,&line,1);game_stl::Tidy(&line);
 }
 DeleteTree(tree);
}
REIMPL_REPLACE(0x14039e140,leaf::Add_Contained_Type_Tooltips_UW);
void Add_Fleet_Tooltips_UW(void* self,void* tooltip) {
 auto* object=static_cast<FleetObject*>(self);Wide title;Empty(title);
 if(Current_Pointer_Field_4C(::players::Primary_Field<void>())!=object->Owner) {void* text=Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_ENEMY_FLEET");Add_Tooltip_Line_UR(tooltip,text,0);}
 else {
  if(&title!=&object->Type->Name)Assign_Wide_Text_TC(&title,object->Type->Name.c_str(),object->Type->Name.Size);
  Append_WString_ST(&title,L" - ",3);AppendWide(title,object->Fleet->Name);Add_Tooltip_Line_UR(tooltip,&title,0);
  for(I32 i=0;i<object->Fleet->Count;++i) {
   auto* child=static_cast<FleetObject*>(object->Fleet->Children[i]);Wide line;Empty(line);Assign_Wide_Text_TC(&line,L"  ",2);
   if(child->State==-1) {AppendWide(line,child->Type->Name);float health=child->Health*100.0f;float base=Get_Modified_Speed_RJ(child->Type,child);wchar_t buffer[80];const I32 percent=_mm_cvttss_si32(_mm_set_ss(health/base));leaf::Format_Wide_Counted_IY(buffer,64,reimpl::at<const wchar_t>(0x140815d60),percent);Append_WString_ST(&line,buffer,std::wcslen(buffer));}
   else {
    GuardWide(0x140b2c414,0x140a28698,0x1407f0510);GuardWide(0x140b2c418,0x140a286b8,0x1407f05a0);
    Wide* name;bool copy=false;
    if(child->Fleet){name=&child->Fleet->Name;copy=name->Size!=0;}
    else if(child->Alternate)name=&child->Alternate->Name;
    else {name=&child->Type->Name;copy=true;}
    if(copy){auto* scratch=reimpl::at<Wide>(0x140a286b8);if(scratch!=name)Assign_Wide_Text_TC(scratch,name->c_str(),name->Size);name=scratch;}
    AppendWide(line,*name);
   }
   Add_Tooltip_Line_UR(tooltip,&line,0);game_stl::Tidy(&line);
  }
 }
 game_stl::Tidy(&title);
}
REIMPL_REPLACE(0x14039e4e0,leaf::Add_Fleet_Tooltips_UW);
void Process_Lua_Dump_Request_UW(void*,void* connection,void* input) {
 void* packet=Acquire_Packet_PO(net::Primary_Packet_Pool(),0);if(!packet)return;
 // Signature from call site 0x14024e656, slot 0: only RCX packet is defined after Acquire_Packet; return ignored.
 Slot<void(*)(void*)>(packet,0)(packet);net::Write_Packet_Filter(net::Packet_Filter(net::PacketFilterId::Kind13),packet);
 auto* stream=static_cast<BitStreamClass*>(packet);stream->BitStreamClass::Write_Bits(30,32);auto* source=static_cast<BitStreamClass*>(input);U32 id=source->BitStreamClass::Read_Bits(32);
 String name;game_stl::Construct_Empty(&name);source->BitStreamClass::Read_String(*reinterpret_cast<std::string*>(&name));
 Debug_Printf("LuaNetworkDebuggerClass::Process_Dump_Var_Request -- Script ID: %d, Name: %s\012",id,name.c_str());
 I32 type=-1;String text;game_stl::Construct_Empty(&text);auto& map=*engine::lua::Instance_Registry_Field<HashMap>();auto* node=HashFind(map,static_cast<I32>(id));
 if(node!=map.Head&&node->Value)Describe_Lua_Local_UT(node->Value,&name,&type,&text);
 stream->BitStreamClass::Write_Bits(id,32);stream->BitStreamClass::Write_String(*reinterpret_cast<std::string*>(&name));stream->BitStreamClass::Write_Bits(static_cast<U32>(type),32);stream->BitStreamClass::Write_String(*reinterpret_cast<std::string*>(&text));
 struct Link {void* Vtable;void* Connection;};FIELD(Link,Connection,8);
 leaf::Query_Connection_Reliable(static_cast<Link*>(connection)->Connection,packet,nullptr);game_stl::Tidy(&text);game_stl::Tidy(&name);
}
REIMPL_REPLACE(0x14024e610,leaf::Process_Lua_Dump_Request_UW);

}

namespace leaf {
bool Connect_Player_Web_UW() {
 struct Player {std::uint8_t Pad[0x28];Wide Name;U32 Gap;I32 Id;std::uint8_t Gap50[8];std::uint8_t Address[10];std::uint8_t Active;};
 FIELD(Player,Name,0x28);FIELD(Player,Id,0x4c);FIELD(Player,Address,0x58);FIELD(Player,Active,0x62);
 net::Packet_Trace_Flag()=1;
 String name;Construct_Utf8_From_Wide_BV(&name,player_profile::Field<Wide>(&PlayerProfileClass::Name)->c_str());
 auto* current=static_cast<Player*>(Current_Pointer(::players::Primary_Field<void>()));
 if(*engine::modes::Manager_Field<I32,0x18>()==4) {
  void* manager=static_cast<void*>(engine::steam::Get_Lobby());auto* source=engine::steam::Persona_Identity(manager);
  if(&name!=source)Assign_String_TA(&name,source->c_str(),source->Size);
 }
 net::Manager_Rename(net::Primary_Connections(),name.c_str());
 Clear_Connections_QD(net::Primary_Connections());Start_Connection_UP(net::Primary_Connections());
 *reimpl::at<I32>(0x140a60dd8)=0;Send_Dummy_Connect_Packets_TN();
 for(I32 i=0;i<*::players::Primary_Field<I32, 0x28>();++i) {
  auto* player=(*::players::Primary_Field<Player**, 0x20>())[i];
  if(player!=current&&player->Active&&current->Id<player->Id) {
   char* address=reimpl::original<char*(*)(const void*)>(0x140202430)(player->Address);
   Debug_Printf("Connect_Player_Web - Initiating connection to %ls at %s\012",player->Name.c_str(),address);
   String text;Construct_Utf8_From_Wide_BV(&text,player->Name.c_str());Add_Connection_UC(net::Primary_Connections(),player->Address,nullptr,text.c_str());game_stl::Tidy(&text);
  }
 }
 game_stl::Tidy(&name);return true;
}
REIMPL_REPLACE(0x14002d790,leaf::Connect_Player_Web_UW);
}

namespace {
void AppendText(String& out,const char* text,U64 n) {
 if(out.Capacity-out.Size<n)leaf::Grow_String_Append_SW(&out,n,0,text,n);
 else {auto* dest=const_cast<char*>(out.c_str())+out.Size;out.Size+=n;std::memmove(dest,text,n);dest[n]=0;}
}
void StaticGuard(std::uintptr_t guard,std::uintptr_t destructor) {
 auto** tls=reinterpret_cast<std::uint8_t**>(__readgsqword(0x58));
 struct Epoch {std::uint8_t Pad[0xd4];I32 Value;};FIELD(Epoch,Value,0xd4);
 if(*reimpl::at<I32>(guard)>reinterpret_cast<Epoch*>(tls[*reimpl::at<U32>(0x140b3b9a0)])->Value) {
  reimpl::call<void>(0x14076a054,reimpl::at<void>(guard));
  if(*reimpl::at<I32>(guard)==-1){reimpl::call<int>(0x140769ee4,reimpl::at<void>(destructor));reimpl::call<void>(0x140769ff4,reimpl::at<void>(guard));}
 }
}
}
namespace leaf {
void* Build_Thread_Callstacks_UW(void* self) {
 struct Thread {void* State;U64 Gap;String Name;std::uint8_t Tail[16];};FIELD(Thread,Name,0x10);static_assert(sizeof(Thread)==0x40);
 struct Script {std::uint8_t Pad[0x40];Thread* First;Thread* Last;void* End;void* Main;};FIELD(Script,First,0x40);FIELD(Script,Last,0x48);FIELD(Script,Main,0x58);
 StaticGuard(0x140b09f00,0x1407ee120);auto& out=*reimpl::at<String>(0x140a15838);out.Size=0;const_cast<char*>(out.c_str())[0]=0;
 String stack;game_stl::Construct_Empty(&stack);auto* script=static_cast<Script*>(self);
 if(script->Main){Assign_String_TA(&out,"LuaScriptThread: Main State\n",28);Build_Lua_Callstack_UT(script->Main,&stack);AppendText(out,stack.c_str(),stack.Size);}
 for(U32 i=0;static_cast<I32>(i)<static_cast<I32>(script->Last-script->First);++i) {
  auto& thread=script->First[i];if(!thread.State)continue;
  const U64 n=thread.Name.Size;
  if(n>0x7fffffffffffffff-17)leaf::Throw_Vector_Too_Long_RW();
  String prefix{};prefix.Size=n+17;prefix.Capacity=(std::max)(U64{22},(n+17)|15);
  if(prefix.Capacity>0x7fffffffffffffff)prefix.Capacity=0x7fffffffffffffff;
  prefix.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(prefix.Capacity+1));
  std::memcpy(prefix.Pointer,"LuaScriptThread: ",17);std::memmove(prefix.Pointer+17,thread.Name.c_str(),n);prefix.Pointer[prefix.Size]=0;
  AppendText(prefix,"\n",1);String moved;std::memcpy(&moved,&prefix,sizeof moved);game_stl::Construct_Empty(&prefix);
  AppendText(out,moved.c_str(),moved.Size);game_stl::Tidy(&moved);game_stl::Tidy(&prefix);
  Build_Lua_Callstack_UT(script->First[i].State,&stack);AppendText(out,stack.c_str(),stack.Size);
 }
 game_stl::Tidy(&stack);return &out;
}
REIMPL_REPLACE(0x140251840,leaf::Build_Thread_Callstacks_UW);
}

namespace leaf {
void Print_Cached_Goal_Results_UW(void* self) {
 struct Result {std::uint8_t Success;std::uint8_t Pad[3];I32 Expires;};FIELD(Result,Expires,4);
 struct Node {Node* Next;Node* Previous;String* Goal;void* Target;Result* First;Result* Last;};FIELD(Node,Goal,0x10);FIELD(Node,Target,0x18);FIELD(Node,First,0x20);FIELD(Node,Last,0x28);
 struct Cache {std::uint8_t Pad[0x190];Node* Head;U64 Size;};FIELD(Cache,Head,0x190);FIELD(Cache,Size,0x198);
 struct Owner {void* Vtable;Cache* Value;};FIELD(Owner,Value,8);
 auto* cache=static_cast<Owner*>(self)->Value;
 if(!cache->Size){String empty;game_stl::Construct_Empty(&empty);std::memcpy(empty.Buffer,"EMPTY",6);empty.Size=5;Append_Console_Line_UT(statics::AI_Diagnostics_Manager(),&empty);game_stl::Tidy(&empty);return;}
 for(auto* node=cache->Head->Next;node!=static_cast<Owner*>(self)->Value->Head;node=node->Next) {
  for(U32 i=0;U64{i}<static_cast<U64>(node->Last-node->First);++i) {
   String text;game_stl::Construct_Empty(&text);std::memcpy(text.Buffer,"Goal: ",7);text.Size=6;AppendText(text,node->Goal->c_str(),node->Goal->Size);
   Append_Console_Line_UT(statics::AI_Diagnostics_Manager(),&text);Assign_String_TA(&text,"Target: ",8);
   String target;String* name;
   if(node->Target) {
    // Signature from call site 0x14058708d, slot 10: RCX target, RDX output; R8/R9 volatile. RAX names the returned String.
    name=Slot<String*(*)(void*,void*)>(node->Target,10)(node->Target,&target);
   }else{game_stl::Construct_Empty(&target);std::memcpy(target.Buffer,"GLOBAL",7);target.Size=6;name=&target;}
   AppendText(text,name->c_str(),name->Size);game_stl::Tidy(&target);Append_Console_Line_UT(statics::AI_Diagnostics_Manager(),&text);
   Assign_String_TA(&text,"Result: ",8);const char* result=node->First[i].Success?"Success!":"Failure!";AppendText(text,result,std::strlen(result));Append_Console_Line_UT(statics::AI_Diagnostics_Manager(),&text);
   Assign_String_TA(&text,"Expires: ",9);char number[32];const I32 ticks=static_cast<I32>(static_cast<U32>(node->First[i].Expires)-*engine::simulation::Synchronizer_Field<U32,0x0>());
   leaf::Format_Narrow_Unbounded_Flagged_IY(number,"%f",static_cast<double>(static_cast<float>(ticks)/static_cast<float>(*engine::simulation::Synchronizer_Field<I32,0x20>())));
   AppendText(text,number,std::strlen(number));Append_Console_Line_UT(statics::AI_Diagnostics_Manager(),&text);
   String line;game_stl::Construct_Empty(&line);Assign_String_TA(&line,"------------------------------",30);Append_Console_Line_UT(statics::AI_Diagnostics_Manager(),&line);game_stl::Tidy(&line);game_stl::Tidy(&text);
  }
 }
}
REIMPL_REPLACE(0x140586d50,leaf::Print_Cached_Goal_Results_UW);
}

namespace leaf {
void Add_LAN_Player_UW(void* input) {
 if(!input)return;
 struct Player {Wide Name;std::uint8_t Gap20[0x50];std::uint8_t Address[8];std::uint8_t Gap78[0x18];I32 Color;std::uint8_t Gap94[0x24];I32 State;};
 FIELD(Player,Name,0);FIELD(Player,Address,0x70);FIELD(Player,Color,0x90);FIELD(Player,State,0xb8);
 auto* player=static_cast<Player*>(input);wchar_t buffer[1024];std::wcscpy(buffer,player->Name.c_str());
 auto* localized=static_cast<Wide*>(Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_LAN_LOBBY_PLAYER_JOINED"));Wide suffix;CopyWide(suffix,*localized);std::wcscat(buffer,suffix.c_str());
 Wide message;Empty(message);Assign_Wide_Text_TC(&message,buffer,std::wcslen(buffer));float colors[4];
 Copy_Float4(colors,static_cast<const float*>(players::Lookup_Color(player->Color)));
 if(player->State==0) {
  String name;auto makeName=[&](){game_stl::Construct_Empty(&name);std::memcpy(name.Buffer,"IDC_PLAYER_LIST",16);name.Size=15;};
  makeName();I32 before=engine::ui::Named_Listbox_Row_Count_Signed(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<I32>(0x140a116b0),reinterpret_cast<const std::string*>(&name));game_stl::Tidy(&name);
  makeName();U32 key=Hash_Six_Byte_Key_RY(player->Address);
  Dispatch_Named_Dialog_Entry_Thunk(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<I32>(0x140a116b0),reinterpret_cast<const std::string*>(&name),input,key,colors,colors,0,0,1,0);game_stl::Tidy(&name);
  makeName();I32 after=engine::ui::Named_Listbox_Row_Count_Signed(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<I32>(0x140a116b0),reinterpret_cast<const std::string*>(&name));game_stl::Tidy(&name);
  if(before<after) {
   HeapText(name,"IDC_LAN_CHAT_LIST",17);U32 id=(*reimpl::at<U32>(0x140a61f24))++;
   Dispatch_Named_Dialog_Entry_Thunk(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<I32>(0x140a116b0),reinterpret_cast<const std::string*>(&name),&message,id,colors,colors,0,0,1,0);game_stl::Tidy(&name);
  }
 }
 game_stl::Tidy(&message);game_stl::Tidy(&suffix);
}
REIMPL_REPLACE(0x1400b2a50,leaf::Add_LAN_Player_UW);
}

namespace leaf {
I32 Load_D3D_Effect_UW(void* self,const char* name,const char* path,void* context) {
 const I32 maximum=engine::graphics::Shader_Quality();
 const I32 water=engine::graphics::Water_Quality();
 return engine::graphics::Load_Effect_File(self,name,path,context,{maximum,water});
}
REIMPL_REPLACE(0x1401ae720,leaf::Load_D3D_Effect_UW);
}

namespace leaf {
void* Create_Defined_Story_Event_UW(void* source) {
 using Strings=game_stl::Vector<String>;
 struct Definition {String Name,Type;Strings Parameters[7];std::uint8_t GapE8[0x20];String Reward;String Rewards[14];Strings Prerequisites;std::uint8_t Gap300[0x18];std::uint8_t Nested[0x10];I32 NestedCount;U32 Gap32c;String Dialog;I32 DialogId;U32 Gap354;String Text358,Text378,Text398;std::uint8_t Flag3b8,Flag3b9,Flag3ba,Pad3bb;U32 Value3bc;I32 Value3c0;U32 Value3c4;I32 Value3c8;U32 Pad3cc;String Text3d0;std::uint8_t Flag3f0;std::uint8_t Pad3f1[3];float Delay;};
 FIELD(Definition,Type,0x20);FIELD(Definition,Parameters,0x40);FIELD(Definition,Reward,0x108);FIELD(Definition,Rewards,0x128);FIELD(Definition,Prerequisites,0x2e8);FIELD(Definition,Nested,0x318);FIELD(Definition,NestedCount,0x328);FIELD(Definition,Dialog,0x330);FIELD(Definition,DialogId,0x350);FIELD(Definition,Text358,0x358);FIELD(Definition,Text378,0x378);FIELD(Definition,Text398,0x398);FIELD(Definition,Flag3b8,0x3b8);FIELD(Definition,Flag3b9,0x3b9);FIELD(Definition,Flag3ba,0x3ba);FIELD(Definition,Value3bc,0x3bc);FIELD(Definition,Value3c0,0x3c0);FIELD(Definition,Value3c4,0x3c4);FIELD(Definition,Value3c8,0x3c8);FIELD(Definition,Text3d0,0x3d0);FIELD(Definition,Flag3f0,0x3f0);FIELD(Definition,Delay,0x3f4);
 struct Event {void* Vtable;std::uint8_t Pad8[0x10];String Name;U32 Pad38,Reward;I32 Value40;U32 Value44;I32 Value48;std::uint8_t Pad4c,NoNested,Flag4e,Pad4f;String Rewards[14];Strings Prerequisites;U64 Pad228;String Dialog;I32 DialogId;U32 Pad254;String Text258,Text278;std::uint8_t Pad298[0x20];std::uint8_t Flag2b8,Flag2b9;std::uint8_t Pad2ba[0x1e];U32 Value2d8,Pad2dc;String Text2e0;std::uint8_t Flag300;std::uint8_t Pad301[7];float Delay;};
 FIELD(Event,Name,0x18);FIELD(Event,Reward,0x3c);FIELD(Event,Value40,0x40);FIELD(Event,Value44,0x44);FIELD(Event,Value48,0x48);FIELD(Event,NoNested,0x4d);FIELD(Event,Flag4e,0x4e);FIELD(Event,Rewards,0x50);FIELD(Event,Prerequisites,0x210);FIELD(Event,Dialog,0x230);FIELD(Event,DialogId,0x250);FIELD(Event,Text258,0x258);FIELD(Event,Text278,0x278);FIELD(Event,Flag2b8,0x2b8);FIELD(Event,Flag2b9,0x2b9);FIELD(Event,Value2d8,0x2d8);FIELD(Event,Text2e0,0x2e0);FIELD(Event,Flag300,0x300);FIELD(Event,Delay,0x308);
 struct TypeNode {TypeNode* Left;TypeNode* Parent;TypeNode* Right;std::uint8_t Color,Nil;std::uint8_t Pad[2];U32 Key;I32 Value;};FIELD(TypeNode,Nil,0x19);FIELD(TypeNode,Key,0x1c);FIELD(TypeNode,Value,0x20);
 auto* def=static_cast<Definition*>(source);if(!def->Type.Size||!def->Name.Size)return nullptr;I32 type=0;
 const char* text=def->Type.c_str();if(text){U32 key=crc32_bytes_Entry(text,static_cast<U32>(std::strlen(text)),0);auto* head=*engine::story::Name_Registry_As<TypeNode*>();auto* node=head->Parent;auto* found=head;while(!node->Nil){if(node->Key<key)node=node->Right;else{found=node;node=node->Left;}}if(!found->Nil&&found->Key<=key&&found!=head)type=found->Value;}
 auto* event=static_cast<Event*>(Create_Story_Event_QH(static_cast<U32>(type)));if(!event){Story_Log_Printf_NL("STORY MODE ERROR!  Unable to process event of type %s\015\012",def->Type.c_str());return nullptr;}
 struct Event_Guard{Event* Value;~Event_Guard(){if(Value)Slot<void*(*)(void*,U32)>(Value,0)(Value,1);}}guard{event};
 auto copy=[](String& out,const String& in){if(&out!=&in)Assign_String_TA(&out,in.c_str(),in.Size);};copy(event->Name,def->Name);event->Reward=leaf_h::Hashed_Name_Value(def->Reward.c_str());
 // StoryEvent slot 2, signatures from call sites 0x1404563d4..0x140456482: RCX event, EDX parameter index, R8 vector address; R9 volatile.
 for(U32 i=0;i<7;++i)if(def->Parameters[i].First!=def->Parameters[i].Last)Slot<void(*)(void*,U32,void*)>(event,2)(event,i,&def->Parameters[i]);
 for(int i=0;i<14;++i)if(def->Rewards[i].Size)copy(event->Rewards[i],def->Rewards[i]);
 if(def->Prerequisites.First!=def->Prerequisites.Last&&&event->Prerequisites!=&def->Prerequisites)Assign_String_Range_TZ(&event->Prerequisites,def->Prerequisites.First,def->Prerequisites.Last);
 if(def->Text3d0.Size)copy(event->Text2e0,def->Text3d0);event->Value2d8=def->Value3bc;event->Value40=def->Value3c0;event->Value44=def->Value3c4;event->Value48=def->Value3c8;event->Flag300=def->Flag3f0;event->Delay=def->Delay;
 if(type==0x1e&&def->Delay==-1.0f)event->Delay=60.0f;Story_Log_Printf_NL("\011Reward type %s\015\012",def->Reward.c_str());
 const bool none=def->NestedCount==0;if(!none)Append_Nested_Strings_UP(event,def->Nested);event->NoNested=none;
 if(def->Dialog.Size){copy(event->Dialog,def->Dialog);Load_Story_Dialog_UA(def->Dialog.c_str(),nullptr);}event->DialogId=def->DialogId;event->Flag2b8=def->Flag3b8;event->Flag2b9=def->Flag3b9;
 if(def->Text358.Size)copy(event->Text258,def->Text358);if(def->Text378.Size)copy(event->Text278,def->Text378);if(def->Text398.Size)copy(event->Text278,def->Text398);event->Flag4e=def->Flag3ba;guard.Value=nullptr;return event;
}
REIMPL_REPLACE(0x1404562a0,leaf::Create_Defined_Story_Event_UW);
}

namespace leaf {
bool Activate_Stealth_Recovery_UW(void* self,void* target) {
 struct Source {std::uint8_t Pad[0x188];float Rate;};FIELD(Source,Rate,0x188);
 struct Recovery {std::uint8_t Pad[0x294];float Full;U32 Gap298;float Rate,Reciprocal;std::uint8_t Active;std::uint8_t Gap2a5[0x13];I32 Duration;U32 Elapsed;};FIELD(Recovery,Full,0x294);FIELD(Recovery,Rate,0x29c);FIELD(Recovery,Reciprocal,0x2a0);FIELD(Recovery,Active,0x2a4);FIELD(Recovery,Duration,0x2b8);FIELD(Recovery,Elapsed,0x2bc);
 struct Point {float Position[3];std::uint8_t Rest[40];};static_assert(sizeof(Point)==52);
 struct Route {std::uint8_t Pad[0x18];game_stl::Vector<Point> Points;std::uint8_t Tail[64];};FIELD(Route,Points,0x18);static_assert(sizeof(Route)==112);
 struct Locomotion {std::uint8_t Pad[0x138];Route* First;Route* Last;std::uint8_t Gap148[0xa8];void* Movement;};FIELD(Locomotion,First,0x138);FIELD(Locomotion,Last,0x140);FIELD(Locomotion,Movement,0x1f0);
 struct Object {std::uint8_t Pad[0x58];I32 Owner;std::uint8_t Gap5c[0x1c];float Position[3];std::uint8_t Gap84[0x24];Locomotion* Motion;std::uint8_t GapB0[0x50];Recovery* State;};FIELD(Object,Owner,0x58);FIELD(Object,Position,0x78);FIELD(Object,Motion,0xa8);FIELD(Object,State,0x100);
 struct Ability {std::uint8_t Pad[0x28];float Duration;};FIELD(Ability,Duration,0x28);
 struct Value {float Number;std::uint8_t Rest[44];};static_assert(sizeof(Value)==48);
 struct Node {Node* Left;Node* Parent;Node* Right;std::uint8_t Color,Nil;std::uint8_t Pad[14];Value* First;Value* Last;};FIELD(Node,Nil,0x19);FIELD(Node,First,0x28);FIELD(Node,Last,0x30);
 struct Player {std::uint8_t Pad[0x268];Node* Head;U64 Size;float Minimum,Maximum;std::uint8_t HasMinimum,HasMaximum;};FIELD(Player,Head,0x268);FIELD(Player,Minimum,0x278);FIELD(Player,Maximum,0x27c);FIELD(Player,HasMinimum,0x280);FIELD(Player,HasMaximum,0x281);
 auto* object=static_cast<Object*>(target);if(!object||!object->State)return false;auto* recovery=object->State;
 auto* ability=static_cast<Ability*>(Scan_Records_From_Index_Entry(target,0x30));if(!ability)return false;
 void* mode=*engine::modes::Manager_Field<void*,0x38>();
 // Signature from call site 0x14059273f, slot 68: RCX mode, EDX owner; R8 is vtable scratch, R9 volatile, RAX player.
 auto* player=static_cast<Player*>(Slot<void*(*)(void*,I32)>(mode,68)(mode,object->Owner));if(!player)return false;
 void* greater=engine::modifiers::Float_Greater_Table();void* plus=engine::modifiers::Float_Plus_Table();float sum=0.0f;bool first=true;
 for(auto* node=player->Head->Left;node!=player->Head;) {
  if(node->First!=node->Last){float maximum=node->First->Number;for(auto* value=node->First;value!=node->Last;++value) {
   // GreaterThan<float> slot 0, implementation 0x14033fa70; unordered unequal values compare true.
   if(Slot<std::uint8_t(*)(void*,const float*,const float*)>(&greater,0)(&greater,&value->Number,&maximum)==1)maximum=value->Number;
  }if(first){sum=maximum;first=false;}else{
   // Plus<float> slot 0, implementation 0x14027f1f0.
   sum=Slot<float(*)(void*,const float*,const float*)>(&plus,0)(&plus,&sum,&maximum);
  }}
  if(!node->Right->Nil){node=node->Right;while(!node->Left->Nil)node=node->Left;}else{auto* parent=node->Parent;while(!parent->Nil&&node==parent->Right){node=parent;parent=parent->Parent;}node=parent;}
 }
 if(player->HasMinimum==1&&player->Minimum>sum)sum=player->Minimum;
 if(player->HasMaximum==1&&!(player->Maximum>sum)&&sum!=player->Maximum)sum=player->Maximum;
 sum+=1.0f;if(sum<=0.0f)sum=1.0f;const float duration=(sum*ability->Duration)*static_cast<float>(*engine::simulation::Synchronizer_Field<I32,0x20>());recovery->Duration=_mm_cvttss_si32(_mm_set_ss(duration));
 const float rate=static_cast<Source*>(self)->Rate;recovery->Active=1;recovery->Full=1.0f;recovery->Elapsed=0;recovery->Rate=rate;recovery->Reciprocal=1.0f/rate;
 // GameObjectClass / IRootClass slot 2 Get_Interface: integer behavior id; XMM1 is unrelated float scratch.
 void* behavior=static_cast<GameObjectClass*>(target)->Get_Interface(9);
 if(behavior){ // Signature from call site 0x140592955, slot 27: RCX behavior, DL flag; R8 vtable scratch, R9 volatile.
  Slot<void(*)(void*,std::uint8_t)>(behavior,27)(behavior,1);
 }
 reimpl::original<void(*)(void*)>(0x14038f840)(target);
 auto* motion=object->Motion;if(motion&&motion->Movement) {
#pragma pack(push,4)
  struct Context {float Position[3];U32 Zero;U64 Empty;U32 Defaults[3];U32 One;U64 Zeros[4];U32 Zero48;U64 Flags;U64 Default54;U32 Zero5c,Flags60;U32 Padding64;};
#pragma pack(pop)
  FIELD(Context,Empty,0x10);FIELD(Context,Defaults,0x18);FIELD(Context,One,0x24);FIELD(Context,Zeros,0x28);FIELD(Context,Zero48,0x48);FIELD(Context,Flags,0x4c);FIELD(Context,Default54,0x54);FIELD(Context,Zero5c,0x5c);FIELD(Context,Flags60,0x60);static_assert(sizeof(Context)==0x68);
  Context context{};context.Defaults[0]=context.Defaults[1]=context.Defaults[2]=0x5d5e0b6b;context.One=1;context.Flags=0x3f;context.Default54=0x5d5e0b6b;context.Flags60=0x1000001;
  const float* position=object->Position;
  if(motion->Last!=motion->First){auto& points=motion->First->Points;const I32 count=static_cast<I32>(points.Last-points.First);if(count)position=static_cast<float*>(Get_Entry_Clamped(&points,static_cast<U32>(count-1)));}
  std::memcpy(context.Position,position,12);Set_Unit_Order_UU(motion->Movement,&context,0);
 }
 reimpl::original<void(*)(void*,const char*,std::uint8_t)>(0x1403a8280)(target,engine::graphics::model_names::BaseMesh,1);Set_Model_Resource_Flags_KR(target,1);
 reimpl::original<void(*)(void*,const char*,std::uint8_t)>(0x1403a8280)(target,engine::graphics::model_names::Stealth,0);return true;
}
REIMPL_REPLACE(0x1405926e0,leaf::Activate_Stealth_Recovery_UW);
}

namespace leaf {
void Show_Hack_Superweapon_Dialog_UW(void* self,U32 first,U32 second) {
 struct Panel {std::uint8_t Pad[0x28e0];void* Busy28e0;std::uint8_t Gap28e8[0x20];void* Busy2908;std::uint8_t Gap2910[0x20];void* Busy2930;std::uint8_t Gap2938[0xfc];std::uint8_t Busy2a34;std::uint8_t Gap2a35[0xd3];std::uint8_t Busy2b08;std::uint8_t Gap2b09[0x4f];std::uint8_t Busy2b58;std::uint8_t Gap2b59[0x17];std::uint8_t Active;std::uint8_t Pad2b71[3];U32 First,Second;};
 FIELD(Panel,Busy28e0,0x28e0);FIELD(Panel,Busy2908,0x2908);FIELD(Panel,Busy2930,0x2930);FIELD(Panel,Busy2a34,0x2a34);FIELD(Panel,Busy2b08,0x2b08);FIELD(Panel,Busy2b58,0x2b58);FIELD(Panel,Active,0x2b70);FIELD(Panel,First,0x2b74);FIELD(Panel,Second,0x2b78);
 auto* panel=static_cast<Panel*>(self);if(panel->Busy2b58||panel->Busy2908||panel->Busy2b08||panel->Busy28e0||panel->Busy2930||panel->Busy2a34||panel->Active)return;
 auto get=[](I32 id){return engine::ui::Named_Binding(id);};void* dialog=get(0x3b9);
 if(!leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(dialog)))return;
 // Signatures from call sites 0x1403c88ce/88dd, slots 16/15: RCX dialog, EDX zero; R8 vtable scratch, R9 volatile.
 Slot<void(*)(void*,U32)>(dialog,16)(dialog,0);Slot<void(*)(void*,U32)>(dialog,15)(dialog,0);
 panel->Active=1;panel->First=first;panel->Second=second;
 // Signature from call sites 0x1403c8948/89df/8a77/8bee/8c77, slot 41: RCX widget, RDX Wide, R8B true, R9D zero.
 auto set=[](void* widget,Wide* text){Slot<void(*)(void*,void*,std::uint8_t,U32)>(widget,41)(widget,text,1,0);};
 const I32 ids[]={0x3ba,0x3c3,0x3c4};const char* keys[]={"TEXT_ABILITY_SLOT_HACK_SUPER_WEAPON","TEXT_BUTTON_ACCEPT","TEXT_BUTTON_CANCEL"};
 for(int i=0;i<3;++i)if(void* widget=get(ids[i])){Wide text;Empty(text);Find_Or_Add_Narrow_Localization_UR(localization::Master_As<void>(),keys[i],&text);set(widget,&text);game_stl::Tidy(&text);}
 void* widget=get(0x3bb);const float* dimensions=static_cast<const float*>(statics::Field_Subobject_Or_Null<0x80, 0x2e0>(widget));
 auto* localized=static_cast<Wide*>(Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_HACK_SUPER_WEAPON_DESCRIPTION"));Wide description;CopyWide(description,*localized);
 struct Lines {void* Vtable;Wide* Data;I32 Count;U32 Flags;};FIELD(Lines,Data,8);FIELD(Lines,Count,0x10);FIELD(Lines,Flags,0x14);
 Lines lines{reimpl::at<void>(0x1407ff8e0),nullptr,0,0};
 // Signature from call site 0x1403c8ba3, slot 57: RCX widget, RDX text, XMM2 width, R9D height, stack vector pointer. R8 is volatile after memcpy.
 Slot<void(*)(void*,void*,float,I32,void*)>(widget,57)(widget,&description,dimensions[0],_mm_cvttss_si32(_mm_set_ss(dimensions[1])),&lines);
 I32 count=Owned_Named_Category_Count(0x3bb);if(lines.Count<count)count=lines.Count;for(I32 i=0;i<count;++i)set(get(0x3bb+i),&lines.Data[i]);
 widget=get(0x3c2);I32 money=Round_Float_To_Int(*engine::config::Game_Constants_Field<float,0x12140>());wchar_t buffer[32];leaf::Format_Wide_Counted_IY(buffer,32,reimpl::at<const wchar_t>(0x14085cff0),money);
 Wide amount;Empty(amount);Assign_Wide_Text_TC(&amount,buffer,std::wcslen(buffer));set(widget,&amount);game_stl::Tidy(&amount);
 lines.Vtable=reimpl::at<void>(0x1407ff8e0);if(lines.Data){if(lines.Flags&0x80000000)FreeHeap_UW(ProcessHeap_UW(),0,lines.Data);else reimpl::original<void*(*)(void*,U32)>(0x14001f020)(lines.Data,3);lines.Data=nullptr;lines.Count=0;lines.Flags&=0x80000000;}
 game_stl::Tidy(&description);
}
REIMPL_REPLACE(0x1403c8820,leaf::Show_Hack_Superweapon_Dialog_UW);
}

namespace leaf {
void Print_AI_Goal_UW(void* self) {
 struct Goal {std::uint8_t Pad[0x48];String** Type;float Desire,Original;void* Target;std::uint8_t Gap60[0x10];U32 Started;I32 State;};FIELD(Goal,Type,0x48);FIELD(Goal,Desire,0x50);FIELD(Goal,Original,0x54);FIELD(Goal,Target,0x58);FIELD(Goal,Started,0x70);FIELD(Goal,State,0x74);
 struct View {void* Vtable;Goal* Value;};FIELD(View,Value,8);auto* view=static_cast<View*>(self);
 auto output=[](String& text){Append_Console_Line_UT(statics::AI_Diagnostics_Manager(),&text);};
 auto inlineText=[](String& text,const char* value,U64 size){game_stl::Construct_Empty(&text);std::memcpy(text.Buffer,value,size+1);text.Size=size;};
 auto movedOutput=[&](String& text){String moved;std::memcpy(&moved,&text,sizeof moved);game_stl::Construct_Empty(&text);output(moved);game_stl::Tidy(&moved);game_stl::Tidy(&text);};
 String text;inlineText(text,"Goal",4);output(text);game_stl::Tidy(&text);
 inlineText(text,"Type: ",6);auto* type=*view->Value->Type;AppendText(text,type->c_str(),type->Size);movedOutput(text);
 if(!view->Value->Target){inlineText(text,"Target: GLOBAL",14);output(text);game_stl::Tidy(&text);}
 else {
  inlineText(text,"Target: ",8);String target,joined;void* receiver=view->Value->Target;
  // Signature from call site 0x140691bc7, slot 10: RCX target, RDX output; R8/R9 volatile, RAX returned String pointer.
  void* result=Slot<void*(*)(void*,void*)>(receiver,10)(receiver,&target);
  Concatenate_Moved_Strings_SV(&joined,0,&text,result);output(joined);game_stl::Tidy(&joined);game_stl::Tidy(&text);game_stl::Tidy(&target);
 }
 inlineText(text,"State: ",7);String state,joined;void* table=foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Goal_State);
 // Signature from call site 0x140691d86, slot 5: RCX table, RDX output, R8D enum state; R9 vtable scratch.
 void* result=Slot<void*(*)(void*,void*,I32)>(table,5)(table,&state,view->Value->State);
 Concatenate_Moved_Strings_SV(&joined,0,&text,result);output(joined);game_stl::Tidy(&joined);game_stl::Tidy(&text);game_stl::Tidy(&state);
 char buffer[32];String raw,original,active;
 auto number=[&](String& out,float value){leaf::Format_Narrow_Unbounded_Flagged_IY(buffer,"%lf",static_cast<double>(value));game_stl::Construct_Empty(&out);Assign_String_TA(&out,buffer,std::strlen(buffer));};
 number(raw,view->Value->Desire);number(original,view->Value->Original);float desire=view->Value->Desire;
 if(view->Value->State>0&&desire>0.01f&&desire<40.0f)desire+=(1.0f-(desire-0.01f)/(40.0f-0.01f))*1.6f;number(active,desire);
 HeapText(text,"Current Raw Desire: ",20);AppendText(text,raw.c_str(),raw.Size);movedOutput(text);
 game_stl::Construct_Empty(&text);Assign_String_TA(&text,"Original Raw Desire: ",21);AppendText(text,original.c_str(),original.Size);movedOutput(text);
 game_stl::Construct_Empty(&text);Assign_String_TA(&text,"Active Desire: ",15);AppendText(text,active.c_str(),active.Size);movedOutput(text);
 const U64 seconds=U64{*engine::simulation::Synchronizer_Field<U32,0x0>()-view->Value->Started}/static_cast<U64>(*engine::simulation::Synchronizer_Field<U32,0x20>());const U64 minutes=seconds/60;const U32 remainder=static_cast<U32>(seconds)-static_cast<U32>(minutes)*60;const U64 tens=U64{remainder}/10;
 leaf::Format_Narrow_Unbounded_Flagged_IY(buffer,"%3d:%1d%1d",minutes,tens,remainder-static_cast<U32>(tens)*10);
 String age;game_stl::Construct_Empty(&age);Assign_String_TA(&age,buffer,std::strlen(buffer));game_stl::Construct_Empty(&text);Assign_String_TA(&text,"Age: ",5);AppendText(text,age.c_str(),age.Size);movedOutput(text);
 game_stl::Tidy(&age);game_stl::Tidy(&active);game_stl::Tidy(&original);game_stl::Tidy(&raw);
}
REIMPL_REPLACE(0x1406919a0,leaf::Print_AI_Goal_UW);
}

namespace leaf {
void* Merge_Internet_Player_Lists_UW(void* self) {
 // InternetPlayerStruct: 0x1d8 bytes, account number at +68; constructed/copied/destroyed by recovered routines.
 struct Player {std::uint8_t Pad[0x68];U64 Account;std::uint8_t Tail[0x168];};FIELD(Player,Account,0x68);static_assert(sizeof(Player)==0x1d8);
 struct Source {std::uint8_t Pad[0x2b8];game_stl::Vector<Player> Others;game_stl::Vector<Player> Accounts;};FIELD(Source,Others,0x2b8);FIELD(Source,Accounts,0x2d0);
 struct Players {void* Vtable;Player* Data;I32 Count;U32 Flags;};FIELD(Players,Data,8);FIELD(Players,Count,0x10);FIELD(Players,Flags,0x14);
 StaticGuard(0x140a61bc4,0x1407e7b30);auto& out=*reimpl::at<Players>(0x140a10f28);
 auto clear=[&](){if(out.Data){if(out.Flags&0x80000000)FreeHeap_UW(ProcessHeap_UW(),0,out.Data);else Delete_Internet_Player_PC(out.Data,3);out.Flags&=0x80000000;out.Data=nullptr;out.Count=0;}};clear();
 auto append=[&](const Player* source){
  I32 index=out.Count;const I32 capacity=static_cast<I32>(out.Flags<<1)>>1;
  if(capacity<=index) {
   const I32 growth=(std::max)(capacity/10,10);const U32 next=static_cast<U32>(capacity)+static_cast<U32>(growth);
   if(!next){clear();index=out.Count;}
   else {
    const U64 count=static_cast<U64>(static_cast<std::int64_t>(static_cast<I32>(next)));Player* data;
    if(out.Flags&0x80000000){HANDLE heap=ProcessHeap_UW();data=static_cast<Player*>(out.Data?ReallocateHeap_UW(heap,0,out.Data,count*sizeof(Player)):AllocateHeap_UW(heap,0,count*sizeof(Player)));}
    else {
     const U64 bytes=count>(~U64{0}-8)/sizeof(Player)?~U64{0}:count*sizeof(Player)+8;
     auto* allocation=static_cast<U64*>(reimpl::original<void*(*)(U64)>(0x140769c9c)(bytes));data=nullptr;
     if(allocation){*allocation=count;data=reinterpret_cast<Player*>(allocation+1);for(U64 i=0;i<count;++i)Construct_Internet_Player_UB(&data[i]);}
     if(out.Data){const I32 copies=(std::min)(capacity,static_cast<I32>(next));for(I32 i=0;i<copies;++i)Assign_Configuration_TR(&data[i],&out.Data[i]);if(out.Data)Delete_Internet_Player_PC(out.Data,3);}
    }
    if(!out.Data)index=0;else index=(std::min)(out.Count,static_cast<I32>(next));out.Data=data;out.Flags=(out.Flags&0x80000000)|(next&0x7fffffff);
   }
  }
  out.Count=static_cast<I32>(static_cast<U32>(index)+1);Assign_Configuration_TR(&out.Data[index],source);
 };
 auto* source=static_cast<Source*>(self);
 for(auto* player=source->Accounts.First;player!=source->Accounts.Last;++player){Player local;Copy_Internet_Player_UP(&local,player);Format_Wide_String_TZ(&local,reimpl::at<const wchar_t>(0x140804128),local.Account);append(&local);Destroy_Internet_Player_KO(&local);}
 for(auto* player=source->Others.First;player!=source->Others.Last;++player)append(player);
 return &out;
}
REIMPL_REPLACE(0x14006f7d0,leaf::Merge_Internet_Player_Lists_UW);
}

namespace leaf {
void Destroy_Tactical_HUD_UW(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
 struct Dynamic {void* Vtable;void* Data;I32 Count;U32 Flags;};FIELD(Dynamic,Data,8);FIELD(Dynamic,Count,0x10);FIELD(Dynamic,Flags,0x14);static_assert(sizeof(Dynamic)==24);
#pragma pack(push,1)
 struct ResetFields {std::uint8_t Pad[0xe];U32 ZeroE6;std::uint16_t ZeroEA;std::uint16_t GapEC;std::uint16_t ZeroEE;U32 ZeroF0;std::uint8_t GapF4[8];std::uint8_t ZeroFC;std::uint8_t GapFD[3];U64 Zero100,Zero108;std::uint16_t Zero110;std::uint16_t Gap112;U32 Zero114;U64 Zero118;};
#pragma pack(pop)
 FIELD(ResetFields,ZeroE6,0xe);FIELD(ResetFields,ZeroEA,0x12);FIELD(ResetFields,ZeroEE,0x16);FIELD(ResetFields,ZeroF0,0x18);FIELD(ResetFields,ZeroFC,0x24);FIELD(ResetFields,Zero100,0x28);FIELD(ResetFields,Zero108,0x30);FIELD(ResetFields,Zero110,0x38);FIELD(ResetFields,Zero114,0x3c);FIELD(ResetFields,Zero118,0x40);
 struct HUD {void* Owned[3];Dynamic Draw;std::uint8_t Gap30[0x10];Dynamic Objects;U64 Gap58;void* Ref60;std::uint8_t Gap68[0x18];Dynamic Lines;void* Ref98;std::uint8_t GapA0[0x18];game_stl::Vector<void*> VectorB8;U64 ClearD0;ResetFields Resets;std::uint8_t Gap120[0x10];Dynamic Textures[5][13];void* References748[13];void* References7b0[13];std::uint8_t Gap818[0x10];void* Ref828;std::uint8_t Helper830[0x20];void* Ref850;void* Ref858;void* Ref860;Dynamic Reticles;std::uint8_t Gap880[0x10];U64 Clear890;std::uint8_t Helper898[0x50];game_stl::Vector<void*> Vector8e8;std::uint8_t Helper900[0x28];std::uint8_t Helper928[8];Dynamic Objects930;std::uint8_t Gap948[0x18];U64 Clear960;};
 FIELD(HUD,Owned,0);FIELD(HUD,Draw,0x18);FIELD(HUD,Objects,0x40);FIELD(HUD,Ref60,0x60);FIELD(HUD,Lines,0x80);FIELD(HUD,Ref98,0x98);FIELD(HUD,VectorB8,0xb8);FIELD(HUD,ClearD0,0xd0);FIELD(HUD,Resets,0xd8);FIELD(HUD,Textures,0x130);FIELD(HUD,References748,0x748);FIELD(HUD,References7b0,0x7b0);FIELD(HUD,Ref828,0x828);FIELD(HUD,Helper830,0x830);FIELD(HUD,Ref850,0x850);FIELD(HUD,Ref858,0x858);FIELD(HUD,Ref860,0x860);FIELD(HUD,Reticles,0x868);FIELD(HUD,Clear890,0x890);FIELD(HUD,Helper898,0x898);FIELD(HUD,Vector8e8,0x8e8);FIELD(HUD,Helper900,0x900);FIELD(HUD,Helper928,0x928);FIELD(HUD,Objects930,0x930);FIELD(HUD,Clear960,0x960);
 auto* hud=static_cast<HUD*>(self);Clear_Waypoint_References_UP(self,pass_rdx,pass_r8,pass_r9);hud->ClearD0=0;Clear_Targeting_Reticles_PA(self);
 // Signature from call sites 0x14002e901..0x14002e96f, deleting slot 0: RCX object, EDX flags=1; other registers volatile.
 auto destroy=[](void*& object){if(object){Slot<void*(*)(void*,U32)>(object,0)(object,1);object=nullptr;}};
 for(auto& object:hud->Owned)destroy(object);for(I32 i=0;i<hud->Draw.Count;++i)destroy(static_cast<void**>(hud->Draw.Data)[i]);
 auto clear=[](Dynamic& vector){if(vector.Data){if(vector.Flags&0x80000000)FreeHeap_UW(ProcessHeap_UW(),0,vector.Data);else game_stl::Game_Delete(vector.Data,0);vector.Flags&=0x80000000;vector.Data=nullptr;vector.Count=0;}};clear(hud->Draw);
 hud->Clear890=0;Flush_Resource_References_PB(self);
 hud->Resets.ZeroE6=0;hud->Resets.ZeroEE=0;hud->Resets.ZeroF0=0;hud->Resets.ZeroFC=0;hud->Resets.Zero100=0;hud->Resets.Zero108=0;hud->Resets.Zero110=0;hud->Resets.Zero118=0;hud->Resets.Zero114=0;hud->Resets.ZeroEA=0;
 // Signature from smart-pointer release call sites 0x14002e9e7..0x14002edc8, slot 1: only RCX defined as argument; return ignored.
 auto release=[](void* object){if(object)Slot<void(*)(void*)>(object,1)(object);};
 release(hud->Ref828);hud->Ref828=nullptr;release(hud->Ref850);hud->Ref850=nullptr;release(hud->Ref860);hud->Ref860=nullptr;
 Reset_Owned_Buffer(hud->Helper928);hud->Clear960=0;Reset_Owned_Buffer(hud->Helper928);engine::ui::Install_HUD_Vector(&hud->Objects930,engine::ui::HUD_Vector::Objects);clear(hud->Objects930);
 Tidy_Reference_Vector_MC(hud->Helper900);if(hud->Vector8e8.First)game_stl::Free_Storage(&hud->Vector8e8);engine::ui::Destroy_HUD_Hash(hud->Helper898);
 engine::ui::Install_HUD_Vector(&hud->Reticles,engine::ui::HUD_Vector::Reticles);Tidy_Targeting_Reticles_OU(&hud->Reticles);release(hud->Ref860);release(hud->Ref858);release(hud->Ref850);Tidy_Reference_Vector_MC(hud->Helper830);release(hud->Ref828);
 for(int i=12;i>=0;--i)release(hud->References7b0[i]);for(int i=12;i>=0;--i)release(hud->References748[i]);
 for(int array=4;array>=0;--array)for(int i=12;i>=0;--i){auto& vector=hud->Textures[array][i];engine::ui::Install_HUD_Vector(&vector,engine::ui::HUD_Vector::Textures);Tidy_Texture_References_OU(&vector);}
 if(hud->VectorB8.First)game_stl::Free_Storage(&hud->VectorB8);release(hud->Ref98);engine::ui::Install_HUD_Vector(&hud->Lines,engine::ui::HUD_Vector::Lines);clear(hud->Lines);release(hud->Ref60);engine::ui::Install_HUD_Vector(&hud->Objects,engine::ui::HUD_Vector::Objects);clear(hud->Objects);engine::ui::Install_HUD_Vector(&hud->Draw,engine::ui::HUD_Vector::Draw);clear(hud->Draw);
}
REIMPL_REPLACE(0x14002e8d0,leaf::Destroy_Tactical_HUD_UW);
}

namespace leaf {
bool Build_Terrain_Path_UW(void* self,void* input,void* output) {
 struct Vec3 {float X,Y,Z;};static_assert(sizeof(Vec3)==12);
 struct Link {Vec3 Position;U32 PadC;Link* Next;U64 Gap18;U32 Kind,Id;};FIELD(Link,Next,0x10);FIELD(Link,Kind,0x20);FIELD(Link,Id,0x24);
 struct Input {Link* Head;};FIELD(Input,Head,0);
 struct Record {Vec3 Position,Other;U32 Zero18;float OffsetX,OffsetY,DirectionX,DirectionY;U32 Id,Zero30;};FIELD(Record,OffsetX,0x1c);FIELD(Record,OffsetY,0x20);FIELD(Record,DirectionX,0x24);FIELD(Record,DirectionY,0x28);FIELD(Record,Id,0x2c);static_assert(sizeof(Record)==52);
 struct Path {game_stl::Vector<Record> Points;game_stl::Vector<U32> Ids;U32 Values[5];std::uint8_t Flag;};FIELD(Path,Ids,0x18);FIELD(Path,Values,0x30);FIELD(Path,Flag,0x44);
 struct Owner {std::uint8_t Pad[0xd0];HashMap* Directions;game_stl::Vector<Record> Points;game_stl::Vector<U32> Ids;U32 Values[5];std::uint8_t Flag;std::uint8_t Gap11d[0x43];void** First;void** Last;std::uint8_t Gap170[0x20];I32 Terminal;std::uint8_t NoStart;};FIELD(Owner,Directions,0xd0);FIELD(Owner,Points,0xd8);FIELD(Owner,Ids,0xf0);FIELD(Owner,Values,0x108);FIELD(Owner,Flag,0x11c);FIELD(Owner,First,0x160);FIELD(Owner,Last,0x168);FIELD(Owner,Terminal,0x190);FIELD(Owner,NoStart,0x194);
 struct Direction {HashNode* Next;HashNode* Previous;I32 Key;float X,Y;};FIELD(Direction,Key,0x10);FIELD(Direction,X,0x14);FIELD(Direction,Y,0x18);
 game_stl::Vector<Vec3> positions{};game_stl::Vector<U32> kinds{},ids{};auto* owner=static_cast<Owner*>(self);auto* path=static_cast<Path*>(output);
 for(auto* node=static_cast<Input*>(input)->Head;node;node=node->Next) {
  if(positions.Last==positions.End)Insert_Triple_Vector_TB(&positions,positions.Last,&node->Position);else *positions.Last++=node->Position;
  if(kinds.Last==kinds.End)Insert_Dword_SW(&kinds,kinds.Last,&node->Kind);else *kinds.Last++=node->Kind;
  if(ids.Last==ids.End)Insert_Dword_Reallocate_TA(&ids,ids.Last,&node->Id);else *ids.Last++=node->Id;
 }
 std::reverse(positions.First,positions.Last);std::reverse(kinds.First,kinds.Last);std::reverse(ids.First,ids.Last);
 auto append=[&](const Vec3& point){alignas(8) std::uint8_t storage[176];const Vec3 zero{};auto* record=leaf_h::Construct_Record52(reinterpret_cast<leaf_h::Record52*>(storage),reinterpret_cast<const U32*>(&point),reinterpret_cast<const U32*>(&zero));
  if(path->Points.Last==path->Points.End)Insert_Record52_SZ(&path->Points,path->Points.Last,record);else{leaf_h::ToolTipInfo_Assign(reinterpret_cast<leaf_h::ToolTipInfo*>(path->Points.Last),reinterpret_cast<const leaf_h::ToolTipInfo*>(record));++path->Points.Last;}
 };
 auto squareRoot=[](float value){return foundation::Square_Root(value);};
 U64 index=0;
 if(owner->Last!=owner->First&&!owner->NoStart) {
  const auto* origin=engine::pathfinding::Query().Start;
  append(Vec3{origin[0],origin[1],origin[2]});
  if(positions.size()>1){const auto& a=positions.First[0];const auto& b=positions.First[1];Vec3 delta{b.X-a.X,b.Y-a.Y,b.Z-a.Z};float length=squareRoot((delta.X*delta.X+delta.Y*delta.Y)+delta.Z*delta.Z);float normal=squareRoot((delta.X*delta.X+delta.Y*delta.Y)+delta.Z*delta.Z);
   if(normal>0){const float inverse=1.0f/normal;delta.X*=inverse;delta.Y=inverse*delta.Y;delta.Z*=inverse;}
   float projection=(delta.X*(origin[0]-a.X)+delta.Y*(origin[1]-a.Y))+delta.Z*(origin[2]-a.Z);float distance;
   if(0.0f>projection)distance=0;else distance=_mm_cvtss_f32(_mm_min_ss(_mm_set_ss(length),_mm_set_ss(projection)));
   if(distance>=0&&distance<length){Vec3 point{delta.X*distance+a.X,delta.Y*distance+a.Y,delta.Z*distance+a.Z};append(point);}
  }index=1;
 }
 const float radius=collision::Collision_Object_Width(engine::pathfinding::Query().Object);
 for(;index<positions.size();index=static_cast<U32>(index)+1) {
  append(positions.First[index]);const I32 count=static_cast<I32>(path->Points.Last-path->Points.First);
  if(kinds.First[index]==1) {
   const U32 id=ids.First[index];struct Mode {std::uint8_t Pad[0x18];void* Registry;};FIELD(Mode,Registry,0x18);
   void* object=::collision::Find_Object_By_Id((*engine::modes::Manager_Field<Mode*,0x38>())->Registry,id);
   if(object){const float otherRadius=collision::Collision_Object_Width(object);if(owner->Directions){auto& map=*owner->Directions;auto* node=HashFind(map,static_cast<I32>(id));if(node!=map.Head){auto* direction=reinterpret_cast<Direction*>(node);float x=direction->X,y=direction->Y;const float offsetX=(otherRadius+radius)*x,offsetY=(otherRadius+radius)*y;const float positionX=positions.First[index].X,positionY=positions.First[index].Y;
    auto* point=reinterpret_cast<Record*>(reinterpret_cast<LocomotorSubObject*>(&path->Points)->Key_Or_Default(static_cast<std::uint32_t>(count-1)));point->Id=id;const float magnitude=squareRoot(x*x+y*y);if(magnitude>0){y=(1.0f/magnitude)*y;x=(1.0f/magnitude)*x;}
    point=reinterpret_cast<Record*>(reinterpret_cast<LocomotorSubObject*>(&path->Points)->Key_Or_Default(static_cast<std::uint32_t>(count-1)));point->OffsetX=positionX-offsetX;point->OffsetY=positionY-offsetY;point->DirectionX=x;point->DirectionY=y;
   }}}
  }
 }
 if(owner->Terminal!=0x3fffff&&positions.size()>1){const U64 n=positions.size();const auto& last=positions.First[n-1];const auto& before=positions.First[n-2];Vec3 delta{last.X-before.X,last.Y-before.Y,last.Z-before.Z};Normalize_Vector3_Fast_BP(&delta);delta.X+=last.X;delta.Y+=last.Y;delta.Z+=last.Z;append(delta);}
 Prune_Path_Objects_NQ(self,path);if(&owner->Points!=&path->Points)Assign_Tooltip_Vector_SY(&owner->Points,path->Points.First,path->Points.Last);
 if(&owner->Ids!=&path->Ids){U64 count=path->Ids.size();if(owner->Ids.capacity()<count)Discard_And_Grow_Dwords_ST(&owner->Ids,count);std::memmove(owner->Ids.First,path->Ids.First,count*4);owner->Ids.Last=owner->Ids.First+count;}
 for(int i=0;i<5;++i)owner->Values[i]=path->Values[i];owner->Flag=path->Flag;Draw_Terrain_Path_UT(self);
 if(ids.First)game_stl::Free_Storage(&ids);if(kinds.First)game_stl::Free_Storage(&kinds);if(positions.First)game_stl::Free_Storage(&positions);return true;
}
REIMPL_REPLACE(0x140674870,leaf::Build_Terrain_Path_UW);
}

namespace leaf {
void Update_Recruitment_Panel_UW(void* self) {
 struct Type {std::uint8_t Pad[0x2d];std::uint8_t Excluded;};FIELD(Type,Excluded,0x2d);
 // GameObjectTypeClass icon string at +0x1820 (0x140316f04).
 struct IconType {std::uint8_t Pad[0x1820];String Icon;};FIELD(IconType,Icon,0x1820);
 struct Object {std::uint8_t Pad[0x58];I32 Owner;std::uint8_t Gap5c[0x23c];Type* ObjectType;std::uint8_t Gap2a0[0x97];std::int8_t State;};FIELD(Object,Owner,0x58);FIELD(Object,ObjectType,0x298);FIELD(Object,State,0x337);
 struct Pause {std::uint8_t Pad[0x20];std::uint8_t Active;};FIELD(Pause,Active,0x20);
 // Explicit view of the mode's selected type, independent of ObjectType's shared definition.
 struct ModeFields {void* Vtable;std::uint8_t Gap8[0x10];void* Registry;U64 Gap20;Pause* PauseState;std::uint8_t Gap30[0x20];String Map;std::uint8_t Gap70[0x238];void* SelectedType;};
 FIELD(ModeFields,Registry,0x18);FIELD(ModeFields,PauseState,0x28);FIELD(ModeFields,Map,0x50);FIELD(ModeFields,SelectedType,0x2a8);
 struct Owner {std::uint8_t Pad[0xff8];float Width,Height;};FIELD(Owner,Width,0xff8);FIELD(Owner,Height,0xffc);
 struct Player {std::uint8_t Pad[0x2c8];void** Types;I32 Count;};FIELD(Player,Types,0x2c8);FIELD(Player,Count,0x2d0);
 struct Persistent {std::uint8_t Pad[0x20];I32* Ids;I32 Count;};FIELD(Persistent,Ids,0x20);FIELD(Persistent,Count,0x28);
 struct Campaign {std::uint8_t Pad[0x40];std::uint8_t Units[0x40];Object* Base;};FIELD(Campaign,Units,0x40);FIELD(Campaign,Base,0x80);
 struct Children {void* Vtable;Object** Data;I32 Count;};FIELD(Children,Data,8);FIELD(Children,Count,0x10);
 auto* initial=*engine::modes::Manager_Field<ModeFields*,0x38>();void* registry=initial->Registry;I32 playerId=Current_Pointer_Field_4C(::players::Primary_Field<void>());
 const I32 limit=Player_Population_Limit_PB(registry,playerId);const I32 total=Rounded_Group_Float_Sum_JL(registry,playerId);const I32 removed=(+[](void*, std::int32_t) -> std::int32_t { return static_cast<std::int32_t>(::folded::Return_Zero()); })(registry,playerId);const I32 used=static_cast<I32>(static_cast<U32>(total)-static_cast<U32>(removed));
 wchar_t buffer[132];leaf::Format_Wide_Counted_IY(buffer,128,L"%d/%d",used,limit);
 Wide label;Empty(label);Assign_Wide_Text_TC(&label,buffer,std::wcslen(buffer));Wide copy;CopyWide(copy,label);Set_Component_Text_And_Tidy_MG(7,&copy);CopyWide(copy,label);Set_Component_Text_And_Tidy_MG(0x22f,&copy);
 void* selected=initial->SelectedType;Assign_Wide_Text_TC(&label,L"Unknown",7);
 if(!selected) {
  char filename[256];std::strcpy(filename,initial->Map.c_str());char* cut=foundation::Find_Substring(filename,".t");if(cut)*cut=0;
  cut=foundation::Find_Substring(filename,".T");if(cut)*cut=0;
  char* basename=std::strrchr(filename,0x5c);if(basename)++basename;else basename=filename;
  String key;game_stl::Construct_Empty(&key);Assign_String_TA(&key,"MN",2);AppendText(key,basename,std::strlen(basename));auto* upper=static_cast<String*>(Uppercase_Thread_String_UB(&key));if(&key!=upper)Assign_String_TA(&key,upper->c_str(),upper->Size);
  if(!Find_Or_Add_Localized_Text_UU(localization::Master_As<void>(),&key,&label,1)){
   String fallback;game_stl::Construct_Empty(&fallback);Assign_String_TA(&fallback,basename,std::strlen(basename));upper=static_cast<String*>(Uppercase_Thread_String_UB(&fallback));if(&fallback!=upper)Assign_String_TA(&fallback,upper->c_str(),upper->Size);
   if(fallback.Size>16){fallback.Size=16;const_cast<char*>(fallback.c_str())[16]=0;}
   Wide converted;auto* result=static_cast<Wide*>(Construct_Wide_From_UTF8_BP(&converted,reinterpret_cast<const std::string*>(&fallback)));
   if(&label!=result){game_stl::Tidy(&label);std::memcpy(&label,result,sizeof label);Empty(*result);}game_stl::Tidy(&converted);game_stl::Tidy(&fallback);
  }game_stl::Tidy(&key);
 }else{auto& title=static_cast<::ObjectType*>(selected)->Name;if(&label!=&title)Assign_Wide_Text_TC(&label,title.c_str(),title.Size);}
 CopyWide(copy,label);Set_Component_Text_And_Tidy_MG(8,&copy);
 auto get=[](I32 id){return engine::ui::Named_Binding(id);};void* dialog=get(0x218);
 if(!dialog||leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(dialog))){game_stl::Tidy(&label);return;}
 auto* mode=*engine::modes::Manager_Field<ModeFields*,0x38>();
 // Signatures from call sites 0x14031698e/316f55/3171ed, slot 15: RCX widget, DL flag; remaining registers volatile or vtable scratch.
 auto hidden=[](void* widget,std::uint8_t flag){Slot<void(*)(void*,std::uint8_t)>(widget,15)(widget,flag);};
 if(mode&&mode->PauseState&&mode->PauseState->Active){hidden(dialog,1);game_stl::Tidy(&label);return;}
 Wide button;Empty(button);const char* key=Byte_30_Of_Ptr_1F0_Or_Zero(mode)?"TEXT_BUTTON_BEGIN":"TEXT_BUTTON_CLOSE";Find_Or_Add_Narrow_Localization_UR(localization::Master_As<void>(),key,&button);
 // Signature from call sites 0x1403169e9/31703b/3170a9, slot 41: RCX widget, RDX Wide*, R8B flag, R9D zero.
 auto setText=[](void* widget,Wide* text){Slot<void(*)(void*,void*,std::uint8_t,U32)>(widget,41)(widget,text,1,0);};setText(get(0x219),&button);
 auto tree=NewTree();const I32 slots=Owned_Named_Category_Count(0x21a);
 if(Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())==1){auto* player=static_cast<Player*>(Current_Pointer(::players::Primary_Field<void>()));if(player)for(I32 i=0;i<player->Count;++i)if(player->Types[i])++CountEntry(tree,player->Types[i])->Count;}
 else {
  auto* campaign=static_cast<Campaign*>(Find_Successor_Field_498_Entry(engine::modes::Manager_Field<void,0x0>(),*engine::modes::Manager_Field<void*,0x38>()));Object* base=campaign->Base;I32 id=Current_Pointer_Field_4C(::players::Primary_Field<void>());void* result[4];auto* value=static_cast<Persistent**>(Insert_Persistent_Units_QP(campaign->Units,result,&id));auto* persistent=*value;
  bool any=false;for(I32 i=0;i<persistent->Count;++i)if(persistent->Ids[i]!=0x3fffff){any=true;break;}
  if(any)for(U32 i=0;static_cast<I32>(i)<persistent->Count;++i){const I32 objectId=persistent->Ids[i];if(objectId==0x3fffff)continue;
   auto* object=reimpl::original<Object*(*)(void*,void*,I32)>(0x14028aa50)(engine::modes::Manager_Field<void,0x0>(),*engine::modes::Manager_Field<void*,0x38>(),objectId);
   if(!object||!object->ObjectType||object->ObjectType->Excluded)continue;if(Current_Pointer_Field_4C(::players::Primary_Field<void>())!=object->Owner)continue;
   void* type=GameObject_Get_Effective_Type_OV(object);bool excluded=false;if(object->State!=-1){auto* children=static_cast<Children*>(static_cast<void*>(::gameobject::Get_Transport_Objects(reinterpret_cast<GameObjectClass*>(object))));if(children)for(I32 child=0;child<children->Count;++child)if(children->Data[child]->ObjectType->Excluded){excluded=true;break;}}
   if(excluded)continue;CountNode* found=tree.Head;auto* node=tree.Head->Parent;while(!node->Nil){if(reinterpret_cast<std::uintptr_t>(node->Key)<reinterpret_cast<std::uintptr_t>(type))node=node->Right;else{found=node;node=node->Left;}}if(found->Nil||reinterpret_cast<std::uintptr_t>(type)<reinterpret_cast<std::uintptr_t>(found->Key))found=tree.Head;
   bool subtract=false;if(base){void* effective=GameObject_Get_Effective_Type_OV(object);subtract=Flags_Mask_Test_Or_Call_810(base->ObjectType,effective)==1;}
   if(found==tree.Head){found=CountEntry(tree,type);found->Count=subtract?0xffffffff:1;}else found->Count+=subtract?0xffffffff:1;
  }
 }
 // Signatures from 0x140316f27/316f47/3171de, slot 20: RCX widget, RDX image path, R8D zero; R9 is scratch/volatile.
 auto image=[](void* widget,const char* name){Slot<void(*)(void*,const char*,U32)>(widget,20)(widget,name,0);};
 // Signatures from 0x140316f6b/316fa1/317013, slot 16: RCX widget, DL disabled; call target held in R8 is scratch.
 auto disable=[](void* widget,std::uint8_t flag){Slot<void(*)(void*,std::uint8_t)>(widget,16)(widget,flag);};
 U32 displayed=0;bool full=false;
 for(auto* node=tree.Head->Left;node!=tree.Head;node=Next(node)){
  void* type=node->Key;I32 count=static_cast<I32>(node->Count);void* widget=get(static_cast<I32>(displayed)+0x21a);if(!widget)continue;
  String icon;Copy_String_Construct(&icon,&static_cast<IconType*>(type)->Icon);image(widget,icon.Size?icon.c_str():"i_button_temporary.tga");hidden(widget,0);
  alignas(8) float color[4];if(count<0){disable(widget,1);count=static_cast<I32>(0-static_cast<U32>(count));engine::graphics::Color_Constructor<float*(*)(float*,I32,I32,I32,I32)>(color,128,128,128,255);}else{disable(widget,0);engine::graphics::Color_Constructor<float*(*)(float*,I32,I32,I32,I32)>(color,255,255,255,255);}
  // Signature from 0x140316f96/316fca, slot 2: RCX widget, RDX color; R8/R9 volatile after color construction.
  Slot<void(*)(void*,const void*)>(widget,2)(widget,color);
  I32 kind=*engine::modes::Manager_Field<I32,0x1c>();mode=*engine::modes::Manager_Field<ModeFields*,0x38>();if(mode){ // Signature from 0x140316fed, GameModeClass slot 28 Get_Mode_Type: RCX mode only, EAX enum.
   kind=Slot<I32(*)(void*)>(mode,28)(mode);
  }
  I32 cost=Field_Pair_By_Index(type,kind);if(cost>0&&static_cast<I32>(static_cast<U32>(limit)-static_cast<U32>(used))<cost)disable(widget,1);
  // Signature from 0x140317021, slot 61: RCX widget, EDX count, R8/R9 volatile.
  Slot<void(*)(void*,I32)>(widget,61)(widget,count);
  if(count==1)setText(widget,nullptr);else{wchar_t number[12];leaf::Format_Wide_Counted_IY(number,6,L"x%d",count);Wide text;Empty(text);Assign_Wide_Text_TC(&text,number,std::wcslen(number));setText(widget,&text);game_stl::Tidy(&text);}
  Set_Pointer_Slot_RX(widget,type,0);++displayed;game_stl::Tidy(&icon);if(slots<=static_cast<I32>(displayed)){full=true;break;}
 }
 const U32 populated=displayed;if(!full)for(;static_cast<I32>(displayed)<slots;++displayed)if(void* widget=get(static_cast<I32>(displayed)+0x21a)){image(widget,nullptr);hidden(widget,1);Set_Pointer_Slot_RX(widget,nullptr,0);}
 I32 rows=(static_cast<I32>(populated)-1)/4;if(rows<0)rows=0;if(rows>4)rows=4;
 // Signature from 0x14031722c, slot 96: RCX panel, EDX row; other argument registers volatile.
 Slot<void(*)(void*,I32)>(dialog,96)(dialog,rows);
 struct Vec3 {float X,Y,Z;};Vec3 scale{1,1,1};auto* owner=static_cast<Owner*>(self);Vec3 position{-owner->Width/2.0f,owner->Height/2.0f-100.0f,0};
 // Signature from 0x14031729d, slot 25: RCX panel, RDX position, R8 scale; R9 volatile.
 Slot<void(*)(void*,const void*,const void*)>(dialog,25)(dialog,&position,&scale);
 float matrix[12]={1,0,0,0,0,1,0,static_cast<float>(4-rows)*46.0f,0,0,1,0};
 if(void* widget=get(0x219)){struct Widget {std::uint8_t Pad[0xa0];U32 Id;};FIELD(Widget,Id,0xa0);U32 id=static_cast<Widget*>(widget)->Id;leaf::Forward_Index_Flag_To_Sub_C8_Entry(dialog,static_cast<std::int32_t>(id),1);leaf::Store_Record_Via_Field_C8_R(dialog,std::bit_cast<std::int32_t>(id),matrix);}
 DeleteTree(tree);game_stl::Tidy(&button);game_stl::Tidy(&label);
}
REIMPL_REPLACE(0x140316260,leaf::Update_Recruitment_Panel_UW);
}
