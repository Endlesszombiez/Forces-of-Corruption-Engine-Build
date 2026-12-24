#include "game/leaf/leaf_s/leaf_api_s.hpp"
#include "game/leaf/leaf_t/leaf_api_t.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/pathfinding/space_pathfinder.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/collision/object_extents.hpp"
#include <bit>
#include <charconv>
#include "game/modes/movement_debug.hpp"
#include "game/collision/collision_common.hpp"
#include "game/render/model_link.hpp"
#include "game/modes/fogged_models.hpp"
#include "game/foundation/identity_affine.hpp"
#include "game/foundation/memory.hpp"
#include "game/foundation/name_references.hpp"
#include "game/foundation/bitfield_enums.hpp"
#include "game/audio/speech_database.hpp"
#include "game/text/text_crawl.hpp"
#include "game/ui/ime_locale_indicator.hpp"
#include "game/ui/editbox.hpp"
#include "game/render/startup_window.hpp"
#include "game/render/asset_manager_state.hpp"
#include "game/config/production.hpp"
#include "game/foundation/database_byte.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/lua/script/member_map.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/modes/resources.hpp"
#include "game/platform/steam_context.hpp"
#include "game/ui/pushbutton.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/ui/custom_image.hpp"
#include "game/render/draw_text.hpp"
#include "game/render/texture_rect.hpp"
#include "game/foundation/tokenization.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/foundation/formatting.hpp"
#include "game/render/hardware_detection.hpp"
#include "game/render/graphics_startup.hpp"
#include "game/application/startup_settings.hpp"
#include "game/profile/player_profile.hpp"
#include "game/render/camera_fitting.hpp"
#include "game/render/hardware_capture.hpp"
#include "game/render/light_shadow.hpp"
#include "game/localization/database.hpp"
#include "game/players/registry_access.hpp"
#include "leaf_api_tz.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_tr/leaf_api_tr.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_th/leaf_api_th.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include <cstddef>
#include <cstring>
#include <cwchar>
namespace {
// Original class names unknown; fields follow the load/store offsets.
struct Reference_Owner_TZ { std::uint8_t Pad[0xe0]; void* Object; game_stl::String Name; };
static_assert(offsetof(Reference_Owner_TZ,Object)==0xe0);
static_assert(offsetof(Reference_Owner_TZ,Name)==0xe8);
struct Qword_Owner_TZ { std::uint8_t Pad[0x1c0]; game_stl::Vector<std::uint64_t> Values; };
static_assert(offsetof(Qword_Owner_TZ,Values)==0x1c0);
struct Object_Id_TZ { std::uint8_t Pad[0x50]; std::uint32_t Id; };
static_assert(offsetof(Object_Id_TZ,Id)==0x50);
struct Matrix_TZ { std::uint8_t Data[0x30]; };
static_assert(sizeof(Matrix_TZ)==0x30);
struct Weighted_Object_TZ { std::uint8_t Pad[0x80]; double Weight; };
static_assert(offsetof(Weighted_Object_TZ,Weight)==0x80);
struct Weight_Owner_TZ { std::uint8_t Pad[0x30]; std::uint8_t Listener[0x18]; game_stl::Vector<std::uint64_t> Objects; };
static_assert(offsetof(Weight_Owner_TZ,Listener)==0x30);
static_assert(offsetof(Weight_Owner_TZ,Objects)==0x48);
}
namespace leaf {
std::uintptr_t Update_Postprocess_Forward_TZ(float delta) { return Update_Postprocess_TR(delta); }
REIMPL_REPLACE(0x14013ebd0,leaf::Update_Postprocess_Forward_TZ);
void* Construct_Wide_Text_TZ(void* self,const wchar_t* text) {
 auto* s=static_cast<game_stl::WString*>(self); s->Capacity=7; s->Pointer=nullptr; s->Size=0;
 Assign_Wide_Text_TC(s,text,std::wcslen(text)); return self;
}
REIMPL_REPLACE(0x14008c720,leaf::Construct_Wide_Text_TZ);
// The original's byte read from its own home area is unused by 0x140058010.
void* Concatenate_Moved_Text_TZ(void* output,void* left,void* right) { Concatenate_Moved_Strings_SV(output,0,left,right); return output; }
REIMPL_REPLACE(0x1405b43a0,leaf::Concatenate_Moved_Text_TZ);
void* Set_Referenced_Object_Name_TZ(void* self,void* object,const char* name) {
 auto* s=static_cast<Reference_Owner_TZ*>(self);
 if(s->Object!=object) {
  // Signature from call site 0x1401364ec: only RCX survives; slot 1 release.
  if(s->Object) (*static_cast<void(***)(void*)>(s->Object))[1](s->Object);
  s->Object=object;
  // Signature from call site 0x140136501: RCX=new object; slot 0 addref.
  if(object) (*static_cast<void(***)(void*)>(object))[0](object);
 }
 return Assign_String_TA(&s->Name,name,std::strlen(name));
}
REIMPL_REPLACE(0x1401364c0,leaf::Set_Referenced_Object_Name_TZ);
std::uintptr_t Get_Referenced_Object_Name_TZ(void* self,void** object,void* name) {
 auto* s=static_cast<Reference_Owner_TZ*>(self); std::uintptr_t result=0;
 if(object) { *object=s->Object; result=reinterpret_cast<std::uintptr_t>(s->Object); }
 if(name && name!=&s->Name) return reinterpret_cast<std::uintptr_t>(Assign_String_TA(name,s->Name.c_str(),s->Name.Size));
 return result; // Incoming undefined RAX is zero on the no-output path (rule 5).
}
REIMPL_REPLACE(0x140136540,leaf::Get_Referenced_Object_Name_TZ);
void* Construct_Object_Key_TZ(void* output,void* object) {
 // Original %d consumes the signed interpretation of these uint32 ID bits.
 char buffer[32]="OBJECT_";
 const auto id=std::bit_cast<std::int32_t>(static_cast<Object_Id_TZ*>(object)->Id);
 const auto formatted=std::to_chars(buffer+7,buffer+sizeof(buffer),id);
 auto* s=static_cast<game_stl::String*>(output); s->Capacity=15; s->Pointer=nullptr; s->Size=0;
 Assign_String_TA(s,buffer,static_cast<std::uint64_t>(formatted.ptr-buffer)); return output;
}
REIMPL_REPLACE(0x1404dc3a0,leaf::Construct_Object_Key_TZ);
void* Get_Byte_Singleton_TZ() { return foundation::Database_Byte(); }
REIMPL_REPLACE(0x14004fb30,leaf::Get_Byte_Singleton_TZ);
void Resize_Matrices_TZ(void* self,std::uint64_t count) {
 auto* v=static_cast<game_stl::Vector<Matrix_TZ>*>(self);
 if(count<v->size()) v->Last=v->First+count;
 else if(count>v->size()) { if(count>v->capacity()) Grow_Matrices_SZ(v,count); else v->Last=v->Last+(count-v->size()); }
}
REIMPL_REPLACE(0x140148af0,leaf::Resize_Matrices_TZ);
void Resize_Words_TZ(void* self,std::uint64_t count) {
 auto* v=static_cast<game_stl::Vector<std::uint16_t>*>(self);
 if(count<v->size()) v->Last=v->First+count;
 else if(count>v->size()) { if(count>v->capacity()) Grow_Word_Vector_TC(v,count); else { auto n=count-v->size(); std::memset(v->Last,0,n*2); v->Last+=n; } }
}
REIMPL_REPLACE(0x140153b50,leaf::Resize_Words_TZ);
void Resize_Qwords_TZ(void* self,std::uint64_t count) {
 auto* v=static_cast<game_stl::Vector<std::uint64_t>*>(self);
 if(count<v->size()) v->Last=v->First+count;
 else if(count>v->size()) { if(count>v->capacity()) Grow_Zero_Qwords_SV(v,count); else { auto n=count-v->size(); if(n) std::memset(v->Last,0,n*8); v->Last+=n; } }
}
REIMPL_REPLACE(0x140170d60,leaf::Resize_Qwords_TZ);

void Set_Optional_Global_Text_TZ(void* self) {engine::ui::Set_IME_Locale_Text(self);}

REIMPL_REPLACE(0x1401f8430,leaf::Set_Optional_Global_Text_TZ);
std::uintptr_t Add_Weight_And_Attach_TZ(void*,void* object,float weight,void* owner) {
 auto* target=static_cast<Weighted_Object_TZ*>(object); target->Weight=static_cast<double>(weight)+target->Weight;
 auto* s=static_cast<Weight_Owner_TZ*>(owner); auto& v=s->Objects; const auto value=reinterpret_cast<std::uint64_t>(object);
 if(v.Last!=v.End) { *v.Last=value; ++v.Last; } else Insert_Qword_Vector_TB(&v,v.Last,&value);
 return Attach_Signal_If_Present_QP(statics::Signal_Generator(),object,owner?s->Listener:nullptr,0);
}
REIMPL_REPLACE(0x14069ca70,leaf::Add_Weight_And_Attach_TZ);
}

#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_pz/leaf_api_pz.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_tf/leaf_api_tf.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
namespace {
struct Event_Record_TZ { std::uint8_t Pad[0x20]; std::uint32_t Kind; std::uint32_t Unknown24; std::uint32_t Value; };
static_assert(offsetof(Event_Record_TZ,Kind)==0x20); static_assert(offsetof(Event_Record_TZ,Value)==0x28);
struct Active_Event_TZ { std::uint8_t Pad[0x28]; Event_Record_TZ* Event; std::uint8_t Gap[0x8e]; std::uint8_t Active; };
static_assert(offsetof(Active_Event_TZ,Event)==0x28); static_assert(offsetof(Active_Event_TZ,Active)==0xbe);
struct Dword_Output_TZ { std::uint8_t Pad[0x10]; std::uint32_t Count; };
static_assert(offsetof(Dword_Output_TZ,Count)==0x10);
struct Triple_TZ { std::uint32_t Value[3]; }; static_assert(sizeof(Triple_TZ)==12);
struct Triple_Owner_TZ { void* Vtable; std::uint8_t Flag; std::uint8_t Pad[7]; game_stl::Vector<Triple_TZ> Values; };
static_assert(offsetof(Triple_Owner_TZ,Flag)==8); static_assert(offsetof(Triple_Owner_TZ,Values)==0x10);
struct Manager_Owner_TZ { std::uint8_t Pad[0x38]; game_stl::Vector<void*> Managers; };
static_assert(offsetof(Manager_Owner_TZ,Managers)==0x38);
struct Triple_Vector_Pair_TZ { game_stl::Vector<Triple_TZ> First; game_stl::Vector<Triple_TZ> Second; };
static_assert(sizeof(Triple_Vector_Pair_TZ)==0x30); static_assert(offsetof(Triple_Vector_Pair_TZ,Second)==0x18);
struct Copy_Record80_TZ { std::uint32_t Prefix[7]; std::uint8_t Padding[4]; std::uint64_t Link; std::uint32_t Values[4]; std::uint64_t Tail[3]; };
static_assert(offsetof(Copy_Record80_TZ,Link)==0x20); static_assert(offsetof(Copy_Record80_TZ,Values)==0x28); static_assert(offsetof(Copy_Record80_TZ,Tail)==0x38); static_assert(sizeof(Copy_Record80_TZ)==0x50);
struct Tree_Node_TZ { Tree_Node_TZ* Left; Tree_Node_TZ* Parent; Tree_Node_TZ* Right; std::uint8_t Color; std::uint8_t Nil; std::uint8_t Pad[6]; std::uint32_t Key; std::uint8_t Gap[4]; void* Value; };
static_assert(offsetof(Tree_Node_TZ,Nil)==0x19); static_assert(offsetof(Tree_Node_TZ,Key)==0x20); static_assert(offsetof(Tree_Node_TZ,Value)==0x28);
struct Crawl_Map_TZ { std::uint8_t Pad[0x30]; Tree_Node_TZ* Head; std::uint64_t Size; };
static_assert(offsetof(Crawl_Map_TZ,Head)==0x30); static_assert(offsetof(Crawl_Map_TZ,Size)==0x38);
struct Named_Event_TZ { std::uint8_t Pad[0x4f]; std::uint8_t Flag; std::uint8_t Gap[0x290]; game_stl::String Name; };
static_assert(offsetof(Named_Event_TZ,Flag)==0x4f); static_assert(offsetof(Named_Event_TZ,Name)==0x2e0);
struct Event_Node_TZ { Event_Node_TZ* Next; void* Prev; std::uint64_t Id; Named_Event_TZ* Event; };
static_assert(offsetof(Event_Node_TZ,Next)==0); static_assert(offsetof(Event_Node_TZ,Event)==0x18);
struct Event_List_TZ { std::uint8_t Pad[0x20]; Event_Node_TZ* Head; };
static_assert(offsetof(Event_List_TZ,Head)==0x20);
struct Mask_Object_TZ { std::uint8_t Pad[0x50]; std::uint32_t Mask; };
static_assert(offsetof(Mask_Object_TZ,Mask)==0x50);
struct Mask_Node_TZ { Mask_Node_TZ* Next; void* Prev; std::uint32_t Id; std::uint32_t Pad; Mask_Object_TZ* Object; };
static_assert(offsetof(Mask_Node_TZ,Id)==0x10); static_assert(offsetof(Mask_Node_TZ,Object)==0x18);
struct Mask_List_TZ { std::uint8_t Pad[0x18]; Mask_Node_TZ* Head; };
static_assert(offsetof(Mask_List_TZ,Head)==0x18);
struct Key_Record48_TZ { std::uint8_t Prefix[0x10]; leaf_h::RecordKey Key; };
static_assert(offsetof(Key_Record48_TZ,Key)==0x10); static_assert(sizeof(Key_Record48_TZ)==0x30);
struct Player_Record_TZ { std::uint8_t Pad[0x4c]; std::uint32_t Id; std::uint8_t Gap[0x12]; std::uint8_t Enabled; };
static_assert(offsetof(Player_Record_TZ,Id)==0x4c); static_assert(offsetof(Player_Record_TZ,Enabled)==0x62);
struct Player_Records_TZ { std::uint8_t Pad[0x18]; Triple_TZ* Records; game_stl::String Name; std::uint32_t Hash; std::uint8_t Active; std::uint8_t Gap[3]; std::int32_t Count; };
static_assert(offsetof(Player_Records_TZ,Records)==0x18); static_assert(offsetof(Player_Records_TZ,Name)==0x20); static_assert(offsetof(Player_Records_TZ,Hash)==0x40); static_assert(offsetof(Player_Records_TZ,Active)==0x44); static_assert(offsetof(Player_Records_TZ,Count)==0x48);
}
namespace leaf {
bool Get_Active_Event_TZ(void* self,std::uint32_t* kind,std::uint32_t* value,void* ids,void* name) {
 *value=0; static_cast<Dword_Output_TZ*>(ids)->Count=0; Assign_String_TA(name,"",0);
 auto* s=static_cast<Active_Event_TZ*>(self); if(!s->Active || !s->Event) return false;
 auto* event=s->Event; *value=event->Value; *kind=event->Kind;
 const char* text=reimpl::original<const char*(*)(std::int32_t)>(0x140512c10)(static_cast<std::int32_t>(event->Kind));
 Assign_String_TA(name,text,std::strlen(text)); Assign_Dword_Vector_BT(ids,Collect_Unflagged_Object_Ids_PZ(event)); return true;
}
REIMPL_REPLACE(0x1402c10f0,leaf::Get_Active_Event_TZ);
void* Assign_Triple_Record_Owner_TZ(void* self,const void* source) {
 auto* d=static_cast<Triple_Owner_TZ*>(self); const auto* s=static_cast<const Triple_Owner_TZ*>(source); d->Flag=s->Flag;
 if(&d->Values!=&s->Values) { auto bytes=static_cast<std::size_t>(reinterpret_cast<const char*>(s->Values.Last)-reinterpret_cast<const char*>(s->Values.First)); auto* first=d->Values.First;
 if(d->Values.capacity()<s->Values.size()) { Reset_Record12_Capacity_SX(&d->Values,s->Values.size()); first=d->Values.First; }
 std::memmove(first,s->Values.First,bytes); d->Values.Last=reinterpret_cast<Triple_TZ*>(reinterpret_cast<char*>(first)+bytes); }
 return self;
}
REIMPL_REPLACE(0x1402c71f0,leaf::Assign_Triple_Record_Owner_TZ);
void Add_Tactical_Manager_TZ(void* self,void* object) {
 if(!object) return; auto& v=static_cast<Manager_Owner_TZ*>(self)->Managers; auto* old_end=v.Last; auto* found=old_end;
 for(auto* p=v.First;p!=v.Last;++p) { if(Find_Global_Child_SF(*p)==object) { found=p; break; } found=v.Last; }
 if(found!=old_end) return;
 // Signature from call site 0x1404b09b7: RCX=object, EAX read; slot 28.
 const auto id=(*static_cast<std::int32_t(***)(void*)>(object))[28](object);
 void* manager=Create_Tactical_AI_Manager_OD(id,self); if(manager) { if(v.Last!=v.End) { *v.Last=manager; ++v.Last; } else Insert_Qword_SV(&v,v.Last,&manager); }
}
REIMPL_REPLACE(0x1404b0950,leaf::Add_Tactical_Manager_TZ);
void Destroy_Triple_Vector_Pairs_TZ(void* self) {
    engine::graphics::Destroy_Polygons(self);
}
std::uint32_t Add_Copied_Record_TZ(void* self,const void* source) {
 auto* v=static_cast<game_stl::Vector<void*>*>(self); auto index=static_cast<std::uint32_t>(v->size());
 auto* record=static_cast<Copy_Record80_TZ*>(game_stl::Game_New(0x50)); const auto* s=static_cast<const Copy_Record80_TZ*>(source);
 if(record) { for(unsigned i=0;i<7;++i) record->Prefix[i]=s->Prefix[i]; record->Link=s->Link; for(unsigned i=0;i<4;++i) record->Values[i]=s->Values[i]; for(auto& value:record->Tail) value=0; }
 if(v->Last!=v->End) { *v->Last=record; ++v->Last; } else Insert_Qword_SV(v,v->Last,&record); return index;
}
REIMPL_REPLACE(0x140674110,leaf::Add_Copied_Record_TZ);
void* Clone_Named_Text_Crawl_TZ(void* self,const void* name) {return engine::text::Clone_Text_Crawl(*static_cast<engine::text::Crawl_Manager*>(self),*static_cast<const game_stl::String*>(name));}
REIMPL_REPLACE(0x140489c40,leaf::Clone_Named_Text_Crawl_TZ);
void Set_Event_Name_Flag_TZ(void* self,const char* name,std::uint8_t flag) {
 game_stl::String text; text.Pointer=nullptr; text.Size=0; text.Capacity=15; Assign_String_TA(&text,name,std::strlen(name)); auto* s=static_cast<Event_List_TZ*>(self);
 for(auto* node=s->Head->Next;node!=s->Head;node=node->Next) { auto* event=node->Event; if(event && text.Size==event->Name.Size && std::memcmp(text.c_str(),event->Name.c_str(),text.Size)==0) event->Flag=flag; }
 if(text.Capacity>=16) game_stl::Deallocate_Bytes(text.Pointer,text.Capacity+1);
}
REIMPL_REPLACE(0x14052ee40,leaf::Set_Event_Name_Flag_TZ);
void Collect_Matching_Mask_Ids_TZ(void* self,std::uint32_t mask,void* output) {
 auto* v=static_cast<game_stl::Vector<std::uint32_t>*>(output); if(v->size()) v->Last=v->First; auto* s=static_cast<Mask_List_TZ*>(self);
 for(auto* node=s->Head->Next;node!=s->Head;node=node->Next) { const auto id=node->Id; if((node->Object->Mask&mask)==mask) { if(v->Last==v->End) Insert_Dword_Reallocate_TA(v,v->Last,&id); else { *v->Last=id; ++v->Last; } } }
}
REIMPL_REPLACE(0x140537e60,leaf::Collect_Matching_Mask_Ids_TZ);
bool Remove_Matching_Keys_TZ(void* self,const void* key,const std::int32_t* index) {
 auto* v=static_cast<game_stl::Vector<Key_Record48_TZ>*>(Tree_Vector_Value_TA(self,index)); std::int32_t count=0;
 for(auto* p=v->First;p!=v->Last;) { if(leaf_h::Record_Key_Equal(&p->Key,static_cast<const leaf_h::RecordKey*>(key))) { for(auto* next=p+1;next!=v->Last;++next) *(next-1)=*next; Clear_Object_Key_Record(&(v->Last-1)->Key); --v->Last; ++count; } else ++p; } return count>0;
}
REIMPL_REPLACE(0x1403fda70,leaf::Remove_Matching_Keys_TZ);
void Set_Name_And_Player_Records_TZ(void* self,const char* name) { engine::modes::Begin_Vote(self,name); }
}

#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_mp/leaf_api_mp.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_tv/leaf_api_tv.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
namespace {
// GUIGadgetEditboxClass (RTTI 0x1408503c8), destruction and IME paths.
struct Editbox_TZ { void* Vtable; std::uint8_t Pad08[0x90]; game_stl::WString FileText; std::uint8_t GapB8[12]; float ColorA[4]; float ColorB[4]; std::uint8_t GapE4[12]; game_stl::WString Text; std::uint8_t Gap110[4]; std::uint32_t State114; std::uint8_t Dirty; std::uint8_t Gap119[3]; std::uint32_t Mode; std::int32_t Selection; std::uint8_t Gap124[0x1c]; game_stl::WString Display; std::uint8_t Rectangles[0x18]; std::uint8_t DrawText[0xc8]; std::uint8_t Ime[0x80]; std::uint8_t Active; std::uint8_t ImeEnabled; };
static_assert(offsetof(Editbox_TZ,FileText)==0x98); static_assert(offsetof(Editbox_TZ,ColorA)==0xc4); static_assert(offsetof(Editbox_TZ,ColorB)==0xd4); static_assert(offsetof(Editbox_TZ,Text)==0xf0); static_assert(offsetof(Editbox_TZ,State114)==0x114); static_assert(offsetof(Editbox_TZ,Dirty)==0x118); static_assert(offsetof(Editbox_TZ,Mode)==0x11c); static_assert(offsetof(Editbox_TZ,Selection)==0x120); static_assert(offsetof(Editbox_TZ,Display)==0x140); static_assert(offsetof(Editbox_TZ,Rectangles)==0x160); static_assert(offsetof(Editbox_TZ,DrawText)==0x178); static_assert(offsetof(Editbox_TZ,Ime)==0x240); static_assert(offsetof(Editbox_TZ,Active)==0x2c0); static_assert(offsetof(Editbox_TZ,ImeEnabled)==0x2c1);
// GUIGadgetCustomImageClass, RTTI 0x1408505b0.
struct Custom_Image_TZ { std::uint8_t Base[0x98]; std::uint8_t RectangleA[0x90]; float Color[4]; game_stl::Vector<void*> Entries; std::uint8_t RectangleB[0x90]; std::uint8_t Draw[0xc8]; std::uint16_t Flags; std::uint8_t Gap2AA[6]; game_stl::String Name; game_stl::WString WideName; };
static_assert(offsetof(Custom_Image_TZ,RectangleA)==0x98); static_assert(offsetof(Custom_Image_TZ,Color)==0x128); static_assert(offsetof(Custom_Image_TZ,Entries)==0x138); static_assert(offsetof(Custom_Image_TZ,RectangleB)==0x150); static_assert(offsetof(Custom_Image_TZ,Draw)==0x1e0); static_assert(offsetof(Custom_Image_TZ,Flags)==0x2a8); static_assert(offsetof(Custom_Image_TZ,Name)==0x2b0); static_assert(offsetof(Custom_Image_TZ,WideName)==0x2d0);
struct Pair64_TZ { std::uint64_t Value; std::uint32_t First; std::uint32_t Second; }; static_assert(sizeof(Pair64_TZ)==0x10);
struct Type_Name_TZ { std::uint8_t Pad[0xf8]; game_stl::String Name; }; static_assert(offsetof(Type_Name_TZ,Name)==0xf8);
}
namespace leaf {
void Destroy_Editbox_TZ(void* self) {engine::ui::Delete_Editbox(self,0);}
REIMPL_REPLACE(0x1401e4190,leaf::Destroy_Editbox_TZ);
void* Construct_Custom_Image_TZ(void* self) {
    Bind_Custom_Image_Production_Sound(); return engine::ui::Construct_Custom_Image(self);
}
REIMPL_REPLACE(0x1401e9a80,leaf::Construct_Custom_Image_TZ);
std::uintptr_t Enable_Ime_TZ(void* self,std::uintptr_t,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
 auto* s=static_cast<Editbox_TZ*>(self); s->ImeEnabled=1; s->Mode=15; s->Dirty=1;
 if(s->Active) { Propagate_Object_Color_TD(self,0); return 0; }
 // Signature from tail call 0x1401e5175: RCX=IME member, RDX=color; preserve R8/R9 per rule 9.
 using Fn=std::uintptr_t(*)(void*,void*,std::uintptr_t,std::uintptr_t);
 return (*reinterpret_cast<Fn**>(s->Ime))[5](s->Ime,s->ColorA,pass_r8,pass_r9);
}
REIMPL_REPLACE(0x1401f42d0,leaf::Enable_Ime_TZ);
void Reallocate_Pair64_Vector_TZ(void* self,std::uint64_t capacity) {
 auto* v=static_cast<game_stl::Vector<Pair64_TZ>*>(self); auto count=v->size(); auto* memory=static_cast<Pair64_TZ*>(Allocate_Count_Records_16_IY(self,capacity)); auto* out=memory;
 // 0x1404bdf00 is a nonthrowing three-field copy; its constructed-prefix cleanup is unreachable.
 for(auto* in=v->First,*end=v->Last;in!=end;++in,++out) reimpl::original<void*(*)(void*,void*)>(0x1404bdf00)(out,in);
 Reset_Pair64_Storage_ST(v,memory,count,capacity);
}
REIMPL_REPLACE(0x140619ee0,leaf::Reallocate_Pair64_Vector_TZ);
// Native implementation in game/foundation/string_records.cpp.
void* Construct_Game_Object_Type_Key_TZ(void* self,void* output) {
 const auto& name=static_cast<Type_Name_TZ*>(self)->Name;
 struct Text {game_stl::String Value;Text(){game_stl::Construct_Empty(&Value);}~Text(){game_stl::Tidy(&Value);}} text;
 Assign_String_TA(&text.Value,"GameObjectType_",15);
 if(name.Size)Grow_String_Append_SW(&text.Value,name.Size,0,name.c_str(),name.Size);
 struct Buffer {char* Value;explicit Buffer(std::size_t bytes):Value(static_cast<char*>(foundation::Allocate(bytes))){}~Buffer(){foundation::Deallocate(Value);}} input(text.Value.Size+1),buffer(text.Value.Size+1);
 std::strcpy(input.Value,text.Value.c_str());buffer.Value[0]=0;
 // Original delimiter is exactly ASCII space; retain strtok continuation semantics.
 for(char* token=foundation::Tokenize(input.Value," ");token;token=foundation::Tokenize(nullptr," "))std::strcat(buffer.Value,token);
 auto* result=static_cast<game_stl::String*>(output);game_stl::Construct_Empty(result);
 Assign_String_TA(result,buffer.Value,std::strlen(buffer.Value));return output;
}
REIMPL_REPLACE(0x140373120,leaf::Construct_Game_Object_Type_Key_TZ);
}

#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_lr/leaf_api_lr.hpp"
#include "game/leaf/leaf_cc/leaf_api_cc.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_tw/leaf_api_tw.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include <intrin.h>
namespace {
struct Game_TLS_TZ { std::uint8_t Pad[0x38]; game_stl::String Trimmed; std::uint32_t Flags; };
static_assert(offsetof(Game_TLS_TZ,Trimmed)==0x38); static_assert(offsetof(Game_TLS_TZ,Flags)==0x58);
struct Name_Node_TZ { Name_Node_TZ* Next; Name_Node_TZ* Prev; game_stl::String Name; void* Object; };
static_assert(sizeof(Name_Node_TZ)==0x38); static_assert(offsetof(Name_Node_TZ,Object)==0x30);
struct Name_Hash_TZ { std::uint8_t Flag; std::uint8_t Pad[3]; float Load; Name_Node_TZ* Head; std::uint64_t Size; game_stl::Vector<std::uint64_t> Buckets; std::uint64_t Mask; std::uint64_t Max; };
static_assert(sizeof(Name_Hash_TZ)==0x40); static_assert(offsetof(Name_Hash_TZ,Load)==4); static_assert(offsetof(Name_Hash_TZ,Head)==8); static_assert(offsetof(Name_Hash_TZ,Size)==0x10); static_assert(offsetof(Name_Hash_TZ,Buckets)==0x18); static_assert(offsetof(Name_Hash_TZ,Mask)==0x30); static_assert(offsetof(Name_Hash_TZ,Max)==0x38);
struct Named_Reference_Owner_TZ { std::uint8_t Pad[0x10]; Name_Hash_TZ* Map; }; static_assert(offsetof(Named_Reference_Owner_TZ,Map)==0x10);
struct Owned_String_TZ { void* Pointer; std::uint64_t Tag; }; static_assert(sizeof(Owned_String_TZ)==0x10); static_assert(offsetof(Owned_String_TZ,Pointer)==0); static_assert(offsetof(Owned_String_TZ,Tag)==8);
struct Owned_Value_TZ { double Value; std::uint64_t Key; Owned_String_TZ Name; std::uint64_t Extra; }; static_assert(sizeof(Owned_Value_TZ)==0x28); static_assert(offsetof(Owned_Value_TZ,Key)==8); static_assert(offsetof(Owned_Value_TZ,Name)==0x10); static_assert(offsetof(Owned_Value_TZ,Extra)==0x20);
struct Owned_Values_TZ { std::uint8_t Pad[0x28]; game_stl::Vector<Owned_Value_TZ> Values; }; static_assert(offsetof(Owned_Values_TZ,Values)==0x28);
struct Join_Owner_TZ { std::uint8_t Pad[10]; std::uint8_t Pending; std::uint8_t Gap[5]; std::int32_t Id; std::uint8_t Gap14[0x6c]; std::int32_t LeftId; std::uint8_t Gap84[0x54]; game_stl::Vector<void*> Left; std::uint8_t GapF0[0x48]; std::int32_t RightId; std::uint8_t Gap13C[0x54]; game_stl::Vector<void*> Right; };
static_assert(offsetof(Join_Owner_TZ,Pending)==10); static_assert(offsetof(Join_Owner_TZ,Id)==0x10); static_assert(offsetof(Join_Owner_TZ,LeftId)==0x80); static_assert(offsetof(Join_Owner_TZ,Left)==0xd8); static_assert(offsetof(Join_Owner_TZ,RightId)==0x138); static_assert(offsetof(Join_Owner_TZ,Right)==0x190);
struct Reference_Vector_TZ { std::uint8_t Pad[0x10]; game_stl::Vector<void*> Values; }; static_assert(offsetof(Reference_Vector_TZ,Values)==0x10);
}
namespace leaf {
void* Trim_Thread_Local_Text_TZ(const void* text) {
 auto** slots=reinterpret_cast<Game_TLS_TZ**>(__readgsqword(0x58)); auto* tls=slots[*reimpl::at<std::uint32_t>(0x140b3b9a0)];
 if(!(tls->Flags&1)) { tls->Trimmed.Pointer=nullptr; tls->Flags|=1; tls->Trimmed.Size=0; tls->Trimmed.Capacity=15; reimpl::original<void(*)(void*)>(0x14076a4e0)(reimpl::at<void>(0x1407ed000)); }
 const auto* s=static_cast<const game_stl::String*>(text); const auto length=static_cast<std::int32_t>(s->Size); auto& out=tls->Trimmed; out.Size=0; const_cast<char*>(out.c_str())[0]=0; const auto* first=reinterpret_cast<const unsigned char*>(s->c_str());
 while(*first && ((*first<=32 && ((0x100002200ULL>>(*first&63))&1)) || *first==10)) ++first;
 if(*first) { const auto* last=reinterpret_cast<const unsigned char*>(s->c_str())+length-1; while(first<last && *last<=32 && ((0x100002600ULL>>(*last&63))&1)) --last; Assign_String_TA(&out,reinterpret_cast<const char*>(first),static_cast<std::uint64_t>(last-first+1)); }
 return &out;
}
REIMPL_REPLACE(0x1402005e0,leaf::Trim_Thread_Local_Text_TZ);
void Set_Named_Reference_TZ(void* self,const char* name,void* object) {
 auto* s=static_cast<Named_Reference_Owner_TZ*>(self);
 if(!s->Map)s->Map=static_cast<Name_Hash_TZ*>(engine::lua::Create_Member_Map());
 game_stl::String key;game_stl::Construct_Empty(&key);
 try {Assign_String_TA(&key,name,std::strlen(name));void* result[2];auto* node=*static_cast<Name_Node_TZ**>(Insert_Name_Pointer_LR(s->Map,result,&key));
 if(node->Object!=object){if(node->Object)(*static_cast<void(***)(void*)>(node->Object))[1](node->Object);node->Object=object;if(object)(*static_cast<void(***)(void*)>(object))[0](object);}}
 catch(...){game_stl::Tidy(&key);throw;}
 game_stl::Tidy(&key);
}
REIMPL_REPLACE(0x14024be40,leaf::Set_Named_Reference_TZ);
void Append_Owned_Value_TZ(void* self,void* name,double value) {
 Owned_Value_TZ record{};auto& v=static_cast<Owned_Values_TZ*>(self)->Values;
 struct Cleanup{Owned_Value_TZ& Record;~Cleanup(){foundation::Destroy_Name_Reference(&Record.Name);}} cleanup{record};
 using Fn=bool(*)(void*,void*,void*);void* first=foundation::Object_Bitfield_Slot(foundation::Object_Bitfield::Category);
 if(!(*static_cast<Fn**>(first))[4](first,name,&record.Key)){
  void* second=foundation::Object_Bitfield_Slot(foundation::Object_Bitfield::Property);
  if(!(*static_cast<Fn**>(second))[4](second,name,&record.Extra))Assign_Registered_Owned_Cstr_CC(&record.Name,reinterpret_cast<const std::string*>(name));
 }
 record.Value=value;
 if(v.Last==v.End)Insert_Owned_Record40_SZ(&v,v.Last,&record);
 else{auto* target=v.Last;target->Value=record.Value;target->Key=record.Key;Copy_Registered_String_QE(&target->Name,&record.Name);target->Extra=record.Extra;++v.Last;}

}
REIMPL_REPLACE(0x14068d7b0,leaf::Append_Owned_Value_TZ);
void Join_Opposite_Objects_TZ(void* self) {
 auto* s=static_cast<Join_Owner_TZ*>(self); const auto id=s->Id; if(id==-1) return; const auto right_id=s->RightId; if((right_id==id)==(s->LeftId==id)) return;
 auto& source=s->LeftId==id?s->Right:s->Left; if(!source.size()) return; void* object=*source.First;
 // Signatures from call sites 0x14060ce41/edb: RCX=object; slots 0/1 addref/release.
 if(object) (*static_cast<void(***)(void*)>(object))[0](object);
 auto& targets=right_id==id?s->Right:s->Left;
 for(std::uint32_t i=0;i<targets.size();++i) { void* target=targets.First[i];
 // Signature from call site 0x14060ce86: RCX=target, EDX=1, XMM2=1e18f, R9=object; slot 36.
 using Join=void(*)(void*,std::uint32_t,float,void*); (*static_cast<Join**>(target))[36](target,1,1.0e18f,object);
 target=targets.First[i]; // Signature from call site 0x14060ce97: RCX reloaded, RAX consumed; slot 46.
 void* result=(*static_cast<void*(***)(void*)>(target))[46](target); Append_Object_Records_TW(self,result); }
 s->Pending=0; s->Id=-1; if(object) (*static_cast<void(***)(void*)>(object))[1](object);
}
REIMPL_REPLACE(0x14060cdb0,leaf::Join_Opposite_Objects_TZ);
std::uintptr_t Remove_Matching_Object_References_TZ(void* self,void* object) {
 auto* s=static_cast<Reference_Vector_TZ*>(self); auto* base=object?reinterpret_cast<Object_Id_TZ*>(static_cast<char*>(object)-0x38):nullptr; auto& v=s->Values;
 for(std::uint32_t i=0;i<v.size();++i) { void* target=v.First[i];
 // Signature from call site 0x1406b9751: RCX=element, EAX consumed, slot 9 (object id).
 const auto id=(*static_cast<std::uint32_t(***)(void*)>(target))[9](target);
 if(id==base->Id) { auto* end=v.Last; for(auto* next=v.First+i+1;next!=end;++next) { void* old=*(next-1); void* replacement=*next; if(old!=replacement) {
 // Signatures from call sites 0x1406b978b/79d/7bb: RCX only, slots 1/0 release/addref.
 if(old) (*static_cast<void(***)(void*)>(old))[1](old); replacement=*next; *(next-1)=replacement; if(replacement) (*static_cast<void(***)(void*)>(replacement))[0](replacement); } }
 end=v.Last; if(*(end-1)) { void* last=*(end-1); (*static_cast<void(***)(void*)>(last))[1](last); end=v.Last; } v.Last=end-1; --i; }
 }
 void* owner=static_cast<char*>(self)-0xd0; Remove_Object_Name_Entry_TW(owner,base); return Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),object,owner?self:nullptr,0x10);
}
REIMPL_REPLACE(0x1406b96f0,leaf::Remove_Matching_Object_References_TZ);
}

#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
namespace {
struct Render_Member_TZ { std::uint8_t Pad[0x40]; void* Camera; }; static_assert(offsetof(Render_Member_TZ,Camera)==0x40);
struct Render_Owner_TZ { std::uint8_t Pad[0xfd8]; void* Object; Render_Member_TZ* Member; std::uint8_t Gap[0x16b1]; std::uint8_t Disabled; };
static_assert(offsetof(Render_Owner_TZ,Object)==0xfd8); static_assert(offsetof(Render_Owner_TZ,Member)==0xfe0); static_assert(offsetof(Render_Owner_TZ,Disabled)==0x2699);
struct Wide_Owned_Record_TZ { game_stl::WString Text; std::uint64_t Pair[2]; std::uint32_t Values[5]; std::uint8_t Padding[4]; void* Object; };
static_assert(offsetof(Wide_Owned_Record_TZ,Pair)==0x20); static_assert(offsetof(Wide_Owned_Record_TZ,Values)==0x30); static_assert(offsetof(Wide_Owned_Record_TZ,Object)==0x48); static_assert(sizeof(Wide_Owned_Record_TZ)==0x50);
struct Localized_Entry_TZ { std::uint32_t Index; std::uint32_t Key; std::uint64_t Value; }; static_assert(sizeof(Localized_Entry_TZ)==0x10);
struct Wide_Tree_Node_TZ { Wide_Tree_Node_TZ* Left; Wide_Tree_Node_TZ* Parent; Wide_Tree_Node_TZ* Right; std::uint8_t Color; std::uint8_t Nil; std::uint8_t Pad[6]; std::uint32_t Key; std::uint32_t Gap; game_stl::WString Text; };
static_assert(offsetof(Wide_Tree_Node_TZ,Nil)==0x19); static_assert(offsetof(Wide_Tree_Node_TZ,Key)==0x20); static_assert(offsetof(Wide_Tree_Node_TZ,Text)==0x28);
struct Localized_Table_TZ { std::uint8_t Loaded; std::uint8_t Pad[3]; std::uint32_t Count; Localized_Entry_TZ* Entries; game_stl::WString* Strings; std::uint8_t Gap[8]; Wide_Tree_Node_TZ* Head; };
static_assert(offsetof(Localized_Table_TZ,Count)==4); static_assert(offsetof(Localized_Table_TZ,Entries)==8); static_assert(offsetof(Localized_Table_TZ,Strings)==0x10); static_assert(offsetof(Localized_Table_TZ,Head)==0x20);
struct Fog_Tree_TZ { Tree_Node_TZ* Head; std::uint64_t Size; std::uint64_t Count; std::uint64_t Models; };
static_assert(offsetof(Fog_Tree_TZ,Head)==0); static_assert(offsetof(Fog_Tree_TZ,Count)==0x10); static_assert(offsetof(Fog_Tree_TZ,Models)==0x18);
}
namespace leaf {
std::uintptr_t Render_Identity_Object_TZ(void* self,std::uintptr_t,std::uintptr_t,std::uintptr_t) {
 auto* s=static_cast<Render_Owner_TZ*>(self); if(s->Disabled || !s->Object) return 0;
 Apply_Camera_Range_TD(s->Member->Camera); std::uint32_t matrix[12]; std::memcpy(matrix,engine::math::Identity_Affine_Data<0>(),sizeof matrix); Set_Matrix_And_Enable_SQ(matrix);
 // Signature from call site 0x1403009eb: RCX=object, EDX=0; R8/R9 volatile after matrix call, passed as zero per rule 9.
 using Fn=std::uintptr_t(*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t); return (*static_cast<Fn**>(s->Object))[10](s->Object,0,0,0);
}
REIMPL_REPLACE(0x140300980,leaf::Render_Identity_Object_TZ);
void* Copy_Wide_Owned_Records_TZ(void* first,void* last,void* output) {
 auto* src=static_cast<Wide_Owned_Record_TZ*>(first); auto* end=static_cast<Wide_Owned_Record_TZ*>(last); auto* dst=static_cast<Wide_Owned_Record_TZ*>(output);
 for(;src!=end;++src,++dst) if(dst!=src) {
  // Signature from call site 0x1401c9cea: RCX=owned object, EDX=1, deleting destructor slot 0.
  if(dst->Object) { void* object=dst->Object; (*static_cast<void*(***)(void*,std::uint32_t)>(object))[0](object,1); dst->Object=nullptr; }
  Assign_Wide_Text_TC(&dst->Text,src->Text.c_str(),src->Text.Size); std::memcpy(dst->Pair,src->Pair,sizeof dst->Pair); std::memcpy(dst->Values,src->Values,sizeof dst->Values);
  // Signature from call site 0x1401c9d2a: RCX=source object, RAX consumed; clone slot 22.
  if(src->Object) dst->Object=(*static_cast<void*(***)(void*)>(src->Object))[22](src->Object);
 } return dst;
}
REIMPL_REPLACE(0x1401c9ca0,leaf::Copy_Wide_Owned_Records_TZ);
void* Prepend_And_Move_Text_TZ(void* output,const void* prefix,void* text) {
 const auto* left=static_cast<const game_stl::String*>(prefix); auto* right=static_cast<game_stl::String*>(text); const char* source=left->c_str(); auto count=left->Size; auto old=right->Size;
 if(right->Capacity-old<count) right=static_cast<game_stl::String*>(Grow_Insert_String_ST(right,count,0,0,source,count));
 else { right->Size=old+count; char* dest=const_cast<char*>(right->c_str()); std::uint64_t before=count; if(reinterpret_cast<std::uintptr_t>(dest)<reinterpret_cast<std::uintptr_t>(source)+count && reinterpret_cast<std::uintptr_t>(source)<=reinterpret_cast<std::uintptr_t>(dest)+old) before=source<dest?static_cast<std::uint64_t>(dest-source):0;
 std::memmove(dest+count,dest,old+1); std::memmove(dest,source,before); std::memmove(dest+before,source+before+count,count-before); }
 auto* result=static_cast<game_stl::String*>(output); result->Pointer=nullptr; result->Size=0; result->Capacity=0; std::memcpy(result,right,sizeof *result); right->Size=0; right->Buffer[0]=0; right->Capacity=15; return output;
}
REIMPL_REPLACE(0x140057a50,leaf::Prepend_And_Move_Text_TZ);
void* Construct_Short_Map_Name_TZ(void* output,const wchar_t* path,std::int32_t limit) {
 wchar_t name[264]; wchar_t upper[264]; if(!limit) limit=22; std::wcscpy(name,path); const auto* slash=reimpl::original<const wchar_t*(*)(const wchar_t*,wchar_t)>(0x14076ca40)(name,static_cast<wchar_t>(0x5c));
 if(slash) { const wchar_t* src=slash+1; wchar_t* dst=name; do { *dst++=*src; } while(*src++); }
 std::wcscpy(upper,name); reimpl::original<wchar_t*(*)(wchar_t*)>(0x140781c2c)(upper); auto* extension=reimpl::original<wchar_t*(*)(wchar_t*,const wchar_t*)>(0x14076caf0)(upper,reimpl::at<const wchar_t>(0x140817d80)); if(extension) name[static_cast<std::int32_t>(extension-upper)]=0;
 if(std::wcslen(name)>static_cast<std::uint32_t>(limit+3)) { name[limit]=L'.'; name[limit+1]=L'.'; name[limit+2]=L'.'; name[limit+3]=0; }
 auto* s=static_cast<game_stl::WString*>(output); s->Pointer=nullptr; s->Size=0; s->Capacity=7; Assign_Wide_Text_TC(s,name,std::wcslen(name)); return output;
}
REIMPL_REPLACE(0x1400fb7e0,leaf::Construct_Short_Map_Name_TZ);

void Destroy_Fogged_Model_Tree_TZ(void* self) {engine::modes::fog::Delete(self,0);}
REIMPL_REPLACE(0x1404eab50,leaf::Destroy_Fogged_Model_Tree_TZ);
}

#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
#include "game/leaf/leaf_tq/leaf_api_tq.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_bg/leaf_api_bg.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include <xmmintrin.h>
namespace {
// DrawTextClass, both original RTTI vtables 0x140858050 and 0x140858130.
struct Positioned_Text_TZ { void* Vtable; float Color[4]; std::uint8_t Pad18[4]; float X; float Y; float Width; float Height; float Depth; std::uint8_t Pad30[0x10]; void* SecondaryVtable; std::uint32_t State; std::uint8_t Pad4C[4]; void* Font; void* Texture; std::int32_t PixelWidth; std::int32_t PixelHeight; std::uint8_t Pad68[0x38]; float ColorA[4]; float ColorB[4]; void* Image; };
static_assert(offsetof(Positioned_Text_TZ,Color)==8); static_assert(offsetof(Positioned_Text_TZ,X)==0x1c); static_assert(offsetof(Positioned_Text_TZ,Y)==0x20); static_assert(offsetof(Positioned_Text_TZ,Width)==0x24); static_assert(offsetof(Positioned_Text_TZ,Height)==0x28); static_assert(offsetof(Positioned_Text_TZ,Depth)==0x2c); static_assert(offsetof(Positioned_Text_TZ,SecondaryVtable)==0x40); static_assert(offsetof(Positioned_Text_TZ,State)==0x48); static_assert(offsetof(Positioned_Text_TZ,Font)==0x50); static_assert(offsetof(Positioned_Text_TZ,Texture)==0x58); static_assert(offsetof(Positioned_Text_TZ,PixelWidth)==0x60); static_assert(offsetof(Positioned_Text_TZ,PixelHeight)==0x64); static_assert(offsetof(Positioned_Text_TZ,ColorA)==0xa0); static_assert(offsetof(Positioned_Text_TZ,ColorB)==0xb0); static_assert(offsetof(Positioned_Text_TZ,Image)==0xc0);
float Round_Text_Pixel_TZ(float value) { auto i=_mm_cvtt_ss2si(_mm_set_ss(value)); if(i!=(-2147483647-1) && static_cast<float>(i)!=value) { i-=(_mm_movemask_ps(_mm_set1_ps(value))&1); value=static_cast<float>(i); } return value; }
struct Player_Dynamic_TZ { void* Vtable; std::uint64_t* Data; std::int32_t Count; std::uint32_t Capacity; }; static_assert(sizeof(Player_Dynamic_TZ)==0x18);
struct Player_Value_Child_TZ { std::uint8_t Pad[0x38]; void* Values; }; static_assert(offsetof(Player_Value_Child_TZ,Values)==0x38);
struct Player_Value_Manager_TZ { std::uint8_t Pad[0x50]; Player_Value_Child_TZ* Child; }; static_assert(offsetof(Player_Value_Manager_TZ,Child)==0x50);
struct Player_Value_Owner_TZ { std::uint8_t Pad[0x2c0]; Player_Dynamic_TZ Values; std::uint8_t Gap[0x88]; void* Manager; };
static_assert(offsetof(Player_Value_Owner_TZ,Values)==0x2c0); static_assert(offsetof(Player_Value_Owner_TZ,Manager)==0x360);
}
namespace leaf {
void* Construct_Positioned_Draw_Text_TZ(void* self,const void* text,float x,float y,float* color,void* source,std::uint8_t image,std::uint8_t flag) {
    return engine::graphics::Construct_Draw_Text_Positioned(self,text,x,y,color,source,image,flag);
}
REIMPL_REPLACE(0x14025b070,leaf::Construct_Positioned_Draw_Text_TZ);
void Initialize_Display_TZ(void* window,std::uint8_t fullscreen,std::uint32_t width,std::uint32_t height,std::uint32_t format,void* monitor,std::uint32_t processor_mhz) {
 engine::graphics::Publish_Startup_Display_Window(static_cast<HWND>(window)); engine::graphics::Initialize_Startup_Asset_Manager();
 Add_Global_Text_TQ(".\\Data\\Art\\Shaders\\"); Add_Global_Text_TQ(".\\Data\\Art\\Shaders\\Terrain\\"); engine::graphics::Capture_Desktop_Dimensions();
 const auto mode=engine::graphics::Apply_Startup_Display_Profile(player_profile::Global(),{fullscreen,width,height},engine::application::Startup().Window_Mode_Override!=0);
 fullscreen=mode.Fullscreen;width=mode.Width;height=mode.Height;
 engine::graphics::Set_Hardware_Processor_MHz(processor_mhz); Initialize_Render_Application_SY(window,nullptr,nullptr,0,fullscreen,width,height,format,monitor);
}
REIMPL_REPLACE(0x14025ea50,leaf::Initialize_Display_TZ);
void Append_Player_Value_TZ(void* self,std::uint64_t value) {
 auto* s=static_cast<Player_Value_Owner_TZ*>(self); auto& v=s->Values; auto capacity=static_cast<std::int32_t>(v.Capacity<<1)>>1; if(v.Count>=capacity) { auto grow=capacity/10; if(grow<10) grow=10; Resize_Pointer_Vector_BV(&v,static_cast<std::uint32_t>(capacity+grow),0,1); }
 v.Data[v.Count]=value; ++v.Count;
 if(s->Manager) { auto id=*engine::modes::Manager_Field<std::int32_t,0x1c>(); void* object=*engine::modes::Manager_Field<void*,0x38>();
 // Signature from call site 0x14027fb59: RCX=global object, EAX consumed; player id slot 28.
 if(object) id=(*static_cast<std::int32_t(***)(void*)>(object))[28](object);
 auto* manager=static_cast<Player_Value_Manager_TZ*>(Find_Current_Global_Child_ST(s->Manager,id)); if(manager && manager->Child && manager->Child->Values) Push_Value_Vector_88_AF(manager->Child->Values,static_cast<std::uint32_t>(v.Count-1),0); }
 if(Current_Pointer(::players::Primary_Field<void>())==self) Flash_Command_Component_By_Id(engine::ui::Command_Bar(),0xe7,0,-1.0f,static_cast<std::uint32_t>(engine::config::Current_Production_Configuration().CB_Flash_Count),nullptr);
}
REIMPL_REPLACE(0x14027fad0,leaf::Append_Player_Value_TZ);
}

#include "game/leaf/leaf_tg/leaf_api_tg.hpp"
#include "game/leaf/leaf_mg/leaf_api_mg.hpp"
#include <cstdarg>
namespace {
struct Crawl_Text_Storage_TZ { void* Data; std::uint32_t Count; std::uint32_t Capacity; }; static_assert(sizeof(Crawl_Text_Storage_TZ)==0x10);
struct Crawl_Defaults_TZ { std::uint8_t Pad[0x60]; std::uint32_t State; std::uint8_t Gap64[12]; Crawl_Text_Storage_TZ TextA; game_stl::String FontA; std::uint32_t SizeA; std::uint32_t LimitA; std::uint32_t FlagsA; std::uint8_t Enabled; std::uint8_t GapAD[11]; Crawl_Text_Storage_TZ TextB; game_stl::String FontB; std::uint32_t SizeB; std::uint32_t LimitB; std::uint32_t FlagsB; std::uint8_t GapF4[4]; game_stl::String MeshAlpha; game_stl::String BaseTexture; game_stl::String Model; game_stl::String Camera; std::uint64_t Transform[4]; };
static_assert(offsetof(Crawl_Defaults_TZ,State)==0x60); static_assert(offsetof(Crawl_Defaults_TZ,TextA)==0x70); static_assert(offsetof(Crawl_Defaults_TZ,FontA)==0x80); static_assert(offsetof(Crawl_Defaults_TZ,SizeA)==0xa0); static_assert(offsetof(Crawl_Defaults_TZ,LimitA)==0xa4); static_assert(offsetof(Crawl_Defaults_TZ,FlagsA)==0xa8); static_assert(offsetof(Crawl_Defaults_TZ,Enabled)==0xac); static_assert(offsetof(Crawl_Defaults_TZ,TextB)==0xb8); static_assert(offsetof(Crawl_Defaults_TZ,FontB)==0xc8); static_assert(offsetof(Crawl_Defaults_TZ,SizeB)==0xe8); static_assert(offsetof(Crawl_Defaults_TZ,LimitB)==0xec); static_assert(offsetof(Crawl_Defaults_TZ,FlagsB)==0xf0); static_assert(offsetof(Crawl_Defaults_TZ,MeshAlpha)==0xf8); static_assert(offsetof(Crawl_Defaults_TZ,BaseTexture)==0x118); static_assert(offsetof(Crawl_Defaults_TZ,Model)==0x138); static_assert(offsetof(Crawl_Defaults_TZ,Camera)==0x158); static_assert(offsetof(Crawl_Defaults_TZ,Transform)==0x178);
}
namespace leaf {
std::uint32_t Format_Wide_String_TZ(void* self,const wchar_t* format,...) {
 if(!format) return 0; wchar_t buffer[65536]; va_list args; va_start(args,format); const auto options=*(&foundation::formatting::Printf_Options());
 auto result=foundation::formatting::Wide(options|1,buffer,65536,format,nullptr,args); va_end(args); if(result<0) result=-1;
 if(result>0) Assign_Wide_Text_TC(self,buffer,static_cast<std::uint64_t>(result)); else if(result==-1) { auto* fallback=L"String_Printf -- Failed!"; Assign_Wide_Text_TC(self,fallback,std::wcslen(fallback)); }
 return static_cast<std::uint32_t>(static_cast<game_stl::WString*>(self)->Size);
}
REIMPL_REPLACE(0x140200c00,leaf::Format_Wide_String_TZ);
void Set_Currency_Component_Text_TZ(void*,std::int32_t amount) {
 game_stl::WString text; text.Pointer=nullptr; text.Size=0; text.Capacity=7; Format_Localized_Integer_TG(amount,&text); wchar_t buffer[128]; Format_Wide_Counted_IY(buffer,128,L"$ %s",text.c_str()); Assign_Wide_Text_TC(&text,buffer,std::wcslen(buffer));
 for(std::int32_t index:{6,0xf2}) { game_stl::WString copy; copy.Pointer=nullptr; copy.Size=0; copy.Capacity=0; const wchar_t* source=text.c_str(); if(text.Size<8) { std::memcpy(copy.Buffer,source,16); copy.Capacity=7; } else { auto capacity=text.Size|7; if(capacity>0x7ffffffffffffffeULL) capacity=0x7ffffffffffffffeULL; copy.Pointer=static_cast<wchar_t*>(Allocate_Count_Wchars_IY(&copy,capacity+1)); std::memmove(copy.Pointer,source,text.Size*2+2); copy.Capacity=capacity; } copy.Size=text.Size; Set_Component_Text_And_Tidy_MG(index,&copy); }
 if(text.Capacity>=8) game_stl::Deallocate_Bytes(text.Pointer,text.Capacity*2+2);
}
REIMPL_REPLACE(0x1403e6dc0,leaf::Set_Currency_Component_Text_TZ);
void Reset_Text_Crawl_Defaults_TZ(void* self) {
 auto* s=static_cast<Crawl_Defaults_TZ*>(self); s->State=0; Assign_String_TA(&s->MeshAlpha,"MeshAlpha",9); Assign_String_TA(&s->BaseTexture,"BaseTexture",11); Assign_String_TA(&s->Model,"W_TextScroll.alo",16); Assign_String_TA(&s->Camera,"camera",6); s->Enabled=1;
 auto* text=static_cast<game_stl::String*>(Assign_String_TA(&s->FontA,"Arial Bold",10)); if(&s->FontB!=text) Assign_String_TA(&s->FontB,text->c_str(),text->Size);
 s->SizeA=100; s->SizeB=100; s->LimitA=512; s->LimitB=512; s->FlagsA=128; s->FlagsB=128; s->Transform[0]=0; s->Transform[1]=0; s->Transform[2]=0x3f800000; s->Transform[3]=0x3f800000;
 for(auto* vector:{&static_cast<engine::text::Crawl_Data*>(self)->Lines,&static_cast<engine::text::Crawl_Data*>(self)->HeaderLines}) reinterpret_cast<void*(*)(void*,std::uint32_t)>(*static_cast<void**>(vector->Table))(vector,0);
}
REIMPL_REPLACE(0x1406b6c90,leaf::Reset_Text_Crawl_Defaults_TZ);
}

#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/gameobject/go_b/go_b.hpp"
namespace {
struct Persistent_Id_TZ { std::uint8_t Pad[0x1290]; std::uint32_t Id; }; static_assert(offsetof(Persistent_Id_TZ,Id)==0x1290);
struct Persistent_Owner_TZ { std::uint8_t Pad[0x10]; Persistent_Id_TZ* Object; }; static_assert(offsetof(Persistent_Owner_TZ,Object)==0x10);
struct Account_Name_TZ { std::uint8_t Pad[0x258]; game_stl::WString Name; }; static_assert(offsetof(Account_Name_TZ,Name)==0x258);
struct Steam_Context_TZ { std::uint8_t Pad[0x10]; void* Friends; }; static_assert(offsetof(Steam_Context_TZ,Friends)==0x10);
struct Filter_Object_TZ { std::uint8_t Pad[0x58]; std::int32_t Kind; std::uint8_t Gap[0x2d6]; std::int8_t PlayerFlags[32]; };
static_assert(offsetof(Filter_Object_TZ,Kind)==0x58); static_assert(offsetof(Filter_Object_TZ,PlayerFlags)==0x332);
struct Filter_Node_TZ { void* Previous; Filter_Node_TZ* Next; std::uint64_t Unknown; void* ObjectMember; };
static_assert(offsetof(Filter_Node_TZ,Next)==8); static_assert(offsetof(Filter_Node_TZ,ObjectMember)==0x18);
struct Filter_Group_TZ { std::uint8_t Prefix[8]; Filter_Node_TZ Sentinel; std::uint8_t Tail[0x20]; }; static_assert(sizeof(Filter_Group_TZ)==0x48); static_assert(offsetof(Filter_Group_TZ,Sentinel)==8);
struct Filter_Owner_TZ { std::uint8_t Pad[0x38]; Filter_Group_TZ Default; std::uint8_t Gap[0x48]; Filter_Group_TZ* Groups; };
static_assert(offsetof(Filter_Owner_TZ,Default)==0x38); static_assert(offsetof(Filter_Owner_TZ,Groups)==0xc8);
}
namespace leaf {
void* Construct_Persistent_Surface_Key_TZ(void* self,void* output,const void* source,std::int32_t value) {
 // Surface modifiers must use the same key when added and removed.
 constexpr char prefix[]="Persistent_Surface_FX_Unique_ID_";
 static_assert(sizeof(prefix)-1==32);
 game_stl::String name;
 name.Pointer=static_cast<char*>(game_stl::Game_New(0x30));
 name.Size=sizeof(prefix)-1;
 name.Capacity=47;
 std::memcpy(name.Pointer,prefix,sizeof(prefix));
 game_stl::String temporary; void* manager=static_cast<void*>(foundation::Surface_Enum_Slot()); auto* s=static_cast<Persistent_Owner_TZ*>(self);
 // Signature from call site 0x1405efa9a: RCX=global, RDX=32-byte output, R8D=id; R9 is vtable scratch. Slot 5.
 using Fn=game_stl::String*(*)(void*,void*,std::uint32_t); auto* text=(*static_cast<Fn**>(manager))[5](manager,&temporary,s->Object->Id); const auto length=text->Size;
 if(name.Capacity-name.Size<length) Grow_String_Append_SW(&name,length,0,text->c_str(),length); else { auto old=name.Size; name.Size+=length; std::memmove(const_cast<char*>(name.c_str())+old,text->c_str(),length); const_cast<char*>(name.c_str())[old+length]=0; }
 if(temporary.Capacity>=16) game_stl::Deallocate_Bytes(temporary.Pointer,temporary.Capacity+1);
 auto hash=static_cast<std::int32_t>(crc32_bytes_Entry(name.c_str(),static_cast<std::uint32_t>(name.Size),0)); leaf_h::Key_Init_From_Source(static_cast<leaf_h::RecordKey*>(output),static_cast<const leaf_h::RecordSource*>(source),static_cast<std::uint64_t>(static_cast<std::int64_t>(hash)),value);
 if(name.Capacity>=16) game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1); return output;
}
REIMPL_REPLACE(0x1405efa20,leaf::Construct_Persistent_Surface_Key_TZ);
void* Get_Account_Display_Name_TZ(void* self,std::int32_t kind,const void* fallback) {
 auto& name=static_cast<Account_Name_TZ*>(self)->Name; name.Size=0; const_cast<wchar_t*>(name.c_str())[0]=0; auto* source=static_cast<const game_stl::WString*>(fallback);
 if(kind==4) { std::uint64_t id=0; if(reimpl::original<int(*)(const wchar_t*,const wchar_t*,...)>(0x14007d0a0)(source->c_str(),reimpl::at<const wchar_t>(0x140804128),&id)==1) {
 auto* context=static_cast<Steam_Context_TZ*>(engine::steam::Context_Call<void*(*)(void*)>()); void* friends=context->Friends;
 // Signature from call site 0x140072011: RCX=Steam friends, RDX=account id; RAX text pointer, slot 7.
 using Fn=const char*(*)(void*,std::uint64_t); const char* text=(*static_cast<Fn**>(friends))[7](friends,id); game_stl::String narrow; narrow.Pointer=nullptr; narrow.Size=0; narrow.Capacity=15; Assign_String_TA(&narrow,text,std::strlen(text));
 game_stl::WString converted; auto* result=static_cast<game_stl::WString*>(Construct_Wide_From_UTF8_BP(&converted,reinterpret_cast<const std::string*>(&narrow))); if(&name!=result) { Tidy_WString_Member_Entry(&name); std::memcpy(&name,result,sizeof name); result->Size=0; result->Capacity=7; result->Buffer[0]=0; }
 if(converted.Capacity>=8) game_stl::Deallocate_Bytes(converted.Pointer,converted.Capacity*2+2); converted.Size=0; converted.Capacity=7; converted.Buffer[0]=0; if(narrow.Capacity>=16) game_stl::Deallocate_Bytes(narrow.Pointer,narrow.Capacity+1);
 } }
 if(!name.Size && &name!=source) Assign_Wide_Text_TC(&name,source->c_str(),source->Size); return &name;
}
REIMPL_REPLACE(0x140071f80,leaf::Get_Account_Display_Name_TZ);
void* Collect_Filtered_Objects_TZ(void* self,std::int32_t player,std::int32_t group,std::int32_t excluded,const float* point,float radius,std::uint32_t maximum) {
 auto* output=static_cast<game_stl::Vector<std::uint64_t>*>(game_stl::Game_New(0x18)); if(output) *output={}; auto* s=static_cast<Filter_Owner_TZ*>(self); auto* list=group==-1?&s->Default:s->Groups+group; const double radius_squared=static_cast<double>(radius)*static_cast<double>(radius);
 for(auto* node=list->Sentinel.Next;node!=&list->Sentinel;node=node->Next) { auto* object=node->ObjectMember?reinterpret_cast<Filter_Object_TZ*>(static_cast<char*>(node->ObjectMember)-0x18):nullptr;
 if(object->Kind==excluded || (player!=-1 && object->PlayerFlags[player]==-1)) continue;
 if(radius!=0.0f) { float position[3]{point[0],point[1],point[2]}; const double distance=gameobject::Get_Squared_Distance_To_Point(reinterpret_cast<GameObjectClass*>(object),position); if(!(radius_squared>distance)) continue; }
 const auto value=reinterpret_cast<std::uint64_t>(object); if(output->Last==output->End) Insert_Qword_Vector_TB(output,output->Last,&value); else { *output->Last=value; ++output->Last; } if(output->size()>=maximum) break;
 } return output;
}
REIMPL_REPLACE(0x1402a8580,leaf::Collect_Filtered_Objects_TZ);
}

#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/core/debug.hpp"
namespace {
struct Camera_Defaults_TZ { std::uint32_t Matrix[12]; float Near; float Far; std::uint8_t Gap38[12]; std::uint32_t Mode; std::uint8_t Gap48[8]; std::uint32_t Bounds[4]; std::uint8_t Gap60[0x24]; std::uint8_t Inverse[0x30]; std::uint8_t Tail[0x25c]; };
static_assert(offsetof(Camera_Defaults_TZ,Near)==0x30); static_assert(offsetof(Camera_Defaults_TZ,Far)==0x34); static_assert(offsetof(Camera_Defaults_TZ,Mode)==0x44); static_assert(offsetof(Camera_Defaults_TZ,Bounds)==0x50); static_assert(offsetof(Camera_Defaults_TZ,Inverse)==0x84); static_assert(sizeof(Camera_Defaults_TZ)==0x310);
struct Speech_Node_TZ { Speech_Node_TZ* Next; Speech_Node_TZ* Previous; std::uint32_t Hash; std::uint32_t Pad; game_stl::String* Event; }; static_assert(offsetof(Speech_Node_TZ,Hash)==0x10); static_assert(offsetof(Speech_Node_TZ,Event)==0x18);
struct Speech_Bucket_TZ { Speech_Node_TZ* First; Speech_Node_TZ* Last; };
struct Speech_Queued_TZ { game_stl::String* Event; std::uint8_t Flag; std::uint8_t Pad[3]; std::uint32_t Time; std::uint64_t Id; };
static_assert(offsetof(Speech_Queued_TZ,Flag)==8); static_assert(offsetof(Speech_Queued_TZ,Time)==0xc); static_assert(offsetof(Speech_Queued_TZ,Id)==0x10); static_assert(sizeof(Speech_Queued_TZ)==0x18);
struct Speech_Owner_TZ { std::uint8_t Pad[0x10]; Speech_Node_TZ* Head; std::uint64_t Size; Speech_Bucket_TZ* Buckets; std::uint8_t Gap28[0x10]; std::uint64_t Mask; std::uint8_t Gap40[0x20]; game_stl::Vector<Speech_Queued_TZ*> Queue; };
static_assert(offsetof(Speech_Owner_TZ,Head)==0x10); static_assert(offsetof(Speech_Owner_TZ,Size)==0x18); static_assert(offsetof(Speech_Owner_TZ,Buckets)==0x20); static_assert(offsetof(Speech_Owner_TZ,Mask)==0x38); static_assert(offsetof(Speech_Owner_TZ,Queue)==0x60);
}
namespace leaf {


bool Queue_Speech_Event_TZ(void* self,const void* name) {
    auto& p=*static_cast<audio::Speech_Manager*>(self);return audio::Queue_Speech(p,audio::Find_Speech_Event(p,*static_cast<const game_stl::String*>(name)));
}
REIMPL_REPLACE(0x140320f80,leaf::Queue_Speech_Event_TZ);
}

#include "game/leaf/leaf_bn/leaf_api_bn.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_e/leaf_api_e.hpp"
#include "game/leaf/leaf_tm/leaf_api_tm.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_cd/leaf_api_cd.hpp"
#include "game/leaf/leaf_ts/leaf_api_ts.hpp"
#include <cmath>
#include <bit>
namespace {
struct Shadow_Target_TZ { std::uint8_t Pad[0xb8]; float Color[4]; }; static_assert(offsetof(Shadow_Target_TZ,Color)==0xb8);
struct Shadow_Light_TZ { std::uint8_t Pad[0x30]; std::uint8_t Flags; std::uint8_t Gap31[15]; float DirectionX; float X; std::uint8_t Gap48[8]; float DirectionY; float Y; std::uint8_t Gap58[8]; float DirectionZ; float Z; std::uint8_t Gap68[0x84]; std::int32_t Mode; std::uint8_t GapF0[16]; float Distance; std::uint8_t Gap104[0x1c]; Shadow_Target_TZ* Shadow; float Size; };
static_assert(offsetof(Shadow_Light_TZ,Flags)==0x30); static_assert(offsetof(Shadow_Light_TZ,DirectionX)==0x40); static_assert(offsetof(Shadow_Light_TZ,X)==0x44); static_assert(offsetof(Shadow_Light_TZ,DirectionY)==0x50); static_assert(offsetof(Shadow_Light_TZ,Y)==0x54); static_assert(offsetof(Shadow_Light_TZ,DirectionZ)==0x60); static_assert(offsetof(Shadow_Light_TZ,Z)==0x64); static_assert(offsetof(Shadow_Light_TZ,Mode)==0xec); static_assert(offsetof(Shadow_Light_TZ,Distance)==0x100); static_assert(offsetof(Shadow_Light_TZ,Shadow)==0x120); static_assert(offsetof(Shadow_Light_TZ,Size)==0x128);
struct Shadow_Ray_Result_TZ { std::uint16_t Flags; std::uint16_t Padding; float Fraction; std::uint32_t Reserved; float Normal[3]; float Position[3]; std::uint8_t Tail[12]; };
static_assert(offsetof(Shadow_Ray_Result_TZ,Fraction)==4); static_assert(offsetof(Shadow_Ray_Result_TZ,Normal)==0xc); static_assert(offsetof(Shadow_Ray_Result_TZ,Position)==0x18); static_assert(sizeof(Shadow_Ray_Result_TZ)==0x30);
struct Formation_Object_TZ { std::uint8_t Pad[0xa8]; void* Path; }; static_assert(offsetof(Formation_Object_TZ,Path)==0xa8);
struct Path_Offset_TZ { std::uint8_t Pad[0x114]; float X; float Y; float Z; }; static_assert(offsetof(Path_Offset_TZ,X)==0x114); static_assert(offsetof(Path_Offset_TZ,Y)==0x118); static_assert(offsetof(Path_Offset_TZ,Z)==0x11c);
struct Formation_Bounds_TZ { std::uint8_t Pad[0x10]; game_stl::Vector<Formation_Object_TZ*> Objects; std::uint8_t Gap28[0x200]; std::int32_t Mode; };
static_assert(offsetof(Formation_Bounds_TZ,Objects)==0x10); static_assert(offsetof(Formation_Bounds_TZ,Mode)==0x228);
float Min_Original_TZ(float a,float b) { return a<b?a:b; }
float Max_Original_TZ(float a,float b) { return a>b?a:b; }
}
namespace leaf {
void Update_Light_Terrain_Shadow_TZ(void* self) { engine::graphics::Update_Light_Shadow(self); }
void Draw_Formation_Object_Bounds_TZ(void* self) {
 auto* s=static_cast<Formation_Bounds_TZ*>(self); Clear_Formation_Primary_PN(&s->Objects); if(s->Mode==1 || !engine::modes::Movement_Debug_Flag()) return;
 bool first=true; float bounds[6]{}; float height=0;
 if(static_cast<std::uint32_t>(s->Objects.size())!=0) for(std::uint32_t i=0;;) {
 if(i<s->Objects.size() && s->Objects.First[i]) { void* path=s->Objects.First[i]->Path; void* ticket=collision::Collision_Last_Ticket(path); if(ticket) {
 float position[4],direction[4]; Get_Path_Position_And_Direction_CD(ticket,position,direction); float zero[3]{0,0,0}; float euler[4]; Direction_To_Euler_BV(euler,zero,direction); float radians=((3.1415927410125732421875f*2.0f)/360.0f)*euler[2]; const auto exponent=std::bit_cast<std::uint32_t>(radians)&0x7f800000;
 float sine=exponent>0x1d000000?foundation::Sine(radians):radians; float cosine=exponent>0x1d000000?foundation::Cosine(radians):1.0f; auto* offset=static_cast<Path_Offset_TZ*>(path);
 float center[3]; center[1]=position[1]+(((cosine-sine*0.0f)*offset->Y+(cosine*0.0f+sine)*offset->X)+offset->Z*0.0f); center[0]=position[0]+(((cosine*0.0f-sine)*offset->Y+(sine*0.0f+cosine)*offset->X)+offset->Z*0.0f); height=position[2]+(((cosine*0.0f-sine*0.0f)*offset->Y+(cosine*0.0f+sine*0.0f)*offset->X)+offset->Z); center[2]=height;
 const float extent=static_cast<float>(*reimpl::at<std::int32_t>(0x140a28b08))*1.5f; if(first) { first=false; bounds[0]=center[0]; bounds[1]=center[1]; bounds[2]=height; bounds[3]=extent; bounds[4]=extent; bounds[5]=0; }
 else { const float low_x=Min_Original_TZ(bounds[0]-bounds[3],center[0]-extent); const float high_x=Max_Original_TZ(bounds[0]+bounds[3],center[0]+extent); const float low_y=Min_Original_TZ(bounds[1]-bounds[4],center[1]-extent); const float high_y=Max_Original_TZ(bounds[1]+bounds[4],center[1]+extent); const float low_z=Min_Original_TZ(bounds[2]-bounds[5],height-0.0f); const float high_z=Max_Original_TZ(bounds[2]+bounds[5],height+0.0f); bounds[0]=(low_x+high_x)*0.5f; bounds[1]=(high_y+low_y)*0.5f; bounds[2]=(high_z+low_z)*0.5f; bounds[3]=std::fabs(high_x-low_x)*0.5f; bounds[4]=std::fabs(high_y-low_y)*0.5f; bounds[5]=std::fabs(high_z-low_z)*0.5f; }
 Draw_Debug_Cross_TS(self,center);
 } }
 ++i; if(i>=static_cast<std::uint32_t>(s->Objects.size())) break;
 }
 if(!first) Draw_Bounds_Lines_TV(self,bounds,height);
}
REIMPL_REPLACE(0x140415b60,leaf::Draw_Formation_Object_Bounds_TZ);
}

namespace {
struct Key_List_Node_TZ { Key_List_Node_TZ* Next; Key_List_Node_TZ* Previous; std::uint32_t Values[3]; std::uint8_t Padding[4]; leaf_h::RecordKey Key; };
static_assert(offsetof(Key_List_Node_TZ,Values)==0x10); static_assert(offsetof(Key_List_Node_TZ,Key)==0x20); static_assert(sizeof(Key_List_Node_TZ)==0x40);
struct Key_List_Owner_TZ { std::uint64_t First; std::uint64_t Second; std::uint32_t Mask; std::uint8_t Padding[4]; Key_List_Node_TZ* Head; std::uint64_t Size; float Maximum; float Minimum; std::uint8_t HasMaximum; std::uint8_t HasMinimum; std::uint8_t Gap[6]; std::uint32_t Values[2]; game_stl::String Name; std::uint8_t Flags[3]; };
static_assert(offsetof(Key_List_Owner_TZ,First)==0); static_assert(offsetof(Key_List_Owner_TZ,Second)==8); static_assert(offsetof(Key_List_Owner_TZ,Mask)==0x10); static_assert(offsetof(Key_List_Owner_TZ,Head)==0x18); static_assert(offsetof(Key_List_Owner_TZ,Size)==0x20); static_assert(offsetof(Key_List_Owner_TZ,Maximum)==0x28); static_assert(offsetof(Key_List_Owner_TZ,Minimum)==0x2c); static_assert(offsetof(Key_List_Owner_TZ,HasMaximum)==0x30); static_assert(offsetof(Key_List_Owner_TZ,HasMinimum)==0x31); static_assert(offsetof(Key_List_Owner_TZ,Values)==0x38); static_assert(offsetof(Key_List_Owner_TZ,Name)==0x40); static_assert(offsetof(Key_List_Owner_TZ,Flags)==0x60);
}
namespace leaf {
void* Construct_Key_List_Copy_TZ(void* self,const void* source) {
 auto* s=static_cast<Key_List_Owner_TZ*>(self); const auto* src=static_cast<const Key_List_Owner_TZ*>(source); s->Mask=0x3fffff; s->First=0; s->Second=0; s->Head=nullptr; s->Size=0;
 auto* head=static_cast<Key_List_Node_TZ*>(game_stl::Game_New(0x40)); head->Next=head; head->Previous=head; s->Head=head; s->Maximum=0; s->Minimum=0; s->HasMaximum=0; s->HasMinimum=0; s->Values[0]=0; s->Values[1]=0; s->Name.Pointer=nullptr; s->Name.Capacity=15; s->Name.Size=0; s->Flags[0]=0; s->Flags[1]=0; s->Flags[2]=0;
 s->First=src->First; s->Second=src->Second; s->Mask=src->Mask; s->Values[0]=src->Values[0]; s->Values[1]=src->Values[1]; if(&s->Name!=&src->Name) Assign_String_TA(&s->Name,src->Name.c_str(),src->Name.Size); for(unsigned i=0;i<3;++i) s->Flags[i]=src->Flags[i];
 s->Head->Previous->Next=nullptr; for(auto* p=s->Head->Next;p;) { auto* next=p->Next; Clear_Object_Key_Record(&p->Key); game_stl::Game_Delete(p,0x40); p=next; } s->Head->Next=s->Head; s->Head->Previous=s->Head; s->Size=0;
 for(auto* p=src->Head->Next;p!=src->Head;p=p->Next) { auto* sentinel=s->Head; if(s->Size==0x3ffffffffffffffULL) reimpl::original<void(*)(const char*)>(0x1407408dc)(reimpl::at<const char>(0x1408182b0)); auto* node=static_cast<Key_List_Node_TZ*>(game_stl::Game_New(0x40)); for(unsigned i=0;i<3;++i) node->Values[i]=p->Values[i]; Copy_Object_Key_Record_Entry(&node->Key,&p->Key); ++s->Size; auto* previous=sentinel->Previous; node->Next=sentinel; node->Previous=previous; sentinel->Previous=node; previous->Next=node; }
 if(!s->HasMaximum) { if(src->HasMaximum) { s->Maximum=src->Maximum; s->HasMaximum=1; } } else if(src->HasMaximum) s->Maximum=Max_Original_TZ(s->Maximum,src->Maximum);
 if(!s->HasMinimum) { if(src->HasMinimum) { s->Minimum=src->Minimum; s->HasMinimum=1; } } else if(src->HasMinimum) s->Minimum=Min_Original_TZ(s->Minimum,src->Minimum); return self;
}
REIMPL_REPLACE(0x1404b3b90,leaf::Construct_Key_List_Copy_TZ);
}

#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_si/leaf_api_si.hpp"
#include "game/leaf/leaf_ck/leaf_api_ck.hpp"
#include "game/leaf/leaf_bj/leaf_api_bj.hpp"
#include "game/leaf/leaf_tj/leaf_api_tj.hpp"
#include "game/foundation/string_vector_storage.hpp"
#include <Windows.h>
#include <malloc.h>
namespace {
struct Line_State_TZ { std::uint32_t Unknown; float First[4]; float Second[4]; float Width; game_stl::String Mode; std::uint32_t Flags; std::uint32_t Padding; game_stl::String Texture; game_stl::String Alternate; };
static_assert(offsetof(Line_State_TZ,First)==4); static_assert(offsetof(Line_State_TZ,Second)==0x14); static_assert(offsetof(Line_State_TZ,Width)==0x24); static_assert(offsetof(Line_State_TZ,Mode)==0x28); static_assert(offsetof(Line_State_TZ,Flags)==0x48); static_assert(offsetof(Line_State_TZ,Texture)==0x50); static_assert(offsetof(Line_State_TZ,Alternate)==0x70); static_assert(sizeof(Line_State_TZ)==0x90);
struct Line_Resource_TZ { void* Object; void* Receiver; void* Model; std::uint8_t Initialized; };
static_assert(offsetof(Line_Resource_TZ,Object)==0); static_assert(offsetof(Line_Resource_TZ,Receiver)==8); static_assert(offsetof(Line_Resource_TZ,Model)==0x10); static_assert(offsetof(Line_Resource_TZ,Initialized)==0x18);
struct Line_Transition_TZ { Line_State_TZ States[6]; std::uint8_t Gap[0x50]; Line_Resource_TZ* Resource; Line_State_TZ* Current; float Alpha; std::uint8_t Changed; };
static_assert(offsetof(Line_Transition_TZ,Resource)==0x3b0); static_assert(offsetof(Line_Transition_TZ,Current)==0x3b8); static_assert(offsetof(Line_Transition_TZ,Alpha)==0x3c0); static_assert(offsetof(Line_Transition_TZ,Changed)==0x3c4);
struct Log_Files_TZ { void* Vtable; game_stl::String* Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(Log_Files_TZ,Data)==8); static_assert(offsetof(Log_Files_TZ,Count)==0x10); static_assert(offsetof(Log_Files_TZ,Capacity)==0x14);
}
namespace leaf {
bool Apply_Line_Transition_TZ(void* self,void* receiver,const float* start,const float* end,std::int32_t index) {
 auto* s=static_cast<Line_Transition_TZ*>(self); if(!s->Resource) return false;
 s->Current=&s->States[index]; game_stl::String mode; const auto& source=s->Current->Mode; mode.Size=source.Size;
 if(source.Size<16) { std::memcpy(mode.Buffer,source.c_str(),16); mode.Capacity=15; }
 else { mode.Capacity=source.Size|15; if(mode.Capacity>0x7fffffffffffffffULL) mode.Capacity=0x7fffffffffffffffULL; mode.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(mode.Capacity+1)); std::memcpy(mode.Pointer,source.c_str(),source.Size+1); }
 s->Current->Flags=Consume_Render_Mode_CF(&mode); // Callee consumes the by-value string.
 if(s->Resource->Object) Clear_Line_Elements_S(s->Resource->Object);
 float first[4],second[4],color[4]; auto* a=static_cast<const float*>(Scale_And_Clamp_Color_BV(s->Current->First,first,s->Alpha)); auto* b=static_cast<const float*>(Scale_And_Clamp_Color_BV(s->Current->Second,second,1.0f-s->Alpha)); Add_Saturated_Color_CK(b,color,a);

 auto* state=s->Current; const char* alternate=state->Alternate.c_str(); const char* texture=state->Texture.c_str(); auto flags=state->Flags; float width=state->Width; auto* resource=s->Resource; void* old=resource->Receiver;
 // Signature from call site 0x1405c27a3: RCX=old receiver, RDX=loaded model; slot 6.
 if(old && old!=receiver && resource->Model) (*static_cast<void(***)(void*,void*)>(old))[6](old,resource->Model);
 resource->Receiver=receiver; bool result=Create_Line_SI(resource->Object,start,end,texture,color,width,alternate,flags);
 if(result) {
  if(!resource->Initialized || old!=resource->Receiver) {
   resource->Initialized=1; void* model=game_stl::Game_New(0x150); if(model) model=ModelClass_Construct_RO(model); void* current=resource->Model;
   if(current!=model) {
    // Signature from call site 0x1405c283a: RCX=current model; slot 1 release.
    if(current) (*static_cast<void(***)(void*)>(current))[1](current); resource->Model=model; current=nullptr;
    // Signature from call site 0x1405c284c: RCX=new model; slot 0 addref.
    if(model) { (*static_cast<void(***)(void*)>(model))[0](model); current=resource->Model; }
   }
   engine::graphics::Set_Model_Renderable(current,nullptr); engine::graphics::Set_Model_Renderable(resource->Model,resource->Object);
   // Signature from call site 0x1405c2870: RCX=receiver, RDX=model; slot 5.
   (*static_cast<void(***)(void*,void*)>(resource->Receiver))[5](resource->Receiver,resource->Model);
  }
  s->Changed=1; if(index!=2) Reset_And_Seed_Line_Effect_TR(self,1);
 }
  return result;
}
REIMPL_REPLACE(0x1405c2590,leaf::Apply_Line_Transition_TZ);
}

#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_pv/leaf_api_pv.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_sm/leaf_api_sm.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
namespace {
struct Width_Pair_TZ { float Left; float Right; }; static_assert(sizeof(Width_Pair_TZ)==8); static_assert(offsetof(Width_Pair_TZ,Right)==4);
struct Width_Key_TZ { float Width; float Offset; std::uint8_t Flag; std::uint8_t Padding[3]; }; static_assert(sizeof(Width_Key_TZ)==12); static_assert(offsetof(Width_Key_TZ,Offset)==4); static_assert(offsetof(Width_Key_TZ,Flag)==8);
struct Width_Object_TZ { std::uint8_t Padding[0x298]; void* Type; }; static_assert(offsetof(Width_Object_TZ,Type)==0x298);
// Formation path fields used by 0x140412210; original class name unknown.
struct Width_Formation_TZ { game_stl::Vector<Width_Object_TZ*> Objects; std::uint8_t Gap18[0x40]; std::uint8_t Path[0x48]; game_stl::Vector<float[3]> Offsets; game_stl::Vector<Width_Key_TZ> Keys; game_stl::Vector<std::uint32_t> KeyIndices; std::uint8_t GapE8[0x130]; std::int32_t Mode; std::uint8_t Gap21C[0x34]; float MaximumSpan; float MinimumSpan; };
static_assert(offsetof(Width_Formation_TZ,Objects)==0); static_assert(offsetof(Width_Formation_TZ,Path)==0x58); static_assert(offsetof(Width_Formation_TZ,Offsets)==0xa0); static_assert(offsetof(Width_Formation_TZ,Keys)==0xb8); static_assert(offsetof(Width_Formation_TZ,KeyIndices)==0xd0); static_assert(offsetof(Width_Formation_TZ,Mode)==0x218); static_assert(offsetof(Width_Formation_TZ,MaximumSpan)==0x250); static_assert(offsetof(Width_Formation_TZ,MinimumSpan)==0x254);
struct Width_Cursor_TZ { game_stl::Vector<std::uint64_t> Storage; std::uint8_t Path[0x48]; std::uint8_t Cursor[0x20]; };
static_assert(offsetof(Width_Cursor_TZ,Path)==0x18); static_assert(sizeof(Width_Cursor_TZ)==0x80);
std::int64_t Truncate_Float_TZ(float x) { return _mm_cvttss_si64(_mm_set_ss(x)); }
void Append_Width_Float_TZ(game_stl::Vector<float>* v,float value) { if(v->Last==v->End) leaf::Insert_Dword_Reallocate_TA(v,v->Last,reinterpret_cast<const std::uint32_t*>(&value)); else *v->Last++=value; }
void Append_Width_Key_TZ(game_stl::Vector<Width_Key_TZ>* v,const Width_Key_TZ* key) { if(v->Last==v->End) leaf::Insert_Flag12_SM(v,v->Last,key); else { v->Last->Width=key->Width; v->Last->Offset=key->Offset; v->Last->Flag=key->Flag; ++v->Last; } }
void Append_Width_Index_TZ(game_stl::Vector<std::uint32_t>* v,std::uint32_t index) { if(v->Last==v->End) leaf::Insert_Dword_Reallocate_TA(v,v->Last,&index); else *v->Last++=index; }
}
namespace leaf {
void Build_Formation_Path_Widths_TZ(void* self,void* output) {
 auto* s=static_cast<Width_Formation_TZ*>(self); auto* out=static_cast<game_stl::Vector<float>*>(output); game_stl::Vector<Width_Pair_TZ> widths{};
 float minimum=s->MinimumSpan*2.0f; if(minimum==0.0f) minimum=Formation_Radius_QK(self)*20.0f;
 float maximum=(s->MaximumSpan*2.0f)/20.0f;
 if(maximum==0.0f) {
  float largest=0; if(static_cast<std::uint32_t>(s->Objects.size())) for(std::uint32_t i=0;;) {
   if(i<s->Objects.size() && s->Objects.First[i]) { auto* object=s->Objects.First[i]; float value=0; if(object->Type) { float radius=collision::Collision_Object_Width(object); float footprint=::tiny::Get_Float_Field<0x16d4>(object->Type); value=footprint+(radius*2.0f)/20.0f; } largest=Max_Original_TZ(value,largest); }
   ++i; if(i>=static_cast<std::uint32_t>(s->Objects.size())) break;
  }
  const auto count=static_cast<std::uint32_t>(s->Objects.size()); float root=foundation::Square_Root(static_cast<float>(static_cast<std::uint64_t>(count))); auto truncated=static_cast<std::uint32_t>(Truncate_Float_TZ(root)); auto side=truncated+1; if(truncated*truncated==count) side=truncated;
  const float area=Sum_Object_Footprints_PA(self)*1.8f; float lower=Max_Original_TZ(1.0f,area); maximum=static_cast<float>(static_cast<std::uint64_t>(side))*largest+0.25f; lower=foundation::Square_Root(lower); maximum=Max_Original_TZ(maximum,lower);
 }
 if(s->Mode==1) { if(!(Compute_Path_Widths_TS(self,&widths)&0xff)) { game_stl::Free_Storage(&widths); return; } }
 else if(s->Mode==2) {
  Width_Cursor_TZ cursor; leaf::Construct_Path_Cursor_T(&cursor,s->Path); const float radius=Formation_Radius_QK(self)*20.0f; if(widths.size()) widths.Last=widths.First;
  while(!leaf_h::Cursor_At_Last_Or_Empty(reinterpret_cast<leaf_h::Entries52Owner*>(&cursor))) { Width_Pair_TZ pair{radius,radius}; if(widths.Last==widths.End) Insert_Double_SY(&widths,widths.Last,&pair); else *widths.Last++=pair; Advance_Path_Distance_CD(&cursor,engine::pathfinding::Path_Sample_Interval()); }
  reinterpret_cast<LocomotorSubObject*>(cursor.Path)->~LocomotorSubObject(); if(cursor.Storage.First) game_stl::Deallocate_Bytes(cursor.Storage.First,cursor.Storage.capacity()*8);
 } else { game_stl::Free_Storage(&widths); return; }
 const auto window=static_cast<std::uint32_t>(Truncate_Float_TZ((minimum*0.5f)/ engine::pathfinding::Path_Sample_Interval()+2.0f))-1;
 if(widths.size()) for(std::uint32_t i=0;;) {
  float left=widths.First[i].Left,right=widths.First[i].Right; const auto next=i+1; auto limit=static_cast<std::uint32_t>(widths.size()); const auto stop=window+next; if(limit>=stop) limit=stop;
  for(std::uint32_t j=next;j<limit;++j) { const auto candidate=widths.First[j]; if(!(candidate.Left>left)) left=candidate.Left; if(!(candidate.Right>right)) right=candidate.Right; }
  widths.First[i].Left=left; widths.First[i].Right=right; Append_Width_Float_TZ(out,right+left); i=next; if(static_cast<std::uint64_t>(i)>=widths.size()) break;
 }
 // Widen each constriction backward, then propagate it through bounded runs.
 for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<out->size();) {
  const auto constriction=i; if(out->First[i]>=minimum) { ++i; continue; }
  for(std::uint32_t previous=i;previous;) { --previous; if(i-previous>2 && out->First[previous]>=minimum) break; out->First[previous]=out->First[constriction]; }
  ++i; std::uint32_t run=0;
  while(static_cast<std::uint64_t>(i)<out->size()) {
   const float value=out->First[i]; if(out->First[constriction]>value) break; ++run;
   if(!(value>=minimum)) { for(std::uint32_t j=0;j<run;++j) out->First[i-j]=out->First[constriction]; run=0; }
   else if(run>=static_cast<std::uint32_t>(Truncate_Float_TZ(maximum*2.5f))) break;
   ++i;
  }
 }
 Resize_Uninitialized_Triples_SV(&s->Offsets,0); if(s->Keys.size()) s->Keys.Last=s->Keys.First; if(s->KeyIndices.size()) s->KeyIndices.Last=s->KeyIndices.First;
 Width_Key_TZ key; key.Width=Formation_Radius_QK(self); key.Offset=0; key.Flag=0; Append_Width_Key_TZ(&s->Keys,&key);
 if(widths.size()) for(std::uint32_t i=0;;) {
  const auto count=s->Keys.size(); const auto last=static_cast<std::uint32_t>(count)-1; const auto* previous=last<count?&s->Keys.First[last]:reimpl::at<Width_Key_TZ>(0x140b2f110); const float left=widths.First[i].Left,right=widths.First[i].Right; float span=minimum;
  // COMISS minimum,width; JBE also chooses this branch for unordered values.
  if(!(minimum>out->First[i])) Append_Width_Index_TZ(&s->KeyIndices,0);
  else { Width_Key_TZ next; next.Width=out->First[i]/20.0f; next.Offset=0; next.Flag=0; if(next.Width!=previous->Width || previous->Offset!=0.0f) Append_Width_Key_TZ(&s->Keys,&next); Append_Width_Index_TZ(&s->KeyIndices,static_cast<std::uint32_t>(s->Keys.size())-1); span=out->First[i]; }
  span*=0.5f; key.Width=0; key.Offset=0; std::memset(&key.Flag,0,4);
  if(span>left || span>right) { if(!(right>left)) key.Offset=span-right; else key.Offset=left-span; }
  if(s->Offsets.Last==s->Offsets.End) Insert_Triple_Vector_TB(&s->Offsets,s->Offsets.Last,&key); else { (*s->Offsets.Last)[0]=0; (*s->Offsets.Last)[1]=key.Offset; (*s->Offsets.Last)[2]=0; ++s->Offsets.Last; }
  ++i; if(static_cast<std::uint64_t>(i)>=widths.size()) break;
 }
 Linearize_Curve_Runs_PV(self); Draw_Path_Widths_TR(self,&widths); game_stl::Free_Storage(&widths);
}
REIMPL_REPLACE(0x140412210,leaf::Build_Formation_Path_Widths_TZ);
}

namespace leaf {
void Bind_Custom_Image_Production_Sound() {
 engine::ui::Pushbutton_Sound_Service()=+[](const game_stl::String& name,std::uint32_t flags){leaf::Play_Named_SFX_XT(audio::Primary_Sound_Manager_Field<void,0>(),&name,0.f,0,flags);};
}
}
