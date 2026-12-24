#include "game/maps/catalog.hpp"
#include <vector>
#include "game/ai/perception_scratch.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/leaf/leaf_ac/leaf_api_ac.hpp"
#include "game/players/index_lookup.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/ai/personality_manager.hpp"
#include "game/xml/document.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/audio/music_database.hpp"
#include "game/render/draw_text.hpp"
#include "game/foundation/wide_strings.hpp"
#include "game/ui/render_pointer_vectors.hpp"
#include "game/ui/rc_control_parser.hpp"
#include "game/ui/control_images.hpp"
#include "game/ai/template_manager.hpp"
#include "game/ai/proposal_manager.hpp"
#include <string>
std::int64_t Name_Hash_Schrage(std::uint64_t,const std::string*);
#include "game/ui/gui_manager_runtime.hpp"
#include "game/ui/cycle_log.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/lua/cleanup.hpp"
#include "game/foundation/property_registry.hpp"
#include "game/modes/perception_grid.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/completion_callbacks.hpp"
#include "game/foundation/random_state.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/audio/miles_samples.hpp"
#include "game/render/color_conversion.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/tokenization.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/light_source.hpp"
#include "game/render/model_access.hpp"
#include "game/xml/document.hpp"
#include "game/io/archive_manager.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_jb/leaf_api_jb.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_tr/leaf_api_tr.hpp"
#include "game/leaf/leaf_kk/leaf_api_kk.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/core/debug.hpp"
#include <intrin.h>
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
#include "game/lua/lua_c/leaf_api_lua_c.hpp"
#include "game/lua/lua_f/leaf_api_lua_f.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/statics/static_templates.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_uf/leaf_api_uf.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_tn/leaf_api_tn.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_ne/leaf_api_ne.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/chunk/chunk_reader.hpp"
#include <windows.h>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
// Original names unknown. Layouts follow the indicated functions' field accesses.
struct Type_Link_UF { void* Opaque; Type_Link_UF* Parent; };
static_assert(offsetof(Type_Link_UF, Parent)==8);
struct Timed_Light_UF { std::uint8_t Pad[0xb0]; void* Parent; std::uint8_t PadB8[0x60]; float Remaining; };
static_assert(offsetof(Timed_Light_UF, Parent)==0xb0);
static_assert(offsetof(Timed_Light_UF, Remaining)==0x118);
struct Story_Load_UF { std::uint8_t Pad[0x360]; game_stl::Vector<game_stl::String> Names; std::uint8_t Pad378[0x30]; std::uint32_t Value; std::uint8_t Flag; };
static_assert(offsetof(Story_Load_UF,Names)==0x360);
static_assert(offsetof(Story_Load_UF,Value)==0x3a8);
static_assert(offsetof(Story_Load_UF,Flag)==0x3ac);
struct Dynamic_Words_UF { void* Vtable; std::uint32_t* Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(Dynamic_Words_UF,Data)==8);
static_assert(offsetof(Dynamic_Words_UF,Count)==0x10);
static_assert(offsetof(Dynamic_Words_UF,Capacity)==0x14);
struct Dynamic_Wide_UF { void* Vtable; game_stl::WString* Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(Dynamic_Wide_UF,Data)==8);
struct Message_Queues_UF { std::uint8_t Pad[0xa0]; CRITICAL_SECTION Lock; Dynamic_Words_UF First; Dynamic_Words_UF Second; Dynamic_Wide_UF Text; };
static_assert(offsetof(Message_Queues_UF,Lock)==0xa0);
static_assert(offsetof(Message_Queues_UF,First)==0xc8);
static_assert(offsetof(Message_Queues_UF,Second)==0xe0);
static_assert(offsetof(Message_Queues_UF,Text)==0xf8);
struct Collision_Load_UF { std::uint8_t Pad[0x38]; std::uint8_t Map[0x80]; std::uint32_t Value; std::uint8_t PadBC[0x1c]; void* Membership; std::uint8_t Flag; };
static_assert(offsetof(Collision_Load_UF,Map)==0x38);
static_assert(offsetof(Collision_Load_UF,Value)==0xb8);
static_assert(offsetof(Collision_Load_UF,Membership)==0xd8);
static_assert(offsetof(Collision_Load_UF,Flag)==0xe0);
struct Collision_Key_UF { std::uint8_t Pad[0x38]; std::uint32_t Key; };
static_assert(offsetof(Collision_Key_UF,Key)==0x38);
struct Dword_Pointer_UF { std::uint32_t Key; std::uint32_t Pad; void* Value; };
static_assert(offsetof(Dword_Pointer_UF,Value)==8);
void Append_Name_UF(game_stl::Vector<game_stl::String>* names,const game_stl::String* text) {
 if(names->Last==names->End) leaf::Insert_String_Copy_Reallocate_TD(names,names->Last,text);
 else { leaf::Copy_String_Construct(names->Last,text); ++names->Last; }
}
}
namespace leaf {
// CRT initializer table entries: fixed signal names, no incoming arguments.
void Register_Ability_Ready_UF() { Set_Deferred_Callback_UB(0x16,const_cast<char*>("Unit_Ability_Ready")); }
REIMPL_REPLACE(0x14001b2a0,leaf::Register_Ability_Ready_UF);
void Register_Unit_Damaged_UF() { Set_Deferred_Callback_UB(0xe,const_cast<char*>("Unit_Damaged")); }
REIMPL_REPLACE(0x14001cd50,leaf::Register_Unit_Damaged_UF);
void* Find_Localized_Text_UF(void* self,std::uint32_t key) { return Find_Localized_Text_TY(self,key,nullptr); }
REIMPL_REPLACE(0x1401faa20,leaf::Find_Localized_Text_UF);

// alLight: countdown at +0x118, parent at +0xb0 (0x14014ac26/67).
std::uintptr_t Update_Timed_Light_UF(void* self,float elapsed) {
 static_cast<engine::graphics::Light_Source*>(self)->Update(elapsed);return 0;
}

std::uint32_t Pop_Message_UF(void* self,std::uint32_t* first,std::uint32_t* second,void* text) {
 auto* q=static_cast<Message_Queues_UF*>(self);
 // Original IAT slots: EnterCriticalSection 0x1407fd1a8, LeaveCriticalSection 0x1407fd1b0.
 using Lock_Fn=void(WINAPI*)(LPCRITICAL_SECTION);
 (*reimpl::at<Lock_Fn>(reimpl::Import::KERNEL32_EnterCriticalSection))(&q->Lock);
 std::uint32_t result=0;
 if(q->First.Count!=0) {
  *first=q->First.Data[0]; *second=q->Second.Data[0];
  auto* source=q->Text.Data;
  if(text!=source) Assign_Wide_Text_TC(text,source->c_str(),source->Size);
  if(q->First.Count>0) {
   const auto n=q->First.Count-1;
   if(n!=0) {
    if(q->First.Capacity&0x80000000u) std::memmove(q->First.Data,q->First.Data+1,static_cast<std::size_t>(n)*4);
    else for(std::int32_t i=0;i<n;++i) q->First.Data[i]=q->First.Data[i+1];
   }
   --q->First.Count;
  }
  Erase_Dword_Vector_BP(&q->Second,0); Erase_Wide_Dynamic_Element_TY(&q->Text,0); result=1;
 }
 (*reimpl::at<Lock_Fn>(reimpl::Import::KERNEL32_LeaveCriticalSection))(&q->Lock);
 return result;
}
REIMPL_REPLACE(0x140225d80,leaf::Pop_Message_UF);

std::uint32_t Load_Story_Names_UF(void* self,void* input) {
 auto* s=static_cast<Story_Load_UF*>(self); auto* reader=static_cast<ChunkReaderClass*>(input);
 Resize_Strings_UA(&s->Names,0);
 game_stl::String text{}; game_stl::Construct_Empty(&text);
 std::uint8_t good=1;
 while(reader->Open_Chunk()) {
  const auto id=reader->Cur_Chunk_Id();
  if(id==0x19) good &= static_cast<std::uint8_t>(Load_Story_Fields_TN(self,input));
  else if(id==0x1a) while(reader->Open_Micro_Chunk()) {
   switch(reader->Cur_Micro_Chunk_Id()) {
    case 0x25: good &= static_cast<std::uint8_t>(reader->Read_String(reinterpret_cast<std::string*>(&text),nullptr)); Append_Name_UF(&s->Names,&text); break;
    case 0x27: reader->Read(&s->Value,4,nullptr); break;
    case 0x2e: reader->Read(&s->Flag,1,nullptr); break;
   }
   reader->Close_Micro_Chunk();
  }
  reader->Close_Chunk();
 }
 game_stl::Tidy(&text); return good;
}
REIMPL_REPLACE(0x14045ba80,leaf::Load_Story_Names_UF);

std::uint32_t Load_Collision_System_UF(void* self,void* input) {
 auto* s=static_cast<Collision_Load_UF*>(self); auto* r=static_cast<ChunkReaderClass*>(input);
 Clear_Collision_System_RC(self); std::uint8_t good=1;
 while(r->Open_Chunk()) {
  switch(r->Cur_Chunk_Id()) {
   case 0: { std::uint8_t part=1;
    while(r->Open_Micro_Chunk()) {
     switch(r->Cur_Micro_Chunk_Id()) {
      case 0: r->Read(&s->Value,4,nullptr); break;
      case 1: r->Read(&s->Flag,1,nullptr); break;
      case 2: { std::uint64_t saved=0; part &= static_cast<std::uint8_t>(r->Read(&saved,8,nullptr)); foundation::register_saved_identity(saved,reinterpret_cast<std::uintptr_t>(self)); break; }
      default: part=0; break;
     }
     r->Close_Micro_Chunk();
    } good &= part; break;
   }
   case 1: { std::uint8_t part=1;
    while(r->Open_Chunk()) {
     void* object=Load_Collision_Object_NE(input);
     if(object) { Dword_Pointer_UF record{static_cast<Collision_Key_UF*>(object)->Key,0,object}; std::uintptr_t out[2]; Insert_Dword_Pointer_QJ(s->Map,out,&record); }
     else part=0;
     r->Close_Chunk();
    } good &= part; break;
   }
   case 2: good &= static_cast<std::uint8_t>(Load_Membership_List_UC(input,&s->Membership)); break;
   default: good=0; break;
  }
  r->Close_Chunk();
 }
 // 0x1405097ef computes callback 0x140503880; registration helper has no public declaration.
 foundation::enqueue_completion_callback(reinterpret_cast<void*>(reimpl::original<void(*)(void*)>(0x140503880)),self);
 return good;
}
REIMPL_REPLACE(0x140509660,leaf::Load_Collision_System_UF);
}

namespace {
struct String_Pair_UF { game_stl::String Key,Value; };
static_assert(sizeof(String_Pair_UF)==0x40);
struct Options_UF { std::int32_t Integers[7]; float Float; std::uint8_t Flags; };
static_assert(offsetof(Options_UF,Float)==0x1c);
static_assert(offsetof(Options_UF,Flags)==0x20);
struct Story_Parameter_UF { std::uint8_t Pad[0x18]; game_stl::String Name; std::uint8_t Pad38[0x328]; game_stl::Vector<game_stl::String> Planets; game_stl::String Value; };
static_assert(offsetof(Story_Parameter_UF,Name)==0x18);
static_assert(offsetof(Story_Parameter_UF,Planets)==0x360);
static_assert(offsetof(Story_Parameter_UF,Value)==0x378);
struct Refund_UF { game_stl::Vector<void*> Lists[2]; std::uint32_t Player; };
static_assert(offsetof(Refund_UF,Player)==0x30);
struct Registry_UF { std::uint8_t Pad[0x18]; void* Registry; };
static_assert(offsetof(Registry_UF,Registry)==0x18);
struct Attachment_UF { std::uint8_t Pad[0x138]; std::uint32_t Mode; std::int32_t Pad13c; std::int32_t Id; };
static_assert(offsetof(Attachment_UF,Mode)==0x138);
static_assert(offsetof(Attachment_UF,Id)==0x140);
struct Attached_Object_UF { std::uint8_t Pad[0x38]; std::uint8_t Signal_Receiver[0xc8]; Attachment_UF* Attachment; };
static_assert(offsetof(Attached_Object_UF,Signal_Receiver)==0x38);
static_assert(offsetof(Attached_Object_UF,Attachment)==0x100);
struct Selection_Key_UF { void* Vtable; std::uint8_t Pad[0x10]; std::string Key; };
static_assert(offsetof(Selection_Key_UF,Key)==0x18);
struct Id_Object_UF { std::uint8_t Pad[0x10]; std::uint32_t Id; };
static_assert(offsetof(Id_Object_UF,Id)==0x10);
struct Selection_Result_UF { Id_Object_UF** First; std::uint64_t Count; };
static_assert(offsetof(Selection_Result_UF,Count)==8);
}
namespace leaf {
// Switch table at 0x1402529d8 decoded to cases 0..8 in order.
void Describe_Lua_Value_UF(void* state,std::int32_t* type,void* text,std::uint8_t pop) {
 auto* L=static_cast<lua50::lua_State*>(state);
 *type=lua_type(L,-1);
 const char* plain=nullptr;
 switch(*type) {
  case 1: plain=reimpl::at<const char>(lua_toboolean(L,-1)?0x1408043c0:0x1408043c8); break;
  case 2: case 7:
   if(luaL_callmeta(L,-1,reimpl::at<const char>(0x1408560e8))) {
    const auto length=lua_strlen(L,-1); const char* value=lua_tostring(L,-1);
    Assign_String_TA(text,value,length); lua_settop(L,-2);
   } else Format_String_UA(text,"userdata: %p",lua_topointer(L,-1));
   break;
  case 3: { char buffer[16]; const auto number=lua_tonumber(L,-1); Format_Narrow_Unbounded_Flagged_IY(buffer,"%d",static_cast<std::int32_t>(number)); Assign_String_TA(text,buffer,std::strlen(buffer)); break; }
  case 4: plain=lua_tostring(L,-1); break;
  case 5: Format_String_UA(text,"table: %p",lua_topointer(L,-1)); break;
  case 6: Format_String_UA(text,"function: %p",lua_topointer(L,-1)); break;
  case 8: Format_String_UA(text,"thread: %p",lua_tothread(L,-1)); break;
  default: plain=reimpl::at<const char>(0x1408568cc); break;
 }
 if(plain) Assign_String_TA(text,plain,std::strlen(plain));
 if(pop) lua_settop(L,-2);
}
REIMPL_REPLACE(0x1402527f0,leaf::Describe_Lua_Value_UF);

std::uint32_t Append_Game_Options_UF(void*,void* output,const void* options) {
 auto* v=static_cast<game_stl::Vector<String_Pair_UF>*>(output); auto* o=static_cast<const Options_UF*>(options);
 constexpr const char* keys[]={"GO_CREDITS","GO_STARTTECHLEVEL","GO_MAXTECHLEVEL","GO_ALLOWAUTORESOLVE","GO_GAMETIMER","GO_WINCONDITION","GO_WINCONDITIONINTPARAM","GO_WINCONDITIONFLOATPARAM","GO_FLAGS"};
 constexpr std::uint64_t lengths[]={10,17,15,19,12,15,23,25,8};
 std::uint32_t result=0;
 for(unsigned i=0;i<9;++i) {
  Resize_String_Pairs_UA(v,v->size()+1);
  Assign_String_TA(&v->Last[-1].Key,keys[i],lengths[i]);
  if(i<7) result=Format_String_UA(&v->Last[-1].Value,"%lld",static_cast<std::int64_t>(o->Integers[i]));
  else if(i==7) result=Format_String_UA(&v->Last[-1].Value,"%f",static_cast<double>(o->Float));
  else result=Format_String_UA(&v->Last[-1].Value,"%lld",static_cast<std::uint32_t>(o->Flags));
 }
 return result;
}
REIMPL_REPLACE(0x140074a90,leaf::Append_Game_Options_UF);

std::uintptr_t Set_Story_Planets_UF(void* self,std::int32_t index,void* input) {
 auto* s=static_cast<Story_Parameter_UF*>(self); auto* args=static_cast<game_stl::Vector<game_stl::String>*>(input);
 if(index==0) { auto* value=args->First; return &s->Value!=value?reinterpret_cast<std::uintptr_t>(Assign_String_TA(&s->Value,value->c_str(),value->Size)):0; }
 if(index!=1) return 0;
 Resize_Strings_UA(&s->Planets,0);
 for(std::uint32_t i=0;i<args->size();++i) {
  if(!args->First[i].Size) continue;
  char upper[256]; std::strcpy(upper,args->First[i].c_str());
  foundation::Uppercase(upper);
  game_stl::String value{}; game_stl::Construct_Empty(&value);
  engine::lua::With_Cleanup(&value,engine::lua::Tidy_String,[&]{
   Assign_String_TA(&value,upper,std::strlen(upper));
   Append_Name_UF(&s->Planets,&value);
   if(!Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),upper)) Story_Log_Printf_NL("Error!  Story Mode - Event %s, invalid planet name %s\015\012",s->Name.c_str(),upper);
  });
 }
 return 0; // Paths without the assignment return an incidental register value (rule 5).
}
REIMPL_REPLACE(0x140466ad0,leaf::Set_Story_Planets_UF);

void Refund_Queued_Objects_UF(void* self) {
 auto* s=static_cast<Refund_UF*>(self);
 for(auto& list:s->Lists) {
  for(std::uint32_t i=0;i<list.size();++i) {
   void* player=::players::Native_Index_Lookup<void*(*)(void*,std::uint32_t)>()(::players::Primary_Field<void>(),s->Player);
   if(player) { const float amount=reimpl::original<float(*)(void*)>(0x140499000)(list.First[i]); Player_Add_Credits_NF(player,amount,1); }
   // Preserve the pre-singleton load of the vector's storage.
   auto* first=list.First; auto* signal=statics::Signal_Generator();
   Dispatch_Optional_Signal_UB(signal,player,3,reinterpret_cast<std::uintptr_t>(first[i]));
   void* object=list.First[i];
   if(object) {
    // Signature from call site 0x1404987bd: rcx object, edx 1, r8 object (loaded after signal call).
    using Release=void(*)(void*,std::uint32_t,void*);
    (*static_cast<Release**>(object))[1](object,1,object);
   }
  }
  if(list.size()) list.Last=list.First;
 }
}
REIMPL_REPLACE(0x1404986a0,leaf::Refund_Queued_Objects_UF);

std::uintptr_t Notify_Attached_Object_UF(void* self,void* object,std::uint32_t reason) {
 auto* o=static_cast<Attached_Object_UF*>(object);
 if(reason==3 && o->Attachment && o->Attachment->Mode-4u<4u) return 0;
 Dispatch_Optional_Signal_UB(statics::Signal_Generator(),object?o->Signal_Receiver:nullptr,0x29,0);
 void* found=nullptr;
 if(auto* a=o->Attachment) {
  auto* result=static_cast<Selection_Result_UF*>(Find_Crc_Keyed_Entry(a,static_cast<Selection_Key_UF*>(self)->Key));
  std::int32_t id;
  if(result->Count) id=static_cast<std::int32_t>((*result->First)->Id);
  else { id=a->Id; if(id<0) goto dispatch; }
  found=collision::Find_Object_By_Id((*engine::modes::Manager_Field<Registry_UF*,0x38>())->Registry,static_cast<std::uint32_t>(id));
 }
 dispatch:
 // Signature from call site 0x1406f3b55: rcx self, rdx object, r8 resolved; call + ret passes rax.
 using Notify=std::uintptr_t(*)(void*,void*,void*);
 return (*static_cast<Notify**>(self))[31](self,object,found);
}
REIMPL_REPLACE(0x1406f3aa0,leaf::Notify_Attached_Object_UF);
}

namespace leaf {
void Set_Planet_Row_Visible_UF(std::int32_t row,std::uint8_t visible) {
 game_stl::String name{}; game_stl::Construct_Empty(&name);
 auto* manager=engine::ui::Primary_GUI_Field<void,0>();
 Format_String_UA(&name,"IDC_PLANET_NAME%d",row);
 Set_Gadget_Visible_NY(manager,*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&name),visible);
 Format_String_UA(&name,"IDC_STATUS_STATIC%d",row);
 Set_Gadget_Visible_NY(manager,*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&name),visible);
 Format_String_UA(&name,"IDC_PLANET_ICON%d",row);
 engine::ui::Clear_Named_Custom_Image_Tint(manager,*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&name));
 Set_Gadget_Visible_NY(manager,*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&name),0);
 engine::ui::Clear_Named_Custom_Image_Border_Color(manager,*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&name));
 Format_String_UA(&name,"IDC_CREDIT_STATIC%d",row);
 Set_Gadget_Visible_NY(manager,*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&name),visible);
 Format_String_UA(&name,"IDC_SS_ICON%d",row);
 Set_Gadget_Visible_NY(manager,*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&name),visible);
 engine::ui::Clear_Named_Custom_Image_Border_Color(manager,*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&name));
 Format_String_UA(&name,"IDC_PA_ICON%d",row);
 Set_Gadget_Visible_NY(manager,*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&name),visible);
 engine::ui::Clear_Named_Custom_Image_Border_Color(manager,*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&name));
 Format_String_UA(&name,"IDC_PW_ICON%d",row);
 Set_Gadget_Visible_NY(manager,*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&name),visible);
 engine::ui::Clear_Named_Custom_Image_Border_Color(manager,*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&name));
 Format_String_UA(&name,"IDC_SS_LEVEL_STATIC%d",row);
 Set_Gadget_Visible_NY(manager,*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&name),visible);
 Format_String_UA(&name,"IDC_GB_ICON%d",row);
 Set_Gadget_Visible_NY(manager,*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&name),visible);
 engine::ui::Clear_Named_Custom_Image_Border_Color(manager,*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&name));
 Format_String_UA(&name,"IDC_GB_LEVEL_STATIC%d",row);
 Set_Gadget_Visible_NY(manager,*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&name),visible);
 Format_String_UA(&name,"IDC_SU_ICON%d",row);
 Set_Gadget_Visible_NY(manager,*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&name),visible);
 engine::ui::Clear_Named_Custom_Image_Border_Color(manager,*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&name));
 Format_String_UA(&name,"IDC_NUM_SU_STATIC%d",row);
 Set_Gadget_Visible_NY(manager,*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&name),visible);
 Format_String_UA(&name,"IDC_GU_ICON%d",row);
 Set_Gadget_Visible_NY(manager,*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&name),visible);
 engine::ui::Clear_Named_Custom_Image_Border_Color(manager,*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&name));
 Format_String_UA(&name,"IDC_NUM_GU_STATIC%d",row);
 Set_Gadget_Visible_NY(manager,*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&name),visible);
 Format_String_UA(&name,"IDC_SP_ICON%d",row);
 Set_Gadget_Visible_NY(manager,*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&name),visible);
 engine::ui::Clear_Named_Custom_Image_Border_Color(manager,*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&name));
 Format_String_UA(&name,"IDC_GP_ICON%d",row);
 Set_Gadget_Visible_NY(manager,*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&name),visible);
 engine::ui::Clear_Named_Custom_Image_Border_Color(manager,*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&name));
 Format_String_UA(&name,"IDC_PER_SP_STATIC%d",row);
 Set_Gadget_Visible_NY(manager,*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&name),visible);
 Format_String_UA(&name,"IDC_PER_GP_STATIC%d",row);
 Set_Gadget_Visible_NY(manager,*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&name),visible);
 for(std::int32_t hero=0;hero<8;++hero) {
 Format_String_UA(&name,"IDC_HERO%d_ICON%d",row,hero);
 Set_Gadget_Visible_NY(manager,*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&name),0);
 engine::ui::Clear_Named_Custom_Image_Tint(manager,*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&name));
 engine::ui::Clear_Named_Custom_Image_Border_Color(manager,*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&name));
 Invoke_Named_Control_Slot12_RD(manager,*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&name));
 }
 Format_String_UA(&name,"IDC_POP_CAP_%d",row);
 Set_Gadget_Visible_NY(manager,*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&name),visible);
 Format_String_UA(&name,"IDC_BASE_CREDIT_VALUE_%d",row);
 Set_Gadget_Visible_NY(manager,*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&name),0);
 Format_String_UA(&name,"IDC_TRADE_ROUTE_INCOME_%d",row);
 Set_Gadget_Visible_NY(manager,*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&name),0);
 Format_String_UA(&name,"IDC_MINING_FACILITY_ICON_%d",row);
 Set_Gadget_Visible_NY(manager,*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&name),0);
 engine::ui::Clear_Named_Custom_Image_Border_Color(manager,*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&name));
 Format_String_UA(&name,"IDC_NUM_MINING_FACILITIES_STATIC_%d",row);
 Set_Gadget_Visible_NY(manager,*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&name),0);
 Format_String_UA(&name,"IDC_MINING_FACILITY_INCOME_%d",row);
 Set_Gadget_Visible_NY(manager,*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&name),0);
 Format_String_UA(&name,"IDC_TOTAL_INCOME_%d",row);
 Set_Gadget_Visible_NY(manager,*reimpl::at<std::int32_t>(0x140a12228),reinterpret_cast<const std::string*>(&name),0);
 game_stl::Tidy(&name);
}
REIMPL_REPLACE(0x140113050,leaf::Set_Planet_Row_Visible_UF);
}

namespace {
struct Named_Node_UF { Named_Node_UF* Next; Named_Node_UF* Previous; game_stl::String Key; void* Value; };
static_assert(offsetof(Named_Node_UF,Key)==0x10);
static_assert(offsetof(Named_Node_UF,Value)==0x30);
struct Named_Map_UF { std::uint64_t Policy; Named_Node_UF* Head; std::uint64_t Count; void* Buckets; std::uint8_t Pad20[0x10]; std::uint64_t Mask; };
static_assert(offsetof(Named_Map_UF,Head)==8);
static_assert(offsetof(Named_Map_UF,Mask)==0x30);
struct Named_Owner_UF { void* Vtable; Named_Map_UF Map; };
static_assert(offsetof(Named_Owner_UF,Map)==8);
struct Named_Position_UF { Named_Node_UF* Next; Named_Node_UF* Found; };
static_assert(offsetof(Named_Position_UF,Found)==8);
struct Named_Pair_UF { game_stl::String Key; void* Value; };
static_assert(offsetof(Named_Pair_UF,Value)==0x20);
void* Find_Named_UF(Named_Owner_UF* owner,const void* key) {
 auto hash=Name_Hash_Schrage(reinterpret_cast<std::uint64_t>(&owner->Map),reinterpret_cast<const std::string*>(key));
 Named_Position_UF out;
 leaf::Find_String_Hash_Position_KO(&owner->Map,&out,key,hash);
 auto* node=out.Found?out.Found:owner->Map.Head;
 return node==owner->Map.Head?nullptr:node->Value;
}
struct Three_Token_Lists_UF { std::uint8_t Pad[0x58]; std::uint8_t B[0x30]; game_stl::Vector<void*> C; std::uint8_t PadA0[0x18]; game_stl::Vector<void*> A; };
static_assert(offsetof(Three_Token_Lists_UF,B)==0x58);
static_assert(offsetof(Three_Token_Lists_UF,C)==0x88);
static_assert(offsetof(Three_Token_Lists_UF,A)==0xb8);
struct Text_Origin_UF { std::uint8_t Pad[0xb8]; float X,Y; };
static_assert(offsetof(Text_Origin_UF,X)==0xb8);
static_assert(offsetof(Text_Origin_UF,Y)==0xbc);
struct Text_Gadget_UF { std::uint8_t Pad[0x44]; float X,Y; std::uint8_t Pad4c[0x34]; Text_Origin_UF* Parent; std::uint8_t Pad88[0x30]; void* Font; std::uint8_t PadC0[0x24]; std::uint8_t Image,Flag; std::uint8_t PadE6[0x19a]; float OffsetX,OffsetY; };
static_assert(offsetof(Text_Gadget_UF,X)==0x44);
static_assert(offsetof(Text_Gadget_UF,Y)==0x48);
static_assert(offsetof(Text_Gadget_UF,Parent)==0x80);
static_assert(offsetof(Text_Gadget_UF,Font)==0xb8);
static_assert(offsetof(Text_Gadget_UF,Image)==0xe4);
static_assert(offsetof(Text_Gadget_UF,Flag)==0xe5);
static_assert(offsetof(Text_Gadget_UF,OffsetX)==0x280);
static_assert(offsetof(Text_Gadget_UF,OffsetY)==0x284);
struct Text_Size_UF { std::uint8_t Pad[8]; float Width,Height; };
static_assert(offsetof(Text_Size_UF,Width)==8);
static_assert(offsetof(Text_Size_UF,Height)==0xc);
}
namespace leaf {
std::uint8_t Load_Named_Property_Pairs_UF(void* self,void* input,void*,std::uint8_t merge) {
 auto* owner=static_cast<Named_Owner_UF*>(self);std::uint8_t good=1;
 do {
  std::string name;
  const auto status=static_cast<std::int32_t>(Xml_Cursor_Get_Name(input,&name));
  if(status<0)good=0;
  else {
   void* existing=Find_Named_UF(owner,Uppercase_Thread_String_UB(&name));
   if(existing&&!merge)good=0;
   else if(!engine_xml::Has_Children(input))good=0;
   else if(engine_xml::Enter(input)!=0)good=0;
   else {
    if(merge&&existing)Parse_Required_Property_Pair_LB(existing,input);
    else {
     void* pair=Create_Property_Pair_UC(input,&name);
     struct Pair_Guard{void* P;~Pair_Guard(){if(P)engine::ai::Release_Proposal_Pair(nullptr,P);}}pair_guard{pair};
     if(!pair)good=0;
     else if(engine::ai::Insert_Proposal_Value(owner,reinterpret_cast<const game_stl::String*>(&name),pair))pair_guard.P=nullptr;
    }
    if(engine_xml::Leave(input)!=0)good=0;
   }
  }
  if(Xml_Cursor_Next_Sibling(input)!=0)return good;
 }while(true);
}
REIMPL_REPLACE(0x1406b76a0,leaf::Load_Named_Property_Pairs_UF);

std::uint8_t Append_Named_Tokens_UF(void* self,std::uint32_t kind,const void* input) {
 if(!self||!input||kind>=3)return 0;auto* p=static_cast<engine::ai::Personality*>(self);
 auto* list=&p->Lists[kind==0?5:kind==1?1:3];auto* text=static_cast<const game_stl::String*>(input);
 std::string buffer(text->c_str(),text->Size);bool good=true;
 for(char* token=foundation::Tokenize(buffer.data()," \t\r\n,");token;token=foundation::Tokenize(nullptr," \t\r\n,")){
  std::string name=token;auto* owner=engine::ai::Template_Registry_Slot();
  void* value=owner?reinterpret_cast<void*>(Tree_Find_Value_Or_Zero(owner,&name)):nullptr;
  if(!value)good=false;else if(list->Last!=list->End)*list->Last++=value;else Insert_Qword_SV(list,list->Last,&value);
 }return good?1:0;
}

REIMPL_REPLACE(0x1406102b0,leaf::Append_Named_Tokens_UF);

void Measure_Wide_Text_Prefix_UF(void* self,const wchar_t* text,void* output,std::int32_t length) {
 auto* p=static_cast<Text_Gadget_UF*>(self);auto* out=static_cast<Text_Size_UF*>(output);
 const float width=static_cast<float>(Read_First_Of_Zeroed_Pair()),height=static_cast<float>(Read_Second_Of_Zeroed_Pair());
 const auto full=std::wcslen(text);if(length<0 || static_cast<std::size_t>(length)>full)length=static_cast<std::int32_t>(full);
 game_stl::WString value{};value.Capacity=7;struct Text_Guard{game_stl::WString& Text;~Text_Guard(){game_stl::Tidy(&Text);}} text_guard{value};
 foundation::Assign_Wide_String(&value,text,static_cast<std::size_t>(length));const float color[4]={1,1,1,1};engine::graphics::Draw_Text draw;
 engine::graphics::Construct_Draw_Text_Positioned(&draw,&value,(p->OffsetX+p->X)+p->Parent->X,(p->OffsetY+p->Y)+p->Parent->Y,color,p->Font,p->Image,p->Flag);
 struct Guard{engine::graphics::Draw_Text& Draw;~Guard(){engine::graphics::Destroy_Draw_Text(&Draw);}} guard{draw};
 float left,right,top,bottom;DrawTextClass_Compute_Texture_Rect_NE(&draw,&left,&right,&top,&bottom);out->Width=right*width-left*width;out->Height=bottom*height-top*height;
}

REIMPL_REPLACE(0x1401f3c20,leaf::Measure_Wide_Text_Prefix_UF);
}

namespace {
struct Triple_Vector_Record_UF {
 game_stl::Vector<std::uint64_t> Qwords;
 game_stl::Vector<std::uint64_t> Tooltips;
 game_stl::Vector<std::uint32_t> Dwords;
 std::uint32_t A,B,C,D,E; std::uint8_t F; std::uint8_t Pad5d[3];
 std::uint32_t G,H,I; std::uint8_t J,K; std::uint8_t Pad6e[2];
};
static_assert(sizeof(Triple_Vector_Record_UF)==0x70);
static_assert(offsetof(Triple_Vector_Record_UF,Qwords)==0);
static_assert(offsetof(Triple_Vector_Record_UF,Tooltips)==0x18);
static_assert(offsetof(Triple_Vector_Record_UF,Dwords)==0x30);
static_assert(offsetof(Triple_Vector_Record_UF,A)==0x48);
static_assert(offsetof(Triple_Vector_Record_UF,B)==0x4c);
static_assert(offsetof(Triple_Vector_Record_UF,C)==0x50);
static_assert(offsetof(Triple_Vector_Record_UF,D)==0x54);
static_assert(offsetof(Triple_Vector_Record_UF,E)==0x58);
static_assert(offsetof(Triple_Vector_Record_UF,F)==0x5c);
static_assert(offsetof(Triple_Vector_Record_UF,G)==0x60);
static_assert(offsetof(Triple_Vector_Record_UF,H)==0x64);
static_assert(offsetof(Triple_Vector_Record_UF,I)==0x68);
static_assert(offsetof(Triple_Vector_Record_UF,J)==0x6c);
static_assert(offsetof(Triple_Vector_Record_UF,K)==0x6d);
using Wide_Color_UF=engine::ui::Cycle_Log_Line;
static_assert(sizeof(Wide_Color_UF)==0x30);
static_assert(offsetof(Wide_Color_UF,Color)==0x20);
void Destroy_Wide_Colors_UF(Wide_Color_UF* first,Wide_Color_UF* last) {
 for(;first!=last;++first) {  leaf::Tidy_WString_Member_Entry(&first->Text); }
}
struct Parser_Token_UF { Parser_Token_UF* Next; std::uint8_t Pad8[8]; std::uint32_t Kind; std::uint8_t Pad14[4]; game_stl::String Text; std::uint32_t Line; std::uint8_t Flag; };
static_assert(offsetof(Parser_Token_UF,Next)==0);
static_assert(offsetof(Parser_Token_UF,Kind)==0x10);
static_assert(offsetof(Parser_Token_UF,Text)==0x18);
static_assert(offsetof(Parser_Token_UF,Line)==0x38);
static_assert(offsetof(Parser_Token_UF,Flag)==0x3c);
struct Parsed_Combobox_UF { std::uint8_t Pad[8]; std::uint32_t Line; std::uint8_t PadC[4]; game_stl::String Name; std::uint32_t Kind; std::int32_t Pixels[4]; float Normalized[4]; };
static_assert(offsetof(Parsed_Combobox_UF,Line)==8);
static_assert(offsetof(Parsed_Combobox_UF,Name)==0x10);
static_assert(offsetof(Parsed_Combobox_UF,Kind)==0x30);
static_assert(offsetof(Parsed_Combobox_UF,Pixels)==0x34);
static_assert(offsetof(Parsed_Combobox_UF,Normalized)==0x44);
struct Combobox_Node_UF { Combobox_Node_UF* Next; Combobox_Node_UF* Previous; void* Object; };
static_assert(offsetof(Combobox_Node_UF,Next)==0);
static_assert(offsetof(Combobox_Node_UF,Previous)==8);
static_assert(offsetof(Combobox_Node_UF,Object)==0x10);
struct Combobox_List_UF { std::uint8_t Pad[0xc8]; Combobox_Node_UF* Head; std::uint64_t Count; };
static_assert(offsetof(Combobox_List_UF,Head)==0xc8);
static_assert(offsetof(Combobox_List_UF,Count)==0xd0);
}
namespace leaf {
void* Insert_Triple_Vector_UF(void* self,void* output,void* position,const void* value) {
 auto* v=static_cast<game_stl::Vector<Triple_Vector_Record_UF>*>(self); auto* at=static_cast<Triple_Vector_Record_UF*>(position);
 auto** out=static_cast<void**>(output);
 if(v->Last==v->End) { *out=Insert_Locomotor_Element_SL(self,position,value); return output; }
 if(at==v->Last) { reimpl::original<void*(*)(void*,const void*)>(0x1405c45d0)(v->Last,value); ++v->Last; *out=position; return output; }
 Triple_Vector_Record_UF copy; reimpl::original<void*(*)(void*,const void*)>(0x1405c45d0)(&copy,value);
 auto* source=v->Last-1; reimpl::original<void*(*)(void*,const void*)>(0x1405c45d0)(v->Last,source); ++v->Last;
 for(;source!=at;--source) {
  auto* target=source; auto* previous=source-1;
  if(&target->Qwords!=&previous->Qwords) Assign_Qword_Vector_SO(&target->Qwords,previous->Qwords.First,previous->Qwords.Last);
  if(&target->Tooltips!=&previous->Tooltips) Assign_Tooltip_Vector_SY(&target->Tooltips,previous->Tooltips.First,previous->Tooltips.Last);
  if(&target->Dwords!=&previous->Dwords) {
   auto* first=previous->Dwords.First; const auto bytes=reinterpret_cast<std::uintptr_t>(previous->Dwords.Last)-reinterpret_cast<std::uintptr_t>(first);
   if(bytes/4>target->Dwords.capacity()) Discard_And_Grow_Dwords_ST(&target->Dwords,bytes/4);
   std::memmove(target->Dwords.First,first,bytes); target->Dwords.Last=target->Dwords.First+bytes/4;
  }
  target->A=previous->A; target->B=previous->B; target->C=previous->C; target->D=previous->D; target->E=previous->E; target->F=previous->F;
  target->G=previous->G; target->H=previous->H; target->I=previous->I; target->J=previous->J; target->K=previous->K;
 }
 Assign_Triple_Vector_Record_UC(at,&copy); reinterpret_cast<LocomotorElement*>(&copy)->~LocomotorElement(); *out=position; return output;
}
REIMPL_REPLACE(0x140553cc0,leaf::Insert_Triple_Vector_UF);

void* Insert_Wide_Color_UF(void* self,void* position,const void* value) {
 auto* v=static_cast<game_stl::Vector<Wide_Color_UF>*>(self); auto* at=static_cast<Wide_Color_UF*>(position);
 const auto offset=at-v->First; const auto old_size=v->size(); constexpr std::uint64_t limit=0x555555555555555;
 if(old_size==limit) Throw_Container_Length_RX();
 const auto count=old_size+1; auto capacity=v->capacity(); if(capacity>limit-capacity/2) Throw_Bad_Array_New_Length_Entry();
 capacity+=capacity/2; if(capacity<count) capacity=count; if(capacity>limit) Throw_Bad_Array_New_Length_Entry();
 auto* storage=static_cast<Wide_Color_UF*>(game_stl::Allocate_Bytes(capacity*sizeof(Wide_Color_UF))); auto* inserted=storage+offset;
 auto* constructed_begin=inserted+1; auto* constructed_end=inserted+1;
 try {
  Copy_Wide_Color_UC(inserted,value); constructed_begin=inserted;
  auto copy_range=[&](Wide_Color_UF* first,Wide_Color_UF* last,Wide_Color_UF* destination) {
   auto* end=destination;
   try { for(;first!=last;++first,++end) Copy_Wide_Color_UC(end,first); }
   catch(...) { Destroy_Wide_Colors_UF(destination,end); throw; }
  };
  if(at==v->Last) { copy_range(v->First,v->Last,storage); constructed_begin=storage; }
  else { copy_range(v->First,at,storage); constructed_begin=storage; copy_range(at,v->Last,inserted+1); }
 } catch(...) {
  // EH funclet 0x1407e29d0: destroy the completed range (0x14009f250), free storage (0x14009f290), rethrow.
  Destroy_Wide_Colors_UF(constructed_begin,constructed_end); game_stl::Deallocate_Bytes(storage,capacity*sizeof(Wide_Color_UF)); throw;
 }
 if(v->First) { Destroy_Wide_Colors_UF(v->First,v->Last); game_stl::Deallocate_Bytes(v->First,v->capacity()*sizeof(Wide_Color_UF)); }
 v->First=storage; v->Last=storage+count; v->End=storage+capacity; return inserted;
}
REIMPL_REPLACE(0x14009ee00,leaf::Insert_Wide_Color_UF);

void Parse_Combobox_UF(void*,void* output,void* input){engine::ui::Parse_RC_Combobox(*static_cast<engine::ui::Dialog*>(output),*static_cast<engine::gui::script::Token_Node**>(input));}
REIMPL_REPLACE(0x1401dcd20,leaf::Parse_Combobox_UF);
}

namespace {
std::int32_t Thread_Epoch_UF() { auto* blocks=reinterpret_cast<std::uint8_t**>(__readgsqword(0x58)); struct Epoch {std::uint8_t Pad[0xd4];std::int32_t Value;}; static_assert(offsetof(Epoch,Value)==0xd4); return reinterpret_cast<Epoch*>(blocks[*reimpl::at<std::uint32_t>(0x140b3b9a0)])->Value; }
void Guard_UF(std::uintptr_t guard,std::uintptr_t destructor) {
 if(*reimpl::at<std::int32_t>(guard)>Thread_Epoch_UF()) {
  reimpl::call<void>(0x14076a054,reimpl::at<void>(guard));
  if(*reimpl::at<std::int32_t>(guard)==-1) { reimpl::call<std::int32_t>(0x140769ee4,reimpl::at<void>(destructor)); reimpl::call<void>(0x140769ff4,reimpl::at<void>(guard)); }
 }
}
struct Script_Evaluator_UF { std::uint8_t Pad[0x98]; void* Object; };
static_assert(offsetof(Script_Evaluator_UF,Object)==0x98);
struct Type_Object_UF { std::uint8_t Pad[0x298]; void* Type; };
static_assert(offsetof(Type_Object_UF,Type)==0x298);
struct Dynamic_Objects_UF { void* Vtable; Type_Object_UF** Data; std::int32_t Count; };
static_assert(offsetof(Dynamic_Objects_UF,Data)==8);
static_assert(offsetof(Dynamic_Objects_UF,Count)==0x10);
struct Playback_List_UF {void* Vtable; void** Data;std::int32_t Count;std::uint32_t Capacity;};
// Faction choice lists: data at +0, count at +8 (0x14028efb4 and 0x14028efd5 read [list+8] and [list+0]).
struct Choice_List_UF {void** Data;std::int32_t Count;std::uint32_t Capacity;std::uint8_t Pad10[8];};
static_assert(sizeof(Choice_List_UF)==0x18 && offsetof(Choice_List_UF,Count)==8);
static_assert(sizeof(Playback_List_UF)==0x18);
struct Playback_Faction_UF {std::uint8_t Pad[0x4a8];void* Land;std::uint8_t Pad4b0[0x48];void* Space;std::uint8_t Pad500[0x25e8];void* Special;std::uint8_t Pad2af0[0x68];Choice_List_UF Choices[8];};
static_assert(offsetof(Playback_Faction_UF,Land)==0x4a8);
static_assert(offsetof(Playback_Faction_UF,Space)==0x4f8);
static_assert(offsetof(Playback_Faction_UF,Special)==0x2ae8);
static_assert(offsetof(Playback_Faction_UF,Choices)==0x2b58);
struct Playback_Player_UF {std::uint8_t Pad[0x68];Playback_Faction_UF* Faction;};
static_assert(offsetof(Playback_Player_UF,Faction)==0x68);
struct Playback_Mode_UF {void* Vtable;std::uint32_t Environment;std::uint8_t PadC[0xc];void* Scene;};
static_assert(offsetof(Playback_Mode_UF,Environment)==8);
static_assert(offsetof(Playback_Mode_UF,Scene)==0x18);
struct Playback_Owner_UF {std::uint8_t Pad[0x1c];std::int32_t Kind;std::uint8_t Pad20[0x18];Playback_Mode_UF* Mode;std::uint8_t Pad40[0x1a4];std::uint8_t Suppress;};
static_assert(offsetof(Playback_Owner_UF,Kind)==0x1c);
static_assert(offsetof(Playback_Owner_UF,Mode)==0x38);
static_assert(offsetof(Playback_Owner_UF,Suppress)==0x1e4);
struct Sound_Reference_UF {std::uint8_t Pad[0x10];std::int32_t Count;};
static_assert(offsetof(Sound_Reference_UF,Count)==0x10);
struct Sound_Node_UF {Sound_Node_UF* Next;Sound_Node_UF* Previous;std::uintptr_t Key;Sound_Reference_UF* Value;};
static_assert(offsetof(Sound_Node_UF,Next)==0);
static_assert(offsetof(Sound_Node_UF,Previous)==8);
static_assert(offsetof(Sound_Node_UF,Key)==0x10);
static_assert(offsetof(Sound_Node_UF,Value)==0x18);
struct Sound_Bucket_UF {Sound_Node_UF* First;Sound_Node_UF* Last;};
struct Sound_Slot_UF {void* Sample;std::uint8_t Pad8[0x40];std::uintptr_t Key;};
static_assert(offsetof(Sound_Slot_UF,Sample)==0);
static_assert(offsetof(Sound_Slot_UF,Key)==0x48);
struct Sound_Owner_UF {std::uint64_t State;std::uint8_t Active;std::uint8_t Pad9[3];std::uint32_t X,Y;std::int32_t Count;std::int32_t ArchiveA,ArchiveB;Sound_Slot_UF Slots[32];std::uint8_t PadA20[0x50];Sound_Node_UF* Head;std::uint8_t PadA78[8];Sound_Bucket_UF* Buckets;std::uint8_t PadA88[0x10];std::uint64_t Mask;};
static_assert(offsetof(Sound_Owner_UF,State)==0);
static_assert(offsetof(Sound_Owner_UF,Active)==8);
static_assert(offsetof(Sound_Owner_UF,X)==0xc);
static_assert(offsetof(Sound_Owner_UF,Y)==0x10);
static_assert(offsetof(Sound_Owner_UF,Count)==0x14);
static_assert(offsetof(Sound_Owner_UF,ArchiveA)==0x18);
static_assert(offsetof(Sound_Owner_UF,ArchiveB)==0x1c);
static_assert(offsetof(Sound_Owner_UF,Slots)==0x20);
static_assert(offsetof(Sound_Owner_UF,Head)==0xa70);
static_assert(offsetof(Sound_Owner_UF,Buckets)==0xa80);
static_assert(offsetof(Sound_Owner_UF,Mask)==0xa98);
}
namespace leaf {
std::uint32_t Count_Script_Types_UF(void* self,void* script,double* result) {
 auto* e=static_cast<Script_Evaluator_UF*>(self); if(!e->Object) return 0;
 // Signature from call sites 0x14065ec0a/0x14065eefa: rcx object, edx behavior id.
 using Behavior=void*(*)(void*,std::uint32_t);
 void* behavior=(*static_cast<Behavior**>(e->Object))[2](e->Object,3);
 auto* strings=&engine::ai::Script_Type_Names_Scratch();
 auto* begin=strings->First; auto* end=strings->Last;
 if(begin!=end) {for(auto* p=begin;p!=end;++p) game_stl::Tidy(p); strings->Last=begin;}
 if(!Gather_Script_Strings_TX(script,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c68>(),strings)) return 0;
 auto* types=&engine::ai::Script_Type_Values_Scratch(); if(types->size()) types->Last=types->First;
 for(std::uint32_t i=0;i<strings->size();++i) {
  void* type=Find_Name_Record_String_BX(foundation::Type_Directory_Field<void,0x0>(),reinterpret_cast<const std::string*>(strings->First+i));
  if(type) { if(types->Last==types->End) reimpl::original<void*(*)(void*,void*,const void*)>(0x14001ded0)(types,types->Last,&type);else {*types->Last=type;++types->Last;} }
 }
 auto count=[&](Dynamic_Objects_UF* list) {
  for(std::int32_t i=0;i<list->Count;++i) {
   auto* first=types->First; const auto n=types->size();
   for(std::uint32_t j=0;j<n;++j) if(list->Data[i]->Type==first[j]) {*result+=1.0;break;}
  }
 };
 count(static_cast<Dynamic_Objects_UF*>(Get_Behavior_Record_RY(behavior,e->Object)));
 count(static_cast<Dynamic_Objects_UF*>(Get_Embedded_Record_RX(behavior,e->Object)));
 double include=0; Lookup_Lua_Number_Bits_NL(script,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43df8>(),reinterpret_cast<std::uint64_t*>(&include));
 if(include!=1.0) {
  behavior=(*static_cast<Behavior**>(e->Object))[2](e->Object,6); if(!behavior) return 0;
  for(std::uint32_t i=0;i<types->size();++i) *result+=static_cast<double>(reimpl::original<std::int32_t(*)(void*,void*,void*)>(0x140401ac0)(behavior,e->Object,types->First[i]));
 }
 return 1;
}
REIMPL_REPLACE(0x14065ebd0,leaf::Count_Script_Types_UF);

void Play_Tactical_Environment_UF(void* self,std::uint8_t force) {
 auto* s=static_cast<Playback_Owner_UF*>(self);
 // Signature from call site 0x14028ee20: rcx mode and untouched incoming dl force.
 // At 0x14028ee8b edx is 0x1940 after the bit-test path; otherwise it is volatile and passed as 0.
 // Calls 0x14028ee3a and 0x14028ef6d/88 define only rcx after preceding calls.
 using First_Flag=std::uint8_t(*)(void*,std::uint8_t); using Flag=std::uint8_t(*)(void*); using Name=const char*(*)(void*,std::uint32_t); using Kind=std::int32_t(*)(void*);
 if(!s->Mode || !(*reinterpret_cast<First_Flag**>(s->Mode))[30](s->Mode,force)) return;
 if(s->Mode && (*reinterpret_cast<Flag**>(s->Mode))[31](s->Mode)==1) return;
 if(!s->Mode) return;
 std::uint32_t name_argument=0;
 if(!force) {auto state=*audio::Music_Field<std::uint32_t,0xc>(); if((state<=12 && ((0x1940u>>state)&1u)) || s->Suppress==1) return;if(state<=12)name_argument=0x1940;}
 auto environment=s->Mode->Environment; const char* name=(*reinterpret_cast<Name**>(s->Mode))[29](s->Mode,name_argument);
 Debug_Printf("Tactical Mode %s: map environment type = %d\012",name,environment);
 if(environment>=8) return; if(s->Kind==2) environment=7;
 if(!Current_Pointer(::players::Primary_Field<void>())) return;
 auto* faction=static_cast<Playback_Player_UF*>(Current_Pointer(::players::Primary_Field<void>()))->Faction;
 if(!faction || !s->Mode->Scene) return;
 const auto count=static_cast<std::int32_t>((*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>())>>3);
 void* target=nullptr;
 for(std::int32_t i=0;i<count;++i) {
  auto* player=::players::Native_Index_Lookup<Playback_Player_UF*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),i);
  if(!player || !player->Faction || !player->Faction->Special) continue;
  auto* objects=static_cast<Dynamic_Objects_UF*>(Collect_Objects_Of_Type_BQ((*engine::modes::Manager_Field<Registry_UF*,0x38>())->Registry,player->Faction->Special,nullptr));
  if(!objects || objects->Count<=0) continue;
  if((*reinterpret_cast<Kind**>(s->Mode))[28](s->Mode)==2) target=faction->Land;
  else if((*reinterpret_cast<Kind**>(s->Mode))[28](s->Mode)==1) target=faction->Space;
  if(target) break;
 }
 if(!target) { auto& choices=faction->Choices[environment];if(choices.Count>0) target=choices.Data[foundation::random_integer(foundation::Free_Random_State_Field<std::uint32_t>(),0,choices.Count-1)]; }
 if(target) Queue_Playback_TX(audio::Music_Field<void,0x0>(),target,6,0,0);
}
REIMPL_REPLACE(0x14028ee00,leaf::Play_Tactical_Environment_UF);


}

namespace {
struct Radar_Model_UF {std::uint8_t Pad[0x28];game_stl::String Name;void* Resource;std::uint32_t Scale,Duration;std::uint8_t Single,Persistent;};
static_assert(offsetof(Radar_Model_UF,Name)==0x28);
static_assert(offsetof(Radar_Model_UF,Resource)==0x48);
static_assert(offsetof(Radar_Model_UF,Scale)==0x50);
static_assert(offsetof(Radar_Model_UF,Duration)==0x54);
static_assert(offsetof(Radar_Model_UF,Single)==0x58);
static_assert(offsetof(Radar_Model_UF,Persistent)==0x59);
struct Radar_UF {std::uint8_t Pad[0xc];std::uint32_t Colors[19];std::uint32_t* Palette;std::uint32_t* All_Palettes;std::uint8_t Pad68[0x418];game_stl::String Model_Name;std::uint8_t Pad4a0[8];std::uint32_t Scale,Duration;std::uint8_t Single,Persistent;std::uint8_t Pad4b2[6];Radar_Model_UF* Model;std::uint8_t Pad4c0[0x18];float Color[4];};
static_assert(offsetof(Radar_UF,Colors)==0xc);
static_assert(offsetof(Radar_UF,Palette)==0x58);
static_assert(offsetof(Radar_UF,All_Palettes)==0x60);
static_assert(offsetof(Radar_UF,Model_Name)==0x480);
static_assert(offsetof(Radar_UF,Scale)==0x4a8);
static_assert(offsetof(Radar_UF,Duration)==0x4ac);
static_assert(offsetof(Radar_UF,Single)==0x4b0);
static_assert(offsetof(Radar_UF,Persistent)==0x4b1);
static_assert(offsetof(Radar_UF,Model)==0x4b8);
static_assert(offsetof(Radar_UF,Color)==0x4d8);
struct Graph_Object_UF {std::uint8_t Pad[0x90];std::uint8_t Cells[0xc0];std::uint32_t Id;};
static_assert(offsetof(Graph_Object_UF,Cells)==0x90);
static_assert(offsetof(Graph_Object_UF,Id)==0x150);
struct Graph_Edge_UF {std::uint32_t Index;std::uint8_t Pad4[0xc];};
static_assert(sizeof(Graph_Edge_UF)==0x10);
static_assert(offsetof(Graph_Edge_UF,Index)==0);
struct Graph_Node_UF {Graph_Object_UF* Object;Graph_Edge_UF* First;Graph_Edge_UF* Last;};
static_assert(sizeof(Graph_Node_UF)==0x18);
static_assert(offsetof(Graph_Node_UF,Object)==0);
static_assert(offsetof(Graph_Node_UF,First)==8);
static_assert(offsetof(Graph_Node_UF,Last)==0x10);
struct Frontier_UF {Graph_Object_UF* Object;std::uint64_t Opaque;std::uint32_t Index;std::uint32_t Pad;};
static_assert(sizeof(Frontier_UF)==0x18);
static_assert(offsetof(Frontier_UF,Object)==0);
static_assert(offsetof(Frontier_UF,Index)==0x10);
struct Graph_Search_UF {std::uint8_t Pad[0x40];game_stl::Vector<Graph_Node_UF*> Nodes;std::uint8_t Pad58[0x40];game_stl::Vector<Frontier_UF> Pool;std::uint32_t Used;std::uint8_t PadB4[0x1c];std::uint32_t* Visited;std::uint8_t PadD8[0x18];std::uint32_t* Epochs;std::uint8_t PadF8[0x10];void* Player;std::uint8_t Pad110[0x40];float Threat_Limit;std::uint8_t Pad154[0xc];std::uint32_t Epoch;};
static_assert(offsetof(Graph_Search_UF,Nodes)==0x40);
static_assert(offsetof(Graph_Search_UF,Pool)==0x98);
static_assert(offsetof(Graph_Search_UF,Used)==0xb0);
static_assert(offsetof(Graph_Search_UF,Visited)==0xd0);
static_assert(offsetof(Graph_Search_UF,Epochs)==0xf0);
static_assert(offsetof(Graph_Search_UF,Player)==0x108);
static_assert(offsetof(Graph_Search_UF,Threat_Limit)==0x150);
static_assert(offsetof(Graph_Search_UF,Epoch)==0x160);
struct Output_Bits_UF {void* Vtable;std::uint8_t* Bytes;};
static_assert(offsetof(Output_Bits_UF,Bytes)==8);
void Push_Frontier_UF(game_stl::Vector<Frontier_UF*>* list,Frontier_UF* item) {
 if(list->Last==list->End) reimpl::original<void*(*)(void*,void*,const void*)>(0x140045580)(list,list->Last,&item);
 else {*list->Last=item;++list->Last;}
}
}
namespace leaf {
void Parse_Radar_Entry_UF(void* self,const void* key,const void* value,std::uintptr_t context,std::int32_t color,std::int32_t palette) {
 auto* s=static_cast<Radar_UF*>(self); auto* name=static_cast<const game_stl::String*>(key);auto* text=static_cast<const game_stl::String*>(value);
 auto equal=[&](const char* literal,std::size_t length) {return name->Size==length && std::memcmp(name->c_str(),literal,length)==0;};
 const bool model=equal("EVENT_MODEL_NAME",16);
 const bool special=model||equal("EVENT_DURATION",14)||equal("EVENT_SINGLE_INSTANCE",21)||equal("EVENT_MODEL_SCALE",17)||equal("EVENT_PERSISTENT",16);
 const bool handled=statics::Script_Dispatch_Thunk<0x140a39c50,0x68,19>(foundation::Property_Indexes(),reinterpret_cast<std::uint64_t>(key),reinterpret_cast<std::uint64_t>(value),reinterpret_cast<std::uint64_t>(self),context,false)!=0;
 if(special && handled) {
  if(!s->Model) return;
  if(equal("EVENT_MODEL_NAME",16)) {
   Assign_String_UA(&s->Model->Name,&s->Model_Name); auto* m=s->Model;
   if(m->Resource) {
    // Signature from call site 0x140356d61: rcx resource; remaining registers are volatile after string assignment.
    using Release=void(*)(void*); (*static_cast<Release**>(m->Resource))[1](m->Resource);m->Resource=nullptr;
   }
  } else {s->Model->Duration=s->Duration;s->Model->Single=s->Single;s->Model->Scale=s->Scale;s->Model->Persistent=s->Persistent;}
  return;
 }
 auto warn=[&] { Debug_Printf("Warning: RadarMapClass::Parse_Database_Entry() - Unprocessed entry '%s' with value '%s'.\012",name->c_str(),text->c_str()); };
 if(!handled) warn();
 std::uint8_t r,g,b,a;
 using Color=void(*)(const float*,std::uint8_t*,std::uint8_t*,std::uint8_t*,std::uint8_t*);
 if(color!=-1) {
  engine::graphics::Float_Color_To_Bytes(s->Color,&r,&g,&b,&a);
  s->Colors[color]=static_cast<std::uint32_t>(b)|(static_cast<std::uint32_t>(g)<<8)|(static_cast<std::uint32_t>(r)<<16)|(static_cast<std::uint32_t>(a)<<24);
 } else if(palette) {
  if(!s->Palette) warn();
  else {
   engine::graphics::Float_Color_To_Bytes(s->Color,&r,&g,&b,&a);
   const auto packed=static_cast<std::uint32_t>(r)|(static_cast<std::uint32_t>(g)<<8)|(static_cast<std::uint32_t>(b)<<16)|(static_cast<std::uint32_t>(a)<<24);
   s->Palette[palette]=packed;
   if(s->Palette==s->All_Palettes+64) for(std::int32_t i=0;i<8;++i) s->All_Palettes[i*8+palette]=packed;
  }
 }
}
REIMPL_REPLACE(0x140356bb0,leaf::Parse_Radar_Entry_UF);

std::uint32_t Flood_Graph_UF(void* self,const void* initial,std::uint32_t index,void* output,void* bits) {
 auto* s=static_cast<Graph_Search_UF*>(self);auto* result=static_cast<game_stl::Vector<Graph_Object_UF*>*>(output);auto* flags=static_cast<Output_Bits_UF*>(bits);
 game_stl::Vector<Frontier_UF*> fronts[2]{};
 auto mark=[&](std::uint32_t i) {s->Visited[i>>5]|=1u<<(i&31);s->Epochs[i]=s->Epoch;};
 auto allocate=[&]() -> Frontier_UF* { if(s->Used<s->Pool.size()) return s->Pool.First+s->Used++; return nullptr; };
 auto node=[&](std::uint32_t i)->Graph_Node_UF* {return i<s->Nodes.size()?s->Nodes.First[i]:nullptr;};
 mark(index);s->Used=0;Frontier_UF* current=allocate();current->Object=*static_cast<Graph_Object_UF* const*>(initial);current->Index=index;
 Push_Frontier_UF(&fronts[0],current); Resize_Qwords_Zero_TY(result,0); Fill_Bit_Array_KK(bits,0);
 std::uint32_t count=0;std::uint32_t active=0;
 while(fronts[active].size()) {
  for(std::uint32_t i=0;i<fronts[active].size();++i) {
   auto* entry=fronts[active].First[i];auto* n=node(entry->Index);
   if(result->Last==result->End) reimpl::original<void*(*)(void*,void*,const void*)>(0x140045580)(result,result->Last,n);
   else {*result->Last=n->Object;++result->Last;}
   const auto object_id=n->Object->Id;flags->Bytes[static_cast<std::int64_t>(static_cast<std::int32_t>(object_id))>>3]|=static_cast<std::uint8_t>(1u<<(object_id&7));
   const auto edge_count=static_cast<std::uint32_t>(n->Last-n->First);
   if(edge_count) for(std::uint64_t j=0;j<edge_count;++j) {
    const auto adjacent=j<static_cast<std::uint64_t>(n->Last-n->First)?n->First[j].Index:0xffffffffu;
    if(s->Epochs[adjacent]==s->Epoch && ((s->Visited[adjacent>>5]>>(adjacent&31))&1u)) continue;
    mark(adjacent);auto* next=node(adjacent);bool accept=true;
    if(auto* threat=*engine::modes::Tactical_Perception_Grid_Field<void*>()) {const float sum=Sum_Threat_Cells_PF(threat,next->Object->Cells,s->Player);accept=sum==0.0f || !(sum>s->Threat_Limit);}
    if(accept) {current=allocate();current->Object=next->Object;current->Index=adjacent;Push_Frontier_UF(&fronts[active^1u],current);}
   }
   ++count;
  }
  if(fronts[active].size()) fronts[active].Last=fronts[active].First;
  active^=1;
 }
 for(std::int32_t i=1;i>=0;--i) if(fronts[i].First) game_stl::Free_Storage(&fronts[i]);
 return count;
}
REIMPL_REPLACE(0x1405a7390,leaf::Flood_Graph_UF);
}

namespace {
struct Internet_Record_UF { std::uint8_t Bytes[0x1d8]; };
struct Internet_Source_UF {std::uint8_t Pad[0x2b8];Internet_Record_UF* First;Internet_Record_UF* Last;};
static_assert(offsetof(Internet_Source_UF,First)==0x2b8);
static_assert(offsetof(Internet_Source_UF,Last)==0x2c0);
struct Internet_Vector_UF {void* Vtable;Internet_Record_UF* Data;std::int32_t Count;std::uint32_t Capacity;};
static_assert(offsetof(Internet_Vector_UF,Data)==8);
static_assert(offsetof(Internet_Vector_UF,Count)==0x10);
static_assert(offsetof(Internet_Vector_UF,Capacity)==0x14);
}
namespace leaf {
void* Copy_Internet_Players_UF(const void* self) {
 Guard_UF(0x140a61bc0,0x1407e7ac0);
 auto* s=static_cast<const Internet_Source_UF*>(self);auto* v=reimpl::at<Internet_Vector_UF>(0x140a10f10);
 auto release=[&] {if(v->Capacity&0x80000000u) HeapFree(GetProcessHeap(),0,v->Data);else Delete_Internet_Player_PC(v->Data,3);v->Capacity&=0x80000000u;v->Data=nullptr;};
 if(v->Data) {release();v->Count=0;}
 for(auto* input=s->First;input!=s->Last;++input) {
  std::int32_t count=v->Count;const auto capacity=static_cast<std::int32_t>(v->Capacity<<1)>>1;
  if(count>=capacity) {
   const auto growth=capacity/10<10?10:capacity/10;
   const auto next=static_cast<std::int32_t>(static_cast<std::uint32_t>(capacity)+static_cast<std::uint32_t>(growth));
   if(!next) {if(v->Data) {release();count=0;}}
   else {
    const bool had_data=v->Data!=nullptr;Internet_Record_UF* data;
    const auto n=static_cast<std::uint64_t>(static_cast<std::int64_t>(next));
    if(v->Capacity&0x80000000u) {
     if(had_data) data=static_cast<Internet_Record_UF*>(HeapReAlloc(GetProcessHeap(),0,v->Data,n*0x1d8));
     else data=static_cast<Internet_Record_UF*>(HeapAlloc(GetProcessHeap(),0,n*0x1d8));
    } else {
     const auto bytes=n>(UINT64_MAX-8)/0x1d8?UINT64_MAX:n*0x1d8+8;
     auto* storage=reimpl::original<std::uint64_t*(*)(std::uint64_t)>(0x140769c9c)(bytes);data=nullptr;
     if(storage) { *storage=n;data=reinterpret_cast<Internet_Record_UF*>(storage+1);for(std::uint64_t i=0;i<n;++i) Construct_Internet_Player_UB(data+i); }
     if(had_data) {
      const auto old_capacity=static_cast<std::int32_t>(v->Capacity<<1)>>1;
      const auto copies=next<old_capacity?next:old_capacity;
      for(std::int32_t i=0;i<copies;++i) Assign_Configuration_TR(data+i,v->Data+i);
      if(v->Data) Delete_Internet_Player_PC(v->Data,3);
     }
    }
    v->Data=data;v->Capacity=(v->Capacity&0x80000000u)|(static_cast<std::uint32_t>(next)&0x7fffffffu);
    count=had_data?(v->Count<next?v->Count:next):0;
   }
  }
  v->Count=static_cast<std::int32_t>(static_cast<std::uint32_t>(count)+1);Assign_Configuration_TR(v->Data+count,input);
 }
 return v;
}
REIMPL_REPLACE(0x14006f420,leaf::Copy_Internet_Players_UF);
}

namespace {
struct Spatial_Data_UF {std::uint32_t Mask;float Center[2];std::uint8_t PadC[0xc];float Half[2];float Axis[2];std::uint8_t Pad28[0x30];std::uint32_t Id;};
static_assert(offsetof(Spatial_Data_UF,Mask)==0);
static_assert(offsetof(Spatial_Data_UF,Center)==4);
static_assert(offsetof(Spatial_Data_UF,Half)==0x18);
static_assert(offsetof(Spatial_Data_UF,Axis)==0x20);
static_assert(offsetof(Spatial_Data_UF,Id)==0x58);
struct Spatial_Node_UF {float X,Y,Width,Height;Spatial_Node_UF* Left;Spatial_Node_UF* Right;Spatial_Data_UF* Data;};
static_assert(offsetof(Spatial_Node_UF,X)==0);
static_assert(offsetof(Spatial_Node_UF,Y)==4);
static_assert(offsetof(Spatial_Node_UF,Width)==8);
static_assert(offsetof(Spatial_Node_UF,Height)==0xc);
static_assert(offsetof(Spatial_Node_UF,Left)==0x10);
static_assert(offsetof(Spatial_Node_UF,Right)==0x18);
static_assert(offsetof(Spatial_Node_UF,Data)==0x20);
struct Spatial_Tree_UF {std::uint8_t Pad[0x18];Spatial_Node_UF* Root;};
static_assert(offsetof(Spatial_Tree_UF,Root)==0x18);
struct Spatial_Query_UF {std::uint8_t Pad[0x28];std::uint32_t Excluded[2];std::uint8_t Pad30[0x10];game_stl::Vector<std::uint32_t>* Output;};
static_assert(offsetof(Spatial_Query_UF,Excluded)==0x28);
static_assert(offsetof(Spatial_Query_UF,Output)==0x40);

}
namespace leaf {
std::uint32_t Query_Spatial_Segment_UF(const void* self,const void* query,const float* first,const float* last) {
 auto* tree=static_cast<const Spatial_Tree_UF*>(self);if(!tree->Root)return 0;
 auto* q=static_cast<const Spatial_Query_UF*>(query);const auto excluded0=q->Excluded[0],excluded1=q->Excluded[1];auto* output=q->Output;
 if(output) Resize_Zero_Dwords_UA(output,0);
 float axis[2]={last[0]-first[0],last[1]-first[1]};
 const float dx=first[0]-last[0],dy=first[1]-last[1];
 const float half_length=foundation::Square_Root(dy*dy+dx*dx)*0.5f;
 const float squared=axis[1]*axis[1]+axis[0]*axis[0];
 if(squared>0.0f) {std::int32_t raw;std::memcpy(&raw,&squared,4);raw=0x5f375a86-(raw>>1);float inverse;std::memcpy(&inverse,&raw,4);const float half=squared*0.5f;inverse=inverse*(1.5f-half*inverse*inverse);inverse=inverse*(1.5f-half*inverse*inverse);axis[0]*=inverse;axis[1]=inverse*axis[1];}
 float center[2]={first[0]*0.5f+last[0]*0.5f,first[1]*0.5f+last[1]*0.5f};float half[2]={half_length,0.0f};float perpendicular[2]={-axis[1],axis[0]};
 alignas(16) std::uint8_t shape[128];Construct_Four_Pairs_BS(shape,center,half,axis,perpendicular);
 // MINSS/MAXSS select the second operand on unordered or equal inputs.
 const float min_x=first[0]<last[0]?first[0]:last[0],min_y=first[1]<last[1]?first[1]:last[1];
 const float width=(first[0]>last[0]?first[0]:last[0])-min_x,height=(first[1]>last[1]?first[1]:last[1])-min_y;
 std::vector<Spatial_Node_UF*> pending{tree->Root};
 std::uint32_t mask=0;
 auto overlaps=[&](const Spatial_Node_UF* node) {return node->Width+node->X>min_x && node->Height+node->Y>min_y && width+min_x>node->X && height+min_y>node->Y;};
 while(!pending.empty()) {
  auto* node=pending.back();pending.pop_back();
  if(auto* data=node->Data) {
   const auto id=data->Id;if(id==excluded0 || id==excluded1)continue;const auto flags=data->Mask;
   float perp[2]={-data->Axis[1],data->Axis[0]};alignas(16) std::uint8_t leaf_shape[0x28];
   Construct_Four_Pairs_BS(leaf_shape,data->Center,data->Half,data->Axis,perp);
   if(reimpl::original<bool(*)(const void*,const void*)>(0x14020d690)(leaf_shape,shape)) {mask|=flags;if(output) {if(output->Last==output->End)Insert_Dword_Reallocate_TA(output,output->Last,&id);else {*output->Last=id;++output->Last;}}}
  } else {
   if(overlaps(node->Right))pending.push_back(node->Right);
   if(overlaps(node->Left))pending.push_back(node->Left);
  }
 }
 return mask;
}
REIMPL_REPLACE(0x1406b1d00,leaf::Query_Spatial_Segment_UF);
}

namespace {
struct Label_Points_UF {std::uint8_t Pad[0xbc];float Width,Height;std::uint8_t PadC4[0xc];float (*Points)[2];std::int32_t Count;};
static_assert(offsetof(Label_Points_UF,Width)==0xbc);
static_assert(offsetof(Label_Points_UF,Height)==0xc0);
static_assert(offsetof(Label_Points_UF,Points)==0xd0);
static_assert(offsetof(Label_Points_UF,Count)==0xd8);
struct Label_Control_UF {std::uint8_t Pad[0x20];void* Source;std::uint8_t Pad28[0x24];std::uint8_t Image,Flag;};
static_assert(offsetof(Label_Control_UF,Source)==0x20);
static_assert(offsetof(Label_Control_UF,Image)==0x4c);
static_assert(offsetof(Label_Control_UF,Flag)==0x4d);
}
namespace leaf {
void Label_Object_Points_UF(const void* self,std::int32_t id,const char* name) {
 Clear_Global_Draw_Text_OU();if(id==-1)id=engine::ui::Current_UI_Dialog();if(!self)return;
 auto* points=static_cast<const Label_Points_UF*>(self);auto* manager=engine::ui::Primary_GUI_Field<void,0>();
 game_stl::String key{};game_stl::Tidy(&key);Assign_String_TA(&key,name,std::strlen(name));float position[2];Find_Placed_Offset_JK(manager,position,id,&key);game_stl::Tidy(&key);
 game_stl::Tidy(&key);Assign_String_TA(&key,name,std::strlen(name));float extent[2];engine::ui::Query_Named_Control_Extent(manager,extent,id,&key);game_stl::Tidy(&key);
 position[0]+=extent[0]*(0.1f*0.5f);position[1]+=extent[1]*(0.1f*0.5f);extent[0]*=(1.0f-0.1f);extent[1]*=(1.0f-0.1f);
 std::uint32_t screen_width,screen_height;Get_Render_Dimensions_LL(&screen_width,&screen_height,nullptr);
 const float right=position[0]+extent[0],bottom=position[1]+extent[1];float white[4];
 engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(white,255,255,255,255);
 game_stl::Tidy(&key);Assign_String_TA(&key,name,std::strlen(name));auto* control=static_cast<Label_Control_UF*>(Find_Override_Record_KW(manager,static_cast<std::uint32_t>(id),&key,0));game_stl::Tidy(&key);
 const float width=points->Width,height=points->Height;
 auto* labels=reinterpret_cast<Playback_List_UF*>(&engine::ui::Point_Label_Vector());
 if(width!=0.0f && height!=0.0f) for(std::int32_t i=0;i<points->Count;++i) {
  wchar_t buffer[144];Format_Wide_Counted_IY(buffer,0x40,L"%d",static_cast<std::uint32_t>(i)+1);
  float x=points->Points[i][0],y=points->Points[i][1];if(static_cast<const engine::maps::Record*>(self)->Type == 2) {x+=width*(1.0f/2.0f);y+=height*(1.0f/2.0f);}
  x/=width;y/=height;
  // COMISS followed by MINSS preserves an unordered input in the second operand.
  x=0.0f>x?0.0f:(1.0f<x?1.0f:x);y=0.0f>y?0.0f:(1.0f<y?1.0f:y);
  const float px=x*(right-position[0])+position[0],py=(1.0f-y)*(bottom-position[1])+position[1];
  game_stl::WString text{};game_stl::Tidy(&text);Assign_Wide_Text_TC(&text,buffer,std::wcslen(buffer));
  const float text_width=leaf_f::Measure_Text_Width_Ratio(reinterpret_cast<const std::wstring*>(&text),control->Source,control->Flag);game_stl::Tidy(&text);
  const float text_height=Field_Over_Probe_Ratio(control->Source,control->Image,control->Flag);
  void* record=game_stl::Game_New(200);bool constructed=false;
  if(record) {game_stl::Tidy(&text);Assign_Wide_Text_TC(&text,buffer,std::wcslen(buffer));constructed=true;float color[4];auto* copied=Copy_Float4(color,white);record=Construct_Positioned_Draw_Text_TZ(record,&text,px-text_width*0.5f,py-text_height*0.5f,copied,control->Source,control->Image,control->Flag);}
  const auto capacity=static_cast<std::int32_t>(labels->Capacity<<1)>>1;
  if(labels->Count>=capacity) Resize_Pointer_Vector_BV(labels,static_cast<std::uint32_t>(capacity+(capacity/10<10?10:capacity/10)),0,1);
  labels->Data[labels->Count]=record;++labels->Count;if(constructed)game_stl::Tidy(&text);
  reimpl::original<void(*)(void*,void*)>(0x14025c190)(engine::ui::Primary_UI_Scene<void*>(),labels->Data[i]);
 }

}
REIMPL_REPLACE(0x1401032f0,leaf::Label_Object_Points_UF);
}

namespace {
struct Tech_Player_UF {std::uint8_t Pad[0x68];void* Faction;std::uint8_t Pad70[0x14];std::int32_t Level;};
static_assert(offsetof(Tech_Player_UF,Faction)==0x68);
static_assert(offsetof(Tech_Player_UF,Level)==0x84);
struct Tech_Type_UF {std::uint8_t Pad[0xc1];std::uint8_t Restricted;std::uint8_t PadC2[0x36];game_stl::String Name;std::uint8_t Pad118[8];game_stl::String Tooltip;std::uint8_t Pad140[0x75c];std::int32_t Level;std::uint8_t Pad8A0[0xf80];game_stl::String Image;};
static_assert(offsetof(Tech_Type_UF,Restricted)==0xc1);
static_assert(offsetof(Tech_Type_UF,Name)==0xf8);
static_assert(offsetof(Tech_Type_UF,Tooltip)==0x120);
static_assert(offsetof(Tech_Type_UF,Level)==0x89c);
static_assert(offsetof(Tech_Type_UF,Image)==0x1820);
struct Tech_Map_Node_UF {std::uint8_t Pad[0x30];void* Type;};
static_assert(offsetof(Tech_Map_Node_UF,Type)==0x30);
}
namespace leaf {
void Setup_Tech_Tree_UF() {
 auto* player=static_cast<Tech_Player_UF*>(Current_Pointer(::players::Primary_Field<void>()));if(!player || !player->Faction)return;void* faction=player->Faction;
 auto* manager=engine::ui::Primary_GUI_Field<void,0>();auto* dialog=&engine::ui::Tech_Tree().Dialog;game_stl::String control{};game_stl::Tidy(&control);
 using Exists=std::uint8_t(*)(void*,std::int32_t,const void*);
 using White=float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t);
 const char* formats[]={"IDC_RIGHT_ARROW%d","IDC_DRIGHT_ARROW%d","IDC_RRIGHT_ARROW%d","IDC_DOWN_ARROW%d"};
 const char* images[]={"i_tree_arrow_right.tga","i_tree_arrow_2right.tga","i_tree_arrow_3right.tga","i_tree_arrow_down.tga"};
 const std::uint64_t lengths[]={0x16,0x17,0x17,0x15};
 for(std::int32_t row=0;row<100;++row) for(std::uint32_t arrow=0;arrow<4;++arrow) {
  Format_String_UA(&control,formats[arrow],row);
  if(engine::ui::Named_Control_Active_Byte(manager,*dialog,&control)) {
   game_stl::String image{};image.Pointer=static_cast<char*>(game_stl::Game_New(32));image.Size=lengths[arrow];image.Capacity=31;std::memcpy(image.Pointer,images[arrow],lengths[arrow]);image.Pointer[lengths[arrow]]=0;
   float color[4];auto* white=engine::graphics::Color_Constructor<White>(color,255,255,255,255);
   Set_Gadget_Image_By_Name_BS(manager,*dialog,reinterpret_cast<const std::string*>(&control),reinterpret_cast<const std::string*>(&image),white,2,1);
   game_stl::Tidy(&image);
   engine::ui::Clear_Named_Custom_Image_Border_Color(manager,*dialog,&control);
  }
 }
 const auto count=foundation::Type_Directory_Count(foundation::Type_Directory_Field<void,0x0>());const auto level=player->Level;
 for(std::int32_t i=0;i<count;++i) {
  auto* type=foundation::Type_Directory_Element_As<Tech_Type_UF>(foundation::Type_Directory_Field<void,0x0>(),i);
  if(!type || !List_Contains_Pointer(type,faction))continue;
  game_stl::String normalized{};Copy_String_Construct(&normalized,&type->Name);
  for(;;) {const auto* found=static_cast<const char*>(std::memchr(normalized.c_str(),'-',normalized.Size));const auto position=found?static_cast<std::uint32_t>(found-normalized.c_str()):0xffffffffu;if(position>=normalized.Size)break;Replace_String_Range_SW(&normalized,position,1,"_",1);}
  Format_String_UA(&control,"IDC_TECHTREE_%s",normalized.c_str());
  if(engine::ui::Named_Control_Active_Byte(manager,*dialog,&control)) {
   float color[4];engine::graphics::Color_Constructor<White>(color,255,255,255,255);
   if(level<type->Level || (type->Restricted && !statics::Contains_Pointer<0x1b0,0x1b8>(player,type))) leaf_f::Float4_From_Byte_Args(color,90,90,90,255);
   // Insert returns the caller's 16-byte iterator record; its first qword is the node.
   struct Iterator {Tech_Map_Node_UF* Node;std::uint64_t Opaque;};Iterator output;auto* inserted=static_cast<Iterator*>(Insert_String_Pointer_LH(engine::ui::Tech_Tree_Map(),&output,&control));inserted->Node->Type=type;
   game_stl::String image;Copy_String_Construct(&image,&type->Image);
   Set_Gadget_Image_By_Name_BS(manager,*dialog,reinterpret_cast<const std::string*>(&control),reinterpret_cast<const std::string*>(&image),color,0,1);game_stl::Tidy(&image);
   game_stl::String tooltip;Copy_String_Construct(&tooltip,&type->Tooltip);
   engine::ui::Set_Named_Custom_Image_Name(manager,*dialog,&control,&tooltip);game_stl::Tidy(&tooltip);
  }
  game_stl::Tidy(&normalized);
 }
 game_stl::Tidy(&control);
}
REIMPL_REPLACE(0x14011ebc0,leaf::Setup_Tech_Tree_UF);
}

namespace {
// Planet tooltip records and GameObjectClass fields accessed by 0x1403f3830.
struct Tooltip_Entry_UF {std::int32_t Value,Scale;std::uint32_t Text;std::uint32_t Pad;leaf_h::RecordKey Key;};
static_assert(sizeof(Tooltip_Entry_UF)==0x30);
static_assert(offsetof(Tooltip_Entry_UF,Value)==0);
static_assert(offsetof(Tooltip_Entry_UF,Scale)==4);
static_assert(offsetof(Tooltip_Entry_UF,Text)==8);
static_assert(offsetof(Tooltip_Entry_UF,Key)==0x10);
struct Tooltip_Type_UF {std::uint8_t Pad[0xba];std::uint8_t Residual;};
static_assert(offsetof(Tooltip_Type_UF,Residual)==0xba);
struct Tooltip_Object_UF {void* Vtable;std::uint8_t Pad8[0x50];std::int32_t Owner;std::uint8_t Pad5C[0x23c];Tooltip_Type_UF* Type;std::uint8_t Pad2A0[0x100];std::uint8_t Flags;};
static_assert(offsetof(Tooltip_Object_UF,Vtable)==0);
static_assert(offsetof(Tooltip_Object_UF,Owner)==0x58);
static_assert(offsetof(Tooltip_Object_UF,Type)==0x298);
static_assert(offsetof(Tooltip_Object_UF,Flags)==0x3a0);
struct Tooltip_State_UF {std::uint8_t Pad[0x6c];std::int32_t Residual_Owner;std::uint8_t Pad70[0x30];std::uint8_t Tree[0x28];Tooltip_Object_UF** Fleets;std::int32_t Fleet_Count;std::uint8_t PadD4[0xc];Tooltip_Object_UF** Troops;std::int32_t Troop_Count;std::uint8_t PadEC[0x38];std::int32_t Base_Owner;std::uint8_t Pad128[8];std::int32_t Base_Count;std::uint8_t Pad134[8];std::int32_t Starbase_Owner;std::uint8_t Pad140[8];std::int32_t Starbase_Count;std::uint8_t Pad14C[0x17c];std::uint8_t Suppress_Residual;};
static_assert(offsetof(Tooltip_State_UF,Residual_Owner)==0x6c);
static_assert(offsetof(Tooltip_State_UF,Tree)==0xa0);
static_assert(offsetof(Tooltip_State_UF,Fleets)==0xc8);
static_assert(offsetof(Tooltip_State_UF,Fleet_Count)==0xd0);
static_assert(offsetof(Tooltip_State_UF,Troops)==0xe0);
static_assert(offsetof(Tooltip_State_UF,Troop_Count)==0xe8);
static_assert(offsetof(Tooltip_State_UF,Base_Owner)==0x124);
static_assert(offsetof(Tooltip_State_UF,Base_Count)==0x130);
static_assert(offsetof(Tooltip_State_UF,Starbase_Owner)==0x13c);
static_assert(offsetof(Tooltip_State_UF,Starbase_Count)==0x148);
static_assert(offsetof(Tooltip_State_UF,Suppress_Residual)==0x2c8);
struct Tooltip_Owner_UF {std::uint8_t Pad[0x28];void* Subject;};
static_assert(offsetof(Tooltip_Owner_UF,Subject)==0x28);
struct Tooltip_Player_UF {std::uint8_t Pad[0x68];void* Faction;};
static_assert(offsetof(Tooltip_Player_UF,Faction)==0x68);
struct Tooltip_Objects_UF {void* Vtable;Tooltip_Object_UF** Data;std::int32_t Count;std::uint32_t Capacity;};
static_assert(offsetof(Tooltip_Objects_UF,Vtable)==0);
static_assert(offsetof(Tooltip_Objects_UF,Data)==8);
static_assert(offsetof(Tooltip_Objects_UF,Count)==0x10);
static_assert(offsetof(Tooltip_Objects_UF,Capacity)==0x14);
// This follows each repeated insert/update block, including temporary key cleanup.
void Set_Tooltip_Entry_UF(Tooltip_Owner_UF* owner,Tooltip_State_UF* state,std::int32_t category,std::uint64_t kind,std::int32_t value,bool scaled,const char* text,std::uint32_t bytes) {
 leaf_h::RecordKey key;leaf::Key_Init_From_Source(&key,owner->Subject,kind,0);
 auto* entries=static_cast<game_stl::Vector<Tooltip_Entry_UF>*>(leaf::Tree_Vector_Value_TA(state->Tree,&category));
 if(entries->capacity()<16) leaf::Rebuild_Key_Vector_KQ(entries,16);
 const auto scale=scaled?leaf::Scale_Round_Plus_Base_Entry(state->Tree,-1.0f):-1;
 for(auto* entry=entries->First;entry!=entries->Last;++entry) if(!leaf_h::Record_Key_Not_Equal(&entry->Key,&key)) {
  entry->Value=value;entry->Scale=scale;entry->Text=leaf::crc32_bytes_Entry(text,bytes,0);leaf::Clear_Object_Key_Record(&key);return;
 }
 Tooltip_Entry_UF entry;entry.Value=value;entry.Scale=scale;leaf::Copy_Object_Key_Record_Entry(&entry.Key,&key);entry.Text=leaf::crc32_bytes_Entry(text,bytes,0);
 if(entries->Last==entries->End) leaf::Insert_Key_Triple_TE(entries,entries->Last,&entry);
 else {entries->Last->Value=entry.Value;entries->Last->Scale=entry.Scale;entries->Last->Text=entry.Text;leaf::Copy_Object_Key_Record_Entry(&entries->Last->Key,&entry.Key);++entries->Last;}
 leaf::Clear_Object_Key_Record(&entry.Key);leaf::Clear_Object_Key_Record(&key);
}
void Remove_Tooltip_Entry_UF(Tooltip_Owner_UF* owner,Tooltip_State_UF* state,std::int32_t category,std::uint64_t kind) {
 leaf_h::RecordKey key;auto* initialized=leaf::Key_Init_From_Source(&key,owner->Subject,kind,0);leaf::Remove_Matching_Keys_TZ(state->Tree,initialized,&category);leaf::Clear_Object_Key_Record(&key);
}
}
namespace leaf {
void Update_Planet_Tooltip_UF(void* self,void* object,void* state,std::int32_t* output) {
 if(!output)return;auto* s=static_cast<Tooltip_State_UF*>(state);auto* owner=static_cast<Tooltip_Owner_UF*>(self);auto* subject=static_cast<Tooltip_Object_UF*>(object);
 std::int32_t selected=-1;std::int32_t bases=0;if(s->Base_Count>0) {selected=s->Base_Owner;bases=s->Base_Count;}
 Set_Tooltip_Entry_UF(owner,s,1,0,bases,true,"TEXT_TOOLTIP_GROUND_BASE",0x18);
 std::int32_t troops=0;const auto troop_count=static_cast<std::int64_t>(s->Troop_Count);auto** troop=s->Troops;
 for(std::int64_t i=0;i<troop_count;++i)if(troop[i] && !(troop[i]->Flags&2)) {troops=1;if(selected==-1)selected=troop[i]->Owner;break;}
 Set_Tooltip_Entry_UF(owner,s,1,1,troops,false,"TEXT_TOOLTIP_GROUND_TROOPS",0x1a);
 std::int32_t starbase=0;if(s->Starbase_Count>0) {starbase=s->Starbase_Count;if(selected==-1)selected=s->Starbase_Owner;}
 Set_Tooltip_Entry_UF(owner,s,1,2,starbase,false,"TEXT_TOOLTIP_STARBASE",0x15);
 bool recharge_owner=false;
 if(selected==-1) {
  // Signature from call site 0x1403f3d9e: rcx GameObjectClass receiver, edx behavior id 6; rax is a pointer.
  using Behavior=void*(*)(void*,std::uint32_t);auto* behavior=(*static_cast<Behavior**>(object))[2](object,6);
  if(behavior)for(std::int32_t i=0;i<2;++i)if(selected==-1) {Get_First_Recharge_Entry_BU(behavior,object,i,nullptr,nullptr,&selected);if(selected!=-1)recharge_owner=true;}
 }
 bool find_fleet_owner=false;if(selected==-1)find_fleet_owner=static_cast<std::uint8_t>(Flag_B9_Or_Linked_2C8_Entry(subject->Type,object))==0;
 Set_Tooltip_Entry_UF(owner,s,1,8,0,false,"TEXT_TOOLTIP_ORBITAL_CONTROL",0x1c);
 const auto fleet_count=static_cast<std::int64_t>(s->Fleet_Count);std::uint32_t balance=0;
 for(std::int64_t i=0;i<fleet_count;++i) {
  auto* fleet=s->Fleets[i];if(!fleet || fleet==subject || (fleet->Flags&2))continue;
  auto* player=::players::Native_Index_Lookup<Tooltip_Player_UF*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),fleet->Owner);if(!player || !player->Faction)continue;
  if(find_fleet_owner && (selected==-1 || recharge_owner) && static_cast<std::uint8_t>(Get_Object_Gate(fleet))==0) {selected=fleet->Owner;Set_Tooltip_Entry_UF(owner,s,1,8,1,true,"TEXT_TOOLTIP_ORBITAL_CONTROL",0x1c);}
  // RTTI at 0x140800488: DynamicVectorClass<GameObjectClass*>.
  Tooltip_Objects_UF contained{};engine::modes::Install_Vector_Table(&contained,engine::modes::Vector_Kind::Object_Pointers);Append_Contained_Objects_CF(fleet,&contained,1);
  for(std::int32_t j=0;j<contained.Count;++j) {auto* item=contained.Data[j];std::int32_t strength=0;leaf::Read_Political_Control_AC(item->Type,&strength,nullptr);if(item->Owner==selected)balance+=static_cast<std::uint32_t>(strength);else balance-=static_cast<std::uint32_t>(strength);}
  engine::modes::Install_Vector_Table(&contained,engine::modes::Vector_Kind::Object_Pointers);if(contained.Data) {if(contained.Capacity&0x80000000u)HeapFree(GetProcessHeap(),0,contained.Data);else game_stl::Game_Delete(contained.Data,0);}
 }
 const auto signed_balance=static_cast<std::int32_t>(balance);const auto bounded=signed_balance<-1?-1:(signed_balance>1?1:signed_balance);
 if(bounded<0) {Set_Tooltip_Entry_UF(owner,s,2,4,bounded,false,"TEXT_TOOLTIP_ENEMY_FLEETS",0x19);Remove_Tooltip_Entry_UF(owner,s,1,3);}
 else {Set_Tooltip_Entry_UF(owner,s,1,3,bounded,false,"TEXT_TOOLTIP_CAPITAL_SHIPS",0x1a);Remove_Tooltip_Entry_UF(owner,s,2,4);}
 Set_Tooltip_Entry_UF(owner,s,1,7,0,false,"TEXT_TOOLTIP_RESIDUAL_INFLUENCE",0x1f);
 if(selected==-1 && !s->Suppress_Residual && subject->Type->Residual==1) {selected=s->Residual_Owner;if(selected!=-1)Set_Tooltip_Entry_UF(owner,s,1,7,1,true,"TEXT_TOOLTIP_RESIDUAL_INFLUENCE",0x1f);}
 *output=selected;
}
REIMPL_REPLACE(0x1403f3830,leaf::Update_Planet_Tooltip_UF);
}

// Native planet evaluator callback ABI adapters.
namespace engine::ai {
bool Planet_Callback_65ebd0(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Count_Script_Types_UF(self,context,const_cast<double*>(output)))!=0;}
}
