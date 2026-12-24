#include "game/modes/collision_grid.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/statics/static_templates.hpp"
#include "game/lua/script/wrapped_object_value.hpp"
#include "game/leaf/leaf_ea/leaf_api_ea.hpp"
#include "game/leaf/leaf_jx/leaf_api_jx.hpp"
#include "game/leaf/leaf_kg/leaf_api_kg.hpp"
#include "game/leaf/leaf_acm/leaf_api_acm.hpp"
#include "game/visibility/world_masks.hpp"
#include "game/players/color_lookup.hpp"
#include "game/leaf/leaf_aq/leaf_api_aq.hpp"
#include "game/leaf/leaf_ac/leaf_api_ac.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/players/index_lookup.hpp"
#include "game/render/light_database.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/modes/world_callbacks.hpp"
#include "game/ui/component_tables.hpp"
#include "game/audio/speech_database.hpp"
#include "game/ui/control_images.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/foundation/bitfield_enums.hpp"
#include "game/lua/script/instance_registry.hpp"
#include "game/foundation/property_registry.hpp"
#include "game/visibility/fog_state.hpp"
#include "game/modes/perception_grid_dimensions.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/foundation/random_state.hpp"
#include "game/io/content_root.hpp"
#include "game/audio/miles_samples.hpp"
#include "game/render/player_palette.hpp"
#include "game/render/color_components.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/processor_power.hpp"
#include "game/render/terrain_overlay.hpp"
#include "game/localization/database.hpp"
#include "game/io/archive_manager.hpp"
#include "game/net/connection.hpp"
#include "game/timing/clock.hpp"
#include "game/net/packet_filter.hpp"
#include "game/net/packet_pool.hpp"
// Original names unknown; layouts follow the assigned routines' field accesses.
#include "game/players/registry_access.hpp"
#include "leaf_api_uy.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include <cstddef>
#include <string>
std::int64_t Name_Hash_Schrage(std::uint64_t,const std::string*);
namespace {
struct Enum_Node_UY { std::uint8_t Unknown00[0x30]; std::uint32_t Value; };
static_assert(offsetof(Enum_Node_UY,Value)==0x30);
struct Enum_Map_UY { std::uint64_t Hasher; Enum_Node_UY* Head; std::uint8_t Remaining[0x30]; };
struct Enum_Owner_UY { std::uint8_t Unknown00[0x48]; Enum_Map_UY Map; };
static_assert(offsetof(Enum_Owner_UY,Map)==0x48);
static_assert(offsetof(Enum_Map_UY,Head)==8);
struct Find_Result_UY { void* First; Enum_Node_UY* Node; };
static_assert(offsetof(Find_Result_UY,Node)==8);
struct Binding_Record_UY { void* Texture; std::uint32_t Count; std::uint32_t Unknown0C; void* Binding; };
static_assert(sizeof(Binding_Record_UY)==0x18);
static_assert(offsetof(Binding_Record_UY,Texture)==0);
static_assert(offsetof(Binding_Record_UY,Count)==8);
static_assert(offsetof(Binding_Record_UY,Binding)==0x10);
struct Target_UY { std::uint8_t Unknown00[0x100]; void* Effects; };
static_assert(offsetof(Target_UY,Effects)==0x100);
struct Effect_Member_UY { std::uint64_t Unknown00; std::uint8_t Contents[1]; };
static_assert(offsetof(Effect_Member_UY,Contents)==8);
}
namespace leaf {
// Native implementation in game/net/nat_utility.cpp.
bool Resolve_Enum_Name_UY(void* self,const void* text,std::uint32_t* value) {
    auto* owner=static_cast<Enum_Owner_UY*>(self);
    auto* name=static_cast<const game_stl::String*>(text);
    void* trimmed=Trim_Text_TLS_UT(name->c_str());
    void* upper=Uppercase_Thread_String_UB(trimmed);
    const auto hash=Name_Hash_Schrage(reinterpret_cast<std::uint64_t>(&owner->Map),static_cast<const std::string*>(upper));
    Find_Result_UY result;
    auto* found=static_cast<Find_Result_UY*>(Find_String_Hash_Position_KO(&owner->Map,&result,upper,static_cast<std::uint64_t>(hash)));
    auto* node=found->Node;
    if (!node) node=owner->Map.Head;
    if (node==owner->Map.Head) return false;
    *value=node->Value;
    return true;
}
REIMPL_REPLACE(0x1401dc270,leaf::Resolve_Enum_Name_UY);
std::int32_t Append_Binding_UY(void* self,void* binding) {
    auto* vector=static_cast<game_stl::Vector<Binding_Record_UY>*>(self);
    Binding_Record_UY record; record.Texture=nullptr; record.Binding=nullptr;
    if(binding) {
        record.Binding=binding;
        // Signature from call site 14014e690: RCX receiver; RDX remains the binding parameter.
        (*static_cast<void(***)(void*,void*)>(binding))[0](binding,binding);
    }
    record.Count=1;
    auto* end=vector->Last;
    if(end!=vector->End) {
        end->Texture=nullptr; end->Count=1; end->Binding=binding;
        // Signature from call site 14014e6c1: RCX receiver; other registers volatile after retain.
        if(binding) (*static_cast<void(***)(void*)>(binding))[0](binding);
        vector->Last=reinterpret_cast<Binding_Record_UY*>(reinterpret_cast<std::uintptr_t>(vector->Last)+0x18);
    } else Insert_Binding_SX(vector,end,&record);
    const auto index=static_cast<std::uint32_t>(vector->Last-vector->First)-1;
    Add_Terrain_Shadow_UU(index);
    // Signature from call site 14014e710: slot 1, only RCX is defined after the preceding call.
    if(binding) (*static_cast<void(***)(void*)>(binding))[1](binding);
    return static_cast<std::int32_t>(index);
}
REIMPL_REPLACE(0x14014e660,leaf::Append_Binding_UY);
std::uint8_t Apply_Target_Initial_Effects_UY(void* self,void* source,void* target) {
    // Signature from call site 1406f3fdb, slot 5: RCX/RDX/R8 retain all three input parameters; AL is tested.
    using Enabled=bool(*)(void*,void*,void*);
    if(!(*static_cast<Enabled**>(self))[5](self,source,target)) return 0;
    auto* effects=static_cast<Effect_Member_UY*>(static_cast<Target_UY*>(target)->Effects);
    if(!effects) return 0;
    const auto result=Apply_Initial_Effects_US(effects->Contents,source);
    Apply_Named_Object_Effect(self,source,target,0,0);
    Apply_Effect_To_Two_Objects_CG(self,source,nullptr);
    return result;
}
REIMPL_REPLACE(0x1406f3fc0,leaf::Apply_Target_Initial_Effects_UY);
}

#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_cs/leaf_api_cs.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/statics/singletons.hpp"
#include "game/core/debug.hpp"
#include <cstring>
#include <immintrin.h>
namespace {
struct Light_Parsed_UY { float Color[4],Range[4],Other[4],Shadow; };
static_assert(sizeof(Light_Parsed_UY)==0x34);
static_assert(offsetof(Light_Parsed_UY,Color)==0);
static_assert(offsetof(Light_Parsed_UY,Range)==0x10);
static_assert(offsetof(Light_Parsed_UY,Other)==0x20);
static_assert(offsetof(Light_Parsed_UY,Shadow)==0x30);
struct Light_UY { std::uint8_t Unknown00[0xf0]; float Color[4],Range[2]; std::uint8_t Unknown108[0x10]; float Other[2]; std::uint8_t Unknown120[8]; float Shadow; };
static_assert(offsetof(Light_UY,Color)==0xf0);
static_assert(offsetof(Light_UY,Range)==0x100);
static_assert(offsetof(Light_UY,Other)==0x118);
static_assert(offsetof(Light_UY,Shadow)==0x128);
struct Link_Object_UY { std::uint8_t Unknown00[0x2b0]; void* Link; };
static_assert(offsetof(Link_Object_UY,Link)==0x2b0);
struct Ability_Record_UY { std::uint8_t Unknown00[0x4c]; std::uint32_t Id; std::uint8_t Unknown50[0x20]; };
static_assert(offsetof(Ability_Record_UY,Id)==0x4c); static_assert(sizeof(Ability_Record_UY)==0x70);
struct Ability_List_UY { std::uint8_t Unknown00[0x138]; Ability_Record_UY* First; Ability_Record_UY* Last; };
static_assert(offsetof(Ability_List_UY,First)==0x138); static_assert(offsetof(Ability_List_UY,Last)==0x140);
struct Ability_Object_UY { void* VTable; std::uint8_t Unknown08[0x70]; float Position[3]; std::uint8_t Unknown84[0x24]; Ability_List_UY* Abilities; };
static_assert(offsetof(Ability_Object_UY,VTable)==0); static_assert(offsetof(Ability_Object_UY,Position)==0x78); static_assert(offsetof(Ability_Object_UY,Abilities)==0xa8);
struct Ability_Wait_UY { std::uint8_t Unknown00[0x38]; std::uint32_t Id; std::uint8_t Unknown3C[4]; Ability_Object_UY** First; Ability_Object_UY** Last; std::uint8_t Unknown50[0x28]; std::uint32_t State; };
static_assert(offsetof(Ability_Wait_UY,Id)==0x38); static_assert(offsetof(Ability_Wait_UY,First)==0x40); static_assert(offsetof(Ability_Wait_UY,Last)==0x48); static_assert(offsetof(Ability_Wait_UY,State)==0x78);
struct Signal_Target_UY { std::uint8_t Unknown00[0x38]; std::uint8_t Signal[1]; };
static_assert(offsetof(Signal_Target_UY,Signal)==0x38);
struct Movement_Target_UY { std::uint8_t Unknown00[0x3a0]; std::uint8_t Flags; };
static_assert(offsetof(Movement_Target_UY,Flags)==0x3a0);
struct Movement_Owner_UY { std::uint8_t Unknown00[0x10]; void** FirstListeners; void** LastListeners; std::uint8_t Unknown20[8]; void** FirstTargets; void** LastTargets; std::uint8_t Unknown38[0x30]; void* Current; };
static_assert(offsetof(Movement_Owner_UY,FirstListeners)==0x10); static_assert(offsetof(Movement_Owner_UY,LastListeners)==0x18); static_assert(offsetof(Movement_Owner_UY,FirstTargets)==0x28); static_assert(offsetof(Movement_Owner_UY,LastTargets)==0x30); static_assert(offsetof(Movement_Owner_UY,Current)==0x68);
}
namespace leaf {
void Parse_Light_Definition_UY(void* self,void* cursor){engine::graphics::Parse_Light_Type(self,cursor);}
REIMPL_REPLACE(0x140489340,leaf::Parse_Light_Definition_UY);
void Update_Bribe_Display_UY(void*,void* source,void* target) {
    auto* display=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x339));
    if(!display) return;
    using Hide=void(*)(void*,std::uint8_t);
    // Signature from call sites 1403e401d/1403e4087: RCX display, EDX/DL visibility; slot 15.
    auto hide=[display](std::uint8_t v){(*static_cast<Hide**>(display))[15](display,v);};
    if(!source) {hide(1); return;}
    if(gameobject::Has_Link_Object_With_Byte_348(reinterpret_cast<GameObjectClass*>(target))) {
        if(auto* link=static_cast<Link_Object_UY*>(target)->Link) target=link;
    }
    const auto cost=_mm_cvttss_si32(_mm_set_ss(Object_Team_Cost_CS(source,target)));
    if(cost<=0) {hide(1);return;}
    game_stl::WString text;
    Copy_Construct_WString(&text,Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_BRIBE_DISPLAY_TEXT"));
    // Signature from call sites 1403e3fb9/1403e400f: RCX display, RDX text, R8 flag, R9 zero; slot 41.
    using SetText=void(*)(void*,void*,std::uint32_t,std::uint32_t);
    (*static_cast<SetText**>(display))[41](display,&text,1,0);
    wchar_t number[32]; Format_Wide_Counted_IY(number,32,L"%d",cost);
    Assign_Wide_Text_TC(&text,number,std::char_traits<wchar_t>::length(number));
    (*static_cast<SetText**>(display))[41](display,&text,0,0); hide(0);
    auto* table=*static_cast<void***>(display);
    const char* name=statics::String_Field_Or_Null<0x70>(static_cast<const std::uint8_t*>(display));
    // Signature from call site 1403e4034: RCX display, RDX name, R8 zero; saved slot 20.
    reinterpret_cast<void(*)(void*,const char*,std::uint32_t)>(table[20])(display,name,0);
    if(text.Capacity>=8) game_stl::Deallocate_Bytes(text.Pointer,text.Capacity*2+2);
}
REIMPL_REPLACE(0x1403e3f20,leaf::Update_Bribe_Display_UY);
void Update_Ability_Wait_UY(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
    auto* s=static_cast<Ability_Wait_UY*>(self);
    if(s->State>1) return;
    if(((reinterpret_cast<std::uintptr_t>(s->Last)-reinterpret_cast<std::uintptr_t>(s->First))&~std::uintptr_t{7})==0 || !*s->First) {s->State=3;return;}
    auto* object=*s->First;
    if(s->State==1) {
        auto* list=object->Abilities;
        if(!list) {s->State=2;return;}
        const auto count=static_cast<std::uint64_t>(list->Last-list->First);
        for(std::uint32_t i=0;i<static_cast<std::uint32_t>(count);++i) {
            auto* item=static_cast<std::uint64_t>(i)<count?list->First+i:nullptr;
            if(item && item->Id==s->Id) return;
        }
        s->State=3; return;
    }
    // Signature from call site 140687f87: RCX object, EDX=1, untouched R8/R9 input parameters, slot 2.
    using Get=void*(*)(void*,std::uint32_t,std::uintptr_t,std::uintptr_t);
    auto* controller=(*reinterpret_cast<Get**>(object))[2](object,1,pass_r8,pass_r9);
    if(controller) {
        if(Grid_Cell_Is_Allowed_UQ(&engine::modes::Collision_Grid(),object,object->Position,0)) return;
        // Signature from call site 140687fb5: RCX controller, EDX ability id, slot 40; no return use.
        (*static_cast<void(***)(void*,std::uint32_t)>(controller))[40](controller,s->Id);
    }
    s->State=2;
    (void)pass_rdx;
}
REIMPL_REPLACE(0x140687ea0,leaf::Update_Ability_Wait_UY);
void Remove_Movement_Target_UY(void* self,void* target) {
    if(!target) return;
    if(!(static_cast<Movement_Target_UY*>(target)->Flags&2) && GameObject_Has_Active_Locomotion_PF(target)==1) return;
    auto* owner=static_cast<Movement_Owner_UY*>(self);
    for(auto* p=owner->FirstTargets;p!=owner->LastTargets;++p) if(*p==target) {
        std::memmove(p,p+1,static_cast<std::size_t>(owner->LastTargets-(p+1))*8);
        --owner->LastTargets;
        if(target!=owner->Current) {
            auto* q=owner->FirstTargets;
            while(q!=owner->LastTargets && *q!=target) ++q;
            if(q==owner->LastTargets) Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),static_cast<Signal_Target_UY*>(target)->Signal,self,0x10);
        }
        break;
    }
    if(owner->LastListeners-owner->FirstListeners!=0) {
        std::uint32_t i=0;
        do {Remove_Path_Object_UQ(owner->FirstListeners[i],target); ++i;}
        while(static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(owner->LastListeners-owner->FirstListeners));
    }
}
REIMPL_REPLACE(0x1404f7d30,leaf::Remove_Movement_Target_UY);
}

#include "game/chunk/chunk_reader.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ti/leaf_api_ti.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
namespace {
struct Triple_UY { std::uint32_t Values[3]; };
static_assert(sizeof(Triple_UY)==12);
struct Spline_UY { std::int32_t Id; std::uint8_t Unknown04[4]; game_stl::Vector<Triple_UY> Points; game_stl::Vector<void*> Pairs; game_stl::Vector<void*> Links; std::uint32_t Count; std::uint8_t Flag,Other; std::uint8_t Unknown56[2]; };
static_assert(sizeof(Spline_UY)==0x58);
static_assert(offsetof(Spline_UY,Id)==0); static_assert(offsetof(Spline_UY,Points)==8); static_assert(offsetof(Spline_UY,Pairs)==0x20); static_assert(offsetof(Spline_UY,Links)==0x38); static_assert(offsetof(Spline_UY,Count)==0x50); static_assert(offsetof(Spline_UY,Flag)==0x54); static_assert(offsetof(Spline_UY,Other)==0x55);
struct Spline_Owner_UY { std::uint8_t Unknown00[0x10]; std::uint8_t Map[0x40]; };
static_assert(offsetof(Spline_Owner_UY,Map)==0x10);
struct Spline_Entry_UY { std::uint32_t Id; std::uint8_t Unknown04[4]; Spline_UY* Value; };
static_assert(offsetof(Spline_Entry_UY,Id)==0); static_assert(offsetof(Spline_Entry_UY,Value)==8);
struct Grid_Record24_UY { std::uint64_t First,Second; std::uint32_t Third; std::uint8_t Unknown14[4]; };
static_assert(sizeof(Grid_Record24_UY)==0x18);
static_assert(offsetof(Grid_Record24_UY,First)==0); static_assert(offsetof(Grid_Record24_UY,Second)==8); static_assert(offsetof(Grid_Record24_UY,Third)==0x10);
struct Grid_Record40_UY { std::uint64_t First; std::uint32_t Second; std::uint8_t Unknown0C[4]; std::uint64_t Third; std::int32_t Id; std::uint32_t Fourth,Fifth,Mask; };
static_assert(sizeof(Grid_Record40_UY)==0x28);
static_assert(offsetof(Grid_Record40_UY,First)==0); static_assert(offsetof(Grid_Record40_UY,Second)==8); static_assert(offsetof(Grid_Record40_UY,Third)==0x10); static_assert(offsetof(Grid_Record40_UY,Id)==0x18); static_assert(offsetof(Grid_Record40_UY,Fourth)==0x1c); static_assert(offsetof(Grid_Record40_UY,Fifth)==0x20); static_assert(offsetof(Grid_Record40_UY,Mask)==0x24);
struct Grid_UY { std::uint64_t Unknown00; game_stl::Vector<void*> Objects; game_stl::Vector<Grid_Record24_UY> Cells; std::uint32_t Count38; std::uint8_t Unknown3C[4]; game_stl::Vector<std::uint64_t> Indices; std::uint32_t Count58; std::uint8_t Unknown5C[4]; game_stl::Vector<Grid_Record40_UY> Masks; std::uint8_t Unknown78[0xc8]; std::uint8_t Ready; };
static_assert(offsetof(Grid_UY,Objects)==8); static_assert(offsetof(Grid_UY,Cells)==0x20); static_assert(offsetof(Grid_UY,Count38)==0x38); static_assert(offsetof(Grid_UY,Indices)==0x40); static_assert(offsetof(Grid_UY,Count58)==0x58); static_assert(offsetof(Grid_UY,Masks)==0x60); static_assert(offsetof(Grid_UY,Ready)==0x140);
}
namespace leaf {
std::uint32_t Load_Spline_Map_UY(void* self,void* input) {
    auto* reader=static_cast<ChunkReaderClass*>(input);
    std::uint8_t success=1;
    if(reader->Open_Chunk()) do {
        if(reader->Cur_Chunk_Id()!=3) success=0;
        else {
            std::uint32_t id=0x3fffff;
            auto* spline=static_cast<Spline_UY*>(game_stl::Game_New(0x58));
            if(spline) {
                spline->Id=-1; spline->Points={}; spline->Pairs={}; spline->Links={}; spline->Count=0; spline->Flag=0; spline->Other=0;
            }
            success&=static_cast<std::uint8_t>(Load_Spline_Points_TI(self,input,&id,spline));
            if(success && id!=0x3fffff) {
                Spline_Entry_UY entry; entry.Id=id;entry.Value=spline;
                std::uint64_t result[2]; Insert_Integer_Pointer_QJ(static_cast<Spline_Owner_UY*>(self)->Map,result,&entry);
            } else if(spline) {
                spline->Id=-1; Resize_Uninitialized_Triples_SV(&spline->Points,0); Clear_Waypoint_Pairs_UR(spline); spline->Flag=0;spline->Count=0;
                if(spline->Links.First) game_stl::Free_Storage(&spline->Links);
                if(spline->Pairs.First) game_stl::Free_Storage(&spline->Pairs);
                if(spline->Points.First) game_stl::Free_Storage(&spline->Points);
                game_stl::Game_Delete(spline,0x58);
            }
        }
        reader->Close_Chunk();
    } while(reader->Open_Chunk());
    return success;
}
REIMPL_REPLACE(0x140538de0,leaf::Load_Spline_Map_UY);
bool Reset_Grid_Storage_UY(void* self) {
    auto* s=static_cast<Grid_UY*>(self);
    Release_Pointer_Vector_Elements_LB_Entry(self);s->Ready=0; Resize_Grid_Arrays_UP(self);
    const auto count=static_cast<std::uint32_t>(s->Objects.Last-s->Objects.First)*3u;
    s->Count38=0;s->Count58=0;
    if(count<s->Cells.size()) s->Cells.Last=s->Cells.First+count;
    else if(count>s->Cells.size()) {
        if(count>s->Cells.capacity()) Grow_Zero_Record24_Vector_TD(&s->Cells,count);
        else { auto n=count-s->Cells.size();auto* p=s->Cells.Last;while(n--) {p->First=0;p->Second=0;p->Third=0;++p;}s->Cells.Last=p; }
    }
    const auto indices=static_cast<std::uint32_t>(count+1);
    if(indices<s->Indices.size()) s->Indices.Last=s->Indices.First+indices;
    else if(indices>s->Indices.size()) {
        if(indices>s->Indices.capacity()) Grow_Zero_Qwords_SW(&s->Indices,indices);
        else { const auto n=indices-s->Indices.size();std::memset(s->Indices.Last,0,n*8);s->Indices.Last+=n; }
    }
    if(count<s->Masks.size()) s->Masks.Last=s->Masks.First+count;
    else if(count>s->Masks.size()) {
        if(count>s->Masks.capacity()) Grow_Mask_Records40_SL(&s->Masks,count);
        else {auto n=count-s->Masks.size(); auto* p=s->Masks.Last; while(n--) {p->First=0;p->Second=0;p->Third=0;p->Id=-1;p->Fourth=0;p->Fifth=0;p->Mask=0x3fffff;++p;}s->Masks.Last=p;}
    }
    s->Ready=1;return true;
}
REIMPL_REPLACE(0x14067ca20,leaf::Reset_Grid_Storage_UY);
}

#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
namespace {
const wchar_t* Localized_UY(std::uintptr_t key) { return static_cast<game_stl::WString*>(leaf::Find_Localized_Text_UP(localization::Master_As<void>(),reimpl::at<const char>(key)))->c_str(); }
struct Status_Player_UY {
    game_stl::WString Name; std::uint8_t Unknown20[0x50]; std::uint64_t Address; std::uint32_t Port; std::uint8_t Unknown7C[0x24];
    std::int32_t Slot; std::uint8_t UnknownA4[0x1f]; std::uint8_t Local; std::uint8_t UnknownC4[0x50];
    std::int32_t Ping,CPU,FPS; std::uint8_t Unknown120[0xb8];
};
static_assert(sizeof(Status_Player_UY)==0x1d8);
static_assert(offsetof(Status_Player_UY,Name)==0); static_assert(offsetof(Status_Player_UY,Address)==0x70); static_assert(offsetof(Status_Player_UY,Port)==0x78); static_assert(offsetof(Status_Player_UY,Slot)==0xa0); static_assert(offsetof(Status_Player_UY,Local)==0xc3); static_assert(offsetof(Status_Player_UY,Ping)==0x114); static_assert(offsetof(Status_Player_UY,CPU)==0x118); static_assert(offsetof(Status_Player_UY,FPS)==0x11c);
struct Status_Players_UY { std::uint64_t Unknown00; Status_Player_UY* Players; std::int32_t Count; };
static_assert(offsetof(Status_Players_UY,Players)==8); static_assert(offsetof(Status_Players_UY,Count)==0x10);
struct Status_Control_UY { std::uint64_t Unknown00; game_stl::String Id; std::uint8_t Unknown28[0x38]; game_stl::WString* Text; std::uint32_t* Dirty; };
static_assert(offsetof(Status_Control_UY,Id)==8); static_assert(offsetof(Status_Control_UY,Text)==0x60); static_assert(offsetof(Status_Control_UY,Dirty)==0x68);
struct Plan_Type_UY { std::uint8_t Unknown00[0x40]; game_stl::String Name; };
static_assert(offsetof(Plan_Type_UY,Name)==0x40);
struct Plan_Node_UY { Plan_Node_UY* Next; Plan_Node_UY* Prev; Plan_Type_UY* Plan; std::int32_t First,Second; };
static_assert(offsetof(Plan_Node_UY,Next)==0); static_assert(offsetof(Plan_Node_UY,Plan)==0x10); static_assert(offsetof(Plan_Node_UY,First)==0x18); static_assert(offsetof(Plan_Node_UY,Second)==0x1c);
struct Plan_History_UY { std::uint8_t Unknown00[0x90]; Plan_Node_UY* Head; std::uint64_t Count; };
static_assert(offsetof(Plan_History_UY,Head)==0x90); static_assert(offsetof(Plan_History_UY,Count)==0x98);
struct Plan_Printer_UY { std::uint64_t Unknown00; Plan_History_UY* History; };
static_assert(offsetof(Plan_Printer_UY,History)==8);
// Inline singleton creation in 140586b00: only accesses it when null, and registers its owner address.
void* Ensure_Diagnostics_UY() {return engine::ai::Get_Diagnostics_Manager();}
}
namespace leaf {
void Update_Player_Status_Text_UY(void* self,void* players) {
    auto* s=static_cast<Status_Control_UY*>(self);auto* list=static_cast<Status_Players_UY*>(players);
    const auto cap=s->Id.Capacity;
    for(std::int32_t slot=0;slot<9;++slot) {
        const auto* id=*reimpl::at<const char*>(0x140a12080+static_cast<std::uintptr_t>(slot)*8);
        const auto length=std::strlen(id); const auto* actual=cap<16?s->Id.Buffer:s->Id.Pointer;
        if(s->Id.Size!=length || std::memcmp(actual,id,s->Id.Size)!=0 || !s->Text || !s->Dirty) continue;
        Status_Player_UY* player=nullptr;
        for(std::int32_t i=0;i<list->Count;++i) if(list->Players[i].Slot==slot) {player=&list->Players[i];break;}
        if(!player) continue;
        const bool nat=!Equal_Qword_Values_RV(&player->Address,&player->Port) && player->Port!=0;
        std::int32_t ping=player->Ping<0?0:player->Ping;
        float cpu=static_cast<float>(player->CPU)*0.1f; // 1408007b4, checked IEEE-754 0x3dcccccd.
        std::int32_t fps=player->FPS;
        if(player->Local) {const auto rounded=static_cast<std::int32_t>(foundation::Processor().Maximum_MHz+50u); cpu=static_cast<float>(rounded/100)*0.1f;ping=0;fps=*engine::simulation::Synchronizer_Field<std::int32_t,0x44>();}
        const wchar_t* hint=nat?Localized_UY(0x1408040c8):reimpl::at<const wchar_t>(0x1407ff7e8);
        const wchar_t* fpsText=Localized_UY(0x1407ffa08); const wchar_t* cpuText=Localized_UY(0x1408040b8); const wchar_t* pingText=Localized_UY(0x1407ff9e8);
        wchar_t buffer[512]; Format_Wide_Counted_IY(buffer,512,L"%s\012%s: %dms %s\012%s: %0.1fGHz\012%s: %d",player->Name.c_str(),pingText,ping,hint,cpuText,static_cast<double>(cpu),fpsText,fps);
        Assign_Wide_Text_TC(s->Text,buffer,std::char_traits<wchar_t>::length(buffer));*s->Dirty=0;return;
    }
}
REIMPL_REPLACE(0x140101ec0,leaf::Update_Player_Status_Text_UY);
void Print_Plan_History_UY(void* self) {
    auto* printer=static_cast<Plan_Printer_UY*>(self);
    if(!printer->History->Count) {
        game_stl::String text; game_stl::Construct_Empty(&text);std::memcpy(text.Buffer,reimpl::at<void>(0x1408a24d8),5);text.Buffer[5]=0;text.Size=5;
        Append_Console_Line_UT(statics::AI_Diagnostics_Manager(),&text);if(text.Capacity>=16)game_stl::Deallocate_Bytes(text.Pointer,text.Capacity+1);return;
    }
    auto* node=printer->History->Head->Next;
    while(node!=printer->History->Head) {
        char buffer[128]; Format_Narrow_Unbounded_Flagged_IY(buffer,"Plan: %50s %d / %d",node->Plan->Name.c_str(),node->First,node->Second);
        game_stl::String text;game_stl::Construct_Empty(&text);
        Assign_String_TA(&text,buffer,std::strlen(buffer));
        Append_Console_Line_UT(Ensure_Diagnostics_UY(),&text);
        if(text.Capacity>=16) game_stl::Deallocate_Bytes(text.Pointer,text.Capacity+1);
        node=node->Next;
    }
}
REIMPL_REPLACE(0x140586b00,leaf::Print_Plan_History_UY);
}

#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_nz/leaf_api_nz.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
namespace {
// ButtonComponentClass, RTTI 140863b60. Ten repeated 0x50-byte texture state records.
struct Button_Texture_UY {
    void* Owner; std::uint64_t Data[4]; std::uint32_t Frame,Percent; float Scale; std::uint32_t Zero34,Zero38;
    std::uint8_t Unknown3C[4]; std::uint64_t Extra; std::uint8_t Enabled; std::uint8_t Unknown49[7];
};
static_assert(sizeof(Button_Texture_UY)==0x50);
static_assert(offsetof(Button_Texture_UY,Owner)==0);static_assert(offsetof(Button_Texture_UY,Data)==8);static_assert(offsetof(Button_Texture_UY,Frame)==0x28);static_assert(offsetof(Button_Texture_UY,Percent)==0x2c);static_assert(offsetof(Button_Texture_UY,Scale)==0x30);static_assert(offsetof(Button_Texture_UY,Zero34)==0x34);static_assert(offsetof(Button_Texture_UY,Zero38)==0x38);static_assert(offsetof(Button_Texture_UY,Extra)==0x40);static_assert(offsetof(Button_Texture_UY,Enabled)==0x48);
struct Button_Owner_UY { std::uint8_t Unknown00[0x320]; std::uint32_t Value; float Factor; std::uint8_t Unknown328[0xbc]; std::uint8_t Flags; };
static_assert(offsetof(Button_Owner_UY,Value)==0x320);static_assert(offsetof(Button_Owner_UY,Factor)==0x324);static_assert(offsetof(Button_Owner_UY,Flags)==0x3e4);
struct Button_UY {
    void* VTable; std::uint8_t Unknown08[0x78]; Button_Owner_UY* Owner;
    std::uint8_t Unknown88[0x160]; void* BaseTextureOwner; std::uint8_t Unknown1F0[0x24]; std::uint32_t BasePercent;
    std::uint8_t Unknown218[0x18];std::uint8_t BaseEnabled;std::uint8_t Unknown231[0x47];
    std::uint64_t Value278;std::uint32_t Value280;std::uint8_t Flags284,Flags285;std::uint8_t Unknown286[2];float Color[4];
    std::uint64_t Values298[7]; Button_Texture_UY Textures[10];std::uint64_t Value5F0;std::uint32_t Value5F8;float Factor5FC;
};
static_assert(offsetof(Button_UY,VTable)==0);static_assert(offsetof(Button_UY,Owner)==0x80);static_assert(offsetof(Button_UY,BaseTextureOwner)==0x1e8);static_assert(offsetof(Button_UY,BasePercent)==0x214);static_assert(offsetof(Button_UY,BaseEnabled)==0x230);static_assert(offsetof(Button_UY,Value278)==0x278);static_assert(offsetof(Button_UY,Value280)==0x280);static_assert(offsetof(Button_UY,Flags284)==0x284);static_assert(offsetof(Button_UY,Flags285)==0x285);static_assert(offsetof(Button_UY,Color)==0x288);static_assert(offsetof(Button_UY,Values298)==0x298);static_assert(offsetof(Button_UY,Textures)==0x2d0);static_assert(offsetof(Button_UY,Value5F0)==0x5f0);static_assert(offsetof(Button_UY,Value5F8)==0x5f8);static_assert(offsetof(Button_UY,Factor5FC)==0x5fc);
struct Integer_Node_UY { Integer_Node_UY* Next; Integer_Node_UY* Prev; std::uint64_t Key; };
static_assert(offsetof(Integer_Node_UY,Prev)==8);static_assert(offsetof(Integer_Node_UY,Key)==0x10);
struct Integer_Bucket_UY { Integer_Node_UY* First;Integer_Node_UY* Last; };
static_assert(sizeof(Integer_Bucket_UY)==16);
struct Enum_Insert_Owner_UY { std::uint64_t Unknown00,Hasher;Integer_Node_UY* Head; std::uint64_t Size;Integer_Bucket_UY* Buckets;std::uint8_t Unknown28[0x10];std::uint64_t Mask;std::uint64_t Unknown40;Enum_Map_UY Names;std::uint64_t Maximum; };
static_assert(offsetof(Enum_Insert_Owner_UY,Hasher)==8);static_assert(offsetof(Enum_Insert_Owner_UY,Head)==0x10);static_assert(offsetof(Enum_Insert_Owner_UY,Buckets)==0x20);static_assert(offsetof(Enum_Insert_Owner_UY,Mask)==0x38);static_assert(offsetof(Enum_Insert_Owner_UY,Names)==0x48);static_assert(offsetof(Enum_Insert_Owner_UY,Maximum)==0x88);
struct Name_Identity_UY { game_stl::String Name;std::uint64_t Value; };
static_assert(offsetof(Name_Identity_UY,Value)==0x20);
struct Identity_Name_UY { std::uint64_t Value;game_stl::String Name; };
static_assert(offsetof(Identity_Name_UY,Name)==8);
}
namespace leaf {
void* Construct_Button_Component_UY(void* self,void* owner) {
    Construct_Icon_Component_UP(self,owner);auto* s=static_cast<Button_UY*>(self);
    s->Flags284&=0x20;s->Flags285&=0xf0;engine::ui::Install_Component_Table(self,engine::ui::Component_Kind::Button);s->Value278=0;s->Value280=0;Float4_Set_One(s->Color);
    for(auto& v:s->Values298)v=0;
    for(auto& t:s->Textures) {for(auto& d:t.Data)d=0;t.Frame=0;t.Percent=100;t.Scale=1;t.Zero34=0;t.Zero38=0;t.Extra=0;t.Enabled=1;}
    s->Factor5FC=0;s->Value5F8=0;s->Value5F0=1;
    // Original initializes owners only after all ten records, including the inherited texture.
    for(std::size_t i=0;i<6;++i)s->Textures[i].Owner=self;
    s->BaseTextureOwner=self;
    for(std::size_t i=6;i<10;++i)s->Textures[i].Owner=self;
    for(std::size_t i=0;i<6;++i)s->Textures[i].Percent=100;
    s->BasePercent=100;for(std::size_t i=6;i<10;++i)s->Textures[i].Percent=100;
    for(std::size_t i=0;i<6;++i)s->Textures[i].Enabled=s->Owner?s->Owner->Flags&1:1;
    s->BaseEnabled=s->Owner?s->Owner->Flags&1:1;
    for(std::size_t i=6;i<10;++i)s->Textures[i].Enabled=s->Owner?s->Owner->Flags&1:1;
    if(owner) {s->Value5F8=s->Owner->Value;s->Factor5FC=s->Owner->Factor;}
    return self;
}
REIMPL_REPLACE(0x1403484d0,leaf::Construct_Button_Component_UY);
bool Insert_Enum_Entry_UY(void* self,std::uint64_t value,const void* name){return foundation::Register_UInt64_Enum(self,value,static_cast<const game_stl::String*>(name));}
REIMPL_REPLACE(0x14046ab20,leaf::Insert_Enum_Entry_UY);
}

#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_bi/leaf_api_bi.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
#include "game/leaf/leaf_sc/leaf_api_sc.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
namespace {
void Append_Text_UY(game_stl::String* text,const char* data,std::uint64_t length) {
    if(length>text->Capacity-text->Size)leaf::Grow_String_Append_SW(text,length,0,data,length);
    else {char* end=const_cast<char*>(text->c_str())+text->Size;text->Size+=length;std::memmove(end,data,length);end[length]=0;}
}
struct Sound_Driver_UY { std::uint8_t Unknown00[0xff8];void* Driver; };
static_assert(offsetof(Sound_Driver_UY,Driver)==0xff8);
struct Sample_UY { void* Handle;std::uint8_t Unknown08[0x48]; };
static_assert(sizeof(Sample_UY)==0x50);static_assert(offsetof(Sample_UY,Handle)==0);
struct Sample_Pool_UY {Sound_Driver_UY* Sound;std::uint8_t Active;std::uint8_t Unknown09[3];std::uint32_t Next,Start;std::int32_t Count,LocalArchive,Archive;Sample_UY Samples[32];};
static_assert(offsetof(Sample_Pool_UY,Sound)==0);static_assert(offsetof(Sample_Pool_UY,Active)==8);static_assert(offsetof(Sample_Pool_UY,Next)==0xc);static_assert(offsetof(Sample_Pool_UY,Start)==0x10);static_assert(offsetof(Sample_Pool_UY,Count)==0x14);static_assert(offsetof(Sample_Pool_UY,LocalArchive)==0x18);static_assert(offsetof(Sample_Pool_UY,Archive)==0x1c);static_assert(offsetof(Sample_Pool_UY,Samples)==0x20);
struct English_Source_UY {std::uint32_t Unknown00;std::int32_t Count;};
static_assert(offsetof(English_Source_UY,Count)==4);
struct Local_Source_UY {std::uint8_t Unknown00[0x48];game_stl::Vector<void*> Records;};
static_assert(offsetof(Local_Source_UY,Records)==0x48);
struct Local_Record_UY {std::uint8_t Unknown00[0x28];game_stl::String* Key;};
static_assert(offsetof(Local_Record_UY,Key)==0x28);
void Construct_Inline_Text_UY(game_stl::String& text,std::uintptr_t va,std::uint64_t n) {text.Size=n;text.Capacity=15;std::memcpy(text.Buffer,reimpl::at<void>(va),static_cast<std::size_t>(n));text.Buffer[n]=0;}
void Construct_English_Key_UY(game_stl::String& text) {text.Pointer=static_cast<char*>(game_stl::Game_New(32));std::memcpy(text.Pointer,reimpl::at<void>(0x140816e08),16);text.Pointer[16]=0;text.Size=16;text.Capacity=31;}
void Destroy_Wide_Vector_UY(game_stl::Vector<game_stl::WString>& strings) {if(strings.First) {for(auto* s=strings.First;s!=strings.Last;++s)game_stl::Tidy(s);game_stl::Free_Storage(&strings);}}
}
namespace leaf {

void Refresh_English_List_UY() {
    game_stl::Vector<game_stl::WString> lines{};game_stl::WString text{};text.Capacity=7;
    game_stl::String key;Construct_English_Key_UY(key);
    statics::Dialog_Control_Action_Flag<0x1401cdd60>(engine::ui::Primary_GUI_Field<std::uint8_t,0>(),*reimpl::at<std::int32_t>(0x140a12238),reinterpret_cast<const std::string*>(&key),false);if(key.Capacity>=16)game_stl::Deallocate_Bytes(key.Pointer,key.Capacity+1);
    const auto index=*reimpl::at<std::int32_t>(0x140a1223c);
    auto* source=*reimpl::at<English_Source_UY*>(0x140a625f8);
    if(index<0 || index>source->Count) Assign_Wide_Text_TC(&text,L"Nothing Selected",16);
    else {auto* selected=static_cast<game_stl::WString*>(Get_Record32_SC(source,static_cast<std::uint32_t>(index)));if(&text!=selected)Assign_Wide_Text_TC(&text,selected->c_str(),selected->Size);}
    Construct_English_Key_UY(key);
    auto* gadget=engine::ui::Borrow_Named_Control(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a12238),&key);
    if(key.Capacity>=16)game_stl::Deallocate_Bytes(key.Pointer,key.Capacity+1);
    key.Size=0;key.Capacity=15;key.Buffer[0]=0;
    Clear_And_Wrap_Gadget_Text_US(engine::ui::Primary_GUI_Field<void,0>(),gadget,&text,&lines);
    engine::ui::Reserve_Listbox_If_Kind11(engine::ui::Primary_GUI_Field<void,0>(),gadget,static_cast<std::uint32_t>(lines.Last-lines.First));
    for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(lines.Last-lines.First);++i) {
        auto* line=lines.First+i;void* a=engine::graphics::Palette_Color(1);void* b=engine::graphics::Palette_Color(1);
        Dispatch_Dialog_Nine(engine::ui::Primary_GUI_Field<void,0>(),gadget,line,i,b,a,0,0,0,0);
    }
    engine::ui::Reset_Listbox_If_Kind11(engine::ui::Primary_GUI_Field<void,0>(),gadget);
    engine::ui::Refresh_Listbox_If_Kind11(engine::ui::Primary_GUI_Field<void,0>(),gadget,0,0);
    game_stl::Tidy(&text);Destroy_Wide_Vector_UY(lines);
}
REIMPL_REPLACE(0x140121fd0,leaf::Refresh_English_List_UY);
void Refresh_Local_List_UY() {
    game_stl::Vector<game_stl::WString> lines{};game_stl::WString text{};text.Capacity=7;
    game_stl::String key;Construct_Inline_Text_UY(key,0x140816e48,14);
    statics::Dialog_Control_Action_Flag<0x1401cdd60>(engine::ui::Primary_GUI_Field<std::uint8_t,0>(),*reimpl::at<std::int32_t>(0x140a11f28),reinterpret_cast<const std::string*>(&key),false);
    if(key.Capacity>=16)game_stl::Deallocate_Bytes(key.Pointer,key.Capacity+1);
    const auto index=*reimpl::at<std::int32_t>(0x140a11f2c);auto* source=audio::Speech_Field<Local_Source_UY,0x0>();
    if(index<0 || index>static_cast<std::int32_t>(source->Records.Last-source->Records.First)) Assign_Wide_Text_TC(&text,L"Nothing Selected",16);
    else {
        auto* record=static_cast<Local_Record_UY*>(Pointer_Vector_48_Element_LK_Entry(source,index));
        if(record && record->Key->c_str()) {
            auto* selected=static_cast<game_stl::WString*>(Find_Localized_Text_UP(*reimpl::at<void*>(0x140a62268),record->Key->c_str()));if(&text!=selected)Assign_Wide_Text_TC(&text,selected->c_str(),selected->Size);
            Construct_Inline_Text_UY(key,0x140816e48,14);
            Wrap_Gadget_Text_By_Name_BS(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11f28),reinterpret_cast<const std::string*>(&key),reinterpret_cast<const std::wstring*>(&text),reinterpret_cast<std::vector<std::wstring>*>(&lines));
            if(key.Capacity>=16)game_stl::Deallocate_Bytes(key.Pointer,key.Capacity+1);
            for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(lines.Last-lines.First);++i) {
                auto* line=lines.First+i;Construct_Inline_Text_UY(key,0x140816e48,14);void* a=engine::graphics::Palette_Color(1);void* b=engine::graphics::Palette_Color(1);
                Dispatch_Named_Dialog_Entry_Thunk(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11f28),reinterpret_cast<const std::string*>(&key),line,i,b,a,0,0,0,0);
                if(key.Capacity>=16)game_stl::Deallocate_Bytes(key.Pointer,key.Capacity+1);
            }
        }
    }
    Construct_Inline_Text_UY(key,0x140816e48,14);statics::Dialog_Control_Action<0x1401d1690>(engine::ui::Primary_GUI_Field<std::uint8_t,0>(),*reimpl::at<std::int32_t>(0x140a11f28),reinterpret_cast<const std::string*>(&key));if(key.Capacity>=16)game_stl::Deallocate_Bytes(key.Pointer,key.Capacity+1);
    Construct_Inline_Text_UY(key,0x140816e48,14);statics::Dialog_Control_Action<0x1401ce3e0>(engine::ui::Primary_GUI_Field<std::uint8_t,0>(),*reimpl::at<std::int32_t>(0x140a11f28),reinterpret_cast<const std::string*>(&key));if(key.Capacity>=16)game_stl::Deallocate_Bytes(key.Pointer,key.Capacity+1);
    game_stl::Tidy(&text);Destroy_Wide_Vector_UY(lines);
}
REIMPL_REPLACE(0x1400f8b10,leaf::Refresh_Local_List_UY);
}

#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
namespace {
struct Build_Node_UY {std::uint64_t Unknown00;Build_Node_UY* Next;std::uint64_t Unknown10;void* Member;};
static_assert(offsetof(Build_Node_UY,Next)==8);static_assert(offsetof(Build_Node_UY,Member)==0x18);
struct Build_List_UY {std::uint64_t Unknown00;Build_Node_UY Sentinel;};
static_assert(offsetof(Build_List_UY,Sentinel)==8);
struct Build_Registry_UY {std::uint8_t Unknown00[0x40];Build_List_UY* List;};static_assert(offsetof(Build_Registry_UY,List)==0x40);
struct Build_Parent_UY {std::uint8_t Unknown00[0x50];Build_Registry_UY* Registry;};static_assert(offsetof(Build_Parent_UY,Registry)==0x50);
struct Build_Context_UY {std::uint8_t Unknown00[0x28];Build_Parent_UY* Parent;};static_assert(offsetof(Build_Context_UY,Parent)==0x28);
struct Build_Task_UY {std::uint8_t Unknown00[0x30];void* RefVTable;std::uint8_t Unknown38[8];std::uint8_t Membership[0x60];void* Group;};
static_assert(offsetof(Build_Task_UY,RefVTable)==0x30);static_assert(offsetof(Build_Task_UY,Membership)==0x40);static_assert(offsetof(Build_Task_UY,Group)==0xa0);
struct Group_Target_UY {std::uint8_t Unknown00[0x60];void* Object;};static_assert(offsetof(Group_Target_UY,Object)==0x60);
struct Group_UY {std::uint8_t Unknown00[0x28];std::uint8_t Signal[0x50];void** First;void** Last;std::uint8_t Unknown88[0x68];void* Context;std::uint8_t UnknownF8[0x28];Group_Target_UY* Target;};
static_assert(offsetof(Group_UY,Signal)==0x28);static_assert(offsetof(Group_UY,First)==0x78);static_assert(offsetof(Group_UY,Last)==0x80);static_assert(offsetof(Group_UY,Context)==0xf0);static_assert(offsetof(Group_UY,Target)==0x120);
}
namespace leaf {
bool Remove_Group_Target_And_Tasks_UY(void* self,void* object) {
    auto* group=static_cast<Group_UY*>(self);
    Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),object?static_cast<Signal_Target_UY*>(object)->Signal:nullptr,self?group->Signal:nullptr,0x1b);
    if(!Remove_Group_Object_TA(self,object))return false;
    if(group->First==group->Last && group->Target && group->Target->Object) {
        auto* target=group->Target->Object;
        Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),target?static_cast<Signal_Target_UY*>(target)->Signal:nullptr,group->Signal,0x1b);
        target=group->Target->Object;
        Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),target?static_cast<Signal_Target_UY*>(target)->Signal:nullptr,group->Signal,0x10);
        if(group->Target) {
            // Signature from call site 1406d0473, slot 1: only RCX defined following signal helper.
            (*reinterpret_cast<void(***)(void*)>(group->Target))[1](group->Target);group->Target=nullptr;
        }
        auto* context=static_cast<Build_Context_UY*>(Get_Target_Child_Value_UB(group->Context));
        auto* list=context->Parent->Registry->List;auto* end=&list->Sentinel;auto* node=end->Next;
        while(node!=end) {
            auto* task=node->Member?reinterpret_cast<Build_Task_UY*>(static_cast<std::uint8_t*>(node->Member)-0x40):nullptr;
            if(task->Group==self) {
                Cancel_Build_Task_UQ(task);
                task=node->Member?reinterpret_cast<Build_Task_UY*>(static_cast<std::uint8_t*>(node->Member)-0x40):nullptr;
                if(task) {
                    node=node->Next;
                    if(Detach_Intrusive_Membership_BP(list,task->Membership)) {
                        // Signature from call site 1406d04fe: RCX task+0x30, slot 1; other registers volatile.
                        auto* ref=&task->RefVTable;(*reinterpret_cast<void(***)(void*)>(ref))[1](ref);
                    }
                }
            } else node=node->Next;
        }
    }
    return true;
}
REIMPL_REPLACE(0x1406d0370,leaf::Remove_Group_Target_And_Tasks_UY);
}

#include "game/net/bit_stream.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
namespace {
struct Debug_Record_UY {std::uint32_t FirstKind;std::uint32_t Pad04;game_stl::String FirstText;std::uint32_t SecondKind;std::uint32_t Pad2C;game_stl::String SecondText;};
static_assert(offsetof(Debug_Record_UY,FirstKind)==0);static_assert(offsetof(Debug_Record_UY,FirstText)==8);static_assert(offsetof(Debug_Record_UY,SecondKind)==0x28);static_assert(offsetof(Debug_Record_UY,SecondText)==0x30);static_assert(sizeof(Debug_Record_UY)==0x50);
struct Debug_Node_UY {void* Next;Debug_Node_UY* Previous;std::int32_t Key;std::uint32_t Pad14;void* Script;};
static_assert(offsetof(Debug_Node_UY,Previous)==8);static_assert(offsetof(Debug_Node_UY,Key)==0x10);static_assert(offsetof(Debug_Node_UY,Script)==0x18);
struct Debug_Bucket_UY {Debug_Node_UY* First;Debug_Node_UY* Last;};
struct Debug_Owner_UY {std::uint64_t Unknown00;void* Connection;};static_assert(offsetof(Debug_Owner_UY,Connection)==8);
}
namespace leaf {
void Process_Dump_Table_Request_UY(void*,void* owner,void* input) {
    auto* stream=static_cast<BitStreamClass*>(input);
    auto id=stream->BitStreamClass::Read_Bits(32);auto token=stream->BitStreamClass::Read_Bits(32);
    game_stl::String name{};game_stl::Construct_Empty(&name);stream->BitStreamClass::Read_String(*reinterpret_cast<std::string*>(&name));
    auto count=stream->BitStreamClass::Read_Bits(32);game_stl::Vector<std::uint32_t> path{};
    for(std::int32_t i=0;i<static_cast<std::int32_t>(count);++i) {auto value=stream->BitStreamClass::Read_Bits(32);if(path.Last==path.End)Insert_Dword_Reallocate_TA(&path,path.Last,&value);else *path.Last++=value;}
    Debug_Printf_RZ("LuaNetworkDebuggerClass::Process_Dump_Table_Request -- Script ID: %d, Name: %s, Decension Size %d\012",id,name.c_str(),count);
    const auto seed=(id^0xdeadbeefu)&0x7fffffffu;auto hash=static_cast<std::int32_t>((seed%127773)*16807-(seed/127773)*2836);if(hash<0)hash+=0x7fffffff;
    auto* head=*engine::lua::Instance_Registry_Field<Debug_Node_UY*,0x8>();auto* buckets=*engine::lua::Instance_Registry_Field<Debug_Bucket_UY*,0x18>();
    auto& bucket=buckets[static_cast<std::uint64_t>(static_cast<std::int64_t>(hash))&*engine::lua::Instance_Registry_Field<std::uint64_t,0x30>()];auto* node=bucket.Last;
    while(node!=head && node->Key>static_cast<std::int32_t>(id)) {if(node==bucket.First){node=head;break;}node=node->Previous;}
    if(node!=head && node->Key<static_cast<std::int32_t>(id))node=head;
    game_stl::Vector<Debug_Record_UY> records{};if(node!=head && node->Script)Describe_Lua_Path_UQ(node->Script,&name,&path,&records);
    auto* packet=static_cast<BitStreamClass*>(Acquire_Packet_PO(net::Primary_Packet_Pool(),static_cast<std::int32_t>((static_cast<std::uint32_t>(records.Last-records.First)+1)<<8)));
    if(packet) {
        packet->Reset(); // BitStreamClass slot 0, Reset (140204180).
        net::Write_Packet_Filter(net::Packet_Filter(net::PacketFilterId::Kind13),packet);
        packet->BitStreamClass::Write_Bits(0x1f,32);packet->BitStreamClass::Write_Bits(token,32);packet->BitStreamClass::Write_Bits(static_cast<std::uint32_t>(records.Last-records.First),32);
        for(std::int32_t i=0;i<static_cast<std::int32_t>(records.Last-records.First);++i) {
            packet->BitStreamClass::Write_Bits(records.First[i].FirstKind,32);packet->BitStreamClass::Write_String(*reinterpret_cast<std::string*>(&records.First[i].FirstText));
            packet->BitStreamClass::Write_Bits(records.First[i].SecondKind,32);packet->BitStreamClass::Write_String(*reinterpret_cast<std::string*>(&records.First[i].SecondText));
        }
        leaf::Query_Connection_Reliable(static_cast<Debug_Owner_UY*>(owner)->Connection,packet,nullptr);
    }
    if(records.First) {for(auto* r=records.First;r!=records.Last;++r){game_stl::Tidy(&r->SecondText);game_stl::Tidy(&r->FirstText);}game_stl::Free_Storage(&records);}
    if(path.First)game_stl::Free_Storage(&path);game_stl::Tidy(&name);
}
REIMPL_REPLACE(0x14024dd40,leaf::Process_Dump_Table_Request_UY);
}

#include "game/leaf/leaf_st/leaf_api_st.hpp"
namespace {
struct Transfer_Player_UY {std::uint8_t Unknown00[0x62];std::uint8_t Active;std::uint8_t Unknown63[0x3c5];void* Transfer;};
static_assert(offsetof(Transfer_Player_UY,Active)==0x62);static_assert(offsetof(Transfer_Player_UY,Transfer)==0x428);
}
namespace leaf {
void Update_Transfer_Progress_UY() {
    if(!*reimpl::at<std::int32_t>(0x140a62020))return;
    std::uint32_t sum=0,count=0;
    for(std::int32_t i=0;i<static_cast<std::int32_t>((*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>())/8);++i) {
        auto* player=::players::Native_Index_Lookup<Transfer_Player_UY*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),i);
        if(player && player->Active && player->Transfer){sum+=reimpl::original<std::uint32_t(*)(void*)>(0x14022ef50)(player->Transfer);++count;}
    }
    if(!count)return;auto average=static_cast<std::int32_t>(sum)/static_cast<std::int32_t>(count);if(average==*reimpl::at<std::int32_t>(0x140a62034))return;
    game_stl::String key;Construct_Inline_Text_UY(key,0x140815180,15);
    engine::ui::Remove_Named_Listbox_Row(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a118f8),&key,*reimpl::at<std::int32_t>(0x140a62020),0);game_stl::Tidy(&key);
    game_stl::WString text{};text.Capacity=7;auto* localized=static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),reimpl::at<const char>(*reimpl::at<std::uint8_t>(0x140a62012)?0x140815d30:0x140815d48)));
    if(&text!=localized)Assign_Wide_Text_TC(&text,localized->c_str(),localized->Size);
    wchar_t buffer[32];Format_Wide_Counted_IY(buffer,32,L" %d%%",average);std::uint64_t length=0;while(buffer[length])++length;Append_WString_ST(&text,buffer,length);
    float first[4],second[4];engine::graphics::Color_Copy<float*(*)(float*,const void*)>(first,engine::graphics::Palette_Color(14));engine::graphics::Color_Copy<float*(*)(float*,const void*)>(second,engine::graphics::Palette_Color(15));
    Construct_Inline_Text_UY(key,0x140815180,15);Dispatch_Named_Dialog_Entry_Thunk(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a118f8),reinterpret_cast<const std::string*>(&key),&text,*reimpl::at<std::uint32_t>(0x140a62020),first,second,0,0,1,0);game_stl::Tidy(&key);
    *reimpl::at<std::int32_t>(0x140a62034)=average;game_stl::Tidy(&text);
}
REIMPL_REPLACE(0x1400cc2d0,leaf::Update_Transfer_Progress_UY);
}

#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
namespace {
struct Player_Choice_UY {game_stl::WString Text;std::uint64_t Value;std::uint32_t Flags;float First[4];float Second[4];std::uint8_t Enabled;std::uint8_t Selected;std::uint8_t Pad4E[2];std::uint32_t Field50;std::uint32_t Field54;};
static_assert(offsetof(Player_Choice_UY,Text)==0);static_assert(offsetof(Player_Choice_UY,Value)==0x20);static_assert(offsetof(Player_Choice_UY,Flags)==0x28);static_assert(offsetof(Player_Choice_UY,First)==0x2c);static_assert(offsetof(Player_Choice_UY,Second)==0x3c);static_assert(offsetof(Player_Choice_UY,Enabled)==0x4c);static_assert(offsetof(Player_Choice_UY,Selected)==0x4d);static_assert(offsetof(Player_Choice_UY,Field50)==0x50);static_assert(offsetof(Player_Choice_UY,Field54)==0x54);
void Construct_Player_Key_UY(game_stl::String& key,const char* value) {game_stl::Construct_Empty(&key);std::uint64_t n=0;while(value[n])++n;leaf::Assign_String_TA(&key,value,n);}
}
namespace leaf {
void Refresh_AI_Player_Choices_UY(std::int32_t dialog) {
    if(!*reimpl::at<std::uint8_t>(0x140a62280))return;
    auto** names=reimpl::at<const char*>(0x140a11f40);std::int32_t aiCount=0;
    for(std::int32_t i=0;i<9;++i) {
        game_stl::String key;Construct_Player_Key_UY(key,names[i]);auto present=engine::ui::Named_Control_Active_Bool(engine::ui::Primary_GUI_Field<void,0>(),dialog,&key);game_stl::Tidy(&key);
        if(present) {
            game_stl::WString text{};text.Capacity=7;float color[4];engine::graphics::Color_White<void*(*)(void*)>(color);
            Construct_Player_Key_UY(key,names[i]);auto value=static_cast<std::uint32_t>(Get_Dialog_Current_Text_US(engine::ui::Primary_GUI_Field<void,0>(),dialog,reinterpret_cast<const std::string*>(&key),&text,color,color));game_stl::Tidy(&key);
            if(value-2u<3u)++aiCount;game_stl::Tidy(&text);
        }
    }
    for(std::int32_t i=0;i<9;++i) {
        game_stl::WString text{};text.Capacity=7;float color[4];engine::graphics::Color_White<void*(*)(void*)>(color);game_stl::String key;Construct_Player_Key_UY(key,names[i]);
        auto value=static_cast<std::uint32_t>(Get_Dialog_Current_Text_US(engine::ui::Primary_GUI_Field<void,0>(),dialog,reinterpret_cast<const std::string*>(&key),&text,color,color));game_stl::Tidy(&key);
        if(aiCount<8) {
            Construct_Player_Key_UY(key,names[i]);auto* source=static_cast<Player_Choice_UY*>(Find_Override_Record_KW(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Current_UI_Dialog(),&key,12));Player_Choice_UY choice;
            Copy_Construct_WString(&choice.Text,&source->Text);choice.Value=source->Value;choice.Flags=source->Flags;engine::graphics::Color_Copy<void*(*)(void*,const void*)>(choice.First,source->First);engine::graphics::Color_Copy<void*(*)(void*,const void*)>(choice.Second,source->Second);choice.Enabled=source->Enabled;choice.Selected=source->Selected;choice.Field50=source->Field50;choice.Field54=source->Field54;game_stl::Tidy(&key);
            const std::uintptr_t labels[]={0x140800058,0x140800070,0x140800088};
            for(std::uint32_t j=0;j<3;++j) {
                Construct_Player_Key_UY(key,names[i]);auto* label=Find_Localized_Text_UP(localization::Master_As<void>(),reimpl::at<const char>(labels[j]));
                engine::ui::Add_Named_Combobox_Item(engine::ui::Primary_GUI_Field<void,0>(),dialog,&key,label,j+2,choice.First,choice.Second,0,0);game_stl::Tidy(&key);
            }
            Construct_Player_Key_UY(key,names[i]);statics::Dialog_Control_Action_With<0x1401e96e0>(engine::ui::Primary_GUI_Field<std::uint8_t,0>(),dialog,reinterpret_cast<const std::string*>(&key),value);game_stl::Tidy(&key);
            game_stl::Tidy(&choice.Text);
        } else if(value<2) {
            for(std::uint32_t j=2;j<=4;++j) {Construct_Player_Key_UY(key,names[i]);statics::Dialog_Control_Action_With<0x1401e9540>(engine::ui::Primary_GUI_Field<std::uint8_t,0>(),dialog,reinterpret_cast<const std::string*>(&key),j);game_stl::Tidy(&key);}
            Construct_Player_Key_UY(key,names[i]);statics::Dialog_Control_Action_With<0x1401e96e0>(engine::ui::Primary_GUI_Field<std::uint8_t,0>(),dialog,reinterpret_cast<const std::string*>(&key),value);game_stl::Tidy(&key);
        }
        game_stl::Tidy(&text);
    }
}
REIMPL_REPLACE(0x1401013f0,leaf::Refresh_AI_Player_Choices_UY);
}

#include "game/render/model_hierarchy.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_lx/leaf_api_lx.hpp"
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_qd/leaf_api_qd.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_sc/leaf_api_sc.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
namespace {
struct Render_Type_UY {std::uint8_t Pad00[0x30];std::uint8_t AnimationMode;std::uint8_t Pad31[0xa8];std::uint8_t Tint;std::uint8_t PadDA[0x226];std::uint32_t Minimum[3];std::uint32_t Maximum[3];std::uint8_t Pad318[0x1328];float Speed;std::uint8_t Pad1644[0x17c];std::uint32_t ShadowPosition[2];float ShadowRadius;std::uint32_t ShadowMode;std::uint8_t Pad17D0[0x20];game_stl::String ShadowName;};
static_assert(offsetof(Render_Type_UY,AnimationMode)==0x30);static_assert(offsetof(Render_Type_UY,Tint)==0xd9);static_assert(offsetof(Render_Type_UY,Minimum)==0x300);static_assert(offsetof(Render_Type_UY,Maximum)==0x30c);static_assert(offsetof(Render_Type_UY,Speed)==0x1640);static_assert(offsetof(Render_Type_UY,ShadowPosition)==0x17c0);static_assert(offsetof(Render_Type_UY,ShadowRadius)==0x17c8);static_assert(offsetof(Render_Type_UY,ShadowMode)==0x17cc);static_assert(offsetof(Render_Type_UY,ShadowName)==0x17f0);
struct Render_Object_UY {std::uint8_t Pad00[0x58];std::int32_t Player;std::uint8_t Pad5C[0x1c];float Position[3];std::uint32_t Rotation[2];float Heading;std::uint8_t Pad90[0x208];Render_Type_UY* Type;void* Model;};
static_assert(offsetof(Render_Object_UY,Player)==0x58);static_assert(offsetof(Render_Object_UY,Position)==0x78);static_assert(offsetof(Render_Object_UY,Heading)==0x8c);static_assert(offsetof(Render_Object_UY,Type)==0x298);static_assert(offsetof(Render_Object_UY,Model)==0x2a0);
struct Render_Owner_UY {std::uint8_t Pad00[0x28];void* Mode;std::uint8_t Pad30[0x98];game_stl::Vector<void*> Models;};static_assert(offsetof(Render_Owner_UY,Mode)==0x28);static_assert(offsetof(Render_Owner_UY,Models)==0xc8);
struct Render_Aux_UY {std::uint8_t Pad00[0x150];void (*Callback)(void*,void*,std::uintptr_t,std::uintptr_t);};static_assert(offsetof(Render_Aux_UY,Callback)==0x150);
struct Render_Player_UY {std::uint8_t Pad00[0x50];std::int32_t Color;std::uint8_t Pad54[0x14];void* Faction;};static_assert(offsetof(Render_Player_UY,Color)==0x50);static_assert(offsetof(Render_Player_UY,Faction)==0x68);
struct Render_Mode_UY {std::uint8_t Pad00[0x338];void* ShadowParent;};static_assert(offsetof(Render_Mode_UY,ShadowParent)==0x338);
}
namespace leaf {
void Configure_Object_Model_UY(void* self,void* object) {
    auto* owner=static_cast<Render_Owner_UY*>(self);auto* obj=static_cast<Render_Object_UY*>(object);
    // Signature from call site 1403be4d4, slot 4: RCX model, RDX original object parameter.
    auto* model=(*reinterpret_cast<void*(***)(void*,void*)>(obj->Model))[4](obj->Model,object);
    auto* aux=static_cast<Render_Aux_UY*>(game::Get_Hierarchy_Model(model));
    if(aux) {aux->Callback=&leaf::Update_Render_Color_Callback_VV;auto* type=obj->Type;float minimum[3];std::memcpy(minimum,type->Minimum,sizeof minimum);if(minimum[0]!=0.0f||minimum[1]!=0.0f||minimum[2]!=0.0f)Set_Model_Bounds_QD(aux,type->Minimum,type->Maximum);}
    auto* scene=reinterpret_cast<void*>(GameObjectClass_Get_Render_Scene_OZ(object));
    // Signature from call site 1403be549, slot 5: RCX scene, RDX model; R8 is vtable scratch.
    (*reinterpret_cast<void(***)(void*,void*)>(scene))[5](scene,model);
    if(static_cast<std::int32_t>(Pointer_Range_Count_Of_Field_B0(model,0))) {
        float time=static_cast<float>(static_cast<std::uint64_t>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()))/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
        Set_Model_Animation_State_RO(model,0,0,obj->Type->AnimationMode,0.0f,obj->Type->Speed,time,0);
        auto frames=Model_Get_Animation_Frame_Count_LX(model);auto frame=foundation::random_integer(foundation::Free_Random_State_Field<std::uint32_t>(),0,static_cast<std::int32_t>(frames-1));Set_Animation_Frame_Integer_ML(model,frame,time);
    }
    float color[4];
    if(obj->Type->Tint && *engine::config::Game_Constants_Field<std::uint8_t,0x11e0>()) {
        auto* player=::players::Native_Index_Lookup<Render_Player_UY*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),obj->Player);Float4_Set_One(color);
        void* source;
        if(leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>()))source=players::Fallback_Color(player->Color);else source=Select_Field_By_Current(player->Faction,0);
        std::memcpy(color,source,sizeof color);engine::graphics::Set_Color_Alpha(color,128);Set_Hierarchy_Model_Flag_OS(model,1);Refresh_Occlusion_Attachments_RN(model,1,color);
    } else {Set_Hierarchy_Model_Flag_OS(model,0);engine::graphics::Color_Constructor<float*(*)(float*,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t)>(color,0,0,0,255);Refresh_Occlusion_Attachments_RN(model,0,color);}
    auto mode=leaf::Classify_Model_Shadow_AC(obj->Type);
    if(mode==0||mode==2){leaf::Set_Bits_0x31_In_Sub48(model,mode==2?1:0);Detach_Animated_Resource_NY(model);}
    else if(mode==1) {
        leaf::Set_Bits_0x31_In_Sub48(model,0);
        // Signature from call site 1403be720, slot 28: RCX mode, EAX consumed.
        auto kind=(*reinterpret_cast<std::int32_t(***)(void*)>(owner->Mode))[28](owner->Mode);
        if(kind==1 && owner->Mode && static_cast<Render_Mode_UY*>(owner->Mode)->ShadowParent) {
            auto* type=obj->Type;std::uint32_t position[2]={type->ShadowPosition[0],type->ShadowPosition[1]};Attach_Shadow_UT(model,static_cast<Render_Mode_UY*>(owner->Mode)->ShadowParent,position,type->ShadowRadius,type->ShadowMode);
            Set_Typed_Name_Index_SW(model,obj->Type->ShadowName.c_str());
            float angle=(0x1.921fb6p+1f);angle*=*reimpl::at<float>(0x1408007d4);angle/=*reimpl::at<float>(0x1408007f4);angle*=obj->Heading;Update_Projected_Position_BZ(model,obj->Position,angle,*engine::simulation::Synchronizer_Field<std::int32_t,0x0>(),0);
        }
    }
    leaf::Set_Flag_0x2_In_Sub48(model,Is_Global_At_Least_Limit_SB(obj->Type)?1:0);leaf::Set_Flag_0x4_In_Sub48(model,static_cast<std::uint8_t>(Compare_Global_Threshold_SC(obj->Type)));
    // Signatures from call sites 1403be844/1403be86d, slot 0 retain: only RCX is defined.
    if(model)(*reinterpret_cast<void(***)(void*)>(model))[0](model);
    if(owner->Models.Last==owner->Models.End)Insert_Reference_SV(&owner->Models,owner->Models.Last,&model);else { *owner->Models.Last=model;
        // Signature from call site 1403be86d, slot 0: RCX model, RDX insertion position.
        if(model)(*reinterpret_cast<void(***)(void*,void*)>(model))[0](model,owner->Models.Last);++owner->Models.Last;}
    // Slot 1 release tail: caller 1403c008f overwrites RAX at 1403c0094, hence void (rule 7).
    if(model)(*reinterpret_cast<void(***)(void*)>(model))[1](model);
}
REIMPL_REPLACE(0x1403be4b0,leaf::Configure_Object_Model_UY);
}

#include "game/leaf/leaf_cc/leaf_api_cc.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_mz/leaf_api_mz.hpp"
namespace {
struct World_Mask_UY {std::uint8_t Pad00[0x24];std::int32_t Width;std::int32_t Height;};static_assert(offsetof(World_Mask_UY,Width)==0x24);static_assert(offsetof(World_Mask_UY,Height)==0x28);
struct World_Player_UY {std::uint8_t Pad00[0x4c];std::int32_t Index;};static_assert(offsetof(World_Player_UY,Index)==0x4c);
struct World_Init_UY {std::uint8_t Pad00[0x18];void* Objects;std::uint8_t Pad20[0x170];std::int32_t Count;std::uint32_t Pad194;void** Masks;void* Grid;std::uint8_t Pad1A8[0x18];std::int32_t* Saved;std::int32_t SavedCount;std::uint32_t SavedCapacity;};
static_assert(offsetof(World_Init_UY,Objects)==0x18);static_assert(offsetof(World_Init_UY,Count)==0x190);static_assert(offsetof(World_Init_UY,Masks)==0x198);static_assert(offsetof(World_Init_UY,Grid)==0x1a0);static_assert(offsetof(World_Init_UY,Saved)==0x1c0);static_assert(offsetof(World_Init_UY,SavedCount)==0x1c8);static_assert(offsetof(World_Init_UY,SavedCapacity)==0x1cc);
struct World_Callback_UY {void (*Function)(void*,World_Callback_UY*);void* Context;};static_assert(offsetof(World_Callback_UY,Function)==0);static_assert(offsetof(World_Callback_UY,Context)==8);static_assert(sizeof(World_Callback_UY)==16);
struct World_Results_UY {std::uint64_t Vtable;void** Objects;std::int32_t Count;};static_assert(offsetof(World_Results_UY,Objects)==8);static_assert(offsetof(World_Results_UY,Count)==0x10);
}
namespace leaf {
void Initialize_World_Grids_UY(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
    // Signature from call site 14035eb55, slot 72: RCX self and untouched entry integer registers.
    if(!(*reinterpret_cast<bool(***)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t)>(self))[72](self,pass_rdx,pass_r8,pass_r9))return;
    auto* world=static_cast<World_Init_UY*>(self);
    if(!engine::visibility::Fog_Of_War_Enabled())engine::graphics::Set_Fog_Of_War_Rendering(0);
    // Signatures from call sites 14035ebac/14035ebbc: slots 74 (RCX,DL) and 63 (RCX,RDX out bounds).
    (*reinterpret_cast<void(***)(void*,std::uint8_t)>(self))[74](self,1);float bounds[6];(*reinterpret_cast<void(***)(void*,float*)>(self))[63](self,bounds);
    if(bounds[0]==0.0f&&bounds[1]==0.0f&&bounds[2]==0.0f&&bounds[3]==0.0f&&bounds[4]==0.0f&&bounds[5]==0.0f)return;
    const float minimumX=bounds[0]-bounds[3],maximumX=bounds[3]+bounds[0],minimumY=bounds[1]-bounds[4],maximumY=bounds[1]+bounds[4];
    auto count=static_cast<std::int32_t>((*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>())/8);
    std::int32_t width=0,height=0;
    float mask_top_left[2]={minimumX,maximumY},mask_bottom_right[2]={maximumX,minimumY};
    engine::visibility::Prepare_World_Masks(world->Count,world->Masks,count,
        +[](void*,std::int32_t slot)->engine::visibility::Mask_Player {
            auto* player=::players::Native_Index_Lookup<World_Player_UY*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),slot);
            if(!player)return {false,false,0};
            const auto index=player->Index;
            auto* selected=First_Element_With_Flag_108((&engine::factions::Primary()));
            auto* local=leaf_c::Find_By_Key68(::players::Primary_Field<leaf_c::KeyedArrayOwner>(),selected);
            return {true,player==reinterpret_cast<World_Player_UY*>(local),index};
        },nullptr,mask_top_left,mask_bottom_right,world->Saved,world->SavedCount,width,height);
    if(world->Saved) {if(world->SavedCapacity&0x80000000u)HeapFree(GetProcessHeap(),0,world->Saved);else foundation::Deallocate(world->Saved);world->SavedCapacity&=0x80000000u;world->Saved=nullptr;world->SavedCount=0;}
    const auto dimensions=engine::modes::Perception_Grid_Dimensions(width,height);float first[2]={minimumX,maximumY},second[2]={maximumX,minimumY};
    Initialize_Global_Perception_Grid_UP(first,second,dimensions.Width,dimensions.Height);
    auto* storage=foundation::Allocate(0x1390);
    void* candidate;
    try {candidate=Construct_Fog_Grid_ACM(storage);}
    catch(...) {foundation::Deallocate_Sized(storage,0x1390);throw;}
    world->Grid=candidate;
    first[0]=minimumX;first[1]=minimumY;second[0]=maximumX;second[1]=maximumY;Set_Fog_Bounds_And_Matrix_Entry(world->Grid,first,second);leaf::Set_Colour_Table_Entries_Entry(self);
    if(world->Objects) {
        for(std::int32_t category=24;category<=25;++category) {
            if(category==25 && *engine::modes::Manager_Field<std::uint8_t,0xb0>())break;float point[3]={0.0f,0.0f,0.0f};auto* results=static_cast<World_Results_UY*>(Filter_Objects_KX(world->Objects,category,-1,-1,point,0.0f,INT32_MAX,-1));
            if(results)for(std::int32_t i=0;i<results->Count;++i) {auto* object=results->Objects[i];if(object) {
                // Signatures from call sites 14035efb8/14035f058, slot 2: RCX object, EDX category; RAX pointer consumed.
                auto* behavior=(*reinterpret_cast<void*(***)(void*,std::uint32_t)>(object))[2](object,static_cast<std::uint32_t>(category));if(behavior) {if(category==24)leaf_ea::Clear_Id_Vector_If_Key_Matches(behavior,reinterpret_cast<std::uintptr_t>(object));else Notify_Transport_Landing_ML(behavior,object);}
            }}
        }
    }
    engine::modes::Drain_World_Callbacks();
}
REIMPL_REPLACE(0x14035eb40,leaf::Initialize_World_Grids_UY);
}

#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_cq/leaf_api_cq.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
namespace {
struct Fleet_State_UY {std::uint8_t Pad00[0x30];std::uint8_t Moving;};static_assert(offsetof(Fleet_State_UY,Moving)==0x30);
struct Fleet_Object_UY {std::uint8_t Pad00[0x50];std::uint32_t Id;std::uint8_t Pad54[0x15c];Fleet_State_UY* State;std::uint8_t Pad1B8[0xf8];Fleet_Object_UY* Parent;std::uint8_t Pad2B8[0x7d];std::int8_t Space;std::int8_t Land;};
static_assert(offsetof(Fleet_Object_UY,Id)==0x50);static_assert(offsetof(Fleet_Object_UY,State)==0x1b0);static_assert(offsetof(Fleet_Object_UY,Parent)==0x2b0);static_assert(offsetof(Fleet_Object_UY,Space)==0x335);static_assert(offsetof(Fleet_Object_UY,Land)==0x336);
struct Fleet_Control_UY {std::uint8_t Pad00[0x2150];Fleet_Object_UY* Source;std::uint8_t Pad2158[0x51];std::uint8_t Multi;};static_assert(offsetof(Fleet_Control_UY,Source)==0x2150);static_assert(offsetof(Fleet_Control_UY,Multi)==0x21a9);
void Append_Fleet_Object_UY(DynamicVectorClass<Fleet_Object_UY*>& list,Fleet_Object_UY* value) {
    if(list.ActiveCount>=list.VectorMax) {
        auto oldCapacity=list.VectorMax;auto growth=oldCapacity/10;if(growth<10)growth=10;auto capacity=oldCapacity+growth;
        auto* next=static_cast<Fleet_Object_UY**>(reimpl::original<void*(*)(std::uint64_t)>(0x140769c9c)(static_cast<std::uint64_t>(static_cast<std::int64_t>(capacity))*8));
        if(list.Vector){if(oldCapacity>0)std::memcpy(next,list.Vector,static_cast<std::size_t>(oldCapacity)*8);reimpl::original<void(*)(void*,std::uint64_t)>(0x140769c94)(list.Vector,0);}list.Vector=next;list.VectorMax=capacity;
    }
    list.Vector[list.ActiveCount++]=value;
}
void Free_Fleet_Vector_UY(DynamicVectorClass<Fleet_Object_UY*>& list) {if(list.Vector){if(list.IsAllocated)HeapFree(GetProcessHeap(),0,list.Vector);else reimpl::original<void(*)(void*,std::uint64_t)>(0x140769c94)(list.Vector,0);}}
void Send_Fleet_Event_UY(Fleet_Control_UY* control,Fleet_Object_UY* target,std::uint32_t parent,std::int32_t kind,std::uint32_t value) {
    auto* storage=reimpl::original<void*(*)(std::uint64_t)>(0x140769c58)(0x68);auto* event=storage?leaf::Construct_FleetManagementEvent_Entry(storage):nullptr;
    leaf::Set_Object_Reference_Ids(event,control->Source->Id,parent,target->Id,kind,value,0x3fffff,0x3fffff);leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
}
}
namespace leaf {
void Process_Fleet_Drag_UY(void* self,void* object,std::uint32_t value,void* destination) {
    auto* control=static_cast<Fleet_Control_UY*>(self);auto* obj=static_cast<Fleet_Object_UY*>(object);auto* target=static_cast<Fleet_Object_UY*>(destination);if(obj->Space!=-1)return;
    DynamicVectorClass<Fleet_Object_UY*> contained{};engine::modes::Install_Vector_Table(&contained,engine::modes::Vector_Kind::Object_Pointers);DynamicVectorClass<Fleet_Object_UY*> selected{};
    auto* parent=obj->Parent;if(!parent)return;
    if(parent->Land!=-1) {
        Append_Contained_Objects_CF(parent,&contained,1);
        if(!control->Multi)Append_Fleet_Object_UY(selected,obj);
        else {auto* comparisonParent=obj->Parent;auto* base=Tail_To_1403973b0_If_Nonnull(self,obj);for(std::int32_t i=0;i<contained.ActiveCount;++i) {auto* candidate=contained.Vector[i];if(candidate->Parent==comparisonParent && Tail_To_1403973b0_If_Nonnull(self,candidate)==base)Append_Fleet_Object_UY(selected,candidate);}}
        for(std::int32_t i=0;i<selected.ActiveCount;++i)Send_Fleet_Event_UY(control,selected.Vector[i],parent->Id,2,0);
        Free_Fleet_Vector_UY(contained);
    } else {
        if(parent->Space==-1||obj->Land!=-1)return;
        if(!control->Multi)Append_Fleet_Object_UY(selected,obj);
        else {
            auto* source=::statics::Field_Subobject_Or_Null<0xb8, 0xd8>(control->Source);Collect_Same_Parent_And_Base_CQ(self,&contained,obj,source,0);selected=contained;
        }
        for(std::int32_t i=0;i<selected.ActiveCount;++i)Send_Fleet_Event_UY(control,selected.Vector[i],parent->Id,4,0);
        auto* mode=*engine::modes::Manager_Field<std::uint8_t*,0x38>();Post_Generic_Story_Trigger_UR(mode+0xa0,"drag_land_to_space");
    }
    if(selected.ActiveCount) {
        std::int32_t first=0;
        if(!target) {
            // The original allocates/constructs the event before marking the first object's state.
            auto* storage=reimpl::original<void*(*)(std::uint64_t)>(0x140769c58)(0x68);auto* event=storage?Construct_FleetManagementEvent_Entry(storage):nullptr;target=selected.Vector[0];first=1;if(target->State)target->State->Moving=1;
            Set_Object_Reference_Ids(event,control->Source->Id,0x3fffff,target->Id,0,value,0x3fffff,0x3fffff);Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
        }
        for(auto i=first;i<selected.ActiveCount;++i){auto* candidate=selected.Vector[i];if(candidate->State)candidate->State->Moving=1;Send_Fleet_Event_UY(control,candidate,target->Id,1,0);}
    }
    Free_Fleet_Vector_UY(selected);
}
REIMPL_REPLACE(0x1403cf7d0,leaf::Process_Fleet_Drag_UY);
}

#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_un/leaf_api_un.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include <intrin.h>
namespace {
struct Composition_Type_UY {std::uint8_t Pad00[0xf8];game_stl::String Name;};static_assert(offsetof(Composition_Type_UY,Name)==0xf8);
struct Composition_Node_UY {void* Next;Composition_Node_UY* Previous;void* Key;std::uint32_t Produced;};static_assert(offsetof(Composition_Node_UY,Previous)==8);static_assert(offsetof(Composition_Node_UY,Key)==0x10);static_assert(offsetof(Composition_Node_UY,Produced)==0x18);
struct Composition_Bucket_UY {Composition_Node_UY* First;Composition_Node_UY* Last;};
struct Contrast_Holder_UY {std::uint8_t Pad00[0x68];void* Contrast;};static_assert(offsetof(Contrast_Holder_UY,Contrast)==0x68);
struct Composition_Manager_UY {std::uint8_t Pad00[0x80];std::uint8_t Abandoned;std::uint8_t Pad81[7];Contrast_Holder_UY* Holder;};static_assert(offsetof(Composition_Manager_UY,Abandoned)==0x80);static_assert(offsetof(Composition_Manager_UY,Holder)==0x88);
struct Composition_Plan_UY {std::uint8_t Pad00[0x60];game_stl::Vector<void*> Needed;game_stl::Vector<void*> Assigned;std::uint8_t Pad90[0x20];Composition_Node_UY* Head;std::uint64_t Count;Composition_Bucket_UY* Buckets;std::uint8_t PadC8[0x10];std::uint64_t Mask;std::uint8_t PadE0[0x10];Composition_Manager_UY* Manager;std::int32_t ScriptId;};
static_assert(offsetof(Composition_Plan_UY,Needed)==0x60);static_assert(offsetof(Composition_Plan_UY,Assigned)==0x78);static_assert(offsetof(Composition_Plan_UY,Head)==0xb0);static_assert(offsetof(Composition_Plan_UY,Buckets)==0xc0);static_assert(offsetof(Composition_Plan_UY,Mask)==0xd8);static_assert(offsetof(Composition_Plan_UY,Manager)==0xf0);static_assert(offsetof(Composition_Plan_UY,ScriptId)==0xf8);
struct Script_Line_UY {game_stl::String Text;std::uint32_t Indent;std::uint32_t Padding;};static_assert(offsetof(Script_Line_UY,Indent)==0x20);static_assert(sizeof(Script_Line_UY)==0x28);
struct Composition_Printer_UY {void* Vtable;Composition_Plan_UY* Plan;Script_Line_UY* Script;};static_assert(offsetof(Composition_Printer_UY,Plan)==8);static_assert(offsetof(Composition_Printer_UY,Script)==0x10);
struct Contrast_Value_UY {std::uint64_t Key;double Value;std::uint64_t Unknown10;};static_assert(offsetof(Contrast_Value_UY,Key)==0);static_assert(offsetof(Contrast_Value_UY,Value)==8);static_assert(sizeof(Contrast_Value_UY)==0x18);
struct Epoch_UY {std::uint8_t Pad00[0xd4];std::int32_t Epoch;};static_assert(offsetof(Epoch_UY,Epoch)==0xd4);
void Guard_Composition_String_UY(Epoch_UY* epoch,std::uintptr_t guardAddress,std::uintptr_t cleanup) {
    auto* guard=reimpl::at<std::int32_t>(guardAddress);
    if(*guard>epoch->Epoch) {reimpl::call<void>(0x14076a054,guard);if(*guard==-1){reimpl::call<std::int32_t>(0x140769ee4,reimpl::original<void(*)()>(cleanup));reimpl::call<void>(0x140769ff4,guard);}}
}
void Print_Inline_Composition_UY(std::uintptr_t address,std::uint64_t length) {game_stl::String text;Construct_Inline_Text_UY(text,address,length);leaf::Append_Console_Line_UT(statics::AI_Diagnostics_Manager(),&text);game_stl::Tidy(&text);}
void Append_Composition_Text_UY(game_stl::String* target,const game_stl::String* source) {
    if(target->Capacity-target->Size<source->Size)leaf::Grow_String_Append_SW(target,source->Size,0,source->c_str(),source->Size);
    else {auto old=target->Size;target->Size+=source->Size;auto* dst=target->Capacity<16?target->Buffer:target->Pointer;std::memmove(dst+old,source->c_str(),static_cast<std::size_t>(source->Size));dst[target->Size]=0;}
}
void Move_Composition_Text_UY(game_stl::String& target,game_stl::String& source) {target=source;game_stl::Construct_Empty(&source);}
}
namespace leaf {
void Print_Plan_Composition_UY(void* self,std::uintptr_t,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
    auto* printer=static_cast<Composition_Printer_UY*>(self);
    if(printer->Plan->Manager->Abandoned){Print_Inline_Composition_UY(0x1408a8f30,14);return;}
    game_stl::String name;
    // Signature from call site 1405fa275, slot 4: RCX self, RDX result, untouched incoming R8/R9; RAX is String*.
    auto* title=(*reinterpret_cast<game_stl::String*(***)(void*,void*,std::uintptr_t,std::uintptr_t)>(self))[4](self,&name,pass_r8,pass_r9);
    Append_Console_Line_UT(statics::AI_Diagnostics_Manager(),title);game_stl::Tidy(&name);
    Print_Inline_Composition_UY(0x14080263c,1);Print_Inline_Composition_UY(0x1408a8f40,11);
    auto** tls=reinterpret_cast<Epoch_UY**>(__readgsqword(0x58));auto* epoch=tls[*reimpl::at<std::uint32_t>(0x140b3b9a0)];
    Guard_Composition_String_UY(epoch,0x140b397bc,0x1407f5ea0);Guard_Composition_String_UY(epoch,0x140b397c0,0x1407f5e30);
    auto* line=reimpl::at<game_stl::String>(0x140a44200);auto* part=reimpl::at<game_stl::String>(0x140a44220);auto* kind=reimpl::at<game_stl::String>(0x140a44240);
    game_stl::Vector<std::uint64_t> seen{};
    Format_String_UA(line,"( Assigned / Produced / Needed )  CompanyType:CompanyPower:TotalPower");Append_Console_Line_UT(statics::AI_Diagnostics_Manager(),line);
    for(std::uint32_t index=0;index<static_cast<std::uint32_t>(printer->Plan->Needed.Last-printer->Plan->Needed.First);++index) {
        auto* plan=printer->Plan;void* ref=nullptr;void* type;
        if(static_cast<std::uint64_t>(index)<static_cast<std::uint64_t>(plan->Needed.Last-plan->Needed.First))ref=plan->Needed.First[index];
        if(ref) {
            // Signature from call site 1405fa4c3, slot 0: RCX reference and RDX index defined; other arguments volatile.
            (*reinterpret_cast<void(***)(void*,std::uintptr_t)>(ref))[0](ref,index);type=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(ref));
            // Signature from call site 1405fa4da, slot 1 release: only RCX defined after target getter.
            (*reinterpret_cast<void(***)(void*)>(ref))[1](ref);
        } else type=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(nullptr));
        bool found=false;for(auto* p=seen.First;p!=seen.Last;++p)if(*p==reinterpret_cast<std::uint64_t>(type)){found=true;break;}if(found)continue;
        auto typeValue=reinterpret_cast<std::uint64_t>(type);if(seen.Last==seen.End)Insert_Qword_Vector_TB(&seen,seen.Last,&typeValue);else *seen.Last++=typeValue;
        auto assignedCount=Count_Unique_Target_Objects_UN(printer->Plan,type);plan=printer->Plan;std::int32_t needed=0;
        for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(plan->Needed.Last-plan->Needed.First);++i) {
            ref=plan->Needed.First[i];if(ref) {
                // Signature from call site 1405fa59f, slot 0: RCX ref, RDX vector base, R9 plan on first iteration (volatile afterwards).
                (*reinterpret_cast<void(***)(void*,void*,std::uintptr_t,std::uintptr_t)>(ref))[0](ref,plan->Needed.First,0,i==0?reinterpret_cast<std::uintptr_t>(plan):0);
            }
            if(reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(ref))==type)++needed;
            // Signature from call site 1405fa5bc, slot 1: only RCX reference defined.
            if(ref)(*reinterpret_cast<void(***)(void*)>(ref))[1](ref);
        }
        plan=printer->Plan;auto seed=(static_cast<std::uint32_t>(typeValue)^0xdeadbeef)&0x7fffffff;auto hash=static_cast<std::int32_t>((seed%127773)*16807-(seed/127773)*2836);if(hash<0)hash+=0x7fffffff;
        auto& bucket=plan->Buckets[static_cast<std::uint64_t>(static_cast<std::int64_t>(hash))&plan->Mask];auto* node=bucket.Last;std::uint32_t produced=0;
        while(node!=plan->Head && reinterpret_cast<std::uintptr_t>(node->Key)>typeValue){if(node==bucket.First){node=plan->Head;break;}node=node->Previous;}
        if(node!=plan->Head && reinterpret_cast<std::uintptr_t>(node->Key)==typeValue)produced=node->Produced;
        float total=0.0f;
        for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(plan->Assigned.Last-plan->Assigned.First);++i) {
            ref=plan->Assigned.First[i];
            // Signature from call site 1405fa6b0, slot 0: RCX reference, EDX index; other registers volatile.
            if(ref)(*reinterpret_cast<void(***)(void*,std::uint32_t)>(ref))[0](ref,i);
            auto* obj=::engine::lua::Wrapped_Object_Value<void*>(ref);
            if(GameObject_Get_Effective_Type_OV(obj)==type){obj=::engine::lua::Wrapped_Object_Value<void*>(ref);float power=Get_Type_Scaled_Value_MC(Query_Slot2_Then_Forward(obj));float fraction=Get_Speed_Fraction_RN(obj);total+=power*fraction;}
            // Signature from call site 1405fa700, slot 1: RCX reference only; XMM6/XMM7 are nonargument accumulators.
            if(ref)(*reinterpret_cast<void(***)(void*)>(ref))[1](ref);
        }
        const auto* typeName=static_cast<Composition_Type_UY*>(type)->Name.c_str();float power=Get_Type_Scaled_Value_MC(type);
        Format_String_UA(line,"  ( %d / %d / %d )  %s:%.0f:%.0f",assignedCount,produced,needed,typeName,static_cast<double>(power),static_cast<double>(total));Append_Console_Line_UT(Ensure_Diagnostics_UY(),line);
    }
    auto* plan=printer->Plan;auto* contrast=plan->Manager->Holder->Contrast;
    if(contrast) {
        void* ranges[4]{};
        if(Query_AI_Plan_Ranges_CW(contrast,&ranges[0],&ranges[1],&ranges[2],&ranges[3])) {
            Print_Inline_Composition_UY(0x14080263c,1);Print_Inline_Composition_UY(0x1408a8fc0,15);
            const char* const labels[]={"Target -- ","Surround -- ","Current -- ","Escort -- "};const std::uint64_t lengths[]={10,12,11,10};
            for(std::int32_t i=0;i<4;++i) {
                Assign_String_TA(line,labels[i],lengths[i]);auto* values=static_cast<game_stl::Vector<Contrast_Value_UY>*>(ranges[i]);std::int32_t n=0;
                for(;n<static_cast<std::int32_t>(values->Last-values->First);++n) {
                    Guard_Composition_String_UY(epoch,0x140b397c4,0x1407f5f10);
                    if(n==0)Assign_String_TA(kind,"Ground",6);else if(n==1)Assign_String_TA(kind,"Space",5);
                    else {
                        game_stl::String out;auto* manager=*reimpl::at<void*>(0x140b31020);
                        // Signature from call site 1405facce, slot 5: RCX enum manager, RDX result, R8 record key; RAX String*.
                        auto* result=(*reinterpret_cast<game_stl::String*(***)(void*,void*,std::uint64_t)>(manager))[5](manager,&out,values->First[n].Key);
                        if(result!=kind){game_stl::Tidy(kind);Move_Composition_Text_UY(*kind,*result);}game_stl::Tidy(&out);
                    }
                    Format_String_UA(part,"%s%s:%.0f",reimpl::at<const char>(n?0x14087a430:0x1407ff8a8),kind->c_str(),values->First[n].Value);Append_Composition_Text_UY(line,part);
                }
                if(n)Append_Console_Line_UT(Ensure_Diagnostics_UY(),line);
            }
        }
    }
    game_stl::String text;game_stl::Construct_Empty(&text);Assign_String_TA(&text," ",1);Append_Console_Line_UT(statics::AI_Diagnostics_Manager(),&text);game_stl::Tidy(&text);
    game_stl::Construct_Empty(&text);Assign_String_TA(&text,"Script",6);Append_Console_Line_UT(statics::AI_Diagnostics_Manager(),&text);game_stl::Tidy(&text);
    std::uint32_t first=0,last=0;Find_Script_Block_LB(self,&first,&last);plan=printer->Plan;auto* script=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(plan->Manager));auto current=Query_Last_Lua_Stack_Line_CU(script,plan->ScriptId);
    if(current>=0 && first<=last) {
        for(std::uint32_t i=first;;++i) {
            game_stl::String indentation;game_stl::Construct_Empty(&indentation);Assign_String_TA(&indentation,"",0);
            for(std::uint32_t j=0;j<printer->Script[i].Indent;++j){game_stl::String space;game_stl::Construct_Empty(&space);Assign_String_TA(&space," ",1);Append_Composition_Text_UY(&indentation,&space);game_stl::Tidy(&space);}
            game_stl::String prefix;game_stl::Construct_Empty(&prefix);Assign_String_TA(&prefix,reimpl::at<const char>(i==static_cast<std::uint32_t>(current)?0x1408a9024:0x1408a9028),3);Append_Composition_Text_UY(&prefix,&indentation);
            game_stl::String moved;Move_Composition_Text_UY(moved,prefix);auto* joined=static_cast<game_stl::String*>(Append_String_TX(&moved,&printer->Script[i]));game_stl::String output;Move_Composition_Text_UY(output,*joined);Append_Console_Line_UT(Ensure_Diagnostics_UY(),&output);game_stl::Tidy(&output);game_stl::Tidy(&moved);game_stl::Tidy(&prefix);game_stl::Tidy(&indentation);
            if(i==last)break;
        }
    }
    if(seen.First)game_stl::Free_Storage(&seen);
}
REIMPL_REPLACE(0x1405fa1a0,leaf::Print_Plan_Composition_UY);
}
