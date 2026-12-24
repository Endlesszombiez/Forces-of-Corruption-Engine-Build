#include "game/application/development_session.hpp"
#include <cstdio>
#include "game/modes/space_entry_formations.hpp"
#include "game/events/fleet_runtime.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/gameobject/batch_operation.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/maps/catalog.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/production/construction_record.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/ai/the_ai.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/modal_state.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/modes/resources.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/foundation/integer_parsing.hpp"
#include "game/foundation/string_case.hpp"
// Recovered leaf_aax routines; field layouts and ABI are taken from the
// assigned original disassembly. See REPORT.txt for entry points.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/collision/collision_common.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/leaf/leaf_af/leaf_api_af.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_aar/leaf_api_aar.hpp"
#include "game/leaf/leaf_in/leaf_api_in.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_aax/leaf_api_aax.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include "game/core/debug.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_uh/leaf_api_uh.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include "game/leaf/leaf_ni/leaf_api_ni.hpp"
#include "game/leaf/leaf_aad/leaf_api_aad.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/leaf/leaf_zj/leaf_api_zj.hpp"
#include "game/leaf/leaf_aal/leaf_api_aal.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aam/leaf_api_aam.hpp"
#include "game/leaf/leaf_jq/leaf_api_jq.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_bf/leaf_api_bf.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_oa/leaf_api_oa.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_ye/leaf_api_ye.hpp"
#include "game/leaf/leaf_zo/leaf_api_zo.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/leaf/leaf_yp/leaf_api_yp.hpp"
#include "game/leaf/leaf_za/leaf_api_za.hpp"
#include "game/leaf/leaf_zb/leaf_api_zb.hpp"
#include "game/leaf/leaf_qb/leaf_api_qb.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_rs/leaf_api_rs.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_vl/leaf_api_vl.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/statics/singletons.hpp"
#include "game/gameobject/go_b/go_b.hpp"
namespace {
// Original name unknown. 0x140360d70 reads the progress callback at +0x200.
struct Load_Progress_Owner_AAX {
    std::uint8_t Padding[0x200];
    void (*Progress)(float);
};
static_assert(offsetof(Load_Progress_Owner_AAX, Progress) == 0x200);
} // namespace

namespace leaf {
void Invoke_Load_Progress_Callback_AAX(void* self, float value) {
    auto callback = static_cast<Load_Progress_Owner_AAX*>(self)->Progress;
    // Assignment ruling: XMM1 is moved into XMM0; RCX is not a callback argument.
    if (callback) callback(value);
}
REIMPL_REPLACE(0x140360d70, leaf::Invoke_Load_Progress_Callback_AAX);
} // namespace leaf

namespace {
using String_AAX = game_stl::String;
struct Planet_Data_AAX {
    std::uint8_t Pad0[0x130];
    std::int32_t Land_Level;
    std::uint8_t Pad134[0x14];
    std::int32_t Space_Level;
    std::uint8_t Pad14c[0x94];
    String_AAX Map;
    std::uint8_t Pad200[0xc8];
    std::uint8_t Spawn_Garrison;
};
static_assert(offsetof(Planet_Data_AAX,Land_Level)==0x130);
static_assert(offsetof(Planet_Data_AAX,Space_Level)==0x148);
static_assert(offsetof(Planet_Data_AAX,Map)==0x1e0);
static_assert(offsetof(Planet_Data_AAX,Spawn_Garrison)==0x2c8);
struct Object_Type_AAX {
    std::uint8_t Pad0[0x618];
    std::int32_t Mode;
    std::uint8_t Pad61c[0x54];
    String_AAX Space_Map;
    String_AAX Land_Map;
    std::uint8_t Pad6b0[0x198];
    String_AAX Terrain;
    std::uint8_t Pad868[0x4b8];
    void* Garrison;
    std::int32_t Garrison_Count;
};
static_assert(offsetof(Object_Type_AAX,Mode)==0x618);
static_assert(offsetof(Object_Type_AAX,Space_Map)==0x670);
static_assert(offsetof(Object_Type_AAX,Land_Map)==0x690);
static_assert(offsetof(Object_Type_AAX,Terrain)==0x848);
static_assert(offsetof(Object_Type_AAX,Garrison)==0xd20);
static_assert(offsetof(Object_Type_AAX,Garrison_Count)==0xd28);
struct Map_Object_AAX {
    void** Vtable;
    std::uint8_t Pad8[0x4c];
    std::int32_t Removal_Id;
    std::uint8_t Pad58[0x20];
    float Position[3];
    float Orientation[3];
    std::uint8_t Pad90[0x28];
    Planet_Data_AAX* Planet;
    std::uint8_t Padc0[0x1d8];
    Object_Type_AAX* Type;
};
static_assert(offsetof(Map_Object_AAX,Removal_Id)==0x54);
static_assert(offsetof(Map_Object_AAX,Position)==0x78);
static_assert(offsetof(Map_Object_AAX,Orientation)==0x84);
static_assert(offsetof(Map_Object_AAX,Planet)==0xb8);
static_assert(offsetof(Map_Object_AAX,Type)==0x298);
struct Mode_Registry_AAX;
struct Game_Mode_AAX {
    void** Vtable;
    std::uint8_t Pad8[0x10];
    Mode_Registry_AAX* Registry;
    std::uint8_t Pad20[8];
    void* Events;
    std::uint8_t Pad30[0x70];
    std::uint8_t Subplot[0x160];
    void (*Progress)(float);
    std::uint8_t Pad208[0xc7];
    std::uint8_t Allow_Subplot;
};
static_assert(offsetof(Game_Mode_AAX,Registry)==0x18);
static_assert(offsetof(Game_Mode_AAX,Events)==0x28);
static_assert(offsetof(Game_Mode_AAX,Subplot)==0xa0);
static_assert(offsetof(Game_Mode_AAX,Progress)==0x200);
static_assert(offsetof(Game_Mode_AAX,Allow_Subplot)==0x2cf);
struct Mode_Manager_AAX {
    std::uint8_t Pad0[0x18];
    std::uint32_t Mode_Id;
    std::uint8_t Pad1c[0x1c];
    Game_Mode_AAX* Active;
    std::uint8_t Pad40[8];
    Game_Mode_AAX** Modes;
    std::int32_t Mode_Count;
    std::uint8_t Pad54[0x4c];
    bool (*Load_Map)(String_AAX*,std::int32_t,std::uint64_t,std::uint32_t,std::uint8_t);
    std::uint8_t PadA8[0x13d];
    std::uint8_t Special_Mode;
};
static_assert(offsetof(Mode_Manager_AAX,Mode_Id)==0x18);
static_assert(offsetof(Mode_Manager_AAX,Active)==0x38);
static_assert(offsetof(Mode_Manager_AAX,Modes)==0x48);
static_assert(offsetof(Mode_Manager_AAX,Mode_Count)==0x50);
static_assert(offsetof(Mode_Manager_AAX,Load_Map)==0xa0);
static_assert(offsetof(Mode_Manager_AAX,Special_Mode)==0x1e5);
struct Player_Faction_AAX { String_AAX Name; std::uint8_t Pad20[0xe8]; std::uint8_t Neutral; };
static_assert(offsetof(Player_Faction_AAX,Neutral)==0x108);
struct Player_AAX {
    std::uint8_t Pad0[0x4c]; std::int32_t Id;
    std::uint8_t Pad50[0x18]; Player_Faction_AAX* Faction;
    std::uint8_t Pad70[0x350]; std::uint8_t No_Subplot;
};
static_assert(offsetof(Player_AAX,Id)==0x4c);
static_assert(offsetof(Player_AAX,Faction)==0x68);
static_assert(offsetof(Player_AAX,No_Subplot)==0x3c0);
struct Mode_Record_AAX { std::uint8_t Pad0[4]; std::int32_t Player; std::uint8_t Pad8[0x10]; Mode_Registry_AAX* Registry; };
static_assert(offsetof(Mode_Record_AAX,Player)==4);
static_assert(offsetof(Mode_Record_AAX,Registry)==0x18);
struct Event_Record_AAX {
    std::int32_t Kind;
    std::int32_t Player;
    std::uint64_t Value;
    std::uint32_t Flags;
    std::uint16_t Small_Flags;
    std::uint8_t Padding[2];
    game_stl::Vector<String_AAX> Names;
};
static_assert(offsetof(Event_Record_AAX,Kind)==0);
static_assert(offsetof(Event_Record_AAX,Player)==4);
static_assert(offsetof(Event_Record_AAX,Value)==8);
static_assert(offsetof(Event_Record_AAX,Flags)==0x10);
static_assert(offsetof(Event_Record_AAX,Small_Flags)==0x14);
static_assert(offsetof(Event_Record_AAX,Names)==0x18);
static_assert(sizeof(Event_Record_AAX)==0x30);
struct Garrison_Record_AAX { std::uint64_t Unknown; void* Type; };
static_assert(sizeof(Garrison_Record_AAX)==0x10);

std::int32_t Mode_Kind_AAX(Game_Mode_AAX* mode) {
    // GameModeClass slot 28: GalacticModeClass 0x14017d070,
    // LandModeClass 0x14018ceb0, SpaceModeClass 0x14018cec0 each
    // return an EAX constant and read no other argument registers.
    return reinterpret_cast<std::int32_t(*)(void*)>(mode->Vtable[28])(mode);
}
Player_AAX* Player_By_Id_AAX(std::int32_t id) {
    return static_cast<Player_AAX*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),id));
}
void Destroy_Event_AAX(Event_Record_AAX* event) {
    if(event->Names.First) {
        for(auto* text=event->Names.First;text!=event->Names.Last;++text) leaf::Tidy_String_Member_Entry(text);
        game_stl::Free_Storage(&event->Names);
    }
}
void Post_Event_AAX(Mode_Manager_AAX* manager,Event_Record_AAX* event) {
    if(manager->Active) leaf::Append_Element48_Or_Grow_Entry(manager->Active->Events,reinterpret_cast<std::uintptr_t>(event));
}
void Post_Simple_Event_AAX(Mode_Manager_AAX* manager,std::int32_t kind,std::int32_t player) {
    Event_Record_AAX event;
    event.Kind=kind; event.Player=player; event.Value=210;
    event.Flags=0; event.Small_Flags=0; event.Names={nullptr,nullptr,nullptr};
    Post_Event_AAX(manager,&event);
    Destroy_Event_AAX(&event);
}
// Same allocation strategy as the inlined two-string concatenation, including
// the minimum heap capacity 22 (ordinary assign would choose a different size).
void Concatenate_Map_AAX(String_AAX* output,const char* first,std::uint64_t first_size,const char* last,std::uint64_t last_size) {
    if(0x7fffffffffffffffULL-first_size<last_size) leaf::Throw_Vector_Too_Long_RW();
    const std::uint64_t count=first_size+last_size;
    String_AAX temporary;
    temporary.Size=count; temporary.Capacity=15;
    char* data=temporary.Buffer;
    if(count>15) {
        temporary.Capacity=count|15;
        if(temporary.Capacity>0x7fffffffffffffffULL) temporary.Capacity=0x7fffffffffffffffULL;
        else if(temporary.Capacity<22) temporary.Capacity=22;
        temporary.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(temporary.Capacity+1));
        data=temporary.Pointer;
    }
    std::memmove(data,first,static_cast<std::size_t>(first_size));
    std::memmove(data+first_size,last,static_cast<std::size_t>(last_size));
    data[count]=0;
    leaf::Move_Assign_String_KX_Entry(output,&temporary);
    game_stl::Tidy(&temporary);
}
} // namespace

namespace leaf {
bool Load_Tactical_Map_AAX(void* self,std::int32_t kind,void* planet_object,std::uint32_t player_id,const char* override_name,std::uint8_t load_flag) {
    auto* manager=static_cast<Mode_Manager_AAX*>(self);
    auto* object=static_cast<Map_Object_AAX*>(planet_object);
    if(!object || !manager->Load_Map || !object->Planet) return false;
    String_AAX map;
    Copy_String_Construct(&map,&object->Planet->Map);
    auto finish=[&](bool result) { game_stl::Tidy(&map); return result; };
    auto* terrain=&object->Type->Terrain;
    if(!terrain) return finish(false);
    const char* const terrain_names[]{"TEMPERATE","ARCTIC","DESERT","FOREST","SWAMP","VOLCANIC","URBAN","SPACE"};
    std::int32_t terrain_id=-1;
    for(std::int32_t i=0;i<8;++i) if(foundation::Compare_Case_Insensitive(terrain->c_str(),terrain_names[i])==0) terrain_id=i;
    if(terrain_id==-1) return finish(false);
    Player_AAX* player=nullptr;
    std::uint32_t faction_id=0xffffffff;
    if(player_id!=0xffffffff) {
        player=Player_By_Id_AAX(static_cast<std::int32_t>(player_id));
        const char* const faction_names[]{"Rebel","Empire","Pirates","Underworld","Hutts"};
        const std::uint32_t faction_ids[]{0,1,2,4,5};
        faction_id=0;
        for(std::size_t i=0;i<5;++i) {
            if(foundation::Compare_Case_Insensitive(faction_names[i],player->Faction->Name.c_str())==0) { faction_id=faction_ids[i]; break; }
        }
    }
    auto* planet=object->Planet;
    std::int32_t level=kind==1?planet->Land_Level:planet->Space_Level;
    bool spawn_garrison=false;
    String_AAX saved;
    game_stl::Construct_Empty(&saved);
    auto* specific=kind==1?&object->Type->Land_Map:&object->Type->Space_Map;
    const bool has_specific=(kind==1 || kind==2) && specific->Size!=0;
    static constexpr char map_root[]="Data\\Art\\Maps\\";
    if(has_specific) {
        Assign_String_TA(&map,map_root,sizeof(map_root)-1);
        Concatenate_Map_AAX(&map,map.c_str(),map.Size,specific->c_str(),specific->Size);
        if(kind==2) spawn_garrison=planet->Spawn_Garrison!=0;
    } else {
        auto* selected=static_cast<String_AAX*>(Select_Filtered_Record_UH(engine::maps::Get(),kind==2?3:2,static_cast<std::uint32_t>(terrain_id),static_cast<std::int32_t>(faction_id),level,2,&map,nullptr,0,0,0));
        if(selected!=&map) Assign_String_TA(&map,selected->c_str(),selected->Size);
        if(&planet->Map!=&map) Assign_String_TA(&planet->Map,map.c_str(),map.Size);
    }
    if(kind==1 || kind==2) {
        auto* global=engine::tutorial::Field<String_AAX>(kind==1?0x100:0xe0);
        Assign_String_TA(&saved,global->c_str(),global->Size);
        Resize_String_UA(global,0,0);
        if(saved.Size) {
            Concatenate_Map_AAX(&map,map_root,sizeof(map_root)-1,saved.c_str(),saved.Size);
            auto* selected_index=engine::tutorial::Field<std::int32_t>(0x218);
            if(*selected_index!=-1) *selected_index=-1;
        }
    }
    if(override_name) {
        String_AAX supplied;
        game_stl::Construct_Empty(&supplied);
        Assign_String_TA(&supplied,override_name,std::strlen(override_name));
        Concatenate_Map_AAX(&map,map_root,sizeof(map_root)-1,supplied.c_str(),supplied.Size);
        game_stl::Tidy(&supplied);
    }
    if(map.Size==0) {
        if(kind==1) Assign_String_TA(&map,"Data\\Art\\Maps\\_Desert_L5_01.ted",31);
        else if(kind==2) {
            foundation::Compare_Case_Insensitive(player->Faction->Name.c_str(),"Pirates");
            Assign_String_TA(&map,"Data\\Art\\Maps\\_Space_Temperate1.ted",35);
        }
    }
    Debug_Printf("Loading map %s for level %d base\012",map.c_str(),level);
    if(!map.Size) { game_stl::Tidy(&saved); return finish(false); }
    Reset_Interface_Resources_WL(engine::ui::Command_Bar_At<void,0x140b27f60>());
    *engine::tutorial::Field<void*>(0xd8)=object;
    // Signature from call site 0x140290919: RCX string, EDX level, R8 owner,
    // R9 mode, byte stack flag; AL is tested. No receiver is passed.
    const bool loaded=manager->Load_Map(&map,level,manager->Special_Mode==1?~std::uint64_t{0}:player_id,manager->Special_Mode==1?3:manager->Mode_Id,load_flag);
    if(loaded && manager->Active) {
        // Cross-group callee reads RCX only; all result registers are ignored.
        reimpl::original<void(*)(void*)>(0x1402a1eb0)(manager->Active->Registry);
        Invoke_Load_Progress_Callback_AAX(manager->Active,0.75f);
        Recompute_Mode_Modifier_NI(manager->Active);
        auto* active=*engine::modes::Manager_Field<Game_Mode_AAX*,0x38>();
        Refresh_Capture_Owners_AAD(active->Registry);
        active=*engine::modes::Manager_Field<Game_Mode_AAX*,0x38>();
        Set_View_Position_TA(active->Registry,0,0,0);
        Invoke_Load_Progress_Callback_AAX(manager->Active,0.9f);
    }
    Apply_Type_Fractions_UC(planet);
    for(std::int32_t i=0;i<*::players::Primary_Field<std::int32_t, 0x28>();++i) {
        auto* owner=(*::players::Primary_Field<Player_AAX**, 0x20>())[i];
        if(!owner || (owner->Faction && owner->Faction->Neutral)) continue;
        Event_Record_AAX first;
        first.Kind=11; first.Player=owner->Id; first.Value=210; first.Flags=0; first.Small_Flags=0; first.Names={nullptr,nullptr,nullptr};
        Post_Event_AAX(manager,&first);
        Event_Record_AAX second;
        second.Kind=12; second.Player=owner->Id; second.Value=0; second.Flags=0; second.Small_Flags=0; second.Names={nullptr,nullptr,nullptr};
        Post_Event_AAX(manager,&second);
        for(std::int32_t mode_index=0;mode_index<manager->Mode_Count;++mode_index) {
            auto* mode=manager->Modes[mode_index];
            if(Mode_Kind_AAX(mode)!=0) continue;
            if(mode) {
                auto* source=reimpl::original<Event_Record_AAX*(*)(void*,std::uint32_t,std::int32_t)>(0x140342d10)(mode->Events,8,owner->Id);
                if(source) {
                    Event_Record_AAX third;
                    third.Kind=17; third.Player=owner->Id; third.Value=210; third.Flags=0; third.Small_Flags=0; third.Names={nullptr,nullptr,nullptr};
                    if(&third.Names!=&source->Names) Assign_String_Range_TZ(&third.Names,source->Names.First,source->Names.Last);
                    Post_Event_AAX(manager,&third);
                    Destroy_Event_AAX(&third);
                }
            }
            break;
        }
        if(*engine::config::Game_Constants_Field<std::uint8_t,0x11e6d>() && Mode_Kind_AAX(manager->Active)==1) {
            Post_Simple_Event_AAX(manager,13,owner->Id);
            auto* record=static_cast<Mode_Record_AAX*>(Next_Mode_Record_PA(manager));
            if(record && record->Player!=-1) {
                record=static_cast<Mode_Record_AAX*>(Next_Mode_Record_PA(manager));
                if((record?record->Player:-1)==owner->Id) Post_Simple_Event_AAX(manager,14,owner->Id);
            }
        } else if(*engine::config::Game_Constants_Field<std::uint8_t,0x11e6e>() && Mode_Kind_AAX(manager->Active)==2) {
            auto* record=static_cast<Mode_Record_AAX*>(Next_Mode_Record_PA(manager));
            if(record && record->Player!=-1) {
                record=static_cast<Mode_Record_AAX*>(Next_Mode_Record_PA(manager));
                if((record?record->Player:-1)==owner->Id) Post_Simple_Event_AAX(manager,15,owner->Id);
            }
        }
        Destroy_Event_AAX(&second);
        Destroy_Event_AAX(&first);
    }
    if(spawn_garrison) {
        struct Search_Position { std::uint64_t XY; std::uint32_t Z; } search;
        search.XY=0; search.Z=0;
        auto* active=*engine::modes::Manager_Field<Game_Mode_AAX*,0x38>();
        auto* garrison_object=reimpl::original<Map_Object_AAX*(*)(void*,const void*,std::uint32_t,std::uintptr_t)>(0x1402a8b50)(active->Registry,&search,100,0);
        if(garrison_object) {
            float position[3],orientation[3];
            std::memcpy(position,garrison_object->Position,sizeof position);
            std::memcpy(orientation,garrison_object->Orientation,sizeof orientation);
            auto* type=garrison_object->Type;
            for(std::int32_t i=0;i<type->Garrison_Count;++i) {
                auto* entry=static_cast<Garrison_Record_AAX*>(type->Garrison)+i;
                if(entry->Type) {
                    auto* neutral=static_cast<Player_AAX*>(collision::Find_Flagged_Owner(::players::Primary_Field<void>()));
                    active=*engine::modes::Manager_Field<Game_Mode_AAX*,0x38>();
                    Create_Object_ZI(active->Registry,entry->Type,neutral->Id,position,orientation,1,0);
                }
            }
            garrison_object->Removal_Id=-1;
            active=*engine::modes::Manager_Field<Game_Mode_AAX*,0x38>();
            Queue_Object_Removal_ZJ(active->Registry,garrison_object);
        }
    }
    if(manager->Active) {
        Invoke_Load_Progress_Callback_AAX(manager->Active,1.0f);
        manager->Active->Progress=nullptr;
        const auto allow=*engine::tutorial::Field<std::uint8_t>(0x1f4);
        auto* current=static_cast<Player_AAX*>(Current_Pointer(::players::Primary_Field<void>()));
        const std::uint8_t enable=current->No_Subplot==0?allow:0;
        manager->Active->Allow_Subplot=enable;
        auto* mode=manager->Active;
        auto* record=static_cast<Mode_Record_AAX*>(leaf_c::Item_After_Match(reinterpret_cast<leaf_c::PointerArrayOwner*>(manager),mode));
        struct Registry_Mode {std::uint8_t Padding[0x618];std::int32_t Mode;};
        static_assert(offsetof(Registry_Mode,Mode)==0x618);
        if(record && reinterpret_cast<Registry_Mode*>(record->Registry)->Mode!=9 && enable) Create_Sandbox_Subplot_AAL(mode->Subplot,player);
        *engine::tutorial::Field<std::uint8_t>(0x1f4)=1;
    }
    game_stl::Tidy(&saved);
    return finish(true);
}
REIMPL_REPLACE(0x14028fda0, leaf::Load_Tactical_Map_AAX);
} // namespace leaf

namespace {
// Snapshot layout copied by 0x14028f590 from the manager's +0xf0 pending battle.
using Pending_Battle_AAX=engine::modes::Mode_Request;
static_assert(offsetof(Pending_Battle_AAX,Active)==0);
static_assert(offsetof(Pending_Battle_AAX,Kind)==4);
static_assert(offsetof(Pending_Battle_AAX,Attacker)==8);
static_assert(offsetof(Pending_Battle_AAX,Planet_Id)==0xc);
static_assert(offsetof(Pending_Battle_AAX,Map)==0x10);
static_assert(offsetof(Pending_Battle_AAX,Defender)==0x30);
static_assert(offsetof(Pending_Battle_AAX,Preferred)==0x50);
static_assert(offsetof(Pending_Battle_AAX,Override)==0x58);
static_assert(offsetof(Pending_Battle_AAX,Persistent)==0x78);
static_assert(offsetof(Pending_Battle_AAX,Camera_Mode)==0x7c);
static_assert(offsetof(Pending_Battle_AAX,Cinematic)==0x80);
static_assert(offsetof(Pending_Battle_AAX,Alternate)==0x81);
static_assert(offsetof(Pending_Battle_AAX,Campaign_Id)==0x84);
static_assert(offsetof(Pending_Battle_AAX,Started)==0x88);
static_assert(offsetof(Pending_Battle_AAX,Ready)==0x89);
static_assert(offsetof(Pending_Battle_AAX,Pathfinder)==0x8a);
struct Battle_Request_AAX {
    std::int32_t Kind;
    std::uint8_t Pad4[4];
    Map_Object_AAX* Planet;
    std::int32_t Defender;
    std::uint8_t Pad14[4];
    String_AAX Name;
};
static_assert(offsetof(Battle_Request_AAX,Kind)==0);
static_assert(offsetof(Battle_Request_AAX,Planet)==8);
static_assert(offsetof(Battle_Request_AAX,Defender)==0x10);
static_assert(offsetof(Battle_Request_AAX,Name)==0x18);
struct Battle_Manager_AAX {
    std::uint8_t Pad0[0x24];
    float Start_Time;
    std::uint8_t Pad28[4];
    std::int32_t Battle_Count;
    std::int32_t Camera_Mode;
    std::uint8_t Cinematic;
    std::uint8_t Pad35[3];
    Game_Mode_AAX* Active;
    std::uint8_t Pad40[0x68];
    void (*Queue_Battle)(Battle_Request_AAX*);
    std::uint8_t Padb0[0x40];
    Pending_Battle_AAX Pending;
    std::uint8_t Pad180[0x63];
    std::uint8_t Battle_Flag;
};
static_assert(offsetof(Battle_Manager_AAX,Start_Time)==0x24);
static_assert(offsetof(Battle_Manager_AAX,Battle_Count)==0x2c);
static_assert(offsetof(Battle_Manager_AAX,Camera_Mode)==0x30);
static_assert(offsetof(Battle_Manager_AAX,Cinematic)==0x34);
static_assert(offsetof(Battle_Manager_AAX,Active)==0x38);
static_assert(offsetof(Battle_Manager_AAX,Queue_Battle)==0xa8);
static_assert(offsetof(Battle_Manager_AAX,Pending)==0xf0);
static_assert(offsetof(Battle_Manager_AAX,Battle_Flag)==0x1e3);
struct Registry_Battle_AAX {
    std::uint8_t Pad0[0x618];
    std::int32_t Mode;
    std::int32_t Campaign_Id;
};
static_assert(offsetof(Registry_Battle_AAX,Mode)==0x618);
static_assert(offsetof(Registry_Battle_AAX,Campaign_Id)==0x61c);
struct Battle_Player_AAX { std::uint8_t Pad0[0x62]; std::uint8_t Human; };
static_assert(offsetof(Battle_Player_AAX,Human)==0x62);
struct Planet_Id_AAX { std::uint8_t Pad0[0x50]; std::uint32_t Id; };
static_assert(offsetof(Planet_Id_AAX,Id)==0x50);
struct Dynamic_Objects_AAX {
    void* Vtable;
    void** Items;
    std::int32_t Count;
    std::uint32_t Capacity;
};
static_assert(offsetof(Dynamic_Objects_AAX,Items)==8);
static_assert(offsetof(Dynamic_Objects_AAX,Count)==0x10);
static_assert(offsetof(Dynamic_Objects_AAX,Capacity)==0x14);
static_assert(sizeof(Dynamic_Objects_AAX)==0x18);
void Free_Dynamic_Objects_AAX(Dynamic_Objects_AAX* vector) {engine::modes::Delete_Object_Pointers(vector,0);}
Mode_Registry_AAX* Active_Registry_AAX() {return (*engine::modes::Manager_Field<Game_Mode_AAX*,0x38>())->Registry;}
} // namespace
namespace leaf {
bool Begin_Ready_Battle_AAX(void* self) {
    auto* manager=static_cast<Battle_Manager_AAX*>(self);
    if(*engine::config::Game_Constants_Field<std::uint8_t,0x118a1>() && manager->Active && manager->Battle_Count>0 && reinterpret_cast<Registry_Battle_AAX*>(manager->Active->Registry)->Mode==0) return false;
    auto* pending=&manager->Pending;
    if(pending->Active && !pending->Started && pending->Ready) {
        reinterpret_cast<Registry_Battle_AAX*>(manager->Active->Registry)->Mode=0;
        if(manager->Battle_Count==0) {
            manager->Start_Time=static_cast<float>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>())/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
            auto* state=engine::ai::Get_The_AI();
            Set_Indexed_Byte_RW(state,0,0);
            auto* child=Find_Child_By_Id(manager,0);
            if(child) {
                // Signature from call site 0x14028f662: RCX child only; result unused.
                reinterpret_cast<void(*)(void*)>((*static_cast<void***>(child))[7])(child);
            }
        }
        const std::int32_t count=static_cast<std::int32_t>(static_cast<std::uint32_t>(manager->Battle_Count)+1);
        manager->Battle_Count=count>0?count:0;
        Begin_Pending_Battle_AAM(manager,static_cast<std::uint32_t>(pending->Planet_Id),pending->Kind==1);
        pending->Started=1;
        *engine::tutorial::Field<std::uint8_t>(0x41)=1;
        return false;
    }
    engine::modes::Request_Copy snapshot(*pending);
    auto& request=snapshot.Value;
    Reset_Record_Strings_Entry(pending);
    if(!request.Active || (static_cast<std::uint32_t>(request.Kind)-1)>1 || request.Attacker==-1 || request.Planet_Id==0x3fffff || request.Map.Size==0) return false;
    auto* planet=static_cast<Map_Object_AAX*>(collision::Find_Object_By_Id(Active_Registry_AAX(),static_cast<std::uint32_t>(request.Planet_Id)));
    if(!planet) return false;
    auto* faction=Find_Named_Element_Entry((&engine::factions::Primary()),&request.Defender);
    Player_AAX* defender=nullptr;
    if(faction) defender=reinterpret_cast<Player_AAX*>(leaf_c::Find_By_Key68(::players::Primary_Field<leaf_c::KeyedArrayOwner>(),faction));
    const auto defender_id=defender?defender->Id:-1;
    reinterpret_cast<Registry_Battle_AAX*>(Active_Registry_AAX())->Campaign_Id=request.Campaign_Id;
    if(request.Override.Size && request.Override.c_str()) Assign_String_TA(engine::tutorial::Field<void>(0x1f8),request.Override.c_str(),std::strlen(request.Override.c_str()));
    else Resize_String_UA(engine::tutorial::Field<void>(0x1f8),0,0);
    Set_Camera_Control_Mode(engine::camera::Motion_Field<void,0x0>(),request.Camera_Mode);
    ::tiny::Set_Byte_Field<0xf>(engine::ui::Modal_State(),request.Cinematic);
    *engine::ui::Modal_Field<std::uint8_t,0x83>()=request.Cinematic==0;
    if(request.Cinematic && request.Camera_Mode!=1) {
        *audio::Primary_Sound_Manager_Field<std::uint8_t,0x80>()=0;
        *audio::Primary_Sound_Manager_Field<std::uint32_t,0x84>()=6;
        *engine::ui::Modal_Field<std::uint8_t,0x10>()=1;
    }
    reimpl::original<void(*)(void*,std::uint8_t)>(0x14044cd50)(engine::ui::Modal_State(),request.Alternate);
    *engine::ui::Modal_Field<std::uint8_t,0x81>()=request.Alternate;
    manager->Camera_Mode=request.Camera_Mode; manager->Cinematic=request.Cinematic; manager->Battle_Flag=0;
    *engine::tutorial::Field<std::uint8_t>(0x41)=1;
    if(request.Kind==2) {
        Initiate_Space_Conflict_YE(Active_Registry_AAX(),planet,request.Attacker,defender_id,request.Map.c_str(),1);
        if(request.Persistent) {
            reinterpret_cast<Registry_Battle_AAX*>(Active_Registry_AAX())->Mode=9;
            Dynamic_Objects_AAX first,second;
            engine::modes::Install_Vector_Table(&first,engine::modes::Vector_Kind::Object_Pointers); first.Items=nullptr; first.Count=0; first.Capacity=0x80000000;
            engine::modes::Install_Vector_Table(&second,engine::modes::Vector_Kind::Object_Pointers); second.Items=nullptr; second.Count=0; second.Capacity=0x80000000;
            Split_Pending_Owner_Objects_KX(Active_Registry_AAX(),&first,&second);
            if(!reinterpret_cast<Battle_Player_AAX*>(defender)->Human) Free_Dynamic_Objects_AAX(&first);
            auto* attacker=Player_By_Id_AAX(request.Attacker);
            if(attacker && !reinterpret_cast<Battle_Player_AAX*>(attacker)->Human) Free_Dynamic_Objects_AAX(&second);
            Collect_Battle_Sides_UB(Active_Registry_AAX(),&first,&second,request.Preferred,request.Pathfinder);
            engine::modes::Install_Vector_Table(&first,engine::modes::Vector_Kind::Object_Pointers);
            Free_Dynamic_Objects_AAX(&first);
            engine::modes::Install_Vector_Table(&second,engine::modes::Vector_Kind::Object_Pointers);
            Free_Dynamic_Objects_AAX(&second);
        } else reimpl::original<void(*)(void*)>(0x1402b6f90)(Active_Registry_AAX());
    } else {
        Initiate_Land_Invasion_ZO(Active_Registry_AAX(),reinterpret_cast<Planet_Id_AAX*>(planet)->Id,events::Pending_Landing_Unit_Ids(),request.Attacker,defender_id,request.Map.c_str(),1);
        Append_Global_Dword_Vector_OA(nullptr,0);
        if(request.Persistent) {
            reinterpret_cast<Registry_Battle_AAX*>(Active_Registry_AAX())->Mode=9;
            Prepare_Persistent_Battle_Units_AAL(Active_Registry_AAX(),1,request.Preferred);
        } else reimpl::original<void(*)(void*)>(0x1402b6f90)(Active_Registry_AAX());
    }
    *engine::tutorial::Field<std::uint8_t>(0x1f4)=0;
    if(manager->Queue_Battle) {
        Battle_Request_AAX queued;
        queued.Kind=request.Kind; queued.Planet=planet; queued.Defender=defender_id;
        game_stl::Construct_Empty(&queued.Name);
        Assign_String_TA(&queued.Name,request.Map.c_str(),request.Map.Size);
        // Signature from call sites 0x14028fb6e/0x14028fcd3: RCX record,
        // all other registers are volatile after string assign; no result read.
        manager->Queue_Battle(&queued);
        game_stl::Tidy(&queued.Name);
        return true;
    }
    const bool result=Load_Tactical_Map_AAX(manager,request.Kind,planet,static_cast<std::uint32_t>(defender_id),request.Map.c_str(),1);
    return result;
}
REIMPL_REPLACE(0x14028f590, leaf::Begin_Ready_Battle_AAX);
} // namespace leaf

namespace {
// Story reward parameter strings. Evidence: 0x14045f9c0 indexes +0x50..+0x1f0.
struct Linked_Tactical_Reward_AAX {
    std::uint8_t Pad0[0x50];
    String_AAX Planet;
    String_AAX Location;
    String_AAX Attacker;
    String_AAX Map;
    String_AAX Defender;
    String_AAX Hero;
    String_AAX Script;
    String_AAX Sandbox;
    String_AAX Camera;
    String_AAX Cinematic;
    String_AAX Alternate;
    String_AAX Resolution;
    String_AAX Ready;
    String_AAX Pathfinder;
};
static_assert(offsetof(Linked_Tactical_Reward_AAX,Planet)==0x50);
static_assert(offsetof(Linked_Tactical_Reward_AAX,Location)==0x70);
static_assert(offsetof(Linked_Tactical_Reward_AAX,Attacker)==0x90);
static_assert(offsetof(Linked_Tactical_Reward_AAX,Map)==0xb0);
static_assert(offsetof(Linked_Tactical_Reward_AAX,Defender)==0xd0);
static_assert(offsetof(Linked_Tactical_Reward_AAX,Hero)==0xf0);
static_assert(offsetof(Linked_Tactical_Reward_AAX,Script)==0x110);
static_assert(offsetof(Linked_Tactical_Reward_AAX,Sandbox)==0x130);
static_assert(offsetof(Linked_Tactical_Reward_AAX,Camera)==0x150);
static_assert(offsetof(Linked_Tactical_Reward_AAX,Cinematic)==0x170);
static_assert(offsetof(Linked_Tactical_Reward_AAX,Alternate)==0x190);
static_assert(offsetof(Linked_Tactical_Reward_AAX,Resolution)==0x1b0);
static_assert(offsetof(Linked_Tactical_Reward_AAX,Ready)==0x1d0);
static_assert(offsetof(Linked_Tactical_Reward_AAX,Pathfinder)==0x1f0);
std::int32_t Parse_Integer_AAX(const String_AAX* text) {
    return foundation::Parse_Integer(text->c_str());
}
} // namespace
namespace leaf {
void Reward_Link_Tactical_AAX(void* self) {
    auto* reward=static_cast<Linked_Tactical_Reward_AAX*>(self);
    if(!reward->Planet.Size || !reward->Location.Size || !reward->Attacker.Size || !reward->Map.Size || !reward->Defender.Size) return;
    Map_Object_AAX* planet=nullptr;
    auto* type=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),reward->Planet.c_str());
    if(type) {
        auto* mode=static_cast<Game_Mode_AAX*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0));
        auto* candidates=static_cast<Dynamic_Objects_AAX*>(Collect_Objects_Of_Type_BQ(mode->Registry,type,nullptr));
        if(candidates->Count>0) planet=static_cast<Map_Object_AAX*>(candidates->Items[0]);
    }
    // Original logs and continues when the planet is absent.
    if(!planet) Story_Log_Printf_NL("STORY REWARD - ERROR! Invalid planet %s in Link_Tactical\015\012",reward->Planet.c_str());
    auto location=leaf_h::Hashed_Name_Value(reward->Location.c_str());
    std::int32_t mode;
    if(location==0) mode=1;
    else if(location==1) mode=2;
    else { Story_Log_Printf_NL("STORY REWARD - ERROR! Invalid combat location %s in Link_Tactical\015\012",reward->Location.c_str()); return; }
    String_AAX attacker_name;
    game_stl::Construct_Empty(&attacker_name);
    Assign_String_TA(&attacker_name,reward->Attacker.c_str(),std::strlen(reward->Attacker.c_str()));
    auto* faction=Find_Named_Element_Entry((&engine::factions::Primary()),&attacker_name);
    game_stl::Tidy(&attacker_name);
    Player_AAX* attacker=nullptr;
    if(faction) attacker=reinterpret_cast<Player_AAX*>(leaf_c::Find_By_Key68(::players::Primary_Field<leaf_c::KeyedArrayOwner>(),faction));
    if(!attacker) { Story_Log_Printf_NL("STORY REWARD - ERROR! Invalid attacking faction %s in Link_Tactical\015\012",reward->Attacker.c_str()); return; }
    const bool sandbox=reward->Sandbox.Size?Parse_Integer_AAX(&reward->Sandbox)!=0:false;
    const auto camera=reward->Camera.Size?Parse_Integer_AAX(&reward->Camera):1;
    const bool cinematic=reward->Cinematic.Size?Parse_Integer_AAX(&reward->Cinematic)!=0:false;
    const bool alternate=reward->Alternate.Size?Parse_Integer_AAX(&reward->Alternate)!=0:false;
    auto* hero=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),reward->Hero.c_str());
    std::uint32_t resolution=3;
    if(reward->Resolution.Size) {
        resolution=leaf_h::Hashed_Name_Value(reward->Resolution.c_str());
        if(resolution==0) {
            Story_Log_Printf_NL("STORY_REWARD - ERROR! Unknown resolution %s to apply following this linked tactical battle.",reward->Resolution.c_str());
            resolution=3;
        }
    }
    const bool ready=reward->Ready.Size?Parse_Integer_AAX(&reward->Ready)!=0:true;
    const bool pathfinder=reward->Pathfinder.Size?Parse_Integer_AAX(&reward->Pathfinder)!=0:true;
    Story_Log_Printf_NL("STORY REWARD - Linked tactical map.  Planet %s, Mode %s, Attacker %s, Map %s, Defender %s, Hero %s, Script %s, sandbox %s\015\012",reward->Planet.c_str(),reward->Location.c_str(),reward->Attacker.c_str(),reward->Map.c_str(),reward->Defender.c_str(),reward->Hero.c_str(),reward->Script.c_str(),reimpl::at<const char>(sandbox?0x1408043c0:0x1408043c8));
    String_AAX map;
    game_stl::Construct_Empty(&map);
    Assign_String_TA(&map,reward->Map.c_str(),std::strlen(reward->Map.c_str()));
    // The original reserves 0x30 bytes here; the callee constructs a string in
    // its first 0x20, and Set_Pending_Request_UP owns its destruction.
    struct Defender_Local_AAX {String_AAX Text; std::uint8_t Tail[0x10];} defender;
    void* defender_text=Construct_C_String_TY(&defender,reward->Defender.c_str());
    Set_Pending_Request_UP(engine::modes::Manager_Field<void,0x0>(),static_cast<std::int32_t>(reinterpret_cast<Planet_Id_AAX*>(planet)->Id),mode,attacker->Id,&map,defender_text,reinterpret_cast<std::uintptr_t>(hero),&reward->Script,sandbox,static_cast<std::uint32_t>(camera),cinematic,alternate,resolution,ready,pathfinder);
    game_stl::Tidy(&map);
    if(Mode_Kind_AAX(*engine::modes::Manager_Field<Game_Mode_AAX*,0x38>())==0) Begin_Ready_Battle_AAX(engine::modes::Manager_Field<void,0x0>());
}
REIMPL_REPLACE(0x14045f9c0, leaf::Reward_Link_Tactical_AAX);
} // namespace leaf

namespace {
struct Tactical_Type_AAX {
    std::uint8_t Pad0[0x2c];
    std::uint8_t Space_Deferred;
    std::uint8_t Land_Transport;
    std::uint8_t Space_Enabled;
    std::uint8_t Pad2f[0x38];
    std::uint8_t Formation;
    std::uint8_t Pad68[0x15];
    std::uint8_t Transport;
    std::uint8_t Pad7e[0x7a];
    String_AAX Name;
    std::uint8_t Pad118[0x538];
    std::uint32_t Category;
    std::uint8_t Pad654[0x1438];
    float Spawn_Angle;
    float Spawn_Distance;
    std::uint8_t Pad1a94[0xbc];
    Tactical_Type_AAX* Space_Replacement;
    std::uint8_t Pad1b58[8];
    Tactical_Type_AAX* Land_Replacement;
    float Spawn_Height;
};
static_assert(offsetof(Tactical_Type_AAX,Space_Deferred)==0x2c);
static_assert(offsetof(Tactical_Type_AAX,Land_Transport)==0x2d);
static_assert(offsetof(Tactical_Type_AAX,Space_Enabled)==0x2e);
static_assert(offsetof(Tactical_Type_AAX,Formation)==0x67);
static_assert(offsetof(Tactical_Type_AAX,Transport)==0x7d);
static_assert(offsetof(Tactical_Type_AAX,Name)==0xf8);
static_assert(offsetof(Tactical_Type_AAX,Category)==0x650);
static_assert(offsetof(Tactical_Type_AAX,Spawn_Angle)==0x1a8c);
static_assert(offsetof(Tactical_Type_AAX,Spawn_Distance)==0x1a90);
static_assert(offsetof(Tactical_Type_AAX,Space_Replacement)==0x1b50);
static_assert(offsetof(Tactical_Type_AAX,Land_Replacement)==0x1b60);
static_assert(offsetof(Tactical_Type_AAX,Spawn_Height)==0x1b68);
struct Tactical_Unit_AAX;
struct Attachment_AAX { std::uint8_t Pad0[0x28]; std::int32_t Count; std::uint32_t Capacity; std::uint8_t Loading; };
static_assert(offsetof(Attachment_AAX,Loading)==0x30);
struct Unit_Group_AAX {void* Vtable; Dynamic_Objects_AAX Members;};
static_assert(offsetof(Unit_Group_AAX,Members)==8);
struct Tactical_Unit_AAX {
    void** Vtable;
    std::uint8_t Pad8[0x10];
    std::uint8_t Intrusive_Link[0x20];
    void* Signal;
    std::uint8_t Pad40[0x10];
    std::int32_t Id;
    std::int32_t Source_Id;
    std::int32_t Player;
    std::uint8_t Pad5c[0x1c];
    float Position[3];
    float Orientation[3];
    std::uint8_t Pad90[0x30];
    Unit_Group_AAX* Squadron;
    Unit_Group_AAX* Team;
    std::uint8_t Padd0[0x28];
    Attachment_AAX* Attachments;
    std::uint8_t Pad100[0x198];
    Tactical_Type_AAX* Type;
    std::uint8_t Pad2a0[0x96];
    std::int8_t Squadron_Index;
    std::int8_t Team_Index;
    std::uint8_t Pad338[0xb];
    std::int8_t Land_Index;
    std::uint8_t Pad344[0x4d];
    std::int8_t Space_Index;
    std::uint8_t Pad392[0x10];
    std::uint8_t Flags;
    std::uint8_t Pad3a3[3];
    std::uint8_t Persistent;
    std::uint8_t Pad3a7[9];
    std::int32_t Spawn_Id;
};
static_assert(offsetof(Tactical_Unit_AAX,Intrusive_Link)==0x18);
static_assert(offsetof(Tactical_Unit_AAX,Signal)==0x38);
static_assert(offsetof(Tactical_Unit_AAX,Id)==0x50);
static_assert(offsetof(Tactical_Unit_AAX,Source_Id)==0x54);
static_assert(offsetof(Tactical_Unit_AAX,Player)==0x58);
static_assert(offsetof(Tactical_Unit_AAX,Position)==0x78);
static_assert(offsetof(Tactical_Unit_AAX,Orientation)==0x84);
static_assert(offsetof(Tactical_Unit_AAX,Squadron)==0xc0);
static_assert(offsetof(Tactical_Unit_AAX,Team)==0xc8);
static_assert(offsetof(Tactical_Unit_AAX,Attachments)==0xf8);
static_assert(offsetof(Tactical_Unit_AAX,Type)==0x298);
static_assert(offsetof(Tactical_Unit_AAX,Squadron_Index)==0x336);
static_assert(offsetof(Tactical_Unit_AAX,Team_Index)==0x337);
static_assert(offsetof(Tactical_Unit_AAX,Land_Index)==0x343);
static_assert(offsetof(Tactical_Unit_AAX,Space_Index)==0x391);
static_assert(offsetof(Tactical_Unit_AAX,Flags)==0x3a2);
static_assert(offsetof(Tactical_Unit_AAX,Persistent)==0x3a6);
static_assert(offsetof(Tactical_Unit_AAX,Spawn_Id)==0x3b0);
struct Unit_Link_AAX {void* Prev; Unit_Link_AAX* Next; void* Unused; Tactical_Unit_AAX* Object_Link;};
static_assert(offsetof(Unit_Link_AAX,Next)==8);
static_assert(offsetof(Unit_Link_AAX,Object_Link)==0x18);
struct Tactical_Registry_AAX {
    std::uint8_t Pad0[0x20];
    Game_Mode_AAX* Mode;
    std::uint8_t Pad28[0x18];
    Unit_Link_AAX Units;
    std::uint8_t Pad60[0x3f0];
    Dynamic_Objects_AAX Scratch;
    std::uint8_t Pad468[8];
    void* Space_Controller;
    std::int32_t Space_Count;
    std::uint8_t Pad47c[0xc];
    void* Land_Controller;
    std::int32_t Land_Count;
};
static_assert(offsetof(Tactical_Registry_AAX,Mode)==0x20);
static_assert(offsetof(Tactical_Registry_AAX,Units)==0x40);
static_assert(offsetof(Tactical_Registry_AAX,Scratch)==0x450);
static_assert(offsetof(Tactical_Registry_AAX,Space_Controller)==0x470);
static_assert(offsetof(Tactical_Registry_AAX,Space_Count)==0x478);
static_assert(offsetof(Tactical_Registry_AAX,Land_Controller)==0x488);
static_assert(offsetof(Tactical_Registry_AAX,Land_Count)==0x490);
struct Controller_AAX {std::uint8_t Pad0[0x28]; std::int32_t Unit_Id;};
static_assert(offsetof(Controller_AAX,Unit_Id)==0x28);
struct Component_AAX { std::uint8_t Pad0[0x28]; void* Object; };
static_assert(offsetof(Component_AAX,Object)==0x28);
struct Deferred_Unit_AAX {Tactical_Type_AAX* Type;std::int32_t Source_Id;std::uint8_t Padc[4];};
static_assert(sizeof(Deferred_Unit_AAX)==0x10);
static_assert(offsetof(Deferred_Unit_AAX,Type)==0);
static_assert(offsetof(Deferred_Unit_AAX,Source_Id)==8);
struct Unloaded_Signal_AAX {void* Vtable; Dynamic_Objects_AAX Objects;};
static_assert(offsetof(Unloaded_Signal_AAX,Objects)==8);
static_assert(sizeof(Unloaded_Signal_AAX)==0x20);
void Initialize_Dynamic_AAX(Dynamic_Objects_AAX* vector,std::uint32_t capacity) {
    engine::modes::Install_Vector_Table(vector,engine::modes::Vector_Kind::Object_Pointers);
    vector->Items=nullptr; vector->Count=0; vector->Capacity=capacity;
}
void Append_Unit_AAX(Dynamic_Objects_AAX* vector,void* object) {
    const auto capacity=static_cast<std::int32_t>(vector->Capacity<<1)>>1;
    if(vector->Count>=capacity) {
        const auto growth=capacity/10<10?10:capacity/10;
        leaf::Resize_Pointer_Vector_BV(vector,static_cast<std::uint32_t>(capacity)+static_cast<std::uint32_t>(growth),0,1);
    }
    vector->Items[vector->Count]=object;
    ++vector->Count;
}
void Fill_Eligible_Units_AAX(Tactical_Registry_AAX* registry,bool space) {
    registry->Scratch.Count=0;
    for(auto* node=registry->Units.Next;node!=&registry->Units;node=node->Next) {
        auto* object=node->Object_Link?reinterpret_cast<Tactical_Unit_AAX*>(reinterpret_cast<std::uintptr_t>(node->Object_Link)-offsetof(Tactical_Unit_AAX,Intrusive_Link)):nullptr;
        if(object->Player!=-1 && (space?object->Space_Index:object->Land_Index)!=-1) {
            Append_Unit_AAX(&registry->Scratch,object);
            if(registry->Scratch.Count==0x7fffffff) break;
        }
    }
}
void* Get_Component_AAX(Tactical_Unit_AAX* object,std::uint32_t kind) {
    // Signature from call sites 0x1402a0a42 / 0x1402a0e28: RCX unit,
    // EDX behavior kind, RAX pointer. GameObjectClass primary slot 2
    // (0x140395ac0) reads RCX/EDX only and returns an object pointer.
    return reinterpret_cast<void*(*)(void*,std::uint32_t)>(object->Vtable[2])(object,kind);
}
Tactical_Unit_AAX* Prior_Unit_AAX(Tactical_Registry_AAX* registry,std::int32_t id) {
    return reimpl::original<Tactical_Unit_AAX*(*)(void*,void*,std::int32_t)>(0x14028aa50)(engine::modes::Manager_Field<void,0x0>(),registry->Mode,id);
}
Attachment_AAX* Attachments_AAX(Tactical_Unit_AAX* unit) {
    return reimpl::original<Attachment_AAX*(*)(void*)>(0x140390740)(unit);
}
void Select_Unit_AAX(Tactical_Unit_AAX* unit,std::int32_t slot) {
    reimpl::original<void(*)(void*,void*,std::int32_t)>(0x1404fc7e0)(engine::modes::Space_Entry_Formations(),unit,slot);
}
bool Has_Type_Bit_AAX(Tactical_Type_AAX* type,std::int32_t table) {
    return leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(type),5,table);
}
Tactical_Unit_AAX* Create_Unit_AAX(Tactical_Registry_AAX* registry,Tactical_Type_AAX* type,std::int32_t owner,const float* position,const float* orientation,std::uint8_t initialize) {
    return static_cast<Tactical_Unit_AAX*>(leaf::Create_Object_ZI(registry,type,owner,position,orientation,initialize,0));
}
Tactical_Unit_AAX* Create_Source_Unit_AAX(Tactical_Registry_AAX* registry,Tactical_Type_AAX* type,Tactical_Unit_AAX* source,const float* orientation) {
    return static_cast<Tactical_Unit_AAX*>(leaf::Create_At_Source_ZI(registry,type,source,orientation,nullptr,0,nullptr));
}
} // namespace
namespace leaf {
void Restore_Tactical_Units_AAX(void* self,void* source_ids,void* spawn_objects,const float* default_position,const float* default_orientation,std::uint8_t exclude_special,const float* destination,std::int32_t* primary_id,float* primary_position,std::uint8_t unload) {
    auto* registry=static_cast<Tactical_Registry_AAX*>(self);
    auto* ids=static_cast<Dynamic_Objects_AAX*>(source_ids);
    auto* spawns=static_cast<Dynamic_Objects_AAX*>(spawn_objects);
    // The source vector has dword elements but the same 0x18-byte header.
    auto id_at=[&](std::int32_t index) {return reinterpret_cast<std::int32_t*>(ids->Items)[index];};
    gameobject::Batch_Operation_Flag()=1;
    game_stl::Vector<Deferred_Unit_AAX> deferred{nullptr,nullptr,nullptr};
    std::int32_t spawn_index=0;
    Tactical_Unit_AAX* primary=nullptr;
    Dynamic_Objects_AAX transports;
    Initialize_Dynamic_AAX(&transports,0x80000000);
    std::int32_t primary_source=0x3fffff;
    if(Mode_Kind_AAX(registry->Mode)==2) {
        float maximum=0.0f;
        for(std::int32_t i=0;i<ids->Count;++i) {
            auto* source=Prior_Unit_AAX(registry,id_at(i));
            if(source && (!source->Type || !Has_Super_Category_NF(source->Type))) {
                float value=0.0f;
                if(source->Squadron_Index==-1 && source->Team_Index==-1 && source->Type) {
                    value=Get_Modified_Speed_RJ(source->Type,source);
                    value=value+Modified_Player_Value_RH(source->Type,source);
                }
                if(value>maximum) {maximum=value; primary_source=id_at(i);}
            }
        }
    }
    const bool space=Mode_Kind_AAX(registry->Mode)==2;
    if(space) Assign_Selection_QB(engine::modes::Space_Entry_Formations(),spawns);
    else {
        Fill_Eligible_Units_AAX(registry,true);
        auto* scratch=&registry->Scratch;
        if(&transports!=scratch) {
            const std::uint32_t flags=scratch->Capacity;
            const std::int32_t capacity=static_cast<std::int32_t>(flags<<1)>>1;
            transports.Capacity=flags;
            if(capacity!=0) {
                const auto bytes=static_cast<std::uint64_t>(static_cast<std::int64_t>(capacity))*8;
                if(flags&0x80000000) {
                    auto heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
                    transports.Items=static_cast<void**>((*reimpl::at<void*(*)(void*,std::uint32_t,std::uint64_t)>(reimpl::Import::KERNEL32_HeapAlloc))(heap,0,bytes));
                } else transports.Items=static_cast<void**>(reimpl::call<void*>(0x140769c9c,bytes));
                transports.Count=scratch->Count;
                transports.Capacity=(flags&0x80000000)|static_cast<std::uint32_t>(capacity);
                for(std::int32_t i=0;i<scratch->Count;++i) {
                    transports.Items[i]=scratch->Items[i];
                    transports.Count=scratch->Count;
                }
            }
        }
    }
    if(primary_id) *primary_id=-1;
    if(primary_position) for(std::int32_t i=0;i<3;++i) primary_position[i]=(0x1.bc16d6p+59f);
    for(std::int32_t source_index=0;source_index<ids->Count;++source_index) {
        const float fraction=static_cast<float>(source_index)/static_cast<float>(ids->Count);
        const float progress=(fraction*0.2f)+0.65f;
        Invoke_Load_Progress_Callback_AAX(registry->Mode,progress);
        auto* source=Prior_Unit_AAX(registry,id_at(source_index));
        if(!source) continue;
        bool advanced=false;
        float position[3],orientation[3];
        std::memcpy(position,default_position,sizeof position);
        std::memcpy(orientation,default_orientation,sizeof orientation);
        if(source->Spawn_Id==-1 || space) {
            if(spawn_index<spawns->Count) {
                auto* spawn=static_cast<Tactical_Unit_AAX*>(spawns->Items[spawn_index]);
                std::memcpy(position,spawn->Position,sizeof position);
                std::memcpy(orientation,spawn->Orientation,sizeof orientation);
            }
            if(space && !source->Type->Space_Enabled) continue;
        } else {
            for(std::int32_t i=0;i<spawns->Count;++i) {
                auto* spawn=static_cast<Tactical_Unit_AAX*>(spawns->Items[i]);
                if(spawn->Id==source->Spawn_Id) {
                    std::memcpy(position,spawn->Position,sizeof position);
                    std::memcpy(orientation,spawn->Orientation,sizeof orientation);
                    break;
                }
            }
        }
        auto* type=source->Type;
        Tactical_Unit_AAX* created;
        if(Get_Type_Model_YP(type,Mode_Kind_AAX(registry->Mode),nullptr)) {
            float input[3],output[3];
            std::memcpy(input,position,sizeof input);
            std::memcpy(output,position,sizeof output);
            Find_Free_Position_ZA(registry,input,output,type,2500.0f,orientation[2]-45.0f,nullptr);
            output[2]=output[2]+type->Spawn_Height;
            created=Create_Unit_AAX(registry,type,source->Player,output,orientation,1);
            if(unload) {
                auto* behavior=Get_Component_AAX(created,20);
                if(behavior) Remove_Object_From_Terrain_Grid_ZB(behavior,created);
            }
        } else {
            float output[3]{position[0],position[1],position[2]+type->Spawn_Height};
            created=Create_Unit_AAX(registry,type,source->Player,output,orientation,1);
        }
        if(created) {
            created->Source_Id=id_at(source_index);
            if(space && created->Type->Category<7 && !Has_Super_Category_NF(type)) Select_Unit_AAX(created,spawn_index);
            if(source->Persistent) created->Flags|=2;
            if(created->Source_Id==primary_source || primary_source==0x3fffff) {
                if(primary_id) *primary_id=created->Id;
                primary=created;
                if(primary_position) std::memcpy(primary_position,position,sizeof position);
            }
        }
        Dynamic_Objects_AAX children;
        Initialize_Dynamic_AAX(&children,0x80000000);
        Unloaded_Signal_AAX unloaded;
        engine::production::Install_Reinforcements_Unloaded_Table(&unloaded);
        Initialize_Dynamic_AAX(&unloaded.Objects,0);
        void* child_context=nullptr;
        bool skip_children=false;
        if(source->Squadron_Index!=-1) {
            if(!source->Squadron) skip_children=true;
            else {
                auto* component=static_cast<Component_AAX*>(Get_Component_AAX(source,4));
                child_context=reimpl::original<void*(*)(void*,void*)>(0x140432780)(component,component->Object);
                auto* group=source->Squadron;
                for(std::int32_t i=0;i<group->Members.Count;++i) {
                    auto* member=static_cast<Tactical_Unit_AAX*>(group->Members.Items[i]);
                    if(!member || !member->Type) continue;
                    auto* member_type=member->Type;
                    if(!Get_Type_Model_YP(member_type,Mode_Kind_AAX(registry->Mode),nullptr)) continue;
                    float angle=orientation[2];
                    float input[3]{0,0,0};
                    std::int32_t owner=0;
                    if(created) {
                        std::memcpy(input,created->Position,sizeof input);
                        angle=angle+created->Type->Spawn_Angle;
                        float direction[3]{1.0f,0.0f,0.0f};
                        // The original computes the conversion before multiplying by
                        // angle: ((2 * pi) / 360) * angle, all single precision.
                        float radians=2.0f* 3.1415927410125732f;
                        radians=radians/360.0f;
                        radians=radians*angle;
                        Rotate_Vec2_By_Angle_KS_Entry(direction,radians);
                        const float distance=created->Type->Spawn_Distance;
                        for(std::int32_t axis=0;axis<3;++axis) input[axis]=input[axis]+direction[axis]*distance;
                        owner=created->Player;
                    }
                    float output[3];
                    std::memcpy(output,input,sizeof output);
                    Find_Free_Position_ZA(registry,input,output,member_type,2500.0f,angle-45.0f,created);
                    auto* child=Create_Unit_AAX(registry,member_type,owner,output,orientation,1);
                    if(child) {
                        child->Source_Id=id_at(source_index);
                        if(member->Persistent) child->Flags|=2;
                        Append_Unit_AAX(&children,child);
                    }
                }
            }
        } else if(source->Team_Index!=-1) {
            if(!source->Team) skip_children=true;
            else {
                auto* group=source->Team;
                auto* component=static_cast<Component_AAX*>(Get_Component_AAX(source,5));
                child_context=gameobject::Transport_Definition(component,component->Object);
                for(std::int32_t i=0;i<group->Members.Count;++i) {
                    auto* member=static_cast<Tactical_Unit_AAX*>(group->Members.Items[i]);
                    if(!member || !member->Type) continue;
                    auto* member_type=member->Type;
                    if(Mode_Kind_AAX(registry->Mode)==2) {
                        auto* replacement=member_type->Space_Replacement;
                        if(!replacement) {
                            if(!member_type->Space_Deferred || primary_source==0x3fffff) {
                                if(created) {
                                    auto* behavior=Get_Component_AAX(created,5);
                                    if(behavior) {
                                        auto* child=Create_Unit_AAX(registry,member_type,created->Player,created->Position,created->Orientation,1);
                                        if(child) leaf::Add_Transport_Member_AF(behavior,created,child);
                                    }
                                }
                                advanced=true;
                            } else {
                                Deferred_Unit_AAX record;
                                record.Type=member_type; record.Source_Id=source->Id;
                                if(deferred.Last==deferred.End) Insert_Words16_SW(&deferred,deferred.Last,&record);
                                else {
                                    deferred.Last->Type=record.Type; deferred.Last->Source_Id=record.Source_Id;
                                    ++deferred.Last;
                                }
                            }
                        } else {
                            auto* transport=Create_Source_Unit_AAX(registry,replacement,created,orientation);
                            if(transport) {
                                Distribute_Type_Value_PC(registry,transport,replacement);
                                if(space && transport->Type->Category<7) Select_Unit_AAX(transport,spawn_index);
                                auto* child=Create_Unit_AAX(registry,member_type,transport->Player,transport->Position,transport->Orientation,1);
                                if(child) {
                                    if(space && child->Type->Category<7) Select_Unit_AAX(child,spawn_index);
                                    child->Source_Id=id_at(source_index);
                                    auto* attachments=Attachments_AAX(transport);
                                    if(attachments) {
                                        attachments->Loading=0;
                                        Attach_And_Detach_Object_RS(attachments,transport,child,0);
                                        advanced=true;
                                    }
                                }
                            }
                        }
                    } else if(Mode_Kind_AAX(registry->Mode)==1) {
                        if(!member_type->Land_Replacement) {
                            if(!member_type->Land_Transport) {
                                if(!exclude_special || !Has_Type_Bit_AAX(member_type,-1)) {
                                    auto* child=Create_Source_Unit_AAX(registry,member_type,created,orientation);
                                    if(child) {
                                        if(unload && !Has_Type_Bit_AAX(member_type,-1)) Append_Unit_AAX(&unloaded.Objects,child);
                                        child->Source_Id=id_at(source_index);
                                        Append_Unit_AAX(&children,child);
                                        advanced=true;
                                    }
                                }
                            } else if(created) {
                                const auto owner=created->Player;
                                const auto old_id=created->Source_Id;
                                Tactical_Unit_AAX* best=nullptr;
                                for(std::int32_t j=0;j<transports.Count;++j) {
                                    auto* candidate=static_cast<Tactical_Unit_AAX*>(transports.Items[j]);
                                    if(candidate && candidate->Type->Transport && candidate->Player==owner && !candidate->Attachments) {
                                        if(best) {
                                            const float candidate_value=Get_Modified_Speed_RJ(candidate->Type,candidate);
                                            const float best_value=Get_Modified_Speed_RJ(best->Type,best);
                                            if(!(candidate_value>best_value)) continue;
                                        }
                                        best=candidate;
                                    }
                                }
                                bool replaced=false;
                                if(best) {
                                    auto* attachments=Attachments_AAX(best);
                                    if(attachments) {
                                        attachments->Loading=0;
                                        auto* child=Create_Unit_AAX(registry,member_type,owner,best->Position,best->Orientation,0);
                                        if(child && Attach_And_Detach_Object_RS(attachments,best,child,0)) {
                                            child->Source_Id=old_id;
                                            created->Source_Id=0x3fffff;
                                            Destroy_Object_ZI(created,1);
                                            advanced=false;
                                            replaced=true;
                                        }
                                    }
                                }
                                if(!replaced) {
                                    auto* behavior=Get_Component_AAX(created,5);
                                    if(behavior) {
                                        auto* child=Create_Unit_AAX(registry,member_type,created->Player,created->Position,created->Orientation,1);
                                        if(child) leaf::Add_Transport_Member_AF(behavior,created,child);
                                    }
                                    advanced=true;
                                }
                            }
                        } else {
                            auto* transport=Create_Source_Unit_AAX(registry,member_type->Land_Replacement,created,orientation);
                            if(transport) {
                                if(destination) Move_Object_And_Team_VL(transport,destination,0,0);
                                if(unload && !Has_Type_Bit_AAX(member_type,-1)) Append_Unit_AAX(&unloaded.Objects,transport);
                                auto* child=Create_Unit_AAX(registry,member_type,transport->Player,transport->Position,transport->Orientation,1);
                                if(child) {
                                    if(destination) Move_Object_And_Team_VL(child,destination,0,0);
                                    child->Source_Id=id_at(source_index);
                                    auto* attachments=Attachments_AAX(transport);
                                    if(attachments) {
                                        attachments->Loading=0;
                                        Attach_And_Detach_Object_RS(attachments,transport,child,0);
                                        advanced=true;
                                    }
                                }
                            }
                        }
                    }
                }
                if((Mode_Kind_AAX(registry->Mode)==2 || exclude_special) && created) {
                    auto* members=reinterpret_cast<Dynamic_Objects_AAX*>(gameobject::Get_Transport_Objects(reinterpret_cast<GameObjectClass*>(created)));
                    if(members->Count<1) {
                        created->Source_Id=0x3fffff;
                        Destroy_Object_ZI(created,1);
                    }
                }
            }
        } else {
            if(Has_Super_Category_NF(source->Type)) {
                Fill_Eligible_Units_AAX(registry,false);
                for(std::int32_t i=0;i<registry->Scratch.Count;++i) {
                    auto* marker=static_cast<Tactical_Unit_AAX*>(registry->Scratch.Items[i]);
                    if(marker && foundation::Compare_Case_Insensitive(marker->Type->Name.c_str(),"DEATH_STAR_POSITION")==0) {
                        Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(created),marker->Position,0);
                        Set_Object_Position_Pair(created,marker->Orientation);
                        break;
                    }
                }
                auto* record=static_cast<Mode_Record_AAX*>(leaf_c::Item_After_Match(engine::modes::Manager_Field<leaf_c::PointerArrayOwner,0x0>(),registry->Mode));
                auto* owner=reinterpret_cast<Tactical_Registry_AAX*>(record->Registry);
                if(Mode_Kind_AAX(registry->Mode)==2) {
                    if(owner->Space_Count>0 && owner->Space_Controller) static_cast<Controller_AAX*>(owner->Space_Controller)->Unit_Id=created->Id;
                } else if(Mode_Kind_AAX(registry->Mode)==1) {
                    if(owner->Land_Count>0 && owner->Land_Controller) static_cast<Controller_AAX*>(owner->Land_Controller)->Unit_Id=created->Id;
                }
            } else if(created && !(created->Flags&2)) Distribute_Type_Value_PC(registry,created,type);
        }
        if(!skip_children) {
            if(children.Count>0) {
                auto* first=static_cast<Tactical_Unit_AAX*>(children.Items[0]);
                if(first->Type->Formation || Mode_Kind_AAX(registry->Mode)==2) {
                    Create_Team_ZI(registry,&children,child_context,1,nullptr,0);
                    first=static_cast<Tactical_Unit_AAX*>(children.Items[0]);
                    if(first->Type->Category<7) Select_Unit_AAX(first,spawn_index);
                }
                for(std::int32_t i=0;i<children.Count;++i) {
                    auto* child=static_cast<Tactical_Unit_AAX*>(children.Items[i]);
                    if(!(child->Flags&2)) Distribute_Type_Value_PC(registry,child,child_context);
                    if(!gameobject::Has_Link_Object_With_Byte_348(reinterpret_cast<GameObjectClass*>(children.Items[i]))) Ensure_Movement_Coordinator_UQ(children.Items[i]);
                }
                Dispatch_Optional_Signal_UB(statics::Signal_Generator(),registry,29,reinterpret_cast<std::uintptr_t>(&children));
                Free_Dynamic_Objects_AAX(&children);
            }
            if(unloaded.Objects.Count>0) Dispatch_Optional_Signal_UB(statics::Signal_Generator(),&source->Signal,25,reinterpret_cast<std::uintptr_t>(&unloaded));
            if(unload) {
                const std::int64_t count=unloaded.Objects.Count;
                for(std::int64_t i=0;i<count;++i) Add_Mode_Timed_Modifier_UQ(unloaded.Objects.Items[i]);
            }
            if(advanced) {
                ++spawn_index;
                if(spawn_index>=spawns->Count) spawn_index=0;
            }
            engine::modes::Install_Vector_Table(&unloaded.Objects,engine::modes::Vector_Kind::Object_Pointers);
            Free_Dynamic_Objects_AAX(&unloaded.Objects);
            engine::production::Install_Signal_Data_Table(&unloaded);
            engine::modes::Install_Vector_Table(&children,engine::modes::Vector_Kind::Object_Pointers);
            Free_Dynamic_Objects_AAX(&children);
        }
    }
    gameobject::Batch_Operation_Flag()=0;
    bool notify=true;
    if(deferred.First!=deferred.Last) {
        if(!primary) notify=false;
        else {
            auto* attachments=Attachments_AAX(primary);
            if(!attachments) notify=false;
            else {
                attachments->Loading=1;
                for(auto* record=deferred.First;record!=deferred.Last;++record) {
                    auto* child=Create_Unit_AAX(registry,record->Type,primary->Player,primary->Position,primary->Orientation,1);
                    if(child) {
                        if(space && child->Type->Category<7) Select_Unit_AAX(child,spawn_index);
                        const bool attached=Attach_And_Detach_Object_RS(attachments,primary,child,0);
                        child->Source_Id=record->Source_Id;
                        if(space && attached && engine::development::Background()){
                            std::fprintf(stderr,"Fork flagship attached: parent=%u child=%u source=%u count=%d\n",
                                unsigned(primary->Id),unsigned(child->Id),unsigned(child->Source_Id),attachments->Count);
                            std::fflush(stderr);
                        }
                    }
                }
            }
        }
    }
    if(notify && space) Arrange_Ship_Formations_AAR(engine::modes::Space_Entry_Formations(),destination!=nullptr);
    Free_Dynamic_Objects_AAX(&transports);
    if(deferred.First) game_stl::Free_Storage(&deferred);
}
REIMPL_REPLACE(0x1402a00b0,leaf::Restore_Tactical_Units_AAX);
} // namespace leaf
