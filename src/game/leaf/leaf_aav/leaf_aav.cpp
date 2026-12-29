#include "game/events/hyper_jump.hpp"
#include "game/behaviors/planetary_rewards.hpp"
#include "game/foundation/modifier_reduction.hpp"
#include "game/leaf/leaf_fx/leaf_api_fx.hpp"
#include "game/leaf/leaf_v/leaf_api_v.hpp"
#include "game/production/construction_record.hpp"
#include "game/foundation/byte_calculation.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/collision/collision_common.hpp"
#include "game/statics/static_templates.hpp"
#include "game/players/index_lookup.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/config/game_constants.hpp"
#include "game/simulation/auto_resolve.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/signals/runtime.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/integer_parsing.hpp"
#include "game/localization/database.hpp"
// Original names unknown. Planet ownership and story reward routines.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/events/imperial_unrest.hpp"
#include "game/leaf/leaf_aav/leaf_api_aav.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aad/leaf_api_aad.hpp"
#include "game/leaf/leaf_aah/leaf_api_aah.hpp"
#include "game/leaf/leaf_aaj/leaf_api_aaj.hpp"
#include "game/leaf/leaf_aam/leaf_api_aam.hpp"
#include "game/leaf/leaf_ai/leaf_api_ai.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
#include "game/leaf/leaf_fw/leaf_api_fw.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_nj/leaf_api_nj.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_pj/leaf_api_pj.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ti/leaf_api_ti.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_xr/leaf_api_xr.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_zh/leaf_api_zh.hpp"
#include "game/leaf/leaf_zv/leaf_api_zv.hpp"
#include "game/leaf/leaf_zx/leaf_api_zx.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/core/debug.hpp"
#include <windows.h>
#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_ba/leaf_api_ba.hpp"
#include <cstring>
#include <cwchar>

namespace {
#define FIELD(T,M,O) static_assert(offsetof(T,M)==O)
struct TreeNode_AAV { TreeNode_AAV* Left; TreeNode_AAV* Parent; TreeNode_AAV* Right; };
FIELD(TreeNode_AAV,Left,0); FIELD(TreeNode_AAV,Parent,8); FIELD(TreeNode_AAV,Right,0x10);
struct Tree_AAV { TreeNode_AAV* Head; std::uint64_t Count; };
FIELD(Tree_AAV,Head,0); FIELD(Tree_AAV,Count,8);
struct Interpolator_AAV { float Value; std::int32_t Owner; float LastValue; std::int32_t LastOwner; Tree_AAV Modifiers; std::uint32_t Tail[2]; std::uint8_t Flags[2]; };
FIELD(Interpolator_AAV,Value,0); FIELD(Interpolator_AAV,Owner,4); FIELD(Interpolator_AAV,LastValue,8); FIELD(Interpolator_AAV,LastOwner,0xc); FIELD(Interpolator_AAV,Modifiers,0x10); static_assert(sizeof(Interpolator_AAV)==0x30);
struct Faction_AAV { std::uint8_t Pad00[0x108]; std::uint8_t Neutral; std::uint8_t Pad109[2]; std::uint8_t Corrupt; std::uint8_t Pad10c[0x674]; void* GainedSound; std::uint8_t Pad788[8]; void* LostSound; std::uint8_t Pad798[0x1910]; std::uint8_t Human; };
FIELD(Faction_AAV,Neutral,0x108); FIELD(Faction_AAV,Corrupt,0x10b); FIELD(Faction_AAV,GainedSound,0x780); FIELD(Faction_AAV,LostSound,0x790); FIELD(Faction_AAV,Human,0x20a8);
struct Player_AAV { std::uint8_t Pad00[0x28]; game_stl::WString Name; std::uint8_t Pad48[4]; std::int32_t Id; std::uint8_t Pad50[0x18]; Faction_AAV* Faction; };
FIELD(Player_AAV,Name,0x28); FIELD(Player_AAV,Id,0x4c); FIELD(Player_AAV,Faction,0x68);
struct Type_AAV { std::uint8_t Pad00[0xf8]; game_stl::String Name; std::uint8_t Pad118[8]; game_stl::String ModifierName; game_stl::WString DisplayName; std::uint8_t Pad160[0x670]; std::int32_t CaptureCredits; };
FIELD(Type_AAV,Name,0xf8); FIELD(Type_AAV,ModifierName,0x120); FIELD(Type_AAV,DisplayName,0x140); FIELD(Type_AAV,CaptureCredits,0x7d0);
struct PlanetData_AAV { std::uint8_t Pad00[0x68]; Interpolator_AAV Control; std::uint8_t Pad98[8]; Tree_AAV Owners; std::uint8_t PadB0[0x8c]; std::int32_t PendingOwner; std::uint8_t Pad140[8]; std::int32_t Count; std::uint8_t Pad14c[0x7d]; std::uint8_t Initialized; std::uint8_t Pad1ca[0x36]; std::int32_t TargetOwner; std::uint32_t TargetValues[3]; std::uint8_t TargetFlag; std::uint8_t Pad211[7]; std::uint64_t TargetA; std::uint64_t TargetB; std::uint8_t Pad228[0x28]; std::uint8_t Functor[0x78]; std::uint8_t Hidden; std::uint8_t Revolt; std::uint8_t Pad2ca[0x18]; std::uint8_t Timer; std::uint8_t Pad2e3[0x11]; std::int32_t Corruption; };
FIELD(PlanetData_AAV,Control,0x68); FIELD(PlanetData_AAV,Owners,0xa0); FIELD(PlanetData_AAV,PendingOwner,0x13c); FIELD(PlanetData_AAV,Count,0x148); FIELD(PlanetData_AAV,Initialized,0x1c9); FIELD(PlanetData_AAV,TargetOwner,0x200); FIELD(PlanetData_AAV,TargetValues,0x204); FIELD(PlanetData_AAV,TargetFlag,0x210); FIELD(PlanetData_AAV,TargetA,0x218); FIELD(PlanetData_AAV,TargetB,0x220); FIELD(PlanetData_AAV,Hidden,0x2c8); FIELD(PlanetData_AAV,Revolt,0x2c9); FIELD(PlanetData_AAV,Timer,0x2e2); FIELD(PlanetData_AAV,Corruption,0x2f4);
struct Object_AAV { void** Vtable; std::uint8_t Pad08[0x30]; std::uint8_t Signals[0x18]; std::int32_t Id; std::uint8_t Pad54[4]; std::int32_t Owner; std::uint8_t Pad5c[0x5c]; PlanetData_AAV* Planet; std::uint8_t PadC0[0x40]; void* Effects; std::uint8_t Pad108[0x190]; Type_AAV* Type; std::uint8_t Pad2a0[0x95]; std::int8_t PlanetKind; std::uint8_t Pad336[2]; std::int8_t SpaceKind; };
FIELD(Object_AAV,Vtable,0); FIELD(Object_AAV,Signals,0x38); FIELD(Object_AAV,Id,0x50); FIELD(Object_AAV,Owner,0x58); FIELD(Object_AAV,Planet,0xb8); FIELD(Object_AAV,Effects,0x100); FIELD(Object_AAV,Type,0x298); FIELD(Object_AAV,PlanetKind,0x335); FIELD(Object_AAV,SpaceKind,0x338);
struct Context_AAV { std::uint8_t Pad00[0x28]; Object_AAV* Object; std::uint8_t Pad30[4]; std::int32_t Ticks; };
FIELD(Context_AAV,Object,0x28); FIELD(Context_AAV,Ticks,0x34);
struct Manager_AAV { std::uint8_t Pad00[0x18]; void* Registry; std::uint8_t Pad20[0x80]; std::uint8_t Story[8]; };
FIELD(Manager_AAV,Registry,0x18); FIELD(Manager_AAV,Story,0xa0);
struct ObjectArray_AAV { std::uint64_t Capacity; Object_AAV** Data; std::int32_t Count; };
FIELD(ObjectArray_AAV,Data,8); FIELD(ObjectArray_AAV,Count,0x10);
struct PlayerTable_AAV { Player_AAV** First; Player_AAV** Last; };
FIELD(PlayerTable_AAV,First,0); FIELD(PlayerTable_AAV,Last,8);
struct Reward_AAV { std::uint8_t Pad00[0x50]; game_stl::String TypeName; game_stl::String PlayerName; game_stl::String CountText; };
FIELD(Reward_AAV,TypeName,0x50); FIELD(Reward_AAV,PlayerName,0x70); FIELD(Reward_AAV,CountText,0x90);
Player_AAV* Player_AAV_At(std::int32_t id) { return ::players::Native_Index_Lookup<Player_AAV*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),id); }
std::int32_t Player_Count_AAV() { auto* t=::players::Primary_Field<PlayerTable_AAV>();return static_cast<std::int32_t>(t->Last-t->First); }
Manager_AAV* Manager_AAV_Get() { return *engine::modes::Manager_Field<Manager_AAV*,0x38>(); }
void Clear_Owners_AAV(Tree_AAV* tree) { auto* h=tree->Head;::engine::modifiers::Erase_Modifier_Tree(tree,tree,h->Parent);h->Parent=h;h->Left=h;h->Right=h;tree->Count=0; }
void* Component_AAV(Object_AAV* object,std::uint32_t kind) {
    // GameObjectClass slot 2; signature from call site 0x1403f7335:
    // RCX=object, EDX=kind. Other volatile registers are not defined.
    using Fn=void*(*)(void*,std::uint32_t);return reinterpret_cast<Fn>(object->Vtable[2])(object,kind);
}
void Post_AAV(Object_AAV* object,std::uint32_t signal,void* data=nullptr) { auto* bus=engine::signals::Get_Dispatcher();leaf::Dispatch_Optional_Signal_UB(bus,object->Signals,signal,reinterpret_cast<std::uintptr_t>(data)); }
void Reset_Production_AAV(PlanetData_AAV* data) { reimpl::original<bool(*)(void*,void*)>(0x1404bda40)(data,nullptr); }
}

namespace leaf {
void Check_Planetary_Revolt_AAV(void* self,void* planet,std::int32_t kind,std::int32_t owner) {
    if(kind!=4 || owner!=-1) return;
    auto* object=static_cast<Object_AAV*>(planet);
    // Signature from call site 0x1403f98d3: RCX=object, EDX=3,
    // R8D=kind and R9D=owner are still defined entry arguments.
    using Query=void*(*)(void*,std::uint32_t,std::int32_t,std::int32_t);
    if(!reinterpret_cast<Query>(object->Vtable[2])(object,3,kind,owner)) return;
    auto* original_data=object->Planet;
    if(!original_data) return;
    auto* player=Player_AAV_At(object->Owner);
    if(!player || !player->Faction) return;
    auto* faction=player->Faction;
    Remove_All_Contained_AAJ(object->Planet,object);
    Process_Pending_Objects_BU(object->Planet,object);
    auto* data=object->Planet;
    if(data->Count>0) Post_Story_Value_UP(Manager_AAV_Get()->Story,object,1);
    Post_AAV(object,0x26);
    Reset_Production_AAV(data);
    if(void* space=Component_AAV(object,6)) Reevaluate_Space_Production_UU(space,object,0);
    data->PendingOwner=-1;
    if(original_data->Revolt==1 && *engine::simulation::Auto_Resolve_Field<void*,0x10>()) {
        game_stl::WString format;
        Copy_Construct_WString(&format,Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_PLANETARY_REVOLT"));
        wchar_t buffer[512];
        Format_Wide_Counted_IY(buffer,512,format.c_str(),object->Type->DisplayName.c_str());
        game_stl::WString text;
        text.Buffer[0]=0;text.Size=0;text.Capacity=7;
        Assign_Wide_Text_TC(&text,buffer,std::wcslen(buffer));
        auto* color=static_cast<const float*>(Select_Field_By_Current(faction,0));
        Queue_Text_Message_TI(engine::ui::Command_Bar_At<void,0x140b27f60>(),&text,color,1,nullptr);
        game_stl::Tidy(&text);game_stl::Tidy(&format);
    }
    std::int32_t* ids=nullptr;
    std::int32_t count=0,capacity=0;
    auto collect=[&](ObjectArray_AAV* source) {
        if(!source) return;
        for(std::int32_t i=0;i<source->Count;++i) {
            auto* entry=source->Data[i];if(!entry)continue;
            auto id=entry->Owner;
            std::int32_t j=0;while(j<count && ids[j]!=id)++j;
            if(j<count)continue;
            if(count>=capacity) {
                const auto growth=capacity/10<10?10:capacity/10;
                const auto next=static_cast<std::int32_t>(static_cast<std::uint32_t>(capacity)+static_cast<std::uint32_t>(growth));
                auto heap=(*reimpl::at<HANDLE(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
                if(next==0) {
                    if(ids)(*reimpl::at<BOOL(*)(HANDLE,DWORD,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,ids);
                    ids=nullptr;capacity=0;count=0;
                } else {
                    const auto bytes=static_cast<std::uint64_t>(static_cast<std::int64_t>(next))*4;
                    if(ids) ids=static_cast<std::int32_t*>((*reimpl::at<void*(*)(HANDLE,DWORD,void*,SIZE_T)>(reimpl::Import::KERNEL32_HeapReAlloc))(heap,0,ids,bytes));
                    else ids=static_cast<std::int32_t*>((*reimpl::at<void*(*)(HANDLE,DWORD,SIZE_T)>(reimpl::Import::KERNEL32_HeapAlloc))(heap,0,bytes));
                    capacity=static_cast<std::int32_t>(static_cast<std::uint32_t>(next)&0x7fffffff);if(count>=next)count=next;
                }
            }
            ids[count++]=id;
        }
    };
    collect(static_cast<ObjectArray_AAV*>(::statics::Field_Subobject_Or_Null<0xb8, 0xc0>(object)));
    collect(static_cast<ObjectArray_AAV*>(::statics::Field_Subobject_Or_Null<0xb8, 0xd8>(object)));
    for(std::int32_t i=0;i<count;++i) {
        Debug_Printf("Planetary Revolt! Forcing all units belonging to player %d to leave planet %s.\012",ids[i],object->Type->Name.c_str());
        Retreat_Surface_Objects_AAD(Manager_AAV_Get()->Registry,object,ids[i],0);
        Evacuate_Owner_Fleets_AAM(Manager_AAV_Get()->Registry,object,ids[i]);
    }
    Clear_Owners_AAV(&original_data->Owners);
    if(auto* neutral=static_cast<Player_AAV*>(::collision::Find_Flagged_Owner(::players::Primary_Field<void>()))) Update_Planet_Control_AAV(self,object,neutral->Id,1.0f);
    if(ids) { auto heap=(*reimpl::at<HANDLE(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();(*reimpl::at<BOOL(*)(HANDLE,DWORD,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,ids); }
}
REIMPL_REPLACE(0x1403f98a0,leaf::Check_Planetary_Revolt_AAV);

void Update_Planet_Control_AAV(void* self,void* planet,std::int32_t owner,float control) {
    auto* object=static_cast<Object_AAV*>(planet);auto* data=object->Planet;if(!data)return;
    auto* context=static_cast<Context_AAV*>(self);
    bool initialized=false;
    auto notify=[&] { for(std::int32_t i=0;i<Player_Count_AAV();++i)if(auto* p=Player_AAV_At(i))Notify_Owner_Visibility_VR(object,p); };
    if(!data->Initialized) { data->Control.Value=control;data->Initialized=1;data->Control.Owner=owner;notify();initialized=true; }
    bool falling=owner!=data->Control.Owner || control<data->Control.Value;
    Interpolator_AAV previous;
    Copy_Object_Key_Owner_XR(&previous,&data->Control);
    if(control!=data->Control.LastValue || owner!=static_cast<std::int32_t>(data->Control.LastOwner)) {
        const auto old=static_cast<std::int32_t>(data->Control.LastOwner);
        std::memcpy(&data->Control.LastValue,&control,4);data->Control.LastOwner=static_cast<std::uint32_t>(owner);
        std::int32_t key=-1;
        if(!falling)if(auto* player=Player_AAV_At(data->Control.Owner)) {
            const float loss=leaf::Value_If_Kind_Equals_Owner_BA(object->Type,player->Faction)**engine::config::Game_Constants_Field<float,0x574>();
            const float gain=leaf::Value_If_Kind_Differs_From_Owner_BA(object->Type,player->Faction)**engine::config::Game_Constants_Field<float,0x578>();
            alignas(8) std::uint8_t source[0x20];
            Key_Init_From_Source(source,object,~std::uint64_t{0},0);
            if(loss>0.0f || gain>0.0f) {
                float modifier=loss>0.0f?1.0f-loss:gain+1.0f;
                game_stl::String name;leaf::Copy_String_Construct(&name,&object->Type->ModifierName);
                std::uint32_t bits;std::memcpy(&bits,&modifier,4);
                Set_Keyed_Modifier_UA(&data->Control.Modifiers,&bits,&key,source,name.c_str(),-1.0f);
                game_stl::Tidy(&name);
            } else {
                struct Modifier { std::uint64_t Leading[2]; std::uint8_t Key[0x20]; };
                static_assert(sizeof(Modifier)==0x30);FIELD(Modifier,Key,0x10);
                auto* values=static_cast<game_stl::Vector<Modifier>*>(Tree_Vector_Value_TA(&data->Control.Modifiers,&key));
                auto* current=values->First;
                while(current!=values->Last) {
                    if(leaf_h::Record_Key_Equal_Raw(current->Key,source)) {
                        for(auto* next=current+1;next!=values->Last;++next)std::memcpy(next-1,next,sizeof(Modifier));
                        Clear_Object_Key_Record((values->Last-1)->Key);--values->Last;
                    } else ++current;
                }
            }
            Clear_Object_Key_Record(source);
        }
        if(owner!=old) { data->Control.Owner=owner;data->Control.Value=0;notify(); }
    }
    if(!falling || !engine::calculation::Planet_Control_Value(data))Advance_Modified_Interpolator_NJ(&data->Control,context->Ticks);
    if(previous.Value>=1.0f && data->Control.Value<1.0f && object->SpaceKind!=-1)if(void* space=Component_AAV(object,6))for(std::int32_t i=0;i<2;++i)Dispatch_And_Clear_Signal_Group_UQ(space,object,i);
    if(previous.Owner!=data->Control.Owner) {
        using Change=engine::production::Ownership_Change;
        auto* old=Player_AAV_At(previous.Owner);auto* next=Player_AAV_At(data->Control.Owner);
        Change change{engine::production::Ownership_Change_Table(),old->Faction,next->Faction,old,next,object};
        notify();
        Change_Object_Owner_ZH(context->Object,owner,nullptr);
        engine::unrest::Ownership(object);
        Post_AAV(object,0xe,&change);
        game_stl::String narrow;
        const char* name="noone";
        if(next)name=static_cast<game_stl::String*>(Construct_Utf8_From_Wide_BV(&narrow,next->Name.c_str()))->c_str();
        Debug_Printf("%s: now controlled by %s (owner player ID %d)\012.",object->Type->Name.c_str(),name,owner);
        if(next)game_stl::Tidy(&narrow);
        std::uint8_t active=0;
        for(std::int32_t i=0;i<Player_Count_AAV();++i) {
            if(auto* p=Player_AAV_At(i)) {
                const std::uint32_t modes[]={0,1,4,5,9};
                for(auto mode:modes) { active=::leaf::Lookup_Through_Inner_Value(engine::modes::Manager_Field<void,0x0>(),mode,p->Id);if(active)break; }
                if(active==1)break;
            }
        }
        if(!active)::leaf_fx::Post_Political_Control_Story_Entry(Manager_AAV_Get()->Story,object,static_cast<std::int32_t>(data->Control.Value));
        for(std::int32_t i=0;i<Player_Count_AAV();++i)if(auto* p=Player_AAV_At(i))Update_Query_Time_PJ(p);
        ::leaf_fx::Post_Planet_Conquered_Story_Entry(Manager_AAV_Get()->Story,object);
        if (next && old->Faction != next->Faction && !next->Faction->Neutral)
            engine::hyper_jump::On_Conquest(object, next->Id);
        std::int32_t bonus=-1;
        if(!data->Hidden && next && next->Faction->Human==1 && !statics::Contains_Pointer<0x298,0x2a0>(next,context->Object->Type)) {
            Add_Unique_Pointer_290(next,context->Object->Type);
            bonus=context->Object->Type->CaptureCredits;
            Player_Add_Credits_NF(next,static_cast<float>(bonus),1);
            if(next->Id==Current_Pointer_Field_4C(::players::Primary_Field<void>()))if(auto* sound=*audio::Audio_Constants_Field<void*,0x58>())Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0.0f,0,0);
        }
        if(*engine::simulation::Auto_Resolve_Field<void*,0x10>()) {
            using Translate=const game_stl::WString*(*)(void*);
            auto translate=*engine::simulation::Auto_Resolve_Field<Translate,0x8>();
            const auto* old_name=translate?translate(&old->Name):&old->Name;
            game_stl::WString old_text;Copy_Construct_WString(&old_text,old_name);
            translate=*engine::simulation::Auto_Resolve_Field<Translate,0x8>();
            const auto* new_name=translate?translate(&next->Name):&next->Name;
            game_stl::WString new_text;Copy_Construct_WString(&new_text,new_name);
            wchar_t buffer[1048];
            const bool with_bonus=bonus!=-1 && next==Current_Pointer(::players::Primary_Field<void>());
            auto* format=static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),(with_bonus?"TEXT_PLANET_CHANGED_HANDS_BONUS":"TEXT_PLANET_CHANGED_HANDS")));
            if(with_bonus)Format_Wide_Counted_IY(buffer,1024,format->c_str(),context->Object->Type->DisplayName.c_str(),old_text.c_str(),new_text.c_str(),bonus);
            else Format_Wide_Counted_IY(buffer,1024,format->c_str(),context->Object->Type->DisplayName.c_str(),old_text.c_str(),new_text.c_str());
            game_stl::WString text;text.Buffer[0]=0;text.Size=0;text.Capacity=7;
            Assign_Wide_Text_TC(&text,buffer,std::wcslen(buffer));
            float color[4];
            engine::graphics::Color_Constructor<float*(*)(void*,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t)>(color,255,24,39,255);
            Queue_Text_Message_TI(engine::ui::Command_Bar_At<void,0x140b27f60>(),&text,color,0,nullptr);

            game_stl::Tidy(&text);game_stl::Tidy(&new_text);game_stl::Tidy(&old_text);
        }
        auto* local=static_cast<Player_AAV*>(Current_Pointer(::players::Primary_Field<void>()))->Faction;
        void* sound=nullptr;
        if(next && next->Id==Current_Pointer_Field_4C(::players::Primary_Field<void>()))sound=local->GainedSound;
        else if(old && old->Id==Current_Pointer_Field_4C(::players::Primary_Field<void>()) && next && next->Faction->Human==1)sound=local->LostSound;
        if(sound)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0.0f,0,0);
        // Both directions use the same ten-second campaign timer (0x140805898).
        constexpr float corruption_delay=10.0f;
        const auto old_corrupt=old?old->Faction->Corrupt:0;
        if(next && next->Faction->Corrupt==1) {
            if(!old_corrupt && !data->Timer) { reimpl::original<void(*)(void*)>(0x1404b6c50)(data);if(data->Corruption==-1)Try_Begin_Scaled_Counter(data,corruption_delay,3); }
        } else if((!next || !next->Faction->Corrupt) && old_corrupt==1) {
            reimpl::original<void(*)(void*)>(0x1404b6c50)(data);if(data->Corruption!=-1)Start_Scaled_Timer(data,corruption_delay);
        }
        if(data->TargetOwner==owner)if(auto* target=context->Object->Planet) {target->TargetOwner=-1;for(auto& v:target->TargetValues)v=0;target->TargetFlag=0;target->TargetA=0;target->TargetB=0;}
    }
    if(initialized) {
        auto* owner_player=Player_AAV_At(object->Owner);auto* faction=owner_player?owner_player->Faction:nullptr;
        if(faction->Corrupt==1) {
            data->Corruption=3;Update_Planet_Corruption_Links_AAH(self,object,data);
            owner_player=Player_AAV_At(object->Owner);
            if(object->Planet) {
                for(std::int32_t i=0;i<Player_Count_AAV();++i)if(auto* p=Player_AAV_At(i))if(p->Faction)if(auto* value=behaviors::Faction_Planet_Reward(p->Faction,3))Add_Unique_Pair_KQ(p,object->Id,value);
                if(owner_player) {
                    const auto credits=behaviors::Planet_Credit_Reward(object->Type,3);
                    if(credits>0)Player_Add_Credits_NF(owner_player,credits,0);
                    if(auto* value=statics::Value_For_Id_Of_Three<0x25f0,0x2790,0x2930>(reinterpret_cast<const std::uint8_t*>(object->Type),3))Add_Unique_Pair_KQ(owner_player,object->Id,value);
                    if(auto* value=statics::Value_For_Id_Of_Three<0x2600,0x27a0,0x2940>(reinterpret_cast<const std::uint8_t*>(object->Type),3))if(static_cast<std::int32_t>(Get_Type_Cost_VS(value,nullptr))>0)Add_Unique_Owner_Entry_BZ(owner_player,value);
                }
                if(object->Effects) {
                    struct Effects { std::uint64_t Header;std::uint8_t Member[8]; };FIELD(Effects,Member,8);
                    Dispatch_Effect_Event_US(static_cast<Effects*>(object->Effects)->Member,object,0xffffffff,3);
                }
                Check_Planetary_Revolt_AAV(self,object,-1,3);
            }
        }
    }
    leaf::Reset_Map_Pair_JL(&previous);
}
REIMPL_REPLACE(0x1403fb040,leaf::Update_Planet_Control_AAV);

void Reset_Planet_Control_AAV(void* self,void* planet,std::int32_t owner) {
    auto* object=static_cast<Object_AAV*>(planet);if(!object->Planet)return;
    Clear_Owners_AAV(&object->Planet->Owners);
    Update_Planet_Control_AAV(self,object,owner,1.0f);
}
REIMPL_REPLACE(0x1403f8060,leaf::Reset_Planet_Control_AAV);
bool Change_Planet_Faction_AAV(void* self,void* planet,void* faction) {
    auto* object=static_cast<Object_AAV*>(planet);auto* old=Player_AAV_At(object->Owner);
    if((old?old->Faction:nullptr)==faction)return false;
    auto* data=object->Planet;
    Remove_All_Contained_AAJ(data,object);
    auto* current=object->Planet;
    if(current->Count>0)Post_Story_Value_UP(Manager_AAV_Get()->Story,object,1);
    Post_AAV(object,0x26);Reset_Production_AAV(current);
    if(void* space=Component_AAV(object,6))Reevaluate_Space_Production_UU(space,object,0);
    current->PendingOwner=-1;
    auto* local=static_cast<Player_AAV*>(Current_Pointer(::players::Primary_Field<void>()));
    if(object->Owner!=local->Id) { Destroy_Filtered_Objects_ZX(data,faction,1);Remove_Objects_Except_Faction_ZV(data,faction,1); }
    else { Evacuate_Owner_Fleets_AAM(Manager_AAV_Get()->Registry,object,object->Owner);Retreat_Surface_Objects_AAD(Manager_AAV_Get()->Registry,object,object->Owner,0); }
    Clear_Owners_AAV(&data->Owners);
    if(auto* player=reimpl::original<Player_AAV*(*)(void*,void*)>(0x140294d30)(::players::Primary_Field<void>(),faction))Update_Planet_Control_AAV(self,object,player->Id,1.0f);
    return true;
}
REIMPL_REPLACE(0x1403f7280,leaf::Change_Planet_Faction_AAV);
void Reward_Change_Owner_AAV(void* self) {
    auto* reward=static_cast<Reward_AAV*>(self);
    if(!reward->TypeName.Size || !reward->PlayerName.Size)return;
    auto* faction=Find_Named_Element_Entry((&engine::factions::Primary()),&reward->PlayerName);if(!faction)return;
    auto* player=reimpl::original<Player_AAV*(*)(void*,void*)>(0x140294d30)(::players::Primary_Field<void>(),faction);if(!player)return;
    auto* type=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),reward->TypeName.c_str());
    auto* objects=static_cast<ObjectArray_AAV*>(Collect_Objects_Of_Type_BQ(Manager_AAV_Get()->Registry,type,nullptr));
    auto count=objects->Count<1?objects->Count:1;
    if(reward->CountText.Size) {const auto requested=foundation::Parse_Integer(reward->CountText.c_str());count=objects->Count;if(requested)count=count<requested?count:requested;}
    for(std::int32_t i=0;i<count;++i) {
        auto* object=objects->Data[i];
        if(object->PlanetKind!=-1) {
            if(void* component=Component_AAV(object,3)) { Obliterate_Player_Planet_Assets_AAM(component,object,Player_AAV_At(object->Owner));Reset_Planet_Control_AAV(component,object,player->Id); }
        } else Change_Object_Owner_ZH(object,player->Id,nullptr);
        Story_Log_Printf_NL("STORY REWARD - Changing owner of unit %s to %s\015\012",reward->TypeName.c_str(),reward->PlayerName.c_str());
    }
}
REIMPL_REPLACE(0x14045eae0,leaf::Reward_Change_Owner_AAV);
std::uintptr_t Reward_Change_Faction_AAV(void* self) {
    auto* reward=static_cast<Reward_AAV*>(self);
    if(!reward->TypeName.Size || !reward->PlayerName.Size)return Story_Log_Printf_NL("STORY REWARD - ERROR!  Planet faction failed due to incomplete parameters.\015\012");
    auto* type=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),reward->TypeName.c_str());
    if(!type)return Story_Log_Printf_NL("STORY REWARD - ERROR!  Planet faction failed due to invalid planet %s.\015\012",reward->TypeName.c_str());
    auto* objects=static_cast<ObjectArray_AAV*>(Collect_Objects_Of_Type_BQ(Manager_AAV_Get()->Registry,type,nullptr));
    if(!objects->Count)return Story_Log_Printf_NL("STORY REWARD - ERROR!  Planet faction failed due to non-existant planet %s.\015\012",reward->TypeName.c_str());
    game_stl::String name;game_stl::Construct_Empty(&name);
    leaf::Assign_String_TA(&name,reward->PlayerName.c_str(),std::strlen(reward->PlayerName.c_str()));
    auto* faction=Find_Named_Element_Entry((&engine::factions::Primary()),&name);game_stl::Tidy(&name);
    if(!faction)return Story_Log_Printf_NL("STORY REWARD - ERROR!  Planet faction failed due to invalid faction %s.\015\012",reward->PlayerName.c_str());
    auto* object=objects->Data[0];void* component=Component_AAV(object,3);
    Change_Planet_Faction_AAV(component,object,faction);
    return Story_Log_Printf_NL("STORY REWARD - Changing planet %s to faction %s\015\012",reward->TypeName.c_str(),reward->PlayerName.c_str());
}
REIMPL_REPLACE(0x140460e70,leaf::Reward_Change_Faction_AAV);
} // namespace leaf
