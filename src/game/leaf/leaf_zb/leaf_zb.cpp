#include "game/ai/scoring_manager.hpp"
#include "game/lua/cleanup.hpp"
#include "game/lua/lua_api.hpp"
#include "game/application/development_session.hpp"
#include "game/application/tactical_controls.hpp"
#include <cstdio>
#include "game/modes/terrain_grid.hpp"
#include "game/signals/invasion_result.hpp"
#include "game/leaf/leaf_f/masked_logging.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/leaf/leaf_v/leaf_api_v.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/lua/script/global_service.hpp"
#include "game/ai/build_task_reference_list.hpp"
#include "game/leaf/leaf_dc/leaf_api_dc.hpp"
#include "game/leaf/leaf_g/timeout_predicate.hpp"
#include "game/leaf/leaf_l/keyed_lookup.hpp"
#include "game/leaf/leaf_g/ratio_predicate.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/lua/script/binding_names.hpp"
#include "game/statics/static_templates.hpp"
#include "game/collision/collision_common.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/players/index_lookup.hpp"
#include "game/render/weather_system.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/targeting_hud.hpp"
#include "game/lua/script/signal_wrapper_cache.hpp"
#include "game/lua/script/script_proxy.hpp"
#include "game/lua/script/script_lifetime.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/lua/script/instance_registry.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/render/particle_state.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/render/color_components.hpp"
#include "game/foundation/integer_parsing.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/transform_state.hpp"
#include "game/localization/database.hpp"
#include "game/threading/thread_identity.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
// Group ZB: recovered original leaf routines; see REPORT.txt.
#include "core/hook.hpp"
#include "game/leaf/leaf_zb/leaf_api_zb.hpp"
#include "game/leaf/leaf_yw/leaf_api_yw.hpp"
#include "game/leaf/leaf_yv/leaf_api_yv.hpp"
#include "game/leaf/leaf_yx/leaf_api_yx.hpp"
#include "game/leaf/leaf_xv/leaf_api_xv.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_za/leaf_api_za.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_in/leaf_api_in.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_yz/leaf_api_yz.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include <immintrin.h>
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_at/leaf_api_at.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_yy/leaf_api_yy.hpp"
#include "game/leaf/leaf_yp/leaf_api_yp.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/leaf/leaf_kk/leaf_api_kk.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/leaf/leaf_vm/leaf_api_vm.hpp"
#include "game/leaf/leaf_wv/leaf_api_wv.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include "game/leaf/leaf_bj/leaf_api_bj.hpp"
#include "game/leaf/leaf_jt/leaf_api_jt.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_api.hpp"
#include <cstring>
#include <cstddef>
#include <cstdint>

namespace {
using namespace luascript;
// AIExecutionSystemClass fields shown by 1405250c0 / 140526730.
struct Execution_Mode_ZB { std::uint8_t Pad[0x34]; std::int32_t Mode; };
static_assert(offsetof(Execution_Mode_ZB, Mode)==0x34);
struct Execution_ZB {
    std::uint8_t Pad[0x28]; Execution_Mode_ZB* Context; void* Unknown30;
    void* FreeStore; void* Tasks; void* Owned;
};
static_assert(offsetof(Execution_ZB, Context)==0x28);
static_assert(offsetof(Execution_ZB, FreeStore)==0x38);
static_assert(offsetof(Execution_ZB, Tasks)==0x40);
static_assert(offsetof(Execution_ZB, Owned)==0x48);
// ReferenceListClass<AIBuildTaskClass>, allocation 0x48; intrusive sentinel +8.
struct Build_Tasks_ZB {
    void* Vtable; void* Next; void* Previous;
    void* Unknown18; void* Unknown20; void* Unknown28;
    std::uint32_t Count; std::uint32_t References; std::int32_t Tag;
    std::uint8_t Pad3c[4]; void* Unknown40;
};
static_assert(sizeof(Build_Tasks_ZB)==0x48);
static_assert(offsetof(Build_Tasks_ZB, Next)==8);
static_assert(offsetof(Build_Tasks_ZB, Previous)==0x10);
static_assert(offsetof(Build_Tasks_ZB, Unknown18)==0x18);
static_assert(offsetof(Build_Tasks_ZB, Unknown20)==0x20);
static_assert(offsetof(Build_Tasks_ZB, Unknown28)==0x28);
static_assert(offsetof(Build_Tasks_ZB, Count)==0x30);
static_assert(offsetof(Build_Tasks_ZB, References)==0x34);
static_assert(offsetof(Build_Tasks_ZB, Tag)==0x38);
static_assert(offsetof(Build_Tasks_ZB, Unknown40)==0x40);
// TheGameScoringManagerClass owns its script at +0x10.
struct Scoring_ZB { std::uint8_t Pad[0x10]; void* Script; };
static_assert(offsetof(Scoring_ZB, Script)==0x10);
struct Player_ZB { std::uint8_t Pad[0x4c]; std::uint32_t ID; };
static_assert(offsetof(Player_ZB, ID)==0x4c);
struct Mode_ZB {
    void* Vtable; std::uint8_t Pad08[0x68]; game_stl::String Map;
    std::uint8_t Pad90[0x2b8]; game_stl::String GalacticMap;
};
static_assert(offsetof(Mode_ZB,Map)==0x70);
static_assert(offsetof(Mode_ZB,GalacticMap)==0x348);
// Signature from call sites 14052516c/17e, 140526771, and scoring callbacks:
// rcx is the reference; slots 0 and 1 are AddRef/Release (1401f92b0/c0).
void Retain_ZB(void* object) { (*static_cast<void(***)(void*)>(object))[0](object); }
void Release_ZB(void* object) { (*static_cast<void(***)(void*)>(object))[1](object); }
void Queue_And_Release_ZB(LuaTable** table) {
    leaf::Queue_Sole_Reference_UQ(table,0,0,0);
    if (*table) Release_ZB(*table);
}
LuaString* New_String_ZB(const void* source) {
    auto* value=static_cast<LuaString*>(game_stl::Game_New(0x30));
    if (value) {
        value->RefCount=0;
        engine::lua::Initialize_String_Header(value);
        leaf::Copy_String_Construct(&value->Value,source);
    }
    return value;
}
void Push_Temporary_ZB(LuaTable* table,LuaVar* value,LuaVar** temporary) {
    *temporary=value;
    if(value) Retain_ZB(value);
    if(table->Value.Last==table->Value.End) {
        leaf::Insert_Ref_Vector_TB(&table->Value,table->Value.Last,temporary);
    } else {
        *table->Value.Last=value;
        if(value) Retain_ZB(value);
        ++table->Value.Last;
    }
    if(value) Release_ZB(value);
}
LuaTable* Wrap_Player_ZB(LuaVar* value,LuaVar** temporary) {
    if(!value) return nullptr;
    auto* table=Alloc_Lua_Table();
    Push_Temporary_ZB(table,value,temporary);
    if(table) Retain_ZB(table);
    return table;
}
using Log_ZB=void(*)(std::uint32_t,const char*,...);
// Signature from call sites 140487d29/140487f23: rcx mode, eax mode enum.
std::uint32_t Mode_ID_ZB(void* mode) {
    return (*static_cast<std::uint32_t(***)(void*)>(mode))[28](mode);
}
LuaString* Mode_String_ZB(void* mode) {
    auto* value=static_cast<LuaString*>(game_stl::Game_New(0x30));
    if(!value) return nullptr;
    void* manager=foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Subgame_Mode);
    using Lookup=game_stl::String*(*)(void*,game_stl::String*,std::uint32_t);
    Lookup lookup=(*static_cast<Lookup**>(manager))[5];
    const auto id=Mode_ID_ZB(mode);
    game_stl::String name;
    // Signature from call sites 140487d3e/140487f38: rcx manager,
    // rdx 0x20-byte result, r8d mode ID; rax returned string address.
    auto* source=lookup(foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Subgame_Mode),&name,id);
    value->RefCount=0;
    engine::lua::Initialize_String_Header(value);
    leaf::Copy_String_Construct(&value->Value,source);
    Retain_ZB(value);
    game_stl::Tidy(&name);
    return value;
}
}
namespace leaf {
void Select_Global_Preview_Scenario_ZB(std::int32_t index) {
    Select_Preview_Scenario_YW(engine::ui::HUD_Field<void,0x0>(),index);
}
REIMPL_REPLACE(0x1400378e0,leaf::Select_Global_Preview_Scenario_ZB);

void Initialize_Execution_Stores_ZB(void* self) {
    auto* system=static_cast<Execution_ZB*>(self);
    if(system->FreeStore) Shutdown_Owned_Script_YV(system->FreeStore);
    const auto mode=system->Context->Mode;
    if(mode>=0 && mode<=2) {
        void* value=nullptr;
        void* storage=game_stl::Game_New(mode==0?0x150:0x138);
        if(storage) {
            if(mode==0) value=Construct_Galactic_Free_Store_XV(storage,self);
            else if(mode==1) value=Construct_Land_Free_Store_DC(storage,self);
            else value=Construct_Space_Free_Store_DC(storage,self);
        }
        if(system->FreeStore!=value) {
            if(system->FreeStore) Release_ZB(system->FreeStore);
            system->FreeStore=value;
            if(value) Retain_ZB(value);
        }
    }
    auto* tasks=static_cast<Build_Tasks_ZB*>(game_stl::Game_New(0x48));
    if(tasks) {
        tasks->Count=0; tasks->Previous=nullptr; tasks->Unknown18=nullptr; tasks->Unknown20=nullptr;
        tasks->Previous=&tasks->Next; tasks->Unknown28=nullptr;
        tasks->Next=&tasks->Next;
        engine::ai::Install_Build_Task_Reference_List_Table(tasks);
        tasks->References=1; tasks->Tag=-999; tasks->Unknown40=nullptr;
        tasks->Unknown20=nullptr; tasks->Unknown18=nullptr;
    }
    system->Tasks=tasks;
}
REIMPL_REPLACE(0x1405250c0,leaf::Initialize_Execution_Stores_ZB);

void Release_Execution_Stores_ZB(void* self) {
    auto* system=static_cast<Execution_ZB*>(self);
    // Signature from call site 14052674e: rcx Tasks, edx=1, slot 1.
    if(system->Tasks) (*static_cast<void(***)(void*,std::uint32_t)>(system->Tasks))[1](system->Tasks,1);
    system->Tasks=nullptr;
    if(system->FreeStore) Shutdown_Owned_Script_YV(system->FreeStore);
    if(system->FreeStore) { Release_ZB(system->FreeStore); system->FreeStore=nullptr; }
    if(system->Context->Mode==0) Snapshot_Global_Qword_RX();
    // Signature from call site 140526797: deleting destructor, rcx Owned, edx=1.
    if(system->Owned) (*static_cast<void*(***)(void*,std::uint32_t)>(system->Owned))[0](system->Owned,1);
    system->Owned=nullptr;
}
REIMPL_REPLACE(0x140526730,leaf::Release_Execution_Stores_ZB);

void Send_Player_Quit_Event_ZB(void* self,void* player) {
    if(!engine::ai::Scoring_Script_State(self)) return;
    if(!player) return;
    auto* manager=static_cast<Scoring_ZB*>(self);
    leaf_f::Log_Masked_Formatted(8,"%s -- PID: %d\n","TheGameScoringManagerClass::Send_Player_Quit_Event",static_cast<Player_ZB*>(player)->ID);
    auto* value=static_cast<luascript::LuaVar*>(Get_Player_Result_QQ(player,manager->Script));
    luascript::LuaVar* result;
    auto* table=Wrap_Player_ZB(value,&result);
    Invoke_Named_Callback_YW(manager->Script,reinterpret_cast<void**>(&result),"Player_Quit_Event",table,0);
    if(result) Release_ZB(result);
    Queue_And_Release_ZB(&table);
}
REIMPL_REPLACE(0x140488190,leaf::Send_Player_Quit_Event_ZB);

void Send_Game_Mode_Ending_Event_ZB(void* self,void* mode) {
    if(!engine::ai::Scoring_Script_State(self)) return;
    auto* manager=static_cast<Scoring_ZB*>(self);
    leaf_f::Log_Masked_Formatted(8,"%s\n","TheGameScoringManagerClass::Send_Game_Mode_Ending_Signal");
    auto* value=Mode_String_ZB(mode);
    luascript::LuaVar* result;
    auto* table=Wrap_Player_ZB(value,&result);
    Invoke_Named_Callback_YW(manager->Script,reinterpret_cast<void**>(&result),"Game_Mode_Ending_Event",table,0);
    if(result) Release_ZB(result);
    Queue_And_Release_ZB(&table);
    if(value) Release_ZB(value);
}
REIMPL_REPLACE(0x140487cd0,leaf::Send_Game_Mode_Ending_Event_ZB);

void Send_Game_Mode_Starting_Event_ZB(void* self,void* mode) {
    if(!engine::ai::Scoring_Script_State(self)) return;
    auto* manager=static_cast<Scoring_ZB*>(self);
    leaf_f::Log_Masked_Formatted(8,"%s\n","TheGameScoringManagerClass::Send_Game_Mode_Starting_Signal");
    auto* value=Mode_String_ZB(mode);
    luascript::LuaVar* result;
    auto* table=Wrap_Player_ZB(value,&result);
    const auto id=Mode_ID_ZB(mode);
    luascript::LuaString* map;
    // Allocation precedes selecting the source field on the original path.
    if(id==0) map=New_String_ZB(&static_cast<Mode_ZB*>(mode)->GalacticMap);
    else {
        leaf::Debug_Printf_RZ("TheGameScoringManagerClass::Send_Game_Mode_Starting_Signal - map name is %s\012",static_cast<Mode_ZB*>(mode)->Map.c_str());
        map=New_String_ZB(&static_cast<Mode_ZB*>(mode)->Map);
    }
    Push_Temporary_ZB(table,map,&result);
    Invoke_Named_Callback_YW(manager->Script,reinterpret_cast<void**>(&result),"Game_Mode_Starting_Event",table,0);
    if(result) Release_ZB(result);
    Queue_And_Release_ZB(&table);
    if(value) Release_ZB(value);
}
REIMPL_REPLACE(0x140487ec0,leaf::Send_Game_Mode_Starting_Event_ZB);

void** Get_Game_Stat_For_Control_ID_ZB(void* self,void** result,void* player,const void* control,std::uint8_t flag) {
    *result=nullptr;
    auto* vm=engine::ai::Scoring_Script_State(self);
    if(!player || !control || !vm) return result;
    leaf_f::Log_Masked_Formatted(8,"%s -- CID: %s, FT: %d\n","TheGameScoringManagerClass::Get_Game_Stat_For_Control_ID",static_cast<const game_stl::String*>(control)->c_str(),static_cast<std::uint32_t>(flag));
    struct Query {lua50::lua_State* State;void* Script;void* Player;const void* Control;std::uint8_t Flag;void* Value;};
    Query query{vm,static_cast<Scoring_ZB*>(self)->Script,player,control,flag,nullptr};
    // Hold the one returned reference until the argument pool and protected VM
    // frame have unwound. An exception during either step must not publish it.
    engine::lua::With_Reference(query.Value,[&] {
        engine::ai::Run_Scoring_Operation(self,+[](void* raw)->std::uint32_t {
            auto& q=*static_cast<Query*>(raw);
            auto* player_var=static_cast<luascript::LuaVar*>(Get_Player_Result_QQ(q.Player,q.Script));
            auto* args=luascript::Return_Variable(nullptr,player_var);
            if(!args) return 0;
            args->AddRef();
            engine::lua::With_Reference(args,[&] {
                auto* text=static_cast<luascript::LuaVar*>(engine::lua::New_String_Copy(q.Control));
                if(!text) return;
                luascript::Push(args,text);
                auto* flag_var=luascript::New_Bool(q.Flag!=0);
                if(!flag_var) return;
                *reinterpret_cast<std::uint8_t*>(&flag_var->Value)=q.Flag;
                luascript::Push(args,flag_var);
                const auto top=lua_gettop(q.State);
                Invoke_Named_Callback_YW(q.Script,&q.Value,"Get_Game_Stat_For_Control_ID",args,0);
                // Reporting a failed lua_pcall leaves its error object on the VM stack.
                if(lua_gettop(q.State)>top) lua_settop(q.State,top);
                Queue_Sole_Reference_UQ(&args,0,0,0);
            });
            return 1;
        },&query);
        *result=query.Value;
        query.Value=nullptr;
    });
    return result;
}
REIMPL_REPLACE(0x140485760,leaf::Get_Game_Stat_For_Control_ID_ZB);

void Shutdown_Script_Globals_ZB() {
    Free_Script_Pool_YX(); Destroy_Global_Reference_List_OD();
    auto* head=*engine::lua::Instance_Registry_Field<foundation::IdentityNode*,0x8>();
    auto* node=head->next;
    void* callback=engine::lua::Script_Debug_Observer();
    while(node!=head) {
        if(callback) {
            // Signature from call site 140248c92: rcx callback, rdx node value, slot 7.
            (*static_cast<void(***)(void*,std::uint64_t)>(callback))[7](callback,node->value);
            head=*engine::lua::Instance_Registry_Field<foundation::IdentityNode*,0x8>();
            callback=engine::lua::Script_Debug_Observer();
        }
        node=node->next;
    }
    foundation::clear_identity_map(engine::lua::Instance_Registry_Field<foundation::IdentityMap>());
    Reset_Lua_Debugger_State_CU();
    engine::lua::Destroy_Signal_Wrapper_Cache();
    engine::lua::Destroy_Script_Proxy_Cache();
}
REIMPL_REPLACE(0x140248c60,leaf::Shutdown_Script_Globals_ZB);
} // namespace leaf

namespace {
struct Invasion_Event_ZB { void* Vtable; std::uint8_t Flag; };
static_assert(offsetof(Invasion_Event_ZB,Flag)==8);
struct Event_Type_ZB { void* Unknown; Event_Type_ZB* Parent; };
static_assert(offsetof(Event_Type_ZB,Parent)==8);
struct Invasion_Status_ZB { std::uint8_t Pad[0x10]; std::uint8_t Flag; std::uint8_t Received; };
static_assert(offsetof(Invasion_Status_ZB,Flag)==0x10);
static_assert(offsetof(Invasion_Status_ZB,Received)==0x11);
struct Particle_Info_ZB { std::uint8_t Pad[0x410]; std::int32_t Index; };
static_assert(offsetof(Particle_Info_ZB,Index)==0x410);
struct Particle_ZB { std::uint8_t Pad[0x118]; Particle_Info_ZB* Info; };
static_assert(offsetof(Particle_ZB,Info)==0x118);
struct Particle_Owner_ZB {
    std::uint8_t Pad[0xd0]; Particle_ZB** First; Particle_ZB** Last;
    void* Capacity; std::uint32_t Selected;
};
static_assert(offsetof(Particle_Owner_ZB,First)==0xd0);
static_assert(offsetof(Particle_Owner_ZB,Last)==0xd8);
static_assert(offsetof(Particle_Owner_ZB,Selected)==0xe8);
struct Story_Victory_ZB { std::uint8_t Pad[0x50]; game_stl::String Faction; game_stl::String Immediate; };
static_assert(offsetof(Story_Victory_ZB,Faction)==0x50);
static_assert(offsetof(Story_Victory_ZB,Immediate)==0x70);
struct Victory_Record_ZB {
    std::uint32_t Kind; std::uint32_t Player; std::int32_t Frames; std::uint32_t Unknown0c;
    float Unknown10; std::uint8_t Flag14; std::uint8_t Immediate; std::uint8_t Pad16[2];
    game_stl::Vector<game_stl::String> Names;
};
static_assert(sizeof(Victory_Record_ZB)==0x30);
static_assert(offsetof(Victory_Record_ZB,Kind)==0);
static_assert(offsetof(Victory_Record_ZB,Player)==4);
static_assert(offsetof(Victory_Record_ZB,Frames)==8);
static_assert(offsetof(Victory_Record_ZB,Unknown0c)==0xc);
static_assert(offsetof(Victory_Record_ZB,Unknown10)==0x10);
static_assert(offsetof(Victory_Record_ZB,Flag14)==0x14);
static_assert(offsetof(Victory_Record_ZB,Immediate)==0x15);
static_assert(offsetof(Victory_Record_ZB,Names)==0x18);
struct Mode_Manager_ZB { std::uint8_t Pad[0x28]; void* Deferred; };
static_assert(offsetof(Mode_Manager_ZB,Deferred)==0x28);
struct Script_Error_ZB { std::uint8_t Pad[0x121]; std::uint8_t Error; };
static_assert(offsetof(Script_Error_ZB,Error)==0x121);
// LuaVar slots 0/1/4: shared header declares reference counting and type-info.
luascript::LuaNumber* Read_Number_ZB(void* script,const char* name) {
    auto* value=static_cast<luascript::LuaVar*>(leaf::Forward_Object58_Flag_Entry(script,const_cast<char*>(name),0));
    luascript::LuaNumber* number=nullptr;
    if(value) {
        Retain_ZB(value);
        if(luascript::Is_Kind_Of(value,0x140a157c0)) {
            Retain_ZB(value); number=static_cast<luascript::LuaNumber*>(value);
        }
        Release_ZB(value);
    }
    return number;
}
}
namespace leaf {
void Handle_Invasion_Signal_ZB(void* self,std::uintptr_t source,std::uint32_t event,void* data) {
    if(data) {
        // Signature from call site 140511c13: rcx=data, untouched entry rdx/r8/r9.
        using Type=Event_Type_ZB*(*)(void*,std::uintptr_t,std::uint32_t,void*);
        auto* type=(*static_cast<Type**>(data))[0](data,source,event,data);
        while(type && type!=static_cast<const void*>(engine::signals::Invasion_Result_Type())) type=type->Parent;
        if(!type) data=nullptr;
    }
    if(event==0xf) {
        if(data) {
            auto* status=static_cast<Invasion_Status_ZB*>(self);
            status->Flag=static_cast<Invasion_Event_ZB*>(data)->Flag;
            status->Received=1;
            Detach_Typed_Memberships_SW(reinterpret_cast<std::uintptr_t>(statics::Signal_Generator()),reinterpret_cast<std::uintptr_t>(self)==0x30?nullptr:self);
        }
    } else if(event==0x13 || event==0x14) {
        void* object=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(static_cast<std::uint8_t*>(self)-0x30));
        Invoke_GUI_Command_YV(object,event==0x13?8:9,nullptr,0);
    }
}
REIMPL_REPLACE(0x140511bf0,leaf::Handle_Invasion_Signal_ZB);

bool Remove_Particle_By_Index_ZB(void* self,std::int32_t index) {
    const auto thread=(*reimpl::at<std::uint32_t(*)()>(reimpl::Import::KERNEL32_GetCurrentThreadId))();
    if(thread==*engine::threading::Main_Id_Field<std::uint32_t>() && *engine::graphics::Render_Pass_Active_Field<std::uint8_t>()) return false;
    auto* owner=static_cast<Particle_Owner_ZB*>(self);
    const auto count=static_cast<std::uint64_t>(owner->Last-owner->First);
    for(std::uint32_t i=0;i<count;++i) {
        if(owner->First[i]->Info->Index!=index) continue;
        Clear_Particle_Dependencies_ZA(self,static_cast<std::int32_t>(i));
        auto** end=owner->Last;
        auto** source=owner->First+i+1;
        if(source!=end) {
            do {
                auto*& destination=source[-1];
                if(destination!=*source) {
                    if(destination) Release_ZB(destination);
                    destination=*source;
                    if(destination) Retain_ZB(destination);
                }
                ++source;
            } while(source!=end);
            end=owner->Last;
        }
        if(end[-1]) { Release_ZB(end[-1]); end=owner->Last; }
        owner->Last=end-1;
        break;
    }
    for(std::uint32_t i=0;i<static_cast<std::uint64_t>(owner->Last-owner->First);++i)
        leaf::Set_Inner_410_And_Refresh(owner->First[i],i);
    if(owner->Last!=owner->First) owner->Selected=0;
    return true;
}
REIMPL_REPLACE(0x1401728b0,leaf::Remove_Particle_By_Index_ZB);

void Force_Story_Victory_ZB(void* self) {
    auto* story=static_cast<Story_Victory_ZB*>(self);
    const bool trace=engine::development::Background()&&(engine::development::Environment("EAW_FORK_UTAPAU_COMPOUND")=="1"||!engine::development::Environment("EAW_FORK_INTIMIDATION").empty());
    if(trace)std::fprintf(stderr,"Fork compound faction: name=%s\n",story->Faction.c_str());
    if(!story->Faction.Size) return;
    auto* faction=Find_Named_Element_Entry((&engine::factions::Primary()),&story->Faction);
    if(!faction) {
        Story_Log_Printf_NL("STORY REWARD - WARNING! Unable to find faction %s to force victory\015\012",story->Faction.c_str());
        return;
    }
    auto* player=leaf_c::Find_By_Key68(reinterpret_cast<leaf_c::KeyedArrayOwner*>(::players::Primary_Field<void>()),faction);
    if(!player) {
        Story_Log_Printf_NL("STORY REWARD - WARNING! Unable to find player of faction %s to force victory\015\012",story->Faction.c_str());
        return;
    }
    Victory_Record_ZB record;
    record.Kind=0x10;record.Player=static_cast<Player_ZB*>(static_cast<void*>(player))->ID;
    if(trace)std::fprintf(stderr,"Fork compound faction player: id=%d\n",record.Player);
    record.Frames=static_cast<std::int32_t>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x20>()*7);
    record.Unknown0c=0;record.Unknown10=0.0f;record.Flag14=0;record.Immediate=0;
    record.Names={nullptr,nullptr,nullptr};
    if(story->Immediate.Size && foundation::Parse_Integer(story->Immediate.c_str())) {
        record.Frames=*engine::simulation::Synchronizer_Field<std::int32_t,0x20>();record.Immediate=1;
    }
    End_All_Deferred_Pairs_YV((*engine::modes::Manager_Field<Mode_Manager_ZB*,0x38>())->Deferred,0);
    Append_Element48_Or_Grow_Entry((*engine::modes::Manager_Field<Mode_Manager_ZB*,0x38>())->Deferred,reinterpret_cast<std::uintptr_t>(&record));
    ::leaf::Lookup_Through_Inner_Value(engine::modes::Manager_Field<void,0x0>(),0x10,static_cast<Player_ZB*>(static_cast<void*>(player))->ID);
    Story_Log_Printf_NL("STORY REWARD - Victory for faction %s\015\012",story->Faction.c_str());
    if(record.Names.First) {
        for(auto* name=record.Names.First;name!=record.Names.Last;++name) game_stl::Tidy(name);
        game_stl::Free_Storage(&record.Names);
    }
}
REIMPL_REPLACE(0x140462b70,leaf::Force_Story_Victory_ZB);

void Service_Global_Script_ZB() {
    void* script=engine::lua::Global_Service_Script();
    if(!script || !engine::lua::Global_Service_Enabled()) return;
    auto* rate=Read_Number_ZB(script,engine::lua::binding_names::ServiceRate);
    auto* last=Read_Number_ZB(engine::lua::Global_Service_Script(),engine::lua::binding_names::LastService);
    const float now=static_cast<float>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>())/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    if(rate && (!last || static_cast<double>(now)-last->Value>rate->Value)) {
        Resume_Script_Threads_YZ(engine::lua::Global_Service_Script());
        script=engine::lua::Global_Service_Script();
        if(static_cast<Script_Error_ZB*>(script)->Error) {
            Release_ZB(script);
            engine::lua::Global_Service_Script()=nullptr;
            engine::lua::Global_Service_Enabled()=0;
            if(last) Release_ZB(last);
            Release_ZB(rate);
            return;
        }
        if(!last) {
            last=static_cast<luascript::LuaNumber*>(game_stl::Game_New(0x18));
            if(last) { last->RefCount=0;engine::lua::Initialize_Number_Header(last);Retain_ZB(last); }
        }
        last->Value=static_cast<double>(now);
        Forward_Object58_Two_Pointers_Entry(engine::lua::Global_Service_Script(),last,const_cast<char*>(engine::lua::binding_names::LastService));
    }
    if(last) Release_ZB(last);
    if(rate) Release_ZB(rate);
}
REIMPL_REPLACE(0x14001dc60,leaf::Service_Global_Script_ZB);
}

namespace {
struct Vector2_ZB { float X,Y; };
struct Vector3_ZB { float X,Y,Z; };
static_assert(offsetof(Vector2_ZB,X)==0);
static_assert(offsetof(Vector2_ZB,Y)==4);
static_assert(offsetof(Vector3_ZB,X)==0);
static_assert(offsetof(Vector3_ZB,Y)==4);
static_assert(offsetof(Vector3_ZB,Z)==8);
struct Nebula_State_ZB {
    std::uint8_t Pad[0x104]; std::int32_t LastNebula;
    std::uint8_t Pad108[0x14]; float Current,Target,Velocity;
    std::uint32_t Unknown128; float Speed;
};
static_assert(offsetof(Nebula_State_ZB,LastNebula)==0x104);
static_assert(offsetof(Nebula_State_ZB,Current)==0x11c);
static_assert(offsetof(Nebula_State_ZB,Target)==0x120);
static_assert(offsetof(Nebula_State_ZB,Velocity)==0x124);
static_assert(offsetof(Nebula_State_ZB,Speed)==0x12c);
struct Type_ZB {
    std::uint8_t Pad[0x57]; std::uint8_t Nebula;
    std::uint8_t Pad58[0x30]; std::uint8_t Flag88,Flag89;
    std::uint8_t Pad8a[0x6e]; game_stl::String Name;
    std::uint8_t Pad118[0xca0]; Type_ZB* Base;
};
static_assert(offsetof(Type_ZB,Nebula)==0x57);
static_assert(offsetof(Type_ZB,Flag88)==0x88);
static_assert(offsetof(Type_ZB,Flag89)==0x89);
static_assert(offsetof(Type_ZB,Name)==0xf8);
static_assert(offsetof(Type_ZB,Base)==0xdb8);
struct Owner_Mode_ZB { std::uint8_t Pad[0x20]; void* Mode; };
static_assert(offsetof(Owner_Mode_ZB,Mode)==0x20);
struct Dirty_ZB { std::uint8_t Pad[8]; std::uint8_t Dirty; };
static_assert(offsetof(Dirty_ZB,Dirty)==8);
struct Object_ZB {
    std::uint8_t Pad[0x50]; std::uint32_t ID; std::uint8_t Pad54[0x24];
    Vector3_ZB Position; Vector3_ZB Angles;
    std::uint8_t Pad90[0x60]; Nebula_State_ZB* State;
    std::uint8_t Padf8[0x110]; Dirty_ZB* Dirty;
    std::uint8_t Pad210[0x88]; Type_ZB* Type; void* Model;
    std::uint8_t Pad2a8[0x10]; Owner_Mode_ZB* Owner;
    std::uint8_t Pad2c0[0xe0]; std::uint8_t Flags3a0;std::uint8_t Flags3a1;
};
static_assert(offsetof(Object_ZB,ID)==0x50);
static_assert(offsetof(Object_ZB,Position)==0x78);
static_assert(offsetof(Object_ZB,Angles)==0x84);
static_assert(offsetof(Object_ZB,State)==0xf0);
static_assert(offsetof(Object_ZB,Dirty)==0x208);
static_assert(offsetof(Object_ZB,Type)==0x298);
static_assert(offsetof(Object_ZB,Model)==0x2a0);
static_assert(offsetof(Object_ZB,Owner)==0x2b8);
static_assert(offsetof(Object_ZB,Flags3a0)==0x3a0);
static_assert(offsetof(Object_ZB,Flags3a1)==0x3a1);
struct Behavior_ZB { std::uint8_t Pad[0x28]; void* Owner; };
static_assert(offsetof(Behavior_ZB,Owner)==0x28);
struct Registry_ZB { std::uint8_t Pad[0x18]; void* Registry; };
static_assert(offsetof(Registry_ZB,Registry)==0x18);
// 0x48 bytes: constructor 1405c8a30 writes through +0x47;
// Update stack [rbp-39..rbp+0f], vector at [rbp-59..rbp-41].
struct Ellipse_Query_ZB {
    std::uint64_t Reserved;Vector2_ZB Direction,Start,End;
    float StartTime,EndTime;std::uint32_t OwnerID,Mask;
    std::uint64_t Unknown30;std::uint32_t Unknown38;std::uint8_t Pad3c[4];
    game_stl::Vector<std::uint32_t>* Results;
};
static_assert(sizeof(Ellipse_Query_ZB)==0x48);
static_assert(offsetof(Ellipse_Query_ZB,Reserved)==0);
static_assert(offsetof(Ellipse_Query_ZB,Direction)==8);
static_assert(offsetof(Ellipse_Query_ZB,Start)==0x10);
static_assert(offsetof(Ellipse_Query_ZB,End)==0x18);
static_assert(offsetof(Ellipse_Query_ZB,StartTime)==0x20);
static_assert(offsetof(Ellipse_Query_ZB,EndTime)==0x24);
static_assert(offsetof(Ellipse_Query_ZB,OwnerID)==0x28);
static_assert(offsetof(Ellipse_Query_ZB,Mask)==0x2c);
static_assert(offsetof(Ellipse_Query_ZB,Results)==0x40);
struct Cell_Objects_ZB { Object_ZB** Items;std::uint8_t Pad08[0x20];std::int8_t Count; };
static_assert(offsetof(Cell_Objects_ZB,Items)==0);
static_assert(offsetof(Cell_Objects_ZB,Count)==0x28);
#pragma pack(push,4)
struct Cell_ZB { Cell_Objects_ZB* Objects;std::uint8_t Pad08[0x14]; };
#pragma pack(pop)
static_assert(sizeof(Cell_ZB)==0x1c);
struct Grid_ZB { std::int32_t Width,Height;float CellWidth,CellHeight,OffsetX,OffsetY; Cell_ZB* Cells; };
static_assert(offsetof(Grid_ZB,Width)==0);
static_assert(offsetof(Grid_ZB,Height)==4);
static_assert(offsetof(Grid_ZB,CellWidth)==8);
static_assert(offsetof(Grid_ZB,CellHeight)==0xc);
static_assert(offsetof(Grid_ZB,OffsetX)==0x10);
static_assert(offsetof(Grid_ZB,OffsetY)==0x14);
static_assert(offsetof(Grid_ZB,Cells)==0x18);
}
namespace leaf {
std::uint32_t Update_Nebula_Behavior_ZB(void* self,void* object,std::int32_t frame) {
    static_cast<::BehaviorClass*>(self)->BehaviorClass::Update(static_cast<::GameObjectClass*>(object), frame);
    auto* target=static_cast<Object_ZB*>(object);
    auto* state=target ? target->State : nullptr;
    if(!state) return ::BehaviorClass::kUpdateResult;
    const float speed=state->Speed*2.0f; // .rdata 1408007d4
    const float t=speed * *engine::simulation::Synchronizer_Field<float,0x24>();
    const float factor=1.0f/(((t*0.48f)*t+(t+1.0f))+((t*0.235f)*t)*t);
    const float difference=state->Current-state->Target;
    const float movement=(difference*speed+state->Velocity)* *engine::simulation::Synchronizer_Field<float,0x24>();
    state->Current=(movement+difference)*factor+state->Target;
    state->Velocity=(state->Velocity-movement*speed)*factor;
    if(!::leaf::Ratio_104_Below_Limit_Entry(state)) {
        void* owner=static_cast<Behavior_ZB*>(self)->Owner;
        // Signature from call site 140437c85: rcx owner, edx interface 1, slot 2.
        void* behavior=(*static_cast<void*(***)(void*,std::uint32_t)>(owner))[2](owner,1);
        bool enabled=true;
        if(behavior) {
            // Signature from call site 140437c95: rcx behavior, slot 86, AL predicate.
            enabled=!(*static_cast<bool(***)(void*)>(behavior))[86](behavior);
        }
        void* game=*engine::modes::Manager_Field<void*,0x38>();
        // Signature from call site 140437cb0: rcx game, slot 71, RAX object.
        void* system=(*static_cast<void*(***)(void*)>(game))[71](game);
        void* scanner=system?::leaf::Find_Element_By_Key_Int_20_Entry(system,8):nullptr;
        bool found=false;
        if(scanner && enabled) {
            game_stl::Vector<std::uint32_t> ids{nullptr,nullptr,nullptr};
            Ellipse_Query_ZB query;
            leaf_h::Init_Sentinel_Record(reinterpret_cast<leaf_h::SentinelRecord*>(&query));
            query.Start={target->Position.X,target->Position.Y};query.End=query.Start;
            Vector2_ZB direction;
            query.Direction.X=Degrees_To_Cos_Sin_LB_Entry(&target->Angles,&direction.X)[0];
            query.Direction.Y=Degrees_To_Cos_Sin_LB_Entry(&target->Angles,&direction.X)[1];
            query.OwnerID=target->ID;
            query.StartTime=static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>());query.EndTime=query.StartTime;
            query.Results=&ids;query.Mask=0x3fffff;query.Reserved=0;
            Query_Swept_Ellipse_YW(scanner,&query);
            for(std::uint32_t i=0;i<static_cast<std::uint64_t>(ids.Last-ids.First);++i) {
                auto* candidate=static_cast<Object_ZB*>(collision::Find_Object_By_Id((*engine::modes::Manager_Field<Registry_ZB*,0x38>())->Registry,ids.First[i]));
                if(candidate && candidate->Type && candidate->Type->Nebula) {
                    leaf::Debug_Printf_RZ("Object %s entered Nebula\012",target->Type->Name.c_str());
                    const auto now=*engine::simulation::Synchronizer_Field<std::int32_t,0x0>();
                    engine::application::Observe_Ion_Nebula(object,candidate,now,state->LastNebula);
                    if(state->LastNebula==-1) {
                        // Bracket only the synchronous cancellation on first contact.
                        // A timer renewal or a later casualty cannot identify its source.
                        static const bool trace=engine::development::Background() &&
                            engine::development::Environment("EAW_FORK_ARENA_READER")=="1" &&
                            engine::development::Environment("EAW_FORK_ABILITY_SUITE")=="1" &&
                            engine::development::Environment("EAW_FORK_LURE_RESTART")=="1";
                        const bool observe=trace && target->Type && !std::strcmp(target->Type->Name.c_str(),"A-WING");
                        const auto id=target->ID;
                        if(observe) std::fprintf(stderr,"Arena Lure nebula enter: tick=%d actor=%u obstacle=%u x=%.9g y=%.9g ox=%.9g oy=%.9g\n",
                            now,id,candidate->ID,target->Position.X,target->Position.Y,candidate->Position.X,candidate->Position.Y);
                        Cancel_Enabled_Unit_Abilities_WA(self,object);
                        if(observe) std::fprintf(stderr,"Arena Lure nebula exit-dispatch: tick=%d actor=%u\n",now,id);
                        state->Target=1.0f;
                    }
                    state->LastNebula=now;found=true;break;
                }
            }
            if(ids.First) game_stl::Deallocate_Bytes(ids.First,static_cast<std::uint64_t>(reinterpret_cast<std::uintptr_t>(ids.End)-reinterpret_cast<std::uintptr_t>(ids.First))&~std::uint64_t{3});
            if(found) return 0x650000;
        }
        const auto last=state->LastNebula;state->LastNebula=-1;
        if(last!=-1) {
            engine::application::Observe_Ion_Nebula(object,nullptr,*engine::simulation::Synchronizer_Field<std::int32_t,0x0>(),last);
            Notify_Active_Abilities_WC(object);state->Target=0.0f;
        }
    } else if(1.0f>state->Target) { state->Current=1.0f;state->Target=1.0f;state->Velocity=0.0f; }
    return 0x650000;
}
REIMPL_REPLACE(0x140437b60,leaf::Update_Nebula_Behavior_ZB);

void Remove_Object_From_Terrain_Grid_ZB(void*,void* object) {
    if(!object) return;
    auto* target=static_cast<Object_ZB*>(object);
    void* preview=nullptr;
    if(*engine::modes::Manager_Field<std::uint8_t,0xb0>()) {
        void* mode=target->Owner->Mode;
        if(mode && Mode_ID_ZB(mode)==1) preview=mode;
    }
    if(Mode_ID_ZB(target->Owner->Mode)!=1) return;
    const float x=target->Position.X,y=target->Position.Y;
    if(!target->Type) return;
    auto* type=target->Type->Base?target->Type->Base:target->Type;
    float width,height,left,bottom;
    if(!(target->Flags3a1&8)) {
        width=Get_Model_Width_YW(type);height=Get_Scaled_Model_Radius_YV(type);
        left=Get_Type_Height_YX(type);bottom=Get_Type_Minimum_Extent_YZ(type);
        reimpl::original<float(*)(void*)>(0x140372f60)(type);
    } else {
        if(!target->Model) return;
        void* model=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(target->Model));
        float bounds[6]; // rsp+58..6f, constructor writes a 3D center and extents.
        Update_Renderable_Bounds_OW(model,bounds);
        left=bounds[0]-bounds[3];bottom=bounds[1]-bounds[4];width=bounds[3]*2.0f;height=bounds[4]*2.0f;
    }
    auto* grid=reinterpret_cast<Grid_ZB*>(&engine::modes::Terrain_Grid());
    for(float dx=0.0f;dx<width;dx+=10.0f) {
        for(float dy=0.0f;dy<height;dy+=10.0f) {
            // Original float order: (pi*2)/360, then multiply degrees.
            const float angle=((3.1415927410125732421875f*2.0f)/360.0f)*target->Angles.Z;
            std::uint32_t bits;std::memcpy(&bits,&angle,4);
            const bool small=(bits&0x7f800000)<=0x1d000000;
            const float cosine=small?1.0f:foundation::Cosine(angle);
            const float sine=small?angle:foundation::Sine(angle);
            const float px=dx+left,py=dy+bottom;
            const auto column=_mm_cvttss_si32(_mm_set_ss((((cosine*px-sine*py)+x)+grid->OffsetX)/grid->CellWidth));
            const auto row=_mm_cvttss_si32(_mm_set_ss((((sine*px+cosine*py)+y)+grid->OffsetY)/grid->CellHeight));
            if(column<0 || column>=grid->Width || row<0 || row>=grid->Height) continue;
            auto* cell=grid->Cells+static_cast<std::int32_t>(static_cast<std::uint32_t>(row)*static_cast<std::uint32_t>(grid->Width)+static_cast<std::uint32_t>(column));
            if(!cell || !reimpl::original<bool(*)(void*,void*)>(0x14059efa0)(cell,object)) continue;
            Recompute_Flags_KT(cell,object);
            if(!preview) continue;
            bool all_hidden=true;
            if(cell->Objects) {
                for(std::int8_t i=0;i<cell->Objects->Count;++i) {
                    if(!(cell->Objects->Items[i]->Flags3a0&2)) { all_hidden=false;break; }
                }
            }
            if(!all_hidden) continue;
            float color[4];
            engine::graphics::Color_Set<void*(*)(void*,float,float,float,float)>(color,0.0f,1.0f,0.0f,1.0f);
            Set_Terrain_Cell_Color_RO(preview,cell,1,nullptr);

        }
    }
    if(target->Dirty) target->Dirty->Dirty=0;
}
REIMPL_REPLACE(0x1404f9100,leaf::Remove_Object_From_Terrain_Grid_ZB);
}

namespace {
struct Intrusive_Object_ZB { std::uint8_t Pad[0x18]; std::uint8_t Membership[0x20];std::uint8_t Signals[8]; };
static_assert(offsetof(Intrusive_Object_ZB,Membership)==0x18);
static_assert(offsetof(Intrusive_Object_ZB,Signals)==0x38);
struct Reference_List_ZB { void* Vtable;void* Sentinel;void* First; };
static_assert(offsetof(Reference_List_ZB,Sentinel)==8);
static_assert(offsetof(Reference_List_ZB,First)==0x10);
struct Movement_Context_ZB { std::uint8_t Pad[0xf0];void* Owner; };
static_assert(offsetof(Movement_Context_ZB,Owner)==0xf0);
struct Land_Status_ZB {
    std::uint8_t Pad[0x10];std::uint8_t Finished;std::uint8_t Pad11[7];Object_ZB* Target;
    std::uint8_t Pad20[5];std::uint8_t Followup;std::uint8_t CancelOnOwner;std::uint8_t Pad27;
    Reference_List_ZB* All;Reference_List_ZB* Moving;void* Unknown38;void* Unknown40;
    void* Callback;void* Arguments;std::uint32_t Flags;
};
static_assert(offsetof(Land_Status_ZB,Finished)==0x10);
static_assert(offsetof(Land_Status_ZB,Target)==0x18);
static_assert(offsetof(Land_Status_ZB,Followup)==0x25);
static_assert(offsetof(Land_Status_ZB,CancelOnOwner)==0x26);
static_assert(offsetof(Land_Status_ZB,All)==0x28);
static_assert(offsetof(Land_Status_ZB,Moving)==0x30);
static_assert(offsetof(Land_Status_ZB,Callback)==0x48);
static_assert(offsetof(Land_Status_ZB,Arguments)==0x50);
static_assert(offsetof(Land_Status_ZB,Flags)==0x58);
struct Space_Status_ZB {
    std::uint8_t Pad[0x10];std::uint8_t Finished,CancelOnOwner;std::uint8_t Pad12[0xe];
    Object_ZB* Target;void* TargetData;std::uint32_t Unknown30;std::uint32_t Flags;
    void* Unknown38;Reference_List_ZB* Moving;Reference_List_ZB* All;
};
static_assert(offsetof(Space_Status_ZB,Finished)==0x10);
static_assert(offsetof(Space_Status_ZB,CancelOnOwner)==0x11);
static_assert(offsetof(Space_Status_ZB,Target)==0x20);
static_assert(offsetof(Space_Status_ZB,TargetData)==0x28);
static_assert(offsetof(Space_Status_ZB,Flags)==0x34);
static_assert(offsetof(Space_Status_ZB,Moving)==0x40);
static_assert(offsetof(Space_Status_ZB,All)==0x48);
struct Linked_Object_ZB { std::uint8_t Pad[0x2b0];void* Link; };
static_assert(offsetof(Linked_Object_ZB,Link)==0x2b0);
bool Empty_ZB(Reference_List_ZB* list) { return list->First==&list->Sentinel; }
void* Movement_Owner_ZB(void* context) { return static_cast<Movement_Context_ZB*>(context)->Owner; }
void* Owner_Player_ZB(void* context) {
    return reimpl::original<void*(*)(void*)>(0x1405f7020)(Movement_Owner_ZB(context));
}
bool Allied_ZB(Object_ZB** target,void* context) { void* owner=Owner_Player_ZB(context);return leaf::Child_Id_Lookup_Then_Check(*target,owner,0); }
bool Should_Finish_ZB(Object_ZB** targetField,void* context,bool flag,void* base,bool reload) {
    if(!*targetField) return true;
    if(!flag) {
        void* owner=Owner_Player_ZB(context);
        if(!leaf::Child_Id_Lookup_Then_Check(*targetField,owner,0)) return true;
        if(!reimpl::original<bool(*)(void*)>(0x1405680b0)(*targetField)) return true;
    }
    auto* target=*targetField;auto* type=target->Type;
    if(type->Flag88 || type->Flag89) return false;
    if(reload) context=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(base));
    auto* player=static_cast<Player_ZB*>(Owner_Player_ZB(context));
    if(reload) target=*targetField;
    return leaf::Check_Mode_Grid_Points_PC(*engine::modes::Manager_Field<void*,0x38>(),static_cast<std::int32_t>(player->ID),target,1);
}
void Detach_Movement_Signals_ZB(void* receiver,Intrusive_Object_ZB* object) {
    for(auto signal:{9u,10u,11u,16u,26u}) {
        leaf::Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),object?object->Signals:nullptr,receiver,signal);
    }
}
luascript::LuaTable* Post_Unit_Service_ZB(void* base,void* context,void* object,void** objectField=nullptr) {
    void* script=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(Movement_Owner_ZB(context)));
    if(objectField) object=*objectField;
    auto* wrapped=static_cast<luascript::LuaVar*>(leaf::Wrap_Game_Object_RP(object,script,1));
    auto* table=luascript::Return_Variable(static_cast<luascript::LuaUserVar*>(base),wrapped);
    if(table) Retain_ZB(table);
    leaf::Invoke_GUI_Command_YV(context,0x12,table,0);
    leaf::Queue_Sole_Reference_UQ(&table,0,0,0);
    return table;
}
}
namespace leaf {
void Handle_Land_Movement_Signal_ZB(void* self,void* source,std::uint32_t event) {
    auto* status=static_cast<Land_Status_ZB*>(self);
    auto* object=source?reinterpret_cast<Intrusive_Object_ZB*>(static_cast<std::uint8_t*>(source)-0x38):nullptr;
    void* base=static_cast<std::uint8_t*>(self)-0x30;
    if(event==9) return;
    if(event==10) {
        if(!status->Moving) {status->Finished=1;return;}
        Detach_Intrusive_Membership_BP(status->Moving,object?object->Membership:nullptr);
        void* context=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(base));
        bool post=true;void* serviceObject=object;void** serviceField=nullptr;
        if(gameobject::Has_Link_Object_With_Byte_348(reinterpret_cast<GameObjectClass*>(object))) {
            serviceField=&static_cast<Linked_Object_ZB*>(static_cast<void*>(object))->Link;
            serviceObject=*serviceField;
            // Signature from call site 14073d19d: rcx linked object, edx interface 0x16, slot 2.
            void* team=(*static_cast<void*(***)(void*,std::uint32_t)>(serviceObject))[2](serviceObject,0x16);
            for(std::int32_t i=0;i<collision::Interface_Member_Count(team);++i) {
                auto* member=static_cast<Intrusive_Object_ZB*>(collision::Interface_Member_At(team,i));
                if(Value_List_Contains(status->Moving,member?member->Membership:nullptr)) post=false;
            }
        }
        if(post) {
            auto* table=Post_Unit_Service_ZB(base,context,serviceObject,serviceField);
            if(table) Release_ZB(table);
        }
        const bool flag=(status->Flags&2)!=0;
        if(!Empty_ZB(status->Moving)) return;
        if(status->Callback && status->Arguments) {status->Followup=1;return;}
        if(Should_Finish_ZB(&status->Target,context,flag,base,false)) status->Finished=1;
        return;
    }
    if(event!=11 && event!=16 && event!=26) return;
    Detach_Movement_Signals_ZB(reinterpret_cast<std::uintptr_t>(base)==0?nullptr:self,object);
    void* context=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(base));
    const bool flag=(status->Flags&2)!=0;
    if(static_cast<void*>(object)==status->Target) {
        if(event==26) {
            const bool allied=Allied_ZB(&status->Target,context);
            if(status->CancelOnOwner && !allied) {
                status->Finished=1;
                if(status->Target) {Release_ZB(status->Target);status->Target=nullptr;}
            }
            if(!flag || !allied) return;
            status->Finished=1;
        } else status->Finished=1;
        if(status->Target) {Release_ZB(status->Target);status->Target=nullptr;}
        return;
    }
    if(!status->All || !status->Moving) {status->Finished=1;return;}
    Detach_Intrusive_Membership_BP(status->Moving,object?object->Membership:nullptr);
    Detach_Intrusive_Membership_BP(status->All,object?object->Membership:nullptr);
    if(Empty_ZB(status->Moving)) {
        if(status->Callback && status->Arguments) status->Followup=1;
        else if(Should_Finish_ZB(&status->Target,context,flag,base,true)) status->Finished=1;
    }
    if(Empty_ZB(status->All)) status->Finished=1;
}
REIMPL_REPLACE(0x14073ce80,leaf::Handle_Land_Movement_Signal_ZB);

void Handle_Space_Movement_Signal_ZB(void* self,void* source,std::uint32_t event) {
    auto* status=static_cast<Space_Status_ZB*>(self);
    void* base=static_cast<std::uint8_t*>(self)-0x30;
    // Signature from call site 1407398bd: rcx primary status; slot 0 retains it.
    Retain_ZB(base);
    auto finish=[&] { Release_ZB(base); };
    auto clear=[&] {
        if(status->Target) {Release_ZB(status->Target);status->Target=nullptr;}
        status->TargetData=nullptr;
    };
    auto* object=source?reinterpret_cast<Intrusive_Object_ZB*>(static_cast<std::uint8_t*>(source)-0x38):nullptr;
    if(event==9) {finish();return;}
    if(event==10) {
        if(!status->Moving) {status->Finished=1;finish();return;}
        Detach_Intrusive_Membership_BP(status->Moving,object?object->Membership:nullptr);
        void* context=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(base));
        auto* table=Post_Unit_Service_ZB(base,context,object);
        if(Empty_ZB(status->Moving) && Should_Finish_ZB(&status->Target,context,(status->Flags&2)!=0,base,false)) status->Finished=1;
        if(table) Release_ZB(table);
        finish();return;
    }
    if(event!=11 && event!=16 && event!=26) return; // Original leaks its entry retain here.
    Detach_Movement_Signals_ZB(self,object);
    const bool flag=(status->Flags&2)!=0;
    void* context=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(base));
    if(static_cast<void*>(object)==status->Target) {
        if(event==26) {
            const bool allied=Allied_ZB(&status->Target,context);
            if(status->CancelOnOwner && !allied) {status->Finished=1;clear();}
            if(flag && allied) {status->Finished=1;clear();}
        } else {
            status->Finished=1;clear();
            Call_Each_Entry(Movement_Owner_ZB(context),11,0);
        }
        finish();return;
    }
    if(!status->All || !status->Moving) {status->Finished=1;finish();return;}
    Detach_Intrusive_Membership_BP(status->Moving,object?object->Membership:nullptr);
    Detach_Intrusive_Membership_BP(status->All,object?object->Membership:nullptr);
    if(Empty_ZB(status->Moving) && Should_Finish_ZB(&status->Target,context,flag,base,true)) status->Finished=1;
    if(Empty_ZB(status->All)) status->Finished=1;
    finish();
}
REIMPL_REPLACE(0x140739890,leaf::Handle_Space_Movement_Signal_ZB);
}

namespace {
struct Technology_ZB {game_stl::String Name;std::uint8_t Pad20[0x118];game_stl::String Icon;};
static_assert(offsetof(Technology_ZB,Name)==0);
static_assert(offsetof(Technology_ZB,Icon)==0x138);
struct Technology_Owner_ZB {
    std::uint8_t Pad[0x560];DynamicVectorClass<void*> Widgets;
    std::uint8_t Pad578[0x2390];void* Enabled;
};
static_assert(offsetof(Technology_Owner_ZB,Widgets)==0x560);
static_assert(offsetof(Technology_Owner_ZB,Enabled)==0x2908);
void* Widget_Template_ZB(std::int32_t id) { return reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id)); }
float* Widget_Size_ZB(void* widget) { return static_cast<float*>(statics::Field_Subobject_Or_Null<0x80, 0x2e0>(widget)); }
float* Widget_Position_ZB(void* widget) { return static_cast<float*>(statics::Field_Subobject_Or_Null<0x80, 0x2f8>(widget)); }
std::int32_t Truncate_ZB(float value) {return _mm_cvttss_si32(_mm_set_ss(value));}
void Append_Widget_ZB(DynamicVectorClass<void*>* vector,void* widget) {
    const auto capacity=vector->VectorMax;
    if(vector->ActiveCount>=capacity) leaf::Resize_Pointer_Vector_BV(vector,static_cast<std::uint32_t>(capacity+(capacity/10<10?10:capacity/10)),0,1);
    vector->Vector[vector->ActiveCount]=widget;++vector->ActiveCount;
}
void Set_Widget_Image_ZB(void* widget,const char* image) {
    // Signature from call sites 1402ed2ff/3e3/560: rcx widget, rdx text,
    // r8d=0; r9 holds vtable scratch. Slot 20.
    (*static_cast<void(***)(void*,const char*,std::uint32_t)>(widget))[20](widget,image,0);
}
void Set_Widget_Scale_ZB(void* widget,float scale) {
    // Signature from call sites 1402ed314/3f8/575: rcx widget, xmm1 scale;
    // rdx holds vtable scratch. Slot 8.
    (*static_cast<void(***)(void*,float)>(widget))[8](widget,scale);
}
void Set_Widget_Integer_ZB(void* widget,std::int32_t value,std::int32_t index) {
    leaf::Set_Pointer_Slot_RX(widget,reinterpret_cast<void*>(static_cast<std::intptr_t>(value)),index);
}
}
namespace leaf {
void Create_Technology_Display_ZB(void* self,std::int32_t faction,std::int32_t level) {
    auto* owner=static_cast<Technology_Owner_ZB*>(self);
    if(!owner->Enabled || faction==-1) return;
    level=static_cast<std::int32_t>(static_cast<std::uint32_t>(level)+1);
    auto* tech=(reinterpret_cast<Technology_ZB**>(engine::factions::Primary().Objects.Vector))[faction];
    game_stl::String icon;game_stl::Construct_Empty(&icon);
    Format_String_UA(&icon,"%s%d.tga",tech->Icon.c_str(),level);
    auto* localized=static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_TECH"));
    wchar_t buffer[32];
    Format_Wide_Counted_IY(buffer,32,L"%s %d",localized->c_str(),level);
    game_stl::WString title;title.Buffer[0]=0;title.Size=0;title.Capacity=7;
    std::uint64_t length=0;while(buffer[length]) ++length;
    Assign_Wide_Text_TC(&title,buffer,length);
    game_stl::String key;game_stl::Construct_Empty(&key);
    Format_String_UA(&key,"%s_BM_TECH_%d",tech->Name.c_str(),level);
    game_stl::WString description;description.Buffer[0]=0;description.Size=0;description.Capacity=7;
    Find_Or_Add_Narrow_Localization_UR(localization::Master_As<void>(),key.c_str(),&description);
    const char* texture=icon.c_str();
    void* anchor=Widget_Template_ZB(0x1e5);
    auto halfWidth=Truncate_ZB(Widget_Size_ZB(anchor)[0]/2.0f);
    void* widget=Clone_Component_YP(Widget_Template_ZB(0x1ea),0,nullptr,nullptr);
    Set_Widget_Image_ZB(widget,"e_topbar2.tga");Set_Widget_Scale_ZB(widget,1.0f);
    Set_Widget_Integer_ZB(widget,halfWidth-Truncate_ZB(Widget_Position_ZB(Widget_Template_ZB(0x1e5))[0]),1);
    Set_Widget_Integer_ZB(widget,0,3);Append_Widget_ZB(&owner->Widgets,widget);
    std::int32_t x;
    if(texture) {
        x=*engine::config::Game_Constants_Field<std::int32_t,0x13a8>()-*engine::config::Game_Constants_Field<std::int32_t,0x139c>();
        widget=Clone_Component_YP(Widget_Template_ZB(0x1ea),0,nullptr,nullptr);
        Set_Widget_Image_ZB(widget,texture);Set_Widget_Scale_ZB(widget,1.0f);
        Set_Widget_Integer_ZB(widget,x-Truncate_ZB(Widget_Position_ZB(Widget_Template_ZB(0x1e5))[0]),1);
        Set_Widget_Integer_ZB(widget,0,3);Append_Widget_ZB(&owner->Widgets,widget);
        Set_Widget_Integer_ZB(widget,*engine::config::Game_Constants_Field<std::int32_t,0x13ac>(),2);Set_Widget_Integer_ZB(widget,1,3);
        x=*engine::config::Game_Constants_Field<std::int32_t,0x13a0>()-*engine::config::Game_Constants_Field<std::int32_t,0x139c>();
    } else x=*engine::config::Game_Constants_Field<std::int32_t,0x139c>();
    const auto width=Truncate_ZB(Widget_Size_ZB(Widget_Template_ZB(0x1e6))[0])+8;
    Create_Wrapped_Text_YY(self,Widget_Template_ZB(0x1e6),&title,&owner->Widgets,nullptr,1,x,0,1,static_cast<std::uint32_t>(width));
    if(texture) {
        Widget_Size_ZB(anchor);Widget_Position_ZB(anchor);
        widget=Clone_Component_YP(Widget_Template_ZB(0x1ea),0,reinterpret_cast<void*>(1),nullptr);
        Set_Widget_Image_ZB(widget,"e_line.tga");Set_Widget_Scale_ZB(widget,1.0f);
        Set_Widget_Integer_ZB(widget,halfWidth-Truncate_ZB(Widget_Position_ZB(Widget_Template_ZB(0x1e5))[0]),1);
        Set_Widget_Integer_ZB(widget,0,3);Append_Widget_ZB(&owner->Widgets,widget);
    }
    Create_Wrapped_Text_YY(self,Widget_Template_ZB(0x1e7),&description,&owner->Widgets,nullptr,1,0,0,0,0);
    game_stl::Tidy(&description);game_stl::Tidy(&key);game_stl::Tidy(&title);game_stl::Tidy(&icon);
}
REIMPL_REPLACE(0x1402ed140,leaf::Create_Technology_Display_ZB);
}

namespace {
struct Build_Type_ZB {
    std::uint8_t Pad[0xc9];std::uint8_t QueuedIcon,BuildIcon,AlternateIcon;
    std::uint8_t Padcc[0x994];Build_Type_ZB* Alternate;
    std::uint8_t Pada68[0xdb8];game_stl::String Icon;
};
static_assert(offsetof(Build_Type_ZB,QueuedIcon)==0xc9);
static_assert(offsetof(Build_Type_ZB,BuildIcon)==0xca);
static_assert(offsetof(Build_Type_ZB,AlternateIcon)==0xcb);
static_assert(offsetof(Build_Type_ZB,Alternate)==0xa60);
static_assert(offsetof(Build_Type_ZB,Icon)==0x1820);
struct Build_Object_ZB {
    std::uint8_t Pad[0x18];std::uint8_t Membership[0x40];std::uint32_t Player;
    std::uint8_t Pad5c[0x23c];Build_Type_ZB* Type;
    std::uint8_t Pad2a0[0x100];std::uint8_t Flags;
};
static_assert(offsetof(Build_Object_ZB,Membership)==0x18);
static_assert(offsetof(Build_Object_ZB,Player)==0x58);
static_assert(offsetof(Build_Object_ZB,Type)==0x298);
static_assert(offsetof(Build_Object_ZB,Flags)==0x3a0);
struct Object_Node_ZB {void* Previous;Object_Node_ZB* Next;void* Unknown10;void* Membership;};
static_assert(offsetof(Object_Node_ZB,Next)==8);
static_assert(offsetof(Object_Node_ZB,Membership)==0x18);
struct Build_Registry_ZB {std::uint8_t Pad[0x380];Object_Node_ZB Sentinel;};
static_assert(offsetof(Build_Registry_ZB,Sentinel)==0x380);
struct Build_Player_ZB {std::uint8_t Pad[0x3a0];void* Queue;};
static_assert(offsetof(Build_Player_ZB,Queue)==0x3a0);
struct Build_Display_ZB {
    std::uint8_t Pad[0x1130];DynamicVectorClass<void*> Primary,Secondary;std::uint8_t HasSpecial;
    std::uint8_t Pad1161[0xfbb];std::int32_t Mode;
    std::uint8_t Pad2120[0x80];void* Selected;
    std::uint8_t Pad21a8[0x600];DynamicVectorClass<void*> Corruption;
};
static_assert(offsetof(Build_Display_ZB,Primary)==0x1130);
static_assert(offsetof(Build_Display_ZB,Secondary)==0x1148);
static_assert(offsetof(Build_Display_ZB,HasSpecial)==0x1160);
static_assert(offsetof(Build_Display_ZB,Mode)==0x211c);
static_assert(offsetof(Build_Display_ZB,Selected)==0x21a0);
static_assert(offsetof(Build_Display_ZB,Corruption)==0x27a8);
void* Player_By_ID_ZB(std::int32_t id) {return ::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),id);}
void Widget_Progress_ZB(void* widget,float progress) {
    // Signature from call sites 14031766d/8d0/adb: rcx widget,xmm1 progress,r8d=0; slot 30.
    (*static_cast<void(***)(void*,float,std::uint32_t)>(widget))[30](widget,progress,0);
}
void Widget_Text_ZB(void* widget,void* text) {
    // Signature from call sites 140317681/939/aef: rcx widget,rdx text,r8b=1,r9d=0; slot 41.
    (*static_cast<void(***)(void*,void*,std::uint8_t,std::uint32_t)>(widget))[41](widget,text,1,0);
}
void Widget_Data_ZB(void* widget,void* data) {
    // Signature from call sites 1403176a2/b27: rcx widget,rdx data; slot 22.
    (*static_cast<void(***)(void*,void*)>(widget))[22](widget,data);
}
void Initialize_Icon_ZB(void* widget,const char* image) {
    Set_Widget_Image_ZB(widget,image);
    using Scale=void(*)(void*,float);
    Scale scale=(*static_cast<Scale**>(widget))[8];
    scale(widget,Widget_Size_ZB(widget)[1]);
}
std::uint64_t Widget_Root_Slot_ZB(void* widget,std::int32_t slot) {
    return leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(widget),slot);
}
}
namespace leaf {
void Update_Build_Icons_ZB(void* self) {
    auto* display=static_cast<Build_Display_ZB*>(self);
    auto* registry=static_cast<Build_Registry_ZB*>((*engine::modes::Manager_Field<Registry_ZB*,0x38>())->Registry);
    void* player=Current_Pointer(::players::Primary_Field<void>());
    for(std::int32_t i=0;i<display->Primary.ActiveCount;++i) Set_Widget_Integer_ZB(display->Primary.Vector[i],1,1);
    for(std::int32_t i=0;i<display->Secondary.ActiveCount;++i) Set_Widget_Integer_ZB(display->Secondary.Vector[i],1,1);
    std::int32_t corruption=0;
    for(auto* node=registry->Sentinel.Next;node!=&registry->Sentinel;node=node->Next) {
        auto* object=node->Membership?reinterpret_cast<Build_Object_ZB*>(static_cast<std::uint8_t*>(node->Membership)-offsetof(Build_Object_ZB,Membership)):nullptr;
        if(object->Flags&2) continue;
        void* owner=Player_By_ID_ZB(static_cast<std::int32_t>(object->Player));
        if(!Flag_Table_Is_Clear_For_Entry(owner,player)) continue;
        auto* type=object->Type;
        if(!type->BuildIcon) continue;
        game_stl::String icon;Copy_String_Construct(&icon,&type->Icon);
        if(!icon.Size) Assign_String_TA(&icon,"missing.tga",11);
        const auto alternate=type->AlternateIcon;
        void* widget=Find_Or_Create_Type_Icon_YX(self,type,0,alternate==0);
        if(widget) {
            Initialize_Icon_ZB(widget,icon.c_str());Widget_Progress_ZB(widget,1.0f);Widget_Text_ZB(widget,nullptr);
            Set_Widget_Integer_ZB(widget,0,2);
            if(!alternate) {
                Widget_Data_ZB(widget,nullptr);
                if(Widget_Root_Slot_ZB(widget,3)==~std::uint64_t{0}) {
                    while(corruption>=display->Corruption.ActiveCount) Create_Corruption_Icon_YX(self);
                    Set_Widget_Integer_ZB(widget,corruption,3);
                }
                ++corruption;
            }
        }
        // The original only deallocates here; no string reset stores.
        if(icon.Capacity>=16) game_stl::Deallocate_Bytes(icon.Pointer,icon.Capacity+1);
    }
    const auto count=static_cast<std::int32_t>((*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>())>>3);
    for(std::int32_t i=0;i<count;++i) {
        void* owner=Player_By_ID_ZB(i);
        if(!Flag_Table_Is_Clear_For_Entry(owner,player)) continue;
        void* queue=static_cast<Build_Player_ZB*>(owner)->Queue;
        if(!queue) continue;
        for(std::int32_t category=2;category<4;++category) {
            if(reimpl::original<std::int32_t(*)(void*,std::int32_t)>(0x140497510)(queue,category)<=0) continue;
            auto* type=reimpl::original<Build_Type_ZB*(*)(void*,std::int32_t,std::int32_t)>(0x140497580)(queue,category,0);
            if(!leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(type),0x65,-1) || !type->QueuedIcon) continue;
            game_stl::String icon;Copy_String_Construct(&icon,&type->Icon);
            if(!icon.Size) Assign_String_TA(&icon,"missing.tga",11);
            void* widget;
            if(!type->Alternate) widget=Find_Or_Create_Type_Icon_YX(self,type,1,0);
            else {
                widget=Find_Or_Create_Type_Icon_YX(self,type->Alternate,0,0);
                if(widget) Set_Pointer_Slot_RX(widget,type,2);
            }
            if(widget) {
                Initialize_Icon_ZB(widget,icon.c_str());
                const float progress=reimpl::original<float(*)(void*,std::int32_t)>(0x140497540)(queue,category);
                Widget_Progress_ZB(widget,progress);
                wchar_t buffer[40]; // Frame local -29..+26: 0x50 bytes, count passed is 16.
                Format_Wide_Counted_IY(buffer,16,L"%d%%",Truncate_ZB(progress*100.0f));
                game_stl::WString text;text.Pointer=nullptr;text.Size=0;text.Capacity=7;
                std::uint64_t length=0;while(buffer[length]) ++length;
                Assign_Wide_Text_TC(&text,buffer,length);Widget_Text_ZB(widget,&text);
                if(text.Capacity>=8) game_stl::Deallocate_Bytes(text.Pointer,text.Capacity*2+2);
            }
            if(icon.Capacity>=16) game_stl::Deallocate_Bytes(icon.Pointer,icon.Capacity+1);
        }
    }
    Update_Tactical_Indicator_YY(self);
    game_stl::String* special=nullptr;
    if(display->Mode==3) special=reimpl::original<game_stl::String*(*)(void*)>(0x140468860)(static_cast<void*>(&engine::graphics::Weather_System()));
    if(special && special->Size) {
        void* widget;
        if(display->HasSpecial) widget=display->Primary.Vector[0];
        else {
            widget=Clone_Component_YP(Widget_Template_ZB(0x232),0,nullptr,nullptr);
            auto* list=&display->Primary;const auto capacity=list->VectorMax;
            if(list->ActiveCount>=capacity) Resize_Pointer_Vector_BV(list,static_cast<std::uint32_t>(capacity+(capacity/10<10?10:capacity/10)),0,1);
            if(list->ActiveCount>0) Move_Qword_Range_JK(list,1,0,static_cast<std::uint32_t>(list->ActiveCount));
            list->Vector[0]=widget;++list->ActiveCount;
        }
        Initialize_Icon_ZB(widget,special->c_str());Widget_Progress_ZB(widget,1.0f);Widget_Text_ZB(widget,nullptr);
        Set_Widget_Integer_ZB(widget,0,1);Set_Widget_Integer_ZB(widget,0,2);
        using Data=void(*)(void*,void*);
        Data setter=(*static_cast<Data**>(widget))[22];
        setter(widget,reimpl::original<void*(*)(void*,std::int32_t)>(0x14034be00)(widget,3));
        display->HasSpecial=1;
    } else display->HasSpecial=0;
    auto remove=[&](DynamicVectorClass<void*>* list) {
        for(std::int32_t i=list->ActiveCount-1;i>=0;--i) {
            void* widget=list->Vector[i];
            if(static_cast<std::uint32_t>(Widget_Root_Slot_ZB(widget,1))!=1) continue;
            if(widget==display->Selected) display->Selected=nullptr;
            if(i<list->ActiveCount) {
                Move_Qword_Range_JK(list,i,i+1,static_cast<std::uint32_t>(list->ActiveCount-i-1));--list->ActiveCount;
            }
            if(widget) {BaseComponent_Destroy_SF(widget);game_stl::Game_Delete(widget,0xc8);}
        }
    };
    remove(&display->Primary);remove(&display->Secondary);
    for(;corruption<display->Corruption.ActiveCount;++corruption) Set_Flag_Pair(display->Corruption.Vector[corruption],1);
}
REIMPL_REPLACE(0x140317480,leaf::Update_Build_Icons_ZB);
}

namespace {
// AIFreeStore task hash-list, as traversed by 1404d5a70.
struct Store_Task_ZB {
    std::uint8_t Pad[0x30];void* Reference;
    std::uint8_t Pad38[0x30];void* Owner;
    std::uint8_t Pad70[0x38];std::uint8_t Invalid;
};
static_assert(offsetof(Store_Task_ZB,Reference)==0x30);
static_assert(offsetof(Store_Task_ZB,Owner)==0x68);
static_assert(offsetof(Store_Task_ZB,Invalid)==0xa8);
struct Store_Object_ZB {std::uint8_t Pad[0x38];std::uint8_t Signals[0x18];std::int32_t ID;};
static_assert(offsetof(Store_Object_ZB,Signals)==0x38);
static_assert(offsetof(Store_Object_ZB,ID)==0x50);
struct Store_Node_ZB {
    Store_Node_ZB *Next,*Previous;Store_Object_ZB* Object;
    game_stl::Vector<Store_Task_ZB*> Tasks;std::uint64_t Status;
};
static_assert(sizeof(Store_Node_ZB)==0x38);
static_assert(offsetof(Store_Node_ZB,Next)==0);
static_assert(offsetof(Store_Node_ZB,Previous)==8);
static_assert(offsetof(Store_Node_ZB,Object)==0x10);
static_assert(offsetof(Store_Node_ZB,Tasks)==0x18);
static_assert(offsetof(Store_Node_ZB,Status)==0x30);
struct Store_Bucket_ZB {Store_Node_ZB *First,*Last;};
static_assert(offsetof(Store_Bucket_ZB,First)==0);
static_assert(offsetof(Store_Bucket_ZB,Last)==8);
struct Store_Map_ZB {
    void* Unknown;Store_Node_ZB* Head;std::uint64_t Size;Store_Bucket_ZB* Buckets;
    std::uint8_t Pad20[0x10];std::uint64_t Mask;
};
static_assert(offsetof(Store_Map_ZB,Head)==8);
static_assert(offsetof(Store_Map_ZB,Size)==0x10);
static_assert(offsetof(Store_Map_ZB,Buckets)==0x18);
static_assert(offsetof(Store_Map_ZB,Mask)==0x30);
struct Store_Owner_ZB {std::uint8_t Pad[0x28];void* Context;};
static_assert(offsetof(Store_Owner_ZB,Context)==0x28);
struct Free_Store_ZB {
    void* Vtable;std::uint8_t Pad08[0x20];std::uint8_t Listener[0x10];
    Store_Owner_ZB* Owner;Store_Map_ZB* Map;std::uint8_t EraseCompleted;
    std::uint8_t Pad49[0x37];void* Script;
};
static_assert(offsetof(Free_Store_ZB,Listener)==0x28);
static_assert(offsetof(Free_Store_ZB,Owner)==0x38);
static_assert(offsetof(Free_Store_ZB,Map)==0x40);
static_assert(offsetof(Free_Store_ZB,EraseCompleted)==0x48);
static_assert(offsetof(Free_Store_ZB,Script)==0x80);
struct Store_Time_ZB {std::uint8_t Pad[0x10];std::int32_t Frame;};
static_assert(offsetof(Store_Time_ZB,Frame)==0x10);
void Release_Task_ZB(Store_Task_ZB* task) {Release_ZB(&task->Reference);}
void Cancel_Task_ZB(Store_Task_ZB* task) {reimpl::original<void(*)(void*)>(0x140649070)(task);}
void Replace_Number_ZB(void* script,const char* name,luascript::LuaNumber*& number) {
    auto* value=static_cast<luascript::LuaVar*>(leaf::Forward_Object58_Flag_Entry(script,const_cast<char*>(name),0));
    luascript::LuaNumber* candidate=nullptr;
    if(value) {Retain_ZB(value);if(luascript::Is_Kind_Of(value,0x140a157c0)) candidate=static_cast<luascript::LuaNumber*>(value);}
    if(number!=candidate) {if(number) Release_ZB(number);number=candidate;if(candidate) Retain_ZB(candidate);}
    if(value) Release_ZB(value);
}
void Ensure_Number_ZB(luascript::LuaNumber*& number) {
    if(number) return;
    auto* value=static_cast<luascript::LuaNumber*>(game_stl::Game_New(0x18));
    if(value) {engine::lua::Initialize_Number_Header(value);value->RefCount=0;number=value;Retain_ZB(value);}
}
}
namespace leaf {
void Service_Free_Store_ZB(void* self) {
    auto* store=static_cast<Free_Store_ZB*>(self);
    auto* node=store->Map->Head->Next;
    while(node!=store->Map->Head) {
        auto* object=node->Object;bool erased=false;
        for(std::int32_t i=0;i<static_cast<std::int32_t>(node->Tasks.Last-node->Tasks.First);++i) {
            auto* task=node->Tasks.First[i];
            if(!task->Invalid && !task->Owner && !Has_Valid_Index_SA(task)) {
                // Signature from call site 1404d5af2: rcx self,rdx object,r8 task,r9 vector; eax status, slot 22.
                using Evaluate=std::int32_t(*)(void*,void*,void*,void*);
                auto result=(*static_cast<Evaluate**>(self))[22](self,object,task,&node->Tasks);
                if(result==0) {
                    Attach_Build_Object_WB(task,object);
                    auto* first=node->Tasks.First;auto* last=node->Tasks.Last;
                    for(std::uint32_t j=0;j<static_cast<std::uint64_t>(last-first);++j) {
                        if(first[j]!=task) {Cancel_Task_ZB(first[j]);first=node->Tasks.First;}
                        last=node->Tasks.Last;
                    }
                    if(!store->EraseCompleted) {
                        if(last-first) {for(auto* p=first;p!=last;++p) if(*p) Release_Task_ZB(*p);node->Tasks.Last=first;}
                        break;
                    }
                    void* signals=object?object->Signals:nullptr;
                    Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),signals,store->Listener,0x10);
                    Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),signals,store->Listener,0x1a);
                    auto* map=store->Map;
                    auto& bucket=map->Buckets[(static_cast<std::uint64_t>(static_cast<std::int64_t>(node->Object->ID))^0xdeadbeefULL)&map->Mask];
                    if(bucket.Last==node) {
                        if(bucket.First==node) bucket.First=bucket.Last=map->Head;
                        else bucket.Last=node->Previous;
                    } else if(bucket.First==node) bucket.First=node->Next;
                    auto* old=node;node=node->Next;--map->Size;
                    old->Previous->Next=node;node->Previous=old->Previous;
                    reimpl::original<void(*)(void*)>(0x1404d68c0)(&old->Tasks);
                    game_stl::Game_Delete(old,0x38);erased=true;break;
                }
                if(result!=2) continue;
                Cancel_Task_ZB(task);
            }
            Copy_Build_Task_Pointers_OT(node->Tasks.First+i+1,node->Tasks.Last,node->Tasks.First+i);
            auto* last=node->Tasks.Last;
            if(last[-1]) {Release_Task_ZB(last[-1]);last=node->Tasks.Last;}
            node->Tasks.Last=last-1;--i;
        }
        if(erased) continue;
        // Signature from call site 1404d5dbe: rcx self,rdx object, unused result; slot 24.
        (*static_cast<void(***)(void*,void*)>(self))[24](self,object);
        node=node->Next;
    }
    if(!store->Script) return;
    auto* rate=Read_Number_ZB(store->Script,engine::lua::binding_names::ServiceRate);
    auto* last=Read_Number_ZB(store->Script,engine::lua::binding_names::LastService);
    auto* time=static_cast<Store_Time_ZB*>(Find_Global_Child_SF(store->Owner->Context));
    const float now=static_cast<float>(time->Frame)* *engine::simulation::Synchronizer_Field<float,0x24>();
    if(rate && (!last || static_cast<double>(now)-last->Value>rate->Value)) {
        Resume_Script_Threads_YZ(store->Script);
        if(static_cast<Script_Error_ZB*>(store->Script)->Error) {
            if(store->Script) {Release_ZB(store->Script);store->Script=nullptr;}
            if(last) Release_ZB(last);Release_ZB(rate);return;
        }
        Ensure_Number_ZB(last);last->Value=static_cast<double>(now);
        Forward_Object58_Two_Pointers_Entry(store->Script,last,const_cast<char*>(engine::lua::binding_names::LastService));
    }
    Replace_Number_ZB(store->Script,engine::lua::binding_names::UnitServiceRate,rate);
    Replace_Number_ZB(store->Script,engine::lua::binding_names::LastUnitService,last);
    if(rate && (!last || static_cast<double>(now)-last->Value>rate->Value)) {
        auto* callback=static_cast<luascript::LuaVar*>(Forward_Object58_Flag_Entry(store->Script,const_cast<char*>(engine::lua::binding_names::OnUnitService),0));
        bool callable=false;
        if(callback) {Retain_ZB(callback);callable=luascript::Is_Kind_Of(callback,0x140a15820);Release_ZB(callback);}
        if(callable) {
            node=store->Map->Head->Next;
            while(node!=store->Map->Head) {
                if(node->Status) {node=node->Next;continue;}
                auto* table=luascript::Alloc_Lua_Table();if(table) Retain_ZB(table);
                auto* wrapper=static_cast<luascript::LuaVar*>(Wrap_Game_Object_RP(node->Object,store->Script,1));
                luascript::LuaVar* temporary;Push_Temporary_ZB(table,wrapper,&temporary);
                void* result;Invoke_Named_Callback_YW(store->Script,&result,engine::lua::binding_names::OnUnitService,table,0);
                if(result) Release_ZB(result);node=node->Next;Queue_And_Release_ZB(&table);
            }
        }
        Ensure_Number_ZB(last);last->Value=static_cast<double>(now);
        Forward_Object58_Two_Pointers_Entry(store->Script,last,const_cast<char*>(engine::lua::binding_names::LastUnitService));
    }
    if(last) Release_ZB(last);if(rate) Release_ZB(rate);
}
REIMPL_REPLACE(0x1404d5a70,leaf::Service_Free_Store_ZB);
}

namespace {
// Object overlay records and MSVC tree nodes read by 14031de70 (original names unknown).
struct Overlay_Type_ZB {std::uint8_t Pad[0xa5];std::uint8_t HideShield;std::uint8_t Pada6[0x4a];std::int32_t Kind;};
static_assert(offsetof(Overlay_Type_ZB,HideShield)==0xa5);
static_assert(offsetof(Overlay_Type_ZB,Kind)==0xf0);
struct Overlay_Object_ZB {
    void* Vtable;std::uint8_t Pad08[0x10];std::uint8_t Membership[0x60];float Position[3];
    std::uint8_t Pad84[0x6c];void* Shield;
    std::uint8_t Padf8[0x1a0];Overlay_Type_ZB* Type;
    std::uint8_t Pad2a0[0x10];Overlay_Object_ZB* Parent;
    std::uint8_t Pad2b8[0x8a];std::uint8_t ShieldIndex;
    std::uint8_t Pad343[5];std::uint8_t FleetIndex;
    std::uint8_t Pad349[4];std::uint8_t Marker;
    std::uint8_t Pad34e[0xe];std::uint8_t OtherMarker;
    std::uint8_t Pad35d[0x43];std::uint8_t Flags;
    std::uint8_t Pad3a1[0x2b];std::uint8_t Special;
};
static_assert(offsetof(Overlay_Object_ZB,Membership)==0x18);
static_assert(offsetof(Overlay_Object_ZB,Position)==0x78);
static_assert(offsetof(Overlay_Object_ZB,Shield)==0xf0);
static_assert(offsetof(Overlay_Object_ZB,Type)==0x298);
static_assert(offsetof(Overlay_Object_ZB,Parent)==0x2b0);
static_assert(offsetof(Overlay_Object_ZB,ShieldIndex)==0x342);
static_assert(offsetof(Overlay_Object_ZB,FleetIndex)==0x348);
static_assert(offsetof(Overlay_Object_ZB,Marker)==0x34d);
static_assert(offsetof(Overlay_Object_ZB,OtherMarker)==0x35c);
static_assert(offsetof(Overlay_Object_ZB,Flags)==0x3a0);
static_assert(offsetof(Overlay_Object_ZB,Special)==0x3cc);
struct Overlay_Widgets_ZB {
    void *Health,*Shield,*Label,*Ability,*Status,*Threat;void** Capacity;
    void *Special,*Other,*Name;std::int32_t Count;std::uint8_t Stale,Force;
};
static_assert(sizeof(Overlay_Widgets_ZB)==0x58);
static_assert(offsetof(Overlay_Widgets_ZB,Health)==0);
static_assert(offsetof(Overlay_Widgets_ZB,Shield)==8);
static_assert(offsetof(Overlay_Widgets_ZB,Label)==0x10);
static_assert(offsetof(Overlay_Widgets_ZB,Ability)==0x18);
static_assert(offsetof(Overlay_Widgets_ZB,Status)==0x20);
static_assert(offsetof(Overlay_Widgets_ZB,Threat)==0x28);
static_assert(offsetof(Overlay_Widgets_ZB,Capacity)==0x30);
static_assert(offsetof(Overlay_Widgets_ZB,Special)==0x38);
static_assert(offsetof(Overlay_Widgets_ZB,Other)==0x40);
static_assert(offsetof(Overlay_Widgets_ZB,Name)==0x48);
static_assert(offsetof(Overlay_Widgets_ZB,Count)==0x50);
static_assert(offsetof(Overlay_Widgets_ZB,Stale)==0x54);
static_assert(offsetof(Overlay_Widgets_ZB,Force)==0x55);
struct Overlay_Node_ZB {
    Overlay_Node_ZB *Left,*Parent,*Right;std::uint8_t Color,Nil;std::uint8_t Pad1a[6];
    Overlay_Object_ZB* Key;Overlay_Widgets_ZB* Value;
};
static_assert(sizeof(Overlay_Node_ZB)==0x30);
static_assert(offsetof(Overlay_Node_ZB,Left)==0);
static_assert(offsetof(Overlay_Node_ZB,Parent)==8);
static_assert(offsetof(Overlay_Node_ZB,Right)==0x10);
static_assert(offsetof(Overlay_Node_ZB,Nil)==0x19);
static_assert(offsetof(Overlay_Node_ZB,Key)==0x20);
static_assert(offsetof(Overlay_Node_ZB,Value)==0x28);
struct Overlay_Tree_ZB {Overlay_Node_ZB* Head;std::uint64_t Size;};
static_assert(offsetof(Overlay_Tree_ZB,Head)==0);
static_assert(offsetof(Overlay_Tree_ZB,Size)==8);
struct Overlay_Display_ZB {
    std::uint8_t Pad[0xfc0];void* Camera;std::uint8_t Padfc8[0x40];float Width,Height;
    std::uint8_t Pad1010[0xfe8];Overlay_Tree_ZB Selection;
    std::uint8_t Pad2008[0x10];Overlay_Tree_ZB Widgets;
    std::uint8_t Pad2028[8];Overlay_Object_ZB* Selected;
    std::uint8_t Pad2038[0xe4];std::int32_t Mode;
    std::uint8_t Pad2120[0x579];std::uint8_t Hidden;
};
static_assert(offsetof(Overlay_Display_ZB,Camera)==0xfc0);
static_assert(offsetof(Overlay_Display_ZB,Width)==0x1008);
static_assert(offsetof(Overlay_Display_ZB,Height)==0x100c);
static_assert(offsetof(Overlay_Display_ZB,Selection)==0x1ff8);
static_assert(offsetof(Overlay_Display_ZB,Widgets)==0x2018);
static_assert(offsetof(Overlay_Display_ZB,Selected)==0x2030);
static_assert(offsetof(Overlay_Display_ZB,Mode)==0x211c);
static_assert(offsetof(Overlay_Display_ZB,Hidden)==0x2699);
struct Overlay_Mode_ZB {void* Vtable;std::uint8_t Pad08[0x10];void* Registry;std::uint8_t Pad20[0x70];void* Camera;};
static_assert(offsetof(Overlay_Mode_ZB,Registry)==0x18);
static_assert(offsetof(Overlay_Mode_ZB,Camera)==0x90);
struct Overlay_List_ZB {std::uint64_t Unknown;Object_Node_ZB Sentinel;};
static_assert(offsetof(Overlay_List_ZB,Sentinel)==8);
struct Overlay_Point_ZB {float X,Y,Z;};
static_assert(sizeof(Overlay_Point_ZB)==12);
static_assert(offsetof(Overlay_Point_ZB,X)==0);
static_assert(offsetof(Overlay_Point_ZB,Y)==4);
static_assert(offsetof(Overlay_Point_ZB,Z)==8);
struct Overlay_Size_ZB {float X,Y;};
static_assert(sizeof(Overlay_Size_ZB)==8);
static_assert(offsetof(Overlay_Size_ZB,X)==0);
static_assert(offsetof(Overlay_Size_ZB,Y)==4);
struct Overlay_Transform_ZB {std::uint8_t Pad[0x18];float Scale;std::uint8_t Pad1c[0x14];float Height;};
static_assert(offsetof(Overlay_Transform_ZB,Scale)==0x18);
static_assert(offsetof(Overlay_Transform_ZB,Height)==0x30);
struct Overlay_Reference_ZB {void* Object;std::uint8_t Pad[0x48];};
static_assert(sizeof(Overlay_Reference_ZB)==0x50);
static_assert(offsetof(Overlay_Reference_ZB,Object)==0);
struct Overlay_Bar_ZB {
    std::uint8_t Pad[0xc8];std::uint8_t RecordsC8[0x18],RecordsE0[0x18];
    std::uint8_t Padf8[0x40];Overlay_Reference_ZB References[6];
};
static_assert(offsetof(Overlay_Bar_ZB,RecordsC8)==0xc8);
static_assert(offsetof(Overlay_Bar_ZB,RecordsE0)==0xe0);
static_assert(offsetof(Overlay_Bar_ZB,References)==0x138);
// Successor and lower_bound on the tree layout emitted by MSVC.
Overlay_Node_ZB* Next_Overlay_ZB(Overlay_Node_ZB* node) {
    if(!node->Right->Nil) {node=node->Right;while(!node->Left->Nil) node=node->Left;return node;}
    auto* parent=node->Parent;while(!parent->Nil && node==parent->Right) {node=parent;parent=parent->Parent;}return parent;
}
Overlay_Node_ZB* Find_Overlay_ZB(Overlay_Tree_ZB* tree,Overlay_Object_ZB* key) {
    auto* found=tree->Head;auto* node=found->Parent;
    while(!node->Nil) {if(reinterpret_cast<std::uintptr_t>(node->Key)<reinterpret_cast<std::uintptr_t>(key)) node=node->Right;else {found=node;node=node->Left;}}
    if(found->Nil || reinterpret_cast<std::uintptr_t>(key)<reinterpret_cast<std::uintptr_t>(found->Key)) return tree->Head;
    return found;
}
void Hide_Overlay_ZB(void* widget,std::uint8_t hidden) {
    // Signature from call sites 14031e605/6b8/7a7/7cd/7f6/84a/851/8b5/ea03/ead3/ebac/ecab/ed8a,
    // 14031f121..f26d: rcx widget,dl hidden flag, slot 15; other registers are volatile/scratch.
    (*static_cast<void(***)(void*,std::uint8_t)>(widget))[15](widget,hidden);
}
Overlay_Size_ZB* Overlay_Size_Call_ZB(void* widget,Overlay_Size_ZB* result,std::uint32_t slot) {
    // Signature from call sites 14031e93a/959/97e/9cc/ea84/eaae/eb5d/eb87/ec35/ec5f/ec8e/ed3e/ed65/
    // ee11/ee3b/eff8/f031/f0d8: rcx widget,rdx 8-byte output; rax output pointer, slots 85/87/88.
    return (*static_cast<Overlay_Size_ZB*(***)(void*,Overlay_Size_ZB*)>(widget))[slot](widget,result);
}
void Overlay_Scale_ZB(void* widget,float scale) {
    // Signature from 14031e53d/54a: rcx widget,xmm1 scale; slot 5.
    (*static_cast<void(***)(void*,float)>(widget))[5](widget,scale);
}
void Position_Overlay_ZB(Overlay_Display_ZB* display,void* widget,Overlay_Point_ZB* point,Overlay_Size_ZB* screen) {
    leaf::Project_World_Point_BW(display->Camera,point,&screen->X,&screen->Y,nullptr);
    screen->X*=display->Width;screen->Y*=display->Height;
    leaf::Set_Component_Position_OQ(widget,&screen->X,nullptr,1);
}
void Hide_All_Overlays_ZB(Overlay_Widgets_ZB* widgets) {
    Hide_Overlay_ZB(widgets->Health,1);Hide_Overlay_ZB(widgets->Shield,1);
    Hide_Overlay_ZB(widgets->Label,1);Hide_Overlay_ZB(widgets->Ability,1);
    Hide_Overlay_ZB(widgets->Status,1);Hide_Overlay_ZB(widgets->Threat,1);
    if(widgets->Special)Hide_Overlay_ZB(widgets->Special,1);
    if(widgets->Other)Hide_Overlay_ZB(widgets->Other,1);
    if(widgets->Name)Hide_Overlay_ZB(widgets->Name,1);
    for(std::int32_t i=0;i<widgets->Count;++i) Hide_Overlay_ZB(widgets->Capacity[i],1);
}
void Destroy_Overlay_Bar_ZB(void* widget) {
    if(!widget) return;auto* bar=static_cast<Overlay_Bar_ZB*>(widget);
    if(bar->References[5].Object) Release_ZB(bar->References[5].Object);
    if(bar->References[4].Object) Release_ZB(bar->References[4].Object);
    for(std::int32_t i=3;i>=0;--i) if(bar->References[i].Object) Release_ZB(bar->References[i].Object);
    leaf::Tidy_Reference_Records_RH(bar->RecordsE0);leaf::Tidy_Reference_Records_RH(bar->RecordsC8);
    leaf::BaseComponent_Destroy_SF(widget);game_stl::Game_Delete(widget,0x300);
}
void Destroy_Overlay_Button_ZB(void* widget) {
    if(widget) {leaf::Destroy_Text_Button_VM(widget);game_stl::Game_Delete(widget,0x7e8);}
}
void Destroy_Overlay_Record_ZB(Overlay_Widgets_ZB* widgets) {
    Destroy_Overlay_Bar_ZB(widgets->Health);Destroy_Overlay_Bar_ZB(widgets->Shield);
    Destroy_Overlay_Button_ZB(widgets->Label);Destroy_Overlay_Button_ZB(widgets->Ability);
    Destroy_Overlay_Button_ZB(widgets->Status);Destroy_Overlay_Button_ZB(widgets->Threat);
    Destroy_Overlay_Button_ZB(widgets->Special);Destroy_Overlay_Button_ZB(widgets->Other);Destroy_Overlay_Button_ZB(widgets->Name);
    if(widgets->Capacity) {
        for(std::int32_t i=0;i<widgets->Count;++i) Destroy_Overlay_Button_ZB(widgets->Capacity[i]);
        game_stl::Game_Delete(widgets->Capacity,0);
    }
    game_stl::Game_Delete(widgets,0x58);
}
}
namespace leaf {
void Update_Object_Overlays_ZB(void* self) {
    auto* display=static_cast<Overlay_Display_ZB*>(self);Overlay_Size_ZB screen{0.0f,0.0f};
    const auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>());
    float numerator=*engine::config::Game_Constants_Field<float,0x118a4>(),minimum=*engine::config::Game_Constants_Field<float,0x118ac>();
    auto* mode=*engine::modes::Manager_Field<Overlay_Mode_ZB*,0x38>();
    if(Mode_ID_ZB(mode)==1) numerator=*engine::config::Game_Constants_Field<float,0x118a8>();
    auto* tree=&display->Widgets;
    for(auto* n=tree->Head->Left;n!=tree->Head;n=Next_Overlay_ZB(n)) n->Value->Stale=1;
    if(!display->Hidden) {
        Overlay_Object_ZB** objects=nullptr;std::int32_t count=0,capacity=0;
        const auto current=Current_Pointer_Field_4C(::players::Primary_Field<void>());
        auto* list=reinterpret_cast<Overlay_List_ZB*>(leaf_c::Entry72_At(static_cast<leaf_c::Entry72Owner*>((*engine::modes::Manager_Field<Overlay_Mode_ZB*,0x38>())->Registry),current));
        auto* link=list->Sentinel.Next;
        bool include=false;
        if(display->Selected) {
            include=true;
            if(!::gameobject::Is_Selection_Flag_Set(reinterpret_cast<GameObjectClass*>(display->Selected))) {
                auto* selected=display->Selected;
                if(selected->OtherMarker==0xff && selected->Marker==0xff && selected->Type->Kind!=0x44 && !::gameobject::Has_Type_Flags_13_14(reinterpret_cast<GameObjectClass*>(selected))) include=false;
            }
            if(include && leaf::Timeout_Check_Field_2BC_Entry(display->Selected) && Relate_Related_Owner_Pair_Entry(display->Selected,static_cast<std::uint32_t>(player),0)) include=false;
        }
        if(include) {objects=static_cast<Overlay_Object_ZB**>(reimpl::call<void*>(0x140769c9c,std::uint64_t{0x50}));capacity=10;objects[count++]=display->Selected;}
        for(;link!=&list->Sentinel;link=link->Next) {
            auto* object=link->Membership?reinterpret_cast<Overlay_Object_ZB*>(static_cast<std::uint8_t*>(link->Membership)-offsetof(Overlay_Object_ZB,Membership)):nullptr;
            if(object==display->Selected) continue;
            if(count>=capacity) {
                const auto next=capacity+(capacity/10<10?10:capacity/10);
                auto** replacement=static_cast<Overlay_Object_ZB**>(reimpl::call<void*>(0x140769c9c,static_cast<std::uint64_t>(next)*8));
                if(objects) {for(std::int32_t i=0;i<capacity;++i) replacement[i]=objects[i];game_stl::Game_Delete(objects,0);}
                else count=0;
                objects=replacement;capacity=next;
            }
            objects[count++]=object;
        }
        for(std::int32_t index=0;index<count;++index) {
            auto* object=objects[index];
            const bool selectedFlag=reimpl::original<bool(*)(void*)>(0x14039b090)(object);
            auto* parent=object->Parent;bool show=false;
            if(!selectedFlag) {
                auto* selection=Find_Overlay_ZB(&display->Selection,parent && parent->FleetIndex!=0xff?parent:object);
                if(selection!=display->Selection.Head && selection->Value->Health) {
                    void* widget=selection->Value->Health;
                    // Signature from 14031e3bd: rcx widget; eax state, slot 59.
                    show=(*static_cast<std::int32_t(***)(void*)>(widget))[59](widget)==2;
                }
                if(!show) {
                    if(display->Selected==object) show=true;
                    else {const float progress=Get_Clamped_Progress_BW(object);if(!(progress>0.0f && 0.1f>progress)) continue;show=true;}
                }
            } else if(parent && parent->FleetIndex!=0xff) continue;
            if(object->FleetIndex!=0xff && display->Mode!=3) continue;
            auto* found=Find_Overlay_ZB(tree,object);
            auto* widgets=found==tree->Head?static_cast<Overlay_Widgets_ZB*>(Create_Selection_Controls_YW(self,object)):found->Value;
            widgets->Stale=0;
            bool front;float viewport[38]; // rbp+c0 through frame end, original helper returns three floats here.
            auto* result=reinterpret_cast<Overlay_Point_ZB*>(Update_Object_Overlay_WV(self,viewport,object,widgets,&front));
            Overlay_Point_ZB point=*result,camera;
            reimpl::original<void(*)(void*,void*)>(0x140261a40)(mode->Camera,&camera);
            const float dx=object->Position[0]-camera.X,dy=object->Position[1]-camera.Y,dz=object->Position[2]-camera.Z;
            const float distance=foundation::Square_Root((dx*dx+dy*dy)+dz*dz);
            const float candidate=numerator/distance;
            // MAXSS(minimum,candidate) chooses the second operand on unordered comparison.
            const float scale=minimum>candidate?minimum:candidate;
            Overlay_Scale_ZB(widgets->Health,scale);Overlay_Scale_ZB(widgets->Shield,scale);
            float color[6];Color_From_Bytes(color,255,255,255,255);
            if(display->Mode==3) engine::graphics::Set_Color_Alpha(color,255);
            bool health=false,shield=false;
            if(Get_Modified_Speed_RJ(object->Type,nullptr)>0.0f && (!widgets->Force || show) && !(object->Flags&0x80)) {
                float progress;
                if(object->FleetIndex==0xff) progress=Get_Clamped_Progress_BW(object);
                else {
                    // Signature from 14031e5c2: rcx object,edx behavior 22; rax behavior, GameObject slot 2.
                    void* behavior=(*static_cast<void*(***)(void*,std::uint32_t)>(static_cast<void*>(object)))[2](object,0x16);
                    progress=Mean_Aggregate_Value_CA(behavior);
                }
                Set_Component_Progress_CB(widgets->Health,progress);Hide_Overlay_ZB(widgets->Health,0);Set_Record_Colors_KK(widgets->Health,color);health=true;
            } else Hide_Overlay_ZB(widgets->Health,1);
            if(object->ShieldIndex!=0xff && (!object->Type->HideShield || GameObject_Can_Move_OT(object)) && (!widgets->Force || display->Mode==3)) {
                float progress=0.0f;
                if(object->ShieldIndex!=0xff) {
                    progress=Clamped_Ratio_Of_Child_Value_Entry(object);void* pack=object->Shield;
                    if(pack) {if(Ratio_100_Below_Limit(pack)) progress=0.0f;if(Ratio_108_Below_Limit(pack)) progress=0.0f;}
                }
                Set_Component_Progress_CB(widgets->Shield,progress);Hide_Overlay_ZB(widgets->Shield,0);Set_Record_Colors_KK(widgets->Shield,color);shield=true;
            } else Hide_Overlay_ZB(widgets->Shield,1);
            const bool threat=Object_Has_Threat_Threshold_WL(self,object);
            Hide_Overlay_ZB(widgets->Threat,threat?0:1);
            if(threat) {
                void* widget=widgets->Threat;
                game_stl::String texture;Copy_String_Construct(&texture,reimpl::original<void*(*)(void*)>(0x140468860)(static_cast<void*>(&engine::graphics::Weather_System())));
                const auto removed=texture.Size<14?texture.Size:14;texture.Size-=removed;
                auto* text=const_cast<char*>(texture.c_str());std::memmove(text,text+removed,texture.Size+1);
                Insert_String_Range_UA(&texture,0,"i_pa",4);Set_Widget_Image_ZB(widget,texture.c_str());
                if(texture.Capacity>=16) game_stl::Deallocate_Bytes(texture.Pointer,texture.Capacity+1);
            }
            const bool special=widgets->Special&&object->Special;
            if(widgets->Special)Hide_Overlay_ZB(widgets->Special,!special);
            const bool other=widgets->Other&&reimpl::original<bool(*)(void*)>(0x14039b050)(object);
            if(widgets->Other)Hide_Overlay_ZB(widgets->Other,!other);
            const auto slots=widgets->Count;
            if(slots>0) {
                const auto remaining=Remaining_Capacity_BW(object);
                const auto empty=static_cast<std::int32_t>(static_cast<std::uint32_t>(slots)-remaining);
                for(std::int32_t i=0;i<widgets->Count;++i) {
                    if(object->Flags&0x80) Hide_Overlay_ZB(widgets->Capacity[i],1);
                    else {
                        Hide_Overlay_ZB(widgets->Capacity[i],0);void* widget=widgets->Capacity[i];
                        using Image=void(*)(void*,const char*,std::uint32_t);
                        Image image=(*static_cast<Image**>(widget))[20];
                        auto* texture=i<empty?statics::String_Element_Or_Null<0x90>(reinterpret_cast<const std::uint8_t*>(widget), 0): ::statics::String_Field_Or_Null<0x70>(reinterpret_cast<const std::uint8_t*>(widget));
                        // Signature from 14031e880: rcx reloaded widget,rdx texture,r8d=0; saved slot 20.
                        image(widgets->Capacity[i],texture,0);
                    }
                }
            }
            Hide_Overlay_ZB(widgets->Label,0);Position_Overlay_ZB(display,widgets->Label,&point,&screen);
            Overlay_Point_ZB ability=point;Overlay_Size_ZB size,temp;
            Overlay_Size_Call_ZB(widgets->Ability,&size,85);
            if(size.X==0.0f) size=*Overlay_Size_Call_ZB(widgets->Ability,&temp,88);
            ability.Y=((ability.Y+Overlay_Size_Call_ZB(widgets->Health,&temp,85)->Y/2.0f)+size.Y/2.0f)+3.0f;
            float separation=0.0f;
            if(threat && size.X!=0.0f) separation=(Overlay_Size_Call_ZB(widgets->Threat,&temp,85)->X/2.0f+size.X/2.0f)/2.0f;
            ability.X-=separation;Hide_Overlay_ZB(widgets->Ability,0);Position_Overlay_ZB(display,widgets->Ability,&ability,&screen);
            Overlay_Point_ZB status=point;
            status.X+=Overlay_Size_Call_ZB(widgets->Health,&temp,87)->X/2.0f;
            status.X+=Overlay_Size_Call_ZB(widgets->Status,&temp,85)->X/2.0f;
            Hide_Overlay_ZB(widgets->Status,0);Position_Overlay_ZB(display,widgets->Status,&status,&screen);
            if(special) {
                Overlay_Point_ZB p=point;p.X+=Overlay_Size_Call_ZB(widgets->Health,&temp,87)->X/2.0f;p.X+=Overlay_Size_Call_ZB(widgets->Special,&temp,85)->X/2.0f;
                Hide_Overlay_ZB(widgets->Special,0);Position_Overlay_ZB(display,widgets->Special,&p,&screen);
            }
            if(other) {
                Overlay_Point_ZB p=point;p.X+=Overlay_Size_Call_ZB(widgets->Health,&temp,87)->X/2.0f;p.X+=Overlay_Size_Call_ZB(widgets->Other,&temp,85)->X/2.0f;
                if(special) p.X+=Overlay_Size_Call_ZB(widgets->Special,&temp,85)->X;
                Hide_Overlay_ZB(widgets->Other,0);Position_Overlay_ZB(display,widgets->Other,&p,&screen);
            }
            if(widgets->Name&&!leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(widgets->Name))) {
                Overlay_Point_ZB p=point;p.X-=Overlay_Size_Call_ZB(widgets->Health,&temp,87)->X/2.0f;p.X-=Overlay_Size_Call_ZB(widgets->Name,&temp,85)->X/2.0f;
                Hide_Overlay_ZB(widgets->Name,0);Position_Overlay_ZB(display,widgets->Name,&p,&screen);
            }
            if(threat) {
                Overlay_Point_ZB p=point;p.Y+=Overlay_Size_Call_ZB(widgets->Health,&temp,85)->Y/2.0f;p.Y=(p.Y+Overlay_Size_Call_ZB(widgets->Threat,&temp,85)->Y/2.0f)+3.0f;p.X+=separation;
                Position_Overlay_ZB(display,widgets->Threat,&p,&screen);
            }
            if(shield) Position_Overlay_ZB(display,widgets->Shield,&point,&screen);
            if(health) {
                if(shield) {
                    // Signature from 14031ef5b: rcx shield widget; rax transform, slot 76.
                    auto* transform=(*static_cast<Overlay_Transform_ZB*(***)(void*)>(widgets->Shield))[76](widgets->Shield);
                    point.Y-=(transform->Height*transform->Scale)* *engine::config::Game_Constants_Field<float,0x11e7c>();
                }
                Position_Overlay_ZB(display,widgets->Health,&point,&screen);
            }
            if(slots>0) {
                const float width=Overlay_Size_Call_ZB(widgets->Capacity[0],&temp,85)->X;
                point.X-=(static_cast<float>(static_cast<std::int32_t>(static_cast<std::uint32_t>(widgets->Count)-1))*width)*0.5f;
                point.Y-=Overlay_Size_Call_ZB(widgets->Capacity[0],&temp,85)->Y- *engine::config::Game_Constants_Field<float,0x11e7c>();
                for(std::int32_t i=0;i<widgets->Count;++i) {
                    Position_Overlay_ZB(display,widgets->Capacity[i],&point,&screen);point.X+=Overlay_Size_Call_ZB(widgets->Capacity[i],&temp,85)->X;
                }
            }
            if(Check_Mode_Grid_Points_PC(mode,player,object,0)) Hide_All_Overlays_ZB(widgets);
            if(!selectedFlag && !widgets->Force && !show) {Hide_Overlay_ZB(widgets->Health,1);Hide_Overlay_ZB(widgets->Shield,1);}
            if(front) Hide_All_Overlays_ZB(widgets);

        }
        if(objects) game_stl::Game_Delete(objects,0);
    }
    auto* node=tree->Head->Left;
    while(node!=tree->Head) {
        auto* record=node->Value;auto* key=node->Key;node=Next_Overlay_ZB(node);
        if(!record->Stale) continue;
        Destroy_Overlay_Record_ZB(record);
        // equal_range, then MSVC erase: preserve clear-all optimization and the next iterator.
        auto* first=Find_Overlay_ZB(tree,key);auto* last=first;
        while(last!=tree->Head && last->Key==key) last=Next_Overlay_ZB(last);
        if(first==tree->Head->Left && last->Nil) reimpl::original<void(*)(void*)>(0x14008cac0)(tree);
        else while(first!=last) {auto* next=Next_Overlay_ZB(first);void* erased=Extract_Tree_Node_LH(tree,first);game_stl::Game_Delete(erased,0x30);first=next;}
    }
}
REIMPL_REPLACE(0x14031de70,leaf::Update_Object_Overlays_ZB);
}
