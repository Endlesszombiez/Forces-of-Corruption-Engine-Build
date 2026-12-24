#include "game/ai/scoring_manager.hpp"
#include "game/ui/battle_load_controls.hpp"
#include "game/leaf/leaf_act/leaf_api_act.hpp"
#include "game/ui/battle_load.hpp"
#include "game/render/model_asset_names.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/leaf/leaf_t/leaf_api_t.hpp"
#include "game/story/dialog_runtime.hpp"
#include "game/lua/script/wrapped_object_value.hpp"
#include "game/leaf/leaf_l/keyed_lookup.hpp"
#include "game/leaf/leaf_f/masked_logging.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/players/color_lookup.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/ui/dialog_activity.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/lua/cleanup.hpp"
#include "game/lua/script/target_recovery.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/audio/music_database.hpp"
#include "game/config/game_constants.hpp"
#include "game/ai/evaluator_manager.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/lua/script/game_object_wrapper.hpp"
#include "game/lua/lua_api.hpp"
#include "game/lua/script/script_lifetime.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/visibility/fog_state.hpp"
#include "game/ability/registry.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/save_load_state.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/platform/steam_lobby.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/input/cursor_manager.hpp"
#include "game/render/color_conversion.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/render/texture_policy.hpp"
#include "game/localization/database.hpp"
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "game/collision/collision_common.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_zd/leaf_api_zd.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_yw/leaf_api_yw.hpp"
#include "game/leaf/leaf_yv/leaf_api_yv.hpp"
#include "game/leaf/leaf_ln/leaf_api_ln.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_xb/leaf_api_xb.hpp"
#include "game/leaf/leaf_za/leaf_api_za.hpp"
#include "game/leaf/leaf_yz/leaf_api_yz.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/ability/perceptual_evaluator.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>

namespace {
// Original names unknown except the LuaScriptClass and scoring manager RTTI.
struct Script_Owner_ZD { std::uint8_t Pad[0x10]; void* Script; };
static_assert(offsetof(Script_Owner_ZD, Script)==0x10);
struct Layer_Owner_ZD {
    std::uint8_t Pad[0x128]; std::uint8_t Layers;
    std::uint8_t Pad129[0x1c8-0x129]; void* Primary; void* Secondary;
};
static_assert(offsetof(Layer_Owner_ZD, Layers)==0x128);
static_assert(offsetof(Layer_Owner_ZD, Primary)==0x1c8);
static_assert(offsetof(Layer_Owner_ZD, Secondary)==0x1d0);
// Query copy 1405c89d0 writes through +0x47; +4 is the second ellipse radius.
struct Query_ZD {
    float RadiusX; float RadiusY; std::uint64_t Reserved08;
    float Left,Top,Right,Bottom,Start,End;
    std::uint32_t MaskA,MaskB;
    std::uint64_t Filter; std::uint32_t Layer; std::uint32_t Padding;
    game_stl::Vector<std::uint32_t>* Results;
};
static_assert(offsetof(Query_ZD, RadiusY)==4);
static_assert(offsetof(Query_ZD, Left)==0x10);
static_assert(offsetof(Query_ZD, Top)==0x14);
static_assert(offsetof(Query_ZD, Right)==0x18);
static_assert(offsetof(Query_ZD, Bottom)==0x1c);
static_assert(offsetof(Query_ZD, Start)==0x20);
static_assert(offsetof(Query_ZD, End)==0x24);
static_assert(offsetof(Query_ZD, MaskA)==0x28);
static_assert(offsetof(Query_ZD, MaskB)==0x2c);
static_assert(offsetof(Query_ZD, Reserved08)==8);
static_assert(offsetof(Query_ZD, Filter)==0x30);
static_assert(offsetof(Query_ZD, Layer)==0x38);
static_assert(offsetof(Query_ZD, Results)==0x40);
static_assert(sizeof(Query_ZD)==0x48);
struct Script_Node_ZD {
    Script_Node_ZD* Next; std::uint8_t Pad08[0x28]; void* Script;
};
static_assert(offsetof(Script_Node_ZD, Next)==0);
static_assert(offsetof(Script_Node_ZD, Script)==0x30);
struct Script_List_ZD { std::uint8_t Pad[0x10]; Script_Node_ZD* Head; };
static_assert(offsetof(Script_List_ZD, Head)==0x10);
struct Named_Script_ZD { std::uint8_t Pad[0x68]; game_stl::String Name; };
static_assert(offsetof(Named_Script_ZD, Name)==0x68);
struct Task_Node_ZD { void* Previous; Task_Node_ZD* Next; void* Unknown; void* Value; };
static_assert(offsetof(Task_Node_ZD, Next)==8);
static_assert(offsetof(Task_Node_ZD, Value)==0x18);
struct Task_List_ZD { void* Vtable; Task_Node_ZD Sentinel; };
static_assert(offsetof(Task_List_ZD, Sentinel)==8);
struct Build_System_ZD {
    std::uint8_t Pad[0x38]; void* Service; Task_List_ZD* Tasks;
    std::uint8_t Pad48[8]; std::uint32_t State;
};
static_assert(offsetof(Build_System_ZD, Service)==0x38);
static_assert(offsetof(Build_System_ZD, Tasks)==0x40);
static_assert(offsetof(Build_System_ZD, State)==0x50);
struct Lua_Script_ZD {
    std::uint8_t User[0x28]; void* Signal_Vtable; std::uint8_t Signal_Data[0x10];
    void* Threads; void* Threads_End; void* Threads_Capacity; void* State;
    std::int32_t Current_Thread; std::uint8_t Pad64[4];
    game_stl::String Name; game_stl::String Path; game_stl::String Description;
    std::uint8_t PadC8[0x10]; void* Pending;
    std::uint8_t PadE0[0x41]; std::uint8_t Flags121[4];
    std::uint8_t Flags125[2]; std::uint8_t Pad127;
    void* Context; std::uint32_t Id; std::uint32_t Counter;
};
static_assert(offsetof(Lua_Script_ZD, Signal_Vtable)==0x28);
static_assert(offsetof(Lua_Script_ZD, Threads)==0x40);
static_assert(offsetof(Lua_Script_ZD, Threads_End)==0x48);
static_assert(offsetof(Lua_Script_ZD, Threads_Capacity)==0x50);
static_assert(offsetof(Lua_Script_ZD, State)==0x58);
static_assert(offsetof(Lua_Script_ZD, Current_Thread)==0x60);
static_assert(offsetof(Lua_Script_ZD, Name)==0x68);
static_assert(offsetof(Lua_Script_ZD, Path)==0x88);
static_assert(offsetof(Lua_Script_ZD, Description)==0xa8);
static_assert(offsetof(Lua_Script_ZD, Pending)==0xd8);
static_assert(offsetof(Lua_Script_ZD, Flags121)==0x121);
static_assert(offsetof(Lua_Script_ZD, Flags125)==0x125);
static_assert(offsetof(Lua_Script_ZD, Context)==0x128);
static_assert(offsetof(Lua_Script_ZD, Id)==0x130);
static_assert(offsetof(Lua_Script_ZD, Counter)==0x134);
// Flags are packed and written as an unaligned dword in the original.
struct Lua_Wrapper_ZD {
    std::uint8_t User[0x28]; void* Method; std::uint32_t Adjustment;
    std::uint32_t Padding; void* Owner; std::uint8_t Bound;
};
static_assert(offsetof(Lua_Wrapper_ZD, Method)==0x28);
static_assert(offsetof(Lua_Wrapper_ZD, Adjustment)==0x30);
static_assert(offsetof(Lua_Wrapper_ZD, Owner)==0x38);
static_assert(offsetof(Lua_Wrapper_ZD, Bound)==0x40);
struct Game_ZD { void* Vtable; std::uint8_t Pad08[0x10]; void* Registry; };
static_assert(offsetof(Game_ZD, Registry)==0x18);
struct Select_Type_ZD { std::uint8_t Pad[0x54]; std::uint8_t Selectable; };
static_assert(offsetof(Select_Type_ZD, Selectable)==0x54);
struct Select_Object_ZD { std::uint8_t Pad[0x298]; Select_Type_ZD* Type; };
static_assert(offsetof(Select_Object_ZD, Type)==0x298);
struct Script_Status_ZD { std::uint8_t Pad[0x121]; std::uint8_t Finished; };
static_assert(offsetof(Script_Status_ZD, Finished)==0x121);
}
namespace leaf {
void Reset_Tactical_Stats_ZD(void* self) {
    reimpl::original<void(*)(std::uint32_t,const char*,...)>(0x14027d370)(8,"%s -- \n","TheGameScoringManagerClass::Reset_Tactical_Stats");
    void* result;
    Invoke_Named_Callback_YW(static_cast<Script_Owner_ZD*>(self)->Script,&result,"Reset_Tactical_Stats",nullptr,0);
    // LuaVar slot 1 Release; signature from call site 14048785b: rcx=result.
    if(result) (*static_cast<void(***)(void*)>(result))[1](result);
}
REIMPL_REPLACE(0x140487810,leaf::Reset_Tactical_Stats_ZD);
std::uint32_t Query_Object_Layers_ZD(void* self,void* query) {
    auto* owner=static_cast<Layer_Owner_ZD*>(self);
    if(owner->Secondary && (owner->Layers&0x3e)) {
        const auto first=Query_Swept_Ellipse_YW(owner->Primary,query);
        Query_ZD second;
        leaf::Copy_Ellipse_Query_Record_T(&second,query);
        second.RadiusY+=*engine::config::Game_Constants_Field<float,0x1414>();
        return Query_Swept_Ellipse_YW(owner->Secondary,&second)|first;
    }
    return Query_Swept_Ellipse_YW(owner->Primary,query);
}
REIMPL_REPLACE(0x14059a860,leaf::Query_Object_Layers_ZD);
std::uint32_t Save_Evaluator_Scripts_ZD(void*,void* output) {
    auto* writer=static_cast<ChunkWriterClass*>(output);
    auto* head=(*reinterpret_cast<Script_List_ZD**>(&engine::ai::Evaluator_Registry_Slot()))->Head;
    std::uint8_t ok=1;
    for(auto* node=head->Next;node!=head;node=node->Next) {
        void* script=node->Script;
        if(!script) continue;
        ok&=static_cast<std::uint8_t>(writer->Begin_Chunk(0));
        ok&=static_cast<std::uint8_t>(writer->Write_String(static_cast<Named_Script_ZD*>(script)->Name.c_str(),nullptr));
        ok&=static_cast<std::uint8_t>(writer->End_Chunk());
        ok&=static_cast<std::uint8_t>(writer->Begin_Chunk(1));
        ok&=Save_Script_Threads_YV(script,writer);
        ok&=static_cast<std::uint8_t>(writer->End_Chunk());
    }
    return ok;
}
REIMPL_REPLACE(0x1405e8160,leaf::Save_Evaluator_Scripts_ZD);
std::uint8_t Save_Build_System_ZD(void* self,void* output) {
    auto* owner=static_cast<Build_System_ZD*>(self);
    auto* writer=static_cast<ChunkWriterClass*>(output);
    std::uint8_t ok=ServicedAISystemClass_Save(self,writer)&1;
    ok&=static_cast<std::uint8_t>(writer->Begin_Chunk(0x40000));
    ok&=static_cast<std::uint8_t>(writer->Begin_Chunk(0x40003));
    ok&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(0));
    ok&=static_cast<std::uint8_t>(writer->Write(&owner->State,4,nullptr));
    ok&=static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    ok&=static_cast<std::uint8_t>(writer->End_Chunk());
    ok&=static_cast<std::uint8_t>(writer->Begin_Chunk(0x40001));
    // signature from call site 140526501: rcx=service, rdx=writer; AL consumed.
    using Save=std::uint8_t(*)(void*,void*);
    ok&=(*static_cast<Save**>(owner->Service))[25](owner->Service,writer);
    ok&=static_cast<std::uint8_t>(writer->End_Chunk());
    auto* sentinel=&owner->Tasks->Sentinel;
    for(auto* node=sentinel->Next;node!=sentinel;node=node->Next) {
        ok&=static_cast<std::uint8_t>(writer->Begin_Chunk(0x40002));
        auto* task=node->Value ? static_cast<std::uint8_t*>(node->Value)-0x40 : nullptr;
        Save_Build_Task_YW(task,writer); // Original deliberately ignores this result.
        ok&=static_cast<std::uint8_t>(writer->End_Chunk());
    }
    return static_cast<std::uint8_t>(static_cast<std::uint8_t>(writer->End_Chunk())&ok);
}
REIMPL_REPLACE(0x140526470,leaf::Save_Build_System_ZD);
bool Has_Selectable_At_Point_ZD(const float* point) {
    auto* game=*engine::modes::Manager_Field<Game_ZD*,0x38>();
    // signature from call site 140437179: only rcx=game is defined, RAX consumed.
    using Get=void*(*)(void*);
    void* systems=(*reinterpret_cast<Get**>(game))[71](game);
    if(!systems) return false;
    void* spatial=::leaf::Find_Element_By_Key_Int_20_Entry(systems,8);
    if(!spatial) return false;
    game_stl::Vector<std::uint32_t> results{};
    leaf_h::SentinelRecord query;
    leaf_h::Init_Sentinel_Record(&query);
    // Query layout follows 1404371b8..14043720b and the 0x48-byte constructor.
    auto* scan=reinterpret_cast<Query_ZD*>(&query);
    scan->RadiusX=0;scan->RadiusY=0;
    scan->Reserved08=0;
    const float frame=static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>());
    scan->Left=point[0];scan->Top=point[1];
    scan->Right=point[0];scan->Bottom=point[1];
    scan->Start=frame;scan->End=frame;
    scan->MaskA=0x3fffff;scan->MaskB=0x3fffff;
    scan->Results=&results;
    Query_Swept_Ellipse_YW(spatial,scan);
    bool found=false;
    std::uint32_t i=0;
    while(i<results.size()) {
        auto* object=static_cast<Select_Object_ZD*>(collision::Find_Object_By_Id((*engine::modes::Manager_Field<Game_ZD*,0x38>())->Registry,results.First[i]));
        if(object && object->Type->Selectable) {found=true;break;}
        ++i;
    }
    if(results.First) game_stl::Deallocate_Bytes(results.First,static_cast<std::uint64_t>(reinterpret_cast<std::uintptr_t>(results.End)-reinterpret_cast<std::uintptr_t>(results.First))&~std::uint64_t{3});
    return found;
}
REIMPL_REPLACE(0x140437150,leaf::Has_Selectable_At_Point_ZD);
void Service_Scoring_Script_ZD(void* self) {
    auto* owner=static_cast<Script_Owner_ZD*>(self);
    if(!engine::ai::Scoring_Script_State(self)) return;
    using namespace luascript;
    auto log=[](const char* format) {
        leaf_f::Log_Masked_Formatted(8,format,"TheGameScoringManagerClass::Service");
    };
    log("%s -- \n");
    auto get_number=[&](const char* name)->LuaNumber* {
        auto* value=static_cast<LuaVar*>(Forward_Object58_Flag_Entry(owner->Script,const_cast<char*>(name),0));
        LuaNumber* number=nullptr;
        if(value) {
            value->AddRef();
            for(auto* type=value->Get_Type_Info();type;type=type->Parent) {
                if(engine::lua::Type_Matches(type,0x140a157c0)) {value->AddRef();number=static_cast<LuaNumber*>(value);break;}
            }
            value->Release();
        }
        return number;
    };
    LuaNumber* rate=get_number("ServiceRate");
    LuaNumber* last=get_number("LastService");
    const float now=static_cast<float>(static_cast<std::uint32_t>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()))/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    if(rate && (!last || static_cast<double>(now)-last->Value>rate->Value)) {
        log("%s -- Pump_Threads\n");
        Resume_Script_Threads_YZ(owner->Script);
        if(static_cast<Script_Status_ZD*>(owner->Script)->Finished) {
            if(owner->Script) {static_cast<LuaVar*>(owner->Script)->Release();owner->Script=nullptr;}
            if(last) last->Release();
            rate->Release();return;
        }
        if(!last) {
            last=static_cast<LuaNumber*>(game_stl::Game_New(0x18));
            if(last) {last->RefCount=0;engine::lua::Initialize_Number_Header(last);last->AddRef();}
        }
        last->Value=static_cast<double>(now);
        Forward_Object58_Two_Pointers_Entry(owner->Script,last,const_cast<char*>("LastService"));
    }
    if(last) last->Release();
    if(rate) rate->Release();
}
REIMPL_REPLACE(0x140488660,leaf::Service_Scoring_Script_ZD);
}

namespace leaf {
void* Construct_Lua_Script_ZD(void* self) {
    auto* script=static_cast<Lua_Script_ZD*>(self);
    Construct_Lua_User_WI(self,0,1);
    game::Construct_Signal_Generator(&script->Signal_Vtable);
    script->Current_Thread=-1;script->State=nullptr;
    engine::lua::Install_Script_Tables(self);
    script->Threads=nullptr;script->Threads_End=nullptr;script->Threads_Capacity=nullptr;
    // Original only clears the first qword of each small buffer.
    script->Name.Pointer=nullptr;script->Name.Size=0;script->Name.Capacity=15;
    script->Path.Pointer=nullptr;script->Path.Size=0;script->Path.Capacity=15;
    script->Description.Pointer=nullptr;script->Description.Size=0;script->Description.Capacity=15;
    script->Pending=nullptr;
    const std::uint32_t flags=0x100;
    const std::uint16_t flags2=1;
    std::memcpy(script->Flags121,&flags,4);std::memcpy(script->Flags125,&flags2,2);
    script->Context=nullptr;
    script->Id=engine::lua::Next_Script_ID();
    ++engine::lua::Next_Script_ID();
    script->Counter=0;
    const auto registration=engine::lua::Capture_Script_Registration(self);
    engine::lua::Script_Initialization_Hold hold(self);
    try {
        if(Initialize_Script_State_ZA(self)) {
            const int status=leaf::luaD_rawrunprotected(static_cast<lua50::lua_State*>(script->State),+[](lua50::lua_State*,void* object){
                engine::lua::Bind_Script_Debug_Query(object);Register_Script_Builtins_XB(object);
            },self);
            if(status)engine::lua::Throw_Script_Initialization_Error(static_cast<lua50::lua_State*>(script->State),status);
        }
    }catch(...){engine::lua::Destroy_Partial_Script(self,registration);throw;}
    return self;
}
REIMPL_REPLACE(0x140242570,leaf::Construct_Lua_Script_ZD);
}
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_xu/leaf_api_xu.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_zf/leaf_api_zf.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_uk/leaf_api_uk.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_yx/leaf_api_yx.hpp"
namespace {
struct Evaluator_ZD { std::uint8_t Pad[0x88]; void* Script; };
static_assert(offsetof(Evaluator_ZD, Script)==0x88);
struct Context_Data_ZD { std::uint8_t Pad[0x48]; void* Target; void* Player; };
static_assert(offsetof(Context_Data_ZD, Target)==0x48);
static_assert(offsetof(Context_Data_ZD, Player)==0x50);
struct Context_ZD { std::uint8_t Pad[0x58]; Context_Data_ZD* Data; };
static_assert(offsetof(Context_ZD, Data)==0x58);
// LuaVar slots are declared in lua_script.hpp: 0 AddRef, 1 Release, 4 Get_Type_Info.
bool Is_Lua_Type_ZD(luascript::LuaVar* value,std::uintptr_t type_va) {
    if(!value) return false;
    for(auto* type=value->Get_Type_Info();type;type=type->Parent)
        if(engine::lua::Type_Matches(type,type_va)) return true;
    return false;
}
struct Visibility_Type_ZD {
    std::uint8_t Pad[0x27]; std::uint8_t Special;
    std::uint8_t Pad28[0x61]; std::uint8_t Fog_Model;
};
static_assert(offsetof(Visibility_Type_ZD, Special)==0x27);
static_assert(offsetof(Visibility_Type_ZD, Fog_Model)==0x89);
struct Visibility_Object_ZD {
    std::uint8_t Pad[0x58]; std::int32_t Owner;
    std::uint8_t Pad5c[0x1c]; float Position[3];
    std::uint8_t Pad84[0x214]; Visibility_Type_ZD* Type; void* Model;
    std::uint8_t Pad2a8[0xe6]; std::int8_t Ability38e;
    std::uint8_t Pad38f[3]; std::int8_t Ability392;
    std::uint8_t Pad393[0x14]; std::uint8_t Model_Locked;
};
static_assert(offsetof(Visibility_Object_ZD, Owner)==0x58);
static_assert(offsetof(Visibility_Object_ZD, Position)==0x78);
static_assert(offsetof(Visibility_Object_ZD, Type)==0x298);
static_assert(offsetof(Visibility_Object_ZD, Model)==0x2a0);
static_assert(offsetof(Visibility_Object_ZD, Ability38e)==0x38e);
static_assert(offsetof(Visibility_Object_ZD, Ability392)==0x392);
static_assert(offsetof(Visibility_Object_ZD, Model_Locked)==0x3a7);
struct Visibility_Game_ZD { std::uint8_t Pad[0x2a0]; void* Fog; };
static_assert(offsetof(Visibility_Game_ZD, Fog)==0x2a0);
struct Tint_ZD { std::uint8_t Pad[0x40]; float Red,Green,Blue; std::uint8_t Pad4c[8]; std::uint8_t Visible; };
static_assert(offsetof(Tint_ZD, Red)==0x40);
static_assert(offsetof(Tint_ZD, Green)==0x44);
static_assert(offsetof(Tint_ZD, Blue)==0x48);
static_assert(offsetof(Tint_ZD, Visible)==0x54);
struct Battle_Owner_ZD { std::uint8_t Pad[0x3c0]; std::uint32_t Music; std::int32_t Battle_Frame; };
static_assert(offsetof(Battle_Owner_ZD, Music)==0x3c0);
static_assert(offsetof(Battle_Owner_ZD, Battle_Frame)==0x3c4);
struct Player_Data_ZD { std::uint8_t Pad[0x6d0]; void* Battle_Sound; };
static_assert(offsetof(Player_Data_ZD, Battle_Sound)==0x6d0);
struct Battle_Player_ZD { std::uint8_t Pad[0x68]; Player_Data_ZD* Data; };
static_assert(offsetof(Battle_Player_ZD, Data)==0x68);
}
namespace leaf {
std::uint32_t Evaluate_Script_ZD(void* self,void* context,double* output) {
    using namespace luascript;
    auto* evaluator=static_cast<Evaluator_ZD*>(self);auto* input=static_cast<Context_ZD*>(context);
    if(!evaluator->Script || !input || !input->Data || !output)return 0;
    auto* state=*reinterpret_cast<lua50::lua_State**>(static_cast<unsigned char*>(evaluator->Script)+0x58);
    if(!state)return 0;
    struct Held {lua50::lua_State* State;std::ptrdiff_t StackOffset;LuaVar* Target=nullptr;LuaVar* Player=nullptr;LuaTable* Arguments=nullptr;LuaVar* First=nullptr;LuaVar* Second=nullptr;LuaVar* Result=nullptr;LuaVar* Number=nullptr;LuaVar* Cleanup=nullptr;} held{state,reinterpret_cast<char*>(state->top)-reinterpret_cast<char*>(state->stack)};
    auto release=+[](void* p) noexcept {auto& h=*static_cast<Held*>(p);LuaVar* values[]={h.Cleanup,h.Number,h.Result,h.Second,h.First,h.Arguments,h.Player,h.Target};auto* vm=h.State;auto offset=h.StackOffset;h={};for(auto* value:values)if(value)value->Release();vm->top=reinterpret_cast<decltype(vm->top)>(reinterpret_cast<char*>(vm->stack)+offset);};
    return engine::lua::With_Cleanup(&held,release,[&]{
        bool success=false;
        engine::lua::With_Target_Recovery(state,[&]{
            if(input->Data->Target){held.Target=static_cast<LuaVar*>(Get_Target_Location_Wrapper_XU(input->Data->Target,evaluator->Script,1));if(held.Target)held.Target->AddRef();}
            held.Player=static_cast<LuaVar*>(Get_Player_Result_QQ(input->Data->Player,evaluator->Script));if(held.Player)held.Player->AddRef();
            if(held.Player)Forward_Object58_Two_Pointers_Entry(evaluator->Script,held.Player,const_cast<char*>("PlayerObject"));
            else {lua_pushstring(state,"PlayerObject");lua_pushnil(state);lua_settable(state,-10001);}
            // Recovered behavior:absent Target leaves the previous global in place.
            if(held.Target)Forward_Object58_Two_Pointers_Entry(evaluator->Script,held.Target,const_cast<char*>("Target"));
            held.Arguments=Alloc_Lua_Table();if(!held.Arguments)throw std::bad_alloc();held.Arguments->AddRef();
            auto append=[&](LuaVar*& value,std::uintptr_t key){
                Find_Lua_Hash_Reference_OQ(context,*reinterpret_cast<std::uint32_t*>(&engine::ai::Perception_Token_Slot(key)),reinterpret_cast<void**>(&value));
                if(!value)return;
                if(Is_Lua_Type_ZD(value,0x140a15790)){auto* table=static_cast<LuaTable*>(value);Insert_Reversed_References_SQ(&held.Arguments->Value,held.Arguments->Value.Last,table->Value.Last,table->Value.First);}
                else if(held.Arguments->Value.Last==held.Arguments->Value.End)Insert_Reference_SV(&held.Arguments->Value,held.Arguments->Value.Last,&value);
                else {*held.Arguments->Value.Last=value;value->AddRef();++held.Arguments->Value.Last;}
            };
            append(held.First,0x140a43f10);append(held.Second,0x140a43f14);
            Invoke_Named_Callback_YW(evaluator->Script,reinterpret_cast<void**>(&held.Result),"Evaluate",held.Arguments,0);
            if(Is_Lua_Type_ZD(held.Result,0x140a157c0)){held.Number=held.Result;held.Number->AddRef();}
            if(held.Result){auto* result=held.Result;held.Result=nullptr;result->Release();}
            Invoke_Named_Callback_YW(evaluator->Script,reinterpret_cast<void**>(&held.Cleanup),"Evaluator_Clean_Up",nullptr,0);
            if(held.Cleanup){auto* cleanup=held.Cleanup;held.Cleanup=nullptr;cleanup->Release();}
            Queue_Sole_Reference_UQ(&held.Arguments,0,0,0);
            success=held.Number!=nullptr;
            if(success)*output=static_cast<LuaNumber*>(held.Number)->Value;
        });
        return success?1u:0u;
    });
}
REIMPL_REPLACE(0x140652040,leaf::Evaluate_Script_ZD);
void Update_Object_Tint_ZD(void* self,void* object) {
    if(!object) return;
    auto* tint=static_cast<Tint_ZD*>(self);
    auto* unit=static_cast<Visibility_Object_ZD*>(object);
    tiny::Do_Nothing();
    const auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>());
    void* fog=(*engine::modes::Manager_Field<Visibility_Game_ZD*,0x38>())->Fog;
    if(foundation::load_flag()) fog=nullptr;
    if(fog && unit->Type->Fog_Model) {
        Remove_Fogged_Model_UB(fog,object);
        tiny::Do_Nothing();
    }
    bool visible=true;
    if(unit->Owner==player) {tint->Red=1.0f;tint->Green=1.0f;tint->Blue=0.0f;}
    else if(!Is_Unit_Ability_Enabled_VU(object,3,1) && Check_Mode_Grid_Points_PC(*engine::modes::Manager_Field<void*,0x38>(),player,object,0) && engine::visibility::Fog_Of_War_Enabled() && !*events::Scheduled_Field<std::uint8_t,0xbe>()) visible=false;
    tint->Visible=static_cast<std::uint8_t>(visible);
    if(fog) {
        if(visible) Remove_Fogged_Model_UB(fog,object);else Forward_Create_Fogged_Model_ZF(fog,object);
        tiny::Do_Nothing();
    }
    if(visible) tint->Green=1.0f;else {tint->Red=0;tint->Green=0;tint->Blue=0;}
    if(unit->Model && !unit->Model_Locked) Set_Flag_Pair(unit->Model,static_cast<std::uint8_t>(!visible));
}
REIMPL_REPLACE(0x14053daa0,leaf::Update_Object_Tint_ZD);
void Notify_Unit_Battle_ZD(void* self,void* attacker,void* target) {
    auto* owner=static_cast<Battle_Owner_ZD*>(self);
    auto* a=static_cast<Visibility_Object_ZD*>(attacker);
    auto* b=static_cast<Visibility_Object_ZD*>(target);
    void* player=Current_Pointer(::players::Primary_Field<void>());
    if(!player) return;
    auto player_of=[](Visibility_Object_ZD* unit) {return collision::Find_Owner_By_Index(::players::Primary_Field<void>(),unit->Owner);};
    bool own_a=false;
    if(a && (player_of(a)==player || (a->Type->Special==1 && Child_Id_Lookup_Then_Flag_Clear(a,player,0)))) own_a=true;
    if((b && (player_of(b)==player || (b->Type->Special==1 && Child_Id_Lookup_Then_Flag_Clear(b,player,0)))) || own_a) {
        if(*audio::Music_Field<std::int32_t,0xc>()!=7) Play_Environment_Music_UK(engine::modes::Manager_Field<void,0x0>(),0);
        owner->Music=0;
    }
    if(owner->Battle_Frame==0 && b && a) {
        void* other=player_of(b);
        if(Child_Id_Lookup_Then_Check(a,other,0) && (b->Ability38e!=-1 || b->Ability392!=-1)) {
            if(player_of(b)!=player) {
                other=player_of(b);
                if(!Flag_Table_Is_Clear_For_Entry(other,player) || b->Type->Special!=1) return;
            }
            owner->Battle_Frame=static_cast<std::int32_t>(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()) * *audio::Audio_Constants_Field<float,0x1c0>());
            void* sound=static_cast<Battle_Player_ZD*>(player)->Data->Battle_Sound;
            if(sound) {
                Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0.0f,0,0);
                float position[3]={b->Position[0],b->Position[1],b->Position[2]};
                Create_UI_Effect_YX(engine::ui::Command_Bar_At<void,0x140b27f60>(),position,4.0f,0xffffffff,0,nullptr);
            }
        }
    }
}
REIMPL_REPLACE(0x1404d8ae0,leaf::Notify_Unit_Battle_ZD);
}
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
namespace {
struct Movement_Signal_ZD {
    std::uint8_t Pad[0x10]; std::uint8_t Done,Arrived;
    std::uint8_t Pad12[6]; luascript::LuaVar* Object; void* Destination;
};
static_assert(offsetof(Movement_Signal_ZD, Done)==0x10);
static_assert(offsetof(Movement_Signal_ZD, Arrived)==0x11);
static_assert(offsetof(Movement_Signal_ZD, Object)==0x18);
static_assert(offsetof(Movement_Signal_ZD, Destination)==0x20);
struct TaskForce_ZD { std::uint8_t Pad[0xf0]; void* Script_Context; };
static_assert(offsetof(TaskForce_ZD, Script_Context)==0xf0);
struct Path_Type_ZD { std::uint8_t Pad[0xf8]; game_stl::String Name; };
static_assert(offsetof(Path_Type_ZD, Name)==0xf8);
struct Path_Object_ZD { std::uint8_t Pad[0x298]; Path_Type_ZD* Type; std::uint8_t Pad2a0[0x10]; void* Team; };
static_assert(offsetof(Path_Object_ZD, Type)==0x298);
static_assert(offsetof(Path_Object_ZD, Team)==0x2b0);
struct Space_Signal_ZD {
    std::uint8_t Pad[0x14]; std::uint8_t Done,Changed; std::uint8_t Pad16[2]; void* Object;
    std::uint8_t Pad20[0x10]; void* Primary; void* Secondary;
};
static_assert(offsetof(Space_Signal_ZD, Done)==0x14);
static_assert(offsetof(Space_Signal_ZD, Changed)==0x15);
static_assert(offsetof(Space_Signal_ZD, Object)==0x18);
static_assert(offsetof(Space_Signal_ZD, Primary)==0x30);
static_assert(offsetof(Space_Signal_ZD, Secondary)==0x38);
struct Intrusive_List_ZD { void* Vtable; void* Sentinel[1]; void* First; };
static_assert(offsetof(Intrusive_List_ZD, Sentinel)==8);
static_assert(offsetof(Intrusive_List_ZD, First)==0x10);
void* Block_Owner_ZD(void* signal) {return static_cast<std::uint8_t*>(signal)-0x30;}
void* Get_Block_Context_ZD(void* signal) {
    return reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(Block_Owner_ZD(signal)));
}
void* Get_Wrapped_Object_ZD(void* wrapper) {return ::engine::lua::Wrapped_Object_Value<void*>(wrapper);}
void* Get_Script_Context_ZD(void* owner) {return reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(owner));}
bool Intrusive_Empty_ZD(void* list) {
    auto* value=static_cast<Intrusive_List_ZD*>(list);return value->First==value->Sentinel;
}
}
namespace leaf {
void Movement_Receive_Signal_ZD(void* self,void* sender,std::uint32_t signal,void* data) {
    auto* state=static_cast<Movement_Signal_ZD*>(self);
    auto get_task=[&]()->TaskForce_ZD* {
        auto* value=static_cast<luascript::LuaVar*>(Get_Block_Context_ZD(self));
        return Is_Lua_Type_ZD(value,0x140a441e0)?reinterpret_cast<TaskForce_ZD*>(value):nullptr;
    };
    switch(signal) {
    case 10: {
        auto* task=get_task();if(task) Invoke_GUI_Command_YV(task,13,nullptr,0);
        state->Arrived=1;break;
    }
    case 11: {
        state->Done=1;auto* task=get_task();
        if(task) {
            auto* object=static_cast<Path_Object_ZD*>(Get_Wrapped_Object_ZD(state->Destination));
            const char* name=object->Type->Name.c_str();
            void* script=Get_Script_Context_ZD(task->Script_Context);
            Script_Error_VR(script,"MovementBlockStatus::Receive_Signal -- Object Move Canceled.  Unable to path to %s.",name);
        }
        break;
    }
    case 16:case 27:
        state->Done=1;
        if(state->Object) {state->Object->Release();state->Object=nullptr;}
        break;
    case 17: {
        state->Done=0;state->Arrived=0;
        auto* task=get_task();if(task) Invoke_GUI_Command_YV(task,0,nullptr,0);
        void* listener=Block_Owner_ZD(self)?self:nullptr;
        void* generator=data?static_cast<std::uint8_t*>(data)+0x38:nullptr;
        Attach_Signal_If_Present_QP(statics::Signal_Generator(),generator,listener,18);break;
    }
    case 18: {
        auto* task=get_task();if(task) Invoke_GUI_Command_YV(task,1,nullptr,0);
        void* listener=Block_Owner_ZD(self)?self:nullptr;
        Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),sender,listener,18);
        if(state->Object && Get_Wrapped_Object_ZD(state->Object)) {
            auto* object=static_cast<Path_Object_ZD*>(Get_Wrapped_Object_ZD(state->Object));
            void* generator=object->Team?static_cast<std::uint8_t*>(object->Team)+0x38:nullptr;
            if(generator==sender) state->Arrived=1;
        }
        break;
    }
    default:break;
    }
}
REIMPL_REPLACE(0x1406af640,leaf::Movement_Receive_Signal_ZD);
void Space_Movement_Receive_Signal_ZD(void* self,void* sender,std::int32_t signal) {
    if(signal==9) return;
    auto* state=static_cast<Space_Signal_ZD*>(self);
    void* object=sender?static_cast<std::uint8_t*>(sender)-0x38:nullptr;
    auto remove=[](void* list,void* value) {::leaf::Detach_Intrusive_Membership_BP(list,value);};
    auto mark=[&](std::uint8_t done,std::uint8_t changed) {state->Done=done;state->Changed=changed;};
    if(signal==10) {
        if(state->Primary) {
            void* link=object?static_cast<std::uint8_t*>(object)+0x18:nullptr;
            remove(state->Primary,link);
            void* owner=Get_Block_Context_ZD(self);
            void* script=Get_Script_Context_ZD(static_cast<TaskForce_ZD*>(owner)->Script_Context);
            void* wrapper=engine::lua::Wrap_Game_Object(object,script,1);
            auto* value=static_cast<luascript::LuaVar*>(reimpl::original<void*(*)(void*,void*)>(0x140256d40)(Block_Owner_ZD(self),wrapper));
            if(value) value->AddRef();
            Invoke_GUI_Command_YV(owner,18,value,0);
            Queue_Sole_Reference_UQ(&value,0,0,0);
            if(Intrusive_Empty_ZD(state->Primary)) mark(1,1);
            if(value) value->Release();
            return;
        }
    } else {
        if(signal!=11 && signal!=16 && signal!=26) return;
        void* listener=Block_Owner_ZD(self)?self:nullptr;
        void* generator=object?static_cast<std::uint8_t*>(object)+0x38:nullptr;
        Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),generator,listener,10);
        Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),generator,listener,11);
        Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),generator,listener,16);
        Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),generator,listener,26);
        if(object==state->Object) {state->Object=nullptr;mark(1,1);return;}
        if(state->Secondary && state->Primary) {
            void* link=object?static_cast<std::uint8_t*>(object)+0x18:nullptr;
            remove(state->Primary,link);remove(state->Secondary,link);
            if(!Intrusive_Empty_ZD(state->Primary) && !Intrusive_Empty_ZD(state->Secondary)) return;
            state->Changed=1;state->Done=static_cast<std::uint8_t>(!Intrusive_Empty_ZD(state->Secondary));return;
        }
    }
    mark(0,1);
}
REIMPL_REPLACE(0x14073ab80,leaf::Space_Movement_Receive_Signal_ZD);
}
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_yb/leaf_api_yb.hpp"
#include "game/leaf/leaf_yc/leaf_api_yc.hpp"
#include "game/leaf/leaf_yd/leaf_api_yd.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
#include "game/leaf/leaf_yk/leaf_api_yk.hpp"
#include "game/leaf/leaf_yj/leaf_api_yj.hpp"
#include "game/application/development_session.hpp"
#include <cstdio>
namespace leaf {
std::uintptr_t Dispatch_Ability_Control_ZD(void* control) {
    const auto mode=*engine::ui::Command_Bar_At<std::int32_t,0x140b2a07c>();
    const auto ability=static_cast<std::int32_t>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(control),0));
    auto source=ability;
    const bool source_override=leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(control),3)==1;
    if(source_override) source=static_cast<std::int32_t>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(control),4));
    void* ui=engine::ui::Command_Bar_At<void,0x140b27f60>();
    // Switch decoded from RVA table 140347078 and byte table 1403470a8.
    switch(ability) {
    case 13:case 15:case 16:case 18:case 20:case 22:case 27:case 45:case 51:case 53:case 58:case 64:case 66:
        Invoke_Selected_Ability_YJ(ui,ability,0,0,source);break;
    case 19:case 21:Invoke_Selected_Ability_YJ(ui,ability,1,0,source);break;
    case 59:Invoke_Selected_Ability_YJ(ui,ability,6,0,source);break;
    case 14:if(mode==3) Invoke_Force_Ability_YF(ui,static_cast<std::uint32_t>(ability));break;
    case 17:case 26:case 28:case 42:case 71:case 74:
        if(mode==3) Invoke_Ability_Target_YB(ui,ability,2);else if(mode==2) Invoke_Ability_Target_YB(ui,ability,3);break;
    case 23:if(mode==3) Invoke_Instant_Stun_YC(ui,ability,0,0);break;
    case 24:if(mode==3) Invoke_Instant_Heal_YB(ui,ability);break;
    case 25:if(mode==3) Convert_Area_Ability_YD(ui,static_cast<std::uint32_t>(ability));break;
    case 47:Activate_First_Group_Object_YK(ui,ability);break;
    case 50:case 67:case 73:if(mode==3) Invoke_Ability_Target_YB(ui,ability,2);break;
    case 55:if(mode==2) {
        // 1402dccf0 ignores RAX; this branch tail-calls a void callee.
        Add_Ability_Target_YZ(ui,control);return 0;
    }break;
    default:
        if(engine::development::Background()) {
            const auto saved_error=GetLastError();
            char power[2]{};
            if(GetEnvironmentVariableA("EAW_FORK_POWER_TEST",power,2)==1 && power[0]=='1') {
                std::fprintf(stderr,"Fork ability dispatch: ability=%d source=%d override=%u\n",
                             ability,source,unsigned(source_override));
                std::fflush(stderr);
            }
            SetLastError(saved_error);
        }
        Toggle_Selected_Ability_YJ(ui,ability,source);break;
    }
    return Reset_Tactical_Components_PT(ui);
}
REIMPL_REPLACE(0x140346ea0,leaf::Dispatch_Ability_Control_ZD);
extern "C" void* Owned_Named_Method_140346ea0() noexcept {return reinterpret_cast<void*>(&leaf::Dispatch_Ability_Control_ZD);}
}
#include "game/leaf/leaf_bl/leaf_api_bl.hpp"
#include "game/leaf/leaf_iv/leaf_api_iv.hpp"
#include "game/leaf/leaf_vb/leaf_api_vb.hpp"
#include "game/leaf/leaf_vg/leaf_api_vg.hpp"
#include "game/leaf/leaf_xd/leaf_api_xd.hpp"
#include "game/leaf/leaf_xk/leaf_api_xk.hpp"
namespace {
struct Chart_Event_ZD { std::int32_t Kind;std::uint32_t Pad;game_stl::String Control;std::uint8_t Checked; };
static_assert(offsetof(Chart_Event_ZD, Kind)==0);
static_assert(offsetof(Chart_Event_ZD, Control)==8);
static_assert(offsetof(Chart_Event_ZD, Checked)==0x28);
}
namespace leaf {
// Callback installed by 140096420; its tail targets are declared void.
void Campaign_Chart_Event_ZD(void* event) {
    auto* input=static_cast<Chart_Event_ZD*>(event);
    if(!Back_Entry_Has_Id(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a112a8))) return;
    auto matches=[&](const char* text,std::size_t length) {return input->Control.Size==length && std::memcmp(input->Control.c_str(),text,length)==0;};
    if(input->Kind==0 || (input->Kind==1 && matches("IDC_BUTTON_CLOSE",16))) {Close_Data_Chart_Stats_Dialog();return;}
    if(input->Kind!=2 || !input->Checked) return;
    if(input->Control.Size==19 && std::memcmp(input->Control.c_str(),"IDC_DROID_LOG_RADIO",19)==0) {Close_Data_Chart_Stats_Dialog();Show_Droid_Log_Dialog_VG();return;}
    if(matches("IDC_DATA_CHART_RADIO",20)) {Close_Data_Chart_Stats_Dialog();Show_Campaign_Chart_XK();return;}
    if(input->Control.Size==19 && std::memcmp(input->Control.c_str(),"IDC_TECH_TREE_RADIO",19)==0) {Close_Data_Chart_Stats_Dialog();Initialize_Tech_Tree_Dialog_VB();return;}
    if(matches("IDC_SUMMARY_SCREEN_RADIO",24)) {
        Close_Data_Chart_Stats_Dialog();
        if(!*reimpl::at<std::uint8_t>(0x140a62590)) Show_Production_Summary_YX(*engine::modes::Manager_Field<void*,0x38>());
        return;
    }
    std::uint8_t economy=0,military=0,planets=0,tech=0;
    if(matches("IDC_RADIO_ECONOMY",17)) economy=1;
    else if(matches("IDC_RADIO_MILITARY",18)) military=1;
    else if(matches("IDC_RADIO_PLANETS",17)) planets=1;
    else if(matches("IDC_RADIO_TECH",14)) tech=1;
    else return;
    *reimpl::at<std::uint8_t>(0x140a112ac)=economy;
    *reimpl::at<std::uint8_t>(0x140a61e49)=military;
    *reimpl::at<std::uint8_t>(0x140a61e4a)=planets;
    *reimpl::at<std::uint8_t>(0x140a61e4b)=tech;
    Refresh_Campaign_Chart_XD();
}
REIMPL_REPLACE(0x140096d90,leaf::Campaign_Chart_Event_ZD);
}
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_vz/leaf_api_vz.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/leaf/leaf_wk/leaf_api_wk.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
namespace {
struct UI_Node_ZD {
    UI_Node_ZD* Left;UI_Node_ZD* Parent;UI_Node_ZD* Right;
    std::uint8_t Color,Nil;std::uint8_t Pad[6];std::uint64_t Key;void* Value;
};
static_assert(offsetof(UI_Node_ZD, Left)==0);
static_assert(offsetof(UI_Node_ZD, Parent)==8);
static_assert(offsetof(UI_Node_ZD, Right)==0x10);
static_assert(offsetof(UI_Node_ZD, Nil)==0x19);
static_assert(offsetof(UI_Node_ZD, Key)==0x20);
static_assert(offsetof(UI_Node_ZD, Value)==0x28);
struct UI_Map_ZD {UI_Node_ZD* Head;std::uint64_t Size;};
struct Button_Pair_ZD {void* Main;void* Overlay;std::uint8_t Dirty;};
static_assert(offsetof(Button_Pair_ZD, Main)==0);
static_assert(offsetof(Button_Pair_ZD, Overlay)==8);
static_assert(offsetof(Button_Pair_ZD, Dirty)==0x10);
struct Icon_Owner_ZD {
    std::uint8_t Pad[0xfc0];void* Camera;
    std::uint8_t PadFC8[0x40];float Width,Height;
    std::uint8_t Pad1010[0xfe8];UI_Map_ZD Buttons;
    std::uint8_t Pad2008[0x10];UI_Map_ZD Objects;
    std::uint8_t Pad2028[0xf4];std::int32_t Mode;
    std::uint8_t Pad2120[0x57b];std::uint8_t Fixed_Spacing;
};
static_assert(offsetof(Icon_Owner_ZD, Camera)==0xfc0);
static_assert(offsetof(Icon_Owner_ZD, Width)==0x1008);
static_assert(offsetof(Icon_Owner_ZD, Height)==0x100c);
static_assert(offsetof(Icon_Owner_ZD, Buttons)==0x1ff8);
static_assert(offsetof(Icon_Owner_ZD, Objects)==0x2018);
static_assert(offsetof(Icon_Owner_ZD, Mode)==0x211c);
static_assert(offsetof(Icon_Owner_ZD, Fixed_Spacing)==0x269b);
struct Camera_Game_ZD {std::uint8_t Pad[0x90];void* Camera;};
static_assert(offsetof(Camera_Game_ZD, Camera)==0x90);
struct UI_Metrics_ZD {std::uint8_t Pad[0x14];float Width;std::uint8_t Pad18[0x18];float Scale;};
static_assert(offsetof(UI_Metrics_ZD, Width)==0x14);
static_assert(offsetof(UI_Metrics_ZD, Scale)==0x30);
UI_Node_ZD* Find_UI_Node_ZD(UI_Map_ZD& map,std::uint64_t key) {
    auto* candidate=map.Head;auto* node=map.Head->Parent;
    while(!node->Nil) {if(node->Key<key) node=node->Right;else {candidate=node;node=node->Left;}}
    return !candidate->Nil && candidate->Key<=key && candidate!=map.Head?candidate:nullptr;
}
void* UI_Control_ZD(std::int32_t id) {return reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id));}
// signature from call sites 140312265/1403122c4/1403124e1: only RCX is defined;
// RAX points at metrics. The slot numbers are kept explicit at every use.
UI_Metrics_ZD* UI_Metrics_At_ZD(void* object,std::size_t slot) {
    using Get=UI_Metrics_ZD*(*)(void*);return (*static_cast<Get**>(object))[slot](object);
}
}
namespace leaf {
void Position_Object_Ability_Icon_ZD(void* self,void* object,std::uint64_t key,std::int32_t index,std::int32_t count) {
    auto* owner=static_cast<Icon_Owner_ZD*>(self);
    void* camera=(*engine::modes::Manager_Field<Camera_Game_ZD*,0x38>())->Camera;
    auto* node=Find_UI_Node_ZD(owner->Buttons,key);
    Button_Pair_ZD* pair;
    if(node) pair=static_cast<Button_Pair_ZD*>(node->Value);
    else {
        void* main=UI_Control_ZD(0xf3);void* overlay=UI_Control_ZD(0xf4);
        pair=static_cast<Button_Pair_ZD*>(Create_Object_Icon_YW(self,reinterpret_cast<void*>(key),main,overlay,0));
        if(!pair) return;
        *static_cast<void**>(Find_Or_Insert_Qword_TC(&owner->Buttons,&key))=pair;
        Set_Pointer_Slot_RX(pair->Main,object,1);
    }
    pair->Dirty=0;
    engine::ui::Refresh_Object_Button(self,object,pair);
    // signature from call site 1403121bf: rcx=overlay, dl=1; return unused.
    using SetFlag=void(*)(void*,std::uint8_t);
    (*static_cast<SetFlag**>(pair->Overlay))[15](pair->Overlay,1);
    auto* unit=static_cast<Visibility_Object_ZD*>(object);
    float position[3]={unit->Position[0],unit->Position[1],unit->Position[2]};
    float screen[2]={0,0};
    Project_World_Point_BW(camera,position,&screen[0],&screen[1],nullptr);
    screen[0]*=owner->Width;screen[1]*=owner->Height;
    float origin[4];float direction[4];
    Camera_Pixel_Ray_RY(owner->Camera,static_cast<std::int32_t>(screen[0]),static_cast<std::int32_t>(screen[1]),origin,direction);
    float spacing=20.0f;
    if(!owner->Fixed_Spacing) {auto* metrics=UI_Metrics_At_ZD(pair->Main,77);spacing=metrics->Scale*metrics->Width+2.0f;}
    node=Find_UI_Node_ZD(owner->Objects,reinterpret_cast<std::uint64_t>(object));
    if(node) UI_Metrics_At_ZD(static_cast<Button_Pair_ZD*>(node->Value)->Main,76);
    // Original adds the combined centering/index offset to origin in this order.
    origin[0]+=-(static_cast<float>(count-1)*spacing)/2.0f+static_cast<float>(index)*spacing;
    const bool projected=Project_World_Point_BW(owner->Camera,origin,&screen[0],&screen[1],nullptr);
    screen[0]*=owner->Width;screen[1]*=owner->Height;
    Set_Pointer_Slot_RX(pair->Main,reinterpret_cast<void*>(static_cast<std::uintptr_t>(projected)),2);
    bool named=false;
    if(owner->Mode==2 && Child_Id_Lookup_Then_Flag_Clear(object,Current_Pointer(::players::Primary_Field<void>()),0)) {
        void* type;std::uint64_t state[2];
        auto ability=static_cast<std::int32_t>(Get_Usable_Unit_Ability_VX(self,object,&type,0));
        Get_Ability_State_VZ(self,state,object,ability);
        std::int32_t variant=0;
        if(static_cast<std::uint32_t>(state[0])!=2) {
            ability=static_cast<std::int32_t>(Get_Usable_Unit_Ability_VX(self,object,&type,1));
            std::uint64_t second[2];
            auto* value=static_cast<std::uint64_t*>(Get_Ability_State_VZ(self,second,object,ability));
            state[0]=*value;variant=1;
        }
        if(static_cast<std::uint32_t>(state[0])==2) {
            game_stl::String text;
            auto* result=Construct_Behavior_Name_BX(engine::ability::Table_As<void>(),reinterpret_cast<std::string*>(&text),variant,type);
            auto* name=reinterpret_cast<game_stl::String*>(result);
            // signature from call sites 1403123ed/14031249a: rcx=main, rdx=text.
            using SetText=void(*)(void*,const char*);
            (*static_cast<SetText**>(pair->Main))[26](pair->Main,name->c_str());
            game_stl::Tidy(&text);
            UI_Metrics_At_ZD(pair->Main,81)->Scale=1.0f;
            named=true;
        }
    }
    if(!named) {
        // signature from call site 1403124f8: rcx=main, edx=0.
        using Clear=void(*)(void*,std::uint32_t);(*static_cast<Clear**>(pair->Main))[26](pair->Main,0);
    }
    screen[1]+=owner->Height*0.048f;
    Set_Component_Position_OQ(pair->Main,screen,nullptr,1);
    Set_Component_Position_OQ(pair->Overlay,screen,nullptr,1);
}
REIMPL_REPLACE(0x1403120c0,leaf::Position_Object_Ability_Icon_ZD);
}
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_yp/leaf_api_yp.hpp"
#include "game/leaf/leaf_yy/leaf_api_yy.hpp"
namespace {
struct Component_Vector_ZD { void* Vtable;void** Data;std::int32_t Count;std::uint32_t Capacity; };
static_assert(offsetof(Component_Vector_ZD, Data)==8);
static_assert(offsetof(Component_Vector_ZD, Count)==0x10);
static_assert(offsetof(Component_Vector_ZD, Capacity)==0x14);
struct Panel_ZD { std::uint8_t Pad[0x560];Component_Vector_ZD Components; };
static_assert(offsetof(Panel_ZD, Components)==0x560);
struct Description_Type_ZD {
    std::uint8_t Pad[0x1888];game_stl::String* Names;std::int32_t Name_Count;
    std::uint8_t Pad1894[0x3b4];game_stl::String Description;
    std::uint8_t Pad1c68[0x5c8];game_stl::String Icon;
};
static_assert(offsetof(Description_Type_ZD, Names)==0x1888);
static_assert(offsetof(Description_Type_ZD, Name_Count)==0x1890);
static_assert(offsetof(Description_Type_ZD, Description)==0x1c48);
static_assert(offsetof(Description_Type_ZD, Icon)==0x2230);
void Append_Component_ZD(Component_Vector_ZD& vector,void* component) {
    const auto capacity=static_cast<std::int32_t>(vector.Capacity<<1)>>1;
    if(vector.Count>=capacity) {
        const auto increment=capacity/10<10?10:capacity/10;
        leaf::Resize_Pointer_Vector_BV(&vector,static_cast<std::uint32_t>(capacity+increment),0,1);
    }
    vector.Data[vector.Count]=component;++vector.Count;
}
float* Component_Left_ZD(void* widget) {return static_cast<float*>(statics::Field_Subobject_Or_Null<0x80, 0x2f8>(widget));}
float* Component_Right_ZD(void* widget) {return static_cast<float*>(statics::Field_Subobject_Or_Null<0x80, 0x2e0>(widget));}
void Copy_Wide_ZD(game_stl::WString& output,const game_stl::WString& source) {
    output.Size=source.Size;
    if(source.Size<8) {std::memcpy(output.Buffer,source.c_str(),16);output.Capacity=7;}
    else {
        auto capacity=source.Size|7;
        if(capacity>0x7ffffffffffffffeULL) capacity=0x7ffffffffffffffeULL;
        output.Pointer=static_cast<wchar_t*>(leaf::Allocate_Count_Wchars_IY(&output,capacity+1));
        std::memmove(output.Pointer,source.c_str(),source.Size*2+2);output.Capacity=capacity;
    }
}
void* Add_Panel_Texture_ZD(Component_Vector_ZD& vector,const char* texture,std::int32_t x,void* first=nullptr) {
    void* component=leaf::Clone_Component_YP(UI_Control_ZD(0x1ea),0,first,nullptr);
    // signature from call sites 1402f2103/1402f21e7/1402f2354:
    // rcx=component, rdx=texture, r8d=0; r9 holds the vtable scratch.
    using Texture=void(*)(void*,const char*,std::uint32_t);
    (*static_cast<Texture**>(component))[20](component,texture,0);
    // signature from call sites 1402f2118/1402f21fc/1402f2369:
    // rcx=component, xmm1=1.0; rdx is the vtable scratch, not an argument.
    using Scale=void(*)(void*,float);
    (*static_cast<Scale**>(component))[8](component,1.0f);
    float* left=Component_Left_ZD(UI_Control_ZD(0x1e5));
    leaf::Set_Pointer_Slot_RX(component,reinterpret_cast<void*>(static_cast<std::intptr_t>(x-static_cast<std::int32_t>(*left))),1);
    leaf::Set_Pointer_Slot_RX(component,nullptr,3);
    Append_Component_ZD(vector,component);
    return component;
}
}
namespace leaf {
void Populate_Type_Description_ZD(void* self,void* type) {
    auto* owner=static_cast<Panel_ZD*>(self);
    auto* definition=static_cast<Description_Type_ZD*>(type);
    game_stl::String icon,description,name;
    Copy_String_Construct(&icon,&definition->Icon);
    Copy_String_Construct(&description,&definition->Description);
    game_stl::Construct_Empty(&name);
    if(definition->Name_Count>0 && &name!=definition->Names) Assign_String_TA(&name,definition->Names->c_str(),definition->Names->Size);
    game_stl::WString title,body;
    auto* localized=static_cast<game_stl::WString*>(Find_Localized_Name_UQ(localization::Master_As<void>(),&description,1));
    Copy_Wide_ZD(title,*localized);
    localized=static_cast<game_stl::WString*>(Find_Localized_Name_UQ(localization::Master_As<void>(),&name,1));
    Copy_Wide_ZD(body,*localized);
    const char* texture=icon.c_str();
    void* background=UI_Control_ZD(0x1e5);
    const auto center=static_cast<std::int32_t>(*Component_Right_ZD(background)/2.0f);
    Add_Panel_Texture_ZD(owner->Components,"e_topbar2.tga",center);
    std::int32_t x=*engine::config::Game_Constants_Field<std::int32_t,0x139c>();
    if(texture) {
        x=*engine::config::Game_Constants_Field<std::int32_t,0x13a8>()-*engine::config::Game_Constants_Field<std::int32_t,0x139c>();
        void* component=Add_Panel_Texture_ZD(owner->Components,texture,x);
        Set_Pointer_Slot_RX(component,reinterpret_cast<void*>(static_cast<std::intptr_t>(*engine::config::Game_Constants_Field<std::int32_t,0x13ac>())),2);
        Set_Pointer_Slot_RX(component,reinterpret_cast<void*>(1),3);
        x=*engine::config::Game_Constants_Field<std::int32_t,0x13a0>()-*engine::config::Game_Constants_Field<std::int32_t,0x139c>();
    }
    const auto width=static_cast<std::int32_t>(*Component_Right_ZD(UI_Control_ZD(0x1e6)))+8;
    Create_Wrapped_Text_YY(self,UI_Control_ZD(0x1e6),&title,&owner->Components,nullptr,1,x,0,1,static_cast<std::uint32_t>(width));
    if(texture) {
        Component_Right_ZD(background);Component_Left_ZD(background);
        Add_Panel_Texture_ZD(owner->Components,"e_line.tga",center,reinterpret_cast<void*>(1));
    }
    Create_Wrapped_Text_YY(self,UI_Control_ZD(0x1e7),&body,&owner->Components,nullptr,1,0,0,0,0);
    game_stl::Tidy(&body);game_stl::Tidy(&title);game_stl::Tidy(&name);game_stl::Tidy(&description);game_stl::Tidy(&icon);
}
REIMPL_REPLACE(0x1402f1f20,leaf::Populate_Type_Description_ZD);
}
namespace {
struct Full_Panel_ZD {std::uint8_t Pad[0x560];Component_Vector_ZD Components;std::uint8_t Pad578[0x60];Component_Vector_ZD Alternate;};
static_assert(offsetof(Full_Panel_ZD, Components)==0x560);
static_assert(offsetof(Full_Panel_ZD, Alternate)==0x5d8);
struct String_Vector_ZD {void* Vtable;game_stl::String* Data;std::int32_t Count;};
static_assert(offsetof(String_Vector_ZD, Data)==8);
static_assert(offsetof(String_Vector_ZD, Count)==0x10);
void Empty_Wide_ZD(game_stl::WString& text) {text.Pointer=nullptr;text.Size=0;text.Capacity=7;}
void Format_Number_Wide_ZD(game_stl::WString& text,wchar_t* buffer,std::size_t count,const wchar_t* format,std::int32_t value) {
    leaf::Format_Wide_Counted_IY(buffer,count,format,value);
    Empty_Wide_ZD(text);
    leaf::Assign_Wide_Text_TC(&text,buffer,std::wcslen(buffer));
}
}
namespace leaf {
void* Populate_Detail_Panel_ZD(void* self,std::int32_t amount,const char* icon,void* title,void* body,std::int32_t credits,void* footer,void* icons,float icon_scale,float small_scale,std::uint8_t alternate,const float* body_color) {
    void* background=UI_Control_ZD(0x1e5);
    const float width=*Component_Right_ZD(background);
    const auto center=static_cast<std::int32_t>(width/2.0f);
    Create_Panel_Component_YW(self,0x1ea,(amount?"e_topbar.tga":"e_topbar2.tga"),center,0,1.0f,alternate,1);
    auto* panel=static_cast<Full_Panel_ZD*>(self);
    auto* output=alternate?&panel->Alternate:&panel->Components;
    wchar_t buffer[0x80];
    if(amount) {
        float color[4];
        engine::graphics::Color_Constructor<void*(*)(void*,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t)>(color,255,215,56,255);
        if(amount>0) engine::graphics::Set_Color_From_Bytes(color,0,255,0,255);
        else amount=-amount;
        game_stl::WString text;
        Format_Number_Wide_ZD(text,buffer,0x80,L"%d",amount);
        const auto x=*engine::config::Game_Constants_Field<std::int32_t,0x139c>();
        Create_Wrapped_Text_YY(self,UI_Control_ZD(alternate?0x1f0:0x1e9),&text,output,color,0,x,0,1,0);
        game_stl::Tidy(&text);

    }
    void* icon_component=nullptr;
    if(icon) {
        auto x=*engine::config::Game_Constants_Field<std::int32_t,0x13a8>();
        if(!amount) x-=*engine::config::Game_Constants_Field<std::int32_t,0x139c>();
        icon_component=Create_Panel_Component_YW(self,0x1ea,icon,x,0,icon_scale,alternate,1);
        Set_Pointer_Slot_RX(icon_component,reinterpret_cast<void*>(static_cast<std::intptr_t>(*engine::config::Game_Constants_Field<std::int32_t,0x13ac>())),2);
        Set_Pointer_Slot_RX(icon_component,reinterpret_cast<void*>(1),3);
    }
    if(credits>0) {
        game_stl::WString text;
        Format_Number_Wide_ZD(text,buffer,0x80,L"$ %d",credits);
        const auto x=*engine::config::Game_Constants_Field<std::int32_t,0x13a4>();
        Create_Wrapped_Text_YY(self,UI_Control_ZD(alternate?0x1f1:0x1eb),&text,output,nullptr,0,x,0,1,0);
        game_stl::Tidy(&text);
    }
    auto x=*engine::config::Game_Constants_Field<std::int32_t,0x13a0>();
    if(!icon) {
        if(!amount) x=*engine::config::Game_Constants_Field<std::int32_t,0x139c>();
        else x+=*engine::config::Game_Constants_Field<std::int32_t,0x139c>()-*engine::config::Game_Constants_Field<std::int32_t,0x13a8>();
    }else if(!amount) x-=*engine::config::Game_Constants_Field<std::int32_t,0x139c>();
    if(title) {
        auto text_width=static_cast<std::int32_t>(*Component_Right_ZD(UI_Control_ZD(0x1e6)));
        if(!credits) text_width+=8;
        Create_Wrapped_Text_YY(self,UI_Control_ZD(alternate?0x1ed:0x1e6),title,output,nullptr,1,x,0,1,static_cast<std::uint32_t>(text_width));
    }
    auto* images=static_cast<String_Vector_ZD*>(icons);
    void* footer_component=nullptr;
    bool continue_panel=true;
    if(!icon && !body && !footer && !icons) continue_panel=false;
    if(!continue_panel) return icon_component;
    if(body && static_cast<game_stl::WString*>(body)->Size) {
        const auto text_width=images?(8-images->Count)*4:32;
        const auto tag=*engine::config::Game_Constants_Field<std::int32_t,0x13b0>();
        Create_Wrapped_Text_YY(self,UI_Control_ZD(0x1e7),body,output,body_color,0,x,tag,1,static_cast<std::uint32_t>(text_width));
    }
    // A bare icon-vector path skips the footer block but still obtains both bounds.
    if(footer) {
        const auto tag=*engine::config::Game_Constants_Field<std::int32_t,0x13b0>();
        const auto footer_x=*engine::config::Game_Constants_Field<std::int32_t,0x13a0>();
        footer_component=Create_Wrapped_Text_YY(self,UI_Control_ZD(0x1e8),footer,output,nullptr,0,footer_x,tag,1,0);
    }
    const float* right=Component_Right_ZD(background);
    const float* left=Component_Left_ZD(background);
    auto next=static_cast<std::int32_t>(*right-*left);
    if(images) {
        for(std::int32_t i=0;i<images->Count;++i) {
            void* component=Create_Panel_Component_YW(self,0x1ea,images->Data[i].c_str(),next,0,small_scale,alternate,1);
            float dimensions[2];
            // signature from call site 1402ebe5f: rcx=component, rdx=&local;
            // RAX points to the returned pair of dimensions.
            using Dimensions=float*(*)(void*,float*);
            const float size=(*static_cast<Dimensions**>(component))[85](component,dimensions)[0];
            const auto half=static_cast<std::int32_t>(size/2.0f);
            next-=half;Set_Pointer_Slot_RX(component,reinterpret_cast<void*>(static_cast<std::intptr_t>(next)),1);next-=half;
        }
    }
    if(footer_component && images) Set_Pointer_Slot_RX(footer_component,reinterpret_cast<void*>(static_cast<std::intptr_t>(next)),1);
    Create_Panel_Component_YW(self,0x1ea,"e_line.tga",center,1,1.0f,alternate,1);
    return icon_component;
}
REIMPL_REPLACE(0x1402eb890,leaf::Populate_Detail_Panel_ZD);
}
#include "game/leaf/leaf_mg/leaf_api_mg.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
namespace {
struct Selection_UI_ZD {
    std::uint8_t Pad[0xf78];void* Selected;void* Hovered;void* Target;
    std::uint8_t PadF90[8];void* Pending;
    std::uint8_t PadFA0[0xa0];RefCountClass* Bases[16];
    std::uint8_t Pad10c0[0x1080];std::uint32_t Selection_Count;
    std::uint8_t Pad2144[0xc];void* Selection;
    std::uint8_t Pad2158[8];void* Alternate_Selection;
    std::uint8_t Pad2168[0x44];std::uint8_t Alternate;
    std::uint8_t Pad21ad[0x13];std::uint32_t State;std::uint32_t Mode;
    std::uint8_t Pad21c8[0x80];RefCountClass* Neutral;
    std::uint8_t Pad2250[0x18];std::uint8_t Neutral_Active;
    std::uint8_t Pad2269[0x877];std::uint32_t Mask;
};
static_assert(offsetof(Selection_UI_ZD, Selected)==0xf78);
static_assert(offsetof(Selection_UI_ZD, Hovered)==0xf80);
static_assert(offsetof(Selection_UI_ZD, Target)==0xf88);
static_assert(offsetof(Selection_UI_ZD, Pending)==0xf98);
static_assert(offsetof(Selection_UI_ZD, Bases)==0x1040);
static_assert(offsetof(Selection_UI_ZD, Selection_Count)==0x2140);
static_assert(offsetof(Selection_UI_ZD, Selection)==0x2150);
static_assert(offsetof(Selection_UI_ZD, Alternate_Selection)==0x2160);
static_assert(offsetof(Selection_UI_ZD, Alternate)==0x21ac);
static_assert(offsetof(Selection_UI_ZD, State)==0x21c0);
static_assert(offsetof(Selection_UI_ZD, Mode)==0x21c4);
static_assert(offsetof(Selection_UI_ZD, Neutral)==0x2248);
static_assert(offsetof(Selection_UI_ZD, Neutral_Active)==0x2268);
static_assert(offsetof(Selection_UI_ZD, Mask)==0x2ae0);
struct Model_Name_ZD {std::uint8_t Pad[0x180];game_stl::String Model;};
static_assert(offsetof(Model_Name_ZD, Model)==0x180);
struct Selection_Control_ZD {
    std::uint8_t Pad[0xac];std::uint32_t Start;std::uint8_t PadB0[4];
    std::uint32_t End;std::uint8_t PadB8[8];std::uint8_t Flags;
};
static_assert(offsetof(Selection_Control_ZD, Start)==0xac);
static_assert(offsetof(Selection_Control_ZD, End)==0xb4);
static_assert(offsetof(Selection_Control_ZD, Flags)==0xc0);
void Assign_Model_ZD(RefCountClass*& destination,RefCountClass* model) {
    if(destination!=model) {if(destination) destination->Release();destination=model;model->AddRef();}
    leaf::Set_Flag_Pair(model,1);
    leaf_f::Set_Flag_Bit7(static_cast<leaf_f::FlagOwner*>(static_cast<void*>(model)),0);
}
void Set_UI_Mode_ZD(void* object,std::size_t slot,std::uint32_t mode) {
    using Set=void(*)(void*,std::uint32_t);(*static_cast<Set**>(object))[slot](object,mode);
}
}
namespace leaf {
void Reset_Selection_Display_ZD(void* self) {
    auto* ui=static_cast<Selection_UI_ZD*>(self);
    ui->Selection=nullptr;
    wchar_t path[128];path[0]=L' ';path[1]=0;
    game_stl::WString text;Empty_Wide_ZD(text);
    Assign_Wide_Text_TC(&text,path,1);Set_Component_Text_And_Tidy_MG(3,&text);
    path[0]=L' ';path[1]=0;Empty_Wide_ZD(text);
    Assign_Wide_Text_TC(&text,path,1);Set_Component_Text_And_Tidy_MG(4,&text);
    void* control=UI_Control_ZD(5);
    if(control) {
        // signature from call site 1403d32e9: rcx=control, edx=0, r8d=0.
        using Set=void(*)(void*,std::uint32_t,std::uint32_t);(*static_cast<Set**>(control))[20](control,0,0);
    }
    ui->Alternate_Selection=nullptr;ui->Selection_Count=0;
    if(ui->Neutral) {
        Remove_Pending_Selection_OZ(self);
        if(ui->Neutral) {ui->Neutral->Release();ui->Neutral=nullptr;}
    }
    auto* model=static_cast<RefCountClass*>(Load_Model_Animations_YP(engine::graphics::model_names::Planet_Selection_Neutral,nullptr));
    if(model) {Assign_Model_ZD(ui->Neutral,model);ui->Neutral_Active=0;}
    Load_Ten_Render_Models_YZ(self,engine::graphics::model_names::Tutorial_Arrow);
    Set_Scene_Model_ZA(self,engine::graphics::model_names::Game_Arrow);
    game_stl::String names[3];
    Copy_String_Construct(&names[0],engine::config::Game_Constants_Field<void,0x12e0>());
    Copy_String_Construct(&names[1],engine::config::Game_Constants_Field<void,0x1320>());
    Copy_String_Construct(&names[2],engine::config::Game_Constants_Field<void,0x1360>());
    char name[64];
    for(std::int32_t i=0;i<16;++i) {
        if(i<15) Format_Narrow_Unbounded_Flagged_IY(name,"%s_Star_Base_%d",names[i/5].c_str(),i%5+1);
        else Format_Narrow_Unbounded_Flagged_IY(name,"Pirate_Asteroid_Base");
        auto*& base=ui->Bases[i];
        if(base) {base->Release();base=nullptr;}
        auto* record=static_cast<Model_Name_ZD*>(Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),name));
        if(record) {
            Format_Narrow_Unbounded_Flagged_IY(reinterpret_cast<char*>(path),"data/art/models/%s",record->Model.c_str());
            model=static_cast<RefCountClass*>(Load_Model_Animations_YP(reinterpret_cast<char*>(path),nullptr));
            if(model) Assign_Model_ZD(base,model);
        }
    }
    ui->Selected=nullptr;
    // signature from call site 1403d3525: rcx=control, edx=0, r8 is vtable scratch.
    Set_UI_Mode_ZD(UI_Control_ZD(0x46-static_cast<std::int32_t>(ui->Alternate!=0)),65,0);
    ui->Hovered=nullptr;ui->Target=nullptr;
    Set_Named_Action_UQ(engine::tutorial::Field<void>(0x0),nullptr,0,nullptr);
    engine::story::Dialog_Records_State().Count=0;
    ui->Pending=nullptr;ui->State=0;
    auto* selection=static_cast<Selection_Control_ZD*>(UI_Control_ZD(0x43));
    if(selection) {selection->Flags&=0xef;selection->End=0;selection->Start=0;}
    Reset_Mode_Button_Color_PG(self);Destroy_UI_Records_VU(self);
    engine::tutorial::Reset_Object_Buffer(engine::tutorial::Field<void>(0x0));
    ui->Mode=0;
    // signature from call sites 1403d35bf..1403d367d: rcx=control, edx=mode;
    // r8 holds each receiver's vtable and is scratch.
    for(std::int32_t id=0x3f;id<=0x42;++id) Set_UI_Mode_ZD(UI_Control_ZD(id),58,1);
    ui->Mask=15;
    // The base command bar only defines b_filters0..3. FoC adds c_filters0..3.
    for(std::int32_t id=0x2c5;id<=0x2c8;++id) {
        if(void* filter=UI_Control_ZD(id)) Set_UI_Mode_ZD(filter,58,3);
    }
    game_stl::Tidy(&names[2]);game_stl::Tidy(&names[1]);game_stl::Tidy(&names[0]);
}
REIMPL_REPLACE(0x1403d3200,leaf::Reset_Selection_Display_ZD);
}
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
namespace {
struct Load_Player_ZD {
    std::uint8_t Pad[0x28];game_stl::WString Name;
    std::uint8_t Pad48[4];std::uint32_t Id;std::int32_t Color;
    std::uint8_t Pad54[0xe];std::uint8_t Active;
};
static_assert(offsetof(Load_Player_ZD, Name)==0x28);
static_assert(offsetof(Load_Player_ZD, Id)==0x4c);
static_assert(offsetof(Load_Player_ZD, Color)==0x50);
static_assert(offsetof(Load_Player_ZD, Active)==0x62);
struct Load_Player_List_ZD {Load_Player_ZD** First;Load_Player_ZD** Last;};
static_assert(offsetof(Load_Player_List_ZD, First)==0);
static_assert(offsetof(Load_Player_List_ZD, Last)==8);
struct Player_Flag_ZD {std::uint8_t Pad[0x3c0];std::uint8_t Clear_Music;};
static_assert(offsetof(Player_Flag_ZD, Clear_Music)==0x3c0);
void Fixed_Load_String_ZD(game_stl::String& text,const char* source,std::size_t length) {
    text.Pointer=static_cast<char*>(game_stl::Game_New(32));text.Size=length;text.Capacity=31;
    std::memcpy(text.Pointer,source,length+1);
}
void Load_Control_Visible_ZD(const char* source,std::uint8_t visible,bool fixed=false) {
    game_stl::String text;
    if(fixed) Fixed_Load_String_ZD(text,source,std::strlen(source));
    else {game_stl::Construct_Empty(&text);leaf::Assign_String_TA(&text,source,std::strlen(source));}
    leaf::Set_Gadget_Visible_NY(engine::ui::Primary_GUI_Field<void,0>(),*engine::ui::Battle_Load_Field<std::int32_t>(engine::ui::Battle_Load().Dialog),reinterpret_cast<const std::string*>(&text),visible);
    game_stl::Tidy(&text);
}
void Load_Control_Progress_ZD(const char* name) {
    game_stl::String text;game_stl::Construct_Empty(&text);
    leaf::Assign_String_TA(&text,name,std::strlen(name));
    engine::ui::Set_Named_Progressbar_Progress(engine::ui::Primary_GUI_Field<void,0>(),*engine::ui::Battle_Load_Field<std::int32_t>(engine::ui::Battle_Load().Dialog),&text,0.0f);
    game_stl::Tidy(&text);
}
void Start_Load_Clock_ZD() {
    *engine::simulation::Synchronizer_Field<std::uint8_t,0x34>()=1;
    using Tick=std::uint32_t(*)();
    const auto elapsed=engine::timing::Clock_Ticks()-engine::timing::Clock_Origin();
    engine::ui::Dialog_Activity().Battle_Load_Started=elapsed;
    *engine::ui::Battle_Load_Field<std::uint32_t>(engine::ui::Battle_Load().Last_Tick)=elapsed;
}
}
namespace leaf {
void Show_Battle_Load_Dialog_ZD() {
    if(engine::ui::Dialog_Activity().Battle_Load==1) return;
    *engine::ui::Battle_Load_Field<std::uint32_t>(engine::ui::Battle_Load().Displayed_Progress)=*engine::ui::Battle_Load_Field<std::uint32_t>(engine::ui::Battle_Load().Progress_Base);
    if(*engine::ui::Battle_Load_Field<std::int32_t>(engine::ui::Battle_Load().Dialog)!=-1) {Start_Load_Clock_ZD();engine::ui::Dialog_Activity().Battle_Load=1;return;}
    reimpl::original<void(*)()>(0x140086370)();reimpl::original<void(*)()>(0x1400d3dc0)();
    const bool skirmish=*engine::ui::Battle_Load_Field<std::uint8_t>(engine::ui::Battle_Load().Has_Map)!=0;
    const bool mission=*engine::ui::Battle_Load_Field<std::uint8_t>(engine::ui::Battle_Load().Script_Override)!=0;
    const bool space=*engine::ui::Battle_Load_Field<std::int32_t>(engine::ui::Battle_Load().Kind)==2;
    const char* dialog=skirmish?"IDD_SKIRMISH_BATTLE_LOAD_DIALOG":(mission?(space?"IDD_SPACE_MISSION_LOAD_DIALOG":"IDD_LAND_MISSION_LOAD_DIALOG"):(space?"IDD_SPACE_BATTLE_LOAD_DIALOG":"IDD_LAND_BATTLE_LOAD_DIALOG"));
    game_stl::String text;
    Fixed_Load_String_ZD(text,dialog,std::strlen(dialog));
    *engine::ui::Battle_Load_Field<std::uint32_t>(engine::ui::Battle_Load().Dialog)=Create_Named_Dialog_UZ(engine::ui::Primary_GUI_Field<void,0>(),&text,reinterpret_cast<void*>(&leaf::Process_Loading_Event_ACT),9,1,1.0f,1);
    game_stl::Tidy(&text);
    Load_Control_Visible_ZD("IDC_DIALOG_CLOSE_BUTTON",0,true);
    if(*engine::ui::Battle_Load_Field<std::uint8_t>(engine::ui::Battle_Load().Has_Map)) {
        Load_Control_Visible_ZD("IDC_CONTROLLING_FACTION_TEXT",0,true);
        Load_Control_Visible_ZD("IDC_CREDIT_PRODUCTION_TEXT",0);
        Load_Control_Visible_ZD("IDC_STATIC_FACTION",0);
        Load_Control_Visible_ZD("IDC_STATIC_CREDIT",0);
    }
    const auto kind=*engine::ui::Battle_Load_Field<std::uint32_t>(engine::ui::Battle_Load().Mode);
    bool multiplayer=((kind-1)&0xfffffffcU)==0 && kind!=3;
    *engine::ui::Battle_Load_Field<Load_Player_List_ZD*>(engine::ui::Battle_Load().Player_List)=(multiplayer ? ::players::Alternate_Field<Load_Player_List_ZD>() : ::players::Primary_Field<Load_Player_List_ZD>());
    *engine::ui::Battle_Load_Field<std::int32_t>(engine::ui::Battle_Load().Player_Count)=0;
    auto* list=*engine::ui::Battle_Load_Field<Load_Player_List_ZD*>(engine::ui::Battle_Load().Player_List);
    if(*engine::ui::Battle_Load_Field<std::uint8_t>(engine::ui::Battle_Load().Has_Map) || multiplayer) {
        const auto count=static_cast<std::int32_t>(list->Last-list->First);
        for(std::int32_t i=0;i<count;++i) {
            auto* player=static_cast<Load_Player_ZD*>(reimpl::original<void*(*)(void*,std::int32_t)>(0x140294be0)(*engine::ui::Battle_Load_Field<void*>(engine::ui::Battle_Load().Player_List),i));
            if(player && player->Active) {
                auto* color=static_cast<float*>(players::Lookup_Color(player->Color));
                float rgba[4];Copy_Float4(rgba,color);
                auto slot=*engine::ui::Battle_Load_Field<std::int32_t>(engine::ui::Battle_Load().Player_Count);
                const char* control=engine::ui::Battle_Load_Player_Controls[slot];
                game_stl::Construct_Empty(&text);Assign_String_TA(&text,control,std::strlen(control));
                void* account=static_cast<void*>(engine::steam::Get_Lobby());
                auto* name=Get_Account_Display_Name_TZ(account,*engine::ui::Battle_Load_Field<std::int32_t>(engine::ui::Battle_Load().Mode),&player->Name);
                Set_Gadget_Text_Color_By_Name_BS(engine::ui::Primary_GUI_Field<void,0>(),*engine::ui::Battle_Load_Field<std::int32_t>(engine::ui::Battle_Load().Dialog),reinterpret_cast<std::string*>(&text),static_cast<std::wstring*>(name),rgba);
                game_stl::Tidy(&text);
                slot=*engine::ui::Battle_Load_Field<std::int32_t>(engine::ui::Battle_Load().Player_Count);
                Load_Control_Progress_ZD(engine::ui::Battle_Load_Progress_Controls[slot]);
                slot=*engine::ui::Battle_Load_Field<std::int32_t>(engine::ui::Battle_Load().Player_Count);
                engine::ui::Battle_Load_Field<std::uint32_t>(engine::ui::Battle_Load().Players)[slot]=player->Id;
                ++*engine::ui::Battle_Load_Field<std::int32_t>(engine::ui::Battle_Load().Player_Count);

                if(*engine::ui::Battle_Load_Field<std::int32_t>(engine::ui::Battle_Load().Player_Count)>9) break;
            }
        }
    }
    for(auto slot=*engine::ui::Battle_Load_Field<std::int32_t>(engine::ui::Battle_Load().Player_Count);slot<9;++slot) {
        auto hide=[&](const char* control) {
            game_stl::Construct_Empty(&text);Assign_String_TA(&text,control,std::strlen(control));
            Set_Gadget_Visible_NY(engine::ui::Primary_GUI_Field<void,0>(),*engine::ui::Battle_Load_Field<std::int32_t>(engine::ui::Battle_Load().Dialog),reinterpret_cast<std::string*>(&text),0);game_stl::Tidy(&text);
        };
        hide(engine::ui::Battle_Load_Player_Controls[slot]);hide(engine::ui::Battle_Load_Progress_Controls[slot]);
        engine::ui::Battle_Load_Field<std::uint32_t>(engine::ui::Battle_Load().Players)[slot]=0xffffffff;
    }
    const bool solo=*engine::ui::Battle_Load_Field<std::int32_t>(engine::ui::Battle_Load().Player_Count)==0;
    Load_Control_Visible_ZD("IDC_PROGRESS_SOLO",static_cast<std::uint8_t>(solo));
    if(solo) Load_Control_Progress_ZD("IDC_PROGRESS_SOLO");
    void* clock=game_stl::Game_New(32);
    if(clock) clock=reimpl::original<void*(*)(void*)>(0x140271330)(clock);
    *engine::ui::Battle_Load_Field<void*>(engine::ui::Battle_Load().Preview)=clock;
    Populate_Tactical_Preview_YV();Start_Load_Clock_ZD();
    void* playback=*audio::Audio_Constants_Field<void*,0xc0>();
    *engine::ui::Battle_Load_Field<void*>(engine::ui::Battle_Load().Notification)=nullptr;
    if(playback) {
        if(engine::graphics::Low_Memory_Mode()==1) Clear_Stream_Entry_List(audio::Music_Field<void,0x0>());
        else {
            if(Current_Pointer(::players::Primary_Field<void>()) && static_cast<Player_Flag_ZD*>(Current_Pointer(::players::Primary_Field<void>()))->Clear_Music==1) Clear_Stream_Entry_List(audio::Music_Field<void,0x0>());
            if(*audio::Music_Field<std::int32_t,0xc>()!=5 && *audio::Music_Field<std::int32_t,0xc>()!=15) Clear_Stream_Entry_List(audio::Music_Field<void,0x0>());
            Queue_Playback_TX(audio::Music_Field<void,0x0>(),playback,15,0,0);
        }
    }
    auto cursor=[](){return static_cast<std::uint8_t*>(engine::input::Get_Cursor_Manager());};
    if(*cursor()) {Select_Cursor_PO(cursor(),0,1);Request_Cursor_Visibility_OS(cursor(),1);}
    *audio::Primary_Sound_Manager_Field<std::uint32_t,0x98>()=0;
    *engine::ui::Battle_Load_Field<std::uint8_t>(engine::ui::Battle_Load().Ready)=0;engine::ui::Dialog_Activity().Battle_Load=1;
}
REIMPL_REPLACE(0x14008cb50,leaf::Show_Battle_Load_Dialog_ZD);
}
