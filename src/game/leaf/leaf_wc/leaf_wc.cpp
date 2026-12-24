#include "game/modes/land_pathfinder.hpp"
#include "game/modes/collision_grid.hpp"
#include "game/production/construction_record.hpp"
#include "game/ai/perception_selectors.hpp"
#include "game/leaf/leaf_l/flag_value_positive.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/foundation/trivial_hash_cleanup.hpp"
#include "game/ai/parameter_bindings.hpp"
#include "game/players/control_source_query.hpp"
#include "game/statics/planetary_type.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/leaf/leaf_jr/leaf_api_jr.hpp"
#include "game/foundation/movement_classes.hpp"
#include "game/ui/component_text.hpp"
#include "game/text/font_manager.hpp"
#include "game/config/game_constants.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/config/production.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/lua/script/diagnostics.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/modes/manager.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/text/font_manager.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/effect_lifecycle.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_my/leaf_api_my.hpp"
#include "game/leaf/leaf_nz/leaf_api_nz.hpp"
#include "game/leaf/leaf_pz/leaf_api_pz.hpp"
#include "game/collision/collision_common.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/leaf/leaf_vw/leaf_api_vw.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/statics/singletons.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
namespace {
// Local views of the fields read by these routines; original names unknown.
struct Type_WC { std::uint8_t Pad[0x1648]; std::uint64_t Categories; };
static_assert(offsetof(Type_WC,Categories)==0x1648);
struct Object_WC {
    void** Vtable; std::uint8_t Pad08[0x10]; std::uint8_t Neighbor_Link[0x20];
    std::uint8_t Signal_Source[0x20]; std::int32_t Owner_Id; std::uint8_t Pad5c[0x5c];
    void* Data; std::uint8_t Padc0[0x40]; void* Effects;
    std::uint8_t Pad108[0x190]; Type_WC* Type; std::uint8_t Pad2a0[0x10]; Object_WC* Parent;
    std::uint8_t Pad2b8[0x7b]; std::int8_t Locomotor_Id; std::uint8_t Pad334[0x14]; std::int8_t Parent_Id;
};
static_assert(offsetof(Object_WC,Neighbor_Link)==0x18);
static_assert(offsetof(Object_WC,Signal_Source)==0x38);
static_assert(offsetof(Object_WC,Owner_Id)==0x58);
static_assert(offsetof(Object_WC,Data)==0xb8);
static_assert(offsetof(Object_WC,Effects)==0x100);
static_assert(offsetof(Object_WC,Type)==0x298);
static_assert(offsetof(Object_WC,Parent)==0x2b0);
static_assert(offsetof(Object_WC,Locomotor_Id)==0x333);
static_assert(offsetof(Object_WC,Parent_Id)==0x348);
struct Ability_Signal_WC { void* Vtable; std::int32_t Ability; };
static_assert(offsetof(Ability_Signal_WC,Ability)==8);
struct Cost_WC { std::uint8_t Pad[0x68]; void* Disabled; void* Object; std::uint8_t Pad78[0x10]; void* Type; };
static_assert(offsetof(Cost_WC,Disabled)==0x68);
static_assert(offsetof(Cost_WC,Object)==0x70);
static_assert(offsetof(Cost_WC,Type)==0x88);
struct Cost_Type_WC { std::uint8_t Pad[0x86c]; std::int32_t Production; std::uint8_t Pad870[0x69c]; std::uint32_t Space; };
static_assert(offsetof(Cost_Type_WC,Production)==0x86c);
static_assert(offsetof(Cost_Type_WC,Space)==0xf0c);
struct Effect_WC { std::uint8_t Pad[0x38]; void* Renderer; };
static_assert(offsetof(Effect_WC,Renderer)==0x38);
struct Selection_WC { std::uint8_t Pad[0x32]; std::uint8_t Active; std::uint8_t Pending; std::uint8_t Pad34[0xb4]; void* Key_Vector; };
static_assert(offsetof(Selection_WC,Active)==0x32);
static_assert(offsetof(Selection_WC,Pending)==0x33);
static_assert(offsetof(Selection_WC,Key_Vector)==0xe8);
struct Neighbor_Node_WC { void* Previous; Neighbor_Node_WC* Next; void* Unknown; std::uint8_t* Object_Link; };
static_assert(offsetof(Neighbor_Node_WC,Next)==8);
static_assert(offsetof(Neighbor_Node_WC,Object_Link)==0x18);
struct Neighbors_WC { std::uint8_t Pad[0x1d0]; Neighbor_Node_WC Sentinel; };
static_assert(offsetof(Neighbors_WC,Sentinel)==0x1d0);
struct Lua_Type_WC { void* Tag; Lua_Type_WC* Next; };
static_assert(offsetof(Lua_Type_WC,Next)==8);
struct Lua_Value_WC { void** Vtable; std::uint32_t Refs; std::uint32_t Pad; union { game_stl::String Text; std::uint8_t Boolean; }; };
static_assert(offsetof(Lua_Value_WC,Text)==0x10);
static_assert(offsetof(Lua_Value_WC,Boolean)==0x10);
struct Lua_Args_WC { std::uint8_t Pad[0x10]; Lua_Value_WC** First; Lua_Value_WC** Last; };
static_assert(offsetof(Lua_Args_WC,First)==0x10);
static_assert(offsetof(Lua_Args_WC,Last)==0x18);
struct GUI_Entry_WC { void* Name; void* Component; };
static_assert(offsetof(GUI_Entry_WC,Component)==8);
struct GUI_Flash_WC { std::uint8_t Pad[0xac]; std::uint32_t Time; std::uint8_t Padb0[4]; std::uint32_t Counter; std::uint8_t Padb8[8]; std::uint8_t Flags; };
static_assert(offsetof(GUI_Flash_WC,Time)==0xac);
static_assert(offsetof(GUI_Flash_WC,Counter)==0xb4);
static_assert(offsetof(GUI_Flash_WC,Flags)==0xc0);
struct Wrapper_WC { std::uint8_t Pad[0x60]; Object_WC* Object; };
static_assert(offsetof(Wrapper_WC,Object)==0x60);
struct Type_Name_WC { std::uint8_t Pad[0xf8]; game_stl::String Name; };
static_assert(offsetof(Type_Name_WC,Name)==0xf8);
// LuaVar slots 0/1/4: signatures from call sites 0x1406a736e,
// 0x1406a734a and 0x1406a730d: only rcx is defined; slot 4 returns rax.
void Retain_WC(Lua_Value_WC* v) { reinterpret_cast<void(*)(void*)>(v->Vtable[0])(v); }
void Release_WC(Lua_Value_WC* v) { reinterpret_cast<void(*)(void*)>(v->Vtable[1])(v); }
bool Has_Type_WC(Lua_Value_WC* v,std::uintptr_t tag) {
    if (!v) return false;
    auto* t=reinterpret_cast<Lua_Type_WC*(*)(void*)>(v->Vtable[4])(v);
    for (;t;t=t->Next) if(engine::lua::Type_Matches(t,tag)) return true;
    return false;
}
GUI_Entry_WC* Find_GUI_WC(Lua_Value_WC* v) {
    return static_cast<GUI_Entry_WC*>(reimpl::original<void*(*)(const char*)>(0x140347b70)(v->Text.c_str()));
}
}
namespace leaf {
void Clear_Shadow_Registry_WC(void* self) { Clear_Shadow_Registry_VW(self); }
REIMPL_REPLACE(0x140428570,leaf::Clear_Shadow_Registry_WC);
void Notify_Active_Abilities_WC(void* self) {
    auto* object=static_cast<Object_WC*>(self);
    auto* parent=object->Parent;
    Ability_Signal_WC signal; engine::production::Install_Ability_Signal_Table(&signal); signal.Ability=0;
    if(!parent || parent->Parent_Id==-1) parent=object;
    for(std::uint32_t index=0;index<2;++index) {
        signal.Ability=static_cast<std::int32_t>(collision::Type_Behavior_Index(object->Type,static_cast<std::int32_t>(index)));
        if(signal.Ability && Can_Perform_Object_Action_VN(object,signal.Ability,1,1))
            Dispatch_Optional_Signal_UB(statics::Signal_Generator(),parent ? parent->Signal_Source : nullptr,0x2c,reinterpret_cast<std::uintptr_t>(&signal));
    }
}
REIMPL_REPLACE(0x14039fb40,leaf::Notify_Active_Abilities_WC);
float Get_Production_Cost_WC(void* self) {
    auto* s=static_cast<Cost_WC*>(self);
    if(s->Disabled) return 0.0f;
    auto cost=[&] { return static_cast<float>(static_cast<std::int32_t>(Get_Type_Cost_VS(s->Type,nullptr))); };
    if(!s->Object) return cost();
    // signature from call site 0x14064917a: rcx receiver, edx=6, full rax used.
    auto* p=(*reinterpret_cast<void*(***)(void*,std::uint32_t)>(s->Object))[2](s->Object,6);
    if(!p) return cost();
    auto* t=static_cast<Cost_Type_WC*>(s->Type);
    std::uint32_t kind=1;
    if(t->Production>0 && (t->Space>0 || leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(t),0x5f,-1))) kind=0;
    return reimpl::original<float(*)(void*,void*,std::uint32_t)>(0x140401b30)(p,s->Object,kind);
}
REIMPL_REPLACE(0x140649130,leaf::Get_Production_Cost_WC);
void Click_GUI_Item_43_WC() {
    void* item=engine::ui::Named_Binding(0x43);
    if(!item) return;
    // signature from call sites 0x1402dcd80/92: rcx and dl/edx; r8 is vtable scratch.
    (*reinterpret_cast<void(***)(void*,std::uint8_t)>(item))[0x208/8](item,1);
    (*reinterpret_cast<void(***)(void*,std::uint32_t)>(item))[0x1d0/8](item,1);
    Post_GUI_Item_Clicked_UQ(static_cast<std::uint8_t*>(*engine::modes::Manager_Field<void*,0x38>())+0xa0,Text_CStr_Or_Null_Entry(item));
    // Sole caller 0x140063f00 ignores rax; 0x14032e9b0 is void (rule 7).
}
REIMPL_REPLACE(0x1402dcd60,leaf::Click_GUI_Item_43_WC);
bool Begin_Object_Selection_WC(void* self,void* raw,const float* position) {
    auto* s=static_cast<Selection_WC*>(self); auto* object=static_cast<Object_WC*>(raw);
    if(s->Pending || s->Active) Finish_Pending_Group_CA(self);
    if(!::gameobject::Is_Selection_Flag_Set(reinterpret_cast<GameObjectClass*>(object))) return false;
    // signature from call site 0x1403bd670: rcx, edx=1, rax pointer.
    if(!reinterpret_cast<void*(*)(void*,std::uint32_t)>(object->Vtable[2])(object,1)) return false;
    if(object->Owner_Id!=Current_Pointer_Field_4C(::players::Primary_Field<void>())) return false;
    s->Pending=1;
    Update_Selection_Position_UT(self,position,1,object);
    s->Key_Vector=Get_Key_Vector_UB(self,reinterpret_cast<std::uint64_t>(object));
    Set_Models_Disabled_VV(self,object,1); return true;
}
REIMPL_REPLACE(0x1403bd630,leaf::Begin_Object_Selection_WC);
void Apply_Neighbor_Target_Effects_WC(void* self,void* raw) {
    auto* target=static_cast<Object_WC*>(raw);
    if(*engine::modes::Manager_Field<std::uint8_t,0xb0>() || !target->Type->Categories) return;
    auto* sentinel=&static_cast<Neighbors_WC*>(self)->Sentinel;
    for(auto* n=sentinel->Next;n!=sentinel;n=n->Next) {
        auto* o=n->Object_Link ? reinterpret_cast<Object_WC*>(n->Object_Link-0x18) : nullptr;
        if(o && o!=target && o->Effects) Apply_Target_Effects_US(static_cast<std::uint8_t*>(o->Effects)+8,target);
    }
}
REIMPL_REPLACE(0x1402b38c0,leaf::Apply_Neighbor_Target_Effects_WC);
std::uintptr_t GUI_Component_Stop_Flash_WC(void*,void* script,void* raw) {
    auto* args=static_cast<Lua_Args_WC*>(raw); auto count=args->Last-args->First;
    if(count!=1) { Script_Error_VR(script,"GUI_Component_Stop_Flash -- invalid number of parameters.  Expected 1, got %d.",count); return 0; }
    auto* value=*args->First;
    if(!Has_Type_WC(value,0x140a157d0)) { Script_Error_VR(script,"GUI_Component_Stop_Flash -- invalid type for parameter 1.  Expected string."); return 0; }
    Retain_WC(value); auto* entry=Find_GUI_WC(value);
    if(entry && entry->Component) {
        auto* component=static_cast<GUI_Flash_WC*>(entry->Component);
        component->Flags &= 0xef; component->Counter=0; component->Time=0;
    } else Script_Error_VR(script,"GUI_Component_Stop_Anim -- can't find component from name.");
    Release_WC(value); return 0;
}
REIMPL_REPLACE(0x1406a81e0,leaf::GUI_Component_Stop_Flash_WC);
std::uintptr_t GUI_Component_Blink_WC(void*,void* script,void* raw) {
    auto* args=static_cast<Lua_Args_WC*>(raw); auto count=args->Last-args->First;
    if(count!=4) { Script_Error_VR(script,"GUI_Component_Blink -- invalid number of parameters.  Expected 4, got %d.",count); return 0; }
    auto* name=args->First[0];
    if(!Has_Type_WC(name,0x140a157d0)) { Script_Error_VR(script,"GUI_Component_Blink -- invalid type for parameter 1.  Expected string."); return 0; }
    Retain_WC(name); auto* entry=Find_GUI_WC(name);
    if(!entry || !entry->Component) { Script_Error_VR(script,"GUI_Component_Blink -- can't find component from name."); Release_WC(name); return 0; }
    Lua_Value_WC* values[3]; std::uint8_t flags[3];
    const char* errors[]={"GUI_Component_Blink -- invalid type for parameter 2.  Expected bool.","GUI_Component_Blink -- invalid type for parameter 3.  Expected bool.","GUI_Component_Blink -- invalid type for parameter 4.  Expected bool."};
    for(int i=0;i<3;++i) {
        values[i]=args->First[i+1];
        if(!Has_Type_WC(values[i],0x140a157b0)) {
            Script_Error_VR(script,errors[i]); for(int j=i-1;j>=0;--j) Release_WC(values[j]); Release_WC(name); return 0;
        }
        Retain_WC(values[i]); flags[i]=values[i]->Boolean;
    }
    // signature from call site 0x1406a74e7: rcx component and three zero-extended bytes.
    (*reinterpret_cast<void(***)(void*,std::uint8_t,std::uint8_t,std::uint8_t)>(entry->Component))[0x110/8](entry->Component,flags[0],flags[1],flags[2]);
    for(int i=2;i>=0;--i) Release_WC(values[i]); Release_WC(name); return 0;
}
REIMPL_REPLACE(0x1406a72b0,leaf::GUI_Component_Blink_WC);
std::uintptr_t Suspend_Locomotor_WC(void* self,void* script,void* raw) {
    auto* wrapper=static_cast<Wrapper_WC*>(self); auto* object=wrapper->Object;
    if(!object || object->Locomotor_Id==-1) return 0;
    // signature from call site 0x14058161f: rcx receiver, edx=1; rax pointer.
    void* locomotor=reinterpret_cast<void*(*)(void*,std::uint32_t)>(object->Vtable[2])(object,1);
    if(!locomotor) {
        auto* type=reinterpret_cast<Type_Name_WC*>(wrapper->Object->Type);
        Script_Error_VR(script,"GameObjectWrapper::Suspend_Locomotor -- Can't obtain locomotor for object %s",type->Name.c_str()); return 0;
    }
    auto* args=static_cast<Lua_Args_WC*>(raw); auto count=args->Last-args->First;
    if(count!=1) { Script_Error_VR(script,"GameObjectWrapper::Suspend_Locomotor -- invalid number of parameters.  Expected 1, got %d.",count); return 0; }
    auto* value=*args->First;
    if(!Has_Type_WC(value,0x140a157b0)) { Script_Error_VR(script,"GameObjectWrapper::Suspend_Locomotor -- invalid type for parameter 1.  Expected bool."); return 0; }
    Retain_WC(value);
    // signature from call sites 0x1405816e8/6f9: only rcx is defined; result ignored.
    (*reinterpret_cast<void(***)(void*)>(locomotor))[value->Boolean ? 0x200/8 : 0x208/8](locomotor);
    Release_WC(value); return 0;
}
REIMPL_REPLACE(0x1405815e0,leaf::Suspend_Locomotor_WC);
}

#include "game/chunk/chunk_reader.hpp"
#include "game/leaf/leaf_kv/leaf_api_kv.hpp"
#include "game/leaf/leaf_ss/leaf_api_ss.hpp"
#include "game/leaf/leaf_vq/leaf_api_vq.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_vt/leaf_api_vt.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_qf/leaf_api_qf.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include <intrin.h>
#include <cstring>
namespace {
struct Curve_WC { game_stl::Vector<std::uint64_t> Keys; std::uint32_t Values[5]; float Samples[0x20]; };
static_assert(offsetof(Curve_WC,Values)==0x18);
static_assert(offsetof(Curve_WC,Samples)==0x2c);
struct GUI_Font_Owner_WC {
 void** Vtable; std::uint8_t Pad08[0x78]; void* Font_Source; std::uint8_t Pad88[0x30]; std::int32_t Font_Index;
 std::uint8_t Padbc[0x54c]; game_stl::String Primary; game_stl::String Secondary; std::uint8_t Pad648[0x160]; void* Font;
};
static_assert(offsetof(GUI_Font_Owner_WC,Font_Source)==0x80);
static_assert(offsetof(GUI_Font_Owner_WC,Font_Index)==0xb8);
static_assert(offsetof(GUI_Font_Owner_WC,Primary)==0x608);
static_assert(offsetof(GUI_Font_Owner_WC,Secondary)==0x628);
static_assert(offsetof(GUI_Font_Owner_WC,Font)==0x7a8);
struct Font_Source_WC { std::uint8_t Pad[0x3b8]; std::int32_t Height; };
static_assert(offsetof(Font_Source_WC,Height)==0x3b8);
struct Object_Array_WC { void* Vtable; void** Data; std::int32_t Count; };
static_assert(offsetof(Object_Array_WC,Data)==8);
static_assert(offsetof(Object_Array_WC,Count)==0x10);
struct Priority_WC { std::uint8_t Pad[0x1660]; std::int32_t Priority; };
static_assert(offsetof(Priority_WC,Priority)==0x1660);
}
namespace leaf {
std::uint32_t Load_Float_Curve_WC(void* self,void* raw) {
 auto* curve=static_cast<Curve_WC*>(self); auto* reader=static_cast<ChunkReaderClass*>(raw);
 curve->Keys.Last=curve->Keys.First; Sample_Float_Curve_KV(self,curve->Samples,0x20);
 std::uint8_t success=1;
 for(int pass=0;pass<2;++pass) {
  reader->Open_Chunk(); auto id=reader->Cur_Chunk_Id();
  if(id==0 || id==1) while(reader->Open_Micro_Chunk()) {
   auto micro=reader->Cur_Micro_Chunk_Id();
   if(id==0 && micro>=2 && micro<=4) reader->Read(&curve->Values[(micro-2)*2],4,nullptr);
   else if(id==1 && micro==5) {
    std::uint64_t key; reader->Read(&key,8,nullptr);
    if(curve->Keys.Last==curve->Keys.End) Insert_Qword_Reallocate_SS(&curve->Keys,curve->Keys.Last,&key);
    else *curve->Keys.Last++=key;
    Sort_Ascending_Key_Pairs_VQ(curve->Keys.First,curve->Keys.Last,curve->Keys.Last-curve->Keys.First,0);
   }
   reader->Close_Micro_Chunk();
  }
  success &= static_cast<std::uint8_t>(reader->Close_Chunk());
 }
 Sample_Float_Curve_KV(self,curve->Samples,0x20); return success;
}
REIMPL_REPLACE(0x14016f8c0,leaf::Load_Float_Curve_WC);
void Set_GUI_Font_Index_WC(void* self,std::int32_t index) {
 auto* s=static_cast<GUI_Font_Owner_WC*>(self); auto previous=s->Font_Index; s->Font_Index=index;
 if(index==previous) return;
 if(s->Font) Release_Cached_Raster_QJ(engine::text::Font_Manager(),s->Font);
 auto* name=engine::ui::Indexed_Component_Font_Name(self);
 game_stl::String text; game_stl::Construct_Empty(&text); Assign_String_TA(&text,name,std::strlen(name));
 auto height=s->Font_Source ? static_cast<Font_Source_WC*>(s->Font_Source)->Height : 0;
 s->Font=Find_Or_Load_Font_VS(engine::text::Font_Manager(),&text,height,1,0,0,1.0f);
 game_stl::Tidy(&text);
 // signature from call sites 0x140350fec/0x140351014: rcx, rdx,
 // r8b=1/0, r9b=1 (the first call also defines the fourth position).
 using Set_Text=void(*)(void*,void*,std::uint8_t,std::uint8_t);
 reinterpret_cast<Set_Text>(s->Vtable[0x148/8])(s,s->Primary.Size ? &s->Primary : nullptr,1,1);
 reinterpret_cast<Set_Text>(s->Vtable[0x148/8])(s,s->Secondary.Size ? &s->Secondary : nullptr,0,1);
}
REIMPL_REPLACE(0x140350ed0,leaf::Set_GUI_Font_Index_WC);
std::uint32_t Select_Ability_Command_WC(void* self,void* raw,void** selected,void* argument,const char** text) {
 if(reimpl::original<bool(*)(void*,void*)>(0x1404470b0)(engine::tutorial::Field<void>(0x0),argument)) return 0xffffffff;
 auto* objects=static_cast<Object_Array_WC*>(raw); *selected=nullptr; std::int32_t best=999;
 for(std::int32_t i=0;i<objects->Count;++i) {
  void* object=objects->Data[i]; auto* type=static_cast<Priority_WC*>(Tail_To_1403973b0_If_Nonnull(self,object));
  if(!*selected || type->Priority<best) { *selected=object; best=type->Priority; }
 }
 if(!*selected || Check_Enabled_Plots_QE(static_cast<std::uint8_t*>(*engine::modes::Manager_Field<void*,0x38>())+0xa0,argument,*selected)) return 0xffffffff;
 using Dispatch=bool(*)(void*,void*,void*);
 const Dispatch checks[]={Dispatch_Hierarchy_Events_VW,Dispatch_Secondary_Events_VT,Dispatch_Primary_Events_VT, nullptr,Dispatch_Alternate_Events_VU,Dispatch_Global_Child_Events_VR,Dispatch_Object_Events_VS,Dispatch_Unexcluded_Events_VU,Dispatch_Contained_Named_Event_VV,Dispatch_Events_For_Selected_Type_VS};
 const char* const labels[]={"TEXT_TOOLTIP_ABILITY_DESTROY_PLANET_NAME","TEXT_ABILITY_SLOT_SLICE","TEXT_ABILITY_SLOT_BLACK_MARKET","TEXT_ABILITY_SLOT_SABOTAGE","TEXT_ABILITY_SLOT_SPY","TEXT_ABILITY_SLOT_NEUTRALIZE_HERO","TEXT_ABILITY_SLOT_SIPHON_CREDITS","TEXT_ABILITY_SLOT_CORRUPT_PLANET","TEXT_ABILITY_SLOT_REMOVE_CORRUPTION","TEXT_ABILITY_SLOT_HACK_SUPER_WEAPON"};
 const std::uint32_t codes[]={6,1,9,2,3,4,5,7,8,10};
 for(int i=0;i<10;++i) {
  bool result=i==3 ? reimpl::original<bool(*)(void*,void*,void*)>(0x1402e6770)(self,*selected,argument) : checks[i](self,*selected,argument);
  if(result) { *text=labels[i]; return codes[i]; }
 }
 return 0xffffffff;
}
REIMPL_REPLACE(0x1403d2020,leaf::Select_Ability_Command_WC);
}

#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_to/leaf_api_to.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
namespace {
struct Map_WC { std::uint8_t Flag; std::uint8_t Pad[3]; float Load; game_stl::ListNode* Head; std::uint64_t Size; game_stl::Vector<std::uint64_t> Buckets; std::uint64_t Mask; std::uint64_t Count; };
static_assert(offsetof(Map_WC,Load)==4); static_assert(offsetof(Map_WC,Head)==8); static_assert(offsetof(Map_WC,Size)==0x10);
static_assert(offsetof(Map_WC,Buckets)==0x18); static_assert(offsetof(Map_WC,Mask)==0x30); static_assert(offsetof(Map_WC,Count)==0x38); static_assert(sizeof(Map_WC)==0x40);
struct Context_WC { Map_WC Map; void* Evaluator; void* Subject; void* Extra; };
static_assert(offsetof(Context_WC,Evaluator)==0x40); static_assert(offsetof(Context_WC,Subject)==0x48); static_assert(offsetof(Context_WC,Extra)==0x50); static_assert(sizeof(Context_WC)==0x58);
struct Bindings_WC { void* Vtable; Map_WC Map; double Value; std::uint32_t State; std::uint8_t Pad[4]; void* Context; std::uint32_t* First; std::uint32_t* Last; std::uint64_t Tail; };
static_assert(offsetof(Bindings_WC,Map)==8); static_assert(offsetof(Bindings_WC,Value)==0x48); static_assert(offsetof(Bindings_WC,State)==0x50);
static_assert(offsetof(Bindings_WC,Context)==0x58); static_assert(offsetof(Bindings_WC,First)==0x60); static_assert(offsetof(Bindings_WC,Last)==0x68); static_assert(offsetof(Bindings_WC,Tail)==0x70); static_assert(sizeof(Bindings_WC)==0x78);
// Evaluation requests carry a 0x40-byte map before the evaluator pointer:
// 1406e36d6 / 140669cc2 / 1406dba38 all load context+0x40.
using Eval_Context_WC = Context_WC;
// The planner's owner child is a different object (140474e2a: child+0x38).
struct Planner_Context_WC { std::uint8_t Pad[0x38]; void* Evaluator; };
static_assert(offsetof(Planner_Context_WC,Evaluator)==0x38);
struct Eval_Request_WC { std::uint8_t Pad[8]; Map_WC Map; double Value; std::uint32_t State; std::uint8_t Pad54[4]; Eval_Context_WC* Context; };
static_assert(offsetof(Eval_Request_WC,Map)==8); static_assert(offsetof(Eval_Request_WC,Value)==0x48); static_assert(offsetof(Eval_Request_WC,State)==0x50); static_assert(offsetof(Eval_Request_WC,Context)==0x58);
struct Evaluator_WC { void** Vtable; std::uint8_t Pad[0x90]; void* Target; };
static_assert(offsetof(Evaluator_WC,Target)==0x98);
struct Eval_Target_WC { std::uint8_t Pad[0x4c]; std::int32_t Id; };
static_assert(offsetof(Eval_Target_WC,Id)==0x4c);
struct Alias_Object_WC { std::uint8_t Pad[0xb8]; struct Data_WC* Data; };
struct Data_WC { std::uint8_t Pad[0x354]; std::int32_t Alias; std::uint8_t Pad358[8]; void* Owner; std::uint8_t Pad368[0x110]; std::int32_t Owner_Alias; };
static_assert(offsetof(Alias_Object_WC,Data)==0xb8); static_assert(offsetof(Data_WC,Alias)==0x354); static_assert(offsetof(Data_WC,Owner)==0x360); static_assert(offsetof(Data_WC,Owner_Alias)==0x478);
struct Planner_WC { std::uint8_t Pad[0x48]; std::uint8_t Enabled; std::uint8_t Pad49[7]; Data_WC* Data; std::uint32_t* First; std::uint32_t* Last; };
static_assert(offsetof(Planner_WC,Enabled)==0x48); static_assert(offsetof(Planner_WC,Data)==0x50); static_assert(offsetof(Planner_WC,First)==0x58); static_assert(offsetof(Planner_WC,Last)==0x60);
struct Income_Owner_WC { std::uint8_t Pad[0x28]; void* Target; };
static_assert(offsetof(Income_Owner_WC,Target)==0x28);
struct Income_Data_WC { std::uint8_t Pad[0x158]; Object_WC** First; std::int32_t Count; };
static_assert(offsetof(Income_Data_WC,First)==0x158); static_assert(offsetof(Income_Data_WC,Count)==0x160);
void Append_Parameter_WC(game_stl::Vector<std::uint32_t>* v,const std::uint32_t* value) {
 if(v->Last==v->End) leaf::Insert_Dword_Reallocate_TA(v,v->Last,value);
 else { *v->Last=*value; ++v->Last; }
}
game_stl::Vector<std::uint32_t>* Parameters_WC(std::uintptr_t address,std::uintptr_t,std::uintptr_t) {
 auto* v=&engine::ai::Perception_Selector(address); if(v->Last!=v->First) v->Last=v->First;
 return v;
}
void Initialize_Map_WC(Map_WC& m,std::uint64_t node_size,bool assign) {
 m.Flag=0; m.Load=0; m.Head=nullptr; m.Size=0;
 auto* head=static_cast<game_stl::ListNode*>(game_stl::Game_New(node_size)); head->Next=head; head->Prev=head; m.Head=head;
 m.Buckets.First=nullptr; m.Buckets.Last=nullptr; m.Buckets.End=nullptr; m.Mask=7; m.Count=8; m.Load=1.0f;
 if(assign) leaf::Assign_Qword_Storage_KO(&m.Buckets,16,reinterpret_cast<std::uint64_t>(head));
 else { m.Buckets.First=static_cast<std::uint64_t*>(game_stl::Game_New(0x80)); m.Buckets.Last=m.Buckets.First+16; m.Buckets.End=m.Buckets.Last; for(auto* q=m.Buckets.First;q!=m.Buckets.Last;++q) *q=reinterpret_cast<std::uint64_t>(head); }
}
void Initialize_Bindings_WC(Bindings_WC& b) { engine::ai::Install_Parameter_Bindings_Table(&b); Initialize_Map_WC(b.Map,0x20,true); }
// signature from call sites 0x140669cc9/0x1406e36e1: rcx receiver only,
// rax vector pointer; 0x140474e5e also defines rdx as vtable scratch.
game_stl::Vector<void*>* Evaluator_Items_WC(void* evaluator) { return (*reinterpret_cast<game_stl::Vector<void*>*(***)(void*)>(evaluator))[8](evaluator); }
// signature from call sites 0x140669dd3/0x140669e14/0x1406e380a: rcx only, rax pointer.
void* Item_Field_WC(void* item,std::size_t slot) { return (*reinterpret_cast<void*(***)(void*)>(item))[slot](item); }
void* Object_Behavior_WC(void* object,std::uint32_t kind) { return (*reinterpret_cast<void*(***)(void*,std::uint32_t)>(object))[2](object,kind); }
void Destroy_Context_WC(Context_WC& c) { foundation::Destroy_Trivial_Hash_Map32(&c); }
}
namespace leaf {
bool Evaluate_Maximum_WC(void* self,void* raw,std::uint32_t parameter,double* output) {
 auto* request=static_cast<Eval_Request_WC*>(raw); auto* evaluator=request->Context->Evaluator;
 auto* items=Evaluator_Items_WC(evaluator); double maximum=0.0;
 auto* parameters=Parameters_WC(0x140b3ad30,0x140b3ad48,0x1407fa4d0);
 Append_Parameter_WC(parameters,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c58>());
 // signature from call site 0x1406e376f: rcx self only; eax used.
 auto token=(*reinterpret_cast<std::uint32_t(***)(void*)>(self))[9](self);
 Append_Parameter_WC(parameters,&token); Append_Parameter_WC(parameters,&parameter);
 auto count=static_cast<std::int32_t>(items->Last-items->First);
 for(std::int32_t i=0;i<count;++i) {
  auto* object=static_cast<Alias_Object_WC*>(Item_Field_WC(items->First[i],6)); if(!object) continue;
  Context_WC context; Initialize_Map_WC(context.Map,0x20,false); context.Evaluator=evaluator; context.Subject=nullptr; context.Extra=nullptr;
  Insert_Evaluator_Alias_QQ(&context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c58>(),object->Data->Alias);
  context.Extra=request->Context->Extra;
  Bindings_WC bindings; Construct_Perception_Bindings_QF(&bindings); bindings.Context=&context; bindings.First=parameters->First; bindings.Last=parameters->Last; bindings.Tail=0;
  double value=0.0; auto success=Evaluate_Next_Token_OK(evaluator,&bindings,&value);
  if(!(success&0xff)) { Destroy_Perception_Bindings_VT(&bindings); Destroy_Context_WC(context); return false; }
  if(value>maximum) maximum=value; // maxsd(value, maximum) selects maximum for NaN.
  Destroy_Perception_Bindings_VT(&bindings); Destroy_Context_WC(context);
 }
 *output=maximum; return true;
}
REIMPL_REPLACE(0x1406e36a0,leaf::Evaluate_Maximum_WC);
bool Evaluate_Matching_Income_WC(void* self,void* raw,double* output) {
 auto* evaluator=static_cast<Evaluator_WC*>(self); auto* request=static_cast<Eval_Request_WC*>(raw);
 auto* items=Evaluator_Items_WC(request->Context->Evaluator); *output=0.0;
 auto* parameters=Parameters_WC(0x140b39ef0,0x140b39f08,0x1407f7480); Append_Parameter_WC(parameters,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43dc4>());
 for(std::uint32_t i=0;i<static_cast<std::uint64_t>(items->Last-items->First);++i) {
  auto* context=request->Context; double value=0.0; Bindings_WC bindings; Construct_Perception_Bindings_QF(&bindings);
  bindings.Context=context; bindings.First=parameters->First; bindings.Last=parameters->Last; bindings.Tail=0;
  void* item=Item_Field_WC(items->First[i],5);
  // signature from call site 0x140669de9: rcx returned item, rdx bindings,
  // r8 double output; r9 is vtable scratch. AL tested.
  bool success=(*reinterpret_cast<bool(***)(void*,void*,double*)>(item))[1](item,&bindings,&value);
  if(!success) { Destroy_Perception_Bindings_VT(&bindings); return false; }
  if(static_cast<Eval_Target_WC*>(evaluator->Target)->Id==_mm_cvttsd_si32(_mm_set_sd(value))) {
   void* object=Item_Field_WC(items->First[i],6); void* behavior=Object_Behavior_WC(object,3);
   object=Item_Field_WC(items->First[i],6); float income=Compute_Total_Income_TY(behavior,object,evaluator->Target); *output=static_cast<double>(income)+*output;
  }
  Destroy_Perception_Bindings_VT(&bindings);
 }
 return true;
}
REIMPL_REPLACE(0x140669ca0,leaf::Evaluate_Matching_Income_WC);
bool Evaluate_Planner_WC(void* self,void* target,void* output) {
 auto* planner=static_cast<Planner_WC*>(self); if(!target || !planner->Enabled || !planner->Data->Owner) return false;
 auto* owner=static_cast<Planner_Context_WC*>(Find_Current_Global_Child_ST(planner->Data->Owner,0)); if(!owner || !owner->Evaluator) return false;
 void* evaluator=owner->Evaluator; auto* items=Evaluator_Items_WC(evaluator); void* item=nullptr;
 for(std::uint32_t i=0;i<static_cast<std::uint64_t>(items->Last-items->First);++i) if(Item_Field_WC(items->First[i],6)==target) { item=items->First[i]; break; }
 Context_WC context; Initialize_Map_WC(context.Map,0x20,false); context.Evaluator=evaluator; context.Subject=nullptr; context.Extra=nullptr;
 Insert_Evaluator_Alias_QQ(&context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c4c>(),planner->Data->Owner_Alias);
 Insert_Evaluator_Alias_QQ(&context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c58>(),static_cast<Alias_Object_WC*>(target)->Data->Alias);
 if(Owner_Index_Lookup_Field30(owner)) { auto* source=static_cast<Data_WC*>(Owner_Index_Lookup_Field30(owner)); Insert_Evaluator_Alias_QQ(&context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c50>(),source->Owner_Alias); }
 Bindings_WC bindings; Initialize_Bindings_WC(bindings); context.Subject=item;
 bindings.Context=&context; bindings.First=planner->First; bindings.Last=planner->Last; bindings.Value=0.0; bindings.State=0; bindings.Tail=0;
 bool success=(Evaluate_Next_Token_OK(evaluator,&bindings,output)&0xff)!=0;
 Destroy_Perception_Bindings_VT(&bindings); Destroy_Context_WC(context); return success;
}
REIMPL_REPLACE(0x140474dd0,leaf::Evaluate_Planner_WC);
bool Evaluate_Normalized_WC(void* self,void* raw,std::uint32_t parameter,double divisor,double* output) {
 auto* s=static_cast<Evaluator_WC*>(self); auto* request=static_cast<Eval_Request_WC*>(raw);
 if(!s->Target) return false; void* evaluator=request->Context->Evaluator; if(!evaluator) return false;
 auto* parameters=Parameters_WC(0x140b3a9e0,0x140b3a9f8,0x1407f9ef0); Append_Parameter_WC(parameters,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c58>());
 // signature from call site 0x1406dbacc: rcx only, eax token.
 auto token=reinterpret_cast<std::uint32_t(*)(void*)>(s->Vtable[0x68/8])(s); Append_Parameter_WC(parameters,&token); Append_Parameter_WC(parameters,&parameter);
 Bindings_WC bindings; Construct_Perception_Bindings_QF(&bindings); bindings.Context=request->Context; bindings.First=parameters->First; bindings.Last=parameters->Last; bindings.Tail=0;
 if(&bindings.Map!=&request->Map) {
  bindings.Map.Flag=request->Map.Flag; bindings.Map.Load=request->Map.Load;
  Assign_Binding_List_PH(&bindings.Map.Head,request->Map.Head->Next,request->Map.Head);
  Rehash_Integer_Table_KU(&bindings.Map,Bucket_Count_For_Size_JL(&bindings.Map,bindings.Map.Size));
 }
 bindings.Value=request->Value; bindings.State=request->State;
 double value=0.0; bool success=(Evaluate_Next_Token_OK(evaluator,&bindings,&value)&0xff)!=0;
 if(success) {
  if(value==0.0) *output=0.0;
  else if(value>divisor) *output=1.0;
  else { double ratio=value/divisor; *output=ratio<0.0 ? 0.0 : (ratio<1.0 ? ratio : (ratio==ratio ? 1.0 : ratio)); }
 }
 Destroy_Perception_Bindings_VT(&bindings); return success;
}
REIMPL_REPLACE(0x1406dba00,leaf::Evaluate_Normalized_WC);
double Evaluate_Income_WC(void* self,void* item,std::uint64_t mask,std::uint8_t all) {
 if(!self) return 0.0;
 auto* owner=static_cast<Income_Owner_WC*>(self); auto* context_owner=static_cast<Eval_Context_WC*>(Find_Current_Global_Child_ST(self,0)); void* evaluator=context_owner->Evaluator;
 Context_WC context; Construct_Hash_Map_U32_JL(&context,reinterpret_cast<std::uint64_t>(evaluator));
 Lookup_Key_Ptr_Flag_Entry(&context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c58>(),Item_Field_WC(item,5)); context.Subject=owner->Target;
 auto* parameters=Parameters_WC(0x140b39750,0x140b39768,0x1407f5ca0);
 Append_Parameter_WC(parameters,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c58>()); Append_Parameter_WC(parameters,engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c7c>()); Append_Parameter_WC(parameters,(all ? engine::ai::Perception_Token_Field<std::uint32_t,0x140a43d08>() : engine::ai::Perception_Token_Field<std::uint32_t,0x140a43d0c>()));
 Bindings_WC bindings; Initialize_Bindings_WC(bindings); bindings.State=0; bindings.Context=&context; bindings.First=parameters->First; bindings.Last=parameters->Last; bindings.Value=0; bindings.Tail=0;
 if(mask) { double payload; std::memcpy(&payload,&mask,8); Add_Weighted_Lua_Value_TO(&bindings,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c60>(),payload); }
 double result=0.0; Evaluate_Next_Token_OK(evaluator,&bindings,&result);
 void* object=Item_Field_WC(item,6); void* behavior=Object_Behavior_WC(object,3);
 // signature from call site 0x1405f26af: rcx behavior only; rdx is vtable scratch, rax pointer.
 void* value=(*reinterpret_cast<void*(***)(void*)>(behavior))[0x98/8](behavior);
 if(!leaf::Flag_Clear_And_Value_Positive_Entry(value,owner->Target)) {
  const auto categories=mask ? mask : ~std::uint64_t{0}; object=Item_Field_WC(item,6);
  if(!all) {
   auto* type=static_cast<Type_WC*>(tiny::Planetary_Type_Through_Object(behavior,object));
   if(type && (type->Categories&categories)) result+=static_cast<double>(Get_Type_Scaled_Value_MC(type));
  } else {
   auto* data=reinterpret_cast<Income_Data_WC*>(static_cast<Alias_Object_WC*>(object)->Data);
   if(data) {
    for(std::int32_t i=0;i<data->Count;++i) { auto* member=data->First[i]; if(member && (member->Type->Categories&categories)) result+=static_cast<double>(Get_Type_Scaled_Value_MC(member->Type)); }
    result+=static_cast<double>(reimpl::original<float(*)(void*,std::uint64_t)>(0x1404b8000)(data,categories));
   }
  }
 }
 Destroy_Perception_Bindings_VT(&bindings); Destroy_Context_WC(context); return result;
}
REIMPL_REPLACE(0x1405f2430,leaf::Evaluate_Income_WC);
}

#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/core/debug.hpp"
namespace {
struct Enum_WC { void* Vtable; Map_WC By_Name; Map_WC By_Value; std::uint64_t Count; };
static_assert(offsetof(Enum_WC,By_Name)==8); static_assert(offsetof(Enum_WC,By_Value)==0x48); static_assert(offsetof(Enum_WC,Count)==0x88); static_assert(sizeof(Enum_WC)==0x90);
struct Relations_Node_WC { Relations_Node_WC* Next; void* Prev; std::uint32_t Object_Id; std::int32_t Score; };
static_assert(offsetof(Relations_Node_WC,Object_Id)==0x10); static_assert(offsetof(Relations_Node_WC,Score)==0x14);
struct Relations_WC { std::uint8_t Pad[0x18]; Relations_Node_WC* Head; };
static_assert(offsetof(Relations_WC,Head)==0x18);
struct Relation_Object_WC { std::uint8_t Pad[0x58]; std::int32_t Owner; std::uint8_t Pad5c[0x5c]; void* Data; std::uint8_t Padc0[0x18]; Relations_WC* Relations; std::uint8_t Pade0[0x1b8]; void* Type; std::uint8_t Pad2a0[0x18]; void* Registry; std::uint8_t Pad2c0[0x75]; std::int8_t Owner_Behavior; };
static_assert(offsetof(Relation_Object_WC,Owner)==0x58); static_assert(offsetof(Relation_Object_WC,Data)==0xb8); static_assert(offsetof(Relation_Object_WC,Relations)==0xd8); static_assert(offsetof(Relation_Object_WC,Type)==0x298); static_assert(offsetof(Relation_Object_WC,Registry)==0x2b8); static_assert(offsetof(Relation_Object_WC,Owner_Behavior)==0x335);
struct Alternate_Owner_WC { std::uint8_t Pad[0x6c]; std::int32_t Owner; };
static_assert(offsetof(Alternate_Owner_WC,Owner)==0x6c);
void* Lookup_Owner_WC(std::int32_t index) { return collision::Find_Owner_By_Index(::players::Primary_Field<void>(),index); }
struct Game_WC { std::uint8_t Pad[0x18]; void* Registry; std::uint8_t Pad20[0x10]; void* Retreat; };
static_assert(offsetof(Game_WC,Registry)==0x18); static_assert(offsetof(Game_WC,Retreat)==0x30);
struct Spatial_Node_WC { void* Vtable; std::uint8_t* Object_Link; void* Unknown; Spatial_Node_WC* Next; };
static_assert(offsetof(Spatial_Node_WC,Object_Link)==8); static_assert(offsetof(Spatial_Node_WC,Next)==0x18);
struct Spatial_WC { void* Vtable; Spatial_Node_WC* First; };
static_assert(offsetof(Spatial_WC,First)==8);
struct Build_State_WC { void* Vtable; void* Pending; void* Current; };
static_assert(offsetof(Build_State_WC,Pending)==8); static_assert(offsetof(Build_State_WC,Current)==0x10);
struct Build_Object_WC { std::uint8_t Pad[0x58]; std::uint32_t Owner; std::uint8_t Pad5c[0x1c]; float Position[3]; std::uint8_t Pad84[0xcc]; Build_State_WC* Build; std::uint8_t Pad158[0x140]; void* Type; std::uint8_t Pad2a0[0xcb]; std::int8_t State36b; std::uint8_t Pad36c[0x25]; std::int8_t State391; std::uint8_t Pad392[0xe]; std::uint8_t Flags; };
static_assert(offsetof(Build_Object_WC,Owner)==0x58); static_assert(offsetof(Build_Object_WC,Position)==0x78); static_assert(offsetof(Build_Object_WC,Build)==0x150); static_assert(offsetof(Build_Object_WC,Type)==0x298); static_assert(offsetof(Build_Object_WC,State36b)==0x36b); static_assert(offsetof(Build_Object_WC,State391)==0x391); static_assert(offsetof(Build_Object_WC,Flags)==0x3a0);
struct Build_Type_WC { std::uint8_t Pad[0xe0]; std::uint8_t Blocks; std::uint8_t Pade1[0x1edf]; float Radius; };
static_assert(offsetof(Build_Type_WC,Blocks)==0xe0); static_assert(offsetof(Build_Type_WC,Radius)==0x1fc0);
struct Bounds_WC { float Center[3]; float Extent[3]; };
static_assert(sizeof(Bounds_WC)==0x18);
struct Rotated_Bounds_WC { float Axes[4]; float Center[2]; float Extent[2]; };
static_assert(sizeof(Rotated_Bounds_WC)==0x20);
struct Retreat_Owner_WC { std::uint8_t Pad[0xf0]; void* Force; };
static_assert(offsetof(Retreat_Owner_WC,Force)==0xf0);
struct Lua_Result_WC { void* Vtable; std::uint64_t Refs; game_stl::Vector<Lua_Value_WC*> Values; };
static_assert(offsetof(Lua_Result_WC,Values)==0x10);
struct Error_Hooks_WC { std::uint8_t Pad[0x38]; void* Script; };
static_assert(offsetof(Error_Hooks_WC,Script)==0x38);
struct Error_Script_WC { std::uint8_t Pad[0xa8]; game_stl::String Last_Error; };
static_assert(offsetof(Error_Script_WC,Last_Error)==0xa8);
}
namespace leaf {
void* Create_Force_Alignment_Conversion_WC(){return foundation::Create_Fixed_Enum(foundation::Fixed_Enum::Force_Alignment);}
REIMPL_REPLACE(0x1405ddaa0,leaf::Create_Force_Alignment_Conversion_WC);
std::int32_t Get_Dominant_Relation_WC(void* self) {
 if(Is_Unit_Ability_Enabled_VU(self,7,1)) return 0x47;
 auto* object=static_cast<Relation_Object_WC*>(self); if(!object->Relations) return 0;
 auto* head=object->Relations->Head; auto* node=head->Next; Relation_Object_WC* best=nullptr; std::int32_t score=0;
 if(node==head) return 0;
 do {
  auto* candidate=static_cast<Relation_Object_WC*>(::collision::Find_Object_By_Id(object->Registry,node->Object_Id));
  if(candidate) {
   bool choose=!best || score<node->Score;
   if(!choose) {
    auto* owner=Lookup_Owner_WC(object->Owner);
    if(owner) {
     auto id=candidate->Owner_Behavior==-1 ? candidate->Owner : static_cast<Alternate_Owner_WC*>(candidate->Data)->Owner;
     auto* other=Lookup_Owner_WC(id);
     if(other && Flag_Table_Is_Clear_For_Entry(owner,other)) {
      auto* current=Lookup_Owner_WC(object->Owner); bool related=false;
      if(current) { auto best_id=best->Owner_Behavior==-1 ? best->Owner : static_cast<Alternate_Owner_WC*>(best->Data)->Owner; auto* best_owner=Lookup_Owner_WC(best_id); if(best_owner) related=Flag_Table_Is_Clear_For_Entry(current,best_owner); }
      choose=!related;
     }
    }
   }
   if(choose) { score=node->Score; best=candidate; }
  }
  node=node->Next;
 } while(node!=object->Relations->Head);
 return best ? reimpl::original<std::int32_t(*)(void*,std::uint64_t)>(0x140373530)(object->Type,reinterpret_cast<std::uint64_t>(best->Type)) : 0;
}
REIMPL_REPLACE(0x140395920,leaf::Get_Dominant_Relation_WC);
bool Can_Issue_Build_Request_WC(void*,void* raw) {
 auto* object=static_cast<Build_Object_WC*>(raw); if(!object || !object->Build || object->Build->Current || object->Build->Pending) return false;
 Bounds_WC bounds=*static_cast<Bounds_WC*>(GameObject_Get_Bounds_PA(object)); float radius=static_cast<Build_Type_WC*>(object->Type)->Radius;
 if(!(bounds.Extent[0]>radius)) bounds.Extent[0]=radius; if(!(bounds.Extent[1]>radius)) bounds.Extent[1]=radius; if(!(bounds.Extent[2]>0.0f)) bounds.Extent[2]=0.0f;
 auto* game=*engine::modes::Manager_Field<Game_WC*,0x38>();
 auto* query=reinterpret_cast<Spatial_WC*>(::tiny::Get_Qword_Field<0xd8>(game->Registry));
 if(query) {
  Query_Spatial_Bounds_VW(query,&bounds); Rotated_Bounds_WC rotated; Construct_Rotated_Bounds_KR(object,&rotated); rotated.Extent[0]*=0.5f; rotated.Extent[1]*=0.5f;
  for(auto* node=query->First;node;node=node->Next) {
   auto* candidate=node->Object_Link ? reinterpret_cast<Build_Object_WC*>(node->Object_Link-0x28) : nullptr;
   if(!(candidate->Flags&0xc2) && candidate->State36b==-1 && candidate->State391==-1 && static_cast<Build_Type_WC*>(candidate->Type)->Blocks && !Relate_Flag_Owner_Pair_Entry(candidate,object->Owner,0)) {
    float x=candidate->Position[0]-object->Position[0],y=candidate->Position[1]-object->Position[1],z=candidate->Position[2]-object->Position[2];
    if((y*y+x*x)+z*z<radius*radius) return false;
   }
  }
 }
 return true;
}
REIMPL_REPLACE(0x14042e400,leaf::Can_Issue_Build_Request_WC);
void* Withdraw_Units_WC(void* self,void* script) {
 auto* game=*engine::modes::Manager_Field<Game_WC*,0x38>(); auto* coordinator=game->Retreat;
 if(!coordinator) { Script_Error_VR(script,"SpaceTaskForceClass::Withdraw_Units -- No retreat coordinator!  What's going on?"); return nullptr; }
 auto* force=static_cast<Retreat_Owner_WC*>(self)->Force;
 auto get_owner=[&] { return static_cast<Eval_Target_WC*>(reimpl::original<void*(*)(void*)>(0x1405f7020)(force))->Id; };
 // signature from call site 0x1406e7836: rcx coordinator, edx owner; eax status.
 auto fn=(*reinterpret_cast<std::int32_t(***)(void*,std::int32_t)>(coordinator))[9]; bool retreat=fn(coordinator,get_owner())==0;
 if(retreat) Request_Retreat_TE(coordinator,get_owner(),0);
 auto* value=static_cast<Lua_Value_WC*>(game_stl::Game_New(0x18)); if(!value) return nullptr;
 value->Refs=0; engine::lua::Initialize_Bool_Header(value); value->Boolean=static_cast<std::uint8_t>(retreat);
 auto* result=reinterpret_cast<Lua_Result_WC*>(luascript::Alloc_Lua_Table()); Retain_WC(value);
 if(result->Values.Last==result->Values.End) Insert_Ref_Vector_TB(&result->Values,result->Values.Last,&value);
 else { *result->Values.Last=value; Retain_WC(value); ++result->Values.Last; }
 Release_WC(value); return result;
}
REIMPL_REPLACE(0x1406e77e0,leaf::Withdraw_Units_WC);
}

#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
namespace {
struct Ability_Record_WC { std::uint8_t Pad[0x88]; std::int32_t Key; std::uint8_t Pad8c[0x1c0]; std::uint8_t Unrestricted; };
static_assert(offsetof(Ability_Record_WC,Key)==0x88); static_assert(offsetof(Ability_Record_WC,Unrestricted)==0x24c);
struct Ability_Flag_WC { std::uint8_t Unknown; std::uint8_t Enabled; std::uint8_t Pad[14]; };
static_assert(offsetof(Ability_Flag_WC,Enabled)==1); static_assert(sizeof(Ability_Flag_WC)==0x10);
struct Ability_Owner_WC { std::uint8_t Pad[0x58]; std::int32_t Owner; std::uint8_t Pad5c[0xa4]; void* Effects; std::uint8_t Pad108[0x2d0]; Ability_Flag_WC Abilities[1]; };
static_assert(offsetof(Ability_Owner_WC,Owner)==0x58); static_assert(offsetof(Ability_Owner_WC,Effects)==0x100); static_assert(offsetof(Ability_Owner_WC,Abilities)==0x3d8);
struct Owner_Flag_WC { std::uint8_t Pad[0x62]; std::uint8_t Disabled; };
static_assert(offsetof(Owner_Flag_WC,Disabled)==0x62);
struct Key_WC { std::uint8_t Storage[0x20]; };
static_assert(sizeof(Key_WC)==0x20);
struct Ability_Node_WC { Ability_Node_WC* Next; Ability_Node_WC* Prev; std::uint8_t Enabled; std::uint8_t Pad[3]; std::int32_t Value; std::uint32_t Hash; std::uint8_t Pad1c[4]; Key_WC Key; };
static_assert(offsetof(Ability_Node_WC,Enabled)==0x10); static_assert(offsetof(Ability_Node_WC,Value)==0x14); static_assert(offsetof(Ability_Node_WC,Hash)==0x18); static_assert(offsetof(Ability_Node_WC,Key)==0x20); static_assert(sizeof(Ability_Node_WC)==0x40);
struct Ability_List_WC { std::uint8_t Pad[0x18]; Ability_Node_WC* Head; std::uint64_t Size; };
static_assert(offsetof(Ability_List_WC,Head)==0x18); static_assert(offsetof(Ability_List_WC,Size)==0x20);
struct Ability_Effects_WC { std::uint8_t Pad[0xa0]; std::uint8_t Map[0x40]; };
static_assert(offsetof(Ability_Effects_WC,Map)==0xa0);
struct Ship_Type_WC { std::uint8_t Pad[0x65]; std::uint8_t Track; };
static_assert(offsetof(Ship_Type_WC,Track)==0x65);
struct Ship_Node_WC { Ship_Node_WC* Next; Ship_Node_WC* Prev; std::int32_t Key; std::uint8_t Pad[4]; void* Value; };
static_assert(offsetof(Ship_Node_WC,Key)==0x10);
struct Ship_Bucket_WC { Ship_Node_WC* First; Ship_Node_WC* Last; };
struct Ship_Owner_WC { std::uint8_t Pad[0x10]; Lua_Value_WC* Pending; std::uint8_t Pad18[0x10]; Income_Owner_WC* Context; std::uint8_t Pad30[0x10]; Ship_Node_WC* Head; std::uint8_t Pad48[8]; Ship_Bucket_WC* Buckets; std::uint8_t Pad58[0x10]; std::uint64_t Mask; std::uint8_t Pad70[0x60]; std::uint8_t Listener[0x10]; game_stl::Vector<Lua_Value_WC*> Values; };
static_assert(offsetof(Ship_Owner_WC,Pending)==0x10); static_assert(offsetof(Ship_Owner_WC,Context)==0x28); static_assert(offsetof(Ship_Owner_WC,Head)==0x40); static_assert(offsetof(Ship_Owner_WC,Buckets)==0x50); static_assert(offsetof(Ship_Owner_WC,Mask)==0x68); static_assert(offsetof(Ship_Owner_WC,Listener)==0xd0); static_assert(offsetof(Ship_Owner_WC,Values)==0xe0);
std::uint32_t Integer_Hash_WC(std::uint32_t key) { const auto x=(key^0xdeadbeef)&0x7fffffff; auto result=static_cast<std::int32_t>((x%0x1f31d)*0x41a7-(x/0x1f31d)*0xb14); return result<0 ? static_cast<std::uint32_t>(result)+0x7fffffff : static_cast<std::uint32_t>(result); }
}
namespace leaf {
void Set_Ability_State_WC(void* self,std::int32_t index,std::uint8_t enabled,std::uint64_t value) {
 auto* object=static_cast<Ability_Owner_WC*>(self); std::int32_t key=0;
 if(Has_Unit_Ability_VO(self,index)) {
  auto* record=static_cast<Ability_Record_WC*>(Scan_Records_From_Index_Entry(self,index));
  if(!record->Unrestricted && Lookup_Owner_WC(object->Owner)) {
   auto* owner=Lookup_Owner_WC(object->Owner);
   if(! ::players::Control_Source_Present<bool, void*>(owner) || static_cast<Owner_Flag_WC*>(owner)->Disabled) return;
  }
  object->Abilities[index].Enabled=enabled; key=record->Key;
 }
 if(!key || !object->Effects) return;
 void* result[2]; Insert_Empty_List_LS(static_cast<Ability_Effects_WC*>(object->Effects)->Map,result,&key);
 auto* list=static_cast<Ability_List_WC*>(result[0]); Key_WC temporary;
 void* lookup=Key_Init_From_Source(&temporary,self,value,0); auto mapped=Scale_Round_Plus_Base_Entry(&list->Head,-1.0f);
 auto* node=list->Head->Next;
 for(;node!=list->Head;node=node->Next) if(!reimpl::original<bool(*)(const void*,const void*)>(0x1404ad580)(&node->Key,lookup)) {
  node->Enabled=enabled; node->Value=mapped; node->Hash=crc32_bytes_Entry("",0,0); Clear_Object_Key_Record(&temporary); return;
 }
 struct Value_WC { std::uint8_t Enabled; std::uint8_t Pad[3]; std::int32_t Value; std::uint32_t Hash; std::uint8_t Padc[4]; Key_WC Key; } copy;
 copy.Enabled=enabled; copy.Value=mapped; Copy_Object_Key_Record_Entry(&copy.Key,lookup); copy.Hash=crc32_bytes_Entry("",0,0);
 auto* head=list->Head;
 if(list->Size==0x3ffffffffffffff) reimpl::call<void>(0x1407408dc,"list too long");
 auto* fresh=static_cast<Ability_Node_WC*>(game_stl::Game_New(0x40)); fresh->Enabled=copy.Enabled; fresh->Value=copy.Value; fresh->Hash=copy.Hash; Copy_Object_Key_Record_Entry(&fresh->Key,&copy.Key);
 ++list->Size; auto* previous=head->Prev; fresh->Prev=previous; fresh->Next=head; head->Prev=fresh; previous->Next=fresh;
 Clear_Object_Key_Record(&copy.Key); Clear_Object_Key_Record(&temporary);
}
REIMPL_REPLACE(0x1403a78b0,leaf::Set_Ability_State_WC);
void Track_Space_Ship_WC(void* self,void* raw) {
 if(!raw) return; auto* object=static_cast<Build_Object_WC*>(raw); if(object->Flags&0xc0) return;
 if(!static_cast<Ship_Type_WC*>(GameObject_Get_Effective_Type_OV(raw))->Track) return;
 game_stl::String name; Construct_Object_Key_TZ(&name,raw); std::uint32_t key=0xffffffff; auto* conversion=*reinterpret_cast<Enum_WC**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));
 // signature from call site 0x1406b9bc7: rcx conversion, rdx string, r8 output; AL result.
 if(!(*reinterpret_cast<bool(***)(void*,void*,std::uint32_t*)>(conversion))[4](conversion,&name,&key)) { conversion=*reinterpret_cast<Enum_WC**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token)); key=static_cast<std::uint32_t>(conversion->Count)+1; Register_Enum_Name_VU(conversion,static_cast<std::int32_t>(key),&name); }
 auto* s=static_cast<Ship_Owner_WC*>(self); auto& bucket=s->Buckets[Integer_Hash_WC(key)&s->Mask]; auto* node=bucket.Last;
 bool found=false;
 if(node!=s->Head) {
  while(node->Key>static_cast<std::int32_t>(key)) { if(node==bucket.First) goto missing; node=node->Prev; }
  if(node->Key>=static_cast<std::int32_t>(key)) { if(!node) node=s->Head; found=node!=s->Head; }
 }
missing:
 if(!found) {
  void* evaluator=Create_Space_Ship_Evaluator_OT(self,raw); Insert_Perception_Value_QQ(self,key,evaluator);
  Attach_Signal_If_Present_QP(statics::Signal_Generator(),reinterpret_cast<Object_WC*>(raw)->Signal_Source,s->Listener,0x10);
  auto* target=static_cast<Lua_Value_WC*>(reimpl::original<void*(*)(void*,void*)>(0x140724c40)(self,raw));
  if(target) {
   Retain_WC(target);
   if(s->Values.Last==s->Values.End) Insert_Reference_SV(&s->Values,s->Values.Last,&target);
   else { *s->Values.Last=target; Retain_WC(target); ++s->Values.Last; }
   Release_WC(target);
   // signature from call site 0x1406b9d3f: rcx pending, edx=1; result ignored.
   if(s->Pending) reinterpret_cast<void(*)(void*,std::uint32_t)>(s->Pending->Vtable[1])(s->Pending,1);
   s->Pending=nullptr;
  }
 }
 game_stl::Tidy(&name);
}
REIMPL_REPLACE(0x1406b9b60,leaf::Track_Space_Ship_WC);
}

#include "game/leaf/leaf_be/leaf_api_be.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_oo/leaf_api_oo.hpp"
#include "game/leaf/leaf_mp/leaf_api_mp.hpp"
#include "game/leaf/leaf_cq/leaf_api_cq.hpp"
#include "game/leaf/leaf_iu/leaf_api_iu.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_vl/leaf_api_vl.hpp"
#include "game/leaf/leaf_p/leaf_api_p.hpp"
namespace {
struct Production_Player_WC {
 std::uint8_t Pad0[0x4c];
 std::int32_t Id;
 std::uint8_t Pad50[0x12];
 std::uint8_t Budget_Restricted;
 std::uint8_t Pad63[0x5];
 void* Faction;
 float Budget;
 std::uint8_t Pad74[0x10];
 std::int32_t Tech;
 std::int32_t Level;
};
static_assert(offsetof(Production_Player_WC,Id)==0x4c);
static_assert(offsetof(Production_Player_WC,Budget_Restricted)==0x62);
static_assert(offsetof(Production_Player_WC,Faction)==0x68);
static_assert(offsetof(Production_Player_WC,Budget)==0x70);
static_assert(offsetof(Production_Player_WC,Tech)==0x84);
static_assert(offsetof(Production_Player_WC,Level)==0x88);
struct Production_Type_WC {
 std::uint8_t Pad0[0x14];
 std::uint8_t Allowed;
 std::uint8_t Pad15[0xc];
 std::uint8_t Disabled;
 std::uint8_t Pad22[0x7];
 std::uint8_t Flag29;
 std::uint8_t Flag2a;
 std::uint8_t Pad2b[0x96];
 std::uint8_t Requires_Unlock;
 std::uint8_t Padc2[0x1];
 std::uint8_t Requires_Parent;
 std::uint8_t Padc4[0x7a8];
 std::int32_t Production;
 std::uint8_t Pad870[0xc];
 std::int32_t Build_Limit;
 std::int32_t Total_Limit;
 std::uint8_t Pad884[0x4];
 std::int32_t Dependency_Limit;
 std::uint8_t Pad88c[0x8];
 std::int32_t Required_Level;
 std::uint8_t Pad898[0x4];
 std::int32_t Required_Tech;
 std::uint32_t Required_Production;
 std::uint8_t Pad8a4[0x668];
 std::uint32_t Space_Level;
 std::uint32_t Ground_Level;
 std::uint8_t Padf14[0xc];
 struct Requirement_WC* Requirements;
 std::uint8_t Padf28[0x28];
 std::uint8_t Faction_List[0x10];
 std::int32_t Faction_Count;
};
static_assert(offsetof(Production_Type_WC,Allowed)==0x14);
static_assert(offsetof(Production_Type_WC,Disabled)==0x21);
static_assert(offsetof(Production_Type_WC,Flag29)==0x29);
static_assert(offsetof(Production_Type_WC,Flag2a)==0x2a);
static_assert(offsetof(Production_Type_WC,Requires_Unlock)==0xc1);
static_assert(offsetof(Production_Type_WC,Requires_Parent)==0xc3);
static_assert(offsetof(Production_Type_WC,Production)==0x86c);
static_assert(offsetof(Production_Type_WC,Build_Limit)==0x87c);
static_assert(offsetof(Production_Type_WC,Total_Limit)==0x880);
static_assert(offsetof(Production_Type_WC,Dependency_Limit)==0x888);
static_assert(offsetof(Production_Type_WC,Required_Level)==0x894);
static_assert(offsetof(Production_Type_WC,Required_Tech)==0x89c);
static_assert(offsetof(Production_Type_WC,Required_Production)==0x8a0);
static_assert(offsetof(Production_Type_WC,Space_Level)==0xf0c);
static_assert(offsetof(Production_Type_WC,Ground_Level)==0xf10);
static_assert(offsetof(Production_Type_WC,Requirements)==0xf20);
static_assert(offsetof(Production_Type_WC,Faction_List)==0xf50);
static_assert(offsetof(Production_Type_WC,Faction_Count)==0xf60);
struct Requirement_WC {
 std::uint64_t Key;
 std::uint64_t Value;
};
static_assert(offsetof(Requirement_WC,Key)==0x0);
static_assert(offsetof(Requirement_WC,Value)==0x8);
struct Production_Object_WC {
 void** Vtable;
 std::uint8_t Pad8[0x50];
 std::int32_t Owner;
 std::uint8_t Pad5c[0x5c];
 void* Data;
 void* State;
 std::uint8_t Padc8[0x1d0];
 void* Type;
 std::uint8_t Pad2a0[0x98];
 std::int8_t Production_Id;
 std::uint8_t Pad339[0x67];
 std::uint8_t Flags;
};
static_assert(offsetof(Production_Object_WC,Vtable)==0x0);
static_assert(offsetof(Production_Object_WC,Owner)==0x58);
static_assert(offsetof(Production_Object_WC,Data)==0xb8);
static_assert(offsetof(Production_Object_WC,State)==0xc0);
static_assert(offsetof(Production_Object_WC,Type)==0x298);
static_assert(offsetof(Production_Object_WC,Production_Id)==0x338);
static_assert(offsetof(Production_Object_WC,Flags)==0x3a0);
struct Owner_Ids_WC {
 std::uint8_t Pad0[0x4];
 std::int32_t Owner;
 std::uint8_t Pad8[0x4];
 std::int32_t Original_Owner;
};
static_assert(offsetof(Owner_Ids_WC,Owner)==0x4);
static_assert(offsetof(Owner_Ids_WC,Original_Owner)==0xc);
struct Production_Members_WC {
 std::uint8_t Pad0[0xc8];
 Production_Object_WC** Data;
 std::int32_t Count;
};
static_assert(offsetof(Production_Members_WC,Data)==0xc8);
static_assert(offsetof(Production_Members_WC,Count)==0xd0);
struct Production_State_WC {
 std::uint8_t Pad0[0x94];
 std::uint8_t Active;
};
static_assert(offsetof(Production_State_WC,Active)==0x94);

bool Type_Bit_WC(void* type,std::int32_t bit) { return leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(type),bit,-1); }
std::int32_t Production_Count_WC(std::uintptr_t address,void* behavior,void* object) {
 if(address==0x1403f9520)return static_cast<std::int32_t>(tiny::Get_Dword_Through_Second<0xb8,0x13c>(behavior,object));
 if(address==0x1403f8aa0)return static_cast<std::int32_t>(tiny::Get_Dword_Through_Second<0xb8,0x130>(behavior,object));
 if(address==0x1403f8b30)return static_cast<std::int32_t>(tiny::Get_Dword_Through_Second<0xb8,0x148>(behavior,object));
 if(address==0x140372740 || address==0x140372760 || address==0x140372780)
  return reimpl::original<std::int32_t(*)(const std::uint8_t*,const std::uint8_t*)>(address)(static_cast<const std::uint8_t*>(behavior),static_cast<const std::uint8_t*>(object));
 return reimpl::original<std::int32_t(*)(void*,void*)>(address)(behavior,object);
}
}
namespace leaf {
bool Can_Produce_Type_WC(void* self,void* raw_type,void* raw_object,std::uint8_t check_budget,std::uintptr_t,int* failure,std::uint64_t* detail) {
 auto* player=static_cast<Production_Player_WC*>(self); auto* type=static_cast<Production_Type_WC*>(raw_type); auto* object=static_cast<Production_Object_WC*>(raw_object);
 std::uint64_t limit_detail=0;
 if(failure) *failure=0;
 if(!type || !object || object->Production_Id==-1 || type->Disabled==1) return false;
 if(!List_Contains_Pointer(type,player->Faction)) return false;
 auto cost=static_cast<std::int32_t>(Get_Type_Cost_VS(type,object)); if(cost<=0) return false;
 if(Slot2_Child_Or_Scaled_890(type,object)<0.0f || Type_Bit_WC(type,0x5b)) return false;
 if((type->Production<=0 || (!type->Space_Level && !Type_Bit_WC(type,0x5f))) && !Player_Is_Ready(type)) return false;
 if(check_budget==1 && _mm_cvttss_si32(_mm_set_ss(player->Budget))<cost && player->Budget_Restricted && !engine::config::Current_Production_Configuration().Pay_As_You_Go) return false;
 if(type->Required_Level && (player->Tech!=type->Required_Tech || type->Required_Level>player->Level)) return false;
 if(statics::Contains_Pointer<0x1c8,0x1d0>(self,type)) return false;
 if(type->Requires_Unlock==1 && !statics::Contains_Pointer<0x1b0,0x1b8>(self,type)) { if(failure) *failure=7; return false; }
 auto owner=static_cast<Owner_Ids_WC*>(Get_Cached_Owner_Value_KR(object))->Owner;
 auto* ids=static_cast<Owner_Ids_WC*>(Get_Cached_Owner_Value_KR(object));
 if(owner!=player->Id || ids->Original_Owner!=owner || type->Flag2a || type->Flag29 || Type_Bit_WC(type,5)==1) return false;
 if(Flags_Mask_Test_Or_Call_810(object->Type,type)==1) { if(failure) { *failure=8; *detail=limit_detail; } return false; }
 // signature from call sites 0x1402806e9/724: rcx object and edx kind, rax pointer.
 void* production=reinterpret_cast<void*(*)(void*,std::uint32_t)>(object->Vtable[2])(object,3);
 if(production && Player_Is_Ready(type)==1) { auto id=Production_Count_WC(0x1403f9520,production,object); if(id!=-1 && id!=owner) return false; }
 void* queue=reinterpret_cast<void*(*)(void*,std::uint32_t)>(object->Vtable[2])(object,6);
 std::int32_t failed=0;
 if(!Evaluate_Conditions_KR(type,object,&failed)) { if(failure) { *failure=4; *detail=type->Requirements[failed].Value; } return false; }
 void* missing=nullptr;
 if(!Check_Required_Object_Types_OO(self,object,type,&missing)) { if(failure) { *failure=4; *detail=reinterpret_cast<std::uint64_t>(missing); } return false; }
 if(player->Tech<type->Required_Tech) { if(failure) { *failure=1; *detail=static_cast<std::uint32_t>(type->Required_Tech); } return false; }
 if(type->Space_Level>static_cast<std::uint32_t>(Production_Count_WC(0x1403f8aa0,production,object))) { if(failure) { *failure=2; *detail=type->Space_Level; } return false; }
 if(type->Ground_Level>static_cast<std::uint32_t>(Production_Count_WC(0x1403f8b30,production,object))) { if(failure) { *failure=3; *detail=type->Ground_Level; } return false; }
 if(Type_Bit_WC(type,0x5f)) {
  auto count=Production_Count_WC(0x1403f8af0,production,object); count+=Count_Production_Flag_CQ(queue,object,0x5f);
  if(count>=Production_Count_WC(0x140372740,object->Type,object)) return false;
 } else if(Type_Bit_WC(type,0x60)) {
  auto count=Production_Count_WC(0x1403f8b10,production,object); count+=Count_Production_Flag_CQ(queue,object,0x60);
  if(count>=Production_Count_WC(0x140372760,object->Type,object)) return false;
 }
 if(type->Faction_Count>0 && !Pair_List_Contains_Key(type->Faction_List,object->Type)) { if(failure) *failure=5; return false; }
 if(Type_Bit_WC(type,0x5c)==1) {
  auto level=Next_Space_Production_Level_MP(production,object); if(type->Required_Production!=level) return false;
  if(level>static_cast<std::uint32_t>(Production_Count_WC(0x140372780,object->Type,object))) return false;
  auto* members=static_cast<Production_Members_WC*>(object->Data);
  if(members && reinterpret_cast<std::uintptr_t>(members)!=~std::uintptr_t{0xbf}) {
   for(std::int32_t i=0;i<members->Count;++i) {
    auto* member=members->Data[i];
    if(member && member->State && member->Owner!=owner && !(member->Flags&2) && !Get_Object_Gate(member) && static_cast<Production_State_WC*>(member->State)->Active) { if(failure) *failure=10; return false; }
   }
  }
 }
 if(Type_Bit_WC(type,0x5b)==1) { auto level=Next_Ground_Production_Level_MP(production,object); if(type->Required_Production!=level || level>Capped_Value_92c_Or_Delegate_Entry(object->Type,object)) return false; }
 auto build_count=[&] {
  auto count=reimpl::original<std::int32_t(*)(void*,void*,std::uint64_t)>(0x1403f94f0)(production,object,reinterpret_cast<std::uint64_t>(type));
  return count+reimpl::original<std::int32_t(*)(void*,void*,std::uint64_t)>(0x140401ac0)(queue,object,reinterpret_cast<std::uint64_t>(type));
 };
 if(Type_Bit_WC(type,0x5f)==1 && type->Build_Limit>=0 && build_count()>=type->Build_Limit) { if(failure) *failure=6; return false; }
 if(Type_Bit_WC(type,0x60)==1) {
  if(type->Build_Limit>=0 && build_count()>=type->Build_Limit) { if(failure) *failure=6; return false; }
  if(Production_Count_WC(0x1403f8b30,production,object)<=0) return false;
 }
 auto dependencies=type->Dependency_Limit; if(!dependencies) return false;
 if(dependencies>=1 && static_cast<std::int32_t>(Count_Type_Dependencies_VL(self,type,0))>=dependencies) return false;
 auto limit=type->Total_Limit; limit_detail=static_cast<std::uint64_t>(static_cast<std::int64_t>(limit)); if(!limit) return false;
 if(limit>=1) {
  auto count=Count_Type_Objects_VS(self,type,0); count+=static_cast<std::int32_t>(Count_Player_Groups_OK(self,type,0));
  if(count>=limit) { if(failure) { *failure=6; *detail=limit_detail; } return false; }
 }
 if(!(Flag_B9_Or_Linked_2C8_Entry(object->Type,object)&0xff)) {
  if((Type_Bit_WC(type,0x5b) || Type_Bit_WC(type,0x5d) || Type_Bit_WC(type,0x5f)) && !type->Allowed) return false;
 }
 if(object->Data && type->Requires_Parent && !reimpl::original<bool(*)(void*,void*)>(0x1404b83d0)(object->Data,type)) return false;
 return true;
}
REIMPL_REPLACE(0x1402804d0,leaf::Can_Produce_Type_WC);
}

namespace {
struct Formation_WC { game_stl::Vector<void*> Objects; std::uint8_t Pad18[0x238]; float Extent[2]; };
static_assert(offsetof(Formation_WC,Extent)==0x250);
struct Target_Holder_WC { std::uint8_t Pad[0x28]; Build_Object_WC* Target; };
static_assert(offsetof(Target_Holder_WC,Target)==0x28);
struct Collision_Type_WC { std::uint8_t Pad[0x169c]; std::uint32_t Kind; };
static_assert(offsetof(Collision_Type_WC,Kind)==0x169c);
struct Collision_Object_WC { void** Vtable; std::uint8_t Pad08[0x48]; std::int32_t Id; std::uint8_t Pad54[0x244]; Collision_Type_WC* Type; };
static_assert(offsetof(Collision_Object_WC,Id)==0x50);
static_assert(offsetof(Collision_Object_WC,Type)==0x298);
struct Rect_Node_WC { Rect_Node_WC* Next; Rect_Node_WC* Prev; std::int32_t Key; Rotated_Bounds_WC Rect; };
static_assert(offsetof(Rect_Node_WC,Key)==0x10);
static_assert(offsetof(Rect_Node_WC,Rect)==0x14);
struct Rect_Record_WC { std::int32_t Key; Rotated_Bounds_WC Rect; };
static_assert(offsetof(Rect_Record_WC,Rect)==4);
struct Registry_Game_WC { void** Vtable; std::uint8_t Pad08[0x10]; void* Registry; };
static_assert(offsetof(Registry_Game_WC,Registry)==0x18);
}
namespace leaf {
bool Formation_Position_Is_Clear_WC(void* self,const float* point,void* holder,void* excluded,void* output) {
 auto* formation=static_cast<Formation_WC*>(self);
 auto* target=static_cast<Target_Holder_WC*>(holder);
 auto* omit=static_cast<game_stl::Vector<void*>*>(excluded);
 auto* out=static_cast<Rotated_Bounds_WC*>(output);
 const float margin=*engine::config::Game_Constants_Field<float,0x14f0>();
 auto manager=[] { return foundation::Get_Movement_Class_Manager(); };
 auto key=leaf::Movement_Best_Selected_Mask_JR(manager(),self);
 auto mask=Find_I32_Value_By_Key_JL(manager(),key);
 if(!Grid_Cell_Is_Allowed_UQ(&engine::modes::Collision_Grid(),nullptr,point,mask)) return false;
 float centroid[3]={};
 auto* nearest=static_cast<Build_Object_WC*>(Nearest_Eligible_To_Centroid_PZ(self,centroid));
 if(!nearest || !reimpl::original<bool(*)(void*,const float*,const float*,std::uintptr_t,std::int32_t)>(0x14050ee10)(&engine::modes::Collision_Grid(),nearest->Position,point,key,0)) return false;
 float distance=0;
 auto* paths=engine::modes::Land_Pathfinder();
 if(!reimpl::original<bool(*)(void*,const float*,const float*,std::int32_t,float*)>(0x1405a4c10)(paths,point,target->Target->Position,static_cast<std::int32_t>(key),&distance)) return false;
 auto* game=*engine::modes::Manager_Field<Registry_Game_WC*,0x38>();
 // signature from call site 0x14043a177: rcx only, rax pointer.
 auto* spatial=reinterpret_cast<void*(*)(void*)>(game->Vtable[0x238/8])(game);
 if(!spatial) return false;
 float dx=target->Target->Position[0]-point[0],dy=target->Target->Position[1]-point[1];
 float length=foundation::Square_Root(dy*dy+dx*dx);
 if(length>0.0f) { float inverse=1.0f/length; dx*=inverse; dy*=inverse; }
 *out={{dx,dy,-dy,dx},{point[0],point[1]},{formation->Extent[0],formation->Extent[1]}};
 auto count=[&] { return static_cast<std::uint32_t>(formation->Objects.Last-formation->Objects.First); };
 auto object_at=[&](std::uint32_t i) { return static_cast<Collision_Object_WC*>(reimpl::original<void*(*)(void*,std::uint32_t)>(0x14041b480)(self,i)); };
 // signatures from call sites 0x14043a2db/2e9 and 0x14043a560/592/5a8:
 // slot 2: rcx object, edx=1, pointer result; slot 0x230: rcx only, AL;
 // slot 0x1c0: rcx receiver, edx=0, AL. Vtable registers are scratch.
 auto special=[](void* behavior) { return (*reinterpret_cast<bool(***)(void*)>(behavior))[0x230/8](behavior); };
 bool all_five_six=true,all_nine=true,all_special=true;
 for(std::uint32_t i=0;i<count();++i) if(auto* object=object_at(i)) {
  if(object->Type->Kind-5u>1u) all_five_six=false;
  if(object->Type->Kind!=9) all_nine=false;
  // At 0x14043a2db r8d holds Kind and r9 holds object; preserve both.
  void* behavior=reinterpret_cast<void*(*)(void*,std::uint32_t,std::uint32_t,void*)>(object->Vtable[2])(object,1,object->Type->Kind,object);
  if(!behavior || !special(behavior)) all_special=false;
 }
 Map_WC map; Initialize_Map_WC(map,0x38,true);
 for(std::uint32_t i=0;i<count();++i) if(auto* object=object_at(i)) {
  std::uint32_t triple[3]={};
  if(reimpl::original<bool(*)(void*,const void*,std::uint32_t*)>(0x14041a8d0)(self,object,triple)) {
   float offsets[3]; std::memcpy(offsets,triple,sizeof(offsets));
   Rotated_Bounds_WC bounds; Copy_Oriented_Rect_BV(&bounds,out);
   bounds.Center[0]=(bounds.Center[0]+bounds.Axes[0]*offsets[0])+bounds.Axes[2]*offsets[1];
   bounds.Center[1]=(bounds.Center[1]+bounds.Axes[1]*offsets[0])+bounds.Axes[3]*offsets[1];
   collision::Collision_Object_Dimensions(object,&bounds.Extent[0],&bounds.Extent[1]);
   bounds.Extent[0]+=*engine::config::Game_Constants_Field<float,0x14ec>(); bounds.Extent[1]+=*engine::config::Game_Constants_Field<float,0x14ec>();
   Rect_Record_WC record; record.Key=object->Id; Copy_Oriented_Rect_BV(&record.Rect,&bounds);
   std::uint8_t insertion[0x20]; Insert_Integer_Rect_NZ(&map,insertion,&record);
  }
 }
 game_stl::Vector<std::uint32_t> ids={};
 Rotated_Bounds_WC query; Copy_Oriented_Rect_BV(&query,out); query.Extent[0]+=margin; query.Extent[1]+=margin;
 Find_Type16_Spatial_Ids_VR(spatial,&query,&ids);
 float area=0;
 for(std::uint64_t i=0;i<static_cast<std::uint64_t>(ids.Last-ids.First);++i) {
  game=*engine::modes::Manager_Field<Registry_Game_WC*,0x38>();
  auto* candidate=static_cast<Collision_Object_WC*>(::collision::Find_Object_By_Id(game->Registry,ids.First[i]));
  if(!candidate || candidate==reinterpret_cast<Collision_Object_WC*>(target->Target)) continue;
  bool omitted=false; for(auto** p=omit->First;p!=omit->Last;++p) if(*p==candidate) { omitted=true; break; }
  if(omitted) continue;
  void* behavior=Object_Behavior_WC(candidate,1);
  if(behavior) {
   if(!all_special && (all_five_six || all_nine) && candidate->Type->Kind==5 && !special(behavior)) continue;
   if((*reinterpret_cast<bool(***)(void*,std::uint32_t)>(behavior))[0x1c0/8](behavior,0)) continue;
  }
  Rotated_Bounds_WC bounds; collision::Initialize_Collision_Bounds(&bounds); Get_Movement_Bounds_MY(candidate,&bounds);
  bounds.Extent[0]+=*engine::config::Game_Constants_Field<float,0x14ec>(); bounds.Extent[1]+=*engine::config::Game_Constants_Field<float,0x14ec>();
  bool compatible=true;
  for(std::uint32_t j=0;j<count();++j) if(auto* object=object_at(j)) {
   auto bucket=(Integer_Hash_WC(static_cast<std::uint32_t>(object->Id))&map.Mask)*2;
   auto* node=reinterpret_cast<Rect_Node_WC*>(map.Buckets.First[bucket+1]);
   auto* head=reinterpret_cast<Rect_Node_WC*>(map.Head);
   if(node==head) continue;
   while(node->Key>object->Id) {
    if(node==reinterpret_cast<Rect_Node_WC*>(map.Buckets.First[bucket])) { node=head; break; }
    node=node->Prev;
   }
   if(node==head || node->Key<object->Id) continue;
   Rotated_Bounds_WC rect; Copy_Oriented_Rect_BV(&rect,&node->Rect);
   if(reimpl::original<bool(*)(void*,void*)>(0x14020d690)(&rect,&bounds) && !reimpl::original<bool(*)(void*,void*)>(0x1405c8900)(object,candidate)) compatible=false;
  }
  if(count()!=0 && !compatible) area+=bounds.Extent[1]*bounds.Extent[0];
 }
 const bool result=area<(out->Extent[1]*out->Extent[0])*0.15f;
 game_stl::Free_Storage(&ids);
 reimpl::original<void(*)(void*)>(0x140325eb0)(&map);
 return result;
}
REIMPL_REPLACE(0x14043a070,leaf::Formation_Position_Is_Clear_WC);
}

namespace engine::ai {
bool Galactic_Player_Callback_669ca0(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Matching_Income_WC(p,in,const_cast<double*>(out)))!=0;}
}
