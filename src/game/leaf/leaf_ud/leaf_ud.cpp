#include "game/application/development_session.hpp"
#include <cstdio>
#include "game/ai/perception_scratch.hpp"
#include "game/foundation/last_formation_order.hpp"
#include "game/core/folded_stubs.hpp"
#include "game/leaf/leaf_gc/leaf_api_gc.hpp"
#include "game/leaf/leaf_gb/leaf_api_gb.hpp"
#include "game/ai/selection_cache.hpp"
#include "game/resources/black_market_items.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/ui/vertical_scrollbar.hpp"
#include "game/ui/rc_control_parser.hpp"
#include "game/ui/slider.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/simulation/random_state.hpp"
#include "game/lua/cleanup.hpp"
#include "game/config/production.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/perception_grid.hpp"
#include "game/modes/manager.hpp"
#include "game/console/resources.hpp"
#include "game/io/random_history.hpp"
#include "game/application/startup_settings.hpp"
#include "game/application/build_version.hpp"
#include "game/ui/layout.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/integer_parsing.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/profile/player_profile.hpp"
#include "game/render/dynamic_terrain_track.hpp"
#include "game/render/stream_drawing.hpp"
#include "game/net/primary_network.hpp"
#include "game/net/packet_filter.hpp"
#include "game/net/packet_pool.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_ach/leaf_api_ach.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_ud/leaf_api_ud.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_tq/leaf_api_tq.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_u/leaf_api_u.hpp"
#include "game/leaf/leaf_z/leaf_api_z.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_aq/leaf_api_aq.hpp"
#include "game/statics/msvc_stl.hpp"
#include <windows.h>
#include <intrin.h>
#include <cstddef>
#include <cstring>

namespace {
// Original names unknown. Text writer row storage, from 0x14007eb30.
struct Text_Rows_UD {
    std::uint8_t Unknown00[0x10];
    std::uint8_t New_Row;
    std::uint8_t Unknown11[7];
    game_stl::WString* First;
    game_stl::WString* Last;
};
static_assert(offsetof(Text_Rows_UD,New_Row)==0x10);
static_assert(offsetof(Text_Rows_UD,First)==0x18);
static_assert(offsetof(Text_Rows_UD,Last)==0x20);
struct Modifier_Table_UD { std::uint8_t Tree[0x20]; };
static_assert(sizeof(Modifier_Table_UD)==0x20);
struct Modifier_Set_UD { Modifier_Table_UD Tables[11]; };
static_assert(offsetof(Modifier_Set_UD,Tables)==0);
void Enter_Guard_UD(std::uintptr_t guard,std::uintptr_t destructor) {
    auto** tls=reinterpret_cast<std::uint8_t**>(__readgsqword(0x58));
    auto* epoch=reinterpret_cast<std::int32_t*>(tls[*reimpl::at<std::uint32_t>(0x140b3b9a0)]+0xd4);
    if (*reimpl::at<std::int32_t>(guard)>*epoch) {
        reimpl::call<void>(0x14076a054,reimpl::at<void>(guard));
        if (*reimpl::at<std::int32_t>(guard)==-1) {
            reimpl::call<std::int32_t>(0x140769ee4,reimpl::at<void>(destructor));
            reimpl::call<void>(0x140769ff4,reimpl::at<void>(guard));
        }
    }
}
}
namespace leaf {
// CRT initializers: RIP targets verified against the original string bytes.
void Register_Production_Failed_UD() { Set_Deferred_Callback_UB(4,const_cast<char*>("Production_Failed")); }
REIMPL_REPLACE(0x14001b220,leaf::Register_Production_Failed_UD);
void Register_Reached_System_UD() { Set_Deferred_Callback_UB(13,const_cast<char*>("Reached_System_On_Path")); }
REIMPL_REPLACE(0x14001cc00,leaf::Register_Reached_System_UD);
void Draw_With_Render_State_UD(void* self,std::uint32_t index,std::int32_t pass_r8,std::int32_t pass_r9) {
    Draw_With_Render_State_UA(self,index,pass_r8,pass_r9);
}
REIMPL_REPLACE(0x14013d760,leaf::Draw_With_Render_State_UD);
void Append_Text_Character_UD(void* self,std::int16_t value) {
 engine::console::Append_Character(self,value);
}
REIMPL_REPLACE(0x14007eb30,leaf::Append_Text_Character_UD);
bool Set_Modifier_If_Absent_UD(void* self,std::uint32_t kind,float value,const std::int32_t* index,void* key,const char* name,float duration) {
    if(kind<1 || kind>11)return false;
    auto* table=&static_cast<Modifier_Set_UD*>(self)->Tables[kind-1];
    if(static_cast<std::int32_t>(reimpl::original<std::int64_t(*)(const void*,const std::int32_t*)>(0x140536640)(table,index)))return false;
    std::uint32_t bits;
    std::memcpy(&bits,&value,sizeof bits);
    Set_Keyed_Modifier_UA(table,&bits,index,key,name,duration);
    return true;
}
REIMPL_REPLACE(0x140536a70,leaf::Set_Modifier_If_Absent_UD);
const char* Get_Version_Description_UD() {
    return engine::build::Current().Description();
}
REIMPL_REPLACE(0x14021d920,leaf::Get_Version_Description_UD);
void Log_Random_Result_UD(void* self,std::int32_t low,std::int32_t high,std::uint32_t before,std::uint32_t after,std::int32_t result) {
    Enter_Guard_UD(0x140a7c088,0x1407ecb70);
    Enter_Guard_UD(0x140a7c08c,0x1407ecb00);
    if(self!=engine::simulation::Random_State_Field<void>() || !(*engine::application::Startup_Field<std::uint8_t >(&engine::application::Startup().Sync_Filter)&1))return;
    auto* text=reimpl::at<game_stl::String>(0x140a13e48);
    Format_String_UA(text,"\012\012RandomClass::Get -- low:%d, high:%d, pre_seed:%8.8X, post_seed:%8.8X, result:%d\012",low,high,before,after,result);
    auto* label=reimpl::at<game_stl::String>(0x140a13e68);
    reimpl::original<std::uint64_t(*)(void*)>(0x14023b640)(label);
    const auto count=label->Size;
    const char* source=label->c_str();
    if(count>text->Capacity-text->Size)Grow_String_Append_SW(text,count,0,source,count);
    else {
        char* dest=const_cast<char*>(text->c_str())+text->Size;
        text->Size+=count;
        std::memmove(dest,source,static_cast<std::size_t>(count));
        dest[count]=0;
    }
    Log_To_File_TZ(engine::logging::Random_History_Name(),text->c_str());
}
REIMPL_REPLACE(0x1401ffdf0,leaf::Log_Random_Result_UD);
}

#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_lg/leaf_api_lg.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/statics/singletons.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/collision/collision_common.hpp"
namespace {
#pragma pack(push,1)
// Particle parameter reset layout, established by 0x1401589a0 stores.
struct Particle_Parameters_UD {
    std::uint8_t Unknown00[0x20]; void* Resource;
    game_stl::String Name; float Scale; std::uint8_t Unknown4c[4];
    std::uint64_t Resource_State; std::uint16_t Flags;
    std::uint8_t Unknown5a[2]; float Lifetime; float Rate; std::int32_t Mode;
    float Minimum; float Maximum; float Range; std::uint32_t Range_Extra;
    std::uint8_t Unknown78[4]; float Speed; std::uint32_t Speed_Extra; std::uint32_t Count;
    std::uint8_t Unknown88[0x10]; game_stl::Vector<std::uint8_t> Records;
    game_stl::Vector<std::uint32_t> First_Indices,Second_Indices;
    game_stl::Vector<std::uint8_t> Bytes; std::uint8_t Unknownf8[0x48]; std::uint8_t Enabled;
};
#pragma pack(pop)
static_assert(offsetof(Particle_Parameters_UD,Resource)==0x20);
static_assert(offsetof(Particle_Parameters_UD,Name)==0x28);
static_assert(offsetof(Particle_Parameters_UD,Scale)==0x48);
static_assert(offsetof(Particle_Parameters_UD,Resource_State)==0x50);
static_assert(offsetof(Particle_Parameters_UD,Flags)==0x58);
static_assert(offsetof(Particle_Parameters_UD,Lifetime)==0x5c);
static_assert(offsetof(Particle_Parameters_UD,Rate)==0x60);
static_assert(offsetof(Particle_Parameters_UD,Mode)==0x64);
static_assert(offsetof(Particle_Parameters_UD,Minimum)==0x68);
static_assert(offsetof(Particle_Parameters_UD,Maximum)==0x6c);
static_assert(offsetof(Particle_Parameters_UD,Range)==0x70);
static_assert(offsetof(Particle_Parameters_UD,Range_Extra)==0x74);
static_assert(offsetof(Particle_Parameters_UD,Speed)==0x7c);
static_assert(offsetof(Particle_Parameters_UD,Speed_Extra)==0x80);
static_assert(offsetof(Particle_Parameters_UD,Count)==0x84);
static_assert(offsetof(Particle_Parameters_UD,Records)==0x98);
static_assert(offsetof(Particle_Parameters_UD,First_Indices)==0xb0);
static_assert(offsetof(Particle_Parameters_UD,Second_Indices)==0xc8);
static_assert(offsetof(Particle_Parameters_UD,Bytes)==0xe0);
static_assert(offsetof(Particle_Parameters_UD,Enabled)==0x140);
struct Effect_Controller_UD {
    std::uint8_t Unknown00[0xd8]; void** First; void** Last;
    std::uint8_t Unknowne8[0x1a0]; std::uint8_t Cancelling;
};
static_assert(offsetof(Effect_Controller_UD,First)==0xd8);
static_assert(offsetof(Effect_Controller_UD,Last)==0xe0);
static_assert(offsetof(Effect_Controller_UD,Cancelling)==0x288);
struct Effect_State_UD {
    std::uint8_t Unknown00[0x138]; std::int32_t State,Index,Pending;
    std::uint8_t Unknown144[4]; Effect_Controller_UD* Controller;
};
static_assert(offsetof(Effect_State_UD,State)==0x138);
static_assert(offsetof(Effect_State_UD,Index)==0x13c);
static_assert(offsetof(Effect_State_UD,Pending)==0x140);
static_assert(offsetof(Effect_State_UD,Controller)==0x148);
struct Effect_Source_UD {
    std::uint8_t Unknown00[0x38]; std::uint8_t Signal_Object[0xc8]; Effect_State_UD* Effect;
};
static_assert(offsetof(Effect_Source_UD,Signal_Object)==0x38);
static_assert(offsetof(Effect_Source_UD,Effect)==0x100);
struct Loaded_State_UD {
    std::uint8_t Unknown00[0x30]; std::uint8_t Identity[0x10];
    std::uint32_t Kind; std::uint8_t First_Flag,Second_Flag; std::uint8_t Unknown46[2];
    std::uint64_t Reference; std::uint32_t A,B,C; std::uint8_t Unknown5c[4]; void* Membership;
};
static_assert(offsetof(Loaded_State_UD,Identity)==0x30);
static_assert(offsetof(Loaded_State_UD,Kind)==0x40);
static_assert(offsetof(Loaded_State_UD,First_Flag)==0x44);
static_assert(offsetof(Loaded_State_UD,Second_Flag)==0x45);
static_assert(offsetof(Loaded_State_UD,Reference)==0x48);
static_assert(offsetof(Loaded_State_UD,A)==0x50);
static_assert(offsetof(Loaded_State_UD,B)==0x54);
static_assert(offsetof(Loaded_State_UD,C)==0x58);
static_assert(offsetof(Loaded_State_UD,Membership)==0x60);
struct Faction_Object_UD { std::uint8_t Unknown00[0x58]; std::int32_t Player; };
static_assert(offsetof(Faction_Object_UD,Player)==0x58);
struct Faction_Evaluator_UD { std::uint8_t Unknown00[0x98]; Faction_Object_UD* Object; };
static_assert(offsetof(Faction_Evaluator_UD,Object)==0x98);
struct Player_Faction_UD { std::uint8_t Unknown00[0x68]; void* Faction; };
static_assert(offsetof(Player_Faction_UD,Faction)==0x68);
struct Faction_Entry_UD { std::uint8_t Unknown00[0x50]; void* Faction; };
static_assert(offsetof(Faction_Entry_UD,Faction)==0x50);
}
namespace leaf {
void Reset_Particle_Parameters_UD(void* self) {engine::graphics::Reset_Dynamic_Terrain_Track(*static_cast<engine::graphics::Terrain_Ribbon*>(self));}
REIMPL_REPLACE(0x1401589a0,leaf::Reset_Particle_Parameters_UD);
bool Cancel_Named_Object_Effect_UD(void* self,void* source,void* target) {
    auto* s=static_cast<Effect_Source_UD*>(source);
    if(!s || !s->Effect || !s->Effect->State)return false;
    Remove_Named_Object_Effect(self,source,target,0);
    auto* effect=s->Effect;
    if(effect && effect->Controller) {
        auto* controller=effect->Controller;
        controller->Cancelling=1;
        const auto last=static_cast<std::int32_t>(controller->Last-controller->First)-1;
        if(last>0)leaf::Set_Cable_Particle_Fixed_ACH(controller,last,0);
        leaf::Set_Cable_Particle_Fixed_ACH(controller,0,0);
        reimpl::original<void(*)(void*)>(0x1407b14c0)(controller);
        effect->Controller=nullptr;effect->Index=-1;effect->State=7;effect->Pending=-1;
    }
    // 0x14013b7d0 is the shared return-false stub; the original calls it here.
    (+[](void*, void*, void*) -> bool { return ::folded::Return_False(); })(self,source,target);
    Dispatch_Optional_Signal_UB(statics::Signal_Generator(),s->Signal_Object,0x29,0);
    return true;
}
REIMPL_REPLACE(0x1406f2c20,leaf::Cancel_Named_Object_Effect_UD);
std::uint32_t Load_State_Chunks_UD(void* self,void* context,void* reader) {
    auto* s=static_cast<Loaded_State_UD*>(self);
    auto* input=static_cast<ChunkReaderClass*>(reader);
    std::uint8_t ok=1;
    while(input->Open_Chunk()) {
        const auto chunk=input->Cur_Chunk_Id();
        if(chunk==0)ok &= static_cast<std::uint8_t>(Walk_Chunks_With_Callback_LG_Entry(self,context,reader));
        else if(chunk==1) {
            while(input->Open_Micro_Chunk()) {
                // Switch table at 0x14073ab54 decoded to cases 3 through 10.
                switch(input->Cur_Micro_Chunk_Id()) {
                case 3:input->Read(&s->Kind,4,nullptr);break;
                case 4:input->Read(&s->First_Flag,1,nullptr);break;
                case 5:input->Read(&s->Second_Flag,1,nullptr);break;
                case 6:
                    ok &= static_cast<std::uint8_t>(input->Read(&s->Reference,8,nullptr));
                    if(s->Reference)foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(&s->Reference),s->Reference,0,0);
                    break;
                case 7:input->Read(&s->A,4,nullptr);break;
                case 8:input->Read(&s->B,4,nullptr);break;
                case 9:input->Read(&s->C,4,nullptr);break;
                case 10:{ std::uint64_t saved=0;ok &= static_cast<std::uint8_t>(input->Read(&saved,8,nullptr));foundation::register_saved_identity(saved,self?reinterpret_cast<std::uint64_t>(s->Identity):0);break; }
                default:ok=0;break;
                }
                input->Close_Micro_Chunk();
            }
        } else if(chunk==2)ok &= static_cast<std::uint8_t>(Load_Membership_List_UC(reader,&s->Membership));
        else ok=0;
        input->Close_Chunk();
    }
    return ok;
}
REIMPL_REPLACE(0x14073a9a0,leaf::Load_State_Chunks_UD);
std::uint32_t Evaluate_Enemy_Faction_UD(void* self,void* input,double* output) {
    auto* s=static_cast<Faction_Evaluator_UD*>(self);
    if(!s->Object)return 0;
    game_stl::String name{};game_stl::Construct_Empty(&name);
    const auto evaluate=[&]() -> std::uint32_t {
        if(!Find_Typed_Name_UC(input,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43dec>(),&name))return 0;
        if(Int32_2F4_Of_Sub_B8_Or_Minus1(s->Object)!=6) {*output=0;return 1;}
        void* key=Find_Named_Element_Entry((&engine::factions::Primary()),&name);
        if(!key)return 0;
        auto* player=leaf_c::Find_By_Key68(::players::Primary_Field<leaf_c::KeyedArrayOwner>(),key);
        if(!player)return 0;
        *output=0;
        for(std::int32_t i=0;i<engine::resources::Black_Market_Items().ActiveCount;++i) {
            auto* entry=reinterpret_cast<Faction_Entry_UD*>(engine::resources::Black_Market_Item_At(&engine::resources::Black_Market_Items(),i));
            if(!entry)continue;
            auto* owner=static_cast<Player_Faction_UD*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),s->Object->Player));
            if(entry->Faction==(owner?owner->Faction:nullptr) && !reimpl::original<bool(*)(void*,void*)>(0x140282070)(player,entry)) {*output=1.0;break;}
        }
        return 1;
    };
    const auto result=evaluate();game_stl::Tidy(&name);return result;
}
REIMPL_REPLACE(0x14065c280,leaf::Evaluate_Enemy_Faction_UD);
}

#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
namespace {
#pragma pack(push,1)
struct String_Pair_UD { game_stl::String Key,Value; };
static_assert(sizeof(String_Pair_UD)==0x40);
struct Sync_Record_UD {std::uint32_t Seed,CRC;std::int32_t Player,Required;};
static_assert(sizeof(Sync_Record_UD)==16);
struct Host_Options_UD {
 std::uint8_t Unknown0[0x10];
 game_stl::String Name;
 game_stl::String Password;
 std::uint8_t Unknown50[0x20];
 game_stl::String Map;
 game_stl::String Custom_Map;
 std::int32_t Type;
 std::uint32_t CRC;
 std::int32_t Version;
 std::uint8_t Unknownbc[0x4];
 std::int32_t Maximum;
 std::int32_t Count;
 std::int32_t Save_Slot;
 std::uint8_t Passworded;
};
static_assert(offsetof(Host_Options_UD,Name)==0x10);
static_assert(offsetof(Host_Options_UD,Password)==0x30);
static_assert(offsetof(Host_Options_UD,Map)==0x70);
static_assert(offsetof(Host_Options_UD,Custom_Map)==0x90);
static_assert(offsetof(Host_Options_UD,Type)==0xb0);
static_assert(offsetof(Host_Options_UD,CRC)==0xb4);
static_assert(offsetof(Host_Options_UD,Version)==0xb8);
static_assert(offsetof(Host_Options_UD,Maximum)==0xc0);
static_assert(offsetof(Host_Options_UD,Count)==0xc4);
static_assert(offsetof(Host_Options_UD,Save_Slot)==0xc8);
static_assert(offsetof(Host_Options_UD,Passworded)==0xcc);
struct Player_Options_UD {
 game_stl::WString Name;
 std::uint8_t Unknown20[0x40];
 std::uint32_t Flags;
 std::uint8_t Unknown64[0x4];
 std::uint64_t Steam_ID;
 std::uint8_t Unknown70[0x20];
 std::int32_t Color;
 std::int32_t Faction;
 std::int32_t Team;
 std::int32_t ID;
 std::int32_t Index;
 std::int32_t Players_Index;
 std::uint8_t Unknowna8[0x18];
 std::uint8_t Ready;
 std::uint8_t Unknownc1[0x3];
 std::uint8_t Human;
 std::uint8_t Connected;
 std::uint8_t Unknownc6[0x4e];
 std::int32_t Ping;
 std::int32_t CPU;
 std::int32_t FPS;
 std::uint8_t Unknown120[0x20];
 game_stl::Vector<Sync_Record_UD> Sync;
 std::int32_t AI_Difficulty;
};
static_assert(offsetof(Player_Options_UD,Name)==0x0);
static_assert(offsetof(Player_Options_UD,Flags)==0x60);
static_assert(offsetof(Player_Options_UD,Steam_ID)==0x68);
static_assert(offsetof(Player_Options_UD,Color)==0x90);
static_assert(offsetof(Player_Options_UD,Faction)==0x94);
static_assert(offsetof(Player_Options_UD,Team)==0x98);
static_assert(offsetof(Player_Options_UD,ID)==0x9c);
static_assert(offsetof(Player_Options_UD,Index)==0xa0);
static_assert(offsetof(Player_Options_UD,Players_Index)==0xa4);
static_assert(offsetof(Player_Options_UD,Ready)==0xc0);
static_assert(offsetof(Player_Options_UD,Human)==0xc4);
static_assert(offsetof(Player_Options_UD,Connected)==0xc5);
static_assert(offsetof(Player_Options_UD,Ping)==0x114);
static_assert(offsetof(Player_Options_UD,CPU)==0x118);
static_assert(offsetof(Player_Options_UD,FPS)==0x11c);
static_assert(offsetof(Player_Options_UD,Sync)==0x140);
static_assert(offsetof(Player_Options_UD,AI_Difficulty)==0x158);
#pragma pack(pop)
String_Pair_UD* Append_Pair_UD(game_stl::Vector<String_Pair_UD>* pairs) {
    leaf::Resize_String_Pairs_UA(pairs,pairs->size()+1);return pairs->Last-1;
}
}
namespace leaf {
void Serialize_Host_Options_UD(void*,void* output,void* options) {
 auto* pairs=static_cast<game_stl::Vector<String_Pair_UD>*>(output);auto* s=static_cast<Host_Options_UD*>(options);
 auto string=[&](std::uintptr_t key,std::uint64_t length,game_stl::String* value) {
   auto* pair=Append_Pair_UD(pairs);Assign_String_TA(&pair->Key,reimpl::at<const char>(key),length);
   auto* dest=&(pairs->Last-1)->Value;if(dest!=value)Assign_String_TA(dest,value->c_str(),value->Size);
 };
 string(0x140803cc8,7,&s->Name);string(0x140803cd0,11,&s->Password);string(0x140803ce0,10,&s->Map);string(0x140803cf0,16,&s->Custom_Map);
 auto number=[&](std::uintptr_t key,std::uint64_t length,std::int64_t value) {
   auto* pair=Append_Pair_UD(pairs);Assign_String_TA(&pair->Key,reimpl::at<const char>(key),length);
   Format_String_UA(&(pairs->Last-1)->Value,"%lld",value);
 };
 number(0x140803d08,14,s->Version);number(0x140803d18,11,s->Type);number(0x140803d28,15,s->CRC);
 number(0x140803d38,13,s->Maximum);number(0x140803d48,14,s->Count);number(0x140803d58,15,s->Save_Slot);number(0x140803d68,13,s->Passworded);
}
REIMPL_REPLACE(0x140074d50,leaf::Serialize_Host_Options_UD);
void Serialize_Player_Options_UD(void*,void* output,void* options) {
 auto* pairs=static_cast<game_stl::Vector<String_Pair_UD>*>(output);auto* s=static_cast<Player_Options_UD*>(options);
 if(s->Human)s->Flags|=1;if(s->Ready)s->Flags|=2;if(s->Connected)s->Flags|=4;
 auto* pair=Append_Pair_UD(pairs);Format_String_UA(&pair->Key,"P%d_NAME",s->Index);
 auto* dest=&(pairs->Last-1)->Value;game_stl::String text;
 Construct_Utf8_From_Wide_BV(&text,s->Name.c_str());Move_Assign_String_KX_Entry(dest,&text);game_stl::Tidy(&text);
 auto number=[&](std::uintptr_t key,std::uint64_t value) {
   auto* next=Append_Pair_UD(pairs);Format_String_UA(&next->Key,reimpl::at<const char>(key),s->Index);
   Format_String_UA(&(pairs->Last-1)->Value,"%lld",value);
 };
 number(0x140803e40,s->Steam_ID);number(0x140803e50,static_cast<std::int64_t>(static_cast<std::int32_t>(s->Flags)));
 number(0x140803e60,static_cast<std::int64_t>(s->Color));number(0x140803e70,static_cast<std::int64_t>(s->Team));
 number(0x140803e80,static_cast<std::int64_t>(s->Faction));number(0x140803e8c,static_cast<std::int64_t>(s->ID));
 number(0x140803e98,static_cast<std::int64_t>(s->Players_Index));number(0x140803eb0,static_cast<std::int64_t>(s->AI_Difficulty));
 number(0x140803ec8,static_cast<std::int64_t>(s->Ping));number(0x140803ed8,static_cast<std::int64_t>(s->CPU));number(0x140803ee8,static_cast<std::int64_t>(s->FPS));
 // The inlined resize in the original uses the same string-pair helper and
 // does not read its obsolete third argument (0x140079da0).
 for(std::uint64_t i=0;i<s->Sync.size();++i) {
   auto sync_number=[&](std::uintptr_t key,std::uint64_t value) {
     auto* next=Append_Pair_UD(pairs);Format_String_UA(&next->Key,reimpl::at<const char>(key),s->Index,i);
     Format_String_UA(&(pairs->Last-1)->Value,"%lld",value);
   };
   sync_number(0x140803ef0,s->Sync.First[i].Seed);sync_number(0x140803f00,s->Sync.First[i].CRC);
   sync_number(0x140803f18,static_cast<std::int64_t>(s->Sync.First[i].Player));sync_number(0x140803f30,static_cast<std::int64_t>(s->Sync.First[i].Required));
 }
}
REIMPL_REPLACE(0x140074260,leaf::Serialize_Player_Options_UD);
}

#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ue/leaf_api_ue.hpp"
#include "game/net/bit_stream.hpp"
namespace {
#pragma pack(push,1)
struct Selection_Source_UD {
 std::uint8_t Unknown0[0x28];
 std::uint32_t Key;
};
static_assert(offsetof(Selection_Source_UD,Key)==0x28);
struct Selection_Context_UD {
 std::uint8_t Unknown0[0x48];
 Selection_Source_UD** Source;
 std::uint8_t Unknown50[0x40];
 std::uint8_t* Table;
};
static_assert(offsetof(Selection_Context_UD,Source)==0x48);
static_assert(offsetof(Selection_Context_UD,Table)==0x90);
struct Selection_Cache_UD {
 std::uint8_t Unknown0[0x20];
 Selection_Context_UD* Context;
 void* Owner;
 float First;
 float Second;
 float Saved_First;
 std::uint8_t Unknown3c[0x4];
 std::uint32_t Count;
 std::uint64_t State;
 std::uint8_t Unknown4c[0xc];
 game_stl::Vector<std::uint64_t> Vector_58;
 game_stl::Vector<std::uint64_t> Vector_70;
 game_stl::Vector<std::uint64_t> Vector_88;
 game_stl::Vector<std::uint64_t> Vector_a0;
 game_stl::Vector<std::uint64_t> Vector_b8;
 game_stl::Vector<std::uint64_t> Vector_d0;
 std::uint8_t Unknowne8[0x20];
 game_stl::Vector<std::uint64_t> Vector_108;
 game_stl::Vector<std::uint64_t> Vector_120;
 game_stl::Vector<std::uint64_t> Vector_138;
 game_stl::Vector<std::uint64_t> Vector_150;
 game_stl::Vector<std::uint64_t> Vector_168;
 game_stl::Vector<std::uint64_t> Vector_180;
 std::int32_t Mode;
 std::uint8_t Unknown19c[0x4];
 std::uint16_t Flags;
 std::uint8_t Unknown1a2[0x2];
 std::uint32_t Pending;
 std::uint32_t Position;
};
static_assert(offsetof(Selection_Cache_UD,Context)==0x20);
static_assert(offsetof(Selection_Cache_UD,Owner)==0x28);
static_assert(offsetof(Selection_Cache_UD,First)==0x30);
static_assert(offsetof(Selection_Cache_UD,Second)==0x34);
static_assert(offsetof(Selection_Cache_UD,Saved_First)==0x38);
static_assert(offsetof(Selection_Cache_UD,Count)==0x40);
static_assert(offsetof(Selection_Cache_UD,State)==0x44);
static_assert(offsetof(Selection_Cache_UD,Vector_58)==0x58);
static_assert(offsetof(Selection_Cache_UD,Vector_70)==0x70);
static_assert(offsetof(Selection_Cache_UD,Vector_88)==0x88);
static_assert(offsetof(Selection_Cache_UD,Vector_a0)==0xa0);
static_assert(offsetof(Selection_Cache_UD,Vector_b8)==0xb8);
static_assert(offsetof(Selection_Cache_UD,Vector_d0)==0xd0);
static_assert(offsetof(Selection_Cache_UD,Vector_108)==0x108);
static_assert(offsetof(Selection_Cache_UD,Vector_120)==0x120);
static_assert(offsetof(Selection_Cache_UD,Vector_138)==0x138);
static_assert(offsetof(Selection_Cache_UD,Vector_150)==0x150);
static_assert(offsetof(Selection_Cache_UD,Vector_168)==0x168);
static_assert(offsetof(Selection_Cache_UD,Vector_180)==0x180);
static_assert(offsetof(Selection_Cache_UD,Mode)==0x198);
static_assert(offsetof(Selection_Cache_UD,Flags)==0x1a0);
static_assert(offsetof(Selection_Cache_UD,Pending)==0x1a4);
static_assert(offsetof(Selection_Cache_UD,Position)==0x1a8);
struct Network_Profile_UD {
 std::uint8_t Unknown0[0x20];
 game_stl::WString First;
 game_stl::WString Second;
 std::uint8_t Unknown60[0x38];
 std::uint32_t Ready;
 std::uint8_t Unknown9c[0x4];
 std::uint32_t State;
 std::uint8_t Unknowna4[0x14];
 std::uint32_t Enabled;
 std::uint8_t Unknownbc[0x4c];
 std::uint32_t Option;
 std::uint32_t Setting;
};
static_assert(offsetof(Network_Profile_UD,First)==0x20);
static_assert(offsetof(Network_Profile_UD,Second)==0x40);
static_assert(offsetof(Network_Profile_UD,Ready)==0x98);
static_assert(offsetof(Network_Profile_UD,State)==0xa0);
static_assert(offsetof(Network_Profile_UD,Enabled)==0xb8);
static_assert(offsetof(Network_Profile_UD,Option)==0x108);
static_assert(offsetof(Network_Profile_UD,Setting)==0x10c);
struct Profile_Sender_UD {
 std::uint8_t Unknown0[0x28];
 std::uint32_t State;
 std::uint8_t Unknown2c[0x94];
 std::uint32_t Type;
 std::uint8_t Flag;
 std::uint8_t Unknownc5[0x1b];
 statics::VectorClassLayout Entries;
 std::uint8_t Unknownf8[0x120];
 std::uint32_t Sequence;
 std::uint32_t ID;
};
static_assert(offsetof(Profile_Sender_UD,State)==0x28);
static_assert(offsetof(Profile_Sender_UD,Type)==0xc0);
static_assert(offsetof(Profile_Sender_UD,Flag)==0xc4);
static_assert(offsetof(Profile_Sender_UD,Entries)==0xe0);
static_assert(offsetof(Profile_Sender_UD,Sequence)==0x218);
static_assert(offsetof(Profile_Sender_UD,ID)==0x21c);
struct Profile_Packet_UD {
 void** Vtable;
 std::uint8_t Unknown8[0x70];
 std::uint32_t Type;
 std::uint8_t Unknown7c[0x4];
 std::uint32_t Sequence;
};
static_assert(offsetof(Profile_Packet_UD,Vtable)==0x0);
static_assert(offsetof(Profile_Packet_UD,Type)==0x78);
static_assert(offsetof(Profile_Packet_UD,Sequence)==0x80);
struct Income_Faction_UD {
 std::uint8_t Unknown0[0x108];
 std::uint8_t Disabled;
 std::uint8_t Enabled;
 std::uint8_t Unknown10a[0x1];
 std::uint8_t Tax_Enabled;
 std::uint8_t Unknown10c[0x1f9c];
 std::uint8_t Production_Enabled;
};
static_assert(offsetof(Income_Faction_UD,Disabled)==0x108);
static_assert(offsetof(Income_Faction_UD,Enabled)==0x109);
static_assert(offsetof(Income_Faction_UD,Tax_Enabled)==0x10b);
static_assert(offsetof(Income_Faction_UD,Production_Enabled)==0x20a8);
struct Income_Player_UD {
 std::uint8_t Unknown0[0x4c];
 std::int32_t ID;
 std::uint8_t Unknown50[0x18];
 Income_Faction_UD* Faction;
};
static_assert(offsetof(Income_Player_UD,ID)==0x4c);
static_assert(offsetof(Income_Player_UD,Faction)==0x68);
struct Income_Data_UD {
 std::uint8_t Unknown0[0x200];
 std::int32_t Owner;
 std::uint8_t Unknown204[0x8];
 float Bonus;
 std::uint8_t Unknown210[0x94];
 float Pending;
 std::uint8_t Unknown2a8[0x4c];
 std::int32_t Alternate;
};
static_assert(offsetof(Income_Data_UD,Owner)==0x200);
static_assert(offsetof(Income_Data_UD,Bonus)==0x20c);
static_assert(offsetof(Income_Data_UD,Pending)==0x2a4);
static_assert(offsetof(Income_Data_UD,Alternate)==0x2f4);
struct Income_Object_UD {
 void** Vtable;
 std::uint8_t Unknown8[0x48];
 std::uint32_t Id;
 std::uint8_t Unknown54[4];
 std::int32_t Owner;
 std::uint8_t Unknown5c[0x5c];
 Income_Data_UD* Data;
};
static_assert(offsetof(Income_Object_UD,Vtable)==0x0);
static_assert(offsetof(Income_Object_UD,Id)==0x50);
static_assert(offsetof(Income_Object_UD,Owner)==0x58);
static_assert(offsetof(Income_Object_UD,Data)==0xb8);
struct Income_Manager_UD {
 std::uint8_t Unknown0[0x10];
 std::uint32_t Frame;
 std::uint8_t Unknown14[4];
 void* Objects;
};
static_assert(offsetof(Income_Manager_UD,Objects)==0x18);
struct Income_List_UD {
 std::uint8_t Unknown0[0x8];
 Income_Object_UD** Objects;
 std::int32_t Count;
};
static_assert(offsetof(Income_List_UD,Objects)==0x8);
static_assert(offsetof(Income_List_UD,Count)==0x10);
#pragma pack(pop)
struct Cache_Record_UD { std::uint8_t Unknown[0xb8]; };
static_assert(sizeof(Cache_Record_UD)==0xb8);
struct Cache_Triple_UD {std::uint64_t A,B,C;};
static_assert(sizeof(Cache_Triple_UD)==0x18);
}
namespace leaf {
void Reset_Selection_Cache_UD(void* self) {
 auto* s=static_cast<Selection_Cache_UD*>(self);
 *engine::ai::Selection_Cache_Value<std::uint64_t>(engine::ai::Selection_Value::CategoryMask)=0;s->Flags=0;*engine::ai::Selection_Cache_Value<float>(engine::ai::Selection_Value::Tolerance)=0;
 *engine::ai::Selection_Cache_Value<std::uint8_t>(engine::ai::Selection_Value::PrimaryReady)=0;*engine::ai::Selection_Cache_Value<std::uint8_t>(engine::ai::Selection_Value::SecondaryReady)=0;
 if(s->Mode==0) {
   // Table's member at +0x190 is passed to both keyed float getters.
   auto* table=s->Context->Table;
   s->First=Get_Float_44_By_Key(table+0x190,(*s->Context->Source)->Key);
   s->Second=Get_Float_48_By_Key(table+0x190,(*s->Context->Source)->Key);
   s->Saved_First=s->First;s->Position=0;
   if(!engine::config::Current_Production_Configuration().AI_Uses_Pop_Cap)*engine::ai::Selection_Cache_Value<std::uint32_t>(engine::ai::Selection_Value::PopulationCapacity)=0;
   else if(void* child=Find_Current_Global_Child_ST(s->Owner,s->Mode))
     *engine::ai::Selection_Cache_Value<std::uint32_t>(engine::ai::Selection_Value::PopulationCapacity)=static_cast<std::uint32_t>(Value_Minus_Child_Totals_GB(child));
 }
 Resize_Qwords_Zero_TY(&s->Vector_58,0);Resize_Zero_Dwords_UA(engine::ai::Selection_Cache_Buffer<void>(engine::ai::Selection_Buffer::SelectedIndices),0);Resize_Zero_Dwords_UA(&s->Vector_120,0);
 auto* records=engine::ai::Selection_Cache_Buffer<game_stl::Vector<Cache_Record_UD>>(engine::ai::Selection_Buffer::GoalRecords);
 auto* first=records->First;auto* end=records->Last;
 if(end-first) {for(auto* r=first;r!=end;++r)Destroy_Four_Vectors_KT(r);records->Last=first;}
 Resize_Qwords_Zero_TY(&s->Vector_d0,0);Resize_Qwords_Zero_TY(&s->Vector_180,0);
 auto* triples=engine::ai::Selection_Cache_Buffer<game_stl::Vector<Cache_Triple_UD>>(engine::ai::Selection_Buffer::ProductionRecords);
 if(triples->Last-triples->First)triples->Last=triples->First;
 Resize_Qwords_Zero_TY(&s->Vector_88,0);Resize_Zero_Dwords_UA(&s->Vector_a0,0);Resize_Zero_Dwords_UA(&s->Vector_70,0);Resize_Zero_Dwords_UA(&s->Vector_168,0);
 Resize_Qwords_Zero_TY(&s->Vector_108,0);Resize_Zero_Dwords_UA(&s->Vector_b8,0);Resize_Qwords_Zero_TY(&s->Vector_138,0);
 Resize_Qwords_Zero_TY(engine::ai::Selection_Cache_Buffer<void>(engine::ai::Selection_Buffer::BuildObjects),0);Resize_Qwords_Zero_TY(&s->Vector_150,0);
 foundation::clear_identity_map(reinterpret_cast<foundation::IdentityMap*>(&engine::ai::Selection_Cache_Identity_Map()));
 s->State=0;s->Count=0;s->Pending=0;*engine::ai::Selection_Cache_Value<std::uint32_t>(engine::ai::Selection_Value::ProductionCount)=0;*engine::ai::Selection_Cache_Value<std::uint32_t>(engine::ai::Selection_Value::Kind0Count)=0;*engine::ai::Selection_Cache_Value<std::uint32_t>(engine::ai::Selection_Value::Kind1Count)=0;
}
REIMPL_REPLACE(0x1406c3080,leaf::Reset_Selection_Cache_UD);
void Send_Local_Profile_UD(void* self,void* first,void* second,std::uint32_t option,std::uint32_t setting) {
 void* sender=net::Primary_Handler_As<void>();if(!sender)return;
 auto* s=static_cast<Profile_Sender_UD*>(self);s->State=0;s->Type=9;s->Flag=0;
 if(auto* profile=static_cast<Network_Profile_UD*>(Get_Local_Player_Locked_BQ(self))) {profile->Ready=0;*player_profile::Field<std::uint32_t>(&PlayerProfileClass::Team)=0;}
 auto* packet=static_cast<Profile_Packet_UD*>(Acquire_Packet_PO(net::Primary_Packet_Pool(),0));if(!packet)return;
 // signature from call site 0x140333fb7: RCX packet only, RDX is vtable scratch.
 reinterpret_cast<void(*)(void*)>(packet->Vtable[0])(packet);
 packet->Type=1;packet->Sequence=s->Sequence++;
 net::Write_Packet_Filter(net::Packet_Filter(net::PacketFilterId::Kind4),packet);
 auto* stream=reinterpret_cast<BitStreamClass*>(packet);
 stream->Write_Bits(s->ID,32);stream->Write_Bits(7,8);stream->Write_Bits(option,32);
 stream->Write_Wide_String(*static_cast<const std::wstring*>(first));stream->Write_Wide_String(*static_cast<const std::wstring*>(second));
 stream->Write_Bits(setting,32);stream->Write_Bits(s->Type,32);
 Broadcast_And_Remove_Packet_TC(self,packet,sender);
 statics::Clear_Vector_Class<0x14001f270>(&s->Entries);
 auto* profile=static_cast<Network_Profile_UD*>(Get_Local_Player_Locked_BQ(self));if(!profile)return;
 auto* a=static_cast<game_stl::WString*>(first);auto* b=static_cast<game_stl::WString*>(second);
 if(&profile->First!=a)Assign_Wide_Text_TC(&profile->First,a->c_str(),a->Size);
 if(&profile->Second!=b)Assign_Wide_Text_TC(&profile->Second,b->c_str(),b->Size);
 profile->Enabled=1;profile->State=0;profile->Option=option;profile->Setting=setting;Copy_Local_Profile_UB(self);
}
REIMPL_REPLACE(0x140333f30,leaf::Send_Local_Profile_UD);
float Sum_Production_Income_UD(void* self,void* player,std::uint8_t consume) {
 auto* p=static_cast<Income_Player_UD*>(player);if(!p)return 0;
 auto* faction=p->Faction;if(!faction || faction->Disabled || !faction->Enabled || !faction->Production_Enabled)return 0;
 float point[3]={0,0,0};
 auto* list=static_cast<Income_List_UD*>(Filter_Objects_KX(static_cast<Income_Manager_UD*>(self)->Objects,3,-1,-1,point,0.0f,0x7fffffff,-1));
 if(!list || list->Count<=0)return 0;float total=0;
 // Observe the actual payment pass. Evaluating a second time could refresh
 // modifiers or consume pending income before the player receives it.
 static const bool ledger=engine::development::Background()&&
     (engine::development::Environment("EAW_FORK_HOTH_MINE")=="1"||
      (engine::development::Environment("EAW_FORK_DEFEND_YARD")=="1"&&
       engine::development::Environment("EAW_FORK_DEFEND_TACTICAL")=="1"));
 const bool trace=ledger&&consume==1&&p->ID==0;
 for(std::int32_t i=0;i<list->Count;++i) {
   auto* obj=list->Objects[i];if(!obj)continue;
   // signature from call site 0x1404b180c: RCX object, EDX 3; full RAX used.
   void* behavior=reinterpret_cast<void*(*)(void*,std::uint32_t)>(obj->Vtable[2])(obj,3);
   if(!behavior || !obj->Data)continue;auto* data=obj->Data;
   const float before=total;
   if(obj->Owner==p->ID)total+=Forward_Production_Income_UE(behavior,obj,0);
   else if(data->Alternate!=-1 && faction->Tax_Enabled==1) {
     float rate=reimpl::original<float(*)(void*,std::int32_t)>(0x1402c8140)(engine::config::Game_Constants_Field<void,0x0>(),data->Alternate);  // edx = index (0x1404b1845)
     if(rate>0) {float value=Forward_Production_Income_UE(behavior,obj,1)*rate;if(value>0)total+=value;}
   }
   if(data->Owner==p->ID) {Forward_Production_Income_UE(behavior,obj,0);total+=data->Bonus;}
   if(faction->Tax_Enabled==1 && data->Pending>0) {total+=data->Pending;if(consume==1)data->Pending=0;}
   if(trace&&(obj->Owner==p->ID||total!=before))
    std::fprintf(stderr,"Fork income source: frame=%u planet=%u owner=%d credits=%.4f\n",
                 static_cast<Income_Manager_UD*>(self)->Frame,obj->Id,obj->Owner,total-before);
 }
 if(trace)std::fprintf(stderr,"Fork income sum: frame=%u credits=%.4f\n",static_cast<Income_Manager_UD*>(self)->Frame,total);
 return total;
}
REIMPL_REPLACE(0x1404b16f0,leaf::Sum_Production_Income_UD);
}

#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include <algorithm>
namespace {
// TextureRectClass (RTTI at 0x14084ec88); 0x90-byte records, position
// fields from the constructor and the horizontal scrollbar's stack reads.
struct Texture_Rect_UD {void** Vtable;std::uint8_t Unknown08[0x14];float X,Y,Width,Height;std::uint8_t Unknown2c[0x64];};
static_assert(sizeof(Texture_Rect_UD)==0x90);
static_assert(offsetof(Texture_Rect_UD,Vtable)==0);
static_assert(offsetof(Texture_Rect_UD,X)==0x1c);
static_assert(offsetof(Texture_Rect_UD,Y)==0x20);
static_assert(offsetof(Texture_Rect_UD,Width)==0x24);
static_assert(offsetof(Texture_Rect_UD,Height)==0x28);
struct Pixel_Rect_UD {std::uint32_t X,Y,Width,Height;};
static_assert(sizeof(Pixel_Rect_UD)==0x10);
struct Float_Rect_UD {float X,Y,Width,Height;};
static_assert(sizeof(Float_Rect_UD)==0x10);
struct Scroll_Parent_UD {std::uint8_t Unknown00[0xb8];float X,Y;};
static_assert(offsetof(Scroll_Parent_UD,X)==0xb8);
static_assert(offsetof(Scroll_Parent_UD,Y)==0xbc);
#pragma pack(push,1)
struct Scrollbar_UD {
 std::uint8_t Unknown0[0x10];
 game_stl::String Name;
 std::int32_t Kind;
 std::uint8_t Unknown34[0x10];
 float X;
 float Y;
 float Width;
 float Height;
 std::uint8_t Unknown54[0x2c];
 Scroll_Parent_UD* Parent;
 std::uint8_t Unknown88[0x28];
 Float_Rect_UD Track;
 Float_Rect_UD Left_Hit;
 Float_Rect_UD Right_Hit;
 game_stl::Vector<Texture_Rect_UD> Tiles;
 Texture_Rect_UD Thumb;
 Texture_Rect_UD Right;
 Texture_Rect_UD Left;
 Texture_Rect_UD Top;
 Texture_Rect_UD Bottom;
 Pixel_Rect_UD Pixels_3c8;
 Pixel_Rect_UD Pixels_3d8;
 Pixel_Rect_UD Pixels_3e8;
 Pixel_Rect_UD Pixels_3f8;
 Pixel_Rect_UD Pixels_408;
 Pixel_Rect_UD Pixels_418;
 Pixel_Rect_UD Pixels_428;
 Pixel_Rect_UD Pixels_438;
 Pixel_Rect_UD Pixels_448;
 Pixel_Rect_UD Pixels_458;
 Pixel_Rect_UD Pixels_468;
 Pixel_Rect_UD Pixels_478;
 Pixel_Rect_UD Pixels_488;
 Pixel_Rect_UD Pixels_498;
 Pixel_Rect_UD Pixels_4a8;
 Pixel_Rect_UD Pixels_4b8;
 Pixel_Rect_UD Pixels_4c8;
 Pixel_Rect_UD Pixels_4d8;
 Float_Rect_UD Top_Hit;
 Float_Rect_UD Bottom_Hit;
};
static_assert(offsetof(Scrollbar_UD,Name)==0x10);
static_assert(offsetof(Scrollbar_UD,Kind)==0x30);
static_assert(offsetof(Scrollbar_UD,X)==0x44);
static_assert(offsetof(Scrollbar_UD,Y)==0x48);
static_assert(offsetof(Scrollbar_UD,Width)==0x4c);
static_assert(offsetof(Scrollbar_UD,Height)==0x50);
static_assert(offsetof(Scrollbar_UD,Parent)==0x80);
static_assert(offsetof(Scrollbar_UD,Track)==0xb0);
static_assert(offsetof(Scrollbar_UD,Left_Hit)==0xc0);
static_assert(offsetof(Scrollbar_UD,Right_Hit)==0xd0);
static_assert(offsetof(Scrollbar_UD,Tiles)==0xe0);
static_assert(offsetof(Scrollbar_UD,Thumb)==0xf8);
static_assert(offsetof(Scrollbar_UD,Right)==0x188);
static_assert(offsetof(Scrollbar_UD,Left)==0x218);
static_assert(offsetof(Scrollbar_UD,Top)==0x2a8);
static_assert(offsetof(Scrollbar_UD,Bottom)==0x338);
static_assert(offsetof(Scrollbar_UD,Pixels_3c8)==0x3c8);
static_assert(offsetof(Scrollbar_UD,Pixels_3d8)==0x3d8);
static_assert(offsetof(Scrollbar_UD,Pixels_3e8)==0x3e8);
static_assert(offsetof(Scrollbar_UD,Pixels_3f8)==0x3f8);
static_assert(offsetof(Scrollbar_UD,Pixels_408)==0x408);
static_assert(offsetof(Scrollbar_UD,Pixels_418)==0x418);
static_assert(offsetof(Scrollbar_UD,Pixels_428)==0x428);
static_assert(offsetof(Scrollbar_UD,Pixels_438)==0x438);
static_assert(offsetof(Scrollbar_UD,Pixels_448)==0x448);
static_assert(offsetof(Scrollbar_UD,Pixels_458)==0x458);
static_assert(offsetof(Scrollbar_UD,Pixels_468)==0x468);
static_assert(offsetof(Scrollbar_UD,Pixels_478)==0x478);
static_assert(offsetof(Scrollbar_UD,Pixels_488)==0x488);
static_assert(offsetof(Scrollbar_UD,Pixels_498)==0x498);
static_assert(offsetof(Scrollbar_UD,Pixels_4a8)==0x4a8);
static_assert(offsetof(Scrollbar_UD,Pixels_4b8)==0x4b8);
static_assert(offsetof(Scrollbar_UD,Pixels_4c8)==0x4c8);
static_assert(offsetof(Scrollbar_UD,Pixels_4d8)==0x4d8);
static_assert(offsetof(Scrollbar_UD,Top_Hit)==0x4e8);
static_assert(offsetof(Scrollbar_UD,Bottom_Hit)==0x4f8);
struct Vertical_Scrollbar_UD {
 std::uint8_t Unknown0[0x10];
 game_stl::String Name;
 std::int32_t Kind;
 std::uint8_t Unknown34[0x10];
 float X;
 float Y;
 float Width;
 float Height;
 std::uint8_t Unknown54[0x2c];
 Scroll_Parent_UD* Parent;
 std::uint8_t Unknown88[0x28];
 game_stl::Vector<Texture_Rect_UD> Tiles;
 Texture_Rect_UD Thumb;
 Texture_Rect_UD Top;
 Texture_Rect_UD Bottom;
 Pixel_Rect_UD Pixels_278;
 Pixel_Rect_UD Pixels_288;
 Pixel_Rect_UD Pixels_298;
 Pixel_Rect_UD Pixels_2a8;
 Pixel_Rect_UD Pixels_2b8;
 Pixel_Rect_UD Pixels_2c8;
 Pixel_Rect_UD Pixels_2d8;
 Pixel_Rect_UD Pixels_2e8;
 Pixel_Rect_UD Pixels_2f8;
 Pixel_Rect_UD Pixels_308;
 Pixel_Rect_UD Pixels_318;
 Pixel_Rect_UD Pixels_328;
 Float_Rect_UD Track;
 Float_Rect_UD Top_Hit;
 Float_Rect_UD Bottom_Hit;
};
static_assert(offsetof(Vertical_Scrollbar_UD,Name)==0x10);
static_assert(offsetof(Vertical_Scrollbar_UD,Kind)==0x30);
static_assert(offsetof(Vertical_Scrollbar_UD,X)==0x44);
static_assert(offsetof(Vertical_Scrollbar_UD,Y)==0x48);
static_assert(offsetof(Vertical_Scrollbar_UD,Width)==0x4c);
static_assert(offsetof(Vertical_Scrollbar_UD,Height)==0x50);
static_assert(offsetof(Vertical_Scrollbar_UD,Parent)==0x80);
static_assert(offsetof(Vertical_Scrollbar_UD,Tiles)==0xb0);
static_assert(offsetof(Vertical_Scrollbar_UD,Thumb)==0xc8);
static_assert(offsetof(Vertical_Scrollbar_UD,Top)==0x158);
static_assert(offsetof(Vertical_Scrollbar_UD,Bottom)==0x1e8);
static_assert(offsetof(Vertical_Scrollbar_UD,Pixels_278)==0x278);
static_assert(offsetof(Vertical_Scrollbar_UD,Pixels_288)==0x288);
static_assert(offsetof(Vertical_Scrollbar_UD,Pixels_298)==0x298);
static_assert(offsetof(Vertical_Scrollbar_UD,Pixels_2a8)==0x2a8);
static_assert(offsetof(Vertical_Scrollbar_UD,Pixels_2b8)==0x2b8);
static_assert(offsetof(Vertical_Scrollbar_UD,Pixels_2c8)==0x2c8);
static_assert(offsetof(Vertical_Scrollbar_UD,Pixels_2d8)==0x2d8);
static_assert(offsetof(Vertical_Scrollbar_UD,Pixels_2e8)==0x2e8);
static_assert(offsetof(Vertical_Scrollbar_UD,Pixels_2f8)==0x2f8);
static_assert(offsetof(Vertical_Scrollbar_UD,Pixels_308)==0x308);
static_assert(offsetof(Vertical_Scrollbar_UD,Pixels_318)==0x318);
static_assert(offsetof(Vertical_Scrollbar_UD,Pixels_328)==0x328);
static_assert(offsetof(Vertical_Scrollbar_UD,Track)==0x338);
static_assert(offsetof(Vertical_Scrollbar_UD,Top_Hit)==0x348);
static_assert(offsetof(Vertical_Scrollbar_UD,Bottom_Hit)==0x358);
#pragma pack(pop)
// signature from each scrollbar call site: only RCX is defined at these
// virtual getters; xmm0 is consumed as float (slots 14..17).
float Rect_Get_UD(Texture_Rect_UD* r,std::size_t slot) {return reinterpret_cast<float(*)(void*)>(r->Vtable[slot])(r);}
void Add_Rect_UD(Texture_Rect_UD* r) {statics::Add_Child_To_Vector<0x70>(engine::ui::Primary_UI_Scene<std::uint8_t*>(),reinterpret_cast<std::uint8_t*>(r));}
void Remove_Rect_UD(Texture_Rect_UD* r) {leaf::Remove_From_Six_Render_Lists_CE(engine::ui::Primary_UI_Scene<void*>(),r);}
void Read_Pixels_UD(game_stl::String* name,std::int32_t id,Pixel_Rect_UD* rect) {
 leaf::Read_Override_Values_KW(engine::ui::Primary_GUI_Field<void,0>(),name,id,&rect->X);
}
void Set_Pixels_UD(Texture_Rect_UD* r,const Pixel_Rect_UD& p) {leaf::Set_Texture_Pixel_Rect_BQ(r,p.X,p.Y,p.Width,p.Height);}
void Make_Rect_UD(Texture_Rect_UD* dest,float x,float y,float width,float height,void* texture,const Pixel_Rect_UD& p) {
 Texture_Rect_UD local;
 leaf::Construct_Texture_Rect_OW(&local,x,y,width,height,texture);leaf::Assign_Gadget_State_UA(dest,&local);leaf::Destroy_Texture_Rectangle_OD(&local);
 Set_Pixels_UD(dest,p);Add_Rect_UD(dest);
}
void Append_Rect_UD(game_stl::Vector<Texture_Rect_UD>* vector,Texture_Rect_UD* r) {
 if(vector->Last==vector->End)leaf::Insert_TextureRect_SU(vector,vector->Last,r);
 else {leaf::TextureRectClass_Copy_NT(vector->Last,r);++vector->Last;}
}
void Screen_Size_UD(float& width,float& height) {
 width=1024.0f;height=768.0f;
 if(engine::ui::Layout_Mode()) {
  width=static_cast<float>(leaf::Read_First_Of_Zeroed_Pair());
  if(engine::ui::Layout_Mode())height=static_cast<float>(leaf::Read_Second_Of_Zeroed_Pair());
 }
}
void Vertical_Rectangles_UD(game_stl::String* name,game_stl::Vector<Texture_Rect_UD>* tiles,Texture_Rect_UD* top,Texture_Rect_UD* bottom,Texture_Rect_UD* thumb,float x,float& y,float& width,float height,float sw,float sh,void* texture,Pixel_Rect_UD* top_pixels,Pixel_Rect_UD* bottom_pixels,Pixel_Rect_UD* tile_pixels,Pixel_Rect_UD* thumb_pixels,std::int32_t first_id,void* self,float(*thumb_y)(void*),bool measured_second=false) {
 const float iw=1.0f/sw,ih=1.0f/sh;
 Read_Pixels_UD(name,first_id,top_pixels);
 Make_Rect_UD(top,x,y,static_cast<float>(top_pixels->Width)*iw,static_cast<float>(top_pixels->Height)*ih,texture,*top_pixels);
 float start=static_cast<float>(top_pixels->Height)*ih+y;
 Read_Pixels_UD(name,first_id-5,bottom_pixels);
 const float bh=static_cast<float>(bottom_pixels->Height)*ih;
 y=y+(height-bh);
 Make_Rect_UD(bottom,x,y,static_cast<float>(bottom_pixels->Width)*iw,bh,texture,*bottom_pixels);
 Read_Pixels_UD(name,first_id-2,tile_pixels);
 const auto raw=static_cast<std::int32_t>(((y-start)*sh)/static_cast<float>(tile_pixels->Height));
 const auto count=raw>1?raw:1;const float step=(y-start)/static_cast<float>(count);
 for(std::int32_t i=0;i<count;++i) {
  Texture_Rect_UD local;leaf::Construct_Texture_Rect_OW(&local,x,start,static_cast<float>(tile_pixels->Width)*iw,step,texture);
  Set_Pixels_UD(&local,*tile_pixels);Append_Rect_UD(tiles,&local);start+=step;leaf::Destroy_Texture_Rectangle_OD(&local);
 }
 leaf::TextureRect_Align_Bottom_NY(tiles->Last-1,y);
 for(std::uint32_t i=0;i<tiles->size();++i)Add_Rect_UD(tiles->First+i);
 Read_Pixels_UD(name,first_id-1,thumb_pixels);
 const float ty=thumb_y(self);
 Make_Rect_UD(thumb,x,ty,static_cast<float>(thumb_pixels->Width)*iw,static_cast<float>(thumb_pixels->Height)*ih,texture,*thumb_pixels);
 const float measured=Rect_Get_UD(thumb,16);
 // MAXSS xmm0,width: an unordered or equal comparison selects width.
 width=measured_second?(width>measured?width:measured):(measured>width?measured:width);
}
void Set_Vertical_Hits_UD(Float_Rect_UD& track,Float_Rect_UD& top_hit,Float_Rect_UD& bottom_hit,Texture_Rect_UD* top,Texture_Rect_UD* bottom,float width,float height) {
 track.X=0;track.Y=Rect_Get_UD(top,17);track.Width=width;
 const float th=Rect_Get_UD(top,17);const float bh=Rect_Get_UD(bottom,17);
 track.Height=(height-th)-bh;
 top_hit.X=0;top_hit.Y=0;top_hit.Width=Rect_Get_UD(top,16);top_hit.Height=Rect_Get_UD(top,17);
 bottom_hit.X=0;const float by=Rect_Get_UD(bottom,15);const float ty=Rect_Get_UD(top,15);bottom_hit.Y=by-ty;
 bottom_hit.Width=Rect_Get_UD(bottom,16);bottom_hit.Height=Rect_Get_UD(bottom,17);
}
}
namespace leaf {
void Rebuild_Vertical_Scrollbar_UD(void* self) {engine::ui::Rebuild_Vertical_Scrollbar(self);}
REIMPL_REPLACE(0x1401ebf30,leaf::Rebuild_Vertical_Scrollbar_UD);
void Rebuild_Scrollbar_UD(void* self){engine::ui::Rebuild_Slider(self);}
REIMPL_REPLACE(0x1401d4c80,leaf::Rebuild_Scrollbar_UD);
}

#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
namespace {
struct Line_Mode_UD {void** Vtable;std::uint8_t Unknown08[0x330];void* Terrain;};
static_assert(offsetof(Line_Mode_UD,Vtable)==0);
static_assert(offsetof(Line_Mode_UD,Terrain)==0x338);
struct Line_Owner_UD {std::uint8_t Unknown00[0x148];game_stl::Vector<std::uint64_t> Lines;};
static_assert(offsetof(Line_Owner_UD,Lines)==0x148);
struct Quad_Effect_UD {std::uint8_t Unknown00[0x20];float X,Y,Total,Current;void* Texture;std::uint8_t Unknown38[8];void* Effect;std::uint32_t Texture_Index,Ratio_Index,First_Index,Second_Index;};
static_assert(offsetof(Quad_Effect_UD,X)==0x20);
static_assert(offsetof(Quad_Effect_UD,Y)==0x24);
static_assert(offsetof(Quad_Effect_UD,Total)==0x28);
static_assert(offsetof(Quad_Effect_UD,Current)==0x2c);
static_assert(offsetof(Quad_Effect_UD,Texture)==0x30);
static_assert(offsetof(Quad_Effect_UD,Effect)==0x40);
static_assert(offsetof(Quad_Effect_UD,Texture_Index)==0x48);
static_assert(offsetof(Quad_Effect_UD,Ratio_Index)==0x4c);
static_assert(offsetof(Quad_Effect_UD,First_Index)==0x50);
static_assert(offsetof(Quad_Effect_UD,Second_Index)==0x54);
struct Quad_Vertex_UD {float X,Y,Z;std::uint32_t Color;float U,V;};
static_assert(sizeof(Quad_Vertex_UD)==24);
}
namespace leaf {
void Draw_Terrain_Line_UD(void* self,const float* start,const float* end) {
 auto* mode=*engine::modes::Manager_Field<Line_Mode_UD*,0x38>();if(!mode)return;
 // signature from call sites 0x14067a992/9fb: RCX mode only,
 // slot 28 returns EAX and slot 32 returns RAX.
 if(reinterpret_cast<std::int32_t(*)(void*)>(mode->Vtable[28])(mode)!=1 || !mode->Terrain)return;
 void* terrain=mode->Terrain;void* scene=reinterpret_cast<void*(*)(void*)>(mode->Vtable[32])(mode);
 float white[4],red[4];
 using Color=void*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t);
 engine::graphics::Color_Constructor<Color>(white,255,255,255,255);engine::graphics::Color_Constructor<Color>(red,255,0,0,255);
 const float x=start[0],y=start[1],z=start[2];float direction[3]={end[0]-x,end[1]-y,end[2]-z};
 Normalize_Vector3_Fast_BP(direction);
 const float dx=x-end[0],dy=y-end[1],dz=z-end[2];
 const float length=foundation::Square_Root((dx*dx+dy*dy)+dz*dz);
 float distance=0;
 while(length>distance) {
   float next=distance+40.0f;next=next<length?next:length;
   float a[3]={x+direction[0]*distance,y+direction[1]*distance,z+direction[2]*distance};
   float b[3]={x+direction[0]*next,y+direction[1]*next,z+direction[2]*next};
   a[2]=Terrain_Bilinear_Height_CE(terrain,a[0],a[1])+5.0f;b[2]=Terrain_Bilinear_Height_CE(terrain,b[0],b[1])+5.0f;
   void* line=game_stl::Game_New(0x18);if(line)line=reimpl::original<void*(*)(void*)>(0x140428580)(line);
   auto identity=reinterpret_cast<std::uint64_t>(line);
   Create_Line_Effect_TY(line,scene,a,b,engine::config::Game_Constants_Field<game_stl::String,0xb0>()->c_str(),white,2);
   auto* lines=&static_cast<Line_Owner_UD*>(self)->Lines;
   if(lines->Last==lines->End)Insert_Qword_Vector_TB(lines,lines->Last,&identity);else {*lines->Last=identity;++lines->Last;}
   distance=next;
 }

}
REIMPL_REPLACE(0x14067a960,leaf::Draw_Terrain_Line_UD);
}

#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_pj/leaf_api_pj.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
namespace {
#pragma pack(push,1)
struct Story_Counts_UD {
 std::uint8_t Unknown0[0x18];
 game_stl::String Name;
 std::uint32_t Kind;
 std::uint8_t Unknown3c[0x324];
 game_stl::Vector<game_stl::String> Names;
 game_stl::Vector<std::uint32_t> Initial_Counts;
 game_stl::Vector<std::uint32_t> Current_Counts;
 std::uint32_t Category;
};
static_assert(offsetof(Story_Counts_UD,Name)==0x18);
static_assert(offsetof(Story_Counts_UD,Kind)==0x38);
static_assert(offsetof(Story_Counts_UD,Names)==0x360);
static_assert(offsetof(Story_Counts_UD,Initial_Counts)==0x378);
static_assert(offsetof(Story_Counts_UD,Current_Counts)==0x390);
static_assert(offsetof(Story_Counts_UD,Category)==0x3a8);
struct Parse_Token_UD {
 Parse_Token_UD* Next;
 std::uint8_t Unknown8[0x8];
 std::uint32_t Kind;
 std::uint8_t Unknown14[0x4];
 game_stl::String Text;
 std::uint32_t Line;
 std::uint8_t Flag;
};
static_assert(offsetof(Parse_Token_UD,Next)==0x0);
static_assert(offsetof(Parse_Token_UD,Kind)==0x10);
static_assert(offsetof(Parse_Token_UD,Text)==0x18);
static_assert(offsetof(Parse_Token_UD,Line)==0x38);
static_assert(offsetof(Parse_Token_UD,Flag)==0x3c);
struct Parsed_Editbox_UD {
 std::uint8_t Unknown0[0x8];
 std::uint32_t ID;
 std::uint8_t Unknownc[0x4];
 game_stl::String Name;
 std::uint32_t Kind;
 Pixel_Rect_UD Pixels;
 Float_Rect_UD Normalized;
 std::uint8_t Unknown54[0x234];
 std::uint32_t Alignment;
};
static_assert(offsetof(Parsed_Editbox_UD,ID)==0x8);
static_assert(offsetof(Parsed_Editbox_UD,Name)==0x10);
static_assert(offsetof(Parsed_Editbox_UD,Kind)==0x30);
static_assert(offsetof(Parsed_Editbox_UD,Pixels)==0x34);
static_assert(offsetof(Parsed_Editbox_UD,Normalized)==0x44);
static_assert(offsetof(Parsed_Editbox_UD,Alignment)==0x288);
struct Editbox_Owner_UD {
 std::uint8_t Unknown0[0xc8];
 game_stl::List Children;
};
static_assert(offsetof(Editbox_Owner_UD,Children)==0xc8);
struct Movable_Player_UD {
 game_stl::WString Name;
 game_stl::WString Text;
 game_stl::WString Description;
 std::uint32_t Flags;
 std::uint8_t Unknown64[0x4];
 std::uint64_t Steam_ID;
 std::uint64_t Value_70;
 std::uint64_t Value_78;
 std::uint64_t Value_80;
 std::uint64_t Value_88;
 std::uint32_t Value_90;
 std::uint32_t Value_94;
 std::uint32_t Value_98;
 std::uint32_t Value_9c;
 std::uint32_t Value_a0;
 std::uint32_t Value_a4;
 std::uint32_t Value_a8;
 std::uint32_t Value_ac;
 std::uint32_t Value_b0;
 std::uint16_t Flags_b4;
 std::uint8_t Unknownb6[0x2];
 std::uint32_t Value_b8;
 std::uint8_t Flag_bc;
 std::uint8_t Flag_bd;
 std::uint8_t Flag_be;
 std::uint8_t Flag_bf;
 std::uint8_t Flag_c0;
 std::uint8_t Flag_c1;
 std::uint8_t Flag_c2;
 std::uint8_t Flag_c3;
 std::uint8_t Flag_c4;
 std::uint8_t Flag_c5;
 std::uint8_t Flag_c6;
 std::uint8_t Unknownc7[0x1];
 game_stl::WString Text_c8;
 game_stl::WString Text_e8;
 std::uint32_t Value_108;
 std::uint32_t Value_10c;
 std::uint32_t Value_110;
 std::uint32_t Value_114;
 std::uint32_t Value_118;
 std::uint32_t Value_11c;
 statics::VectorClassLayout ID_Names;
 std::uint32_t Value_138;
 std::uint8_t Unknown13c[0x4];
 game_stl::Vector<Sync_Record_UD> Sync;
 std::uint32_t Value_158;
 std::uint32_t Value_15c;
 std::uint32_t Value_160;
 std::uint8_t Flag_164;
 std::uint8_t Flag_165;
 std::uint8_t Unknown166[0x2];
 game_stl::String Text_168;
 game_stl::String Text_188;
 std::uint8_t Flag_1a8;
 std::uint8_t Flag_1a9;
 std::uint8_t Flag_1aa;
 std::uint8_t Unknown1ab[0x1];
 std::uint32_t Value_1ac;
 std::uint8_t Flag_1b0;
 std::uint8_t Unknown1b1[0x7];
 game_stl::Vector<std::uint64_t> Pairs;
 std::uint32_t Value_1d0;
 std::uint32_t Value_1d4;
};
static_assert(offsetof(Movable_Player_UD,Name)==0x0);
static_assert(offsetof(Movable_Player_UD,Text)==0x20);
static_assert(offsetof(Movable_Player_UD,Description)==0x40);
static_assert(offsetof(Movable_Player_UD,Flags)==0x60);
static_assert(offsetof(Movable_Player_UD,Steam_ID)==0x68);
static_assert(offsetof(Movable_Player_UD,Value_70)==0x70);
static_assert(offsetof(Movable_Player_UD,Value_78)==0x78);
static_assert(offsetof(Movable_Player_UD,Value_80)==0x80);
static_assert(offsetof(Movable_Player_UD,Value_88)==0x88);
static_assert(offsetof(Movable_Player_UD,Value_90)==0x90);
static_assert(offsetof(Movable_Player_UD,Value_94)==0x94);
static_assert(offsetof(Movable_Player_UD,Value_98)==0x98);
static_assert(offsetof(Movable_Player_UD,Value_9c)==0x9c);
static_assert(offsetof(Movable_Player_UD,Value_a0)==0xa0);
static_assert(offsetof(Movable_Player_UD,Value_a4)==0xa4);
static_assert(offsetof(Movable_Player_UD,Value_a8)==0xa8);
static_assert(offsetof(Movable_Player_UD,Value_ac)==0xac);
static_assert(offsetof(Movable_Player_UD,Value_b0)==0xb0);
static_assert(offsetof(Movable_Player_UD,Flags_b4)==0xb4);
static_assert(offsetof(Movable_Player_UD,Value_b8)==0xb8);
static_assert(offsetof(Movable_Player_UD,Flag_bc)==0xbc);
static_assert(offsetof(Movable_Player_UD,Flag_bd)==0xbd);
static_assert(offsetof(Movable_Player_UD,Flag_be)==0xbe);
static_assert(offsetof(Movable_Player_UD,Flag_bf)==0xbf);
static_assert(offsetof(Movable_Player_UD,Flag_c0)==0xc0);
static_assert(offsetof(Movable_Player_UD,Flag_c1)==0xc1);
static_assert(offsetof(Movable_Player_UD,Flag_c2)==0xc2);
static_assert(offsetof(Movable_Player_UD,Flag_c3)==0xc3);
static_assert(offsetof(Movable_Player_UD,Flag_c4)==0xc4);
static_assert(offsetof(Movable_Player_UD,Flag_c5)==0xc5);
static_assert(offsetof(Movable_Player_UD,Flag_c6)==0xc6);
static_assert(offsetof(Movable_Player_UD,Text_c8)==0xc8);
static_assert(offsetof(Movable_Player_UD,Text_e8)==0xe8);
static_assert(offsetof(Movable_Player_UD,Value_108)==0x108);
static_assert(offsetof(Movable_Player_UD,Value_10c)==0x10c);
static_assert(offsetof(Movable_Player_UD,Value_110)==0x110);
static_assert(offsetof(Movable_Player_UD,Value_114)==0x114);
static_assert(offsetof(Movable_Player_UD,Value_118)==0x118);
static_assert(offsetof(Movable_Player_UD,Value_11c)==0x11c);
static_assert(offsetof(Movable_Player_UD,ID_Names)==0x120);
static_assert(offsetof(Movable_Player_UD,Value_138)==0x138);
static_assert(offsetof(Movable_Player_UD,Sync)==0x140);
static_assert(offsetof(Movable_Player_UD,Value_158)==0x158);
static_assert(offsetof(Movable_Player_UD,Value_15c)==0x15c);
static_assert(offsetof(Movable_Player_UD,Value_160)==0x160);
static_assert(offsetof(Movable_Player_UD,Flag_164)==0x164);
static_assert(offsetof(Movable_Player_UD,Flag_165)==0x165);
static_assert(offsetof(Movable_Player_UD,Text_168)==0x168);
static_assert(offsetof(Movable_Player_UD,Text_188)==0x188);
static_assert(offsetof(Movable_Player_UD,Flag_1a8)==0x1a8);
static_assert(offsetof(Movable_Player_UD,Flag_1a9)==0x1a9);
static_assert(offsetof(Movable_Player_UD,Flag_1aa)==0x1aa);
static_assert(offsetof(Movable_Player_UD,Value_1ac)==0x1ac);
static_assert(offsetof(Movable_Player_UD,Flag_1b0)==0x1b0);
static_assert(offsetof(Movable_Player_UD,Pairs)==0x1b8);
static_assert(offsetof(Movable_Player_UD,Value_1d0)==0x1d0);
static_assert(offsetof(Movable_Player_UD,Value_1d4)==0x1d4);
#pragma pack(pop)
struct Child_Node_UD {Child_Node_UD* Next;Child_Node_UD* Previous;void* Value;};
static_assert(sizeof(Child_Node_UD)==24);
static_assert(offsetof(Child_Node_UD,Next)==0);
static_assert(offsetof(Child_Node_UD,Previous)==8);
static_assert(offsetof(Child_Node_UD,Value)==16);
void Move_Wide_UD(game_stl::WString* dest,game_stl::WString* source) {
 if(dest==source)return;leaf::Tidy_WString_Member_Entry(dest);
 std::memcpy(dest->Buffer,source->Buffer,16);dest->Size=source->Size;dest->Capacity=source->Capacity;
 source->Size=0;source->Capacity=7;source->Buffer[0]=0;
}
}
namespace leaf {
void Set_Story_Object_Counts_UD(void* self,std::int32_t kind,void* values) {
 auto* s=static_cast<Story_Counts_UD*>(self);auto* strings=static_cast<game_stl::Vector<game_stl::String>*>(values);
 if(kind==0) {
  Resize_Strings_UA(&s->Names,0);
  for(std::uint32_t i=0;i<strings->size();++i) {
   if(!strings->First[i].Size)continue;char upper[256];
   const char* text=strings->First[i].c_str();char* out=upper;do {*out++=*text;}while(*text++);
   foundation::Uppercase(upper);
   game_stl::String copy{};game_stl::Construct_Empty(&copy);
   engine::lua::With_Cleanup(&copy,engine::lua::Tidy_String,[&]{
    Assign_String_TA(&copy,upper,std::strlen(upper));
    if(s->Names.Last==s->Names.End)Insert_String_Copy_Reallocate_TD(&s->Names,s->Names.Last,&copy);
    else {Copy_String_Construct(s->Names.Last,&copy);++s->Names.Last;}
    if(!Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),upper) && s->Kind!=0x28)Story_Log_Printf_NL("Warning!  Story Mode - Event %s, invalid object name %s\015\012",s->Name.c_str(),upper);
   });
  }
  std::uint32_t one=1;
  for(std::uint32_t i=0;i<strings->size();++i) {
   for(auto* v:{&s->Initial_Counts,&s->Current_Counts}) {
    if(v->Last==v->End)Insert_Dword_Reallocate_TA(v,v->Last,&one);else {*v->Last=one;++v->Last;}
   }
  }
 } else if(kind==1) {
  // Original repeatedly parses element zero; retain that quirk.
  for(std::uint32_t i=0;i<strings->size();++i) {
   auto value=foundation::Parse_Integer(strings->First->c_str());
   s->Initial_Counts.First[i]=static_cast<std::uint32_t>(value);s->Current_Counts.First[i]=static_cast<std::uint32_t>(value);
  }
 } else if(kind==2)s->Category=leaf_h::Hashed_Name_Value(strings->First->c_str());
}
REIMPL_REPLACE(0x1404667e0,leaf::Set_Story_Object_Counts_UD);
void Parse_Editbox_UD(void* parser,void* owner,void* iterator) {
    auto*& cursor=*static_cast<engine::gui::script::Token_Node**>(iterator);engine::ui::Parse_RC_Editbox(*static_cast<engine::ui::Dialog*>(owner),cursor);
}
REIMPL_REPLACE(0x1401dde20,leaf::Parse_Editbox_UD);
void* Move_Player_Options_UD(void* self,void* source) {
 auto* d=static_cast<Movable_Player_UD*>(self);auto* s=static_cast<Movable_Player_UD*>(source);
 Move_Wide_UD(&d->Name,&s->Name);Move_Wide_UD(&d->Text,&s->Text);Move_Wide_UD(&d->Description,&s->Description);
 d->Flags=s->Flags;d->Steam_ID=s->Steam_ID;
 Copy_Word_RW(&d->Value_70,&s->Value_70);
 Copy_Word_RW(&d->Value_78,&s->Value_78);
 Copy_Word_RW(&d->Value_80,&s->Value_80);
 Copy_Word_RW(&d->Value_88,&s->Value_88);
 d->Value_90=s->Value_90;
 d->Value_94=s->Value_94;
 d->Value_98=s->Value_98;
 d->Value_9c=s->Value_9c;
 d->Value_a0=s->Value_a0;
 d->Value_a4=s->Value_a4;
 d->Value_a8=s->Value_a8;
 d->Value_ac=s->Value_ac;
 d->Value_b0=s->Value_b0;
 d->Flags_b4=s->Flags_b4;
 d->Value_b8=s->Value_b8;
 d->Flag_bc=s->Flag_bc;
 d->Flag_bd=s->Flag_bd;
 d->Flag_be=s->Flag_be;
 d->Flag_bf=s->Flag_bf;
 d->Flag_c0=s->Flag_c0;
 d->Flag_c1=s->Flag_c1;
 d->Flag_c2=s->Flag_c2;
 d->Flag_c3=s->Flag_c3;
 d->Flag_c4=s->Flag_c4;
 d->Flag_c5=s->Flag_c5;
 d->Flag_c6=s->Flag_c6;
 Move_Wide_UD(&d->Text_c8,&s->Text_c8);Move_Wide_UD(&d->Text_e8,&s->Text_e8);
 d->Value_108=s->Value_108;
 d->Value_10c=s->Value_10c;
 d->Value_110=s->Value_110;
 d->Value_114=s->Value_114;
 d->Value_118=s->Value_118;
 d->Value_11c=s->Value_11c;
 Copy_Dynamic_Id_Names_TX(&d->ID_Names,&s->ID_Names);d->Value_138=s->Value_138;
 if(&d->Sync!=&s->Sync) {
  if(d->Sync.First) {game_stl::Free_Storage(&d->Sync);}
  d->Sync=s->Sync;s->Sync.First=nullptr;s->Sync.Last=nullptr;s->Sync.End=nullptr;
 }
 d->Value_158=s->Value_158;d->Value_15c=s->Value_15c;d->Value_160=s->Value_160;d->Flag_164=s->Flag_164;d->Flag_165=s->Flag_165;
 Move_Assign_String_KX_Entry(&d->Text_168,&s->Text_168);Move_Assign_String_KX_Entry(&d->Text_188,&s->Text_188);
 d->Flag_1a8=s->Flag_1a8;d->Flag_1a9=s->Flag_1a9;d->Flag_1aa=s->Flag_1aa;d->Value_1ac=s->Value_1ac;d->Flag_1b0=s->Flag_1b0;
 Assign_Pair_Vector_PJ(&d->Pairs,&s->Pairs);d->Value_1d0=s->Value_1d0;d->Value_1d4=s->Value_1d4;return self;
}
REIMPL_REPLACE(0x14007b8b0,leaf::Move_Player_Options_UD);
}

#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_cs/leaf_api_cs.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
namespace {
struct Name_Record_UD {std::uint64_t Unknown00;game_stl::WString Wide;game_stl::String Narrow;std::uint8_t Unknown48[0x20];std::uint32_t State;std::uint8_t Flag;std::uint8_t Unknown6d[3];};
static_assert(sizeof(Name_Record_UD)==0x70);
static_assert(offsetof(Name_Record_UD,Wide)==8);
static_assert(offsetof(Name_Record_UD,Narrow)==0x28);
static_assert(offsetof(Name_Record_UD,State)==0x68);
static_assert(offsetof(Name_Record_UD,Flag)==0x6c);
Name_Record_UD* Allocate_Name_Records_UD(std::uint64_t count) {
 auto bytes=count>(UINT64_MAX-8)/0x70?UINT64_MAX:count*0x70+8;
 auto* block=static_cast<std::uint64_t*>(reimpl::call<void*>(0x140769c9c,bytes));if(!block)return nullptr;
 *block=count;auto* records=reinterpret_cast<Name_Record_UD*>(block+1);
 for(std::uint64_t i=0;i<count;++i) {auto& r=records[i];r.Wide.Pointer=nullptr;r.Wide.Size=0;r.Wide.Capacity=7;r.Narrow.Pointer=nullptr;r.Narrow.Size=0;r.Narrow.Capacity=15;r.State=0;r.Flag=0;}
 return records;
}
struct Cached_Text_UD {void** Vtable;std::uint8_t Unknown08[0x68];game_stl::WString Text;};
static_assert(offsetof(Cached_Text_UD,Vtable)==0);
static_assert(offsetof(Cached_Text_UD,Text)==0x70);
struct Text_Cache_UD {std::uint8_t Unknown00[8];void* Source;statics::VectorClassLayout Entries;std::int32_t Index;};
static_assert(offsetof(Text_Cache_UD,Source)==8);
static_assert(offsetof(Text_Cache_UD,Entries)==0x10);
static_assert(offsetof(Text_Cache_UD,Index)==0x28);
struct Resolve_Group_UD {std::int32_t State;std::uint32_t Flags;std::uint8_t Unknown08[8];void* First_Reference;std::uint8_t Unknown18[8];void* Second_Reference;std::uint8_t Unknown28[0x30];game_stl::Vector<void*> Objects;std::uint8_t Unknown70[0x48];};
static_assert(sizeof(Resolve_Group_UD)==0xb8);
static_assert(offsetof(Resolve_Group_UD,State)==0);
static_assert(offsetof(Resolve_Group_UD,Flags)==4);
static_assert(offsetof(Resolve_Group_UD,First_Reference)==0x10);
static_assert(offsetof(Resolve_Group_UD,Second_Reference)==0x20);
static_assert(offsetof(Resolve_Group_UD,Objects)==0x58);
struct Resolve_Object_UD {std::uint8_t Unknown00[0x38];std::uint8_t Signal[1];};
static_assert(offsetof(Resolve_Object_UD,Signal)==0x38);
struct Resolve_Owner_UD {std::uint8_t Unknown00[8];std::uint8_t Active,A,B;std::uint8_t Unknown0b[0x32];std::uint8_t Outcome,Silent;std::uint8_t Unknown3f[0x21];Resolve_Object_UD* Primary;game_stl::Vector<Resolve_Object_UD*> Objects;Resolve_Group_UD Groups[2];};
static_assert(offsetof(Resolve_Owner_UD,Active)==8);
static_assert(offsetof(Resolve_Owner_UD,A)==9);
static_assert(offsetof(Resolve_Owner_UD,B)==10);
static_assert(offsetof(Resolve_Owner_UD,Outcome)==0x3d);
static_assert(offsetof(Resolve_Owner_UD,Silent)==0x3e);
static_assert(offsetof(Resolve_Owner_UD,Primary)==0x60);
static_assert(offsetof(Resolve_Owner_UD,Objects)==0x68);
static_assert(offsetof(Resolve_Owner_UD,Groups)==0x80);
// signature from call sites 0x14060b6fa/73a/75b/782/7c9:
// RCX reference only, other arguments volatile and undefined.
void Reference_Slot_UD(void* object,std::size_t slot) {reinterpret_cast<void(*)(void*)>((*static_cast<void***>(object))[slot])(object);}
}
namespace leaf {
void Resize_Name_Record_Vector_UD(void* self,std::int32_t capacity,std::uint8_t activate,std::uint8_t preserve) {
 auto* v=static_cast<statics::VectorClassLayout*>(self);
 if(capacity==0) {
  statics::Clear_Vector_Class<0x1400583d0>(v);
 } else {
  auto count=static_cast<std::uint64_t>(static_cast<std::int64_t>(capacity));auto* old=static_cast<Name_Record_UD*>(v->Vector);
  const bool heap=(v->Flags&0x80000000)!=0;
  Name_Record_UD* records;
  if(heap) {
   auto heap_handle=(*reimpl::at<HANDLE(WINAPI*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
   if(!old)records=static_cast<Name_Record_UD*>((*reimpl::at<LPVOID(WINAPI*)(HANDLE,DWORD,SIZE_T)>(reimpl::Import::KERNEL32_HeapAlloc))(heap_handle,0,count*0x70));
   else records=static_cast<Name_Record_UD*>((*reimpl::at<LPVOID(WINAPI*)(HANDLE,DWORD,LPVOID,SIZE_T)>(reimpl::Import::KERNEL32_HeapReAlloc))(heap_handle,0,old,count*0x70));
  } else {
   records=Allocate_Name_Records_UD(count);
   if(old) {
    const auto old_capacity=static_cast<std::int32_t>(v->Flags<<1)>>1;
    const auto copied=capacity<old_capacity?capacity:old_capacity;
    if(preserve)for(std::int32_t i=0;i<copied;++i)Assign_Name_Record_UB(records+i,static_cast<Name_Record_UD*>(v->Vector)+i);
    if(v->Vector)Destroy_Record70_Vector(v->Vector,3);
   }
  }
  v->Vector=records;v->Flags=(v->Flags&0x80000000)|(static_cast<std::uint32_t>(capacity)&0x7fffffff);
  if(!old)v->VectorMax=0;else if(v->VectorMax>capacity)v->VectorMax=capacity;
 }
 if(activate)v->VectorMax=static_cast<std::int32_t>(v->Flags<<1)>>1;
}
REIMPL_REPLACE(0x140058600,leaf::Resize_Name_Record_Vector_UD);
void Cache_Draw_Text_UD(void* self,void* text,std::int32_t x,std::int32_t y,float* color) {
 auto* s=static_cast<Text_Cache_UD*>(self);auto* t=static_cast<game_stl::WString*>(text);
 const float nx=static_cast<float>(x)/static_cast<float>(Read_First_Of_Zeroed_Pair());const float ny=static_cast<float>(y)/static_cast<float>(Read_Second_Of_Zeroed_Pair());
 auto entries=[&](){return static_cast<Cached_Text_UD**>(s->Entries.Vector);};
 if(s->Index<s->Entries.VectorMax) {
  auto* current=entries()[s->Index];bool same=t->Size==current->Text.Size;
  if(same)for(std::uint64_t i=0;i<t->Size;++i)if(t->c_str()[i]!=current->Text.c_str()[i]){same=false;break;}
  // signature from call sites 0x1403b201a/2032: RCX primitive only,
  // float result in XMM0; destructor 2061: RCX primitive, EDX 1.
  if(same && reinterpret_cast<float(*)(void*)>(current->Vtable[14])(current)==static_cast<float>(x) && reinterpret_cast<float(*)(void*)>(current->Vtable[15])(current)==static_cast<float>(y)) {++s->Index;return;}
  current=entries()[s->Index];if(current)reinterpret_cast<void*(*)(void*,std::uint32_t)>(current->Vtable[0])(current,1);
  void* object=game_stl::Game_New(200);if(object) {float copy[4];Copy_Float4(copy,color);object=Construct_Positioned_Draw_Text_TZ(object,text,nx,ny,copy,s->Source,0,0);}
  entries()[s->Index]=static_cast<Cached_Text_UD*>(object);
 } else {
  void* object=game_stl::Game_New(200);if(object) {float copy[4];Copy_Float4(copy,color);object=Construct_Positioned_Draw_Text_TZ(object,text,nx,ny,copy,s->Source,0,0);}
  const auto capacity=static_cast<std::int32_t>(s->Entries.Flags<<1)>>1;
  if(s->Entries.VectorMax>=capacity)Resize_Pointer_Vector_BV(&s->Entries,static_cast<std::uint32_t>(capacity+std::max(capacity/10,10)),0,1);
  entries()[s->Entries.VectorMax]=static_cast<Cached_Text_UD*>(object);++s->Entries.VectorMax;
 }
 statics::Add_Child_To_Vector<0x10>(engine::ui::Overlay_UI_Scene<std::uint8_t*>(),reinterpret_cast<std::uint8_t*>(entries()[s->Index]));
 ++s->Index;
}
REIMPL_REPLACE(0x1403b1f50,leaf::Cache_Draw_Text_UD);
std::uint32_t Reset_AutoResolve_UD(void* self) {
 auto* s=static_cast<Resolve_Owner_UD*>(self);
 if(!s->Silent && s->Primary)Dispatch_Optional_Signal_UB(statics::Signal_Generator(),s->Primary->Signal,s->Outcome?0x12:0x14,0);
 for(auto* it=s->Objects.First;it!=s->Objects.Last;++it) {
  if(!s->Silent) {auto* object=*it;Dispatch_Optional_Signal_UB(statics::Signal_Generator(),object?object->Signal:nullptr,s->Outcome?0x12:0x14,0);}
  Reference_Slot_UD(*it,1);
 }
 s->Objects.Last=s->Objects.First;
 for(auto& group:s->Groups) {
  Clear_AutoResolve_References_PS(&group);
  void* reference=group.First_Reference;if(reference)Reference_Slot_UD(reference,0);Release_Matching_References_CS(&group,&reference);
  reference=group.Second_Reference;if(reference)Reference_Slot_UD(reference,0);Release_Matching_References_CS(&group,&reference);
  auto* end=group.Objects.Last;auto* it=group.Objects.First;
  for(;it!=end;++it) {if(*it)Reference_Slot_UD(*it,1);*it=nullptr;}
  group.Objects.Last=group.Objects.First;group.State=-1;group.Flags=0;
 }
 s->A=0;s->B=0;s->Active=0;if(s->Primary){Reference_Slot_UD(s->Primary,1);s->Primary=nullptr;}
 return 0;
}
REIMPL_REPLACE(0x14060b570,leaf::Reset_AutoResolve_UD);
}

#include "game/chunk/chunk_reader.hpp"
#include "game/leaf/leaf_mz/leaf_api_mz.hpp"
#include "game/leaf/leaf_my/leaf_api_my.hpp"
#include "game/leaf/leaf_sm/leaf_api_sm.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_tj/leaf_api_tj.hpp"
namespace {
struct Reference_Record_UD {std::uint8_t Data[0x68];};
static_assert(sizeof(Reference_Record_UD)==0x68);
struct Flag_Record_UD {std::uint32_t A,B;std::uint8_t Flag;std::uint8_t Unknown09[3];};
static_assert(sizeof(Flag_Record_UD)==12);
static_assert(offsetof(Flag_Record_UD,A)==0);
static_assert(offsetof(Flag_Record_UD,B)==4);
static_assert(offsetof(Flag_Record_UD,Flag)==8);
struct Triple_Record_UD {std::uint32_t A,B,C;};
static_assert(sizeof(Triple_Record_UD)==12);
struct Object_State_UD {
 game_stl::Vector<std::uint64_t> Objects;std::uint8_t Unknown18[0x40];std::uint8_t List[0x48];
 game_stl::Vector<Triple_Record_UD> Triples;game_stl::Vector<Flag_Record_UD> Flags;game_stl::Vector<std::uint32_t> IDs;game_stl::Vector<Reference_Record_UD> References;
 std::uint8_t Unknown100[0x120];void* Optional;
};
static_assert(offsetof(Object_State_UD,Objects)==0);
static_assert(offsetof(Object_State_UD,List)==0x58);
static_assert(offsetof(Object_State_UD,Triples)==0xa0);
static_assert(offsetof(Object_State_UD,Flags)==0xb8);
static_assert(offsetof(Object_State_UD,IDs)==0xd0);
static_assert(offsetof(Object_State_UD,References)==0xe8);
static_assert(offsetof(Object_State_UD,Optional)==0x220);
}
namespace leaf {
std::uint32_t Load_Object_State_Chunk_UD(void* self,void* input,std::int32_t* reference_index,std::int32_t* reference_count) {
 auto* s=static_cast<Object_State_UD*>(self);auto* reader=static_cast<ChunkReaderClass*>(input);std::uint8_t ok=1;
 switch(reader->Cur_Chunk_Id()) {
 case 0:{ok=static_cast<std::uint8_t>(Load_Object_State_MY(self,input,reference_count)&1);Resize_Record104_Vector_TX(&s->References,static_cast<std::uint64_t>(static_cast<std::int64_t>(*reference_count)));break;}
 case 1:
  s->Objects.Last=s->Objects.First;
  while(reader->Open_Micro_Chunk()) {
   if(reader->Cur_Micro_Chunk_Id()==3) {
    std::uint64_t value;ok &= static_cast<std::uint8_t>(reader->Read(&value,8,nullptr));
    if(ok) {if(s->Objects.Last==s->Objects.End)Insert_Qword_SV(&s->Objects,s->Objects.Last,&value);else {*s->Objects.Last=value;++s->Objects.Last;}}
   }
   reader->Close_Micro_Chunk();
  }
  if(!ok)return 0;
  for(std::uint32_t i=0;i<s->Objects.size();++i)foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(s->Objects.First+i),s->Objects.First[i],0,0);
  break;
 case 2:ok=static_cast<std::uint8_t>(reimpl::original<std::uint32_t(*)(void*,void*)>(0x1405503c0)(s->List,input)&1);break;
 case 3:
  s->IDs.Last=s->IDs.First;
  while(reader->Open_Micro_Chunk()) {
   if(reader->Cur_Micro_Chunk_Id()==3) {
    std::uint32_t value;ok &= static_cast<std::uint8_t>(reader->Read(&value,4,nullptr));
    if(ok) {if(s->IDs.Last==s->IDs.End)Insert_Dword_Reallocate_TA(&s->IDs,s->IDs.Last,&value);else {*s->IDs.Last=value;++s->IDs.Last;}}
   }
   reader->Close_Micro_Chunk();
  }
  break;
 case 4:{
  Flag_Record_UD value{};
  while(reader->Open_Micro_Chunk()) {
   switch(reader->Cur_Micro_Chunk_Id()) {
   case 0:reader->Read(&value.A,4,nullptr);break;
   case 1:reader->Read(&value.Flag,1,nullptr);break;
   case 2:reader->Read(&value.B,4,nullptr);break;
   default:ok=0;break;
   }
   reader->Close_Micro_Chunk();
  }
  if(ok) {if(s->Flags.Last==s->Flags.End)Insert_Flag12_SM(&s->Flags,s->Flags.Last,&value);else {s->Flags.Last->A=value.A;s->Flags.Last->B=value.B;s->Flags.Last->Flag=value.Flag;++s->Flags.Last;}}
  break;}
 case 5:
  s->Triples.Last=s->Triples.First;
  while(reader->Open_Micro_Chunk()) {
   if(reader->Cur_Micro_Chunk_Id()==2) {
    Triple_Record_UD value;ok &= static_cast<std::uint8_t>(reader->Read(&value.A,4,nullptr));ok &= static_cast<std::uint8_t>(reader->Read(&value.B,4,nullptr));ok &= static_cast<std::uint8_t>(reader->Read(&value.C,4,nullptr));
    if(s->Triples.Last==s->Triples.End)Insert_Triple_Vector_TB(&s->Triples,s->Triples.Last,&value);else {*s->Triples.Last=value;++s->Triples.Last;}
   } else ok=0;
   reader->Close_Micro_Chunk();
  }
  break;
 case 6:ok=static_cast<std::uint8_t>(Load_Reference_Micros_MZ(s->References.First+*reference_index,input)&1);++*reference_index;break;
 case 7:ok=static_cast<std::uint8_t>(Load_Pointer_Map_TJ(self,input)&1);break;
 case 11:{void* optional=game_stl::Game_New(0x70);if(optional)optional=reimpl::original<void*(*)(void*)>(0x1405c4720)(optional);s->Optional=optional;ok=static_cast<std::uint8_t>(reimpl::original<std::uint32_t(*)(void*,void*)>(0x1405c5950)(optional,input)&1);break;}
 default:ok=0;break;
 }
 return ok;
}
REIMPL_REPLACE(0x14041d170,leaf::Load_Object_State_Chunk_UD);
}

#include "game/gameobject/go_b/go_b.hpp"
#include "game/leaf/leaf_ae/leaf_api_ae.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include <cmath>
namespace {
// Original names unknown; movement-debug and script-distance layouts, established
// by 0x1405253a0 and 0x14072d000 respectively.
struct Destination_Type_UD {std::uint8_t Unknown00[0x140];game_stl::WString Name;};
struct Movement_Holder_UD {std::uint8_t Unknown00[0x1f0];void* Movement;};
struct Query_Object_UD {
 void** Vtable;std::uint8_t Unknown08[0x70];float Position[3];std::uint8_t Unknown84[0x24];Movement_Holder_UD* Components;
 std::uint8_t Unknownb0[0x60];void* Owner_List;std::uint8_t Unknown118[0x180];Destination_Type_UD* Type;
 std::uint8_t Unknown2a0[0x10];Query_Object_UD* Link;std::uint8_t Unknown2b8[0x90];std::int8_t Marker;
 std::uint8_t Unknown349[0x57];std::uint8_t Flags;
};
struct Destination_Record_UD {float Position[3];std::uint8_t Unknown0c[0x18];std::uint32_t Flags;Query_Object_UD* Target;};
struct Region_Name_UD {std::uint8_t Unknown00[0x10];game_stl::String Name;};
static_assert(offsetof(Destination_Type_UD,Name)==0x140);
static_assert(offsetof(Movement_Holder_UD,Movement)==0x1f0);
static_assert(offsetof(Query_Object_UD,Vtable)==0);
static_assert(offsetof(Query_Object_UD,Position)==0x78);
static_assert(offsetof(Query_Object_UD,Components)==0xa8);
static_assert(offsetof(Query_Object_UD,Owner_List)==0x110);
static_assert(offsetof(Query_Object_UD,Type)==0x298);
static_assert(offsetof(Query_Object_UD,Link)==0x2b0);
static_assert(offsetof(Query_Object_UD,Marker)==0x348);
static_assert(offsetof(Query_Object_UD,Flags)==0x3a0);
static_assert(offsetof(Destination_Record_UD,Position)==0);
static_assert(offsetof(Destination_Record_UD,Flags)==0x24);
static_assert(offsetof(Destination_Record_UD,Target)==0x28);
static_assert(offsetof(Region_Name_UD,Name)==0x10);
std::int32_t Current_Mode_UD() {
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 // Signature from call site 0x140525576, 0x140525619, 0x1405257f9: rcx
 // is the mode; eax is compared with the mode constants. Slot 28.
 return mode?reinterpret_cast<std::int32_t(*)(void*)>((*static_cast<void***>(mode))[28])(mode):*engine::modes::Manager_Field<std::int32_t,0x1c>();
}
Region_Name_UD* Destination_Region_UD(float* position) {
 if(Current_Mode_UD()!=1)return nullptr;
 auto* mode=*engine::modes::Manager_Field<void*,0x38>();
 // Signature from call sites 0x140525636 and 0x140525812: rcx mode, rdx float3,
 // full rax consumed as a region pointer; virtual slot 48.
 using Fn=Region_Name_UD*(*)(void*,float*);
 return reinterpret_cast<Fn>((*static_cast<void***>(mode))[48])(mode,position);
}
struct Distance_Widget_UD {std::uint8_t Unknown00[0x98];float X,Y,Width,Height;Query_Object_UD* Reference;std::uint8_t Unknownb0[0x40];void* Marker;float Point_X,Point_Y;};
struct Script_Context_UD {std::uint8_t Unknown00[0x50];void* Owner;};
struct Query_Script_UD {std::uint8_t Unknown00[0x58];Script_Context_UD* Context;};
struct Player_State_UD {std::uint8_t Unknown00[0x108];std::uint8_t Inactive;};
struct Query_Player_UD {std::uint8_t Unknown00[0x4c];std::int32_t ID;std::uint8_t Unknown50[0x18];Player_State_UD* State;};
struct Query_Type_UD {std::uint8_t Unknown00[0x1648];std::uint64_t Mask;};
struct Object_Node_UD {void* Unknown00;Object_Node_UD* Next;void* Unknown10;void* Interface;};
struct Object_List_UD {void* Unknown00;Object_Node_UD Sentinel;};
struct Query_Manager_UD {std::uint8_t Unknown00[0x88];Object_List_UD** Lists;};
static_assert(offsetof(Distance_Widget_UD,X)==0x98);
static_assert(offsetof(Distance_Widget_UD,Y)==0x9c);
static_assert(offsetof(Distance_Widget_UD,Width)==0xa0);
static_assert(offsetof(Distance_Widget_UD,Height)==0xa4);
static_assert(offsetof(Distance_Widget_UD,Reference)==0xa8);
static_assert(offsetof(Distance_Widget_UD,Marker)==0xf0);
static_assert(offsetof(Distance_Widget_UD,Point_X)==0xf8);
static_assert(offsetof(Distance_Widget_UD,Point_Y)==0xfc);
static_assert(offsetof(Query_Script_UD,Context)==0x58);
static_assert(offsetof(Script_Context_UD,Owner)==0x50);
static_assert(offsetof(Query_Player_UD,ID)==0x4c);
static_assert(offsetof(Query_Player_UD,State)==0x68);
static_assert(offsetof(Player_State_UD,Inactive)==0x108);
static_assert(offsetof(Query_Type_UD,Mask)==0x1648);
static_assert(offsetof(Object_Node_UD,Next)==8);
static_assert(offsetof(Object_Node_UD,Interface)==0x18);
static_assert(offsetof(Object_List_UD,Sentinel)==8);
static_assert(offsetof(Query_Manager_UD,Lists)==0x88);
}
namespace leaf {
void* Describe_Movement_Destination_UD(void* self) {
 Enter_Guard_UD(0x140b39060,0x1407f4e00);
 auto* text=reimpl::at<game_stl::String>(0x140a43640);
 Assign_String_TA(text,"Destination: None",17);
 auto* object=static_cast<Query_Object_UD*>(self);
 if(gameobject::Has_Link_Object_With_Byte_348(static_cast<GameObjectClass*>(self)))object=object->Link;
 if(object->Marker!=-1) {
  // Signature from call site 0x140525550: rcx object, edx=1, rax interface. Slot 2.
  auto* interface=reinterpret_cast<void*(*)(void*,std::uint32_t)>(object->Vtable[2])(object,1);
  if(!interface)return text;
  if(Current_Mode_UD()!=2) {
   // Signature from call site 0x140525587: rcx interface, AL predicate. Slot 70.
   if(!reinterpret_cast<bool(*)(void*)>((*static_cast<void***>(interface))[70])(interface))object=static_cast<Query_Object_UD*>(Get_First_Node_Link(object->Owner_List));
  }
 }
 if(!object||!object->Components||!object->Components->Movement)return text;
 auto* movement=object->Components->Movement;
 auto* destination=static_cast<Destination_Record_UD*>(foundation::Last_Movement_Command(movement));
 if(destination->Target) {
  float position[3];std::memcpy(position,destination->Target->Position,sizeof(position));
  auto* region=Destination_Region_UD(position);
  game_stl::String name;
  Construct_Utf8_From_Wide_BV(&name,destination->Target->Type->Name.c_str());
  if(region)Format_String_UA(text,"Target: %s, [%.0f, %.0f, %.0f], (%s)",name.c_str(),double(position[0]),double(position[1]),double(position[2]),region->Name.c_str());
  else Format_String_UA(text,"Target: %s, [%.0f, %.0f, %.0f]",name.c_str(),double(position[0]),double(position[1]),double(position[2]));
  game_stl::Tidy(&name);
 } else if(destination->Flags&1) {
  float position[3];std::memcpy(position,destination->Position,sizeof(position));
  auto* region=Destination_Region_UD(position);
  if(region)Format_String_UA(text,"Destination: [%.0f, %.0f, %.0f], (%s)",double(position[0]),double(position[1]),double(position[2]),region->Name.c_str());
  else Format_String_UA(text,"Destination: [%.0f, %.0f, %.0f]",double(position[0]),double(position[1]),double(position[2]));
 }
 if(!Vec104_Count_Is_One(movement)) {
  const auto count=reimpl::original<std::uint32_t(*)(void*)>(0x14041afb0)(movement);
  char suffix[16];
  // This CRT formatting adapter is variadic; leaf_kj's Guid-specific export
  // exposes only its pointer-valued specialization, not this integer call.
  reimpl::original<std::int32_t(*)(char*,std::uint64_t,const char*,...)>(0x1401a84b0)(suffix,15,reimpl::at<const char>(0x1408905c0),count);
  const auto length=std::strlen(suffix);
  if(length>text->Capacity-text->Size)Grow_String_Append_SW(text,length,0,suffix,length);
  else {auto* end=const_cast<char*>(text->c_str())+text->Size;text->Size+=length;std::memmove(end,suffix,length);end[length]=0;}
 }
 return text;
}
REIMPL_REPLACE(0x1405253a0,leaf::Describe_Movement_Destination_UD);
bool Find_Nearest_Matching_Distance_UD(void* self,void* script,double* distance,std::uint8_t relation) {
 auto* widget=static_cast<Distance_Widget_UD*>(self);
 float x,y;
 if(widget->Reference){x=widget->Reference->Position[0];y=widget->Reference->Position[1];}
 else if(widget->Marker){x=widget->Point_X;y=widget->Point_Y;}
 else {x=widget->Width/2.0f+widget->X;y=widget->Height/2.0f+widget->Y;}
 
 auto* names=(&engine::ai::Perception_Name_Scratch(0x140b3afe8));
 auto* types=(&engine::ai::Perception_Type_Scratch(0x140b3b008));
 if(names->size()) {auto* first=names->First;auto* last=names->Last;for(auto* i=first;i!=last;++i)game_stl::Tidy(i);names->Last=first;}
 Gather_Script_Strings_TX(script,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c68>(),names);
 const auto count=names->size();const std::uint64_t zero=0;
 if(count<types->size())types->Last=types->First+count;
 else if(count>types->size()) {
  if(count>static_cast<std::size_t>(types->End-types->First))Grow_Filled_Qwords_SU(types,count,&zero);
  else {std::memset(types->Last,0,(count-types->size())*8);types->Last=types->First+count;}
 }
 std::uint64_t mask=~std::uint64_t{0};Lookup_Lua_Pointer_Bits_NL(script,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c60>(),&mask);
 for(std::uint32_t i=0;i<names->size();++i) {auto* base=types->First;auto* result=Find_Name_Record_String_BX(foundation::Type_Directory_Field<void,0x0>(),reinterpret_cast<const std::string*>(names->First+i));base[i]=result;}
 auto* owner=static_cast<Query_Player_UD*>(static_cast<Query_Script_UD*>(script)->Context->Owner);
 auto* players=::players::Primary_Field<game_stl::Vector<void*>>();
 constexpr double missing=9.999999843067494e17; // original bits 0x43abc16d60000000
 *distance=missing;Query_Object_UD* found=nullptr;
 const bool have_players=static_cast<std::int32_t>(players->size())>0;
 for(std::int32_t i=0;i<static_cast<std::int32_t>(players->size());++i) {
  auto* player=static_cast<Query_Player_UD*>(collision::Find_Owner_By_Index(players,i));
  if(!player||(player->State&&player->State->Inactive)||static_cast<std::uint8_t>(Flag_Table_Is_Clear_For_Entry(player,owner))!=relation)continue;
  auto* list=(*engine::modes::Tactical_Perception_Grid_Field<Query_Manager_UD*>())->Lists[i];
  for(auto* node=list->Sentinel.Next;node!=&list->Sentinel;node=node->Next) {
   // The list holds the embedded interface at GameObject +0x18.
   auto* object=node->Interface?reinterpret_cast<Query_Object_UD*>(static_cast<std::uint8_t*>(node->Interface)-0x18):nullptr;
   if(object==widget->Reference||(object->Flags&0x40))continue;
   auto* type=static_cast<Query_Type_UD*>(GameObject_Get_Effective_Type_OV(object));
   if(!(mask&type->Mask)||Check_Mode_Grid_Points_PC(*engine::modes::Manager_Field<void*,0x38>(),owner->ID,object,1))continue;
   bool match=types->size()==0;
   for(std::uint32_t j=0;!match&&j<types->size();++j) {auto* base=types->First;auto* effective=GameObject_Get_Effective_Type_OV(object);match=base[j]==effective;}
   if(match) {const float dy=object->Position[1]-y;const float dx=object->Position[0]-x;const double squared=double(dx*dx+dy*dy);if(squared<*distance){*distance=squared;found=object;}}
  }
 }
 if(have_players&&*distance!=missing) {
  *distance=foundation::Square_Root_Double(*distance);
  if(widget->Reference)*distance-=double(GameObject_Get_Bounds_Radius_OV(widget->Reference));
  *distance-=double(GameObject_Get_Bounds_Radius_OV(found));
 }
 return true;
}
REIMPL_REPLACE(0x14072d000,leaf::Find_Nearest_Matching_Distance_UD);
}

// Native planet evaluator callback ABI adapters.
namespace engine::ai {
bool Planet_Callback_65c280(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Enemy_Faction_UD(self,context,const_cast<double*>(output)))!=0;}
}
