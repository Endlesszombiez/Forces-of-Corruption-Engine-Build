#include "game/modes/terrain_grid.hpp"
#include "game/foundation/last_formation_order.hpp"
#include "game/lua/script/wrapped_object_value.hpp"
#include "game/leaf/leaf_ge/membership_bridge.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/players/credit_queues.hpp"
#include "game/render/postprocess_pending.hpp"
#include "game/render/postprocess_resources.hpp"
#include "game/leaf/leaf_hz/leaf_api_hz.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/maps/catalog.hpp"
#include "game/ai/perceptual_wrappers.hpp"
#include <memory>
#include "game/foundation/string_helpers.hpp"
#include "game/ai/personality_manager.hpp"
#include "game/xml/document.hpp"
#include "game/ai/perception_runtime.hpp"
#include "game/foundation/movement_classes.hpp"
#include "game/ui/ime_editbox.hpp"
#include "game/factions/record_runtime.hpp"
#include "game/config/game_constants.hpp"
#include "game/camera/tactical_runtime.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/gameobject/type_lifetime.hpp"
#include <cstring>
#include "game/foundation/enum_conversion.hpp"
#include "game/ui/targeting_hud.hpp"
#include "game/lua/script/debugger_state.hpp"
#include "game/config/modal.hpp"
#include "game/localization/database.hpp"
#include "game/players/player_lifetime.hpp"
#include "game/modes/action_settings.hpp"
#include "game/config/perception.hpp"
#include "game/config/production.hpp"
#include "game/lua/script/result_pool.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/config/damage.hpp"
#include "game/render/model_asset_names.hpp"
#include "game/config/perception.hpp"
#include "game/modes/manager.hpp"
#include "game/config/multiplayer.hpp"
#include "game/text/startup_fonts.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/integer_parsing.hpp"
#include "game/foundation/string_case.hpp"
#include "game/io/content.hpp"
#include "game/io/archive_manager.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_ai/leaf_api_ai.hpp"
#include "game/leaf/leaf_kk/leaf_api_kk.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_un/leaf_api_un.hpp"
#include "game/io/file_class.hpp"
#include "game/ability/perceptual_evaluator.hpp"
#include "leaf_api_uq.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_uk/leaf_api_uk.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_op/leaf_api_op.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_av/leaf_api_av.hpp"
#include <cstddef>
#include <cstring>
#include <intrin.h>

std::int64_t Name_Hash_Schrage(std::uint64_t,const std::string*);
namespace {
// Original names unknown. Fields follow the loads/stores at the assigned addresses.
struct List_Node_UQ { List_Node_UQ* Next; List_Node_UQ* Prev; void* Value; };
static_assert(offsetof(List_Node_UQ, Next)==0);
static_assert(offsetof(List_Node_UQ, Prev)==8);
static_assert(offsetof(List_Node_UQ, Value)==0x10);
static_assert(sizeof(List_Node_UQ)==0x18);
struct Listener_List_UQ { void* Vtable; List_Node_UQ* Head; std::uint64_t Size; };
static_assert(offsetof(Listener_List_UQ, Head)==8);
static_assert(offsetof(Listener_List_UQ, Size)==0x10);
struct Named_Action_UQ { std::uint8_t Pad[0x128]; game_stl::String Name; std::uint32_t Kind; std::uint32_t Pad14c; game_stl::String Text; };
static_assert(offsetof(Named_Action_UQ,Name)==0x128);
static_assert(offsetof(Named_Action_UQ,Kind)==0x148);
static_assert(offsetof(Named_Action_UQ,Text)==0x150);
struct Name_Index_UQ { std::uint8_t Pad[0x28]; void* Source; std::uint32_t Pad30; std::int32_t Index; };
static_assert(offsetof(Name_Index_UQ,Source)==0x28);
static_assert(offsetof(Name_Index_UQ,Index)==0x34);
struct Currency_UQ { std::uint8_t Pad[0x58]; std::int32_t Amount; };
static_assert(offsetof(Currency_UQ,Amount)==0x58);
struct Active_UQ { std::uint8_t Pad[0x98]; std::uint8_t Enabled; };
static_assert(offsetof(Active_UQ,Enabled)==0x98);
struct Amount_UQ { std::uint8_t Pad[0x70]; float Amount; };
static_assert(offsetof(Amount_UQ,Amount)==0x70);
struct Child_UQ { std::uint8_t Pad[0x38]; std::uint8_t Signal_Base[0x70]; void* Movement; };
static_assert(offsetof(Child_UQ,Signal_Base)==0x38);
static_assert(offsetof(Child_UQ,Movement)==0xa8);
struct Child_Holder_UQ { std::uint8_t Pad[0x28]; Child_UQ* Child; };
static_assert(offsetof(Child_Holder_UQ,Child)==0x28);
struct Movement_UQ { std::uint8_t Pad[0x2a8]; std::int32_t State; };
static_assert(offsetof(Movement_UQ,State)==0x2a8);
struct Node_Pair_UQ { std::uint8_t Pad[0x10]; void* Left; void* Right; std::uint64_t Tail; };
static_assert(offsetof(Node_Pair_UQ,Left)==0x10);
static_assert(offsetof(Node_Pair_UQ,Right)==0x18);
struct Tree_Owner_UQ { game_stl::Vector<void*> Entries; Node_Pair_UQ* Root; };
static_assert(offsetof(Tree_Owner_UQ,Entries)==0);
static_assert(offsetof(Tree_Owner_UQ,Root)==0x18);
}
namespace leaf {
void Reset_Game_Constants_Forward_UQ(void* self) { Reset_Game_Constants_UK(self); }
REIMPL_REPLACE(0x1402cb520,leaf::Reset_Game_Constants_Forward_UQ);

std::uintptr_t Shutdown_And_Delete_Packet_UQ(void*,void* object) {
    if (!object) return 0;
    Shutdown_Packet_Handler_TY(object);
    // Signature from call site 140208ab0: rcx object, edx deleting flags; slot 0.
    using Fn=std::uintptr_t(*)(void*,std::uint32_t);
    return (*static_cast<Fn**>(object))[0](object,1);
}
REIMPL_REPLACE(0x140208a90,leaf::Shutdown_And_Delete_Packet_UQ);

void Update_Listener_List_UQ(void* self,std::int32_t tick) {
    Match_Proximity_Rules_TX(self,tick);
    auto* list=static_cast<Listener_List_UQ*>(self);
    for (auto* node=list->Head->Next;node!=list->Head;) {
        auto* next=node->Next;
        if (!node->Value) {
            node->Prev->Next=next;
            node->Next->Prev=node->Prev;
            --list->Size;
            game_stl::Game_Delete(node,0x18);
        } else {
            // Signature from call site 14056ce86: rcx receiver and edx tick; r8 is vtable scratch. Slot 2.
            using Fn=void(*)(void*,std::int32_t);
            (*static_cast<Fn**>(node->Value))[2](node->Value,tick);
        }
        node=next;
    }
}
REIMPL_REPLACE(0x14056ce20,leaf::Update_Listener_List_UQ);

void Resolve_Name_Index_UQ(void* self) {
    auto* object=static_cast<Name_Index_UQ*>(self);
    game_stl::String name;
    Construct_Object_Key_TZ(&name,object->Source);
    void* table=*reinterpret_cast<void**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));
    // Signature from call site 140724b3a: rcx table, rdx name, r8 output index. Slot 4.
    using Fn=void(*)(void*,const game_stl::String*,std::int32_t*);
    (*static_cast<Fn**>(table))[4](table,&name,&object->Index);
    if(name.Capacity>=16) game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
}
REIMPL_REPLACE(0x140724b10,leaf::Resolve_Name_Index_UQ);

void Post_GUI_Item_Clicked_UQ(void* self,const char* name) {
    if(!name) return;
    char copy[0x100];
    std::strcpy(copy,name);
    // The original leaves rdx = name for the %s.
    Log_Format_JL("TUTORIAL - GUI item clicked on %s\015\012",name);
    Dispatch_Or_Queue_Story_Event_TY(self,0x1d,nullptr,copy,nullptr);
}
REIMPL_REPLACE(0x14032e9b0,leaf::Post_GUI_Item_Clicked_UQ);

void Refresh_Currency_UQ(void* self) {
    auto* state=*engine::modes::Manager_Field<Active_UQ*,0x38>();
    if(!state || !state->Enabled) return;
    auto* current=static_cast<Amount_UQ*>(Current_Pointer(::players::Primary_Field<void>()));
    const auto amount=_mm_cvtt_ss2si(_mm_set_ss(current->Amount));
    static_cast<Currency_UQ*>(self)->Amount=amount;
    Set_Currency_Component_Text_TZ(engine::ui::Command_Bar_At<void,0x140b27f60>(),amount);
}
REIMPL_REPLACE(0x14003c990,leaf::Refresh_Currency_UQ);

void Set_Named_Action_UQ(void* self,const char* name,std::uint32_t kind,const void* text) {
    auto* action=static_cast<Named_Action_UQ*>(self);
    if(name) Assign_String_TA(&action->Name,name,std::strlen(name));
    else Resize_String_UA(&action->Name,0,0);
    action->Kind=kind;
    const auto* source=static_cast<const game_stl::String*>(text);
    if(source && source->Size) {
        if(&action->Text!=source) Assign_String_TA(&action->Text,source->c_str(),source->Size);
    } else Resize_String_UA(&action->Text,0,0);
    // No direct callers or pointer xrefs (xref.py); no defined result on the self-copy path.
}
REIMPL_REPLACE(0x14044aa30,leaf::Set_Named_Action_UQ);

void Stop_Child_Movement_UQ(void* self) {
    auto* owner=static_cast<Child_Holder_UQ*>(self);
    Refresh_Object_Then_Forward(owner->Child);
    auto* child=owner->Child;
    Dispatch_Optional_Signal_UB(statics::Signal_Generator(),child ? child->Signal_Base : nullptr,11,0);
    GameObject_Stop_Locomotor_OP(owner->Child);
    if(auto* movement=static_cast<Movement_UQ*>(owner->Child->Movement)) movement->State=3;
}
REIMPL_REPLACE(0x140635fc0,leaf::Stop_Child_Movement_UQ);

void Clear_Node_Tree_And_Entries_UQ(void* self) {
    auto* owner=static_cast<Tree_Owner_UQ*>(self);
    if(auto* root=owner->Root) {
        if(root->Left) Destroy_Node_Tree(root->Left,1);
        if(root->Right) Destroy_Node_Tree(root->Right,1);
        game_stl::Game_Delete(root,0x28);
        owner->Root=nullptr;
    }
    for(std::uint32_t i=0;i<owner->Entries.size();++i) {
        if(owner->Entries.First[i]) game_stl::Game_Delete(owner->Entries.First[i],0x5c);
    }
    Resize_Qwords_Zero_TY(self,0);
}
REIMPL_REPLACE(0x1406b1a10,leaf::Clear_Node_Tree_And_Entries_UQ);
}

#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
namespace {
// Named-object hash table: hasher +8, list +0x10, bucket vector +0x20, mask +0x38.
struct Name_Node_UQ { Name_Node_UQ* Next; Name_Node_UQ* Prev; game_stl::String Name; void* Value; };
static_assert(offsetof(Name_Node_UQ,Next)==0);
static_assert(offsetof(Name_Node_UQ,Prev)==8);
static_assert(offsetof(Name_Node_UQ,Name)==0x10);
static_assert(offsetof(Name_Node_UQ,Value)==0x30);
struct Name_Bucket_UQ { Name_Node_UQ* First; Name_Node_UQ* Last; };
static_assert(sizeof(Name_Bucket_UQ)==16);
struct Name_Map_UQ { std::uint64_t Hasher; Name_Node_UQ* Head; std::uint64_t Size; game_stl::Vector<Name_Bucket_UQ> Buckets; std::uint64_t Mask; };
static_assert(offsetof(Name_Map_UQ,Hasher)==0);
static_assert(offsetof(Name_Map_UQ,Head)==8);
static_assert(offsetof(Name_Map_UQ,Size)==0x10);
static_assert(offsetof(Name_Map_UQ,Buckets)==0x18);
static_assert(offsetof(Name_Map_UQ,Mask)==0x30);
struct Name_Map_Owner_UQ { void* Vtable; Name_Map_UQ Map; };
static_assert(offsetof(Name_Map_Owner_UQ,Map)==8);
struct Hash_Result_UQ { void* First; Name_Node_UQ* Found; };
static_assert(offsetof(Hash_Result_UQ,Found)==8);
struct Ref_Vector_UQ { void* Vtable; std::int32_t Count; std::uint32_t Pad; game_stl::Vector<void*> Values; };
static_assert(offsetof(Ref_Vector_UQ,Count)==8);
static_assert(offsetof(Ref_Vector_UQ,Values)==0x10);
struct Ref_Holder_UQ { Ref_Vector_UQ* Value; };
static_assert(offsetof(Ref_Holder_UQ,Value)==0);
struct Named_Type_UQ { std::uint8_t Pad[0xf8]; game_stl::String Name; };
static_assert(offsetof(Named_Type_UQ,Name)==0xf8);
struct Story_Object_UQ { std::uint8_t Pad[0x298]; Named_Type_UQ* Type; std::uint8_t Pad2a0[0x337-0x2a0]; std::uint8_t Type_Flag; };
static_assert(offsetof(Story_Object_UQ,Type)==0x298);
static_assert(offsetof(Story_Object_UQ,Type_Flag)==0x337);
struct Story_Key_UQ { std::uint8_t Pad[0x68]; void* Key; };
static_assert(offsetof(Story_Key_UQ,Key)==0x68);
struct Story_Target_UQ { std::uint8_t Pad[0xa0]; game_stl::String Other; game_stl::String Name; };
static_assert(offsetof(Story_Target_UQ,Other)==0xa0);
static_assert(offsetof(Story_Target_UQ,Name)==0xc0);
struct Build_Type_UQ { std::uint8_t Pad[0xb8]; void* Component; std::uint8_t Gap[0x335-0xc0]; std::uint8_t Component_Flag; };
static_assert(offsetof(Build_Type_UQ,Component)==0xb8);
static_assert(offsetof(Build_Type_UQ,Component_Flag)==0x335);
struct Build_Component_UQ { std::uint8_t Pad[0x354]; std::int32_t Index; };
static_assert(offsetof(Build_Component_UQ,Index)==0x354);
struct Build_Player_UQ { std::uint8_t Pad[0x360]; void* Modes; };
static_assert(offsetof(Build_Player_UQ,Modes)==0x360);
struct Mode_Data_UQ { std::uint8_t Pad[0x38]; void* Types; };
static_assert(offsetof(Mode_Data_UQ,Types)==0x38);
}
namespace leaf {
std::uint32_t Replace_Format_Marker_UQ(void* self,const void* replacement,std::uint32_t index) {
    auto* target=static_cast<game_stl::WString*>(self);
    auto* source=static_cast<const game_stl::WString*>(replacement);
    game_stl::WString marker{};marker.Capacity=7;
    // L"##%d" with the marker index the original passes through in r8d (round 129 fix).
    Format_Wide_String_TZ(&marker,L"##%d",index);
    std::uint64_t position=~std::uint64_t{0};
    if(marker.Size<=target->Size) {
        for(std::uint64_t i=0;i<=target->Size-marker.Size;++i) {
            if(std::memcmp(target->c_str()+i,marker.c_str(),marker.Size*2)==0) {position=i;break;}
        }
    }
    const bool found=position<=target->Size;
    if(found) Replace_Wide_Substring_SO(target,position,marker.Size,source->c_str(),source->Size);
    if(marker.Capacity>=8) game_stl::Deallocate_Bytes(marker.Pointer,(marker.Capacity+1)*2);
    return found?1u:0u;
}
REIMPL_REPLACE(0x140201290,leaf::Replace_Format_Marker_UQ);

void* Find_Localized_Name_UQ(void* self,const void* name,std::uint8_t add_missing) {
    auto* db=static_cast<localization::Database*>(self);
    if(!db->Loaded)return localization::Find_Name_Value(db,{},false);
    const auto& text=*static_cast<const game_stl::String*>(name);
    return localization::Find_Name_Value(db,{text.c_str(),text.Size},add_missing!=0);
}
REIMPL_REPLACE(0x1401fa680,leaf::Find_Localized_Name_UQ);

bool Erase_Named_Object_UQ(void* self,const void* name) {
    auto* owner=static_cast<Name_Map_Owner_UQ*>(self);
    void* key=Uppercase_Thread_String_UB(name);
    using Hash=std::int64_t(*)(std::uint64_t,const std::string*);
    auto hash=Name_Hash_Schrage(reinterpret_cast<std::uint64_t>(&owner->Map),static_cast<const std::string*>(key));
    Hash_Result_UQ result;
    auto* found=static_cast<Hash_Result_UQ*>(Find_String_Hash_Position_KO(&owner->Map,&result,key,hash));
    auto* node=found->Found?found->Found:owner->Map.Head;
    if(node==owner->Map.Head) return false;
    if(node->Value) {
        // Signature from call site 1405e80c3: rcx owner and rdx node value; slot 3.
        using Fn=void(*)(void*,void*);
        (*static_cast<Fn**>(self))[3](self,node->Value);
    }
    hash=Name_Hash_Schrage(reinterpret_cast<std::uint64_t>(&owner->Map),reinterpret_cast<const std::string*>(&node->Name));
    auto& bucket=owner->Map.Buckets.First[static_cast<std::uint64_t>(hash)&owner->Map.Mask];
    if(bucket.Last==node) {
        if(bucket.First==node) bucket.First=bucket.Last=owner->Map.Head;
        else bucket.Last=node->Prev;
    } else if(bucket.First==node) bucket.First=node->Next;
    --owner->Map.Size;
    node->Prev->Next=node->Next;
    node->Next->Prev=node->Prev;
    Free_Named_Object_IZ_Entry(&owner->Map.Head,node);
    return true;
}
REIMPL_REPLACE(0x1405e8060,leaf::Erase_Named_Object_UQ);

void Queue_Sole_Reference_UQ(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
    engine::lua::Queue_Result_Table_Slot(static_cast<void**>(self),pass_r8,pass_r9);(void)pass_rdx;
}
REIMPL_REPLACE(0x14024a4b0,leaf::Queue_Sole_Reference_UQ);

void Post_Reinforcing_Unit_UQ(void* self,void* player,void* object) {
    if(!object) return;
    auto* unit=static_cast<Story_Object_UQ*>(object);
    auto* type=unit->Type;
    if(unit->Type_Flag!=0xff) {
        // Signature from call site 14032a94d: rcx object and edx interface 5. Slot 2.
        using Fn=void*(*)(void*,std::uint32_t);
        void* interface=(*static_cast<Fn**>(object))[2](object,5);
        type=reinterpret_cast<Named_Type_UQ*>(tiny::Get_Qword_Through_Second<0xc8,0x48>(interface,object));
    }
    game_stl::String name;
    Copy_String_Construct(&name,&type->Name);
    Log_Format_JL("STORY - Reinforcing with unit %s\015\012",name.c_str());
    Dispatch_Or_Queue_Story_Event_TY(self,0x16,player,&name,nullptr);
    if(name.Capacity>=16) game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
}
REIMPL_REPLACE(0x14032a910,leaf::Post_Reinforcing_Unit_UQ);

void Post_Object_Key_And_Text_UQ(void* self,void* object) {
    Dispatch_Or_Queue_Story_Event_TY(self,0x2f,nullptr,static_cast<Story_Key_UQ*>(object)->Key,nullptr);
    auto* text=static_cast<game_stl::String*>(self);
    if(!text->Size || object==Current_Pointer(::players::Primary_Field<void>())) return;
    auto* target=static_cast<Story_Target_UQ*>(leaf_c::Item_After_Match(reinterpret_cast<leaf_c::PointerArrayOwner*>(engine::modes::Manager_Field<void,0x0>()),*engine::modes::Manager_Field<void*,0x38>()));
    if(!target) return;
    // Signature from call site 14032f454: rcx target; rdx is vtable scratch. Slot 28 returns eax.
    using Fn=std::uint32_t(*)(void*);
    if((*reinterpret_cast<Fn**>(target))[28](target)!=0) return;
    if(&target->Name!=text) Assign_String_TA(&target->Name,text->c_str(),text->Size);
    Dispatch_Or_Queue_Story_Event_TY(&target->Other,0x32,nullptr,const_cast<char*>(target->Name.c_str()),nullptr);
}
REIMPL_REPLACE(0x14032f3e0,leaf::Post_Object_Key_And_Text_UQ);

void Add_Matching_Type_Weight_UQ(void* self,void* player,void* type,float weight,void* owner) {
    if(!player || !type) return;
    auto* modes=static_cast<Build_Player_UQ*>(player)->Modes;
    if(!modes) return;
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    std::int32_t id=*engine::modes::Manager_Field<std::int32_t,0x1c>();
    if(mode) {
        // Signature from call site 14069cef6: rcx mode only; slot 28 returns eax.
        using Fn=std::int32_t(*)(void*);id=(*static_cast<Fn**>(mode))[28](mode);
    }
    auto* data=static_cast<Mode_Data_UQ*>(Find_Current_Global_Child_ST(modes,id));
    if(!data || !data->Types) return;
    std::int32_t index;
    auto* t=static_cast<Build_Type_UQ*>(type);
    if(t->Component_Flag==0xff) {
        void* table=*reinterpret_cast<void**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));
        using Fn=bool(*)(void*,const void*,std::int32_t*);
        Fn lookup=(*static_cast<Fn**>(table))[4];
        game_stl::String name;
        Construct_Object_Key_TZ(&name,type);
        // Signature from call site 14069cf6c: rcx table, rdx name, r8 index; slot 4.
        bool found=lookup(*reinterpret_cast<void**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token)),&name,&index);
        if(name.Capacity>=16) game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
        if(!found) return;
    } else {
        index=static_cast<Build_Component_UQ*>(t->Component)->Index;
        if(index==-1) return;
    }
    void* match=reinterpret_cast<void*>(engine::ai::Lookup_Perception_Value(data->Types,index));
    if(match) Add_Weight_And_Attach_TZ(self,match,weight,owner);
}
REIMPL_REPLACE(0x14069cea0,leaf::Add_Matching_Type_Weight_UQ);
}

#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_uj/leaf_api_uj.hpp"
#include "game/leaf/leaf_qw/leaf_api_qw.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
namespace {
struct Effect_State_UQ {
 std::uint8_t Pad[0x294]; std::uint32_t Phase; std::uint32_t Gap298; float Duration; float Inverse; std::uint8_t Active; std::uint8_t Gap2a5[0x13]; std::uint32_t Counter;
};
static_assert(offsetof(Effect_State_UQ,Phase)==0x294);
static_assert(offsetof(Effect_State_UQ,Duration)==0x29c);
static_assert(offsetof(Effect_State_UQ,Inverse)==0x2a0);
static_assert(offsetof(Effect_State_UQ,Active)==0x2a4);
static_assert(offsetof(Effect_State_UQ,Counter)==0x2b8);
struct Effect_Object_UQ { std::uint8_t Pad[0x38]; std::uint8_t Signal[0xc8]; Effect_State_UQ* State; };
static_assert(offsetof(Effect_Object_UQ,Signal)==0x38);
static_assert(offsetof(Effect_Object_UQ,State)==0x100);
struct Timed_Modifier_UQ { std::uint8_t Pad[0x138]; void* Values; };
static_assert(offsetof(Timed_Modifier_UQ,Values)==0x138);
struct Modifier_Owner_UQ { std::uint8_t Pad[0xf0]; Timed_Modifier_UQ* Modifier; };
static_assert(offsetof(Modifier_Owner_UQ,Modifier)==0xf0);
struct Key_Record_UQ { std::uint8_t Storage[0x20]; };
static_assert(sizeof(Key_Record_UQ)==0x20);
struct Color_UQ { float Values[4]; };
static_assert(sizeof(Color_UQ)==0x10);
struct Object_Model_UQ {
 std::uint8_t Pad[0x298]; void* Type; void* Renderable; std::uint8_t Gap2a8[0x10]; void* Membership; std::uint8_t Gap2c0[0x20]; Object_Model_UQ* Parent; std::uint8_t Gap2e8[8]; std::int32_t Index; std::uint32_t Gap2f4; void* Model; std::uint8_t Gap300[0x9e]; std::uint8_t Linked;
};
static_assert(offsetof(Object_Model_UQ,Type)==0x298);
static_assert(offsetof(Object_Model_UQ,Renderable)==0x2a0);
static_assert(offsetof(Object_Model_UQ,Membership)==0x2b8);
static_assert(offsetof(Object_Model_UQ,Parent)==0x2e0);
static_assert(offsetof(Object_Model_UQ,Index)==0x2f0);
static_assert(offsetof(Object_Model_UQ,Model)==0x2f8);
static_assert(offsetof(Object_Model_UQ,Linked)==0x39e);
struct Model_Flags_UQ { std::uint8_t Pad[0x32]; std::uint8_t Flags; };
static_assert(offsetof(Model_Flags_UQ,Flags)==0x32);
struct Type_Flags_UQ { std::uint8_t Pad[0x86]; std::uint8_t Flags; };
static_assert(offsetof(Type_Flags_UQ,Flags)==0x86);
struct Clash_Object_UQ { std::uint8_t Pad[0x2b0]; void* Owner; std::uint8_t Gap[0x333-0x2b8]; std::uint8_t Interface_Flag; };
static_assert(offsetof(Clash_Object_UQ,Owner)==0x2b0);
static_assert(offsetof(Clash_Object_UQ,Interface_Flag)==0x333);
struct Clash_Owner_UQ { std::uint8_t Pad[0x348]; std::uint8_t Interface_Flag; };
static_assert(offsetof(Clash_Owner_UQ,Interface_Flag)==0x348);
}
namespace leaf {
std::uintptr_t Update_Postprocess_And_Clear_UQ(float delta) {
    auto result=Update_Postprocess_Forward_TZ(delta);
    if(engine::graphics::Pending_Postprocess_Mode()) {
        result=leaf::Global_Probe_Clear_Entry();
        if(result) result=reinterpret_cast<std::uintptr_t>(engine::graphics::Apply_Postprocess_Mode(engine::graphics::Pending_Postprocess_Mode()));
        engine::graphics::Pending_Postprocess_Mode()=0;
    }
    return result;
}
REIMPL_REPLACE(0x14025fb30,leaf::Update_Postprocess_And_Clear_UQ);

void Begin_Timed_Effect_UQ(void* object,float duration) {
    if(!object) return;
    auto* target=static_cast<Effect_Object_UQ*>(object);
    auto* state=target->State;
    if(!state) return;
    const float inverse=(1.0f)/duration;
    state->Counter=0;state->Active=0;state->Phase=0;state->Duration=duration;state->Inverse=inverse;
    Dispatch_Optional_Signal_UB(statics::Signal_Generator(),target->Signal,0x29,0);
    using Fn=std::uint64_t(*)(void*,std::uint64_t,std::uint64_t,std::uint64_t);
    reimpl::original<Fn>(0x1403a8280)(object,reinterpret_cast<std::uint64_t>(engine::graphics::model_names::BaseMesh),0,0);
    Set_Model_Resource_Flags_KR(object,0);
    reimpl::original<Fn>(0x1403a8280)(object,reinterpret_cast<std::uint64_t>(engine::graphics::model_names::Stealth),1,0);
}
REIMPL_REPLACE(0x140592d00,leaf::Begin_Timed_Effect_UQ);

std::uint32_t Initialize_Type_Evaluators_UQ() {
    const auto count=foundation::Type_Directory_Count(foundation::Type_Directory_Field<void,0x0>());
    bool success=true;
    for(std::int32_t i=0;i<count;++i) {
        void* type=foundation::Type_Directory_Element_As<void>(foundation::Type_Directory_Field<void,0x0>(),i);
        if(!type) {success=false;continue;}
        game_stl::String name{};name.Capacity=15;
        auto tidy=[](game_stl::String* p){game_stl::Tidy(p);};
        std::unique_ptr<game_stl::String,decltype(tidy)> scoped_name(&name,tidy);
        Construct_Game_Object_Type_Key_TZ(type,&name);
        std::int32_t index=-1;
        void* table=*reinterpret_cast<void**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));
        // Signature from call site 1404db438: rcx table, rdx name, r8 output index; slot 4.
        using Lookup=bool(*)(void*,const void*,std::int32_t*);
        if(!(*static_cast<Lookup**>(table))[4](table,&name,&index)) success=false;
        else {
            void* evaluator=leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(type),3,-1)?Create_Planet_Type_Evaluator_NY(type):Create_Type_Evaluator_NM(type);
            if(!engine::ai::Publish_New_Evaluator(static_cast<std::uint32_t>(index),evaluator)) success=false;
        }
    }
    return success?1u:0u;
}
REIMPL_REPLACE(0x1404db3c0,leaf::Initialize_Type_Evaluators_UQ);

void Post_Constructed_Type_UQ(void* self,void* object,void* type) {
    if(!type) return;
    game_stl::String name;
    Copy_String_Construct(&name,&static_cast<Named_Type_UQ*>(type)->Name);
    Log_Format_JL("STORY - CONSTRUCTED %s\015\012",name.c_str());
    Dispatch_Or_Queue_Story_Event_TY(self,4,nullptr,&name,object);
    if(object && (leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(type),0x5b,-1) || leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(type),0x5c,-1))) {
        game_stl::String object_name;
        Copy_String_Construct(&object_name,&static_cast<Story_Object_UQ*>(object)->Type->Name);
        Log_Format_JL("STORY - CONSTRUCTED LEVEL %s\015\012",name.c_str());
        Dispatch_Or_Queue_Story_Event_TY(self,5,nullptr,object,type);
        if(object_name.Capacity>=16) game_stl::Deallocate_Bytes(object_name.Pointer,object_name.Capacity+1);
    }
    if(name.Capacity>=16) game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
}
REIMPL_REPLACE(0x140326cd0,leaf::Post_Constructed_Type_UQ);

void Add_Health_Tooltip_Row_UQ(void*,void* tooltip,void* object) {
    if(!object) return;
    game_stl::String percentage{};percentage.Capacity=15;
    const float fraction=Clamp_Field_28_By_Value(object);
    Format_String_UA(&percentage," %.1f%%",static_cast<double>(fraction * 100.0f));
    game_stl::WString value{};value.Capacity=7;
    Assign_Wide_Text_TC(&value,L"",0);
    game_stl::WString label{};label.Capacity=7;
    Assign_Wide_Text_TC(&label,L"",0);
    Color_UQ empty,fill;
    using Make=void*(*)(void*,std::int32_t,std::int32_t,std::int32_t,std::int32_t);
    void* empty_color=engine::graphics::Color_Constructor<Make>(&empty,0x70,0,0,0xff);
    void* fill_color=engine::graphics::Color_Constructor<Make>(&fill,0x18,0xa8,0x2a,0xff);
    Append_Tooltip_Progress_Row_UJ(tooltip,&label,fraction,&value,fill_color,empty_color);


    game_stl::Tidy(&label);
    if(value.Capacity>=8) game_stl::Deallocate_Bytes(value.Pointer,(value.Capacity+1)*2);
    if(percentage.Capacity>=16) game_stl::Deallocate_Bytes(percentage.Pointer,percentage.Capacity+1);
}
REIMPL_REPLACE(0x14039d6c0,leaf::Add_Health_Tooltip_Row_UQ);

void Add_Mode_Timed_Modifier_UQ(void* self) {
    float value=engine::config::Current_Perception_Configuration().Elevated_Vulnerability_Factor;
    float duration=engine::config::Current_Perception_Configuration().Elevated_Vulnerability_Duration;
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    std::uint32_t kind=*engine::modes::Manager_Field<std::uint32_t,0x1c>();
    if(mode) {
        // Signature from call site 1403a858f: rcx mode, slot 28, eax result.
        using Fn=std::uint32_t(*)(void*);kind=(*static_cast<Fn**>(mode))[28](mode);
    }
    if(kind==2) {value=engine::config::Current_Perception_Configuration().Space_Elevated_Vulnerability_Factor;duration=engine::config::Current_Perception_Configuration().Space_Elevated_Vulnerability_Duration;}
    if(auto* modifier=static_cast<Modifier_Owner_UQ*>(self)->Modifier) {
        Key_Record_UQ key;
        Key_Init_From_Source(&key,self,~std::uint64_t{0},0);
        std::int32_t index=0;
        Insert_Timed_Modifier_TY(modifier->Values,&value,&index,&key,"Elevated_Vulnerability",duration);
        Clear_Object_Key_Record(&key);
    }
}
REIMPL_REPLACE(0x1403a8550,leaf::Add_Mode_Timed_Modifier_UQ);

void Attach_Object_Render_Model_UQ(void* self) {
    auto* object=static_cast<Object_Model_UQ*>(self);
    void* scene=reinterpret_cast<void*>(GameObjectClass_Get_Render_Scene_OZ(self));
    if(!scene || !object->Renderable) return;
    auto* model=static_cast<Model_Flags_UQ*>(reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(object->Renderable)));
    if(model) model->Flags^=(model->Flags^static_cast<Type_Flags_UQ*>(object->Type)->Flags)&1;
    if(object->Parent && GameObjectClass_Get_Render_Scene_OZ(object->Parent)==GameObjectClass_Get_Render_Scene_OZ(self)) {
        if(!object->Parent->Renderable) return;
        object->Model=game::Get_Hierarchy_Model(object->Parent->Renderable);
        if(object->Model) Attach_Indexed_Object_UA(object->Model,reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(object->Renderable)),object->Index);
        return;
    }
    // Signature from call site 14038c806: rcx scene and rdx renderable; slot 5.
    using Fn=void(*)(void*,void*);(*static_cast<Fn**>(scene))[5](scene,object->Renderable);
    if(object->Parent && !object->Linked) {
        Add_Item_To_Set_E8(object->Membership,self);
        object->Linked=1;
    }
}
REIMPL_REPLACE(0x14038c730,leaf::Attach_Object_Render_Model_UQ);

void Ensure_Movement_Coordinator_UQ(void* self) {
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    if(!mode) return;
    // Signatures from call sites 14039bccc (slot31 bool), 14039bd0c (slot2 interface),
    // 14039bd37 (slot28 eax), 14039bd45 (slot71 eax), 14039bd5e (slot69 pointer), 14039bd9c (slot8 void).
    using Predicate=bool(*)(void*);
    if((*static_cast<Predicate**>(mode))[31](mode)) return;
    auto* object=static_cast<Clash_Object_UQ*>(self);
    if(object->Owner && static_cast<Clash_Owner_UQ*>(object->Owner)->Interface_Flag!=0xff) return;
    if(object->Interface_Flag!=0xff) {
        using Interface=void*(*)(void*,std::uint32_t);
        void* interface=(*static_cast<Interface**>(self))[2](self,1);
        if(!interface) return;
        mode=*engine::modes::Manager_Field<void*,0x38>();
        using Get=std::uint32_t(*)(void*);
        auto id=mode?(*static_cast<Get**>(mode))[28](mode):*engine::modes::Manager_Field<std::uint32_t,0x1c>();
        if((*static_cast<Get**>(interface))[71](interface)!=id) return;
    }
    mode=*engine::modes::Manager_Field<void*,0x38>();
    using GetSystem=void*(*)(void*);
    void* system=(*static_cast<GetSystem**>(mode))[69](mode);
    if(!system || !Can_Move_Object_PU(system,self) || Find_Group_For_Object_BX(system,self)) return;
    void* coordinator=Create_Movement_Coordinator_UA(system);
    using Attach=void(*)(void*,void*);
    (*static_cast<Attach**>(coordinator))[8](coordinator,self);
}
REIMPL_REPLACE(0x14039bcb0,leaf::Ensure_Movement_Coordinator_UQ);
}

#include "game/leaf/leaf_cx/leaf_api_cx.hpp"
#include "game/leaf/leaf_mu/leaf_api_mu.hpp"
#include "game/leaf/leaf_um/leaf_api_um.hpp"
#include "game/leaf/leaf_un/leaf_api_un.hpp"
#include "game/leaf/leaf_ul/leaf_api_ul.hpp"
#include "game/leaf/leaf_uo/leaf_api_uo.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_uh/leaf_api_uh.hpp"
#include "game/foundation/string_vector_storage.hpp"
#include "game/lua/lua_a/leaf_api_lua_a.hpp"
#include "game/lua/lua_b/leaf_api_lua_b.hpp"
#include "game/lua/lua_c/leaf_api_lua_c.hpp"
#include "game/lua/lua_d/leaf_api_lua_d.hpp"
#include <windows.h>
#include <algorithm>
namespace {
struct Personality_UQ { game_stl::String Name; void* Values; game_stl::String* Scripts; std::uint8_t Gap30[0xb8]; std::uint32_t Extension_Size; };
static_assert(offsetof(Personality_UQ,Name)==0);
static_assert(offsetof(Personality_UQ,Values)==0x20);
static_assert(offsetof(Personality_UQ,Scripts)==0x28);
static_assert(offsetof(Personality_UQ,Extension_Size)==0xe8);
struct Find_Data_UQ { std::uint8_t Header[0x2c]; char Filename[0x114]; };
static_assert(offsetof(Find_Data_UQ,Filename)==0x2c);
static_assert(sizeof(Find_Data_UQ)==0x140);
struct Signal_Group_UQ { void* Vtable; void** Values; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(Signal_Group_UQ,Values)==8);
static_assert(offsetof(Signal_Group_UQ,Count)==0x10);
static_assert(offsetof(Signal_Group_UQ,Capacity)==0x14);
static_assert(sizeof(Signal_Group_UQ)==0x18);
struct Signal_Group_Array_UQ { std::uint64_t Prefix; Signal_Group_UQ Groups[1]; };
static_assert(offsetof(Signal_Group_Array_UQ,Groups)==8);
struct Signal_Group_Owner_UQ { std::uint8_t Pad[0x38]; std::uint8_t Signal[0x98]; Signal_Group_Array_UQ* Groups; };
static_assert(offsetof(Signal_Group_Owner_UQ,Signal)==0x38);
static_assert(offsetof(Signal_Group_Owner_UQ,Groups)==0xd0);
struct Grid_UQ { std::uint32_t** Layers; std::uint8_t Pad08[0x60]; std::uint32_t Width; std::uint32_t Height; std::uint8_t Pad70[0x30]; std::int32_t X; std::int32_t Y; std::int32_t Span_X; std::int32_t Span_Y; };
static_assert(offsetof(Grid_UQ,Layers)==0);
static_assert(offsetof(Grid_UQ,Width)==0x68);
static_assert(offsetof(Grid_UQ,Height)==0x6c);
static_assert(offsetof(Grid_UQ,X)==0xa0);
static_assert(offsetof(Grid_UQ,Y)==0xa4);
static_assert(offsetof(Grid_UQ,Span_X)==0xa8);
static_assert(offsetof(Grid_UQ,Span_Y)==0xac);
struct Grid_Type_UQ { std::uint8_t Pad[0x1688]; std::uint32_t Category; std::uint8_t Gap[0xc]; std::int32_t Layer; };
static_assert(offsetof(Grid_Type_UQ,Category)==0x1688);
static_assert(offsetof(Grid_Type_UQ,Layer)==0x1698);
struct Lua_Thread_UQ { lua50::lua_State* State; std::uint8_t Pad[0x38]; };
static_assert(sizeof(Lua_Thread_UQ)==0x40);
struct Lua_Owner_UQ { std::uint8_t Pad[0x40]; Lua_Thread_UQ* Threads; std::uint8_t Gap[0x10]; lua50::lua_State* State; };
static_assert(offsetof(Lua_Owner_UQ,Threads)==0x40);
static_assert(offsetof(Lua_Owner_UQ,State)==0x58);
struct Lua_Local_UQ { void* Next; void* Prev; game_stl::String Name; std::int32_t Index; };
static_assert(offsetof(Lua_Local_UQ,Name)==0x10);
static_assert(offsetof(Lua_Local_UQ,Index)==0x30);
struct Lua_Find_UQ { void* First; Lua_Local_UQ* Local; };
static_assert(offsetof(Lua_Find_UQ,Local)==8);
struct Lua_Debug_UQ { std::uint8_t Storage[0x80]; };
static_assert(sizeof(Lua_Debug_UQ)==0x80);
struct Scenario_UQ { std::uint8_t Pad[0x10]; std::int32_t Count; };
static_assert(offsetof(Scenario_UQ,Count)==0x10);
}
namespace leaf {
bool Load_Personality_Field_UQ(void* self,void* field,const void* value,void* cursor) {
 if(!self||!field||!value)return false;
 auto* p=static_cast<engine::ai::Personality*>(self);
 auto* name=static_cast<const game_stl::String*>(field);auto* text=static_cast<const game_stl::String*>(value);
 std::string pattern="FreeStoreScript";
 auto match=foundation::find_text_match(field,&pattern,1,1);
 auto equals=[&](const char* s){return foundation::Compare_Case_Insensitive(name->c_str(),s)==0;};
 if(equals("Name")){if(self!=value)Assign_String_TA(&p->Name,text->c_str(),text->Size);return true;}
 if(equals("Personality")){
  if(!cursor)return false;engine::ai::Personality_Cursor_Guard restore(cursor);
  if(engine_xml::Enter(cursor)!=0)return false;
  bool ok=Load_AI_Personality_Properties_CX(p->Probability,cursor)!=0;
  return engine_xml::Leave(cursor)==0&&ok;
 }
 if(static_cast<std::uint32_t>(match)+1u<2){
  if(equals("GoalProposalFunctionSets"))return Collect_Named_Type_Objects_UN(self,value)!=0;
  if(equals("Templates"))return cursor&&Parse_Named_Tokens_UM(self,cursor);
  if(equals("Difficulty_Adjustments"))return cursor&&Load_Difficulty_Values_MU(self,cursor);
  if(!equals("GoalSetExtensionSize"))return false;
  p->ExtensionSize=std::min(static_cast<std::uint32_t>(foundation::Parse_Integer(text->c_str())),5u);return true;
 }
 std::string prefix(name->c_str(),std::min(name->Size,static_cast<std::uint64_t>(match)));
 auto* converter=foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Subgame_Mode);if(!converter)return false;
 std::int32_t index=-1;using Convert=bool(*)(void*,const void*,std::int32_t*);
 if((*static_cast<Convert**>(converter))[4](converter,&prefix,&index)){
  if(index<0||index>=3||p->Scripts.size()<3)return false;Assign_String_UA(p->Scripts.First+index,value);
 }
 return true;
}

REIMPL_REPLACE(0x14060f840,leaf::Load_Personality_Field_UQ);

void Append_Unique_Matching_Files_UQ(void*,const char* pattern,void* output) {
    engine::maps::Append_Files(pattern,*static_cast<DynamicVectorClass<std::string>*>(output));
}
REIMPL_REPLACE(0x14047c8b0,leaf::Append_Unique_Matching_Files_UQ);

void Dispatch_And_Clear_Signal_Group_UQ(void*,void* object,std::int32_t index) {
    auto* owner=static_cast<Signal_Group_Owner_UQ*>(object);
    auto* group=&owner->Groups->Groups[index];
    for(std::int32_t i=0;i<group->Count;++i) {
        void** values=group->Values;
        Dispatch_Optional_Signal_UB(statics::Signal_Generator(),owner->Signal,3,reinterpret_cast<std::uintptr_t>(values[i]));
    }
    if(!group->Values) return;
    if(group->Capacity&0x80000000u) {
        using GetHeap=HANDLE(WINAPI*)();using Free=BOOL(WINAPI*)(HANDLE,DWORD,LPVOID);
        (*reimpl::at<Free>(reimpl::Import::KERNEL32_HeapFree))((*reimpl::at<GetHeap>(reimpl::Import::KERNEL32_GetProcessHeap))(),0,group->Values);
    } else game_stl::Game_Delete(group->Values,0);
    group->Capacity&=0x80000000u;group->Values=nullptr;group->Count=0;
}
REIMPL_REPLACE(0x140403490,leaf::Dispatch_And_Clear_Signal_Group_UQ);

bool Grid_Cell_Is_Allowed_UQ(void* self,void* object,const float* position,std::uint32_t mask) {
    Rebuild_Collision_Grid_UB(self);
    if(!mask) {
        if(!object) return false;
        auto* type=reinterpret_cast<Grid_Type_UQ*>(static_cast<Story_Object_UQ*>(object)->Type);
        mask=Find_I32_Value_By_Key_JL(foundation::Get_Movement_Class_Manager(),type->Category);
    }
    const auto x=_mm_cvtt_ss2si(_mm_set_ss((engine::modes::Terrain_Grid().Offset_X+position[0]) / engine::modes::Terrain_Grid().Cell_Width));
    const auto y=_mm_cvtt_ss2si(_mm_set_ss((engine::modes::Terrain_Grid().Offset_Y+position[1]) / engine::modes::Terrain_Grid().Cell_Height));
    std::int32_t layer=0;
    std::uint32_t value=0xffffffffu;
    if(object) layer=reinterpret_cast<Grid_Type_UQ*>(static_cast<Story_Object_UQ*>(object)->Type)->Layer;
    if(!object || layer!=-1) {
        Rebuild_Collision_Grid_UB(self);
        auto* grid=static_cast<Grid_UQ*>(self);
        if(grid->X<=x && x<static_cast<std::int32_t>(static_cast<std::uint32_t>(grid->X)+grid->Span_X) && grid->Y<=y && y<static_cast<std::int32_t>(static_cast<std::uint32_t>(grid->Y)+grid->Span_Y)) {
            const auto cell=(static_cast<std::uint32_t>(y)-grid->Y)*grid->Width-grid->X+static_cast<std::uint32_t>(x);
            if(cell<grid->Width*grid->Height) value=grid->Layers[layer][cell];
        }
    }
    return (value&mask)==value;
}
REIMPL_REPLACE(0x14050e280,leaf::Grid_Cell_Is_Allowed_UQ);

void Describe_Lua_Path_UQ(void* self,const void* name,void* path,void* output) {
    auto* owner=static_cast<Lua_Owner_UQ*>(self);
    void* map=reimpl::at<void>(0x140b09ec0);
    const auto hash=reimpl::original<std::int64_t(*)(std::uint64_t,const std::string*)>(0x14011f9c0)(reinterpret_cast<std::uint64_t>(map),static_cast<const std::string*>(name));
    Lua_Find_UQ found;
    auto* lookup=static_cast<Lua_Find_UQ*>(Find_String_Hash_Position_KO(map,&found,name,hash));
    auto* sentinel=*reimpl::at<Lua_Local_UQ*>(0x140b09ec8);
    auto* local=lookup->Local?lookup->Local:sentinel;
    auto* state=owner->State;
    bool have_local=false;
    if(local!=sentinel && *engine::lua::Debugger_Field<std::uint8_t,0x140b09e71>() && *engine::lua::Debugger_Field<void*,0x140b09e78>()==self) {
        const auto thread=*engine::lua::Debugger_Field<std::int32_t,0x140a15834>();
        if(thread!=-1) state=owner->Threads[thread].State;
        Lua_Debug_UQ debug;
        const auto depth=static_cast<std::int32_t>((*engine::lua::Debugger_Field<std::uintptr_t,0x140b09eb0>()-*engine::lua::Debugger_Field<std::uintptr_t,0x140b09ea8>())>>3)-*engine::lua::Debugger_Field<std::int32_t,0x140b09e80>()-1;
        if(Lua_Get_Stack_CU(state,depth,&debug)) {
            if(const char* actual=lua_getlocal(state,&debug,local->Index)) {
                if(!reimpl::original<bool(*)(const void*,const char*)>(0x14004f5b0)(&local->Name,actual)) have_local=true;
                else lua_settop(state,-2);
            }
        }
    }
    if(!have_local) {
        auto* text=static_cast<const game_stl::String*>(name);
        lua_pushlstring(state,text->c_str(),text->Size);lua_gettable(state,-10001);
    }
    auto* indices=static_cast<game_stl::Vector<std::int32_t>*>(path);
    std::uint32_t traversed=0;
    for(;static_cast<std::int32_t>(traversed)<static_cast<std::int32_t>(indices->size());++traversed) {
        const auto target=indices->First[traversed];
        const auto top=lua_gettop(state);lua_pushnil(state);
        std::int32_t index=0;
        while(lua_next(state,top)) {
            if(index==target) {
                if(lua_type(state,-1)==5) goto next_index;
                lua_settop(state,-3);goto finish;
            }
            lua_settop(state,-2);++index;
        }
        goto finish;
        next_index:;
    }
    Describe_Lua_Table_UM(self,state,output);lua_settop(state,-2);
    traversed=static_cast<std::uint32_t>(indices->size())*2u;
    finish:lua_settop(state,static_cast<std::int32_t>(~traversed));
}
REIMPL_REPLACE(0x140252470,leaf::Describe_Lua_Path_UQ);

void Set_Scenario_Transition_UQ(void* self,std::int32_t id,std::uint32_t type,std::uint32_t mode,float delay,float duration,std::uint8_t first,std::uint8_t second) {
    if(static_cast<Scenario_UQ*>(self)->Count<1 || type-1u>0x4b || mode>6) return;
    if(0.0f>delay && delay!=(-0x1p+0f)) return;
    if(0.0f>duration) return;
    Reset_Owned_Buffer(engine::ui::HUD_Field<void,0x928>());
    *engine::ui::HUD_Field<std::uint8_t,0x92b>()=first;
    *engine::ui::HUD_Field<float,0x950>()=delay;
    *engine::ui::HUD_Field<float,0x954>()=duration;
    *engine::ui::HUD_Field<std::uint8_t,0x929>()=1;
    Assign_Pointer_Vector_BP(engine::ui::HUD_Field<void,0x930>(),self);
    *engine::ui::HUD_Field<std::int32_t,0x94c>()=id;
    *engine::ui::HUD_Field<std::uint32_t,0x948>()=type;
    *engine::ui::HUD_Field<std::uint32_t,0x92c>()=mode;
    *engine::ui::HUD_Field<std::uint8_t,0x958>()=second;
    if(*engine::ui::HUD_Field<float,0x950>()>0.0f) Ensure_Shadow_Blob_UH(engine::ui::HUD_Field<void,0x0>());
    if(*engine::ui::HUD_Field<float,0x954>()>0.0f) Create_Player_Sky_UL(engine::ui::HUD_Field<void,0x0>());
}
REIMPL_REPLACE(0x140037ae0,leaf::Set_Scenario_Transition_UQ);
}

#include "game/leaf/leaf_io/leaf_api_io.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_oi/leaf_api_oi.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/events/ev_c/move_object_to_object_event.hpp"
#include "game/core/debug.hpp"
namespace {
// GUIGadgetIMEEditboxClass (RTTI 140850bb8), derived editbox storage.
#pragma pack(push,1)
struct IME_Editbox_UQ {
 std::uint8_t Base[0x290]; std::uint16_t Flags; std::uint8_t Composing; std::uint8_t Gap293[5]; std::uint8_t Word_Buffer[0x28]; std::uint16_t Mode; std::uint16_t Gap2c2; std::uint32_t Position; std::uint8_t Dirty; std::uint8_t Gap2c9[3]; std::uint64_t Selection; std::uint8_t Gap2d4[4]; std::uint8_t Primitives[4][0x40]; Signal_Group_UQ Draw_Primitives; Signal_Group_UQ Text_A; Signal_Group_UQ Text_B;
};
#pragma pack(pop)
static_assert(offsetof(IME_Editbox_UQ,Flags)==0x290);
static_assert(offsetof(IME_Editbox_UQ,Composing)==0x292);
static_assert(offsetof(IME_Editbox_UQ,Word_Buffer)==0x298);
static_assert(offsetof(IME_Editbox_UQ,Mode)==0x2c0);
static_assert(offsetof(IME_Editbox_UQ,Position)==0x2c4);
static_assert(offsetof(IME_Editbox_UQ,Dirty)==0x2c8);
static_assert(offsetof(IME_Editbox_UQ,Selection)==0x2cc);
static_assert(offsetof(IME_Editbox_UQ,Primitives)==0x2d8);
static_assert(offsetof(IME_Editbox_UQ,Draw_Primitives)==0x3d8);
static_assert(offsetof(IME_Editbox_UQ,Text_A)==0x3f0);
static_assert(offsetof(IME_Editbox_UQ,Text_B)==0x408);
struct Build_Task_UQ { std::uint8_t Pad[0x10]; void* Reference; };
static_assert(offsetof(Build_Task_UQ,Reference)==0x10);
struct Build_Manager_Link_UQ { std::uint8_t Pad[0x38]; void* Manager; };
static_assert(offsetof(Build_Manager_Link_UQ,Manager)==0x38);
struct Build_Mode_Link_UQ { std::uint8_t Pad[0x50]; Build_Manager_Link_UQ* Manager_Link; };
static_assert(offsetof(Build_Mode_Link_UQ,Manager_Link)==0x50);
struct Build_Target_Link_UQ { std::uint8_t Pad[0x28]; Build_Mode_Link_UQ* Mode_Link; };
static_assert(offsetof(Build_Target_Link_UQ,Mode_Link)==0x28);
struct Build_Owner_Link_UQ { std::uint8_t Pad[0xf0]; void* Target; };
static_assert(offsetof(Build_Owner_Link_UQ,Target)==0xf0);
struct Cancel_Build_UQ {
 std::uint8_t Pad[0xc]; std::uint32_t State; std::uint8_t Gap10[0x18]; std::uint8_t Done; std::uint8_t Gap29[0x17]; std::uint8_t Signal[0x28]; void* Item; std::uint8_t Gap70[0x30]; Build_Owner_Link_UQ* Owner; std::uint8_t Released; std::uint8_t Gapa9[0x1f]; Build_Task_UQ* Task; std::uint8_t Gapd0[8]; std::uint8_t Suppress_Remove;
};
static_assert(offsetof(Cancel_Build_UQ,State)==0xc);
static_assert(offsetof(Cancel_Build_UQ,Done)==0x28);
static_assert(offsetof(Cancel_Build_UQ,Signal)==0x40);
static_assert(offsetof(Cancel_Build_UQ,Item)==0x68);
static_assert(offsetof(Cancel_Build_UQ,Owner)==0xa0);
static_assert(offsetof(Cancel_Build_UQ,Released)==0xa8);
static_assert(offsetof(Cancel_Build_UQ,Task)==0xc8);
static_assert(offsetof(Cancel_Build_UQ,Suppress_Remove)==0xd8);
struct Path_Record_UQ { std::uint8_t Pad[0x48]; std::uint32_t Flags; std::uint8_t Tail[0x1c]; };
static_assert(sizeof(Path_Record_UQ)==0x68);
static_assert(offsetof(Path_Record_UQ,Flags)==0x48);
struct Path_System_UQ {
 std::uint8_t Pad[0x10]; game_stl::Vector<void*> Objects; std::uint8_t Gap28[0xd0]; game_stl::Vector<Path_Record_UQ> Records; std::uint8_t Gap110[0xc0]; std::uint32_t State;
};
static_assert(offsetof(Path_System_UQ,Objects)==0x10);
static_assert(offsetof(Path_System_UQ,Records)==0xf8);
static_assert(offsetof(Path_System_UQ,State)==0x1d0);
struct Path_Component_UQ { std::uint8_t Pad[0x160]; std::uint8_t Ready; std::uint8_t Gap161[0x8f]; void* Path; };
static_assert(offsetof(Path_Component_UQ,Ready)==0x160);
static_assert(offsetof(Path_Component_UQ,Path)==0x1f0);
struct Path_Object_UQ { std::uint8_t Pad[0x38]; std::uint8_t Signal[0x70]; Path_Component_UQ* Component; };
static_assert(offsetof(Path_Object_UQ,Signal)==0x38);
static_assert(offsetof(Path_Object_UQ,Component)==0xa8);
struct LAN_Player_UQ { game_stl::WString Name; std::uint8_t Gap20[0x50]; std::uint8_t Address[0x30]; std::int32_t ID; std::uint8_t Gapa4[0x1c]; std::uint8_t Local; std::uint8_t Tail[0x117]; };
static_assert(sizeof(LAN_Player_UQ)==0x1d8);
static_assert(offsetof(LAN_Player_UQ,Name)==0);
static_assert(offsetof(LAN_Player_UQ,Address)==0x70);
static_assert(offsetof(LAN_Player_UQ,ID)==0xa0);
static_assert(offsetof(LAN_Player_UQ,Local)==0xc0);
struct LAN_List_UQ { void* Vtable; LAN_Player_UQ* Players; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(LAN_List_UQ,Players)==8);
static_assert(offsetof(LAN_List_UQ,Count)==0x10);
static_assert(sizeof(LAN_List_UQ)==0x18);
struct Mutex_UQ { HANDLE Handle; const char* Owner; };
static_assert(offsetof(Mutex_UQ,Handle)==0);
static_assert(offsetof(Mutex_UQ,Owner)==8);
struct Broadcaster_UQ { std::uint8_t Pad[0xc8]; LAN_List_UQ Remote; LAN_List_UQ Local; std::uint8_t Gapf8[0x38]; Mutex_UQ Mutex; std::uint8_t Gap140[0x68]; void(*Removed)(void*); };
static_assert(offsetof(Broadcaster_UQ,Remote)==0xc8);
static_assert(offsetof(Broadcaster_UQ,Local)==0xe0);
static_assert(offsetof(Broadcaster_UQ,Mutex)==0x130);
static_assert(offsetof(Broadcaster_UQ,Removed)==0x1a8);
struct Hop_Object_UQ { std::uint8_t Pad[0x50]; std::uint32_t ID; std::uint8_t Gap54[0x244]; Named_Type_UQ* Type; std::uint8_t Gap2a0[0x10]; Hop_Object_UQ* Planet; std::uint8_t Gap2b8[0x7d]; std::uint8_t Planet_Flag; };
static_assert(offsetof(Hop_Object_UQ,ID)==0x50);
static_assert(offsetof(Hop_Object_UQ,Type)==0x298);
static_assert(offsetof(Hop_Object_UQ,Planet)==0x2b0);
static_assert(offsetof(Hop_Object_UQ,Planet_Flag)==0x335);
struct Hop_Status_UQ { std::uint8_t Pad[0x40]; std::uint8_t Failed; std::uint8_t Blocked; std::uint8_t Gap42[6]; void* Fleet; void* Destination; Build_Player_UQ* Player; float Threshold; };
static_assert(offsetof(Hop_Status_UQ,Failed)==0x40);
static_assert(offsetof(Hop_Status_UQ,Blocked)==0x41);
static_assert(offsetof(Hop_Status_UQ,Fleet)==0x48);
static_assert(offsetof(Hop_Status_UQ,Destination)==0x50);
static_assert(offsetof(Hop_Status_UQ,Player)==0x58);
static_assert(offsetof(Hop_Status_UQ,Threshold)==0x60);
struct Hop_World_UQ { std::uint8_t Pad[0x478]; std::int32_t Pending_A; std::uint8_t Gap[0x14]; std::int32_t Pending_B; };
static_assert(offsetof(Hop_World_UQ,Pending_A)==0x478);
static_assert(offsetof(Hop_World_UQ,Pending_B)==0x490);
struct Hop_Mode_UQ { std::uint8_t Pad[0x18]; Hop_World_UQ* World; };
static_assert(offsetof(Hop_Mode_UQ,World)==0x18);
struct Hop_Route_Manager_UQ { std::uint8_t Pad[0x48]; void* Routes; };
static_assert(offsetof(Hop_Route_Manager_UQ,Routes)==0x48);
struct Hop_Mode_Data_UQ { std::uint8_t Pad[0x50]; Hop_Route_Manager_UQ* Manager; };
static_assert(offsetof(Hop_Mode_Data_UQ,Manager)==0x50);
struct Hop_Event_UQ { std::uint8_t Prefix[0x30]; std::uint8_t Vector[0x18]; std::uint32_t First_ID; std::uint32_t Second_ID; };
static_assert(sizeof(Hop_Event_UQ)==0x50);
static_assert(offsetof(Hop_Event_UQ,Vector)==0x30);
}
namespace leaf {
// PE unwind record 140942640 has flags 0: no exception cleanup handler.
void* Construct_IME_Editbox_UQ(void* self) {return engine::ui::Construct_IME_Editbox(self);}

REIMPL_REPLACE(0x1401f3100,leaf::Construct_IME_Editbox_UQ);

void Cancel_Build_Task_UQ(void* self) {
 auto* state=static_cast<Cancel_Build_UQ*>(self);
 if(state->Task) Remove_Build_Task_QW(state->Task);
 if(state->Task) {
  // Signature from call site 14064ad32: rcx task's reference at +0x10, slot1 release; other positions volatile.
  using Release=void(*)(void*);void* reference=&state->Task->Reference;
  (*static_cast<Release**>(reference))[1](reference);state->Task=nullptr;
 }
 state->Released=1;
 Detach_Typed_Memberships_SW(reinterpret_cast<std::uintptr_t>(statics::Signal_Generator()),state->Signal);
 state->Done=1;state->State=0x15;
 if(state->Item && !state->Suppress_Remove) {
  auto* target=static_cast<Build_Target_Link_UQ*>(Get_Target_Child_Value_UB(state->Owner->Target));
  void* manager=target->Mode_Link->Manager_Link->Manager;
  // Signature from call site 14064ad99: rcx manager, rdx item; slot19.
  using Fn=void(*)(void*,void*);(*static_cast<Fn**>(manager))[19](manager,state->Item);
 }
}
REIMPL_REPLACE(0x14064ad00,leaf::Cancel_Build_Task_UQ);

void Remove_Path_Object_UQ(void* self,void* object) {
 if(!object) return;
 auto* system=static_cast<Path_System_UQ*>(self);
 if(!Erase_Path_Object_KY(&system->Objects,object)) return;
 auto* removed=static_cast<Path_Object_UQ*>(object);
 if(removed->Component) removed->Component->Path=nullptr;
 const auto count=system->Records.size();
 if(static_cast<std::int32_t>(count)!=0) {
  const auto flags=count?system->Records.First[count-1].Flags:*reinterpret_cast<std::uint32_t*>(static_cast<std::uint8_t*>(foundation::Last_Formation_Order_Fallback()) + 0x48);
  if(flags&0x40) Dispatch_Optional_Signal_UB(statics::Signal_Generator(),removed->Signal,0x2a,0);
 }
 if(system->State!=1) return;
 if(static_cast<std::int32_t>(system->Objects.size())==0) return;
 for(std::uint32_t i=0;;++i) {
  void* candidate=i<system->Objects.size()?system->Objects.First[i]:nullptr;
  // Signatures from call sites 140421a26: rcx candidate, edx interface1, slot2 pointer;
  // 140421a7e: rcx interface, slot51 boolean.
  using Get=void*(*)(void*,std::uint32_t);
  void* interface=(*static_cast<Get**>(candidate))[2](candidate,1);
  auto* component=static_cast<Path_Object_UQ*>(candidate)->Component;
  bool ready=false;
  if(interface && component) {
   if(component->Ready) ready=true;
   else if(!GameObject_Can_Move_OT(candidate) && !GameObjectClass_Is_Locomotor_State24_OI(candidate)) {
    using Test=bool(*)(void*);ready=(*static_cast<Test**>(interface))[51](interface);
   }
  }
  if(!ready) {system->State=2;return;}
  if(i+1u>=static_cast<std::uint32_t>(system->Objects.size())) return;
 }
}
REIMPL_REPLACE(0x140421910,leaf::Remove_Path_Object_UQ);

void Remove_LAN_Player_UQ(void* self,void* player) {
 auto* broadcaster=static_cast<Broadcaster_UQ*>(self);
 auto* entry=static_cast<LAN_Player_UQ*>(player);
 Debug_Printf("Removing player %ls from lan list\012",entry->Name.c_str());
 auto* mutex=&broadcaster->Mutex;
 // IAT slots verified as WaitForSingleObject, ReleaseMutex, GetLastError.
 using Wait=DWORD(WINAPI*)(HANDLE,DWORD);
 if((*reimpl::at<Wait>(reimpl::Import::KERNEL32_WaitForSingleObject))(mutex->Handle,10000)==0) mutex->Owner=reimpl::at<const char>(0x14085eb08);
 else Debug_Printf("ThreadLockMutexClass -- %s failed to obtain mutex within 10 seconds (current owner is %s)\012",reimpl::at<const char>(0x14085eb08),mutex->Owner?mutex->Owner:"Unknown");
 bool removed=false;
 if(entry->Local) {
  const auto count=broadcaster->Local.Count;
  for(std::int32_t i=0;i<count;++i) if(broadcaster->Local.Players[i].ID==entry->ID) {Erase_Configuration_UA(&broadcaster->Local,i);removed=true;break;}
 } else {
  for(std::int32_t i=0;i<broadcaster->Remote.Count;++i) {
   const auto first=Hash_Six_Byte_Key_RY(broadcaster->Remote.Players[i].Address);
   const auto second=Hash_Six_Byte_Key_RY(entry->Address);
   if(first==second) {Erase_Configuration_UA(&broadcaster->Remote,i);removed=true;break;}
  }
 }
 // Signature from call site 1403392f5: rcx removed entry; all other registers volatile.
 if(broadcaster->Removed && removed) broadcaster->Removed(player);
 const char* owner=mutex->Owner;mutex->Owner=nullptr;
 using Release=BOOL(WINAPI*)(HANDLE);using Error=DWORD(WINAPI*)();
 if(!(*reimpl::at<Release>(reimpl::Import::KERNEL32_ReleaseMutex))(mutex->Handle)) Debug_Printf("ReleaseMutex failed with error code %d - %s (mutex owner is %s)\012",(*reimpl::at<Error>(reimpl::Import::KERNEL32_GetLastError))(),"RunDebugBuild",owner);
}
REIMPL_REPLACE(0x140339190,leaf::Remove_LAN_Player_UQ);

bool Get_Free_Store_Next_Hop_UQ(void* self) {
 auto* status=static_cast<Hop_Status_UQ*>(self);status->Blocked=0;
 auto* world=(*engine::modes::Manager_Field<Hop_Mode_UQ*,0x38>())->World;
 if(world->Pending_A>0 || world->Pending_B>0) {status->Blocked=1;return false;}
 using Unwrap=void*(*)(void*);
 if(!status->Fleet || !::engine::lua::Wrapped_Object_Value<void*>(status->Fleet)) {status->Failed=1;return false;}
 auto* fleet=static_cast<Hop_Object_UQ*>(::engine::lua::Wrapped_Object_Value<void*>(status->Fleet));
 auto* planet=fleet->Planet;
 if(!planet || planet->Planet_Flag==0xff) {
  status->Failed=1;
  Debug_Printf("FreeStoreMovementBlockStatus::Get_Next_Hop -- Fleet: %8.8X doesn't appear to be on a planet",::engine::lua::Wrapped_Object_Value<void*>(status->Fleet));return false;
 }
 if(planet==::engine::lua::Wrapped_Object_Value<void*>(status->Destination)) {status->Failed=1;return false;}
 auto* mode=static_cast<Hop_Mode_Data_UQ*>(Find_Current_Global_Child_ST(status->Player->Modes,0));
 void* routes=mode->Manager->Routes;
 void* destination=::engine::lua::Wrapped_Object_Value<void*>(status->Destination);
 void* path=Reconstruct_Path_TX(routes,reinterpret_cast<std::uint64_t>(planet),reinterpret_cast<std::uint64_t>(destination));
 if(!reimpl::original<bool(*)(void*,float,std::uint32_t,std::uint32_t)>(0x1406913a0)(path,status->Threshold,0,1000)) {
  status->Failed=1;
  auto* target=static_cast<Hop_Object_UQ*>(::engine::lua::Wrapped_Object_Value<void*>(status->Destination));
  Debug_Printf("FreeStoreMovementBlockStatus::Get_Next_Hop -- Unable to find a path from %s to %s.",planet->Type->Name.c_str(),target->Type->Name.c_str());return false;
 }
 void* hop=Get_Vtable_Entry_SB(path,1);
 // Signature from call site 14071f85b: rcx hop, edx interface3, slot2 pointer; r8 vtable scratch.
 using Get=void*(*)(void*,std::uint32_t);
 void* interface=(*static_cast<Get**>(hop))[2](hop,3);
 if(interface) {
  void* player=Planetary_Find_Owner_NF(interface);
  if(player && player!=status->Player) {status->Failed=1;return false;}
 }
 Hop_Event_UQ event;
 reimpl::original<void*(*)(void*)>(0x1403af290)(&event);
 auto* moving=static_cast<Hop_Object_UQ*>(::engine::lua::Wrapped_Object_Value<void*>(status->Fleet));
 auto* next=static_cast<Hop_Object_UQ*>(hop);
 Set_Dword_Pair_SD(&event,moving->ID,next->ID);
 reinterpret_cast<MoveObjectToObjectEventClass*>(&event)->MoveObjectToObjectEventClass::Execute();
 ::engine::modes::Destroy_Indices(event.Vector);
 return true;
}
REIMPL_REPLACE(0x14071f710,leaf::Get_Free_Store_Next_Hop_UQ);
}

#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
namespace {
struct Pointer_Pair_UQ { void* First; void* Second; };
static_assert(offsetof(Pointer_Pair_UQ,First)==0);
static_assert(offsetof(Pointer_Pair_UQ,Second)==8);
struct Config_Map_UQ { std::uint8_t Storage[0x40]; };
static_assert(sizeof(Config_Map_UQ)==0x40);
struct Interpolator_UQ { void* Vtable; std::uint8_t Enabled; std::uint8_t Pad[7]; game_stl::Vector<void*> Samples; };
static_assert(offsetof(Interpolator_UQ,Enabled)==8);
static_assert(offsetof(Interpolator_UQ,Samples)==0x10);
// GameConstantsClass: constructor 1402c4370. RTTI on the embedded LinearInterpolator,
// CubicInterpolator and DynamicVectorClass objects fixes the member types.
#pragma pack(push,1)
struct Game_Constants_UQ {
 std::uint8_t Loaded;
 std::uint8_t Gap_1[0x7];
 void* Owner;
 game_stl::String Text_10;
 std::uint8_t Gap_30[0x20];
 game_stl::String Text_50;
 game_stl::String Text_70;
 game_stl::String Text_90;
 game_stl::String Text_b0;
 game_stl::String Text_d0;
 std::uint8_t Gap_f0[0x38];
 Interpolator_UQ Interpolator_128;
 Interpolator_UQ Interpolator_150;
 std::uint8_t Gap_178[0x58];
 Pointer_Pair_UQ Pair_1d0;
 Pointer_Pair_UQ Pair_1e0;
 Pointer_Pair_UQ Pair_1f0;
 Pointer_Pair_UQ Pair_200;
 game_stl::String Text_210;
 game_stl::String Text_230;
 game_stl::String Text_250;
 std::uint8_t Gap_270[0x90];
 game_stl::String Text_300;
 std::uint8_t Gap_320[0x4];
 Color_UQ Color_324;
 Color_UQ Color_334;
 Color_UQ Color_344;
 std::uint8_t Gap_354[0xc];
 Color_UQ Color_360;
 Color_UQ Color_370;
 game_stl::String Text_380;
 std::uint8_t Gap_3a0[0x8];
 game_stl::String Text_3a8;
 std::uint8_t Gap_3c8[0x8];
 game_stl::String Text_3d0;
 std::uint8_t Gap_3f0[0x8];
 game_stl::String Text_3f8;
 std::uint8_t Gap_418[0x8];
 game_stl::String Text_420;
 std::uint8_t Gap_440[0x8];
 game_stl::String Text_448;
 std::uint8_t Gap_468[0x8];
 game_stl::String Text_470;
 std::uint8_t Gap_490[0x8];
 game_stl::String Text_498;
 std::uint8_t Gap_4b8[0x8];
 game_stl::String Text_4c0;
 std::uint8_t Gap_4e0[0x8];
 game_stl::String Text_4e8;
 std::uint8_t Gap_508[0x8];
 game_stl::String Text_510;
 std::uint8_t Gap_530[0x4];
 Color_UQ Color_534;
 std::uint8_t Gap_544[0x4];
 game_stl::String Text_548;
 std::uint8_t Gap_568[0x98];
 Signal_Group_UQ Dynamic_Vector_600;
 std::uint8_t Gap_618[0x8];
 Signal_Group_UQ Dynamic_Vector_620;
 Signal_Group_UQ Dynamic_Vector_638;
 Signal_Group_UQ Dynamic_Vector_650;
 Signal_Group_UQ Dynamic_Vector_668;
 Signal_Group_UQ Dynamic_Vector_680;
 Signal_Group_UQ Dynamic_Vector_698;
 Signal_Group_UQ Dynamic_Vector_6b0;
 Signal_Group_UQ Dynamic_Vector_6c8;
 Signal_Group_UQ Dynamic_Vector_6e0;
 std::uint8_t Gap_6f8[0x8];
 Signal_Group_UQ Dynamic_Vector_700;
 Signal_Group_UQ Dynamic_Vector_718;
 Signal_Group_UQ Dynamic_Vector_730;
 Signal_Group_UQ Dynamic_Vector_748;
 Signal_Group_UQ Dynamic_Vector_760;
 Signal_Group_UQ Dynamic_Vector_778;
 Signal_Group_UQ Dynamic_Vector_790;
 Signal_Group_UQ Dynamic_Vector_7a8;
 Signal_Group_UQ Dynamic_Vector_7c0;
 Signal_Group_UQ Dynamic_Vector_7d8;
 Signal_Group_UQ Dynamic_Vector_7f0;
 Signal_Group_UQ Dynamic_Vector_808;
 Signal_Group_UQ Dynamic_Vector_820;
 Signal_Group_UQ Dynamic_Vector_838;
 Signal_Group_UQ Dynamic_Vector_850;
 Signal_Group_UQ Dynamic_Vector_868;
 Signal_Group_UQ Dynamic_Vector_880;
 Signal_Group_UQ Dynamic_Vector_898;
 Signal_Group_UQ Dynamic_Vector_8b0;
 Signal_Group_UQ Dynamic_Vector_8c8;
 Signal_Group_UQ Dynamic_Vector_8e0;
 Signal_Group_UQ Dynamic_Vector_8f8;
 Signal_Group_UQ Dynamic_Vector_910;
 Signal_Group_UQ Dynamic_Vector_928;
 Signal_Group_UQ Dynamic_Vector_940;
 Signal_Group_UQ Dynamic_Vector_958;
 Signal_Group_UQ Dynamic_Vector_970;
 Signal_Group_UQ Dynamic_Vector_988;
 Signal_Group_UQ Dynamic_Vector_9a0;
 Signal_Group_UQ Dynamic_Vector_9b8;
 Signal_Group_UQ Dynamic_Vector_9d0;
 Signal_Group_UQ Dynamic_Vector_9e8;
 Signal_Group_UQ Dynamic_Vector_a00;
 Signal_Group_UQ Dynamic_Vector_a18;
 Signal_Group_UQ Dynamic_Vector_a30;
 Signal_Group_UQ Dynamic_Vector_a48;
 Signal_Group_UQ Dynamic_Vector_a60;
 Signal_Group_UQ Dynamic_Vector_a78;
 Signal_Group_UQ Dynamic_Vector_a90;
 Signal_Group_UQ Dynamic_Vector_aa8;
 Signal_Group_UQ Dynamic_Vector_ac0;
 Signal_Group_UQ Dynamic_Vector_ad8;
 Signal_Group_UQ Dynamic_Vector_af0;
 Signal_Group_UQ Dynamic_Vector_b08;
 Signal_Group_UQ Dynamic_Vector_b20;
 Signal_Group_UQ Dynamic_Vector_b38;
 Signal_Group_UQ Dynamic_Vector_b50;
 Signal_Group_UQ Dynamic_Vector_b68;
 Signal_Group_UQ Dynamic_Vector_b80;
 Signal_Group_UQ Dynamic_Vector_b98;
 Signal_Group_UQ Dynamic_Vector_bb0;
 Signal_Group_UQ Dynamic_Vector_bc8;
 Signal_Group_UQ Dynamic_Vector_be0;
 Signal_Group_UQ Dynamic_Vector_bf8;
 Signal_Group_UQ Dynamic_Vector_c10;
 Signal_Group_UQ Dynamic_Vector_c28;
 Signal_Group_UQ Dynamic_Vector_c40;
 Signal_Group_UQ Dynamic_Vector_c58;
 Signal_Group_UQ Dynamic_Vector_c70;
 Signal_Group_UQ Dynamic_Vector_c88;
 Signal_Group_UQ Dynamic_Vector_ca0;
 Signal_Group_UQ Dynamic_Vector_cb8;
 Signal_Group_UQ Dynamic_Vector_cd0;
 Signal_Group_UQ Dynamic_Vector_ce8;
 Signal_Group_UQ Dynamic_Vector_d00;
 Signal_Group_UQ Dynamic_Vector_d18;
 Signal_Group_UQ Dynamic_Vector_d30;
 Signal_Group_UQ Dynamic_Vector_d48;
 Signal_Group_UQ Dynamic_Vector_d60;
 Signal_Group_UQ Dynamic_Vector_d78;
 Signal_Group_UQ Dynamic_Vector_d90;
 Signal_Group_UQ Dynamic_Vector_da8;
 Signal_Group_UQ Dynamic_Vector_dc0;
 Signal_Group_UQ Dynamic_Vector_dd8;
 Signal_Group_UQ Dynamic_Vector_df0;
 Signal_Group_UQ Dynamic_Vector_e08;
 Signal_Group_UQ Dynamic_Vector_e20;
 Signal_Group_UQ Dynamic_Vector_e38;
 Signal_Group_UQ Dynamic_Vector_e50;
 Signal_Group_UQ Dynamic_Vector_e68;
 Signal_Group_UQ Dynamic_Vector_e80;
 Signal_Group_UQ Dynamic_Vector_e98;
 Signal_Group_UQ Dynamic_Vector_eb0;
 Signal_Group_UQ Dynamic_Vector_ec8;
 Signal_Group_UQ Dynamic_Vector_ee0;
 Signal_Group_UQ Dynamic_Vector_ef8;
 Signal_Group_UQ Dynamic_Vector_f10;
 Signal_Group_UQ Dynamic_Vector_f28;
 Signal_Group_UQ Dynamic_Vector_f40;
 Signal_Group_UQ Dynamic_Vector_f58;
 Signal_Group_UQ Dynamic_Vector_f70;
 Signal_Group_UQ Dynamic_Vector_f88;
 Signal_Group_UQ Dynamic_Vector_fa0;
 game_stl::String Text_fb8;
 Signal_Group_UQ Dynamic_Vector_fd8;
 Signal_Group_UQ Dynamic_Vector_ff0;
 Signal_Group_UQ Dynamic_Vector_1008;
 Signal_Group_UQ Dynamic_Vector_1020;
 Signal_Group_UQ Dynamic_Vector_1038;
 Signal_Group_UQ Dynamic_Vector_1050;
 Signal_Group_UQ Dynamic_Vector_1068;
 Signal_Group_UQ Dynamic_Vector_1080;
 Signal_Group_UQ Dynamic_Vector_1098;
 Signal_Group_UQ Dynamic_Vector_10b0;
 std::uint8_t Gap_10c8[0x44];
 Color_UQ Color_110c;
 Color_UQ Color_111c;
 Color_UQ Color_112c;
 Color_UQ Color_113c;
 Color_UQ Color_114c;
 Color_UQ Color_115c;
 Color_UQ Color_116c;
 Color_UQ Color_117c;
 Color_UQ Color_118c;
 Color_UQ Color_119c;
 Color_UQ Color_11ac;
 std::uint8_t Gap_11bc[0x94];
 Color_UQ Color_1250;
 Color_UQ Color_1260;
 Color_UQ Color_1270;
 Color_UQ Color_1280;
 Pointer_Pair_UQ Pointer_Pair_1290;
 Color_UQ Color_12a0;
 Color_UQ Color_12b0;
 Color_UQ Color_12c0;
 Color_UQ Color_12d0;
 game_stl::String Text_12e0;
 game_stl::String Text_1300;
 game_stl::String Text_1320;
 game_stl::String Text_1340;
 game_stl::String Text_1360;
 game_stl::Vector<void*> Pointer_Vector_1380;
 std::uint8_t Gap_1398[0x2c];
 Color_UQ Color_13c4;
 Color_UQ Color_13d4;
 std::uint8_t Gap_13e4[0x204];
 game_stl::Vector<void*> Pointer_Vector_15e8;
 game_stl::Vector<void*> Pointer_Vector_1600;
 game_stl::Vector<void*> Pointer_Vector_1618;
 game_stl::Vector<void*> Pointer_Vector_1630;
 Signal_Group_UQ Dynamic_Vector_1648;
 game_stl::Vector<void*> Pointer_Vector_1660;
 game_stl::Vector<void*> Pointer_Vector_1678;
 game_stl::Vector<void*> Pointer_Vector_1690;
 std::uint8_t Gap_16a8[0x8];
 game_stl::Vector<void*> Pointer_Vector_16b0;
 std::uint8_t Gap_16c8[0x8];
 game_stl::Vector<void*> Pointer_Vector_16d0;
 std::uint8_t Gap_16e8[0x10000];
 Color_UQ Color_116e8;
 Color_UQ Color_116f8;
 std::uint8_t Gap_11708[0x48];
 game_stl::String Text_11750;
 std::uint8_t Gap_11770[0x40];
 Signal_Group_UQ Dynamic_Vector_117b0;
 std::uint8_t Gap_117c8[0x8];
 Signal_Group_UQ Dynamic_Vector_117d0;
 std::uint8_t Gap_117e8[0x8];
 Interpolator_UQ Interpolator_117f0;
 std::uint8_t Gap_11818[0x10];
 Color_UQ Color_11828;
 std::uint8_t Gap_11838[0x80];
 game_stl::String Text_118b8;
 std::uint8_t Gap_118d8[0x40];
 game_stl::String Text_11918;
 std::uint8_t Gap_11938[0x10];
 game_stl::String Text_11948;
 std::uint8_t Gap_11968[0x10];
 game_stl::String Text_11978;
 std::uint8_t Gap_11998[0x10];
 game_stl::Vector<void*> Pointer_Vector_119a8;
 Signal_Group_UQ Dynamic_Vector_119c0;
 Signal_Group_UQ Dynamic_Vector_119d8;
 Signal_Group_UQ Dynamic_Vector_119f0;
 std::uint8_t Gap_11a08[0x8];
 game_stl::String Text_11a10;
 std::uint8_t Gap_11a30[0x4];
 Color_UQ Color_11a34;
 std::uint8_t Gap_11a44[0x4];
 game_stl::String Text_11a48;
 std::uint8_t Gap_11a68[0x4];
 Color_UQ Color_11a6c;
 Color_UQ Color_11a7c;
 Color_UQ Color_11a8c;
 Color_UQ Color_11a9c;
 Color_UQ Color_11aac;
 Color_UQ Color_11abc;
 Color_UQ Color_11acc;
 Color_UQ Color_11adc;
 Color_UQ Color_11aec;
 Color_UQ Color_11afc;
 std::uint8_t Gap_11b0c[0x4];
 game_stl::String Text_11b10;
 std::uint8_t Gap_11b30[0x18];
 game_stl::String Text_11b48;
 game_stl::String Text_11b68;
 game_stl::String Text_11b88;
 game_stl::String Text_11ba8;
 game_stl::String Text_11bc8;
 game_stl::String Text_11be8;
 game_stl::String Text_11c08;
 game_stl::String Text_11c28;
 game_stl::String Text_11c48;
 game_stl::String Text_11c68;
 game_stl::String Text_11c88;
 game_stl::String Text_11ca8;
 game_stl::String Text_11cc8;
 game_stl::String Text_11ce8;
 game_stl::String Text_11d08;
 game_stl::String Text_11d28;
 game_stl::String Text_11d48;
 game_stl::String Text_11d68;
 game_stl::String Text_11d88;
 game_stl::String Text_11da8;
 game_stl::String Text_11dc8;
 game_stl::String Text_11de8;
 game_stl::String Text_11e08;
 std::uint8_t Gap_11e28[0x1c];
 Color_UQ Color_11e44;
 std::uint8_t Gap_11e54[0x4];
 Color_UQ Color_11e58;
 std::uint8_t Gap_11e68[0x38];
 Signal_Group_UQ Dword_Vector_11ea0;
 std::uint8_t Gap_11eb8[0x18];
 Signal_Group_UQ Dword_Vector_11ed0;
 Signal_Group_UQ Dword_Vector_11ee8;
 Signal_Group_UQ Dword_Vector_11f00;
 Signal_Group_UQ Dword_Vector_11f18;
 Pointer_Pair_UQ Pair_11f30;
 Pointer_Pair_UQ Pair_11f40;
 std::uint8_t Gap_11f50[0xc];
 Color_UQ Color_11f5c;
 std::uint8_t Gap_11f6c[0x14];
 Signal_Group_UQ Dynamic_Vector_11f80;
 Signal_Group_UQ Dynamic_Vector_11f98;
 Signal_Group_UQ Dynamic_Vector_11fb0;
 Signal_Group_UQ Dynamic_Vector_11fc8;
 Signal_Group_UQ Dynamic_Vector_11fe0;
 Signal_Group_UQ Dynamic_Vector_11ff8;
 Signal_Group_UQ Dynamic_Vector_12010;
 Signal_Group_UQ Dynamic_Vector_12028;
 Pointer_Pair_UQ Pair_12040;
 game_stl::String Text_12050;
 game_stl::String Text_12070;
 std::uint8_t Gap_12090[0x8];
 Pointer_Pair_UQ Pair_12098;
 std::uint8_t Gap_120a8[0x10];
 Config_Map_UQ Config_Map_120b8;
 Config_Map_UQ Config_Map_120f8;
 std::uint8_t Gap_12138[0x10];
 game_stl::String Text_12148;
 game_stl::String Text_12168;
 game_stl::String Text_12188;
 game_stl::String Text_121a8;
 game_stl::String Text_121c8;
};
#pragma pack(pop)
static_assert(offsetof(Game_Constants_UQ,Loaded)==0x0);
static_assert(offsetof(Game_Constants_UQ,Owner)==0x8);
static_assert(offsetof(Game_Constants_UQ,Text_10)==0x10);
static_assert(offsetof(Game_Constants_UQ,Text_50)==0x50);
static_assert(offsetof(Game_Constants_UQ,Text_70)==0x70);
static_assert(offsetof(Game_Constants_UQ,Text_90)==0x90);
static_assert(offsetof(Game_Constants_UQ,Text_b0)==0xb0);
static_assert(offsetof(Game_Constants_UQ,Text_d0)==0xd0);
static_assert(offsetof(Game_Constants_UQ,Interpolator_128)==0x128);
static_assert(offsetof(Game_Constants_UQ,Interpolator_150)==0x150);
static_assert(offsetof(Game_Constants_UQ,Pair_1d0)==0x1d0);
static_assert(offsetof(Game_Constants_UQ,Pair_1e0)==0x1e0);
static_assert(offsetof(Game_Constants_UQ,Pair_1f0)==0x1f0);
static_assert(offsetof(Game_Constants_UQ,Pair_200)==0x200);
static_assert(offsetof(Game_Constants_UQ,Text_210)==0x210);
static_assert(offsetof(Game_Constants_UQ,Text_230)==0x230);
static_assert(offsetof(Game_Constants_UQ,Text_250)==0x250);
static_assert(offsetof(Game_Constants_UQ,Text_300)==0x300);
static_assert(offsetof(Game_Constants_UQ,Color_324)==0x324);
static_assert(offsetof(Game_Constants_UQ,Color_334)==0x334);
static_assert(offsetof(Game_Constants_UQ,Color_344)==0x344);
static_assert(offsetof(Game_Constants_UQ,Color_360)==0x360);
static_assert(offsetof(Game_Constants_UQ,Color_370)==0x370);
static_assert(offsetof(Game_Constants_UQ,Text_380)==0x380);
static_assert(offsetof(Game_Constants_UQ,Text_3a8)==0x3a8);
static_assert(offsetof(Game_Constants_UQ,Text_3d0)==0x3d0);
static_assert(offsetof(Game_Constants_UQ,Text_3f8)==0x3f8);
static_assert(offsetof(Game_Constants_UQ,Text_420)==0x420);
static_assert(offsetof(Game_Constants_UQ,Text_448)==0x448);
static_assert(offsetof(Game_Constants_UQ,Text_470)==0x470);
static_assert(offsetof(Game_Constants_UQ,Text_498)==0x498);
static_assert(offsetof(Game_Constants_UQ,Text_4c0)==0x4c0);
static_assert(offsetof(Game_Constants_UQ,Text_4e8)==0x4e8);
static_assert(offsetof(Game_Constants_UQ,Text_510)==0x510);
static_assert(offsetof(Game_Constants_UQ,Color_534)==0x534);
static_assert(offsetof(Game_Constants_UQ,Text_548)==0x548);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_600)==0x600);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_620)==0x620);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_638)==0x638);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_650)==0x650);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_668)==0x668);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_680)==0x680);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_698)==0x698);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_6b0)==0x6b0);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_6c8)==0x6c8);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_6e0)==0x6e0);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_700)==0x700);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_718)==0x718);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_730)==0x730);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_748)==0x748);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_760)==0x760);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_778)==0x778);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_790)==0x790);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_7a8)==0x7a8);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_7c0)==0x7c0);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_7d8)==0x7d8);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_7f0)==0x7f0);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_808)==0x808);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_820)==0x820);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_838)==0x838);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_850)==0x850);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_868)==0x868);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_880)==0x880);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_898)==0x898);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_8b0)==0x8b0);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_8c8)==0x8c8);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_8e0)==0x8e0);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_8f8)==0x8f8);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_910)==0x910);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_928)==0x928);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_940)==0x940);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_958)==0x958);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_970)==0x970);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_988)==0x988);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_9a0)==0x9a0);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_9b8)==0x9b8);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_9d0)==0x9d0);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_9e8)==0x9e8);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_a00)==0xa00);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_a18)==0xa18);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_a30)==0xa30);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_a48)==0xa48);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_a60)==0xa60);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_a78)==0xa78);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_a90)==0xa90);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_aa8)==0xaa8);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_ac0)==0xac0);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_ad8)==0xad8);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_af0)==0xaf0);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_b08)==0xb08);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_b20)==0xb20);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_b38)==0xb38);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_b50)==0xb50);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_b68)==0xb68);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_b80)==0xb80);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_b98)==0xb98);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_bb0)==0xbb0);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_bc8)==0xbc8);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_be0)==0xbe0);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_bf8)==0xbf8);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_c10)==0xc10);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_c28)==0xc28);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_c40)==0xc40);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_c58)==0xc58);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_c70)==0xc70);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_c88)==0xc88);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_ca0)==0xca0);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_cb8)==0xcb8);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_cd0)==0xcd0);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_ce8)==0xce8);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_d00)==0xd00);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_d18)==0xd18);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_d30)==0xd30);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_d48)==0xd48);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_d60)==0xd60);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_d78)==0xd78);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_d90)==0xd90);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_da8)==0xda8);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_dc0)==0xdc0);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_dd8)==0xdd8);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_df0)==0xdf0);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_e08)==0xe08);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_e20)==0xe20);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_e38)==0xe38);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_e50)==0xe50);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_e68)==0xe68);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_e80)==0xe80);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_e98)==0xe98);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_eb0)==0xeb0);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_ec8)==0xec8);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_ee0)==0xee0);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_ef8)==0xef8);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_f10)==0xf10);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_f28)==0xf28);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_f40)==0xf40);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_f58)==0xf58);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_f70)==0xf70);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_f88)==0xf88);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_fa0)==0xfa0);
static_assert(offsetof(Game_Constants_UQ,Text_fb8)==0xfb8);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_fd8)==0xfd8);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_ff0)==0xff0);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_1008)==0x1008);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_1020)==0x1020);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_1038)==0x1038);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_1050)==0x1050);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_1068)==0x1068);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_1080)==0x1080);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_1098)==0x1098);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_10b0)==0x10b0);
static_assert(offsetof(Game_Constants_UQ,Color_110c)==0x110c);
static_assert(offsetof(Game_Constants_UQ,Color_111c)==0x111c);
static_assert(offsetof(Game_Constants_UQ,Color_112c)==0x112c);
static_assert(offsetof(Game_Constants_UQ,Color_113c)==0x113c);
static_assert(offsetof(Game_Constants_UQ,Color_114c)==0x114c);
static_assert(offsetof(Game_Constants_UQ,Color_115c)==0x115c);
static_assert(offsetof(Game_Constants_UQ,Color_116c)==0x116c);
static_assert(offsetof(Game_Constants_UQ,Color_117c)==0x117c);
static_assert(offsetof(Game_Constants_UQ,Color_118c)==0x118c);
static_assert(offsetof(Game_Constants_UQ,Color_119c)==0x119c);
static_assert(offsetof(Game_Constants_UQ,Color_11ac)==0x11ac);
static_assert(offsetof(Game_Constants_UQ,Color_1250)==0x1250);
static_assert(offsetof(Game_Constants_UQ,Color_1260)==0x1260);
static_assert(offsetof(Game_Constants_UQ,Color_1270)==0x1270);
static_assert(offsetof(Game_Constants_UQ,Color_1280)==0x1280);
static_assert(offsetof(Game_Constants_UQ,Pointer_Pair_1290)==0x1290);
static_assert(offsetof(Game_Constants_UQ,Color_12a0)==0x12a0);
static_assert(offsetof(Game_Constants_UQ,Color_12b0)==0x12b0);
static_assert(offsetof(Game_Constants_UQ,Color_12c0)==0x12c0);
static_assert(offsetof(Game_Constants_UQ,Color_12d0)==0x12d0);
static_assert(offsetof(Game_Constants_UQ,Text_12e0)==0x12e0);
static_assert(offsetof(Game_Constants_UQ,Text_1300)==0x1300);
static_assert(offsetof(Game_Constants_UQ,Text_1320)==0x1320);
static_assert(offsetof(Game_Constants_UQ,Text_1340)==0x1340);
static_assert(offsetof(Game_Constants_UQ,Text_1360)==0x1360);
static_assert(offsetof(Game_Constants_UQ,Pointer_Vector_1380)==0x1380);
static_assert(offsetof(Game_Constants_UQ,Color_13c4)==0x13c4);
static_assert(offsetof(Game_Constants_UQ,Color_13d4)==0x13d4);
static_assert(offsetof(Game_Constants_UQ,Pointer_Vector_15e8)==0x15e8);
static_assert(offsetof(Game_Constants_UQ,Pointer_Vector_1600)==0x1600);
static_assert(offsetof(Game_Constants_UQ,Pointer_Vector_1618)==0x1618);
static_assert(offsetof(Game_Constants_UQ,Pointer_Vector_1630)==0x1630);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_1648)==0x1648);
static_assert(offsetof(Game_Constants_UQ,Pointer_Vector_1660)==0x1660);
static_assert(offsetof(Game_Constants_UQ,Pointer_Vector_1678)==0x1678);
static_assert(offsetof(Game_Constants_UQ,Pointer_Vector_1690)==0x1690);
static_assert(offsetof(Game_Constants_UQ,Pointer_Vector_16b0)==0x16b0);
static_assert(offsetof(Game_Constants_UQ,Pointer_Vector_16d0)==0x16d0);
static_assert(offsetof(Game_Constants_UQ,Color_116e8)==0x116e8);
static_assert(offsetof(Game_Constants_UQ,Color_116f8)==0x116f8);
static_assert(offsetof(Game_Constants_UQ,Text_11750)==0x11750);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_117b0)==0x117b0);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_117d0)==0x117d0);
static_assert(offsetof(Game_Constants_UQ,Interpolator_117f0)==0x117f0);
static_assert(offsetof(Game_Constants_UQ,Color_11828)==0x11828);
static_assert(offsetof(Game_Constants_UQ,Text_118b8)==0x118b8);
static_assert(offsetof(Game_Constants_UQ,Text_11918)==0x11918);
static_assert(offsetof(Game_Constants_UQ,Text_11948)==0x11948);
static_assert(offsetof(Game_Constants_UQ,Text_11978)==0x11978);
static_assert(offsetof(Game_Constants_UQ,Pointer_Vector_119a8)==0x119a8);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_119c0)==0x119c0);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_119d8)==0x119d8);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_119f0)==0x119f0);
static_assert(offsetof(Game_Constants_UQ,Text_11a10)==0x11a10);
static_assert(offsetof(Game_Constants_UQ,Color_11a34)==0x11a34);
static_assert(offsetof(Game_Constants_UQ,Text_11a48)==0x11a48);
static_assert(offsetof(Game_Constants_UQ,Color_11a6c)==0x11a6c);
static_assert(offsetof(Game_Constants_UQ,Color_11a7c)==0x11a7c);
static_assert(offsetof(Game_Constants_UQ,Color_11a8c)==0x11a8c);
static_assert(offsetof(Game_Constants_UQ,Color_11a9c)==0x11a9c);
static_assert(offsetof(Game_Constants_UQ,Color_11aac)==0x11aac);
static_assert(offsetof(Game_Constants_UQ,Color_11abc)==0x11abc);
static_assert(offsetof(Game_Constants_UQ,Color_11acc)==0x11acc);
static_assert(offsetof(Game_Constants_UQ,Color_11adc)==0x11adc);
static_assert(offsetof(Game_Constants_UQ,Color_11aec)==0x11aec);
static_assert(offsetof(Game_Constants_UQ,Color_11afc)==0x11afc);
static_assert(offsetof(Game_Constants_UQ,Text_11b10)==0x11b10);
static_assert(offsetof(Game_Constants_UQ,Text_11b48)==0x11b48);
static_assert(offsetof(Game_Constants_UQ,Text_11b68)==0x11b68);
static_assert(offsetof(Game_Constants_UQ,Text_11b88)==0x11b88);
static_assert(offsetof(Game_Constants_UQ,Text_11ba8)==0x11ba8);
static_assert(offsetof(Game_Constants_UQ,Text_11bc8)==0x11bc8);
static_assert(offsetof(Game_Constants_UQ,Text_11be8)==0x11be8);
static_assert(offsetof(Game_Constants_UQ,Text_11c08)==0x11c08);
static_assert(offsetof(Game_Constants_UQ,Text_11c28)==0x11c28);
static_assert(offsetof(Game_Constants_UQ,Text_11c48)==0x11c48);
static_assert(offsetof(Game_Constants_UQ,Text_11c68)==0x11c68);
static_assert(offsetof(Game_Constants_UQ,Text_11c88)==0x11c88);
static_assert(offsetof(Game_Constants_UQ,Text_11ca8)==0x11ca8);
static_assert(offsetof(Game_Constants_UQ,Text_11cc8)==0x11cc8);
static_assert(offsetof(Game_Constants_UQ,Text_11ce8)==0x11ce8);
static_assert(offsetof(Game_Constants_UQ,Text_11d08)==0x11d08);
static_assert(offsetof(Game_Constants_UQ,Text_11d28)==0x11d28);
static_assert(offsetof(Game_Constants_UQ,Text_11d48)==0x11d48);
static_assert(offsetof(Game_Constants_UQ,Text_11d68)==0x11d68);
static_assert(offsetof(Game_Constants_UQ,Text_11d88)==0x11d88);
static_assert(offsetof(Game_Constants_UQ,Text_11da8)==0x11da8);
static_assert(offsetof(Game_Constants_UQ,Text_11dc8)==0x11dc8);
static_assert(offsetof(Game_Constants_UQ,Text_11de8)==0x11de8);
static_assert(offsetof(Game_Constants_UQ,Text_11e08)==0x11e08);
static_assert(offsetof(Game_Constants_UQ,Color_11e44)==0x11e44);
static_assert(offsetof(Game_Constants_UQ,Color_11e58)==0x11e58);
static_assert(offsetof(Game_Constants_UQ,Dword_Vector_11ea0)==0x11ea0);
static_assert(offsetof(Game_Constants_UQ,Dword_Vector_11ed0)==0x11ed0);
static_assert(offsetof(Game_Constants_UQ,Dword_Vector_11ee8)==0x11ee8);
static_assert(offsetof(Game_Constants_UQ,Dword_Vector_11f00)==0x11f00);
static_assert(offsetof(Game_Constants_UQ,Dword_Vector_11f18)==0x11f18);
static_assert(offsetof(Game_Constants_UQ,Pair_11f30)==0x11f30);
static_assert(offsetof(Game_Constants_UQ,Pair_11f40)==0x11f40);
static_assert(offsetof(Game_Constants_UQ,Color_11f5c)==0x11f5c);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_11f80)==0x11f80);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_11f98)==0x11f98);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_11fb0)==0x11fb0);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_11fc8)==0x11fc8);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_11fe0)==0x11fe0);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_11ff8)==0x11ff8);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_12010)==0x12010);
static_assert(offsetof(Game_Constants_UQ,Dynamic_Vector_12028)==0x12028);
static_assert(offsetof(Game_Constants_UQ,Pair_12040)==0x12040);
static_assert(offsetof(Game_Constants_UQ,Text_12050)==0x12050);
static_assert(offsetof(Game_Constants_UQ,Text_12070)==0x12070);
static_assert(offsetof(Game_Constants_UQ,Pair_12098)==0x12098);
static_assert(offsetof(Game_Constants_UQ,Config_Map_120b8)==0x120b8);
static_assert(offsetof(Game_Constants_UQ,Config_Map_120f8)==0x120f8);
static_assert(offsetof(Game_Constants_UQ,Text_12148)==0x12148);
static_assert(offsetof(Game_Constants_UQ,Text_12168)==0x12168);
static_assert(offsetof(Game_Constants_UQ,Text_12188)==0x12188);
static_assert(offsetof(Game_Constants_UQ,Text_121a8)==0x121a8);
static_assert(offsetof(Game_Constants_UQ,Text_121c8)==0x121c8);
}
namespace leaf {
// PE unwind record 1409414d0 has flags 0: no exception cleanup handler.
void* Construct_Game_Constants_UQ(void* self) {
 std::memset(self,0,engine::config::Game_Constants_Extent);
 auto* config=static_cast<Game_Constants_UQ*>(self);
 config->Text_50.Capacity = 15;
 config->Text_50.Pointer = nullptr;
 config->Text_50.Size = 0;
 config->Text_70.Pointer = nullptr;
 config->Text_70.Size = 0;
 config->Text_90.Pointer = nullptr;
 config->Text_90.Size = 0;
 config->Text_b0.Pointer = nullptr;
 config->Text_b0.Size = 0;
 config->Text_d0.Pointer = nullptr;
 config->Text_d0.Size = 0;
 engine::factions::Install_Interpolator_Table(&config->Interpolator_128);
 config->Interpolator_128.Enabled = 0;
 config->Interpolator_128.Samples.First = nullptr;
 config->Interpolator_128.Samples.Last = nullptr;
 config->Interpolator_128.Samples.End = nullptr;
 engine::camera::Install_Cubic_Interpolator_Table(&config->Interpolator_150);
 config->Interpolator_150.Enabled = 0;
 config->Interpolator_150.Samples.First = nullptr;
 config->Interpolator_150.Samples.Last = nullptr;
 config->Interpolator_150.Samples.End = nullptr;
 config->Text_70.Capacity = 15;
 config->Text_90.Capacity = 15;
 config->Text_b0.Capacity = 15;
 config->Text_d0.Capacity = 15;
 config->Text_10.Pointer = nullptr;
 config->Text_10.Size = 0;
 config->Text_10.Capacity = 15;
 Clear_Pair16_Base(&config->Pair_1d0);
 Clear_Pair16_Base(&config->Pair_1e0);
 Clear_Pair16_Base(&config->Pair_1f0);
 Clear_Pair16_Base(&config->Pair_200);
 config->Text_210.Pointer = nullptr;
 config->Text_210.Size = 0;
 config->Text_210.Capacity = 15;
 config->Text_230.Pointer = nullptr;
 config->Text_230.Size = 0;
 config->Text_230.Capacity = 15;
 config->Text_250.Pointer = nullptr;
 config->Text_250.Size = 0;
 config->Text_250.Capacity = 15;
 config->Text_300.Pointer = nullptr;
 config->Text_300.Size = 0;
 config->Text_300.Capacity = 15;
 Float4_Set_One(config->Color_324.Values);
 Float4_Set_One(config->Color_334.Values);
 Float4_Set_One(config->Color_344.Values);
 Float4_Set_One(config->Color_360.Values);
 Float4_Set_One(config->Color_370.Values);
 config->Text_380.Pointer = nullptr;
 config->Text_380.Size = 0;
 config->Text_380.Capacity = 15;
 config->Text_3a8.Pointer = nullptr;
 config->Text_3a8.Size = 0;
 config->Text_3a8.Capacity = 15;
 config->Text_3d0.Pointer = nullptr;
 config->Text_3d0.Size = 0;
 config->Text_3d0.Capacity = 15;
 config->Text_3f8.Pointer = nullptr;
 config->Text_3f8.Size = 0;
 config->Text_3f8.Capacity = 15;
 config->Text_420.Pointer = nullptr;
 config->Text_420.Size = 0;
 config->Text_420.Capacity = 15;
 config->Text_448.Pointer = nullptr;
 config->Text_448.Size = 0;
 config->Text_448.Capacity = 15;
 config->Text_470.Pointer = nullptr;
 config->Text_470.Size = 0;
 config->Text_470.Capacity = 15;
 config->Text_498.Pointer = nullptr;
 config->Text_498.Size = 0;
 config->Text_498.Capacity = 15;
 config->Text_4c0.Pointer = nullptr;
 config->Text_4c0.Size = 0;
 config->Text_4c0.Capacity = 15;
 config->Text_4e8.Pointer = nullptr;
 config->Text_4e8.Size = 0;
 config->Text_4e8.Capacity = 15;
 config->Text_510.Pointer = nullptr;
 config->Text_510.Size = 0;
 config->Text_510.Capacity = 15;
 Float4_Set_One(config->Color_534.Values);
 config->Text_548.Pointer = nullptr;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_600,engine::modes::Vector_Kind::Strings);
 config->Text_548.Size = 0;
 config->Text_548.Capacity = 15;
 config->Dynamic_Vector_600.Values = nullptr;
 config->Dynamic_Vector_600.Count = 0; config->Dynamic_Vector_600.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_620,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_620.Values = nullptr;
 config->Dynamic_Vector_620.Count = 0; config->Dynamic_Vector_620.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_638,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_638.Values = nullptr;
 config->Dynamic_Vector_638.Count = 0; config->Dynamic_Vector_638.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_650,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_650.Values = nullptr;
 config->Dynamic_Vector_650.Count = 0; config->Dynamic_Vector_650.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_668,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_668.Values = nullptr;
 config->Dynamic_Vector_668.Count = 0; config->Dynamic_Vector_668.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_680,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_680.Values = nullptr;
 config->Dynamic_Vector_680.Count = 0; config->Dynamic_Vector_680.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_698,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_698.Values = nullptr;
 config->Dynamic_Vector_698.Count = 0; config->Dynamic_Vector_698.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_6b0,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_6b0.Values = nullptr;
 config->Dynamic_Vector_6b0.Count = 0; config->Dynamic_Vector_6b0.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_6c8,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_6c8.Values = nullptr;
 config->Dynamic_Vector_6c8.Count = 0; config->Dynamic_Vector_6c8.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_6e0,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_6e0.Values = nullptr;
 config->Dynamic_Vector_6e0.Count = 0; config->Dynamic_Vector_6e0.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_700,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_700.Values = nullptr;
 config->Dynamic_Vector_700.Count = 0; config->Dynamic_Vector_700.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_718,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_718.Values = nullptr;
 config->Dynamic_Vector_718.Count = 0; config->Dynamic_Vector_718.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_730,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_730.Values = nullptr;
 config->Dynamic_Vector_730.Count = 0; config->Dynamic_Vector_730.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_748,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_748.Values = nullptr;
 config->Dynamic_Vector_748.Count = 0; config->Dynamic_Vector_748.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_760,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_760.Values = nullptr;
 config->Dynamic_Vector_760.Count = 0; config->Dynamic_Vector_760.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_778,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_778.Values = nullptr;
 config->Dynamic_Vector_778.Count = 0; config->Dynamic_Vector_778.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_790,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_790.Values = nullptr;
 config->Dynamic_Vector_790.Count = 0; config->Dynamic_Vector_790.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_7a8,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_7a8.Values = nullptr;
 config->Dynamic_Vector_7a8.Count = 0; config->Dynamic_Vector_7a8.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_7c0,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_7c0.Values = nullptr;
 config->Dynamic_Vector_7c0.Count = 0; config->Dynamic_Vector_7c0.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_7d8,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_7d8.Values = nullptr;
 config->Dynamic_Vector_7d8.Count = 0; config->Dynamic_Vector_7d8.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_7f0,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_7f0.Values = nullptr;
 config->Dynamic_Vector_7f0.Count = 0; config->Dynamic_Vector_7f0.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_808,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_808.Values = nullptr;
 config->Dynamic_Vector_808.Count = 0; config->Dynamic_Vector_808.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_820,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_820.Values = nullptr;
 config->Dynamic_Vector_820.Count = 0; config->Dynamic_Vector_820.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_838,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_838.Values = nullptr;
 config->Dynamic_Vector_838.Count = 0; config->Dynamic_Vector_838.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_850,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_850.Values = nullptr;
 config->Dynamic_Vector_850.Count = 0; config->Dynamic_Vector_850.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_868,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_868.Values = nullptr;
 config->Dynamic_Vector_868.Count = 0; config->Dynamic_Vector_868.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_880,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_880.Values = nullptr;
 config->Dynamic_Vector_880.Count = 0; config->Dynamic_Vector_880.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_898,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_898.Values = nullptr;
 config->Dynamic_Vector_898.Count = 0; config->Dynamic_Vector_898.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_8b0,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_8b0.Values = nullptr;
 config->Dynamic_Vector_8b0.Count = 0; config->Dynamic_Vector_8b0.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_8c8,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_8c8.Values = nullptr;
 config->Dynamic_Vector_8c8.Count = 0; config->Dynamic_Vector_8c8.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_8e0,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_8e0.Values = nullptr;
 config->Dynamic_Vector_8e0.Count = 0; config->Dynamic_Vector_8e0.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_8f8,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_8f8.Values = nullptr;
 config->Dynamic_Vector_8f8.Count = 0; config->Dynamic_Vector_8f8.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_910,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_910.Values = nullptr;
 config->Dynamic_Vector_910.Count = 0; config->Dynamic_Vector_910.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_928,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_928.Values = nullptr;
 config->Dynamic_Vector_928.Count = 0; config->Dynamic_Vector_928.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_940,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_940.Values = nullptr;
 config->Dynamic_Vector_940.Count = 0; config->Dynamic_Vector_940.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_958,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_958.Values = nullptr;
 config->Dynamic_Vector_958.Count = 0; config->Dynamic_Vector_958.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_970,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_970.Values = nullptr;
 config->Dynamic_Vector_970.Count = 0; config->Dynamic_Vector_970.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_988,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_988.Values = nullptr;
 config->Dynamic_Vector_988.Count = 0; config->Dynamic_Vector_988.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_9a0,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_9a0.Values = nullptr;
 config->Dynamic_Vector_9a0.Count = 0; config->Dynamic_Vector_9a0.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_9b8,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_9b8.Values = nullptr;
 config->Dynamic_Vector_9b8.Count = 0; config->Dynamic_Vector_9b8.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_9d0,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_9d0.Values = nullptr;
 config->Dynamic_Vector_9d0.Count = 0; config->Dynamic_Vector_9d0.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_9e8,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_9e8.Values = nullptr;
 config->Dynamic_Vector_9e8.Count = 0; config->Dynamic_Vector_9e8.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_a00,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_a00.Values = nullptr;
 config->Dynamic_Vector_a00.Count = 0; config->Dynamic_Vector_a00.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_a18,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_a18.Values = nullptr;
 config->Dynamic_Vector_a18.Count = 0; config->Dynamic_Vector_a18.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_a30,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_a30.Values = nullptr;
 config->Dynamic_Vector_a30.Count = 0; config->Dynamic_Vector_a30.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_a48,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_a48.Values = nullptr;
 config->Dynamic_Vector_a48.Count = 0; config->Dynamic_Vector_a48.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_a60,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_a60.Values = nullptr;
 config->Dynamic_Vector_a60.Count = 0; config->Dynamic_Vector_a60.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_a78,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_a78.Values = nullptr;
 config->Dynamic_Vector_a78.Count = 0; config->Dynamic_Vector_a78.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_a90,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_a90.Values = nullptr;
 config->Dynamic_Vector_a90.Count = 0; config->Dynamic_Vector_a90.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_aa8,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_aa8.Values = nullptr;
 config->Dynamic_Vector_aa8.Count = 0; config->Dynamic_Vector_aa8.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_ac0,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_ac0.Values = nullptr;
 config->Dynamic_Vector_ac0.Count = 0; config->Dynamic_Vector_ac0.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_ad8,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_ad8.Values = nullptr;
 config->Dynamic_Vector_ad8.Count = 0; config->Dynamic_Vector_ad8.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_af0,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_af0.Values = nullptr;
 config->Dynamic_Vector_af0.Count = 0; config->Dynamic_Vector_af0.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_b08,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_b08.Values = nullptr;
 config->Dynamic_Vector_b08.Count = 0; config->Dynamic_Vector_b08.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_b20,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_b20.Values = nullptr;
 config->Dynamic_Vector_b20.Count = 0; config->Dynamic_Vector_b20.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_b38,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_b38.Values = nullptr;
 config->Dynamic_Vector_b38.Count = 0; config->Dynamic_Vector_b38.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_b50,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_b50.Values = nullptr;
 config->Dynamic_Vector_b50.Count = 0; config->Dynamic_Vector_b50.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_b68,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_b68.Values = nullptr;
 config->Dynamic_Vector_b68.Count = 0; config->Dynamic_Vector_b68.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_b80,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_b80.Values = nullptr;
 config->Dynamic_Vector_b80.Count = 0; config->Dynamic_Vector_b80.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_b98,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_b98.Values = nullptr;
 config->Dynamic_Vector_b98.Count = 0; config->Dynamic_Vector_b98.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_bb0,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_bb0.Values = nullptr;
 config->Dynamic_Vector_bb0.Count = 0; config->Dynamic_Vector_bb0.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_bc8,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_bc8.Values = nullptr;
 config->Dynamic_Vector_bc8.Count = 0; config->Dynamic_Vector_bc8.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_be0,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_be0.Values = nullptr;
 config->Dynamic_Vector_be0.Count = 0; config->Dynamic_Vector_be0.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_bf8,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_bf8.Values = nullptr;
 config->Dynamic_Vector_bf8.Count = 0; config->Dynamic_Vector_bf8.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_c10,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_c10.Values = nullptr;
 config->Dynamic_Vector_c10.Count = 0; config->Dynamic_Vector_c10.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_c28,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_c28.Values = nullptr;
 config->Dynamic_Vector_c28.Count = 0; config->Dynamic_Vector_c28.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_c40,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_c40.Values = nullptr;
 config->Dynamic_Vector_c40.Count = 0; config->Dynamic_Vector_c40.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_c58,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_c58.Values = nullptr;
 config->Dynamic_Vector_c58.Count = 0; config->Dynamic_Vector_c58.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_c70,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_c70.Values = nullptr;
 config->Dynamic_Vector_c70.Count = 0; config->Dynamic_Vector_c70.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_c88,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_c88.Values = nullptr;
 config->Dynamic_Vector_c88.Count = 0; config->Dynamic_Vector_c88.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_ca0,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_ca0.Values = nullptr;
 config->Dynamic_Vector_ca0.Count = 0; config->Dynamic_Vector_ca0.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_cb8,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_cb8.Values = nullptr;
 config->Dynamic_Vector_cb8.Count = 0; config->Dynamic_Vector_cb8.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_cd0,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_cd0.Values = nullptr;
 config->Dynamic_Vector_cd0.Count = 0; config->Dynamic_Vector_cd0.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_ce8,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_ce8.Values = nullptr;
 config->Dynamic_Vector_ce8.Count = 0; config->Dynamic_Vector_ce8.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_d00,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_d00.Values = nullptr;
 config->Dynamic_Vector_d00.Count = 0; config->Dynamic_Vector_d00.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_d18,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_d18.Values = nullptr;
 config->Dynamic_Vector_d18.Count = 0; config->Dynamic_Vector_d18.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_d30,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_d30.Values = nullptr;
 config->Dynamic_Vector_d30.Count = 0; config->Dynamic_Vector_d30.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_d48,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_d48.Values = nullptr;
 config->Dynamic_Vector_d48.Count = 0; config->Dynamic_Vector_d48.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_d60,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_d60.Values = nullptr;
 config->Dynamic_Vector_d60.Count = 0; config->Dynamic_Vector_d60.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_d78,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_d78.Values = nullptr;
 config->Dynamic_Vector_d78.Count = 0; config->Dynamic_Vector_d78.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_d90,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_d90.Values = nullptr;
 config->Dynamic_Vector_d90.Count = 0; config->Dynamic_Vector_d90.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_da8,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_da8.Values = nullptr;
 config->Dynamic_Vector_da8.Count = 0; config->Dynamic_Vector_da8.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_dc0,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_dc0.Values = nullptr;
 config->Dynamic_Vector_dc0.Count = 0; config->Dynamic_Vector_dc0.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_dd8,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_dd8.Values = nullptr;
 config->Dynamic_Vector_dd8.Count = 0; config->Dynamic_Vector_dd8.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_df0,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_df0.Values = nullptr;
 config->Dynamic_Vector_df0.Count = 0; config->Dynamic_Vector_df0.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_e08,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_e08.Values = nullptr;
 config->Dynamic_Vector_e08.Count = 0; config->Dynamic_Vector_e08.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_e20,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_e20.Values = nullptr;
 config->Dynamic_Vector_e20.Count = 0; config->Dynamic_Vector_e20.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_e38,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_e38.Values = nullptr;
 config->Dynamic_Vector_e38.Count = 0; config->Dynamic_Vector_e38.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_e50,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_e50.Values = nullptr;
 config->Dynamic_Vector_e50.Count = 0; config->Dynamic_Vector_e50.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_e68,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_e68.Values = nullptr;
 config->Dynamic_Vector_e68.Count = 0; config->Dynamic_Vector_e68.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_e80,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_e80.Values = nullptr;
 config->Dynamic_Vector_e80.Count = 0; config->Dynamic_Vector_e80.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_e98,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_e98.Values = nullptr;
 config->Dynamic_Vector_e98.Count = 0; config->Dynamic_Vector_e98.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_eb0,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_eb0.Values = nullptr;
 config->Dynamic_Vector_eb0.Count = 0; config->Dynamic_Vector_eb0.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_ec8,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_ec8.Values = nullptr;
 config->Dynamic_Vector_ec8.Count = 0; config->Dynamic_Vector_ec8.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_ee0,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_ee0.Values = nullptr;
 config->Dynamic_Vector_ee0.Count = 0; config->Dynamic_Vector_ee0.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_ef8,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_ef8.Values = nullptr;
 config->Dynamic_Vector_ef8.Count = 0; config->Dynamic_Vector_ef8.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_f10,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_f10.Values = nullptr;
 config->Dynamic_Vector_f10.Count = 0; config->Dynamic_Vector_f10.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_f28,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_f28.Values = nullptr;
 config->Dynamic_Vector_f28.Count = 0; config->Dynamic_Vector_f28.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_f40,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_f40.Values = nullptr;
 config->Dynamic_Vector_f40.Count = 0; config->Dynamic_Vector_f40.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_f58,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_f58.Values = nullptr;
 config->Dynamic_Vector_f58.Count = 0; config->Dynamic_Vector_f58.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_f70,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_f70.Values = nullptr;
 config->Dynamic_Vector_f70.Count = 0; config->Dynamic_Vector_f70.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_f88,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_f88.Values = nullptr;
 config->Dynamic_Vector_f88.Count = 0; config->Dynamic_Vector_f88.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_fa0,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_fa0.Values = nullptr;
 config->Dynamic_Vector_fa0.Count = 0; config->Dynamic_Vector_fa0.Capacity = 0;
 config->Text_fb8.Pointer = nullptr;
 config->Text_fb8.Size = 0;
 config->Text_fb8.Capacity = 15;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_fd8,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_fd8.Values = nullptr;
 config->Dynamic_Vector_fd8.Count = 0; config->Dynamic_Vector_fd8.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_ff0,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_ff0.Values = nullptr;
 config->Dynamic_Vector_ff0.Count = 0; config->Dynamic_Vector_ff0.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_1008,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_1008.Values = nullptr;
 config->Dynamic_Vector_1008.Count = 0; config->Dynamic_Vector_1008.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_1020,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_1020.Values = nullptr;
 config->Dynamic_Vector_1020.Count = 0; config->Dynamic_Vector_1020.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_1038,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_1038.Values = nullptr;
 config->Dynamic_Vector_1038.Count = 0; config->Dynamic_Vector_1038.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_1050,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_1050.Values = nullptr;
 config->Dynamic_Vector_1050.Count = 0; config->Dynamic_Vector_1050.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_1068,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_1068.Values = nullptr;
 config->Dynamic_Vector_1068.Count = 0; config->Dynamic_Vector_1068.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_1080,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_1080.Values = nullptr;
 config->Dynamic_Vector_1080.Count = 0; config->Dynamic_Vector_1080.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_1098,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_1098.Values = nullptr;
 config->Dynamic_Vector_1098.Count = 0; config->Dynamic_Vector_1098.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_10b0,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_10b0.Values = nullptr;
 config->Dynamic_Vector_10b0.Count = 0; config->Dynamic_Vector_10b0.Capacity = 0;
 Float4_Set_One(config->Color_110c.Values);
 Float4_Set_One(config->Color_111c.Values);
 Float4_Set_One(config->Color_112c.Values);
 Float4_Set_One(config->Color_113c.Values);
 Float4_Set_One(config->Color_114c.Values);
 Float4_Set_One(config->Color_115c.Values);
 Float4_Set_One(config->Color_116c.Values);
 Float4_Set_One(config->Color_117c.Values);
 Float4_Set_One(config->Color_118c.Values);
 Float4_Set_One(config->Color_119c.Values);
 Float4_Set_One(config->Color_11ac.Values);
 Float4_Set_One(config->Color_1250.Values);
 Float4_Set_One(config->Color_1260.Values);
 Float4_Set_One(config->Color_1270.Values);
 Float4_Set_One(config->Color_1280.Values);
 config->Pointer_Pair_1290.First = nullptr;
 config->Pointer_Pair_1290.Second = nullptr;
 Float4_Set_One(config->Color_12a0.Values);
 Float4_Set_One(config->Color_12b0.Values);
 Float4_Set_One(config->Color_12c0.Values);
 Float4_Set_One(config->Color_12d0.Values);
 config->Text_12e0.Pointer = nullptr;
 config->Text_12e0.Size = 0;
 config->Text_12e0.Capacity = 15;
 config->Text_1300.Pointer = nullptr;
 config->Text_1300.Size = 0;
 config->Text_1300.Capacity = 15;
 config->Text_1320.Pointer = nullptr;
 config->Text_1320.Size = 0;
 config->Text_1320.Capacity = 15;
 config->Text_1340.Pointer = nullptr;
 config->Text_1340.Size = 0;
 config->Text_1340.Capacity = 15;
 config->Text_1360.Pointer = nullptr;
 config->Text_1360.Size = 0;
 config->Text_1360.Capacity = 15;
 config->Pointer_Vector_1380.First = nullptr;
 config->Pointer_Vector_1380.Last = nullptr;
 config->Pointer_Vector_1380.End = nullptr;
 Float4_Set_One(config->Color_13c4.Values);
 Float4_Set_One(config->Color_13d4.Values);
 config->Pointer_Vector_15e8.First = nullptr;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_1648,engine::modes::Vector_Kind::Indices);
 config->Pointer_Vector_15e8.Last = nullptr;
 config->Pointer_Vector_15e8.End = nullptr;
 config->Pointer_Vector_1600.First = nullptr;
 config->Pointer_Vector_1600.Last = nullptr;
 config->Pointer_Vector_1600.End = nullptr;
 config->Pointer_Vector_1618.First = nullptr;
 config->Pointer_Vector_1618.Last = nullptr;
 config->Pointer_Vector_1618.End = nullptr;
 config->Pointer_Vector_1630.First = nullptr;
 config->Pointer_Vector_1630.Last = nullptr;
 config->Pointer_Vector_1630.End = nullptr;
 config->Dynamic_Vector_1648.Values = nullptr;
 config->Dynamic_Vector_1648.Count = 0; config->Dynamic_Vector_1648.Capacity = 0;
 config->Pointer_Vector_1660.First = nullptr;
 config->Pointer_Vector_1660.Last = nullptr;
 config->Pointer_Vector_1660.End = nullptr;
 config->Pointer_Vector_1678.First = nullptr;
 config->Pointer_Vector_1678.Last = nullptr;
 config->Pointer_Vector_1678.End = nullptr;
 config->Pointer_Vector_1690.First = nullptr;
 config->Pointer_Vector_1690.Last = nullptr;
 config->Pointer_Vector_1690.End = nullptr;
 config->Pointer_Vector_16b0.First = nullptr;
 config->Pointer_Vector_16b0.Last = nullptr;
 config->Pointer_Vector_16b0.End = nullptr;
 config->Pointer_Vector_16d0.First = nullptr;
 config->Pointer_Vector_16d0.Last = nullptr;
 config->Pointer_Vector_16d0.End = nullptr;
 Float4_Set_One(config->Color_116e8.Values);
 Float4_Set_One(config->Color_116f8.Values);
 config->Text_11750.Pointer = nullptr;
 config->Text_11750.Size = 0;
 config->Text_11750.Capacity = 15;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_117b0,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_117b0.Values = nullptr;
 config->Dynamic_Vector_117b0.Count = 0; config->Dynamic_Vector_117b0.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_117d0,engine::modes::Vector_Kind::Indices);
 config->Dynamic_Vector_117d0.Values = nullptr;
 config->Dynamic_Vector_117d0.Count = 0; config->Dynamic_Vector_117d0.Capacity = 0;
 engine::camera::Install_Cubic_Interpolator_Table(&config->Interpolator_117f0);
 config->Interpolator_117f0.Enabled = 0;
 config->Interpolator_117f0.Samples.First = nullptr;
 config->Interpolator_117f0.Samples.Last = nullptr;
 config->Interpolator_117f0.Samples.End = nullptr;
 Float4_Set_One(config->Color_11828.Values);
 config->Text_118b8.Pointer = nullptr;
 config->Text_118b8.Size = 0;
 config->Text_118b8.Capacity = 15;
 config->Text_11918.Pointer = nullptr;
 config->Text_11918.Size = 0;
 config->Text_11918.Capacity = 15;
 config->Text_11948.Pointer = nullptr;
 config->Text_11948.Size = 0;
 config->Text_11948.Capacity = 15;
 config->Text_11978.Pointer = nullptr;
 config->Text_11978.Size = 0;
 config->Text_11978.Capacity = 15;
 config->Pointer_Vector_119a8.First = nullptr;
 config->Pointer_Vector_119a8.Last = nullptr;
 config->Pointer_Vector_119a8.End = nullptr;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_119c0,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_119c0.Values = nullptr;
 config->Dynamic_Vector_119c0.Count = 0; config->Dynamic_Vector_119c0.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_119d8,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_119d8.Values = nullptr;
 config->Dynamic_Vector_119d8.Count = 0; config->Dynamic_Vector_119d8.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_119f0,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_119f0.Values = nullptr;
 config->Dynamic_Vector_119f0.Count = 0; config->Dynamic_Vector_119f0.Capacity = 0;
 config->Text_11a10.Pointer = nullptr;
 config->Text_11a10.Size = 0;
 config->Text_11a10.Capacity = 15;
 Float4_Set_One(config->Color_11a34.Values);
 config->Text_11a48.Pointer = nullptr;
 config->Text_11a48.Size = 0;
 config->Text_11a48.Capacity = 15;
 Float4_Set_One(config->Color_11a6c.Values);
 Float4_Set_One(config->Color_11a7c.Values);
 Float4_Set_One(config->Color_11a8c.Values);
 Float4_Set_One(config->Color_11a9c.Values);
 Float4_Set_One(config->Color_11aac.Values);
 Float4_Set_One(config->Color_11abc.Values);
 Float4_Set_One(config->Color_11acc.Values);
 Float4_Set_One(config->Color_11adc.Values);
 Float4_Set_One(config->Color_11aec.Values);
 Float4_Set_One(config->Color_11afc.Values);
 config->Text_11b10.Pointer = nullptr;
 config->Text_11b10.Size = 0;
 config->Text_11b10.Capacity = 15;
 config->Text_11b48.Pointer = nullptr;
 config->Text_11b48.Size = 0;
 config->Text_11b48.Capacity = 15;
 config->Text_11b68.Pointer = nullptr;
 config->Text_11b68.Size = 0;
 config->Text_11b68.Capacity = 15;
 config->Text_11b68.Buffer[0] = 0;
 config->Text_11b88.Pointer = nullptr;
 config->Text_11b88.Size = 0;
 config->Text_11b88.Capacity = 15;
 config->Text_11b88.Buffer[0] = 0;
 config->Text_11ba8.Pointer = nullptr;
 config->Text_11ba8.Size = 0;
 config->Text_11ba8.Capacity = 15;
 config->Text_11ba8.Buffer[0] = 0;
 config->Text_11bc8.Pointer = nullptr;
 config->Text_11bc8.Size = 0;
 config->Text_11bc8.Capacity = 15;
 config->Text_11bc8.Buffer[0] = 0;
 config->Text_11be8.Pointer = nullptr;
 config->Text_11be8.Size = 0;
 config->Text_11be8.Capacity = 15;
 config->Text_11be8.Buffer[0] = 0;
 config->Text_11c08.Pointer = nullptr;
 config->Text_11c08.Size = 0;
 config->Text_11c08.Capacity = 15;
 config->Text_11c08.Buffer[0] = 0;
 config->Text_11c28.Pointer = nullptr;
 config->Text_11c28.Size = 0;
 config->Text_11c28.Capacity = 15;
 config->Text_11c28.Buffer[0] = 0;
 config->Text_11c48.Pointer = nullptr;
 config->Text_11c48.Size = 0;
 config->Text_11c48.Capacity = 15;
 config->Text_11c48.Buffer[0] = 0;
 config->Text_11c68.Pointer = nullptr;
 config->Text_11c68.Size = 0;
 config->Text_11c68.Capacity = 15;
 config->Text_11c68.Buffer[0] = 0;
 config->Text_11c88.Pointer = nullptr;
 config->Text_11c88.Size = 0;
 config->Text_11c88.Capacity = 15;
 config->Text_11c88.Buffer[0] = 0;
 config->Text_11ca8.Pointer = nullptr;
 config->Text_11ca8.Size = 0;
 config->Text_11ca8.Capacity = 15;
 config->Text_11cc8.Pointer = nullptr;
 config->Text_11cc8.Size = 0;
 config->Text_11cc8.Capacity = 15;
 config->Text_11ce8.Pointer = nullptr;
 config->Text_11ce8.Size = 0;
 config->Text_11ce8.Capacity = 15;
 config->Text_11ce8.Buffer[0] = 0;
 config->Text_11d08.Pointer = nullptr;
 config->Text_11d08.Size = 0;
 config->Text_11d08.Capacity = 15;
 config->Text_11d08.Buffer[0] = 0;
 config->Text_11d28.Pointer = nullptr;
 config->Text_11d28.Size = 0;
 config->Text_11d28.Capacity = 15;
 config->Text_11d28.Buffer[0] = 0;
 config->Text_11d48.Pointer = nullptr;
 config->Text_11d48.Size = 0;
 config->Text_11d48.Capacity = 15;
 config->Text_11d48.Buffer[0] = 0;
 config->Text_11d68.Pointer = nullptr;
 config->Text_11d68.Size = 0;
 config->Text_11d68.Capacity = 15;
 config->Text_11d68.Buffer[0] = 0;
 config->Text_11d88.Pointer = nullptr;
 config->Text_11d88.Size = 0;
 config->Text_11d88.Capacity = 15;
 config->Text_11d88.Buffer[0] = 0;
 config->Text_11da8.Pointer = nullptr;
 config->Text_11da8.Size = 0;
 config->Text_11da8.Capacity = 15;
 config->Text_11da8.Buffer[0] = 0;
 config->Text_11dc8.Pointer = nullptr;
 config->Text_11dc8.Size = 0;
 config->Text_11dc8.Capacity = 15;
 config->Text_11dc8.Buffer[0] = 0;
 config->Text_11de8.Pointer = nullptr;
 config->Text_11de8.Size = 0;
 config->Text_11de8.Capacity = 15;
 config->Text_11de8.Buffer[0] = 0;
 config->Text_11e08.Pointer = nullptr;
 config->Text_11e08.Size = 0;
 config->Text_11e08.Capacity = 15;
 config->Text_11e08.Buffer[0] = 0;
 Float4_Set_One(config->Color_11e44.Values);
 Float4_Set_One(config->Color_11e58.Values);
 gameobject::Construct_Type_Indices(&config->Dword_Vector_11ea0,0,0);
 gameobject::Construct_Type_Floats(&config->Dword_Vector_11ed0,0,0);
 gameobject::Construct_Type_Floats(&config->Dword_Vector_11ee8,0,0);
 gameobject::Construct_Type_Floats(&config->Dword_Vector_11f00,0,0);
 gameobject::Construct_Type_Floats(&config->Dword_Vector_11f18,0,0);
 Clear_Pair16_Base(&config->Pair_11f30);
 Clear_Pair16_Base(&config->Pair_11f40);
 Float4_Set_One(config->Color_11f5c.Values);
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_11f80,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_11f80.Values = nullptr;
 config->Dynamic_Vector_11f80.Count = 0; config->Dynamic_Vector_11f80.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_11f98,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_11f98.Values = nullptr;
 config->Dynamic_Vector_11f98.Count = 0; config->Dynamic_Vector_11f98.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_11fb0,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_11fb0.Values = nullptr;
 config->Dynamic_Vector_11fb0.Count = 0; config->Dynamic_Vector_11fb0.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_11fc8,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_11fc8.Values = nullptr;
 config->Dynamic_Vector_11fc8.Count = 0; config->Dynamic_Vector_11fc8.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_11fe0,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_11fe0.Values = nullptr;
 config->Dynamic_Vector_11fe0.Count = 0; config->Dynamic_Vector_11fe0.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_11ff8,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_11ff8.Values = nullptr;
 config->Dynamic_Vector_11ff8.Count = 0; config->Dynamic_Vector_11ff8.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_12010,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_12010.Values = nullptr;
 config->Dynamic_Vector_12010.Count = 0; config->Dynamic_Vector_12010.Capacity = 0;
 engine::modes::Install_Vector_Table(&config->Dynamic_Vector_12028,engine::modes::Vector_Kind::Strings);
 config->Dynamic_Vector_12028.Values = nullptr;
 config->Dynamic_Vector_12028.Count = 0; config->Dynamic_Vector_12028.Capacity = 0;
 Clear_Pair16_Base(&config->Pair_12040);
 config->Text_12050.Pointer = nullptr;
 config->Text_12050.Size = 0;
 config->Text_12050.Capacity = 15;
 config->Text_12070.Pointer = nullptr;
 config->Text_12070.Size = 0;
 config->Text_12070.Capacity = 15;
 Clear_Pair16_Base(&config->Pair_12098);
 config->Text_12148.Pointer = nullptr;
 config->Text_12148.Size = 0;
 config->Text_12148.Capacity = 15;
 config->Text_12168.Pointer = nullptr;
 config->Text_12168.Size = 0;
 config->Text_12168.Capacity = 15;
 config->Text_12188.Pointer = nullptr;
 config->Text_12188.Size = 0;
 config->Text_12188.Capacity = 15;
 config->Text_121a8.Pointer = nullptr;
 config->Text_121a8.Size = 0;
 config->Text_121a8.Capacity = 15;
 config->Text_121c8.Pointer = nullptr;
 config->Text_121c8.Size = 0;
 config->Text_121c8.Capacity = 15;
 config->Loaded = 0;
 config->Owner = nullptr;
 config->Text_10.Size = 0;
 config->Text_10.Buffer[0]=0;
 struct Rollback {void* Owner;~Rollback(){if(Owner)Destroy_Game_Constants_Members_UR(Owner);}} rollback{self};
 engine::config::Construct_Damage_Configuration(self);
 engine::config::Construct_Multiplayer_Configuration(self);
 engine::config::Construct_Perception_Configuration(self);
 engine::config::Construct_Modal_Configuration(self);
 engine::config::Construct_Production_Configuration(self);
 engine::text::Construct_Startup_Font_Configuration(self);
 engine::config::Construct_Constants_Hash(&config->Config_Map_120b8);
 engine::config::Construct_Constants_Hash(&config->Config_Map_120f8);
 Reset_Game_Constants_UK(self);
 rollback.Owner=nullptr;
 return self;
}
REIMPL_REPLACE(0x1402c4370,leaf::Construct_Game_Constants_UQ);
}

namespace {
// PlayerClass, RTTI at vtables 14085ae10/14085ae20; member destruction at 14027ed40.
struct Player_File_UQ {
 std::uint8_t Prefix[0x38]; game_stl::String Name; FileClass File;
 game_stl::String Description; game_stl::String Path;
};
static_assert(offsetof(Player_File_UQ,Name)==0x38);
static_assert(offsetof(Player_File_UQ,File)==0x58);
static_assert(offsetof(Player_File_UQ,Description)==0xe0);
static_assert(offsetof(Player_File_UQ,Path)==0x100);
struct Player_UQ {
 void* Vtable; std::uint8_t Gap8[0x10]; void* Ref_Vtable; std::uint8_t Gap20[8];
 game_stl::WString Name; std::uint8_t Gap48[0x48]; Signal_Group_UQ History[10];
 std::uint8_t Gap180[0x10]; Signal_Group_UQ Built_Types;
 Signal_Group_UQ Types_1a8; Signal_Group_UQ Types_1c0; Signal_Group_UQ Types_1d8;
 std::uint8_t Map_1f0[0x40]; std::uint8_t Map_230[0x40]; std::uint8_t Keys[0x20];
 Signal_Group_UQ Types_290; Signal_Group_UQ Types_2a8; Signal_Group_UQ Types_2c0; Signal_Group_UQ Types_2d8;
 std::uint8_t Gap2f0[0x10]; Signal_Group_UQ Types_300; Signal_Group_UQ Types_318;
 Signal_Group_UQ Indices; Signal_Group_UQ Types_348; void* Owned; std::uint8_t Gap368[8];
 void* Storage; std::uint8_t Names[0x28]; void* Credit_Queues; std::uint8_t Gap3a8[0x20];
 std::uint8_t Records[0x48]; std::uint8_t Nodes[0x18]; Player_File_UQ* Save_File;
 std::uint8_t Market_Items[0x18];
};
static_assert(offsetof(Player_UQ,Vtable)==0x0);
static_assert(offsetof(Player_UQ,Ref_Vtable)==0x18);
static_assert(offsetof(Player_UQ,Name)==0x28);
static_assert(offsetof(Player_UQ,History)==0x90);
static_assert(offsetof(Player_UQ,Built_Types)==0x190);
static_assert(offsetof(Player_UQ,Types_1a8)==0x1a8);
static_assert(offsetof(Player_UQ,Types_1c0)==0x1c0);
static_assert(offsetof(Player_UQ,Types_1d8)==0x1d8);
static_assert(offsetof(Player_UQ,Map_1f0)==0x1f0);
static_assert(offsetof(Player_UQ,Map_230)==0x230);
static_assert(offsetof(Player_UQ,Keys)==0x270);
static_assert(offsetof(Player_UQ,Types_290)==0x290);
static_assert(offsetof(Player_UQ,Types_2a8)==0x2a8);
static_assert(offsetof(Player_UQ,Types_2c0)==0x2c0);
static_assert(offsetof(Player_UQ,Types_2d8)==0x2d8);
static_assert(offsetof(Player_UQ,Types_300)==0x300);
static_assert(offsetof(Player_UQ,Types_318)==0x318);
static_assert(offsetof(Player_UQ,Indices)==0x330);
static_assert(offsetof(Player_UQ,Types_348)==0x348);
static_assert(offsetof(Player_UQ,Owned)==0x360);
static_assert(offsetof(Player_UQ,Storage)==0x370);
static_assert(offsetof(Player_UQ,Names)==0x378);
static_assert(offsetof(Player_UQ,Credit_Queues)==0x3a0);
static_assert(offsetof(Player_UQ,Records)==0x3c8);
static_assert(offsetof(Player_UQ,Nodes)==0x410);
static_assert(offsetof(Player_UQ,Save_File)==0x428);
static_assert(offsetof(Player_UQ,Market_Items)==0x430);

void Free_Player_Vector_UQ(Signal_Group_UQ* vector) {
 if (!vector->Values) return;
 if (vector->Capacity & 0x80000000u) {
  using GetHeap=void*(*)(); using FreeHeap=std::int32_t(*)(void*,std::uint32_t,void*);
  auto heap=(*reimpl::at<GetHeap>(reimpl::Import::KERNEL32_GetProcessHeap))();
  (*reimpl::at<FreeHeap>(reimpl::Import::KERNEL32_HeapFree))(heap,0,vector->Values);
 } else game_stl::Game_Delete(vector->Values,0);
 vector->Capacity &= 0x80000000u; vector->Values=nullptr; vector->Count=0;
}
}
namespace leaf {
void Destroy_Player_UQ(void* self) {
 auto* player=static_cast<Player_UQ*>(self);
 engine::players::Install_Player_Tables(player);
 if(player->Owned) {
  // Signature from call site 14027ed86: slot 0, rcx object and edx deleting flag.
  using Fn=void*(*)(void*,std::uint32_t);
  (*static_cast<Fn**>(player->Owned))[0](player->Owned,1); player->Owned=nullptr;
 }
 engine::players::Clear_Player_Map(player->Map_1f0); engine::players::Clear_Player_Map(player->Map_230);
 Free_Player_Vector_UQ(&player->Types_300); Free_Player_Vector_UQ(&player->Types_318);
 Clear_Node_List(player->Nodes);
 game_stl::Game_Delete(player->Storage,0); player->Storage=nullptr;
 if(player->Credit_Queues) {
  engine::players::credits::Delete(player->Credit_Queues,1);player->Credit_Queues=nullptr;
 }
 if(auto* file=player->Save_File) {
  game_stl::Tidy(&file->Path); game_stl::Tidy(&file->Description);
  file->File.FileClass::~FileClass(); game_stl::Tidy(&file->Name);
  game_stl::Game_Delete(file,0x120); player->Save_File=nullptr;
 }
 engine::players::Destroy_Player_Vector(player->Market_Items,0x14085ae00);
 Clear_Node_List(player->Nodes);
 engine::modes::Destroy_Action_List_Storage(player->Nodes);
 game_stl::Free_Storage(reinterpret_cast<game_stl::Vector<std::uint8_t[0x14]>*>(player->Records));
 engine::players::Destroy_Player_Names(player->Names);
 engine::players::Destroy_Player_Vector(&player->Types_348,0x1408159d8);
 engine::players::Destroy_Player_Vector(&player->Indices,0x1407ff900);
 engine::players::Install_Player_Vector(&player->Types_318,0x1408159d8); Free_Player_Vector_UQ(&player->Types_318);
 engine::players::Install_Player_Vector(&player->Types_300,0x1408159d8); Free_Player_Vector_UQ(&player->Types_300);
 engine::players::Destroy_Player_Vector(&player->Types_2d8,0x1408159d8);
 engine::players::Destroy_Player_Vector(&player->Types_2c0,0x1408159d8);
 engine::players::Destroy_Player_Vector(&player->Types_2a8,0x1408159d8);
 engine::players::Destroy_Player_Vector(&player->Types_290,0x1408159d8);
 Destroy_Key_List_LU(player->Keys);
 engine::players::Destroy_Player_Map(player->Map_230);
 engine::players::Destroy_Player_Map(player->Map_1f0);
 engine::players::Destroy_Player_Vector(&player->Types_1d8,0x1408159d8);
 engine::players::Destroy_Player_Vector(&player->Types_1c0,0x1408159d8);
 engine::players::Destroy_Player_Vector(&player->Types_1a8,0x1408159d8);
 engine::players::Destroy_Player_Vector(&player->Built_Types,0x14085adf0);
 for(int index=9; index>=0; --index) {
  engine::players::Install_Player_Vector(&player->History[index],0x1407ff900);
  Free_Player_Vector_UQ(&player->History[index]);
 }
 Tidy_WString_Member_Entry(&player->Name);
 // RefCountClass has no member cleanup;the owned secondary table remains valid.
 game::Destroy_Signal_Generator(player);
}
REIMPL_REPLACE(0x14027ed40,leaf::Destroy_Player_UQ);
}
