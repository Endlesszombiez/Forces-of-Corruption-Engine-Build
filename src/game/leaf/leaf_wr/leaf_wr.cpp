#include "game/application/development_session.hpp"
#include <cstdio>
#include "game/leaf/leaf_gb/leaf_api_gb.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_s/leaf_api_s.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/leaf/leaf_an/leaf_api_an.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/ai/selection_cache.hpp"
#include "game/lua/script/wrapped_object_value.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/statics/static_templates.hpp"
#include "game/players/index_lookup.hpp"
#include "game/maps/markers.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/ui/hero_models.hpp"
#include "game/ui/component_lifetime.hpp"
#include "game/ui/gameplay_resources.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/config/game_constants.hpp"
#include "game/xml/document.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/ai/player_lifetime.hpp"
#include "game/gameobject/removal_runtime.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/leaf/leaf_er/leaf_api_er.hpp"
#include "game/lua/script/thread_value.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/render/laser_kite.hpp"
#include "game/render/laser_beam.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/config/multiplayer.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/text/font_manager.hpp"
#include "game/foundation/string_container_cleanup.hpp"
#include "game/render/color_components.hpp"
#include "game/profile/player_profile.hpp"
#include "game/render/graphics_detail.hpp"
#include "game/localization/database.hpp"
// Recovered leaf_wr routines; original names unknown unless stated.
#include "game/players/registry_access.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_wr/leaf_api_wr.hpp"
#include "game/leaf/leaf_wf/leaf_api_wf.hpp"
#include "game/leaf/leaf_wk/leaf_api_wk.hpp"
#include "game/leaf/leaf_we/leaf_api_we.hpp"
#include "game/leaf/leaf_wm/leaf_api_wm.hpp"
#include "game/leaf/leaf_mp/leaf_api_mp.hpp"
#include "game/leaf/leaf_wh/leaf_api_wh.hpp"
#include "game/leaf/leaf_vz/leaf_api_vz.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/io/file_class.hpp"
#include "game/core/debug.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>

namespace {
struct Recent_Map_WR { void** Vtable; std::uint8_t Padding[0x90]; std::int32_t Age; };
static_assert(offsetof(Recent_Map_WR,Age)==0x98);
struct Curve_Key8_WR { std::uint32_t Key; std::uint32_t Value; };
struct Curve_Key12_WR { std::uint32_t Key; std::uint32_t Values[2]; };
static_assert(sizeof(Curve_Key8_WR)==8);
static_assert(sizeof(Curve_Key12_WR)==12);
template<class Key> struct Curve_WR { void* Vtable; std::uint8_t Sorted; std::uint8_t Padding[7]; Key* First; Key* Last; };
static_assert(offsetof(Curve_WR<Curve_Key8_WR>,Sorted)==8);
static_assert(offsetof(Curve_WR<Curve_Key8_WR>,First)==0x10);
static_assert(offsetof(Curve_WR<Curve_Key8_WR>,Last)==0x18);
struct Audio_Constants_WR { std::uint8_t Enabled; std::uint8_t Padding[7]; std::uint64_t Date; game_stl::String Filename; };
static_assert(offsetof(Audio_Constants_WR,Enabled)==0);
static_assert(offsetof(Audio_Constants_WR,Date)==8);
static_assert(offsetof(Audio_Constants_WR,Filename)==0x10);
}
namespace leaf {
bool Evaluate_Inactive_Ability_Ratio_WR(void* self,void* input,double* output) {
    return Evaluate_Player_Ability_Ratio_WF(self,input,output,false);
}
REIMPL_REPLACE(0x14072d5c0,leaf::Evaluate_Inactive_Ability_Ratio_WR);
void* Delete_Adjusted_Task_Force_WR(void* self,std::uint32_t flags) {
    return Delete_Task_Force_WK(static_cast<std::uint8_t*>(self)-0x38,flags);
}
REIMPL_REPLACE(0x1405f96ac,leaf::Delete_Adjusted_Task_Force_WR);
std::uint8_t Evaluate_Global_Context_WR(void* self,void* request,double* output) {
    return Evaluate_Copied_Context_WE(self,request,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43d1c>(),*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43d08>(),output);
}
REIMPL_REPLACE(0x1406d9570,leaf::Evaluate_Global_Context_WR);
bool Evaluate_Recent_Or_Cache_WR(void* self,void* input,double* output,std::uint32_t selector) {
    if (Find_Recent_Lua_Map_WM(self,input,reinterpret_cast<void**>(output),selector,-1)) return true;
    return Cache_Callback_Evaluation_WF(self,input,output,selector);
}
REIMPL_REPLACE(0x14065e380,leaf::Evaluate_Recent_Or_Cache_WR);
bool Evaluate_Weighted_Map_WR(void* self,void* input,double* output) {
    auto* map=static_cast<Recent_Map_WR*>(self);
    // Signature from call site 0x14065a9a0: rcx, entry rdx and r8 are defined;
    // AL is tested. Slot 9 is the map's caching predicate.
    using Predicate=bool(*)(void*,void*,double*);
    if (reinterpret_cast<Predicate>(map->Vtable[9])(self,input,output)) {
        auto key=Sum_Weighted_Lua_Values_MP(input);
        if (map->Age!=0 && Find_Recent_Lua_Map_WM(self,input,reinterpret_cast<void**>(output),key,map->Age)) return true;
        return Cache_Callback_Evaluation_WF(self,input,output,key);
    }
    auto* table=map->Vtable;
    auto key=Sum_Weighted_Lua_Values_MP(input);
    // Signature from call site 0x14065a9ff: rcx, rdx, r8, r9d; AL result.
    using Evaluate=bool(*)(void*,void*,double*,std::uint32_t);
    return reinterpret_cast<Evaluate>(table[10])(self,input,output,key);
}
REIMPL_REPLACE(0x14065a980,leaf::Evaluate_Weighted_Map_WR);
void Get_Float_Pair_Bounds_WR(void* self,std::uint32_t* first,std::uint32_t* last) {
    auto* curve=static_cast<Curve_WR<Curve_Key8_WR>*>(self);
    if (!curve->Sorted) {
        Sort_Float_Pairs_WH(curve->First,curve->Last,curve->Last-curve->First,0);
        curve->Sorted=1;
    }
    auto* begin=curve->First;
    if (static_cast<std::uint64_t>(curve->Last-begin)>=2) {
        *first=begin->Key;
        const auto count=curve->Last-begin;
        *last=curve->First[count-1].Key;
    }
}
REIMPL_REPLACE(0x1402c8360,leaf::Get_Float_Pair_Bounds_WR);
void Get_Spline_Bounds_WR(void* self,std::uint32_t* first,std::uint32_t* last) {
    auto* curve=static_cast<Curve_WR<Curve_Key12_WR>*>(self);
    if (!curve->Sorted) Calculate_Spline_Derivatives_VZ(self);
    auto* begin=curve->First;
    if (static_cast<std::uint64_t>(curve->Last-begin)>=2) {
        *first=begin->Key;
        const auto count=curve->Last-begin;
        *last=curve->First[count-1].Key;
    }
}
REIMPL_REPLACE(0x1402c82d0,leaf::Get_Spline_Bounds_WR);
void Check_Audio_Constants_Reload_WR(void* self) {
    audio::Reload_Audio_Constants(*static_cast<audio::AudioConstants*>(self));
}
REIMPL_REPLACE(0x140445370,leaf::Check_Audio_Constants_Reload_WR);
std::uint32_t Find_Fitting_Arc_Prefix_WR(void*,void* items,float radius,void* target) {
    auto* input=static_cast<game_stl::Vector<void*>*>(items);
    auto count=static_cast<std::uint64_t>(input->Last-input->First);
    if (!count) return 0;
    game_stl::Vector<float> sums{};
    game_stl::Vector<float> radii{};
    std::uint32_t zero=0;
    const auto size=static_cast<std::uint32_t>(count);
    if (size) Grow_Fill_Dword_Vector_TD(&sums,size,&zero);
    if (size) Grow_Fill_Dword_Vector_TD(&radii,size,&zero);
    for (std::uint32_t i=0; static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(input->Last-input->First); ++i) {
        // Private recovered callee 0x14041b450 takes (span owner, uint32 index).
        void* object=reimpl::original<void*(*)(void*,std::uint32_t)>(0x14041b450)(input->First[i],0);
        const float target_radius=Object_Target_Radius_WM(object,target);
        float value=Radius_Plus_Angle_Term_KT_Entry(object);
        float limit=target_radius*0.9f;
        // MINSS returns its second operand for unordered/equal comparisons.
        if (!(limit<radius)) limit=radius;
        if (!i) { sums.First[0]=value; radii.First[0]=limit; }
        else {
            sums.First[i]=value+sums.First[i-1];
            if (!(limit<radii.First[i-1])) limit=radii.First[i-1];
            radii.First[i]=limit;
        }
    }
    std::uint32_t result=static_cast<std::uint32_t>(count);
    while (result) {
        auto i=result-1;
        if (radii.First[i]*3.1415927410125732421875f>=sums.First[i]) break;
        result=i;
    }
    if (radii.First) game_stl::Free_Storage(&radii);
    if (sums.First) game_stl::Free_Storage(&sums);
    return result;
}
REIMPL_REPLACE(0x1405d1a50,leaf::Find_Fitting_Arc_Prefix_WR);
}

#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include <cstring>
namespace {
struct Enum_Map_WR {
    std::uint8_t Traits;
    std::uint8_t Padding[3];
    float Load;
    game_stl::ListNode* Head;
    std::uint64_t Size;
    game_stl::Vector<std::uint64_t> Buckets;
    std::uint64_t Mask;
    std::uint64_t MaxIndex;
};
static_assert(sizeof(Enum_Map_WR)==0x40);
static_assert(offsetof(Enum_Map_WR,Traits)==0);
static_assert(offsetof(Enum_Map_WR,Load)==4);
static_assert(offsetof(Enum_Map_WR,Head)==8);
static_assert(offsetof(Enum_Map_WR,Size)==0x10);
static_assert(offsetof(Enum_Map_WR,Buckets)==0x18);
static_assert(offsetof(Enum_Map_WR,Mask)==0x30);
static_assert(offsetof(Enum_Map_WR,MaxIndex)==0x38);
void Construct_Enum_Map_WR(Enum_Map_WR& map,std::size_t node_size=0x38) {
    map.Load=0.0f; map.Traits=0; map.Head=nullptr; map.Size=0;
    auto* head=static_cast<game_stl::ListNode*>(game_stl::Game_New(node_size));
    head->Next=head; head->Prev=head; map.Head=head;
    map.Buckets.First=nullptr; map.Buckets.Last=nullptr; map.Buckets.End=nullptr;
    map.Mask=7; map.MaxIndex=8; map.Load=1.0f;
    leaf::Assign_Qword_Storage_KO(&map.Buckets,16,reinterpret_cast<std::uint64_t>(map.Head));
}
}
namespace leaf {
void* Construct_Victory_Conversion_WR(){return foundation::Create_Fixed_Enum(foundation::Fixed_Enum::Victory);}
REIMPL_REPLACE(0x140341ff0,leaf::Construct_Victory_Conversion_WR);
void* Construct_Damage_Conversion_WR(){return foundation::Create_Fixed_Enum(foundation::Fixed_Enum::Damage);}
REIMPL_REPLACE(0x1405e1ac0,leaf::Construct_Damage_Conversion_WR);
void* Construct_Hardpoint_Conversion_WR(){return foundation::Create_Fixed_Enum(foundation::Fixed_Enum::Hardpoint);}
REIMPL_REPLACE(0x14053f7b0,leaf::Construct_Hardpoint_Conversion_WR);
void* Construct_Move_Action_Conversion_WR(){return foundation::Create_Fixed_Enum(foundation::Fixed_Enum::Move_Action);}
REIMPL_REPLACE(0x1405ea440,leaf::Construct_Move_Action_Conversion_WR);
}

#include "game/leaf/leaf_kn/leaf_api_kn.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/leaf/leaf_jd/leaf_api_jd.hpp"
#include "game/leaf/leaf_wg/leaf_api_wg.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
namespace {
void* Diagnostics_WR() {return engine::ai::Get_Diagnostics_Manager();}
struct Diagnostic_Object_WR { std::uint8_t Padding[0x18]; void* NodeVtable; void* Owner; void* Empty[3]; };
static_assert(offsetof(Diagnostic_Object_WR,NodeVtable)==0x18);
static_assert(offsetof(Diagnostic_Object_WR,Owner)==0x20);
static_assert(offsetof(Diagnostic_Object_WR,Empty)==0x28);
struct Perception_Request_WR { void* Vtable; void* Owner; std::uint32_t Key; };
static_assert(offsetof(Perception_Request_WR,Owner)==8);
static_assert(offsetof(Perception_Request_WR,Key)==0x10);
struct Perception_Owner_WR { std::uint8_t Padding[0xd8]; std::uint8_t Table[0x10]; };
static_assert(offsetof(Perception_Owner_WR,Table)==0xd8);
struct Diagnostic_Target_WR { std::uint8_t Padding[0x20]; std::uint8_t Node[1]; };
static_assert(offsetof(Diagnostic_Target_WR,Node)==0x20);
struct Named_Diagnostic_Target_WR { std::uint8_t Padding[0x28]; void* NameOwner; };
static_assert(offsetof(Named_Diagnostic_Target_WR,NameOwner)==0x28);
struct Name_Owner_WR { void* Vtable; game_stl::String Name; };
static_assert(offsetof(Name_Owner_WR,Name)==8);
struct Diagnostic_List_Node_WR { Diagnostic_List_Node_WR* Next; Diagnostic_List_Node_WR* Prev; std::uint32_t Id; std::uint32_t Padding; Named_Diagnostic_Target_WR* Target; };
static_assert(offsetof(Diagnostic_List_Node_WR,Next)==0);
static_assert(offsetof(Diagnostic_List_Node_WR,Id)==0x10);
static_assert(offsetof(Diagnostic_List_Node_WR,Target)==0x18);
struct Diagnostic_List_Owner_WR { std::uint8_t Padding[0x40]; Diagnostic_List_Node_WR* Head; };
static_assert(offsetof(Diagnostic_List_Owner_WR,Head)==0x40);
struct Diagnostic_Loader_WR { void* Vtable; Diagnostic_List_Owner_WR* Owner; void* Root; };
static_assert(offsetof(Diagnostic_Loader_WR,Owner)==8);
static_assert(offsetof(Diagnostic_Loader_WR,Root)==0x10);
struct AI_Player_WR { void* Vtable; std::uint8_t Padding[0x30]; game_stl::Vector<void*> Children; };
static_assert(offsetof(AI_Player_WR,Children)==0x38);
struct Thread_Value_WR { void* Vtable; std::uint8_t Padding[0x18]; std::uint32_t Id; std::uint32_t Extra; void* Slots[3]; };
static_assert(offsetof(Thread_Value_WR,Id)==0x20);
static_assert(offsetof(Thread_Value_WR,Slots)==0x28);
struct Thread_Method_WR { void* Vtable; std::uint8_t Padding[0x20]; void* Callback; void* Owner; std::uint8_t Flag; };
static_assert(offsetof(Thread_Method_WR,Callback)==0x28);
static_assert(offsetof(Thread_Method_WR,Owner)==0x30);
static_assert(offsetof(Thread_Method_WR,Flag)==0x38);
}
namespace leaf {
void Add_Perception_Diagnostics_WR(void* self) {
    auto* request=static_cast<Perception_Request_WR*>(self);
    auto* owner=static_cast<Perception_Owner_WR*>(request->Owner);
    const auto count=static_cast<std::uint32_t>(Find_Key_Vector_Size_KN(&owner->Table,static_cast<std::int32_t>(request->Key)));
    for (std::uint32_t i=0;i<count;++i) {
        void* reference;
        owner=static_cast<Perception_Owner_WR*>(request->Owner);
        auto** result=Lookup_Reference_Element_NL(&owner->Table,&reference,request->Key,i);
        void* object=*result;
        // Signature from call site 0x1406c81ed: rcx only; slot 1 release.
        if (reference) (*static_cast<void(***)(void*)>(reference))[1](reference);
        if (object) {
            auto* target=static_cast<Diagnostic_Target_WR*>(object);
            Print_Diagnostic_Node_WB(Diagnostics_WR(),&target->Node);
        }
    }
}
REIMPL_REPLACE(0x1406c8180,leaf::Add_Perception_Diagnostics_WR);
void Populate_Goal_Diagnostics_WR(void* self) {
    auto* loader=static_cast<Diagnostic_Loader_WR*>(self);
    void* root=loader->Root;
    if (!root) {
        void* allocation=game_stl::Game_New(0x28);
        root=nullptr;
        if (allocation) {
            auto* node=static_cast<Diagnostic_Object_WR*>(game_stl::Game_New(0x28));
            // The allocation is a standalone 0x28-byte perception node,
            // whose vptr/owner/three pointers start at zero.
            struct Node { void* Vtable; void* Owner; void* Empty[3]; };
            static_assert(offsetof(Node,Owner)==8);
            static_assert(offsetof(Node,Empty)==0x10);
            auto* n=reinterpret_cast<Node*>(node);
            if (n) { reimpl::use_original_vtable(n,0x140879740); n->Owner=loader->Owner; n->Empty[0]=nullptr; n->Empty[1]=nullptr; n->Empty[2]=nullptr; }
            root=Construct_AIDiagnostics_Two_Extras(allocation,nullptr,n);
        }
        loader->Root=root;
    }
    // Public lazy singleton has the same initialization and registration.
    Print_Diagnostic_Node_WB(Diagnostics_WR(),root);
    for (auto* node=loader->Owner->Head->Next;node!=loader->Owner->Head;node=node->Next) {
        auto* target=node->Target;
        void* diagnostic=target?static_cast<void*>(&reinterpret_cast<Diagnostic_Object_WR*>(target)->NodeVtable):nullptr;
        Print_Diagnostic_Node_WB(Diagnostics_WR(),diagnostic);
        game_stl::String text;
        void* manager=*reinterpret_cast<void**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));
        // Signature from call site 0x1404dbc14: rcx manager, rdx return
        // string storage, r8d id; returned RAX points to the string.
        using Get_Name=game_stl::String*(*)(void*,game_stl::String*,std::uint32_t);
        auto* result=(*static_cast<Get_Name**>(manager))[5](manager,&text,node->Id);
        auto* name=&static_cast<Name_Owner_WR*>(node->Target->NameOwner)->Name;
        if (name!=result) Assign_String_TA(name,result->c_str(),result->Size);
        game_stl::Tidy(&text);
    }
}
REIMPL_REPLACE(0x1404dbad0,leaf::Populate_Goal_Diagnostics_WR);
void* Delete_AI_Player_WR(void* self,std::uint32_t flags) {
    auto* player=static_cast<AI_Player_WR*>(self);
    engine::ai::Install_AIPlayer_Table(player);
    std::uint32_t pass_rdx=flags;
    for (std::uint32_t i=0;i<static_cast<std::uint64_t>(player->Children.Last-player->Children.First);++i) {
        void* child=player->Children.First[i];
        if (child) {
            // Signature from call site 0x1404af8bf: rcx child, r8/r9
            // array begin, and entry edx until the first intervening call.
            using Stop=void(*)(void*,std::uint32_t,void**,void**);
            (*static_cast<Stop**>(child))[2](child,pass_rdx,player->Children.First,player->Children.First);
            using Delete=void*(*)(void*,std::uint32_t);
            (*static_cast<Delete**>(child))[0](child,1);
            pass_rdx=0;
        }
    }
    auto* first=player->Children.First;
    player->Children.Last=first;
    if (first) game_stl::Free_Storage(&player->Children);
    Destroy_AI_Diagnostics_WG(self,0,0,0);
    if (flags&1) game_stl::Game_Delete(self,0x60);
    return self;
}
REIMPL_REPLACE(0x1404af870,leaf::Delete_AI_Player_WR);
void* Construct_Thread_Value_WR(std::uint32_t id) {return engine::lua::New_Thread_Value(id);}
REIMPL_REPLACE(0x140254b30,leaf::Construct_Thread_Value_WR);
}

#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_cr/leaf_api_cr.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_lf/leaf_api_lf.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/behaviors/simple_j/planetary_behavior.hpp"
namespace {
struct Object_WR {
    void** Vtable;
    std::uint8_t Pad_8[0x50];
    std::uint32_t OwnerId;
    std::uint8_t Pad_5c[0x1c];
    float Position[3];
    std::uint8_t Pad_84[0x34];
    void* Planet;
    void* Combat;
    std::uint8_t Pad_c8[0x1d0];
    void* Type;
    std::uint8_t Pad_2a0[0x95];
    std::uint8_t HasOwner;
    std::uint8_t HasCombat;
    std::uint8_t HasChildren;
};
static_assert(offsetof(Object_WR,Vtable)==0x0);
static_assert(offsetof(Object_WR,OwnerId)==0x58);
static_assert(offsetof(Object_WR,Position)==0x78);
static_assert(offsetof(Object_WR,Planet)==0xb8);
static_assert(offsetof(Object_WR,Combat)==0xc0);
static_assert(offsetof(Object_WR,Type)==0x298);
static_assert(offsetof(Object_WR,HasOwner)==0x335);
static_assert(offsetof(Object_WR,HasCombat)==0x336);
static_assert(offsetof(Object_WR,HasChildren)==0x337);
struct Object_Type_WR {
    std::uint8_t Pad_0[0xf8];
    game_stl::String Name;
    std::uint8_t Pad_118[0x8d8];
    void* Proxy;
    std::uint8_t Pad_9f8[0xc50];
    std::uint64_t Mask;
    std::uint8_t Pad_1650[0x3b0];
    float Radius;
};
static_assert(offsetof(Object_Type_WR,Name)==0xf8);
static_assert(offsetof(Object_Type_WR,Proxy)==0x9f0);
static_assert(offsetof(Object_Type_WR,Mask)==0x1648);
static_assert(offsetof(Object_Type_WR,Radius)==0x1a00);
struct Object_List_WR {
    std::uint8_t Pad_0[0x8];
    Object_WR** Data;
    std::int32_t Count;
};
static_assert(offsetof(Object_List_WR,Data)==0x8);
static_assert(offsetof(Object_List_WR,Count)==0x10);
struct Planet_Children_WR {
    std::uint8_t Pad_0[0xc8];
    Object_WR** Data;
    std::int32_t Count;
};
static_assert(offsetof(Planet_Children_WR,Data)==0xc8);
static_assert(offsetof(Planet_Children_WR,Count)==0xd0);
struct World_WR {
    std::uint8_t Pad_0[0x18];
    void* Objects;
    std::uint8_t Pad_20[0x70];
    void* Camera;
};
static_assert(offsetof(World_WR,Objects)==0x18);
static_assert(offsetof(World_WR,Camera)==0x90);
struct Score_Record_WR {
    std::uint8_t Pad_0[0x40];
    Object_WR* Object;
    std::uint8_t Pad_48[0x30];
    float Score;
};
static_assert(offsetof(Score_Record_WR,Object)==0x40);
static_assert(offsetof(Score_Record_WR,Score)==0x78);
struct Combat_Score_WR {
    std::uint8_t Pad_0[0x78];
    float Score;
};
static_assert(offsetof(Combat_Score_WR,Score)==0x78);
struct Contrast_Record_WR {
    std::uint8_t Pad_0[0xc];
    std::int32_t Start;
    std::uint8_t Pad_10[0x10];
    std::uint8_t Order[0x24];
    std::int32_t Group;
    std::uint8_t Pad_48[0xc];
    std::uint8_t Enabled;
    std::uint8_t Pad_55[0xb];
    game_stl::Vector<Object_Type_WR*> Related;
    std::uint8_t Pad_78[0x40];
};
static_assert(offsetof(Contrast_Record_WR,Start)==0xc);
static_assert(offsetof(Contrast_Record_WR,Order)==0x20);
static_assert(offsetof(Contrast_Record_WR,Group)==0x44);
static_assert(offsetof(Contrast_Record_WR,Enabled)==0x54);
static_assert(offsetof(Contrast_Record_WR,Related)==0x60);
static_assert(sizeof(Contrast_Record_WR)==0xb8);
struct Contrast_Group_WR {
    std::uint8_t Pad_0[0x10];
    game_stl::Vector<std::uint32_t> Indices;
    std::uint8_t Pad_28[0x28];
};
static_assert(offsetof(Contrast_Group_WR,Indices)==0x10);
static_assert(sizeof(Contrast_Group_WR)==0x50);
struct Contrast_Input_WR {
    std::uint8_t Pad_0[0x58];
    void** First;
    void** Last;
    std::uint8_t Pad_68[0x68];
    Object_Type_WR** Types;
    std::uint8_t Pad_d8[0x10];
    Contrast_Group_WR* Groups;
};
static_assert(offsetof(Contrast_Input_WR,First)==0x58);
static_assert(offsetof(Contrast_Input_WR,Last)==0x60);
static_assert(offsetof(Contrast_Input_WR,Types)==0xd0);
static_assert(offsetof(Contrast_Input_WR,Groups)==0xe8);
struct Load_Map_WR {
    std::uint8_t Pad_0[0x30];
    std::uint8_t Identity[0x10];
    void* Values[5];
    std::uint8_t Flag68;
    std::uint8_t Pad_69[0x1];
    std::uint8_t Flag6a;
    std::uint8_t Pad_6b[0x1];
    std::uint32_t Value6c;
};
static_assert(offsetof(Load_Map_WR,Identity)==0x30);
static_assert(offsetof(Load_Map_WR,Values)==0x40);
static_assert(offsetof(Load_Map_WR,Flag68)==0x68);
static_assert(offsetof(Load_Map_WR,Flag6a)==0x6a);
static_assert(offsetof(Load_Map_WR,Value6c)==0x6c);
struct Effect_WR {
    std::uint8_t Pad_0[0x17c];
    std::int32_t Index;
    std::uint8_t UseOwner;
};
static_assert(offsetof(Effect_WR,Index)==0x17c);
static_assert(offsetof(Effect_WR,UseOwner)==0x180);
struct Effect_Player_WR {
    std::uint8_t Pad_0[0xd0];
    void* Map;
};
static_assert(offsetof(Effect_Player_WR,Map)==0xd0);
struct Owner_Id_WR {
    std::uint8_t Pad_0[0x4];
    std::int32_t Id;
};
static_assert(offsetof(Owner_Id_WR,Id)==0x4);

void* Lookup_Owner_WR(std::uint32_t id) {
    return ::players::Native_Index_Lookup<void*(*)(void*,std::uint32_t)>()(::players::Primary_Field<void>(),id);
}
}
namespace leaf {
void Update_Recursive_Planet_Score_WR(void* self,void* source,void* object,void* score,void* record) {
    auto* item=static_cast<Object_WR*>(object);
    auto* result=static_cast<Combat_Score_WR*>(score);
    auto* data=static_cast<Score_Record_WR*>(record);
    if (item->HasCombat!=0xff) {
        if (static_cast<Combat_Score_WR*>(item->Combat)->Score>=result->Score)
            result->Score=Maximum_Contained_Type_Value_CR(self,data->Score);
        return;
    }
    if (!data->Object) return;
    auto* type=static_cast<Object_Type_WR*>(item->Type);
    // COMISS 0,radius branches below for unordered as well as positive.
    if (!(0.0f>=type->Radius)) {
        float point[3]={data->Object->Position[0],data->Object->Position[1],data->Object->Position[2]};
        auto* world=static_cast<World_WR*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0));
        auto* nearby=static_cast<Object_List_WR*>(Filter_Objects_KX(world->Objects,3,-1,-1,point,type->Radius,0x7fffffff,-1));
        for (std::int32_t i=0;i<nearby->Count;++i) {
            auto* target=nearby->Data[i];
            auto* children=static_cast<Planet_Children_WR*>(target->Planet);
            // Signature from call site 0x1404351a7: rcx receiver, edx=3.
            using Get=void*(*)(void*,std::uint32_t);
            auto* behavior=static_cast<PlanetaryBehaviorClass*>(reinterpret_cast<Get>(target->Vtable[2])(target,3));
            behavior->PlanetaryBehaviorClass::Detach_Listed_Sender(item);
            Notify_Owner_Visibility_VR(nearby->Data[i],Lookup_Owner_WR(static_cast<Object_WR*>(source)->OwnerId));
            for (std::int32_t j=0;j<children->Count;++j) {
                if (children->Data[j]) Notify_Owner_Visibility_VR(children->Data[j],Lookup_Owner_WR(static_cast<Object_WR*>(source)->OwnerId));
            }
        }
        if (static_cast<Object_Type_WR*>(item->Type)->Radius>=result->Score)
            data->Score=Maximum_Contained_Type_Value_CR(self,data->Score);
    } else {
        // Signature from call site 0x1404350cf: rcx receiver, edx=3.
        using Get=void*(*)(void*,std::uint32_t,void*,void*);
        auto* target=data->Object;
        auto* behavior=static_cast<PlanetaryBehaviorClass*>(reinterpret_cast<Get>(target->Vtable[2])(target,3,object,score));
        behavior->PlanetaryBehaviorClass::Detach_Listed_Sender(item);
        Notify_Owner_Visibility_VR(data->Object,Lookup_Owner_WR(static_cast<Object_WR*>(source)->OwnerId));
    }
    if (item->HasChildren!=0xff) {
        auto* children=static_cast<Object_List_WR*>(static_cast<void*>(::gameobject::Get_Transport_Objects(reinterpret_cast<GameObjectClass*>(item))));
        if (children) for (std::int32_t i=0;i<children->Count;++i)
            Update_Recursive_Planet_Score_WR(self,source,children->Data[i],score,record);
    }
}
REIMPL_REPLACE(0x140435020,leaf::Update_Recursive_Planet_Score_WR);
void Assign_Contrast_Type_WR(void* self,std::int32_t index,void* input) {
    auto* data=static_cast<Contrast_Input_WR*>(input);
    auto* type=data->Types[index];
    *engine::ai::Selection_Cache_Value<std::uint64_t>(engine::ai::Selection_Value::CategoryMask)|=type->Mask;
    auto* entries=*engine::ai::Selection_Cache_Buffer<Contrast_Record_WR*>(engine::ai::Selection_Buffer::GoalRecords);
    auto start=entries[index].Start;
    void* order=&entries[index].Order;
    if (!Assign_Contrast_Group_WG(self,input,type,start,order) && *engine::ai::Selection_Cache_Value<std::uint8_t>(engine::ai::Selection_Value::Flag526)) {
        entries=*engine::ai::Selection_Cache_Buffer<Contrast_Record_WR*>(engine::ai::Selection_Buffer::GoalRecords);
        if (entries[index].Enabled) {
            auto& ids=data->Groups[entries[index].Group].Indices;
            std::uint32_t value=static_cast<std::uint32_t>(data->Last-data->First)-1;
            if (ids.Last!=ids.End) *ids.Last++=value;
            else Insert_Dword_Reallocate_TA(&ids,ids.Last,&value);
        }
    }
    for (std::uint32_t i=0;;++i) {
        entries=*engine::ai::Selection_Cache_Buffer<Contrast_Record_WR*>(engine::ai::Selection_Buffer::GoalRecords);
        auto& related=entries[index].Related;
        if (i>=static_cast<std::uint64_t>(related.Last-related.First)) break;
        *engine::ai::Selection_Cache_Value<std::uint64_t>(engine::ai::Selection_Value::CategoryMask)|=related.First[i]->Mask;
        Assign_Contrast_Group_WG(self,input,related.First[i],start,order);
    }
}
REIMPL_REPLACE(0x14072a720,leaf::Assign_Contrast_Type_WR);
std::uint32_t Load_Perception_Lua_Map_WR(void* self,void* context,void* input) {
    auto* map=static_cast<Load_Map_WR*>(self);
    auto* reader=static_cast<ChunkReaderClass*>(input);
    std::uint8_t success=1;
    while (reader->Open_Chunk()) {
        auto id=reader->Cur_Chunk_Id();
        switch (id) {
        case 0: success&=static_cast<std::uint8_t>(Walk_Chunks_With_Callback_LF_Entry(self,context,reader)); break;
        case 1: success&=Load_Lua_Value_VO(reader,&map->Values[0],context); break;
        case 2: success&=Load_Lua_Value_VO(reader,&map->Values[1],context); break;
        case 3: success&=Load_Lua_Value_VO(reader,&map->Values[2],context); break;
        case 9: success&=Load_Lua_Value_VO(reader,&map->Values[3],context); break;
        case 10: success&=Load_Lua_Value_VO(reader,&map->Values[4],context); break;
        case 8:
            while (reader->Open_Micro_Chunk()) {
                switch (reader->Cur_Micro_Chunk_Id()) {
                case 4: reader->Read(&map->Flag68,1,nullptr); break;
                case 5: reader->Read(&map->Flag6a,1,nullptr); break;
                case 6: reader->Read(&map->Value6c,4,nullptr); break;
                case 11: {
                    std::uint64_t saved=0;
                    success&=static_cast<std::uint8_t>(reader->Read(&saved,8,nullptr));
                    foundation::register_saved_identity(saved,self?reinterpret_cast<std::uint64_t>(&map->Identity):0);
                    break;
                }
                default: break;
                }
                reader->Close_Micro_Chunk();
            }
            break;
        default: break;
        }
        reader->Close_Chunk();
    }
    return success;
}
REIMPL_REPLACE(0x140696990,leaf::Load_Perception_Lua_Map_WR);
bool Remove_Object_Type_Effects_WR(void* self,void* object,void* player) {
    if (!object || !player) return false;
    auto* effect=static_cast<Effect_WR*>(self);
    auto* item=static_cast<Object_WR*>(object);
    if (effect->UseOwner==1 && item->HasOwner!=0xff) {
        auto* owner=static_cast<Owner_Id_WR*>(Get_Cached_Owner_Value_KR(object));
        return Remove_Player_Effects_WF(self,object,Lookup_Owner_WR(static_cast<std::uint32_t>(owner->Id)));
    }
    auto* map=static_cast<Effect_Player_WR*>(player)->Map;
    if (!map) return false;
    game_stl::List types{};
    auto* head=static_cast<game_stl::ListNode*>(game_stl::Game_New(0x18));
    head->Next=head;head->Prev=head;types.Head=head;
    const bool gathered=Gather_Allowed_Types_VR(self,&types,object);
    std::int32_t removed=0;
    if (gathered) {
        struct Node { game_stl::ListNode Links; std::uint64_t Type; };
        static_assert(offsetof(Node,Type)==0x10);
        for (auto* node=head->Next;node!=head;node=node->Next) {
            auto key=reinterpret_cast<Node*>(node)->Type;
            if (!key) continue;
            void* value=Lookup_Value_Address_By_U64_GB(map,key);
            if (!value) continue;
            // Stack record occupies rsp+0x30 through 0x50 (0x20 bytes).
            alignas(8) std::uint8_t record[0x20];
            void* result=Init_Object_Key_From_Name(self,&record,object,0);
            bool changed=Remove_Matching_Keys_TZ(value,result,&effect->Index);
            Clear_Object_Key_Record(&record);
            if (changed==1) ++removed;
        }
        Remove_Named_Object_Effect(self,object,player,0);
    }
    head->Prev->Next=nullptr;
    auto* node=head->Next;
    while (node) { auto* next=node->Next; game_stl::Game_Delete(node,0x18);node=next; }
    game_stl::Game_Delete(head,0x18);
    return gathered && removed>0;
}
REIMPL_REPLACE(0x14070b810,leaf::Remove_Object_Type_Effects_WR);
}

#include "game/leaf/leaf_uf/leaf_api_uf.hpp"
#include "game/leaf/leaf_ul/leaf_api_ul.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_uv/leaf_api_uv.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_vq/leaf_api_vq.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_tt/leaf_api_tt.hpp"
#include "game/leaf/leaf_uk/leaf_api_uk.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_wo/leaf_api_wo.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
namespace {
struct Lobby_Player_WR {
    std::uint8_t Padding[0xa0]; std::int32_t Id;
    std::uint8_t Pad_a4[0x1d]; std::uint8_t Changed;
    std::uint8_t Pad_c2; std::uint8_t FlagC3; std::uint8_t Pad_c4;
    std::uint8_t FlagC5; std::uint8_t Pad_c6[0x112];
};
static_assert(sizeof(Lobby_Player_WR)==0x1d8);
static_assert(offsetof(Lobby_Player_WR,Id)==0xa0);
static_assert(offsetof(Lobby_Player_WR,Changed)==0xc1);
static_assert(offsetof(Lobby_Player_WR,FlagC3)==0xc3);
static_assert(offsetof(Lobby_Player_WR,FlagC5)==0xc5);
struct Lobby_WR {
    std::uint8_t Pad[0x220]; std::int32_t Limit; std::int32_t Count;
    std::uint8_t Pad228[0x90]; game_stl::Vector<Lobby_Player_WR> Pending;
    game_stl::Vector<Lobby_Player_WR> Players;
    std::uint8_t Pad2e8[0x5c]; std::uint8_t Active; std::uint8_t Pad345; std::uint8_t Changed;
};
static_assert(offsetof(Lobby_WR,Limit)==0x220);
static_assert(offsetof(Lobby_WR,Count)==0x224);
static_assert(offsetof(Lobby_WR,Pending)==0x2b8);
static_assert(offsetof(Lobby_WR,Players)==0x2d0);
static_assert(offsetof(Lobby_WR,Active)==0x344);
static_assert(offsetof(Lobby_WR,Changed)==0x346);
struct Binding_Node_WR { Binding_Node_WR* Next; Binding_Node_WR* Prev; std::uint32_t Key; std::uint32_t Padding; void* Value; };
static_assert(offsetof(Binding_Node_WR,Next)==0);
static_assert(offsetof(Binding_Node_WR,Key)==0x10);
static_assert(offsetof(Binding_Node_WR,Value)==0x18);
struct Binding_WR { std::uint8_t Pad[0x10]; Binding_Node_WR* Head; std::uint64_t Count; std::uint8_t Pad20[0x28]; double Value; std::int32_t Frame; };
static_assert(offsetof(Binding_WR,Head)==0x10);
static_assert(offsetof(Binding_WR,Count)==0x18);
static_assert(offsetof(Binding_WR,Value)==0x48);
static_assert(offsetof(Binding_WR,Frame)==0x50);
struct Constants_WR { std::uint8_t Loaded; std::uint8_t Padding[7]; std::uint64_t Date; game_stl::String Filename; std::uint8_t Pad30[0x11b4]; float ScaleA; float ScaleB; };
static_assert(offsetof(Constants_WR,Loaded)==0);
static_assert(offsetof(Constants_WR,Date)==8);
static_assert(offsetof(Constants_WR,Filename)==0x10);
static_assert(offsetof(Constants_WR,ScaleA)==0x11e4);
static_assert(offsetof(Constants_WR,ScaleB)==0x11e8);
std::int32_t Parse_Xml_WR(engine_xml::Document* cursor,const game_stl::String* filename) {
    game_stl::String name;game_stl::Construct_Empty(&name);
    struct Text_Guard {game_stl::String& Text;~Text_Guard(){game_stl::Tidy(&Text);}} cleanup{name};
    leaf::Assign_String_TA(&name,filename->c_str(),std::strlen(filename->c_str()));
    auto result=static_cast<std::int32_t>(leaf::Parse_Xml_File_WI(cursor,&name,1));
    return result;
}
void Print_Inline_Diagnostic_WR(const char* text,std::uint64_t size,std::uint64_t capacity) {
    game_stl::String value;value.Size=size;value.Capacity=capacity;
    char* destination=value.Buffer;
    if (capacity>15) { value.Pointer=static_cast<char*>(game_stl::Game_New(capacity+1));destination=value.Pointer; }
    std::memcpy(destination,text,size+1);
    leaf::Append_Console_Line_UT(Diagnostics_WR(),&value);
    game_stl::Tidy(&value);
}
void Print_Binding_Number_WR(const char* prefix,std::uint64_t prefix_size) {
    game_stl::String value; value.Capacity=15;value.Size=prefix_size;
    std::memcpy(value.Buffer,prefix,prefix_size+1);
    const char* number=reimpl::at<char>(0x140b3ac90);
    auto length=std::strlen(number);
    game_stl::String* result=&value;
    if (length<16-prefix_size) {
        std::memmove(value.Buffer+prefix_size,number,length);
        value.Size+=length;value.Buffer[value.Size]=0;
    } else result=static_cast<game_stl::String*>(leaf::Grow_String_Append_SW(&value,length,0,number,length));
    game_stl::String moved=*result;
    result->Size=0;result->Capacity=15;result->Buffer[0]=0;
    leaf::Append_Console_Line_UT(Diagnostics_WR(),&moved);
    game_stl::Tidy(&moved);game_stl::Tidy(&value);
}
}
namespace leaf {
void Reassign_Lobby_Player_Slots_WR(void* self) {
    auto* lobby=static_cast<Lobby_WR*>(self);
    if (!lobby->Active) return;
    auto limit=lobby->Limit;
    int retries=9;
    while (limit<static_cast<std::int32_t>(lobby->Players.size()+lobby->Pending.size()) && lobby->Pending.size()!=0) {
        auto id=lobby->Pending.Last[-1].Id;
        if (id!=-1) Remove_Lobby_Player_UU(self,id);
        if (--retries<1) break;
    }
    retries=9;
    if (limit<static_cast<std::int32_t>(lobby->Players.size())) {
        while (lobby->Pending.size()==0) {
            auto* last=lobby->Players.Last-1;
            auto id=last->Id;
            if (id!=-1) {
                if (!last->FlagC5 && lobby->Active)
                    for (std::int32_t i=0;i<static_cast<std::int32_t>(lobby->Players.size());++i)
                        if (lobby->Players.First[i].Id==id) Kick_Lobby_Player_VR(self,&lobby->Players.First[i]);
                break;
            }
            if (--retries<1) break;
        }
    }
    for (std::int32_t i=0;i<static_cast<std::int32_t>(lobby->Players.size());++i) {
        auto* player=&lobby->Players.First[i];
        if (player->Id>=limit && !player->FlagC5 && !player->FlagC3) {
            auto* second=Copy_Internet_Players_UF(self);
            auto* first=Copy_Internet_Players_UL(self);
            auto id=Find_Unused_Player_Slot_UV(first,second);
            if (id!=-1) { player->Id=id;player->Changed=1;Update_Sum_Of_Spans_Div_472(self); }
        }
    }
    for (std::int32_t i=0;i<static_cast<std::int32_t>(lobby->Pending.size());++i) {
        auto* player=&lobby->Pending.First[i];
        if (player->Id>=limit) {
            auto* second=Copy_Internet_Players_UF(self);
            auto* first=Copy_Internet_Players_UL(self);
            auto id=Find_Unused_Player_Slot_UV(first,second);
            if (id==-1) Remove_Lobby_Player_UU(self,-1);
            else { player->Id=id;player->Changed=1;if(lobby->Active) {lobby->Changed=1;lobby->Count=static_cast<std::int32_t>(lobby->Players.size()+lobby->Pending.size());} }
        }
    }
}
REIMPL_REPLACE(0x140070840,leaf::Reassign_Lobby_Player_Slots_WR);
void Print_Parameter_Binding_WR(void* self,void* input) {
    auto* binding=static_cast<Binding_WR*>(input);
    Print_Inline_Diagnostic_WR("--------------------",20,31);
    Print_Inline_Diagnostic_WR("Parameter bindings: ",20,31);
    if (!binding->Count) Print_Inline_Diagnostic_WR("No parameters",13,15);
    else for (auto* node=binding->Head->Next;node!=binding->Head;node=node->Next)
        if (node->Value) Print_Script_Value_B_VQ(self,node->Key,node->Value);
    auto elapsed=static_cast<std::int32_t>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()-static_cast<std::uint32_t>(binding->Frame));
    const float age=static_cast<float>(elapsed)/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    Format_Narrow_Unbounded_Flagged_IY(reimpl::at<char>(0x140b3ac90),"%f",static_cast<double>(age));
    Print_Binding_Number_WR("Age: ",5);
    Format_Narrow_Unbounded_Flagged_IY(reimpl::at<char>(0x140b3ac90),"%f",binding->Value);
    Print_Binding_Number_WR("Value: ",7);
    Print_Inline_Diagnostic_WR("--------------------",20,31);
}
REIMPL_REPLACE(0x1406dfd40,leaf::Print_Parameter_Binding_WR);
bool Load_Game_Constants_WR(void* self,const void* input) {
    auto* constants=static_cast<Constants_WR*>(self);
    auto* filename=static_cast<const game_stl::String*>(input);
    constants->Date=0;Reset_Game_Constants_UK(self);
    engine_xml::Document document;
    struct Cursor_Guard {engine_xml::Document& Document;~Cursor_Guard(){engine_xml::Clear(Document);}} cleanup{document};
    auto* cursor=&document;
    if (Parse_Xml_WR(cursor,filename)<0) {
        Debug_Printf("Error - can't open XML file %s\012",filename->c_str());
        Debug_Printf("Error: Can't create database data from file %s\012",filename->c_str());
        return false;
    }
    FileClass file(filename->c_str());
    if (file.FileClass::Open(0,false)) { constants->Date=file.FileClass::Get_Date_Time();file.FileClass::Close(); }
    Clear_Type_Collections_LU(self);
    do { Parse_Game_Constants_WL(self,cursor); } while (Xml_Cursor_Next_Sibling(cursor)==0);
    Build_Name_Weight_Matrix_TT(self);
    constants->Loaded=1;
    if (&constants->Filename!=filename) Assign_String_TA(&constants->Filename,filename->c_str(),filename->Size);
    engine::graphics::Laser_Beam_Attenuation()=constants->ScaleA;
    engine::graphics::Laser_Kite_Attenuation()=constants->ScaleB;
    engine::config::Publish_Multiplayer_Configuration(self);
    return true;
}
REIMPL_REPLACE(0x1402cb210,leaf::Load_Game_Constants_WR);
}

#include "game/lua/script/lua_script.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_qf/leaf_api_qf.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_uv/leaf_api_uv.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_vl/leaf_api_vl.hpp"
#include "game/leaf/leaf_vy/leaf_api_vy.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
namespace {
using namespace luascript;
LuaVar* Cast_Reference_WR(LuaVar* value,std::uintptr_t type) {
    if (!value || !Is_Kind_Of(value,type)) return nullptr;
    Add_Ref(value); return value;
}
void Release_Reference_WR(LuaVar* value) { if (value) Release(value); }
// Cinematic weight targets carry the accumulated double at +0x80.
struct Weight_Target_WR { std::uint8_t Pad_0[0x80]; double Weight; };
static_assert(offsetof(Weight_Target_WR,Weight)==0x80);
struct Markup_Status_WR {
    std::uint8_t Pad_0[0x30];
    std::uint8_t Membership[0x10];
    float Weight;
    std::uint8_t Pad_44[4];
    game_stl::Vector<Weight_Target_WR*> Targets;
};
static_assert(offsetof(Markup_Status_WR,Membership)==0x30);
static_assert(offsetof(Markup_Status_WR,Weight)==0x40);
static_assert(offsetof(Markup_Status_WR,Targets)==0x48);
struct Task_Members_WR { std::uint8_t Pad_0[0x78]; void** First; void** Last; };
static_assert(offsetof(Task_Members_WR,First)==0x78);
static_assert(offsetof(Task_Members_WR,Last)==0x80);
struct Player_Filter_WR { std::uint8_t Pad_0[0x4c]; std::int32_t Id; };
static_assert(offsetof(Player_Filter_WR,Id)==0x4c);
struct Aggregate_Node_WR { Aggregate_Node_WR* Next; Aggregate_Node_WR* Prev; std::uint32_t Id; float Weight; };
static_assert(sizeof(Aggregate_Node_WR)==0x18);
static_assert(offsetof(Aggregate_Node_WR,Id)==0x10);
static_assert(offsetof(Aggregate_Node_WR,Weight)==0x14);
void* Aggregate_Result_WR(Enum_Map_WR& map) {
    auto* head=reinterpret_cast<Aggregate_Node_WR*>(map.Head);
    auto* best=head->Next;
    if (best==head) return nullptr;
    for (auto* node=best->Next;node!=head;node=node->Next) if (node->Weight>best->Weight) best=node;
    if (best==head) return nullptr;
    auto* world=*engine::modes::Manager_Field<World_WR*,0x38>();
    return collision::Find_Object_By_Id(world->Objects,best->Id);
}
void* Wrapped_Object_WR(void* wrapper) { return ::engine::lua::Wrapped_Object_Value<void*>(wrapper); }
void* Wrapped_Player_WR(void* wrapper) { return reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(wrapper)); }
void Destroy_Aggregate_WR(Enum_Map_WR& map) { statics::Destroy_Hash_Map_Trivial<0x18>(reinterpret_cast<std::uint8_t*>(&map)); }
}
namespace leaf {
void* Set_Cinematic_Weight_WR(void* self,void* script_arg,void* params_arg) {
    auto* script=static_cast<LuaScriptClass*>(script_arg);
    auto* params=static_cast<LuaTable*>(params_arg);
    const auto count=Param_Count(params);
    if (count<3 || count>4) { leaf::Script_Error_VR(script,"Apply_Markup - Invalid number of parameters.  Expected 3 or 4, got %d.",count); return nullptr; }
    auto* player=Cast_Reference_WR(Param(params,0),luascript::type_info::kPlayerWrapper);
    if (!player) { leaf::Script_Error_VR(script,"Apply_Markup - Invalid type for parameter 1.  Expected player."); return nullptr; }
    auto* object=Cast_Reference_WR(Param(params,1),luascript::type_info::kGameObjectWrapper);
    auto* target=Cast_Reference_WR(Param(params,1),luascript::type_info::kAITargetLocationWrapper);
    auto* other=Cast_Reference_WR(Param(params,1),luascript::type_info::kPlayerWrapper);
    auto* table=Cast_Reference_WR(Param(params,1),luascript::type_info::kLuaTable);
    auto* number=static_cast<LuaNumber*>(Cast_Reference_WR(Param(params,2),luascript::type_info::kLuaNumber));
    LuaTable* result=nullptr;
    if (!number) Script_Error(script,reimpl::at<const char>(0x1408b8bb8));
    else {
        LuaVar* status_var=nullptr;
        if (Param_Count(params)==4) {
            auto* candidate=Param(params,3);
            if (candidate && Is_Kind_Of(candidate,0x140a445b0)) status_var=candidate;
        }
        if (!status_var) status_var=static_cast<LuaVar*>(Create_Markup_Status_QF(0x81b));
        if (status_var) {
            auto* status=reinterpret_cast<Markup_Status_WR*>(status_var);
            const float weight=static_cast<float>(number->Value);
            auto** initial=status->Targets.First;
            for (std::uint32_t i=0;i<status->Targets.size();++i) {
                if (initial[i]) initial[i]->Weight=static_cast<double>(-status->Weight)+initial[i]->Weight;
            }
            if (status->Targets.size()) status->Targets.Last=status->Targets.First;
            auto* signals=statics::Signal_Generator();
            Detach_Typed_Memberships_SW(reinterpret_cast<std::uintptr_t>(signals),status->Membership);
            status->Weight=weight;
            bool valid=true;
            if (object) {
                const float value=static_cast<float>(number->Value);
                auto* type=Wrapped_Object_WR(object);
                auto* owner=Wrapped_Player_WR(player);
                Add_Matching_Type_Weight_UQ(self,owner,type,value,status);
            } else if (target) {
                const float value=static_cast<float>(number->Value);
                Add_Timed_Object_TX(self,reinterpret_cast<AITargetLocationWrapper*>(target)->Target,value,status);
            } else if (other) {
                const float value=static_cast<float>(number->Value);
                auto* type=Wrapped_Player_WR(other);
                auto* owner=Wrapped_Player_WR(player);
                Attach_Cinematic_Weight_UT(self,owner,type,value,status);
            } else if (table) {
                const float value=static_cast<float>(number->Value);
                auto* owner=Wrapped_Player_WR(player);
                Add_Source_Type_Weights_UV(self,owner,table,value,status);
            } else { Script_Error(script,reimpl::at<const char>(0x1408b8c00)); valid=false; }
            if (valid) result=Return_Variable(static_cast<LuaUserVar*>(self),status_var);
        }
    }
    Release_Reference_WR(number); Release_Reference_WR(table); Release_Reference_WR(other);
    Release_Reference_WR(target); Release_Reference_WR(object); Release_Reference_WR(player);
    return result;
}
REIMPL_REPLACE(0x14069d110,leaf::Set_Cinematic_Weight_WR);
void* Find_Deadly_Enemy_WR(void*,void* script_arg,void* params_arg) {
    auto* script=static_cast<LuaScriptClass*>(script_arg);
    auto* params=static_cast<LuaTable*>(params_arg);
    const auto count=Param_Count(params);
    if (count!=1 && count!=3) { Script_Error(script,"FindDeadlyEnemy expected one or three arguments, received %llu",count); return nullptr; }
    void* chosen=nullptr;
    if (count==3) {
        auto* target=static_cast<AITargetLocationWrapper*>(Cast_Reference_WR(Param(params,0),luascript::type_info::kAITargetLocationWrapper));
        if (!target || !target->Target) {
            Script_Error(script,"FindDeadlyEnemy expected a valid target location"); Release_Reference_WR(target); return nullptr;
        }
        auto* number=static_cast<LuaNumber*>(Cast_Reference_WR(Param(params,1),luascript::type_info::kLuaNumber));
        if (!number || 0.0>=number->Value) {
            Script_Error(script,number?"FindDeadlyEnemy expected a positive radius":"FindDeadlyEnemy expected a numeric radius");
            Release_Reference_WR(number); Release_Reference_WR(target); return nullptr;
        }
        auto* player=Cast_Reference_WR(Param(params,2),luascript::type_info::kPlayerWrapper);
        if (!player || !Wrapped_Player_WR(player)) {
            Script_Error(script,"FindDeadlyEnemy expected a valid player");
            Release_Reference_WR(player); Release_Reference_WR(number); Release_Reference_WR(target); return nullptr;
        }
        auto* owner=static_cast<Player_Filter_WR*>(Wrapped_Player_WR(player));
        const float radius=static_cast<float>(number->Value);
        const float* point=target->Target->VTable->Get_Position(target->Target);
        float position[3]={point[0],point[1],point[2]};
        auto* world=*engine::modes::Manager_Field<World_WR*,0x38>();
        auto* nearby=static_cast<Object_List_WR*>(Filter_Objects_KX(world->Objects,0x3e,owner->Id,-1,position,radius,0x7fffffff,-1));
        Enum_Map_WR map; Construct_Enum_Map_WR(map,0x18);
        for (std::int32_t i=0;i<nearby->Count;++i) if (nearby->Data[i]) Aggregate_Object_Values_VL(nearby->Data[i],&map);
        chosen=Aggregate_Result_WR(map); Destroy_Aggregate_WR(map);
        Release_Reference_WR(player); Release_Reference_WR(number); Release_Reference_WR(target);
    } else {
        auto* task=Cast_Reference_WR(Param(params,0),luascript::type_info::kTaskForceClass);
        auto* target=static_cast<AITargetLocationWrapper*>(Cast_Reference_WR(Param(params,0),luascript::type_info::kAITargetLocationWrapper));
        auto* object=Cast_Reference_WR(Param(params,0),luascript::type_info::kGameObjectWrapper);
        static const bool trace=engine::development::Background()&&
            engine::development::Environment("EAW_FORK_ABILITY_SUITE")=="1";
        auto observe=[&](const char* outcome){
            if(!trace)return;
            const auto* name=reinterpret_cast<const game_stl::String*>(static_cast<char*>(script_arg)+0x68);
            if (!object && !target && !task && Param(params,0)) {
                auto* value=Param(params,0);
                std::fprintf(stderr,"Fork Lua unrecognized argument: script=%s tag=%d position=%d player=%d type=%d\n",
                    name->c_str(),value->Get_Var_Type(),int(Is_Kind_Of(value,luascript::type_info::kPositionWrapper)),
                    int(Is_Kind_Of(value,luascript::type_info::kPlayerWrapper)),int(Is_Kind_Of(value,luascript::type_info::kGameObjectTypeWrapper)));
            }
            std::fprintf(stderr,"Fork Lua FindDeadlyEnemy: script=%s argument=%s result=%s\n",name->c_str(),
                task?"force":target?"target":object?"object":Param(params,0)?"other":"nil",outcome);
        };
        bool valid=true;
        if (task) {
            Enum_Map_WR map; Construct_Enum_Map_WR(map,0x18);
            auto* members=reinterpret_cast<Task_Members_WR*>(task);
            for (std::uint32_t i=0;i<static_cast<std::uint32_t>(members->Last-members->First);++i) {
                LuaVar* reference;
                auto** entry=static_cast<LuaVar**>(Get_Entry_To_Out_Then_Slot0_Entry(task,&reference,i));
                auto* item=Wrapped_Object_WR(*entry);
                Release_Reference_WR(reference);
                if (item) Aggregate_Object_Values_VL(item,&map);
            }
            chosen=Aggregate_Result_WR(map); Destroy_Aggregate_WR(map);
        } else if (target && target->Target && target->Target->VTable->Get_Target_Object(target->Target)) {
            chosen=Highest_Aggregate_Object_VY(target->Target->VTable->Get_Target_Object(target->Target));
        } else if (object && Wrapped_Object_WR(object)) chosen=Highest_Aggregate_Object_VY(Wrapped_Object_WR(object));
        else { observe("rejected"); Script_Error(script,"FindDeadlyEnemy expected a task force, a target with an object or a live game object"); valid=false; }
        if (valid) observe(chosen?"candidate":"none");
        Release_Reference_WR(object); Release_Reference_WR(target); Release_Reference_WR(task);
        if (!valid) return nullptr;
    }
    if (!chosen) return nullptr;
    auto* wrapper=static_cast<LuaVar*>(Wrap_Game_Object_RP(chosen,script,1));
    if (!wrapper) return nullptr;
    auto* result=Alloc_Lua_Table(); Push(result,wrapper); return result;
}
REIMPL_REPLACE(0x14069c080,leaf::Find_Deadly_Enemy_WR);
}

#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_wo/leaf_api_wo.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include <emmintrin.h>
namespace {
struct Production_Object_WR { std::uint8_t Pad_0[0x35b]; std::uint8_t Production; };
static_assert(offsetof(Production_Object_WR,Production)==0x35b);
struct Production_Player_WR { std::uint8_t Pad_0[0x68]; void* Faction; };
static_assert(offsetof(Production_Player_WR,Faction)==0x68);
struct Production_UI_WR {
    std::uint8_t Pad_0[0xfc0]; void* Camera;
    std::uint8_t Pad_fc8[0x40]; float Width; float Height;
    std::uint8_t Pad_1010[0x10a8]; Object_WR* Selected;
    std::uint8_t Pad_20c0[0x5c]; std::int32_t Mode;
};
static_assert(offsetof(Production_UI_WR,Camera)==0xfc0);
static_assert(offsetof(Production_UI_WR,Width)==0x1008);
static_assert(offsetof(Production_UI_WR,Height)==0x100c);
static_assert(offsetof(Production_UI_WR,Selected)==0x20b8);
static_assert(offsetof(Production_UI_WR,Mode)==0x211c);
bool Owned_Production_Type_WR(void* type,void* player) {
    auto* list=static_cast<Object_List_WR*>(leaf::Collect_Objects_Of_Type_BQ((*engine::modes::Manager_Field<World_WR*,0x38>())->Objects,type,nullptr));
    for (std::int32_t i=0;i<list->Count;++i) if (list->Data[i] && Lookup_Owner_WR(list->Data[i]->OwnerId)==player) return true;
    return false;
}
void* Production_Button_WR(std::int32_t index) { return reinterpret_cast<void*>(leaf_c::Global_Table72_Value(index)); }
}
namespace leaf {
void Show_Production_Options_WR(void* self,void* object) {
    auto* ui=static_cast<Production_UI_WR*>(self);
    if (engine::graphics::Reduced_Graphics() || !object || static_cast<Production_Object_WR*>(object)->Production==0xff) return;
    auto* player=static_cast<Production_Player_WR*>(Current_Pointer(::players::Primary_Field<void>()));
    if (!player || !player->Faction) return;
    auto* faction=player->Faction;
    auto* item=static_cast<Object_WR*>(object);
    if (static_cast<std::int32_t>(Production_Option_Count_BW(item->Type,faction))<1) return;
    std::int32_t index=0x211;
    CommandBar_Set_Selection_OT(self,1,reinterpret_cast<std::uintptr_t>(object));
    if (static_cast<std::uint32_t>(ui->Mode-2)<=1 && ui->Selected) {
        float point[3]={ui->Selected->Position[0],ui->Selected->Position[1],ui->Selected->Position[2]};
        float x=0.0f,y=0.0f;
        Project_World_Point_BW((*engine::modes::Manager_Field<World_WR*,0x38>())->Camera,point,&x,&y,nullptr);
        x*=ui->Width; y*=ui->Height;
        float color[3]={1.0f,1.0f,1.0f};
        float origin[4],direction[6];
        Camera_Pixel_Ray_RY(ui->Camera,_mm_cvttss_si32(_mm_set_ss(x)),_mm_cvttss_si32(_mm_set_ss(y)),origin,direction);
        origin[2]=0.0f;
        void* button=Production_Button_WR(0x210);
        // Signature from call site 0x1402dcf9d: rcx,rdx,r8; r9 is vtable scratch. Slot 25.
        using Position=void(*)(void*,float*,float*);
        (*reinterpret_cast<Position**>(button))[25](button,origin,color);
    }
    Debug_Printf("%s: Production options are...\012",static_cast<Object_Type_WR*>(item->Type)->Name.c_str());
    for (std::int32_t i=0;i<static_cast<std::int32_t>(Production_Option_Count_BW(item->Type,faction));++i) {
        auto* option=static_cast<Object_Type_WR*>(Production_Option_At_BW(item->Type,faction,i));
        if (!option) continue;
        auto* proxy=static_cast<leaf_c::BitTableOwner*>(option->Proxy);
        if (proxy && (leaf_c::Bit_Test_Table(proxy,0x2f,1) || leaf_c::Bit_Test_Table(proxy,0x3a,1) || leaf_c::Bit_Test_Table(proxy,0x37,1))) {
            if (Owned_Production_Type_WR(proxy,player)) continue;
            if (Owned_Production_Type_WR(option,player)) continue;
        }
        Debug_Printf("%d) %s\012",i,option->Name.c_str());
        auto* button=Production_Button_WR(index);
        Set_Pointer_Slot_RX(button,object,1);
        // Signature from call site 0x1402dd166: rcx,edx=1; r8 is vtable scratch. Slot 58.
        using Enable=void(*)(void*,std::uint32_t);
        (*reinterpret_cast<Enable**>(button))[58](button,1);
        Update_Object_Button_WO(self,option,&index,1,0x216,1,1);
    }
    for (;index<=0x216;++index) {
        auto* button=Production_Button_WR(index);
        // Signature from call site 0x1402dd1f6: rcx,dl=1; r8 is vtable scratch. Slot 15.
        using Hide=void(*)(void*,std::uint8_t);
        (*reinterpret_cast<Hide**>(button))[15](button,1);
        Set_Pointer_Slot_RX(button,reinterpret_cast<void*>(~std::uintptr_t{0}),0);
        Set_Pointer_Slot_RX(button,nullptr,1);
    }
}
REIMPL_REPLACE(0x1402dcdd0,leaf::Show_Production_Options_WR);
}

#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
namespace leaf {
void Load_Gameplay_UI_Textures_WR(void* self) {engine::ui::Load_Gameplay_Textures(self);}
REIMPL_REPLACE(0x140030010,leaf::Load_Gameplay_UI_Textures_WR);
}

#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_cv/leaf_api_cv.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_vm/leaf_api_vm.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
namespace {
struct Reset_Node_WR {
    Reset_Node_WR* Left; Reset_Node_WR* Parent; Reset_Node_WR* Right;
    std::uint8_t Color; std::uint8_t Nil; std::uint8_t Pad_1a[6];
    std::uint64_t Key; void* Value;
};
static_assert(offsetof(Reset_Node_WR,Left)==0);
static_assert(offsetof(Reset_Node_WR,Parent)==8);
static_assert(offsetof(Reset_Node_WR,Right)==0x10);
static_assert(offsetof(Reset_Node_WR,Nil)==0x19);
static_assert(offsetof(Reset_Node_WR,Value)==0x28);
struct Reset_Tree_WR { Reset_Node_WR* Head; std::uint64_t Size; };
struct Reset_Pair_WR { void* Pointer; std::uint32_t Id; std::uint8_t Flag; std::uint8_t Pad_d[3]; };
static_assert(sizeof(Reset_Pair_WR)==0x10);
static_assert(offsetof(Reset_Pair_WR,Pointer)==0);
static_assert(offsetof(Reset_Pair_WR,Id)==8);
static_assert(offsetof(Reset_Pair_WR,Flag)==0xc);
struct Reset_Record_WR { std::uint8_t Bytes[0x68]; };
struct Reset_Texture_Record_WR { RefCountClass* Texture; std::uint8_t Pad_8[0x48]; };
static_assert(sizeof(Reset_Texture_Record_WR)==0x50);
struct Reset_Owned_WR {
    std::uint8_t Pad_0[0x40]; Reset_Texture_Record_WR Textures[3];
    std::uint8_t Pad_130[0x38]; RefCountClass* First;
    std::uint8_t Pad_170[0x60]; RefCountClass* Second;
};
static_assert(offsetof(Reset_Owned_WR,Textures)==0x40);
static_assert(offsetof(Reset_Owned_WR,First)==0x168);
static_assert(offsetof(Reset_Owned_WR,Second)==0x1d0);
// CommandBarClass fields touched by Reset_Command_Bar_WR (0x1403035c0).
struct Reset_UI_WR {
    std::uint8_t Active;
    std::uint8_t Pad_1[0x607];
    std::uint8_t TextActive;
    std::uint8_t Pad_609[0x7];
    game_stl::String Text;
    Reset_Tree_WR Tree630;
    std::uint8_t Pad_640[0x20];
    Reset_Tree_WR Owned;
    Reset_Tree_WR Names;
    std::uint8_t Pad_680[0x770];
    std::uint64_t ValueDf0;
    std::uint8_t Pad_df8[0x8];
    std::uint32_t FlagsE00;
    std::uint8_t Pad_e04[0x4];
    void* ValueE08;
    std::uint8_t Pad_e10[0x1d8];
    void* RenderLists;
    std::uint8_t Pad_ff0[0x48];
    void* Value1038;
    RefCountClass* Textures[16];
    std::uint8_t TexturesActive;
    std::uint8_t Pad_10c1[0xbf];
    void* Button1180;
    std::uint8_t Pad_1188[0xf2a];
    std::uint8_t Flag20b2;
    std::uint8_t Flag20b3;
    std::uint8_t Pad_20b4[0xc];
    RefCountClass* Reference20c0;
    void* Value20c8;
    std::uint8_t Pad_20d0[0x38];
    void* Button2108;
    void* Button2110;
    std::uint8_t Pad_2118[0x4];
    std::uint32_t Mode;
    std::uint8_t Pad_2120[0x4];
    std::uint32_t Value2124;
    std::uint32_t Value2128;
    std::uint8_t Pad_212c[0x24];
    std::uint64_t Value2150;
    std::uint32_t Value2158;
    std::uint8_t Pad_215c[0x34];
    void* Owner2190;
    void* Owner2198;
    std::uint8_t Pad_21a0[0x8];
    std::uint16_t Flags21a8;
    std::uint8_t Flag21aa;
    std::uint8_t Pad_21ab[0x6d];
    std::uint16_t Flags2218;
    std::uint8_t Pad_221a[0x26];
    std::uint16_t Flags2240;
    std::uint8_t Pad_2242[0x36];
    RefCountClass* Attached;
    std::uint8_t IsAttached;
    std::uint8_t Pad_2281[0x41a];
    std::uint8_t Flag269b;
    std::uint8_t Flag269c;
    std::uint8_t Pad_269d[0x9];
    std::uint8_t Flag26a6;
    std::uint8_t Pad_26a7[0x1];
    void* Owner26a8;
    std::uint8_t Pad_26b0[0x2c];
    std::uint32_t Values26dc[3];
    std::uint8_t Pad_26e8[0x80];
    DynamicVectorClass<RefCountClass*> ReferencesA;
    DynamicVectorClass<RefCountClass*> ReferencesB;
    std::uint8_t Flag2798;
    std::uint8_t Pad_2799[0x7];
    RefCountClass* Reference27a0;
    std::uint8_t Pad_27a8[0x20];
    void* Value27c8;
    void* Value27d0;
    std::uint8_t Pad_27d8[0x48];
    void* Value2820;
    std::uint8_t Pad_2828[0x38];
    std::uint64_t Values2860[2];
    std::uint8_t Pad_2870[0x8];
    void* Value2878;
    std::uint8_t Pad_2880[0x8];
    void* Value2888;
    std::uint8_t Pad_2890[0x30];
    game_stl::Vector<Reset_Pair_WR> Pairs;
    std::uint32_t PairCount;
    std::uint32_t PairId;
    void* PairCurrent;
    game_stl::Vector<Reset_Pair_WR> PlainPairs;
    std::uint32_t PlainCount;
    std::uint32_t PlainId;
    void* PlainCurrent;
    game_stl::Vector<Reset_Record_WR> Records;
    std::uint32_t RecordId;
    std::uint8_t Pad_292c[0x4];
    void* RecordCurrent;
    DynamicVectorClass<void*> ButtonsA;
    DynamicVectorClass<void*> ButtonsB;
    std::uint32_t ButtonMode;
    std::uint8_t Pad_296c[0xa4];
    std::uint32_t Value2a10;
    std::uint8_t Pad_2a14[0x2c];
    Reset_Tree_WR Tree2a40;
    std::uint8_t Pad_2a50[0x96];
    std::uint8_t Flag2ae6;
    std::uint8_t Pad_2ae7[0x1];
    RefCountClass* Reference2ae8;
};
static_assert(offsetof(Reset_UI_WR,Active)==0x0);
static_assert(offsetof(Reset_UI_WR,TextActive)==0x608);
static_assert(offsetof(Reset_UI_WR,Text)==0x610);
static_assert(offsetof(Reset_UI_WR,Tree630)==0x630);
static_assert(offsetof(Reset_UI_WR,Owned)==0x660);
static_assert(offsetof(Reset_UI_WR,Names)==0x670);
static_assert(offsetof(Reset_UI_WR,ValueDf0)==0xdf0);
static_assert(offsetof(Reset_UI_WR,FlagsE00)==0xe00);
static_assert(offsetof(Reset_UI_WR,ValueE08)==0xe08);
static_assert(offsetof(Reset_UI_WR,RenderLists)==0xfe8);
static_assert(offsetof(Reset_UI_WR,Value1038)==0x1038);
static_assert(offsetof(Reset_UI_WR,Textures)==0x1040);
static_assert(offsetof(Reset_UI_WR,TexturesActive)==0x10c0);
static_assert(offsetof(Reset_UI_WR,Button1180)==0x1180);
static_assert(offsetof(Reset_UI_WR,Flag20b2)==0x20b2);
static_assert(offsetof(Reset_UI_WR,Flag20b3)==0x20b3);
static_assert(offsetof(Reset_UI_WR,Reference20c0)==0x20c0);
static_assert(offsetof(Reset_UI_WR,Value20c8)==0x20c8);
static_assert(offsetof(Reset_UI_WR,Button2108)==0x2108);
static_assert(offsetof(Reset_UI_WR,Button2110)==0x2110);
static_assert(offsetof(Reset_UI_WR,Mode)==0x211c);
static_assert(offsetof(Reset_UI_WR,Value2124)==0x2124);
static_assert(offsetof(Reset_UI_WR,Value2128)==0x2128);
static_assert(offsetof(Reset_UI_WR,Value2150)==0x2150);
static_assert(offsetof(Reset_UI_WR,Value2158)==0x2158);
static_assert(offsetof(Reset_UI_WR,Owner2190)==0x2190);
static_assert(offsetof(Reset_UI_WR,Owner2198)==0x2198);
static_assert(offsetof(Reset_UI_WR,Flags21a8)==0x21a8);
static_assert(offsetof(Reset_UI_WR,Flag21aa)==0x21aa);
static_assert(offsetof(Reset_UI_WR,Flags2218)==0x2218);
static_assert(offsetof(Reset_UI_WR,Flags2240)==0x2240);
static_assert(offsetof(Reset_UI_WR,Attached)==0x2278);
static_assert(offsetof(Reset_UI_WR,IsAttached)==0x2280);
static_assert(offsetof(Reset_UI_WR,Flag269b)==0x269b);
static_assert(offsetof(Reset_UI_WR,Flag269c)==0x269c);
static_assert(offsetof(Reset_UI_WR,Flag26a6)==0x26a6);
static_assert(offsetof(Reset_UI_WR,Owner26a8)==0x26a8);
static_assert(offsetof(Reset_UI_WR,Values26dc)==0x26dc);
static_assert(offsetof(Reset_UI_WR,ReferencesA)==0x2768);
static_assert(offsetof(Reset_UI_WR,ReferencesB)==0x2780);
static_assert(offsetof(Reset_UI_WR,Flag2798)==0x2798);
static_assert(offsetof(Reset_UI_WR,Reference27a0)==0x27a0);
static_assert(offsetof(Reset_UI_WR,Value27c8)==0x27c8);
static_assert(offsetof(Reset_UI_WR,Value27d0)==0x27d0);
static_assert(offsetof(Reset_UI_WR,Value2820)==0x2820);
static_assert(offsetof(Reset_UI_WR,Values2860)==0x2860);
static_assert(offsetof(Reset_UI_WR,Value2878)==0x2878);
static_assert(offsetof(Reset_UI_WR,Value2888)==0x2888);
static_assert(offsetof(Reset_UI_WR,Pairs)==0x28c0);
static_assert(offsetof(Reset_UI_WR,PairCount)==0x28d8);
static_assert(offsetof(Reset_UI_WR,PairId)==0x28dc);
static_assert(offsetof(Reset_UI_WR,PairCurrent)==0x28e0);
static_assert(offsetof(Reset_UI_WR,PlainPairs)==0x28e8);
static_assert(offsetof(Reset_UI_WR,PlainCount)==0x2900);
static_assert(offsetof(Reset_UI_WR,PlainId)==0x2904);
static_assert(offsetof(Reset_UI_WR,PlainCurrent)==0x2908);
static_assert(offsetof(Reset_UI_WR,Records)==0x2910);
static_assert(offsetof(Reset_UI_WR,RecordId)==0x2928);
static_assert(offsetof(Reset_UI_WR,RecordCurrent)==0x2930);
static_assert(offsetof(Reset_UI_WR,ButtonsA)==0x2938);
static_assert(offsetof(Reset_UI_WR,ButtonsB)==0x2950);
static_assert(offsetof(Reset_UI_WR,ButtonMode)==0x2968);
static_assert(offsetof(Reset_UI_WR,Value2a10)==0x2a10);
static_assert(offsetof(Reset_UI_WR,Tree2a40)==0x2a40);
static_assert(offsetof(Reset_UI_WR,Flag2ae6)==0x2ae6);
static_assert(offsetof(Reset_UI_WR,Reference2ae8)==0x2ae8);

void Clear_Reset_Tree_WR(Reset_Tree_WR& tree,std::uintptr_t /*erase*/,std::size_t node_size) {
    auto* head=tree.Head;
    foundation::Erase_Trivial_Tree_Storage(head->Parent,node_size);
    head->Parent=head; head->Left=head; head->Right=head; tree.Size=0;
}
void Release_Reset_Reference_WR(RefCountClass*& value) { if (value) { value->Release(); value=nullptr; } }
void Delete_Reset_Owner_WR(void*& value) {
    if (!value) return;
    // Signature from call sites 0x140303906 / 0x140303923: rcx,edx=1, slot 0.
    using Destroy=void*(*)(void*,std::uint32_t);
    (*reinterpret_cast<Destroy**>(value))[0](value,1); value=nullptr;
}
void Delete_Reset_Button_WR(void* value) {
    if (!value) return;
    leaf::Destroy_Text_Button_VM(value); game_stl::Game_Delete(value,0x7e8);
}
}
namespace leaf {
void Reset_Command_Bar_WR(void* self) {
    engine::maps::Detach_Marker_Borrowers(self);
    engine::ui::Clear_Command_Models(self);
    auto* ui=static_cast<Reset_UI_WR*>(self);
    ui->Flag269c=0; ui->TextActive=0; ui->Text.Size=0;
    const_cast<char*>(ui->Text.c_str())[0]=0;
    auto* head=ui->Names.Head;
    foundation::Erase_String_Tree50(&ui->Names,&ui->Names,head->Parent);
    head->Parent=head; head->Left=head; head->Right=head; ui->Names.Size=0;
    engine::ui::Clear_Objective_Widgets(self);
    engine::ui::Clear_Component_Payloads(self);
    engine::ui::Clear_Command_Settings_Payloads(self);
    Clear_Reset_Tree_WR(ui->Tree630,0,0x30);
    engine::ui::Clear_Named_Bindings();
    ui->Mode=0; ui->Value2150=0; ui->ValueDf0=0; ui->Value2158=7;
    Select_Component_UC(self,nullptr,0,0);
    ui->Value2128=0; ui->Active=0; ui->Value20c8=nullptr;
    ui->Value27c8=nullptr; ui->Value27d0=nullptr; ui->Value2820=nullptr;
    ui->Values2860[0]=0; ui->Values2860[1]=0; ui->Value2878=nullptr; ui->Value2888=nullptr;
    if (ui->Owner26a8) { Remove_From_Six_Render_Lists_CE(ui->RenderLists,ui->Owner26a8); Delete_Reset_Owner_WR(ui->Owner26a8); }
    for (std::int32_t i=0;i<4;++i) leaf_er::Release_Slot_Pointer_Entry(self,i);
    Clear_Ten_Render_Records_OS(self);
    if (ui->IsAttached) {
        auto* world=*engine::modes::Manager_Field<void*,0x38>();
        if (world) {
            // Signature from call site 0x140303761: rcx only, slot 32; full RAX read.
            using Get=void*(*)(void*);
            auto* manager=(*reinterpret_cast<Get**>(world))[32](world);
            // Signature from call site 0x140303774: rcx,rdx attached; r8 is vtable scratch, slot 6.
            using Remove=void(*)(void*,void*);
            (*reinterpret_cast<Remove**>(manager))[6](manager,ui->Attached);
            Set_Flag_Pair(ui->Attached,1);
            leaf_f::Set_Flag_Bit7(static_cast<leaf_f::FlagOwner*>(static_cast<void*>(ui->Attached)),0);
            ui->IsAttached=0;
        }
    }
    Release_Reset_Reference_WR(ui->Attached); ui->Value1038=nullptr;
    for (auto* node=ui->Owned.Head->Left;node!=ui->Owned.Head;) {
        auto* owned=static_cast<Reset_Owned_WR*>(node->Value);
        if (owned) {
            if (owned->Second) owned->Second->Release();
            if (owned->First) owned->First->Release();
            for (int i=2;i>=0;--i) if (owned->Textures[i].Texture) owned->Textures[i].Texture->Release();
            game_stl::Game_Delete(owned,0x208);
        }
        if (!node->Right->Nil) { node=node->Right; while (!node->Left->Nil) node=node->Left; }
        else { auto* parent=node->Parent; while (!parent->Nil && node==parent->Right) { node=parent; parent=parent->Parent; } node=parent; }
    }
    Clear_Reset_Tree_WR(ui->Owned,0,0x30);
    ui->FlagsE00=0x01010101; ui->Flag20b3=0;
    Release_Command_Bar_Texture_LY(); Destroy_UI_Records_VU(self);
    ui->Value2124=1; ui->Flags21a8=0; ui->Flag21aa=0; ui->ValueE08=nullptr; ui->Flag269b=0;
    Delete_Reset_Owner_WR(ui->Owner2190); Delete_Reset_Owner_WR(ui->Owner2198);
    ui->Flags2218=0; ui->Flags2240=0x100; ui->Flag20b2=0;
    Release_Reset_Reference_WR(ui->Reference20c0); ui->Flag2ae6=0; Release_Reset_Reference_WR(ui->Reference2ae8);
    ui->Values26dc[0]=0; ui->Values26dc[1]=0; ui->Values26dc[2]=0;
    Clear_UI_Entries_BW(self); Destroy_Owned_Text_Buttons_WI(self);
    for (auto& texture:ui->Textures) Release_Reset_Reference_WR(texture);
    ui->TexturesActive=0;
    Delete_Reset_Button_WR(ui->Button2108); ui->Button2108=nullptr;
    Delete_Reset_Button_WR(ui->Button2110); ui->Button2110=nullptr;
    Delete_Reset_Button_WR(ui->Button1180); ui->Button1180=nullptr;
    ui->PairCurrent=nullptr; ui->PairCount=0;
    auto* pair_end=ui->Pairs.Last;
    if (ui->Pairs.First!=pair_end) { for (auto* p=ui->Pairs.First;p!=pair_end;++p) Clear_Qword_Pair_RV(p); }
    ui->Pairs.Last=ui->Pairs.First; ui->PairId=0x3fffff;
    ui->PlainCurrent=nullptr; ui->PlainCount=0;
    auto* plain_end=ui->PlainPairs.Last;
    if (ui->PlainPairs.First!=plain_end) for (auto* p=ui->PlainPairs.First;p!=plain_end;++p) { p->Pointer=nullptr; p->Id=0; p->Flag=0; }
    ui->PlainPairs.Last=ui->PlainPairs.First; ui->PlainId=0x3fffff;
    ui->RecordCurrent=nullptr; ui->RecordId=0x3fffff;
    auto* record_end=ui->Records.Last;
    if (ui->Records.First!=record_end) for (auto* p=ui->Records.First;p!=record_end;++p) Destroy_List_Record_KL(p);
    ui->Records.Last=ui->Records.First;
    ui->ButtonMode=1; ui->Value2a10=0;
    for (std::int32_t i=0;i<ui->ButtonsA.ActiveCount;++i) Delete_Reset_Button_WR(ui->ButtonsA.Vector[i]);
    ui->ButtonsA.ActiveCount=0;
    for (std::int32_t i=0;i<ui->ButtonsB.ActiveCount;++i) Delete_Reset_Button_WR(ui->ButtonsB.Vector[i]);
    ui->ButtonsB.ActiveCount=0;
    for (std::int32_t i=0;i<ui->ReferencesA.ActiveCount;++i) { auto** data=ui->ReferencesA.Vector; Release_Reset_Reference_WR(data[i]); }
    for (std::int32_t i=0;i<ui->ReferencesB.ActiveCount;++i) { auto** data=ui->ReferencesB.Vector; Release_Reset_Reference_WR(data[i]); }
    ui->Flag2798=0; Release_Reset_Reference_WR(ui->Reference27a0);
    Clear_Detached_UI_References_CV(self); Reset_Interface_Resources_WL(self); ui->Flag26a6=0;
    engine::maps::Clear_Marker_Payloads(self);
    Clear_Reset_Tree_WR(ui->Tree2a40,0,0x38);
}
REIMPL_REPLACE(0x1403035c0,leaf::Reset_Command_Bar_WR);
}

#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include <Windows.h>
namespace {
struct Planet_Button_Record_WR {
    Object_WR* Object;
    Object_WR* Members[28];
    void* Buttons[19];
    std::uint8_t Pad_180[8];
};
static_assert(sizeof(Planet_Button_Record_WR)==0x188);
static_assert(offsetof(Planet_Button_Record_WR,Object)==0);
static_assert(offsetof(Planet_Button_Record_WR,Members)==8);
static_assert(offsetof(Planet_Button_Record_WR,Buttons)==0xe8);
struct Planet_Command_UI_WR {
    std::uint8_t Pad_0[0xde0]; Planet_Button_Record_WR* Records;
    std::uint8_t Pad_de8[0x20]; Object_WR* Selection;
    std::uint8_t Pad_e10[0x1220]; Object_WR* Current;
    std::uint8_t Pad_2038[0x128]; void* SelectedButton;
    std::uint8_t Pad_2168[0x5c]; std::uint8_t Flags;
    std::uint8_t Pad_21c5[0x543]; game_stl::String FactionNames[3];
    std::uint8_t Pad_2768[0xc8]; bool (*SelectionAllowed)();
};
static_assert(offsetof(Planet_Command_UI_WR,Records)==0xde0);
static_assert(offsetof(Planet_Command_UI_WR,Selection)==0xe08);
static_assert(offsetof(Planet_Command_UI_WR,Current)==0x2030);
static_assert(offsetof(Planet_Command_UI_WR,SelectedButton)==0x2160);
static_assert(offsetof(Planet_Command_UI_WR,Flags)==0x21c4);
static_assert(offsetof(Planet_Command_UI_WR,FactionNames)==0x2708);
static_assert(offsetof(Planet_Command_UI_WR,SelectionAllowed)==0x2830);
struct Planet_Tree_Item_WR {
    Planet_Tree_Item_WR* Left; Planet_Tree_Item_WR* Parent; Planet_Tree_Item_WR* Right;
    std::uint8_t Color; std::uint8_t Nil; std::uint8_t Pad_1a[6];
    std::int32_t Key; std::uint8_t Pad_24[4];
    game_stl::Vector<std::uint8_t[0x30]> Entries;
};
static_assert(offsetof(Planet_Tree_Item_WR,Left)==0);
static_assert(offsetof(Planet_Tree_Item_WR,Parent)==8);
static_assert(offsetof(Planet_Tree_Item_WR,Right)==0x10);
static_assert(offsetof(Planet_Tree_Item_WR,Nil)==0x19);
static_assert(offsetof(Planet_Tree_Item_WR,Key)==0x20);
static_assert(offsetof(Planet_Tree_Item_WR,Entries)==0x28);
struct Planet_Command_Data_WR {
    std::uint8_t Pad_0[0xa0]; Planet_Tree_Item_WR* Actions;
    std::uint8_t Pad_a8[0x23a]; std::uint8_t Corrupting; std::uint8_t Removing;
    std::uint8_t Pad_2e4[0x10]; std::int32_t CorruptionType;
};
static_assert(offsetof(Planet_Command_Data_WR,Actions)==0xa0);
static_assert(offsetof(Planet_Command_Data_WR,Corrupting)==0x2e2);
static_assert(offsetof(Planet_Command_Data_WR,Removing)==0x2e3);
static_assert(offsetof(Planet_Command_Data_WR,CorruptionType)==0x2f4);
struct Planet_Owner_WR { std::uint32_t Unused; std::int32_t Id; std::uint32_t Unused8; std::int32_t Relation; };
static_assert(offsetof(Planet_Owner_WR,Id)==4);
static_assert(offsetof(Planet_Owner_WR,Relation)==0xc);
struct Planet_Type_Selection_WR { std::uint8_t Pad_0[0x13]; std::uint8_t Enabled; };
static_assert(offsetof(Planet_Type_Selection_WR,Enabled)==0x13);
struct Planet_Button_WR { std::uint8_t Pad_0[0xa8]; std::int32_t Id; };
static_assert(offsetof(Planet_Button_WR,Id)==0xa8);
struct Planet_Selection_WR { std::uint8_t Pad_0[0x28]; void* Object; };
static_assert(offsetof(Planet_Selection_WR,Object)==0x28);
struct Planet_Object_Flags_WR { std::uint8_t Pad_0[0x3a0]; std::uint8_t Flags; };
static_assert(offsetof(Planet_Object_Flags_WR,Flags)==0x3a0);
struct Faction_Command_WR { std::uint8_t Pad_0[0x10b]; std::uint8_t CanCorrupt; };
static_assert(offsetof(Faction_Command_WR,CanCorrupt)==0x10b);
void* Planet_Behavior_WR(Object_WR* object,std::uint32_t kind) {
    // Signature from call sites 0x1403ec3be, 0x1403ec3d1, 0x1403ed273: rcx,edx; slot 2; RAX pointer.
    using Fn=void*(*)(void*,std::uint32_t);
    return reinterpret_cast<Fn>(object->Vtable[2])(object,kind);
}
// Button virtual signatures from their call sites in 0x1403ec380:
// slot 15 (+78), e.g. 0x1403ec98b/0x1403ec9e3: rcx, edx=0 or dl=1; nothing read.
void Planet_Hide_WR(void* button,std::uint8_t hidden) {
    using Fn=void(*)(void*,std::uint8_t); (*reinterpret_cast<Fn**>(button))[15](button,hidden);
}
// slot 34 (+110), 0x1403ec416/0x1403ecc96/0x1403eccc8: rcx,edx,r8,r9, no return.
void Planet_Disable_WR(void* button,std::uint32_t disabled,std::uint8_t first,std::uint8_t second) {
    using Fn=void(*)(void*,std::uint32_t,std::uint8_t,std::uint8_t);
    (*reinterpret_cast<Fn**>(button))[34](button,disabled,first,second);
}
// slot 20 (+a0), e.g. 0x1403ec9ac: rcx,rdx text,r8d=0, no return.
void Planet_Set_Text_WR(void* button,const char* text,void* const* saved=nullptr) {
    using Fn=void(*)(void*,const char*,std::uint32_t);
    auto* table=saved?saved:*reinterpret_cast<void***>(button);
    reinterpret_cast<Fn>(table[20])(button,text,0);
}
const char* Planet_Text_WR(void* button,std::uint32_t index) {
    return statics::String_Element_Or_Null<0x90>(reinterpret_cast<const std::uint8_t*>(button), index);
}
void* Planet_Faction_WR(Object_WR* object) {
    auto* owner=static_cast<Production_Player_WR*>(Lookup_Owner_WR(object->OwnerId));
    return owner?owner->Faction:nullptr;
}
void Mark_Planet_Faction_WR(Object_WR* object,void* const* factions,bool* flags) {
    if (Planet_Faction_WR(object)==factions[0]) flags[0]=true;
    else if (Planet_Faction_WR(object)==factions[1]) flags[1]=true;
    else if (Planet_Faction_WR(object)==factions[2]) flags[2]=true;
}
DynamicVectorClass<Object_WR*> Planet_Vector_WR() {
    DynamicVectorClass<Object_WR*> vector{}; engine::modes::Install_Vector_Table(&vector,engine::modes::Vector_Kind::Object_Pointers); return vector;
}
void Free_Planet_Vector_WR(DynamicVectorClass<Object_WR*>& vector) {
    engine::modes::Install_Vector_Table(&vector,engine::modes::Vector_Kind::Object_Pointers);
    if (!vector.Vector) return;
    if (vector.IsAllocated) {
        using Heap=HANDLE(WINAPI*)(); using Free=BOOL(WINAPI*)(HANDLE,DWORD,void*);
        auto heap=(*reimpl::at<Heap>(reimpl::Import::KERNEL32_GetProcessHeap))();
        (*reimpl::at<Free>(reimpl::Import::KERNEL32_HeapFree))(heap,0,vector.Vector);
    } else game_stl::Game_Delete(vector.Vector,0);
}
// The original inlines DynamicVectorClass<GameObjectClass*>::Resize. Copy the
// old capacity (including unused slots), and preserve the allocation flag.
void Grow_Planet_Vector_WR(DynamicVectorClass<Object_WR*>& vector,std::int32_t new_capacity) {
    auto* old=vector.Vector;
    const auto old_capacity=vector.VectorMax;
    if (!new_capacity) {
        if (old) { Free_Planet_Vector_WR(vector); vector.Vector=nullptr; vector.VectorMax=0; vector.ActiveCount=0; }
        return;
    }
    const auto elements=static_cast<std::uint64_t>(static_cast<std::int64_t>(new_capacity));
    const auto bytes=elements>~std::uint64_t{0}/8?~std::uint64_t{0}:elements*8;
    Object_WR** storage;
    if (vector.IsAllocated) {
        using Heap=HANDLE(WINAPI*)(); auto heap=(*reimpl::at<Heap>(reimpl::Import::KERNEL32_GetProcessHeap))();
        if (old) {
            using Resize=void*(WINAPI*)(HANDLE,DWORD,void*,std::size_t);
            storage=static_cast<Object_WR**>((*reimpl::at<Resize>(reimpl::Import::KERNEL32_HeapReAlloc))(heap,0,old,bytes));
        } else {
            using Alloc=void*(WINAPI*)(HANDLE,DWORD,std::size_t);
            storage=static_cast<Object_WR**>((*reimpl::at<Alloc>(reimpl::Import::KERNEL32_HeapAlloc))(heap,0,bytes));
        }
    } else {
        storage=static_cast<Object_WR**>(foundation::Allocate(bytes));
        if (old) {
            const auto count=new_capacity<old_capacity?new_capacity:old_capacity;
            for (std::int32_t i=0;i<count;++i) storage[i]=old[i];
            game_stl::Game_Delete(old,0);
        }
    }
    vector.Vector=storage; vector.VectorMax=new_capacity;
    vector.ActiveCount=old?(vector.ActiveCount<new_capacity?vector.ActiveCount:new_capacity):0;
}
void* Planet_Icon_WR(void* button,std::uint32_t index) { return const_cast<char*>(statics::String_Element_Or_Null<0xa8>(static_cast<const std::uint8_t*>(button),index)); }
// slot 23 (+b8), 0x1403ed167/0x1403ed466/0x1403ed54c: rcx,rdx pointer, no return.
void Planet_Set_Icon_WR(void* button,void* icon,void* const* saved=nullptr) {
    using Fn=void(*)(void*,void*); auto* table=saved?saved:*reinterpret_cast<void***>(button);
    reinterpret_cast<Fn>(table[23])(button,icon);
}
void Planet_Selection_Style_WR(void* button,float* color,bool clear) {
    auto* table=*reinterpret_cast<void***>(button);
    auto* text=reimpl::original<const char*(*)(void*,std::int32_t)>(0x14034be00)(button,0);
    // Signature from call sites 0x1403ed445/0x1403ed526: rcx,rdx text; slot 22.
    using Text=void(*)(void*,const char*); reinterpret_cast<Text>(table[22])(button,text);
    table=*reinterpret_cast<void***>(button);
    auto* icon=Planet_Icon_WR(button,1); Planet_Set_Icon_WR(button,icon,table);
    Planet_Hide_WR(button,0);
    engine::graphics::Set_Color_Alpha(color,0x80);
    // Signature from call sites 0x1403ed494/0x1403ed57a: rcx,rdx=&16-byte color; slot 2.
    using Color=void(*)(void*,float*); (*reinterpret_cast<Color**>(button))[2](button,color);
    if (clear) {
        // Signature from call sites 0x1403ed4a3/0x1403ed4b5: rcx,edx=0; slots 27/26.
        using Set=void(*)(void*,std::uint32_t);
        (*reinterpret_cast<Set**>(button))[27](button,0);
        (*reinterpret_cast<Set**>(button))[26](button,0);
    }
}
}
namespace leaf {
void Update_Planet_Command_Buttons_WR(void* self,void* record_arg,std::int32_t index) {
    auto* ui=static_cast<Planet_Command_UI_WR*>(self);
    auto* record=static_cast<Planet_Button_Record_WR*>(record_arg);
    auto* behavior3=Planet_Behavior_WR(record->Object,3);
    auto* behavior6=Planet_Behavior_WR(record->Object,6);
    auto* planet=static_cast<Planet_Command_Data_WR*>(record->Object->Planet);
    if (record->Object==ui->Selection) {
        Planet_Hide_WR(record->Buttons[0],0); Planet_Disable_WR(record->Buttons[0],1,1,1); ui->Selection=nullptr;
    }
    bool hostile=false,available=false;
    const auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>());
    Find_Named_Element_Entry((&engine::factions::Primary()),&ui->FactionNames[1]);
    Current_Pointer(::players::Primary_Field<void>());
    const bool first=leaf::Object_Has_Owner_Visibility_Flag_AN(record->Object,-1);
    const bool third=leaf::Object_Has_Visibility_Bit17_AN(record->Object,-1);
    const bool ground=Has_Ground_Visibility_QL(record->Object,-1);
    const bool visible=Object_Is_Visible_To_Owner_BU(record->Object,-1);
    void* factions[3];
    for (int i=0;i<3;++i) factions[i]=Find_Named_Element_Entry((&engine::factions::Primary()),&ui->FactionNames[i]);
    bool faction_flags[3]={false,false,false};
    if (ground || first || third) {
        auto* list=static_cast<Object_List_WR*>(::statics::Field_Subobject_Or_Null<0xb8, 0xd8>(record->Object));
        for (std::int32_t i=0;i<list->Count;++i) {
            auto* object=list->Data[i];
            auto* type=static_cast<Planet_Type_Selection_WR*>(Tail_To_1403973b0_If_Nonnull(self,object));
            if (!type || !type->Enabled) continue;
            Mark_Planet_Faction_WR(object,factions,faction_flags);
            if (Relate_Flag_Owner_Pair_Entry(object,static_cast<std::uint32_t>(player),0)) hostile=true;
            else if (Object_Matches_Type_Selection_CV(self,object,type,ground,first,0,third)) available=true;
            if (faction_flags[0] && faction_flags[1] && faction_flags[2]) break;
        }
    }
    if (!(faction_flags[0] && faction_flags[1] && faction_flags[2])) {
        auto* list=static_cast<Object_List_WR*>(::statics::Field_Subobject_Or_Null<0xb8, 0xc0>(record->Object));
        for (std::int32_t i=0;i<list->Count;++i) {
            auto children=Planet_Vector_WR();
            Append_Contained_Objects_CF(list->Data[i],&children,1);
            for (std::int32_t j=0;j<children.ActiveCount;++j) {
                auto* object=children.Vector[j];
                auto* type=static_cast<Planet_Type_Selection_WR*>(Tail_To_1403973b0_If_Nonnull(self,object));
                if (!type || !type->Enabled) continue;
                if (Relate_Flag_Owner_Pair_Entry(object,static_cast<std::uint32_t>(player),0)) { hostile=true; Mark_Planet_Faction_WR(object,factions,faction_flags); }
                else {
                    if (Object_Matches_Type_Selection_CV(self,object,type,visible,first,0,third)) { available=true; Mark_Planet_Faction_WR(object,factions,faction_flags); }
                    if (!hostile) continue;
                }
                if (available) break;
            }
            Free_Planet_Vector_WR(children);
        }
    }
    const auto mode=*player_profile::Field<std::uint8_t>(&PlayerProfileClass::RedGreenFactionColors);
    const auto slot_value=reinterpret_cast<void*>(static_cast<std::intptr_t>(index));
    auto* invalid=reinterpret_cast<void*>(~std::uintptr_t{0});
    if (hostile && mode) {
        Planet_Hide_WR(record->Buttons[1],0);
        auto* table=*reinterpret_cast<void***>(record->Buttons[1]);
        auto* text=Planet_Text_WR(record->Buttons[1],0); Planet_Set_Text_WR(record->Buttons[1],text,table);
        Set_Pointer_Slot_RX(record->Buttons[1],slot_value,0); Set_Pointer_Slot_RX(record->Buttons[1],nullptr,1);
    } else { Planet_Hide_WR(record->Buttons[1],1); Set_Pointer_Slot_RX(record->Buttons[1],invalid,0); }
    if (available && mode) {
        Planet_Hide_WR(record->Buttons[2],0);
        auto* table=*reinterpret_cast<void***>(record->Buttons[2]);
        auto* text=Planet_Text_WR(record->Buttons[1],1); Planet_Set_Text_WR(record->Buttons[2],text,table);
        Set_Pointer_Slot_RX(record->Buttons[2],slot_value,0);
    } else { Planet_Hide_WR(record->Buttons[2],1); Set_Pointer_Slot_RX(record->Buttons[2],invalid,0); }
    for (int i=0;i<3;++i) {
        auto* button=record->Buttons[3+i];
        if (faction_flags[i] && !mode) {
            Planet_Hide_WR(button,0); auto* table=*reinterpret_cast<void***>(button);
            auto* text=Planet_Text_WR(button,2+i); Planet_Set_Text_WR(button,text,table);
            Set_Pointer_Slot_RX(button,slot_value,0); Set_Pointer_Slot_RX(button,factions[i],1);
        } else { Planet_Hide_WR(button,1); Set_Pointer_Slot_RX(button,invalid,0); }
    }
    const auto current=Current_Pointer_Field_4C(::players::Primary_Field<void>());
    const auto owner=static_cast<Planet_Owner_WR*>(Get_Cached_Owner_Value_KR(record->Object))->Id;
    float recharge[2];
    bool can_recharge=false;
    if (static_cast<std::int32_t>(current)==owner) {
        if (Get_First_Recharge_Entry_BU(behavior6,record->Object,0,recharge,nullptr,nullptr) ||
            Get_First_Recharge_Entry_BU(behavior6,record->Object,1,recharge,nullptr,nullptr)) can_recharge=true;
    }
    if (can_recharge) { Planet_Disable_WR(record->Buttons[6],0,0,0); Planet_Hide_WR(record->Buttons[6],0); }
    else Planet_Disable_WR(record->Buttons[6],1,1,0);
    Set_Pointer_Slot_RX(record->Buttons[6],can_recharge?slot_value:invalid,0);
    Planet_Hide_WR(record->Buttons[7],1); Planet_Hide_WR(record->Buttons[11],1);
    if (leaf::Owner_Object_Index_Valid_S(behavior3)) {
        auto id=reimpl::original<std::int32_t(*)(void*)>(0x1403f94c0)(behavior3);
        Planet_Hide_WR(record->Buttons[id==static_cast<std::int32_t>(current)?7:11],0);
    }
    auto* head=planet->Actions; auto* candidate=head; auto* node=head->Parent;
    while (!node->Nil) { if (node->Key<14) node=node->Right; else { candidate=node; node=node->Left; } }
    const bool show_action=!candidate->Nil && candidate->Key<=14 && candidate!=head && static_cast<std::int32_t>(candidate->Entries.size())>0 && static_cast<std::int32_t>(current)!=owner;
    Planet_Hide_WR(record->Buttons[8],show_action?0:1);
    const auto active_player=Current_Pointer_Field_4C(::players::Primary_Field<void>());
    auto* faction=static_cast<Production_Player_WR*>(Lookup_Owner_WR(active_player))->Faction;
    auto* color_source=static_cast<float*>(Select_Field_By_Current(faction,0));
    float color[4]; Copy_Float4(color,color_source);
    const bool ground_again=Has_Ground_Visibility_QL(record->Object,-1);
    const auto type_test=static_cast<std::uint8_t>(Flag_B9_Or_Linked_2C8_Entry(record->Object->Type,record->Object));
    bool used_fleet=false;
    if (type_test) {
        if (ground_again || Has_Ground_Visibility_Or_Bit7_QL(record->Object,-1)) {
            auto* list=static_cast<Object_List_WR*>(::statics::Field_Subobject_Or_Null<0xb8, 0xd8>(record->Object));
            if (list->Count>0) {
                auto* own=static_cast<Planet_Owner_WR*>(Get_Cached_Owner_Value_KR(record->Object));
                auto* owning_faction=static_cast<Production_Player_WR*>(Lookup_Owner_WR(own->Id))->Faction;
                float owner_color[4]; Copy_Float4(owner_color,static_cast<float*>(Select_Field_By_Current(owning_faction,0)));
                auto fleet=Planet_Vector_WR();
                for (std::int32_t i=0;i<list->Count;++i) {
                    auto* object=list->Data[i];
                    if (!object || Planet_Faction_WR(object)!=owning_faction) continue;
                    if (fleet.ActiveCount>=fleet.VectorMax) {
                        const auto cap=fleet.VectorMax; Grow_Planet_Vector_WR(fleet,cap+(cap/10<10?10:cap/10));
                    }
                    fleet.Vector[fleet.ActiveCount++]=object;
                }
                auto* button=record->Buttons[9]; Planet_Hide_WR(button,0);
                auto* table=*reinterpret_cast<void***>(button);
                auto* icon=ground_again?Planet_Icon_WR(button,1):nullptr;
                Planet_Set_Icon_WR(button,icon,table);
                Update_Fleet_Widget_VZ(self,&fleet,button,0,1);
                Free_Planet_Vector_WR(fleet);

                used_fleet=true;
            }
        }
    }
    if (!used_fleet) {
        auto* button=record->Buttons[9]; Planet_Hide_WR(button,1); Planet_Set_Text_WR(button,nullptr);
        // The original only checks the selected button when the type predicate succeeds.
        if (type_test && ui->SelectedButton) {
            const auto button_id=static_cast<Planet_Button_WR*>(ui->SelectedButton)->Id;
            if (button_id==0x1f2) {
                const auto selected_index=static_cast<std::int32_t>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(ui->SelectedButton),0));
                auto* selected=&ui->Records[selected_index];
                const auto member_index=leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(ui->SelectedButton),1);
                auto* object=selected->Members[member_index];
                if (ui->SelectedButton && object && !(static_cast<Planet_Object_Flags_WR*>(static_cast<void*>(object))->Flags&2)) {
                    auto* behavior=static_cast<Planet_Selection_WR*>(Planet_Behavior_WR(object,4));
                    bool accepted=false;
                    if (static_cast<std::uint8_t>(Selection_Matches_Masks_OW(behavior,behavior->Object))==1) {
                        if (static_cast<std::uint8_t>(Flag_B9_Or_Linked_2C8_Entry(record->Object->Type,record->Object))==1 &&
                            (static_cast<std::int32_t>(record->Object->OwnerId)==current || record->Object==selected->Object)) accepted=true;
                    } else if (!Dispatch_Object_Events_VS(self,object,record->Object)) {
                        auto children=Planet_Vector_WR(); Append_Contained_Objects_CF(object,&children,0);
                        for (std::int32_t i=0;i<children.ActiveCount;++i) {
                            if (children.Vector[i]->HasChildren!=0xff && static_cast<std::uint8_t>(Flag_B9_Or_Linked_2C8_Entry(record->Object->Type,record->Object))==1) {
                                auto* relation=static_cast<Planet_Owner_WR*>(Get_Cached_Owner_Value_KR(record->Object));
                                auto* player_object=Current_Pointer(::players::Primary_Field<void>());
                                if (Flag_Table_Is_Clear(player_object,relation->Relation) || selected->Object==record->Object) { accepted=true; break; }
                            }
                            auto* original_object=record->Object;
                            if (reimpl::original<void*(*)(void*)>(0x1403963f0)(object)==original_object &&
                                static_cast<std::uint8_t>(Sub_Query_Greater_Than_Zero_Entry(children.Vector[i],reinterpret_cast<std::uintptr_t>(original_object)))==1) { accepted=true; break; }
                        }
                        Free_Planet_Vector_WR(children);
                    }
                    // Signature from call site 0x1403ed41c: no argument register
                    // is defined after the preceding calls; callback result is AL.
                    if (accepted && record->Object==ui->Current && (selected->Object==ui->Current || ui->SelectionAllowed())) Planet_Selection_Style_WR(button,color,true);
                }
            } else if (button_id==0x202) {
                auto* relation=static_cast<Planet_Owner_WR*>(Get_Cached_Owner_Value_KR(record->Object));
                auto* player_object=Current_Pointer(::players::Primary_Field<void>());
                // Signature from call site 0x1403ed4fd: no defined argument registers; AL result.
                if (Flag_Table_Is_Clear(player_object,relation->Relation)==true && ui->SelectionAllowed()) Planet_Selection_Style_WR(button,color,false);
            }
        }
    }
    // Corruption progress and type are separate optional planet controls.
    if (record->Buttons[17]) {
        if (!planet->Corrupting && !planet->Removing) Planet_Hide_WR(record->Buttons[17],1);
        else {
            const float progress=reimpl::original<float(*)(void*,std::uint32_t)>(0x1404b7e20)(planet,0);
            game_stl::WString text; text.Pointer=nullptr; text.Size=0; text.Capacity=7;
            const char* key=planet->Removing ? "TEXT_CORRUPTION_REMOVE_PERCENT" : "TEXT_CORRUPTION_PERCENT";
            auto* localized=static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),key));
            if (&text!=localized) Assign_Wide_Text_TC(&text,localized->c_str(),localized->Size);
            // The frame reserves 0x118 bytes from rbp-20 to the next local.
            wchar_t formatted[140];
            Format_Wide_Counted_IY(formatted,0x80,text.c_str(),_mm_cvttss_si32(_mm_set_ss(progress*100.0f)));
            std::uint64_t length=0; while (formatted[length]) ++length;
            Assign_Wide_Text_TC(&text,formatted,length);
            // Signature from call site 0x1403ed68e: rcx,rdx=&wstring,r8b=1,r9d=0; slot 41.
            using SetWide=void(*)(void*,const void*,std::uint8_t,std::uint32_t);
            (*reinterpret_cast<SetWide**>(record->Buttons[17]))[41](record->Buttons[17],&text,1,0);
            Planet_Hide_WR(record->Buttons[17],0);
            if (text.Capacity>=8) game_stl::Deallocate_Bytes(text.Pointer,(text.Capacity+1)*2);
        }
    }
    if (!record->Buttons[18]) return;
    if (planet->CorruptionType==-1) {
        auto* active=static_cast<Production_Player_WR*>(Current_Pointer(::players::Primary_Field<void>()));
        if (static_cast<Faction_Command_WR*>(active->Faction)->CanCorrupt) {
            Planet_Hide_WR(record->Buttons[18],0); Set_Pointer_Slot_RX(record->Buttons[18],invalid,1);
            auto* text=static_cast<game_stl::String*>(statics::Element_Or_Null<0x12008,0x12000,32>(engine::config::Game_Constants_Field<void,0x0>(),8));
            if (text) Planet_Set_Text_WR(record->Buttons[18],text->c_str());
        } else Planet_Hide_WR(record->Buttons[18],1);
    } else if (ui->Flags&4) {
        Planet_Hide_WR(record->Buttons[18],0);
        const auto type=planet->CorruptionType;
        auto* text=static_cast<game_stl::String*>(statics::Element_Or_Null<0x12008,0x12000,32>(engine::config::Game_Constants_Field<void,0x0>(),type));
        if (text) Planet_Set_Text_WR(record->Buttons[18],text->c_str());
        Set_Pointer_Slot_RX(record->Buttons[18],reinterpret_cast<void*>(static_cast<std::intptr_t>(type)),1);
    } else Planet_Hide_WR(record->Buttons[18],1);

}
REIMPL_REPLACE(0x1403ec380,leaf::Update_Planet_Command_Buttons_WR);
}

namespace engine::ai {
bool Planet_Callback_6d9570(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Global_Context_WR(self,context,const_cast<double*>(output)))!=0;}
}
