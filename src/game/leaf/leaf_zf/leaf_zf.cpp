#include "game/leaf/leaf_on/leaf_api_on.hpp"
#include <array>
#include "game/saves/damage_tick.hpp"
#include "game/render/shadow_bounds.hpp"
#include <stdexcept>
#include "game/leaf/leaf_t/leaf_api_t.hpp"
#include "game/pathfinding/space_pathfinder.hpp"
#include "game/leaf/leaf_kg/leaf_api_kg.hpp"
#include "game/camera/sample_cache.hpp"
#include "game/lua/script/wrapped_object_value.hpp"
#include "game/leaf/leaf_l/keyed_lookup.hpp"
#include "game/lua/script/binding_names.hpp"
#include "game/leaf/leaf_o/leaf_api_o.hpp"
#include "game/statics/static_templates.hpp"
#include "game/gameobject/movement_layer.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include <windows.h>
#include "game/gameobject/type_dependencies.hpp"
#include "game/lua/script/callback_names.hpp"
#include "game/gameobject/definition_scale.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/foundation/hardpoint_database.hpp"
#include "game/audio/music_database.hpp"
#include "game/config/game_constants.hpp"
#include "game/simulation/random_state.hpp"
#include "game/lua/script/script_lifetime.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/render/shadow_materials.hpp"
#include "game/render/particle_geometry.hpp"
#include "game/render/particle_render_task.hpp"
#include "game/render/renderable.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/render_features.hpp"
#include "game/render/model_access.hpp"
#include "game/localization/database.hpp"
#include "game/players/registry_access.hpp"
#include "leaf_api_zf.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_yw/leaf_api_yw.hpp"
#include "game/leaf/leaf_yv/leaf_api_yv.hpp"
#include "game/leaf/leaf_yy/leaf_api_yy.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_yd/leaf_api_yd.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_be/leaf_api_be.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/lua/script/lua_script.hpp"
#include <cstddef>
#include "game/collision/collision_common.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"

namespace {
// Local layouts from the loads/stores in the assigned routines; original names unknown.
struct Story_ZF {
    std::uint8_t Pad00[0x20]; void* Head;
    std::uint8_t Pad28[0x5e8]; void* Script;
    std::uint8_t Pad618[0x48]; std::uint8_t Enabled;
};
static_assert(offsetof(Story_ZF,Head)==0x20);
static_assert(offsetof(Story_ZF,Script)==0x610);
static_assert(offsetof(Story_ZF,Enabled)==0x660);
struct Story_Node_ZF { Story_Node_ZF* Next; void* Prev; std::uint64_t Key; Story_ZF* Story; };
static_assert(offsetof(Story_Node_ZF,Next)==0);
static_assert(offsetof(Story_Node_ZF,Story)==0x18);
struct Story_Manager_ZF { std::uint8_t Pad00[0x68]; Story_Node_ZF* Head; };
static_assert(offsetof(Story_Manager_ZF,Head)==0x68);
struct Scoring_Manager_ZF { std::uint8_t Pad00[0x10]; void* Script; };
static_assert(offsetof(Scoring_Manager_ZF,Script)==0x10);
struct Scoring_Object_ZF {
    std::uint8_t Pad00[0x50]; std::uint32_t Id;
    std::uint8_t Pad54[0x2dc]; std::int8_t Owner;
};
static_assert(offsetof(Scoring_Object_ZF,Id)==0x50);
static_assert(offsetof(Scoring_Object_ZF,Owner)==0x330);
struct Lua_Table_ZF { void* Vtable; std::uint64_t References; game_stl::Vector<void*> Values; };
static_assert(offsetof(Lua_Table_ZF,Values)==0x10);
struct Lua_String_ZF { void* Vtable; std::uint32_t References; std::uint32_t Padding; game_stl::String Text; };
static_assert(offsetof(Lua_String_ZF,References)==8);
static_assert(offsetof(Lua_String_ZF,Text)==0x10);
static_assert(sizeof(Lua_String_ZF)==0x30);
// Signature from call sites 14032849f, 14052f985/99a/9b7, 140487a0f/a24/a41,
// 140487a59/a7d/a9c/ac3/af7/b11 and 140488520/535/552/56a/5b5/5d4/5f6/634/64e:
// rcx is the Lua reference, other integer registers are scratch or volatile after calls.
void Retain_ZF(void* value) { using Fn=void(*)(void*); (*static_cast<Fn**>(value))[0](value); }
void Release_ZF(void* value) { if(value) { using Fn=void(*)(void*); (*static_cast<Fn**>(value))[1](value); } }
void Insert_Lua_Value_ZF(Lua_Table_ZF* table, void* value) {
    if(table->Values.Last==table->Values.End) leaf::Insert_Ref_Vector_TB(&table->Values,table->Values.Last,&value);
    else { *table->Values.Last=value; if(value) Retain_ZF(value); ++table->Values.Last; }
}
Lua_Table_ZF* First_Lua_Value_ZF(void* value) {
    if(!value) return nullptr;
    auto* table=reinterpret_cast<Lua_Table_ZF*>(luascript::Alloc_Lua_Table());
    Retain_ZF(value); Insert_Lua_Value_ZF(table,value); Release_ZF(value);
    if(table) Retain_ZF(table);
    return table;
}
void Send_Lua_Event_ZF(void* script, const char* name, Lua_Table_ZF*& table) {
    void* result;
    leaf::Invoke_Named_Callback_YW(script,&result,name,table,0); Release_ZF(result);
    leaf::Queue_Sole_Reference_UQ(&table,0,0,0); Release_ZF(table);
}
struct Weather_Values_ZF { float Duration; float Exposure; float Fog; float Unknown0c; float Amount; };
static_assert(offsetof(Weather_Values_ZF,Exposure)==4);
static_assert(offsetof(Weather_Values_ZF,Fog)==8);
static_assert(offsetof(Weather_Values_ZF,Amount)==0x10);
struct Particle_Holder_ZF { std::uint8_t Pad00[0xd0]; void* Particles; };
static_assert(offsetof(Particle_Holder_ZF,Particles)==0xd0);
struct Weather_ZF {
    std::uint8_t Pad00[0x428]; Weather_Values_ZF* Values;
    std::uint8_t Pad430[0x10]; Particle_Holder_ZF* Holder;
    std::uint8_t Pad448[4]; std::uint8_t RegistryValue[0x34]; void* Scene;
};
static_assert(offsetof(Weather_ZF,Values)==0x428);
static_assert(offsetof(Weather_ZF,Holder)==0x440);
static_assert(offsetof(Weather_ZF,RegistryValue)==0x44c);
static_assert(offsetof(Weather_ZF,Scene)==0x480);
}
namespace leaf {
// Single tail jump; signature fixed by the recovered target's public declaration.
void Forward_Create_Fogged_Model_ZF(void* self,void* object) { Create_Fogged_Model_YV(self,object); }
REIMPL_REPLACE(0x1404eace0,leaf::Forward_Create_Fogged_Model_ZF);
void Story_Handle_Esc_ZF(void* self) {
    auto* owner=static_cast<Story_Manager_ZF*>(self);
    for(auto* node=owner->Head->Next;node!=owner->Head;node=node->Next) {
        auto* story=node->Story;
        if(story->Enabled && story->Script) {
            void* result;
            Invoke_Named_Callback_YW(story->Script,&result,reimpl::at<const char>(0x14085dde0),nullptr,0);
            Release_ZF(result);
        }
    }
}
REIMPL_REPLACE(0x140328440,leaf::Story_Handle_Esc_ZF);
void Story_Event_Trigger_ZF(void* self,const void* text) {
    auto* owner=static_cast<Story_ZF*>(self);
    if(!owner->Script) return;
    auto* value=static_cast<Lua_String_ZF*>(game_stl::Game_New(0x30));
    Lua_Table_ZF* table=nullptr;
    if(value) {
        value->References=0; engine::lua::Initialize_String_Header(value);
        Copy_String_Construct(&value->Text,text); table=First_Lua_Value_ZF(value);
    }
    Send_Lua_Event_ZF(owner->Script,"Story_Event_Trigger",table);
}
REIMPL_REPLACE(0x14052f920,leaf::Story_Event_Trigger_ZF);
void Galactic_Neutralized_Event_ZF(void* self,void* type,void* object) {
    if(!type || !object) return;
    auto* owner=static_cast<Scoring_Manager_ZF*>(self);
    auto* table=First_Lua_Value_ZF(Create_Type_Wrapper_YD(type,owner->Script));
    void* value=Wrap_Game_Object_RP(object,owner->Script,1);
    if(value) Retain_ZF(value);
    Insert_Lua_Value_ZF(table,value); Release_ZF(value);
    Send_Lua_Event_ZF(owner->Script,reimpl::at<const char>(0x1408748e0),table);
}
REIMPL_REPLACE(0x1404879b0,leaf::Galactic_Neutralized_Event_ZF);
void Tactical_Unit_Destroyed_Event_ZF(void* self,void* object) {
    auto* owner=static_cast<Scoring_Manager_ZF*>(self);
    auto* unit=static_cast<Scoring_Object_ZF*>(object);
    reimpl::original<void(*)(std::uint32_t,const char*,...)>(0x14027d370)(8,"%s -- OID: %d\n","TheGameScoringManagerClass::Send_Tactical_Unit_Destroyed_Signal",unit->Id);
    auto* table=First_Lua_Value_ZF(Wrap_Game_Object_RP(object,owner->Script,1));
    void* player=unit->Owner==-1 ? collision::Find_Flagged_Owner(::players::Primary_Field<void>()) : collision::Find_Owner_By_Index(::players::Primary_Field<void>(),unit->Owner);
    if(player) { void* value=Get_Player_Result_QQ(player,owner->Script); if(value) Retain_ZF(value); Insert_Lua_Value_ZF(table,value); Release_ZF(value); }
    Send_Lua_Event_ZF(owner->Script,"Tactical_Unit_Destroyed_Event",table);
}
REIMPL_REPLACE(0x1404884b0,leaf::Tactical_Unit_Destroyed_Event_ZF);
void* Create_Localized_Text_ZF(void* self,const char* key,void* output,std::uint8_t kind,const float* color,std::uint8_t trailing,std::int32_t x,std::int32_t tag,std::uint8_t adjust,std::uint32_t width) {
    if(!key) return nullptr;
    game_stl::WString text;
    text.Pointer=nullptr; text.Size=0; text.Capacity=7;
    Find_Or_Add_Narrow_Localization_UR(localization::Master_As<void>(),key,&text);
    void* widget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(kind*4+0x1e0));
    void* result=Create_Wrapped_Text_YY(self,widget,&text,output,color,trailing,x,tag,adjust,width);
    if(text.Capacity>=8) game_stl::Deallocate_Bytes(text.Pointer,(text.Capacity+1)*2);
    return result;
}
REIMPL_REPLACE(0x1402dfc00,leaf::Create_Localized_Text_ZF);
void Apply_Weather_Values_ZF(void* self) {
    auto* weather=static_cast<Weather_ZF*>(self); if(!weather->Values) return;
    float amount=weather->Values->Amount;
    Set_Registry_Value_And_Scaled(&weather->RegistryValue,foundation::random_range(engine::simulation::Random_State_Field<std::uint32_t>(),amount*0.3f,amount));
    RtsScene_Set_Exposure(weather->Scene,weather->Values->Exposure,-1);
    if(RtsScene_Get_Fog_Enabled(weather->Scene,-1)&0xff) RtsScene_Set_Fog_Blend(weather->Scene,weather->Values->Fog,-1);
    if(weather->Holder) Set_Particle_Transition_YV(weather->Holder->Particles,0,&weather->Values->Duration,0.0f);
}
REIMPL_REPLACE(0x140468980,leaf::Apply_Weather_Values_ZF);
}

#include "game/chunk/chunk_writer.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/leaf/leaf_my/leaf_api_my.hpp"
#include "game/leaf/leaf_lr/leaf_api_lr.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/leaf/leaf_rm/leaf_api_rm.hpp"
namespace {
// Records serialized by GameObjectClass::Save (0x1403a5ad0).
struct Saved_Component_ZF { std::uint8_t Pad00[0x18]; std::uint64_t Identity; std::uint8_t Pad20[0x10]; std::uint32_t Kind; std::uint32_t Pad34; std::uint32_t Id; std::uint32_t Flags; };
static_assert(offsetof(Saved_Component_ZF,Identity)==0x18);
static_assert(offsetof(Saved_Component_ZF,Kind)==0x30);
static_assert(offsetof(Saved_Component_ZF,Id)==0x38);
static_assert(offsetof(Saved_Component_ZF,Flags)==0x3c);
struct Component_Save_Record_ZF { std::uint32_t Id,Kind,Flags,Padding; void* Identity; };
static_assert(sizeof(Component_Save_Record_ZF)==0x18);
static_assert(offsetof(Component_Save_Record_ZF,Id)==0);
static_assert(offsetof(Component_Save_Record_ZF,Kind)==4);
static_assert(offsetof(Component_Save_Record_ZF,Flags)==8);
static_assert(offsetof(Component_Save_Record_ZF,Identity)==0x10);
struct Saved_Modifier_ZF { std::uint32_t Kind,Value,Id,Flags,Extra,Padding; game_stl::String Name; };
static_assert(sizeof(Saved_Modifier_ZF)==0x38);
static_assert(offsetof(Saved_Modifier_ZF,Kind)==0);
static_assert(offsetof(Saved_Modifier_ZF,Value)==4);
static_assert(offsetof(Saved_Modifier_ZF,Id)==8);
static_assert(offsetof(Saved_Modifier_ZF,Flags)==0xc);
static_assert(offsetof(Saved_Modifier_ZF,Extra)==0x10);
static_assert(offsetof(Saved_Modifier_ZF,Name)==0x18);
struct Saved_Type_ZF { std::uint8_t Pad00[0x11c]; std::uint32_t Id; };
static_assert(offsetof(Saved_Type_ZF,Id)==0x11c);
struct Saved_Mode_Type_ZF { std::uint8_t Pad00[0x20]; std::uint32_t Id; };
static_assert(offsetof(Saved_Mode_Type_ZF,Id)==0x20);
struct Saved_Mode_ZF { std::uint8_t Pad00[0x20]; Saved_Mode_Type_ZF* Type; };
static_assert(offsetof(Saved_Mode_ZF,Type)==0x20);
struct Saved_Mode_List_ZF { std::uint8_t Pad00[8]; Saved_Mode_ZF** Data; std::int32_t Count; };
static_assert(offsetof(Saved_Mode_List_ZF,Data)==8);
static_assert(offsetof(Saved_Mode_List_ZF,Count)==0x10);
struct Script_Name_ZF { std::uint8_t Pad00[0x68]; game_stl::String Name; };
static_assert(offsetof(Script_Name_ZF,Name)==0x68);
struct Saved_Ability_ZF { std::uint64_t Words[2]; };
static_assert(sizeof(Saved_Ability_ZF)==0x10);
struct Saved_Object_ZF {
    void* Vtable;
    std::uint8_t Pad8[0x48];
    std::uint32_t ObjectId;
    std::uint32_t OwnerId;
    std::uint32_t PlayerId;
    float Speed;
    game_stl::Vector<Saved_Modifier_ZF> Modifiers;
    float Position[3];
    float Orientation[3];
    float Velocity[3];
    float Rotation[3];
    std::uint8_t Pada8[0x1d0];
    Saved_Component_ZF** Components;
    std::uint8_t Pad280[0x8];
    std::int8_t ComponentCount;
    std::uint8_t Pad289[0xf];
    Saved_Type_ZF* Type;
    void* Model;
    std::uint8_t Pad2a8[0x8];
    std::uint64_t SavedHandle;
    std::uint8_t Pad2b8[0x10];
    std::uint32_t State;
    std::uint8_t Pad2cc[0x4];
    Saved_Mode_List_ZF* Modes;
    Script_Name_ZF* Script;
    std::uint64_t SavedPointer;
    std::uint8_t Pad2e8[0x8];
    std::uint32_t SavedFlags;
    std::uint8_t Pad2f4[0xc];
    std::uint32_t Value2b;
    std::int32_t LastDamageTick;
    std::uint8_t Pad308[0x18];
    std::uint32_t Value27;
    std::uint32_t Value37;
    std::uint32_t Value36;
    std::uint32_t Value3b;
    std::uint8_t Flag22;
    std::uint8_t Flag32;
    std::uint8_t Pad332[0x4a];
    std::int8_t ComponentSlot;
    std::uint8_t Pad37d[0x1f];
    std::uint8_t Flag0b;
    std::uint8_t Flag2a;
    std::uint8_t Pad39e[0x1];
    std::uint8_t Flag07;
    std::uint8_t Flag08;
    std::uint8_t Flag26;
    std::uint8_t Flag2d;
    std::uint8_t Flag39;
    std::uint8_t Flag34;
    std::uint8_t Pad3a5[0x1];
    std::uint8_t Flag2c;
    std::uint8_t Flag1e;
    std::uint32_t Value21;
    std::uint8_t Flag14;
    std::uint8_t Pad3ad[0x3];
    std::uint32_t Value33;
    std::uint8_t Flag20;
    std::uint8_t Pad3b5[0x13];
    std::uint8_t Flag28;
    std::uint8_t Pad3c9[0x2];
    std::uint8_t Flag29;
    std::uint8_t Flag35;
    std::uint8_t Pad3cd[0x3];
    Saved_Ability_ZF Abilities[0x4d];
};
static_assert(offsetof(Saved_Object_ZF,Vtable)==0x0);
static_assert(offsetof(Saved_Object_ZF,ObjectId)==0x50);
static_assert(offsetof(Saved_Object_ZF,OwnerId)==0x54);
static_assert(offsetof(Saved_Object_ZF,PlayerId)==0x58);
static_assert(offsetof(Saved_Object_ZF,Speed)==0x5c);
static_assert(offsetof(Saved_Object_ZF,Modifiers)==0x60);
static_assert(offsetof(Saved_Object_ZF,Position)==0x78);
static_assert(offsetof(Saved_Object_ZF,Orientation)==0x84);
static_assert(offsetof(Saved_Object_ZF,Velocity)==0x90);
static_assert(offsetof(Saved_Object_ZF,Rotation)==0x9c);
static_assert(offsetof(Saved_Object_ZF,Components)==0x278);
static_assert(offsetof(Saved_Object_ZF,ComponentCount)==0x288);
static_assert(offsetof(Saved_Object_ZF,Type)==0x298);
static_assert(offsetof(Saved_Object_ZF,Model)==0x2a0);
static_assert(offsetof(Saved_Object_ZF,SavedHandle)==0x2b0);
static_assert(offsetof(Saved_Object_ZF,State)==0x2c8);
static_assert(offsetof(Saved_Object_ZF,Modes)==0x2d0);
static_assert(offsetof(Saved_Object_ZF,Script)==0x2d8);
static_assert(offsetof(Saved_Object_ZF,SavedPointer)==0x2e0);
static_assert(offsetof(Saved_Object_ZF,SavedFlags)==0x2f0);
static_assert(offsetof(Saved_Object_ZF,Value2b)==0x300);
static_assert(offsetof(Saved_Object_ZF,LastDamageTick)==0x304);
static_assert(offsetof(Saved_Object_ZF,Value27)==0x320);
static_assert(offsetof(Saved_Object_ZF,Value37)==0x324);
static_assert(offsetof(Saved_Object_ZF,Value36)==0x328);
static_assert(offsetof(Saved_Object_ZF,Value3b)==0x32c);
static_assert(offsetof(Saved_Object_ZF,Flag22)==0x330);
static_assert(offsetof(Saved_Object_ZF,Flag32)==0x331);
static_assert(offsetof(Saved_Object_ZF,ComponentSlot)==0x37c);
static_assert(offsetof(Saved_Object_ZF,Flag0b)==0x39c);
static_assert(offsetof(Saved_Object_ZF,Flag2a)==0x39d);
static_assert(offsetof(Saved_Object_ZF,Flag07)==0x39f);
static_assert(offsetof(Saved_Object_ZF,Flag08)==0x3a0);
static_assert(offsetof(Saved_Object_ZF,Flag26)==0x3a1);
static_assert(offsetof(Saved_Object_ZF,Flag2d)==0x3a2);
static_assert(offsetof(Saved_Object_ZF,Flag39)==0x3a3);
static_assert(offsetof(Saved_Object_ZF,Flag34)==0x3a4);
static_assert(offsetof(Saved_Object_ZF,Flag2c)==0x3a6);
static_assert(offsetof(Saved_Object_ZF,Flag1e)==0x3a7);
static_assert(offsetof(Saved_Object_ZF,Flag14)==0x3ac);
static_assert(offsetof(Saved_Object_ZF,Flag20)==0x3b4);
static_assert(offsetof(Saved_Object_ZF,Flag28)==0x3c8);
static_assert(offsetof(Saved_Object_ZF,Flag29)==0x3cb);
static_assert(offsetof(Saved_Object_ZF,Flag35)==0x3cc);
static_assert(offsetof(Saved_Object_ZF,Value21)==0x3a8);
static_assert(offsetof(Saved_Object_ZF,Value33)==0x3b0);
static_assert(offsetof(Saved_Object_ZF,Abilities)==0x3d0);

void Write_Micro_ZF(ChunkWriterClass* writer,std::uint8_t id,const void* data,std::int32_t bytes,std::uint8_t& result) {
    result &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(id)); result &= static_cast<std::uint8_t>(writer->Write(data,bytes,nullptr)); result &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
}
void Write_String_Micro_ZF(ChunkWriterClass* writer,std::uint8_t id,const char* text,std::uint8_t& result) {
    result &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(id)); result &= static_cast<std::uint8_t>(writer->Write_String(text,nullptr)); result &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
}
}
namespace leaf {
std::uint32_t Save_Game_Object_ZF(void* self,void* output,std::uint8_t component_only,std::uint8_t omit_script) {
    auto* object=static_cast<Saved_Object_ZF*>(self); auto* writer=static_cast<ChunkWriterClass*>(output);
    // The recovered component index is signed8; keep scratch local to this save.
    if(object->ComponentCount<0||object->ComponentCount>128)throw std::runtime_error("Invalid component count while saving game object");
    std::array<Component_Save_Record_ZF,128> records{};
    std::int32_t component_count=0;
    auto save_component=[&](Saved_Component_ZF* component,std::int32_t index) {
        records[index].Id=component->Id; records[index].Kind=component->Kind;
        records[index].Flags=component->Flags; records[index].Identity=&component->Identity;
        foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(&component->Identity));
    };
    if(!component_only) {
        component_count=object->ComponentCount;
        for(std::int32_t i=0;i<object->ComponentCount;++i) { auto* component=object->Components[static_cast<std::int8_t>(i)]; if(!component)throw std::runtime_error("Missing component in dense game-object save list");save_component(component,i); }
    } else if(object->ComponentSlot!=-1) {
        // Signature from call site 1403a5b8b: rcx object, edx slot 0x4a; r8/r9 remain entry parameters.
        using Fn=Saved_Component_ZF*(*)(void*,std::uint32_t,std::uint8_t,std::uint8_t);
        auto* component=(*static_cast<Fn**>(self))[2](self,0x4a,component_only,omit_script);
        if(component) { component_count=1; save_component(component,0); }
    }
    std::uint32_t type_id=object->Type->Id;
    float speed=object->Speed/Get_Modified_Speed_RJ(object->Type,self);
    std::uint8_t result=static_cast<std::uint8_t>(writer->Begin_Chunk(0x4b0)&1);
    Write_Micro_ZF(writer,0x2,&object->PlayerId,4,result);
    Write_Micro_ZF(writer,0x0,&object->ObjectId,4,result);
    Write_Micro_ZF(writer,0x1,&type_id,4,result);
    Write_Micro_ZF(writer,0x3,&speed,4,result);
    Write_Micro_ZF(writer,0x4,&object->Position,12,result);
    Write_Micro_ZF(writer,0x5,&object->Orientation,12,result);
    Write_Micro_ZF(writer,0x12,&object->Velocity,12,result);
    Write_Micro_ZF(writer,0x15,&object->Rotation,12,result);
    Write_Micro_ZF(writer,0xb,&object->Flag0b,1,result);
    Write_Micro_ZF(writer,0xc,&object->State,4,result);
    Write_Micro_ZF(writer,0xf,&object->OwnerId,4,result);
    Write_Micro_ZF(writer,0x22,&object->Flag22,1,result);
    Write_Micro_ZF(writer,0x14,&object->Flag14,1,result);
    Write_Micro_ZF(writer,0x28,&object->Flag28,1,result);
    Write_Micro_ZF(writer,0x29,&object->Flag29,1,result);
    Write_Micro_ZF(writer,0x2b,&object->Value2b,4,result);
    Write_Micro_ZF(writer,0x6,&object->SavedHandle,8,result);
    Write_Micro_ZF(writer,0x9,&component_count,4,result);
    Write_Micro_ZF(writer,0x2a,&object->Flag2a,1,result);
    Write_Micro_ZF(writer,0x32,&object->Flag32,1,result);
    Write_Micro_ZF(writer,0x33,&object->Value33,4,result);
    Write_Micro_ZF(writer,0x34,&object->Flag34,1,result);
    Write_Micro_ZF(writer,0x35,&object->Flag35,1,result);
    Write_Micro_ZF(writer,0x36,&object->Value36,4,result);
    Write_Micro_ZF(writer,0x37,&object->Value37,4,result);
    Write_Micro_ZF(writer,0x3b,&object->Value3b,4,result);
    if(!component_only) {
        Write_Micro_ZF(writer,0x7,&object->Flag07,1,result);
        Write_Micro_ZF(writer,0x8,&object->Flag08,1,result);
        Write_Micro_ZF(writer,0x26,&object->Flag26,1,result);
        Write_Micro_ZF(writer,0x2d,&object->Flag2d,1,result);
        Write_Micro_ZF(writer,0x39,&object->Flag39,1,result);
        Write_Micro_ZF(writer,0x1e,&object->Flag1e,1,result);
        Write_Micro_ZF(writer,0x2c,&object->Flag2c,1,result);
        Write_Micro_ZF(writer,0x20,&object->Flag20,1,result);
        Write_Micro_ZF(writer,0x21,&object->Value21,4,result);
        Write_Micro_ZF(writer,0x27,&object->Value27,4,result);
        Write_Micro_ZF(writer,0x16,&object->SavedPointer,8,result);
        Write_Micro_ZF(writer,0x17,&object->SavedFlags,4,result);
        if(!omit_script && object->LastDamageTick) {
            engine::saves::Damage_Tick_Record timing;
            timing.Object=object->ObjectId;
            timing.Tick=object->LastDamageTick;
            Write_Micro_ZF(writer,timing.Tag,&timing,sizeof timing,result);
        }
    }
    result &= static_cast<std::uint8_t>(writer->End_Chunk()); result &= static_cast<std::uint8_t>(writer->Begin_Chunk(0x4b9));
    for(std::uint32_t i=0;i<static_cast<std::uint64_t>(object->Modifiers.Last-object->Modifiers.First);++i) {
        Write_Micro_ZF(writer,0x30,&object->Modifiers.First[i].Id,4,result);
        Write_Micro_ZF(writer,0x2e,&object->Modifiers.First[i].Kind,4,result);
        Write_Micro_ZF(writer,0x2f,&object->Modifiers.First[i].Value,4,result);
        Write_Micro_ZF(writer,0x31,&object->Modifiers.First[i].Flags,4,result);
        // Re-read storage after each call, as the original does.
        Write_String_Micro_ZF(writer,0x38,object->Modifiers.First[i].Name.c_str(),result);
        Write_Micro_ZF(writer,0x3a,&object->Modifiers.First[i].Extra,4,result);
    }
    result &= static_cast<std::uint8_t>(writer->End_Chunk()); result &= static_cast<std::uint8_t>(writer->Begin_Chunk(0x4ba));
    for(auto& ability:object->Abilities) result &= static_cast<std::uint8_t>(Save_Ability_State_MY(&ability,output));
    result &= static_cast<std::uint8_t>(writer->End_Chunk());
    if(!component_only && object->Model) {
        result &= static_cast<std::uint8_t>(writer->Begin_Chunk(0x4bb));
        std::uint8_t saved=object->Model?Save_Field_Records_LR(object->Model,output):0;
        result &= static_cast<std::uint8_t>(writer->End_Chunk()); result &= saved;
    }
    if(component_count!=0) {
        result &= static_cast<std::uint8_t>(writer->Begin_Chunk(0x4b7));
        for(std::int32_t i=0;i<component_count;++i) {
            result &= static_cast<std::uint8_t>(writer->Begin_Chunk(0x4b8));
            Write_Micro_ZF(writer,0,&records[i].Id,4,result); Write_Micro_ZF(writer,1,&records[i].Kind,4,result);
            Write_Micro_ZF(writer,2,&records[i].Flags,4,result); Write_Micro_ZF(writer,3,&records[i].Identity,8,result);
            result &= static_cast<std::uint8_t>(writer->End_Chunk());
        }
        result &= static_cast<std::uint8_t>(writer->End_Chunk());
    }
    if(!component_only) {
        if(object->Script && !omit_script) {
            result &= static_cast<std::uint8_t>(writer->Begin_Chunk(0x4b6)); result &= static_cast<std::uint8_t>(writer->Write_String(object->Script->Name.c_str(),nullptr)); result &= static_cast<std::uint8_t>(writer->End_Chunk());
            result &= static_cast<std::uint8_t>(writer->Begin_Chunk(0x4b5)); result &= Save_Script_Threads_YV(object->Script,output); result &= static_cast<std::uint8_t>(writer->End_Chunk());
        }
        auto* modes=object->Modes;
        if(modes) for(std::int32_t i=0;i<modes->Count;++i) {
            auto* mode=modes->Data[i];
            if(mode) {
                result &= static_cast<std::uint8_t>(writer->Begin_Chunk(0x4b1)); result &= static_cast<std::uint8_t>(writer->Begin_Chunk(0x4b2));
                std::uint32_t id=mode->Type->Id; Write_Micro_ZF(writer,0,&id,4,result); result &= static_cast<std::uint8_t>(writer->End_Chunk());
                result &= static_cast<std::uint8_t>(writer->Begin_Chunk(0x4b3)); result &= static_cast<std::uint8_t>(Save_Mode_Value_RM(mode,output)); result &= static_cast<std::uint8_t>(writer->End_Chunk()); result &= static_cast<std::uint8_t>(writer->End_Chunk());
                modes=object->Modes;
            }
        }
    }
    return result;
}
REIMPL_REPLACE(0x1403a5ad0,leaf::Save_Game_Object_ZF);
}

#include "game/leaf/leaf_yz/leaf_api_yz.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
#include "game/collision/collision_common.hpp"
namespace {
struct Lua_Type_ZF { void* Name; Lua_Type_ZF* Parent; };
static_assert(offsetof(Lua_Type_ZF,Parent)==8);
struct Lua_Number_ZF { void* Vtable; std::uint32_t References; std::uint32_t Pad0c; double Value; };
static_assert(offsetof(Lua_Number_ZF,References)==8);
static_assert(offsetof(Lua_Number_ZF,Value)==0x10);
struct Script_Service_ZF { std::uint8_t Pad00[0x68]; game_stl::String Name; std::uint8_t Pad88[0x99]; std::uint8_t Finished; };
static_assert(offsetof(Script_Service_ZF,Name)==0x68);
static_assert(offsetof(Script_Service_ZF,Finished)==0x121);
struct Task_Plan_ZF { std::uint8_t Pad00[0x28]; game_stl::String Name; };
static_assert(offsetof(Task_Plan_ZF,Name)==0x28);
struct Task_Force_ZF { void* Vtable; std::uint8_t Pad08[0x58]; game_stl::Vector<void*> Units; std::uint8_t Pad78[0x70]; Task_Plan_ZF* Plan; };
static_assert(offsetof(Task_Force_ZF,Units)==0x60);
static_assert(offsetof(Task_Force_ZF,Plan)==0xe8);
struct Named_Object_Type_ZF { std::uint8_t Pad00[0xf8]; game_stl::String Name; };
static_assert(offsetof(Named_Object_Type_ZF,Name)==0xf8);
struct Typed_Object_ZF { std::uint8_t Pad00[0x298]; Named_Object_Type_ZF* Type; };
static_assert(offsetof(Typed_Object_ZF,Type)==0x298);
// Signature from call sites 14052f77e/7e1, 1405ff329: only rcx is defined;
// LuaValue slot 4 returns its runtime type descriptor.
bool Has_Lua_Type_ZF(void* value,std::uintptr_t type) {
    if(!value) return false;
    using Fn=Lua_Type_ZF*(*)(void*);
    for(auto* info=(*static_cast<Fn**>(value))[4](value);info;info=info->Parent) if((type==0x140a12370?info==engine::graphics::Hierarchy_Type<Lua_Type_ZF>():engine::lua::Type_Matches(info,type))) return true;
    return false;
}
Lua_Number_ZF* Find_Number_ZF(void* script,const char* name) {
    void* raw=leaf::Forward_Object58_Flag_Entry(script,const_cast<char*>(name),0);
    Lua_Number_ZF* result=nullptr;
    if(raw) { Retain_ZF(raw); if(Has_Lua_Type_ZF(raw,0x140a157c0)) { Retain_ZF(raw); result=static_cast<Lua_Number_ZF*>(raw); } Release_ZF(raw); }
    return result;
}
}
namespace leaf {
void Service_Story_Script_ZF(void* self) {
    auto* owner=static_cast<Story_ZF*>(self); if(!owner->Script) return;
    auto* rate=Find_Number_ZF(owner->Script,engine::lua::binding_names::ServiceRate);
    auto* last=Find_Number_ZF(owner->Script,engine::lua::binding_names::LastService);
    float now=static_cast<float>(static_cast<std::uint64_t>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()))/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    if(rate && (!last || static_cast<double>(now)-last->Value>rate->Value)) {
        Resume_Script_Threads_YZ(owner->Script);
        auto* script=static_cast<Script_Service_ZF*>(owner->Script);
        if(!script->Finished) {
            if(!last) { last=static_cast<Lua_Number_ZF*>(game_stl::Game_New(0x18)); if(last) { last->References=0; engine::lua::Initialize_Number_Header(last); Retain_ZF(last); } }
            last->Value=static_cast<double>(now);
            Forward_Object58_Two_Pointers_Entry(owner->Script,last,const_cast<char*>(engine::lua::binding_names::LastService));
        } else if(script) { Release_ZF(script); owner->Script=nullptr; }
    }
    Release_ZF(last); Release_ZF(rate);
}
REIMPL_REPLACE(0x14052f720,leaf::Service_Story_Script_ZF);
std::uint64_t Release_Task_Force_Unit_ZF(void* self,void* script,void* arguments) {
    auto* table=static_cast<Lua_Table_ZF*>(arguments); auto* force=static_cast<Task_Force_ZF*>(self);
    auto count=table->Values.Last-table->Values.First;
    if(count!=1) { Script_Error_VR(script,"TaskForceClass::Release_Unit -- invalid number of parameters.  Expected 1, got %d.",count); return 0; }
    void* value=*table->Values.First;
    if(!Has_Lua_Type_ZF(value,0x140a43b18)) { Script_Error_VR(script,"TaskForceClass::Release_Unit -- parameter 1 is not a game object (or else it's dead)."); return 0; }
    Retain_ZF(value);
    auto get_object=[&]() { return ::engine::lua::Wrapped_Object_Value<Typed_Object_ZF*>(value); };
    if(!get_object()) { Script_Error_VR(script,"TaskForceClass::Release_Unit -- parameter 1 is not a game object (or else it's dead)."); Release_ZF(value); return 0; }
    // Signature from call site 1405ff3a2, TaskForceClass slot 49: rcx force,
    // rdx object; r8/r9 are volatile after Get_Object. Only al is tested.
    using Remove=bool(*)(void*,void*);
    auto remove=(*static_cast<Remove**>(self))[49];
    if(!remove(self,get_object())) {
        const char* plan_name=force->Plan->Name.c_str();
        const char* type_name=get_object()->Type->Name.c_str();
        Lua_Warning_WA(script,"TaskForceClass::Release_Unit -- unit %s is not in taskforce %s.",type_name,plan_name);
    }
    if((reinterpret_cast<std::uintptr_t>(force->Units.Last)-reinterpret_cast<std::uintptr_t>(force->Units.First)&~std::uintptr_t{7})==0) Invoke_GUI_Command_YV(self,7,nullptr,0);
    Release_ZF(value); return 0;
}
REIMPL_REPLACE(0x1405ff2d0,leaf::Release_Task_Force_Unit_ZF);
}
namespace {
struct Story_Event_ZF { void* Vtable; std::uint8_t Pad08[0x10]; game_stl::String Name; std::uint32_t Id; };
static_assert(offsetof(Story_Event_ZF,Name)==0x18);
static_assert(offsetof(Story_Event_ZF,Id)==0x38);
struct Event_Node_ZF { Event_Node_ZF* Next; void* Prev; std::uint64_t Key; Story_Event_ZF* Event; };
static_assert(offsetof(Event_Node_ZF,Next)==0);
static_assert(offsetof(Event_Node_ZF,Key)==0x10);
static_assert(offsetof(Event_Node_ZF,Event)==0x18);
struct Story_Save_ZF { std::uint8_t Pad00[0x20]; Event_Node_ZF* Head; std::uint8_t Pad28[0x5e8]; Script_Service_ZF* Script; std::uint8_t Pad618[0x20]; Saved_Type_ZF* Type; std::uint8_t Pad640[0x20]; std::uint8_t Enabled; };
static_assert(offsetof(Story_Save_ZF,Head)==0x20);
static_assert(offsetof(Story_Save_ZF,Script)==0x610);
static_assert(offsetof(Story_Save_ZF,Type)==0x638);
static_assert(offsetof(Story_Save_ZF,Enabled)==0x660);
struct Story_Owner_ZF { std::uint8_t Pad00[0x4c]; std::uint32_t Id; };
static_assert(offsetof(Story_Owner_ZF,Id)==0x4c);
}
namespace leaf {
std::uint8_t Save_Story_ZF(void* self,void* output) {
    auto* story=static_cast<Story_Save_ZF*>(self); auto* writer=static_cast<ChunkWriterClass*>(output);
    auto owner_id=reinterpret_cast<Story_Owner_ZF*>(story->Type)->Id;
    std::uint64_t identity=reinterpret_cast<std::uint64_t>(self);
    std::uint8_t result=static_cast<std::uint8_t>(writer->Begin_Chunk(0xb)&1);
    Write_Micro_ZF(writer,0xc,&identity,8,result); foundation::note_saved_identity(identity);
    Write_Micro_ZF(writer,0xd,&story->Enabled,1,result); Write_Micro_ZF(writer,0xe,&owner_id,4,result);
    result &= static_cast<std::uint8_t>(writer->End_Chunk());
    for(auto* node=story->Head->Next;node!=story->Head;node=node->Next) if(node->Event) {
        result &= static_cast<std::uint8_t>(writer->Begin_Chunk(0xf));
        Write_String_Micro_ZF(writer,0x10,node->Event->Name.c_str(),result);
        // Original reuses the low dword of its identity home slot.
        identity=(identity&0xffffffff00000000ull)|node->Event->Id;
        Write_Micro_ZF(writer,0x2f,&identity,4,result); result &= static_cast<std::uint8_t>(writer->End_Chunk());
        result &= static_cast<std::uint8_t>(writer->Begin_Chunk(0x11));
        // Signature from call site 14052ffd8: rcx event, rdx writer, al accumulated.
        using Fn=std::uint8_t(*)(void*,void*); result &= (*reinterpret_cast<Fn**>(node->Event))[9](node->Event,output);
        result &= static_cast<std::uint8_t>(writer->End_Chunk());
    }
    if(story->Script) {
        result &= static_cast<std::uint8_t>(writer->Begin_Chunk(0x1d)); result &= static_cast<std::uint8_t>(writer->Write_String(story->Script->Name.c_str(),nullptr)); result &= static_cast<std::uint8_t>(writer->End_Chunk());
        result &= static_cast<std::uint8_t>(writer->Begin_Chunk(0x1e)); result &= Save_Script_Threads_YV(story->Script,output); result &= static_cast<std::uint8_t>(writer->End_Chunk());
    }
    if(reinterpret_cast<std::uintptr_t>(self)+0x18==0 || !output) return 0;
    std::uint8_t map_result=static_cast<std::uint8_t>(writer->Begin_Chunk(0x12)&1);
    for(auto* node=story->Head->Next;node!=story->Head;node=node->Next) {
        std::uint8_t item=static_cast<std::uint8_t>(writer->Begin_Chunk(0)&1);
        Write_Micro_ZF(writer,1,&node->Key,4,item); Write_Micro_ZF(writer,2,&node->Event,8,item);
        item &= static_cast<std::uint8_t>(writer->End_Chunk()); map_result &= item;
    }
    map_result &= static_cast<std::uint8_t>(writer->End_Chunk()); return result&map_result;
}
REIMPL_REPLACE(0x14052fe20,leaf::Save_Story_ZF);
}

#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_yp/leaf_api_yp.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_nc/leaf_api_nc.hpp"
#include "game/leaf/leaf_yx/leaf_api_yx.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_uk/leaf_api_uk.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include <cmath>
namespace {
struct Query_ZF {
    float Width,Height,Cosine,Sine,X,Y,EndX,EndY,StartFrame,EndFrame;
    std::uint32_t Id,OtherId; std::uint64_t Unknown30; std::int32_t Layer; std::uint32_t Pad3c;
    game_stl::Vector<std::uint32_t>* Output; std::uint8_t Tail[8];
};
static_assert(offsetof(Query_ZF,Width)==0x0);
static_assert(offsetof(Query_ZF,Height)==0x4);
static_assert(offsetof(Query_ZF,Cosine)==0x8);
static_assert(offsetof(Query_ZF,Sine)==0xc);
static_assert(offsetof(Query_ZF,X)==0x10);
static_assert(offsetof(Query_ZF,Y)==0x14);
static_assert(offsetof(Query_ZF,EndX)==0x18);
static_assert(offsetof(Query_ZF,EndY)==0x1c);
static_assert(offsetof(Query_ZF,StartFrame)==0x20);
static_assert(offsetof(Query_ZF,EndFrame)==0x24);
static_assert(offsetof(Query_ZF,Layer)==0x38);
static_assert(offsetof(Query_ZF,Output)==0x40);
static_assert(sizeof(Query_ZF)==0x50);
struct Mode_ZF { void* Vtable; std::uint8_t Pad08[0x10]; void* Objects; };
static_assert(offsetof(Mode_ZF,Objects)==0x18);
// Signatures from call sites 14063b675 and 14063b7de: mode receiver rcx;
// slot 71 returns pointer, slot 28 returns eax mode. Entry arguments at the
// first call are rdx start, r8 end, xmm3 height and remain defined there.
void* Mode_Query_ZF(Mode_ZF* mode,const float* start,const float* end,float height) {
    using Fn=void*(*)(void*,const float*,const float*,float); return (*reinterpret_cast<Fn**>(mode))[71](mode,start,end,height);
}
std::uint32_t Mode_Kind_ZF(Mode_ZF* mode) {
    if(!mode) return *engine::modes::Manager_Field<std::uint32_t,0x1c>();
    using Fn=std::uint32_t(*)(void*); return (*reinterpret_cast<Fn**>(mode))[28](mode);
}
struct Height_Owner_ZF { std::uint8_t Pad00[0x28]; void* Object; };
static_assert(offsetof(Height_Owner_ZF,Object)==0x28);
struct Height_Type_ZF { std::uint8_t Pad00[0x658]; float Scale; };
static_assert(offsetof(Height_Type_ZF,Scale)==0x658);
struct Height_Object_ZF { std::uint8_t Pad00[0x80]; float Z; std::uint8_t Pad84[0x214]; Height_Type_ZF* Type; };
static_assert(offsetof(Height_Object_ZF,Z)==0x80);
static_assert(offsetof(Height_Object_ZF,Type)==0x298);
struct Bounds_ZF { float Minimum[3]; float Maximum[3]; };
static_assert(offsetof(Bounds_ZF,Minimum)==0);
static_assert(offsetof(Bounds_ZF,Maximum)==0xc);
}
namespace leaf {
float Query_Path_Height_ZF(void* self,const float* start,const float* end,float height) {
    auto* mode=*engine::modes::Manager_Field<Mode_ZF*,0x38>();
    void* manager=Mode_Query_ZF(mode,start,end,height);
    if(!manager || !(manager=::leaf::Find_Element_By_Key_Int_20_Entry(manager,4))) return height;
    game_stl::Vector<std::uint32_t> ids{}; Query_ZF query;
    leaf_h::Init_Sentinel_Record(reinterpret_cast<leaf_h::SentinelRecord*>(&query));
    query.EndX=end[0]; query.Y=start[1]; query.EndY=end[1]; query.X=start[0];
    query.Cosine=query.EndX-query.X; query.Sine=query.EndY-query.Y;
    float length=std::sqrt(query.Cosine*query.Cosine+query.Sine*query.Sine);
    if(length!=0.0f) { query.Cosine=static_cast<float>(static_cast<double>(query.Cosine)/static_cast<double>(length)); query.Sine=static_cast<float>(static_cast<double>(query.Sine)/static_cast<double>(length)); }
    query.StartFrame=static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>()); query.EndFrame=query.StartFrame;
    collision::Collision_Object_Dimensions(static_cast<Height_Owner_ZF*>(self)->Object,&query.Width,&query.Height);
    query.Output=&ids; Query_Swept_Ellipse_YW(manager,&query);
    for(std::uint32_t i=0;i<static_cast<std::uint64_t>(ids.Last-ids.First);++i) {
        auto* object=static_cast<Height_Object_ZF*>(collision::Find_Object_By_Id((*engine::modes::Manager_Field<Mode_ZF*,0x38>())->Objects,ids.First[i]));
        if(!object || !object->Type) continue;
        void* model=Get_Type_Model_YP(object->Type,static_cast<std::int32_t>(Mode_Kind_ZF(*engine::modes::Manager_Field<Mode_ZF*,0x38>())),nullptr);
        if(model) {
            Bounds_ZF bounds;
            // Signature from call site 14063b803: rcx model, rdx output;
            // r8 is vtable scratch. Slot 11 writes two Vector3 bounds.
            using Fn=void(*)(void*,Bounds_ZF*); (*static_cast<Fn**>(model))[11](model,&bounds);
            float candidate=(bounds.Minimum[2]+bounds.Maximum[2])*object->Type->Scale+object->Z;
            if(!(height>candidate)) height=candidate;
        }
    }
    if(ids.First) game_stl::Deallocate_Bytes(ids.First,(reinterpret_cast<std::uintptr_t>(ids.End)-reinterpret_cast<std::uintptr_t>(ids.First))&~std::uintptr_t{3});
    return height;
}
REIMPL_REPLACE(0x14063b640,leaf::Query_Path_Height_ZF);
}
namespace {
struct Terrain_Type_ZF { std::uint8_t Pad00[0xda]; std::uint8_t Enabled; std::uint8_t PadDb[0x1a95]; std::uint8_t Paint; std::uint8_t Pad1b71[3]; float Radius; };
static_assert(offsetof(Terrain_Type_ZF,Enabled)==0xda);
static_assert(offsetof(Terrain_Type_ZF,Paint)==0x1b70);
static_assert(offsetof(Terrain_Type_ZF,Radius)==0x1b74);
struct Terrain_Services_ZF { std::uint8_t Pad00[0x338]; void* Terrain; };
static_assert(offsetof(Terrain_Services_ZF,Terrain)==0x338);
struct Terrain_Registry_ZF { std::uint8_t Pad00[0x20]; Terrain_Services_ZF* Services; };
static_assert(offsetof(Terrain_Registry_ZF,Services)==0x20);
struct Terrain_Object_ZF { std::uint8_t Pad00[0x58]; std::int32_t Owner; std::uint8_t Pad5c[0x1c]; float Position[3]; std::uint8_t Pad84[8]; float Heading; std::uint8_t Pad90[0x208]; Terrain_Type_ZF* Type; std::uint8_t Pad2a0[0x18]; Terrain_Registry_ZF* Registry; };
static_assert(offsetof(Terrain_Object_ZF,Owner)==0x58);
static_assert(offsetof(Terrain_Object_ZF,Position)==0x78);
static_assert(offsetof(Terrain_Object_ZF,Heading)==0x8c);
static_assert(offsetof(Terrain_Object_ZF,Type)==0x298);
static_assert(offsetof(Terrain_Object_ZF,Registry)==0x2b8);
struct Object_List_ZF { void* Vtable; Terrain_Object_ZF** Data; std::int32_t Count; };
static_assert(offsetof(Object_List_ZF,Data)==8);
static_assert(offsetof(Object_List_ZF,Count)==0x10);
}
namespace leaf {
void Paint_Object_Terrain_ZF(void* self,void* input) {
    static_cast<BehaviorClass*>(self)->BehaviorClass::Reattach_To_Object(static_cast<GameObjectClass*>(input));
    auto* object=static_cast<Terrain_Object_ZF*>(input);
    float bounds[5]={object->Position[0],object->Position[1],object->Position[2],0,0};
    bounds[3]=Get_Model_Width_YW(object->Type)+80.0f; bounds[4]=Get_Scaled_Model_Radius_YV(object->Type)+80.0f;
    float x=Get_Type_Height_YX(object->Type)-40.0f;
    float y=Get_Type_Minimum_Extent_YZ(object->Type)-40.0f;
    auto* type=object->Type; auto* registry=object->Registry; void* terrain=registry->Services->Terrain;
    // .rdata operands at 1406243b9..3ea: pi, 2, 360, in this operation order.
    float angle=(((0x1.921fb6p+1f)*2.0f)/360.0f)*object->Heading;
    Paint_Terrain_Rectangle_NC(terrain,bounds,angle,x,y,*engine::config::Game_Constants_Field<std::int32_t,0x11790>(),*engine::config::Game_Constants_Field<float,0x11794>(),type->Paint,type->Enabled);
    if(!(0.0f<type->Radius)) return;
    float position[3]={object->Position[0],object->Position[1],object->Position[2]};
    auto* list=static_cast<Object_List_ZF*>(Filter_Objects_KX(registry,0x3f,object->Owner,-1,position,type->Radius,0x7fffffff,-1));
    for(std::int32_t i=0;i<list->Count;++i) {
        auto* other=list->Data[i]; if(type->Paint!=other->Type->Paint) continue;
        float dx=other->Position[0]-object->Position[0],dy=other->Position[1]-object->Position[1];
        float z=object->Position[2],dz=other->Position[2]-z;
        bounds[3]=static_cast<float>(foundation::Absolute(static_cast<double>(dx)));
        bounds[4]=static_cast<float>(foundation::Absolute(static_cast<double>(dy)));
        bounds[2]=dz*0.5f+z; bounds[1]=dy*0.5f+object->Position[1]; bounds[0]=object->Position[0]+dx*0.5f;
        if(60.0f>bounds[3]) bounds[3]=60.0f; if(60.0f>bounds[4]) bounds[4]=60.0f;
        Paint_Terrain_Rectangle_NC(terrain,bounds,0.0f,bounds[3]*-0.5f,bounds[4]*-0.5f,*engine::config::Game_Constants_Field<std::int32_t,0x11790>(),*engine::config::Game_Constants_Field<float,0x11794>(),type->Paint,type->Enabled);
    }
}
REIMPL_REPLACE(0x140624310,leaf::Paint_Object_Terrain_ZF);
}
namespace {
struct Battle_Type_ZF { std::uint8_t Pad00[0x27]; std::uint8_t Kind; };
static_assert(offsetof(Battle_Type_ZF,Kind)==0x27);
struct Battle_Object_ZF { std::uint8_t Pad00[0x58]; std::int32_t Owner; std::uint8_t Pad5c[0x1c]; float Position[3]; std::uint8_t Pad84[0x214]; Battle_Type_ZF* Type; std::uint8_t Pad2a0[0xf1]; std::int8_t Flag391; std::uint8_t Pad392[2]; std::int8_t Flag394; };
static_assert(offsetof(Battle_Object_ZF,Owner)==0x58);
static_assert(offsetof(Battle_Object_ZF,Position)==0x78);
static_assert(offsetof(Battle_Object_ZF,Type)==0x298);
static_assert(offsetof(Battle_Object_ZF,Flag391)==0x391);
static_assert(offsetof(Battle_Object_ZF,Flag394)==0x394);
struct Battle_Audio_ZF { std::uint8_t Pad00[0x410]; std::uint32_t Delay; std::int32_t Cooldown; };
static_assert(offsetof(Battle_Audio_ZF,Delay)==0x410);
static_assert(offsetof(Battle_Audio_ZF,Cooldown)==0x414);
struct Battle_Player_Type_ZF { std::uint8_t Pad00[0x6e0]; void* Event; };
static_assert(offsetof(Battle_Player_Type_ZF,Event)==0x6e0);
struct Battle_Player_ZF { std::uint8_t Pad00[0x68]; Battle_Player_Type_ZF* Type; };
static_assert(offsetof(Battle_Player_ZF,Type)==0x68);
}
namespace leaf {
void Battle_Interaction_Audio_ZF(void* self,void* source,void* target) {
    void* player=Current_Pointer(::players::Primary_Field<void>()); if(!player) return;
    auto* from=static_cast<Battle_Object_ZF*>(source); auto* to=static_cast<Battle_Object_ZF*>(target); auto* audio=static_cast<Battle_Audio_ZF*>(self);
    auto owner=[](Battle_Object_ZF* object) { return collision::Find_Owner_By_Index(::players::Primary_Field<void>(),object->Owner); };
    bool ours=from && (owner(from)==player || (from->Type->Kind==1 && Child_Id_Lookup_Then_Flag_Clear(from,player,0)));
    bool theirs=to && (owner(to)==player || (to->Type->Kind==1 && Child_Id_Lookup_Then_Flag_Clear(to,player,0)));
    if(theirs || ours) { if(*audio::Music_Field<std::int32_t,0xc>()!=7) Play_Environment_Music_UK(engine::modes::Manager_Field<void,0x0>(),0); audio->Delay=0; }
    if(audio->Cooldown || !to || !from) return;
    if(!Child_Id_Lookup_Then_Check(from,owner(to),0) || (to->Flag391==-1 && to->Flag394==-1)) return;
    if(owner(to)!=player) { if(!Flag_Table_Is_Clear_For_Entry(owner(to),player) || to->Type->Kind!=1) return; }
    audio->Cooldown=static_cast<std::int32_t>(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())* *audio::Audio_Constants_Field<float,0x1c4>());
    void* event=static_cast<Battle_Player_ZF*>(player)->Type->Event;
    if(event) { Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),event,0.0f,0,0); float position[3]={to->Position[0],to->Position[1],to->Position[2]}; Create_UI_Effect_YX(engine::ui::Command_Bar_At<void,0x140b27f60>(),position,4.0f,0xffffffff,0,nullptr); }
}
REIMPL_REPLACE(0x1403ba180,leaf::Battle_Interaction_Audio_ZF);
}

#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_yt/leaf_api_yt.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
namespace {
// alParticleGroupRenderTask (RTTI 0x140819c20), fields set after base constructor.
struct Particle_Task_ZF { void* Vtable; std::uint8_t Pad08[0x54]; std::int32_t Count; std::uint8_t Pad60[8]; std::uint64_t Id; std::uint8_t Special; std::uint8_t Pad71[7]; };
static_assert(sizeof(Particle_Task_ZF)==0x78);
static_assert(offsetof(Particle_Task_ZF,Count)==0x5c);
static_assert(offsetof(Particle_Task_ZF,Id)==0x68);
static_assert(offsetof(Particle_Task_ZF,Special)==0x70);
struct Particle_Emitter_ZF { std::uint8_t Pad00[0xf8]; std::int32_t Count; };
static_assert(offsetof(Particle_Emitter_ZF,Count)==0xf8);
struct Particle_State_ZF { std::uint8_t Pad00[0x14]; std::uint32_t Flags; };
static_assert(offsetof(Particle_State_ZF,Flags)==0x14);
struct Particle_Scene_ZF { void* Vtable; std::uint8_t Pad08[0x28]; std::uint8_t Flags; std::uint8_t Pad31[0x117]; float Opacity; };
static_assert(offsetof(Particle_Scene_ZF,Flags)==0x30);
static_assert(offsetof(Particle_Scene_ZF,Opacity)==0x148);
struct Particle_Group_ZF {
    std::uint8_t Pad00[0x30]; std::uint8_t Flags;
    std::uint8_t Pad31[0x67]; float Transform[12];
    std::uint8_t Padc8; std::uint8_t Submitted; std::uint8_t Padca[6];
    game_stl::Vector<Particle_Emitter_ZF*> Emitters;
    std::uint8_t Pade8[0x108]; void* Scene;
    std::uint8_t Pad1f8[0x140]; std::uint8_t Alternate;
};
static_assert(offsetof(Particle_Group_ZF,Flags)==0x30);
static_assert(offsetof(Particle_Group_ZF,Transform)==0x98);
static_assert(offsetof(Particle_Group_ZF,Submitted)==0xc9);
static_assert(offsetof(Particle_Group_ZF,Emitters)==0xd0);
static_assert(offsetof(Particle_Group_ZF,Scene)==0x1f0);
static_assert(offsetof(Particle_Group_ZF,Alternate)==0x338);
}
namespace leaf {
void Submit_Particle_Group_ZF(void* self,void* state) {
    auto* group=static_cast<Particle_Group_ZF*>(self); auto* render=static_cast<Particle_State_ZF*>(state);
    if(engine::graphics::Refresh_Renderable_Parent_Flag(self) || (group->Flags&0xd) || !*engine::graphics::Particle_Submission_Mode_Field() || !(render->Flags&0x100)) return;
    if(group->Scene) {
        auto* scene=static_cast<Particle_Scene_ZF*>(Find_Scene_Child_NY(group->Scene));
        if(scene) {
            if(scene->Flags&1) return;
            // Signature from call site 1401722fc: rcx scene, rdx vtable scratch.
            if(Has_Lua_Type_ZF(scene,0x140a12370) && 0.01f>scene->Opacity) return;
        }
    }
    Update_Particle_Suspension_YT(self);
    std::uint8_t special=0,flag=0; bool ordinary=false;
    std::int32_t total=0,special_count=0,ordinary_count=0,count=0;
    if(group->Emitters.First==group->Emitters.Last) return;
    for(std::uint32_t i=0;i<static_cast<std::uint64_t>(group->Emitters.Last-group->Emitters.First);++i) {
        if(group->Emitters.First[i]->Count>0) {
            Get_Render_Property_BY(group->Emitters.First[i],0x3b,&flag);
            special|=flag; ordinary|=flag==0;
            Collect_Particle_Indices_YZ(group->Emitters.First[i],static_cast<float* const*>(state),&count);
            total+=count; if(flag) special_count+=count; else ordinary_count+=count;
        }
    }
    if(!total) return;
    auto make_task=[&](std::int32_t particles,std::uint8_t is_special,std::int32_t index) {
        auto* task=static_cast<Particle_Task_ZF*>(game_stl::Game_New(0x78));
        if(task) { Construct_Render_Task_LL(task,state,self,nullptr,group->Transform); engine::graphics::Install_Particle_Render_Task_Table(task); task->Id=~std::uint64_t{0}; task->Special=is_special; }
        task->Count=particles;
        // On allocation failure the original deliberately writes through null.
        if(is_special) task->Special=1;
        if(Add_Indexed_Membership_BV(state,task,index))
            engine::graphics::shadow_bounds::Collection::Submit(state,group->Transform,group->Transform+3);
    };
    if(engine::graphics::Render_Features().Bypass_Distortion) { if(!ordinary && !special) return; make_task(total,0,8); }
    else { if(ordinary) make_task(ordinary_count,0,8-(group->Alternate!=0)); if(special && (render->Flags&0x800)) make_task(special_count,1,0xb); }
    group->Submitted=1;
}
REIMPL_REPLACE(0x140172290,leaf::Submit_Particle_Group_ZF);
}
namespace {
struct Panel_Component_ZF { void* Vtable; std::uint8_t Pad08[0xc3]; std::uint8_t Stop; };
static_assert(offsetof(Panel_Component_ZF,Stop)==0xcb);
struct Panel_Layout_ZF {
    std::uint8_t Pad00[0xfc0]; void* Camera;
    std::uint8_t Padfc8[0x40]; float ScaleX,ScaleY;
    std::uint8_t Pad1010[0xd8]; float Offset;
    std::uint8_t Pad10ec[0x4c]; void** Components; std::int32_t Count;
    std::uint8_t Pad1144[0xc]; void** Extra; std::int32_t ExtraCount;
    std::uint8_t Pad115c[4]; std::uint8_t Special[3];
    std::uint8_t Pad1163[0x1536]; std::uint8_t Disabled;
    std::uint8_t Pad269a[6]; std::int32_t Busy;
    std::uint8_t Pad26a4[0x10c]; void** Icons; std::int32_t IconCount;
};
static_assert(offsetof(Panel_Layout_ZF,Camera)==0xfc0);
static_assert(offsetof(Panel_Layout_ZF,ScaleX)==0x1008);
static_assert(offsetof(Panel_Layout_ZF,ScaleY)==0x100c);
static_assert(offsetof(Panel_Layout_ZF,Offset)==0x10e8);
static_assert(offsetof(Panel_Layout_ZF,Components)==0x1138);
static_assert(offsetof(Panel_Layout_ZF,Count)==0x1140);
static_assert(offsetof(Panel_Layout_ZF,Extra)==0x1150);
static_assert(offsetof(Panel_Layout_ZF,ExtraCount)==0x1158);
static_assert(offsetof(Panel_Layout_ZF,Special)==0x1160);
static_assert(offsetof(Panel_Layout_ZF,Disabled)==0x2699);
static_assert(offsetof(Panel_Layout_ZF,Busy)==0x26a0);
static_assert(offsetof(Panel_Layout_ZF,Icons)==0x27b0);
static_assert(offsetof(Panel_Layout_ZF,IconCount)==0x27b8);
// Signature from call sites 1403013c8/5bb/6cd: rcx component only, slot 13.
void Refresh_Component_ZF(void* component) { using Fn=void(*)(void*); (*static_cast<Fn**>(component))[13](component); }
// Signature from call sites 1403015af/6c1: rcx component, rdx selected style;
// other registers are volatile after 14034be00. Slot 22.
void Set_Component_Style_ZF(void* component,std::uint32_t style) {
    using Fn=void(*)(void*,void*); auto fn=(*static_cast<Fn**>(component))[22];
    fn(component,reimpl::original<void*(*)(void*,std::uint32_t)>(0x14034be00)(component,style));
}
}
namespace leaf {
void Layout_Panel_Components_ZF(void* self) {
    void* mode=*engine::modes::Manager_Field<void*,0x38>(); if(!mode) return;
    // Signature from call site 1403011b5: rcx mode only, al tested; slot 30.
    using Active=bool(*)(void*); if(!(*static_cast<Active**>(mode))[30](mode)) return;
    auto* panel=static_cast<Panel_Layout_ZF*>(self); if(panel->Disabled || panel->Busy>0) return;
    void* config=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x232));
    float projected[2]={0,0};
    auto* initial=static_cast<const float*>(statics::Field_Subobject_Or_Null<0x80, 0x2f8>(config)); float initial_x=initial[0],initial_y=initial[1];
    auto* increment=static_cast<const float*>(leaf::Select_Subfield_300_Or_308_Entry(config)); float dx=increment[0],dy=increment[1];
    float gap=*static_cast<const float*>(statics::Field_Subobject_Or_Null<0x80, 0x2e0>(config));
    std::int32_t rows=*engine::config::Game_Constants_Field<std::int32_t,0x124c>();
    float position[3]={initial_x+panel->Offset,initial_y,0};
    std::uint32_t special=(panel->Special[0]!=0)+(panel->Special[1]!=0)+(panel->Special[2]!=0);
    std::uint32_t fixed=special;
    for(std::int32_t i=static_cast<std::int32_t>(special);i<panel->Count;++i) {
        auto* child=reinterpret_cast<Panel_Component_ZF*>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(panel->Components[i]),0));
        if(child) { if(child->Stop) break; ++fixed; }
    }
    if(static_cast<std::int32_t>(fixed)>panel->Count) return;
    auto project=[&](void* component) { Project_World_Point_BW(panel->Camera,position,&projected[0],&projected[1],nullptr); projected[0]*=panel->ScaleX; projected[1]*=panel->ScaleY; Set_Component_Position_OQ(component,projected,nullptr,1); };
    for(std::int32_t i=0;i<static_cast<std::int32_t>(fixed);++i) {
        void* component=panel->Components[i]; project(component); Refresh_Component_ZF(component);
        auto index=static_cast<std::int32_t>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(component),3));
        if(index>=0) {
            while(index>=panel->IconCount) Create_Corruption_Icon_YX(self);
            float matrix[12]={1,0,0,position[0],0,1,0,position[1],0,0,1,0};
            position[2]=(i&1)?0.0f:-2.0f; matrix[11]=position[2]; Set_Flag_Pair(panel->Icons[index],0);
            // Signature from call site 140301485: rcx model, rdx matrix, slot 5.
            using Fn=void(*)(void*,const float*); void* icon=panel->Icons[index]; (*static_cast<Fn**>(icon))[5](icon,matrix);
        }
        position[1]+=dy;
    }
    position[1]+=gap;
    std::int32_t row=-1;
    auto next_row=[&]() { if(++row>=rows) { row=0; position[0]+=dx; position[1]=initial_y; } };
    for(std::int32_t i=static_cast<std::int32_t>(fixed);i<panel->Count;++i) {
        next_row(); void* component=panel->Components[i]; project(component); position[1]+=dy;
        std::uint32_t style;
        if(panel->Count==static_cast<std::int32_t>(fixed)+1 && !panel->ExtraCount) style=3;
        else if(i==static_cast<std::int32_t>(fixed)) style=0;
        else if(i==panel->Count-1 && !panel->ExtraCount) style=2; else style=1;
        Set_Component_Style_ZF(component,style); Refresh_Component_ZF(component);
    }
    for(std::int32_t i=0;i<panel->ExtraCount;++i) {
        next_row(); void* component=panel->Extra[i]; project(component); position[1]+=dy;
        std::uint32_t style=panel->Count==static_cast<std::int32_t>(fixed) ? (panel->ExtraCount==1?3u:0u) : (i==panel->ExtraCount-1?2u:1u);
        Set_Component_Style_ZF(component,style); Refresh_Component_ZF(component);
    }
}
REIMPL_REPLACE(0x140301190,leaf::Layout_Panel_Components_ZF);
}

#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include <bit>
namespace {
struct Placement_Type_ZF;
struct Placement_Child_ZF { std::uint64_t Key; Placement_Type_ZF* Type; };
static_assert(sizeof(Placement_Child_ZF)==0x10);
static_assert(offsetof(Placement_Child_ZF,Type)==8);
struct Placement_Type_ZF { std::uint8_t Pad00[0x978]; Placement_Child_ZF* Children; std::int32_t Count; std::uint8_t Pad984[0xd58]; std::int32_t Layer; };
static_assert(offsetof(Placement_Type_ZF,Children)==0x978);
static_assert(offsetof(Placement_Type_ZF,Count)==0x980);
static_assert(offsetof(Placement_Type_ZF,Layer)==0x16dc);
struct Placement_Player_ZF { std::uint8_t Pad00[0x48]; std::int32_t Index; };
static_assert(offsetof(Placement_Player_ZF,Index)==0x48);
struct Placement_ZF { std::uint8_t Pad00[0x18]; void* Objects; std::uint8_t Pad20[0x268]; float (*Angles)[3]; std::uint8_t Pad290[0xf8]; void* Grid; std::uint8_t Pad390[0x18]; float CenterX,CenterY; std::uint8_t Pad3b0[4]; float ExtentX,ExtentY; };
static_assert(offsetof(Placement_ZF,Objects)==0x18);
static_assert(offsetof(Placement_ZF,Angles)==0x288);
static_assert(offsetof(Placement_ZF,Grid)==0x388);
static_assert(offsetof(Placement_ZF,CenterX)==0x3a8);
static_assert(offsetof(Placement_ZF,CenterY)==0x3ac);
static_assert(offsetof(Placement_ZF,ExtentX)==0x3b4);
static_assert(offsetof(Placement_ZF,ExtentY)==0x3b8);
float Sine_ZF(float value) { return (std::bit_cast<std::uint32_t>(value)&0x7f800000)>0x1d000000 ? foundation::Sine(value):value; }
float Cosine_ZF(float value) { return (std::bit_cast<std::uint32_t>(value)&0x7f800000)>0x1d000000 ? foundation::Cosine(value):1.0f; }
}
namespace leaf {
bool Can_Place_Type_ZF(void* self,std::int32_t player,const float* point,void* input,std::uint8_t ignore_bounds) {
    auto* placement=static_cast<Placement_ZF*>(self); auto* type=static_cast<Placement_Type_ZF*>(input);
    auto* owner=static_cast<Placement_Player_ZF*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),player));
    if(!owner) return false;
    if(!ignore_bounds && (GameModeClass_Grid_Point_OJ(self,player,point,1) || Any_Unrelated_Object_In_Radius_KL(self,static_cast<std::uint32_t>(player),point) || std::fabs(point[0]-placement->CenterX)>placement->ExtentX || std::fabs(point[1]-placement->CenterY)>placement->ExtentY)) return false;
    if(!type || (!type->Layer && !type->Count) || !placement->Grid) return true;
    std::int32_t layer=type->Layer?type->Layer:4;
    if(!::leaf::Find_Element_By_Key_Int_20_Entry(placement->Grid,layer)) return true;
    float angle=((3.1415927410125732f*2.0f)/360.0f)*placement->Angles[owner->Index][2];
    float sine=Sine_ZF(angle),cosine=Cosine_ZF(angle);
    float back_y=sine* *engine::config::Game_Constants_Field<float,0x11e78>(),back_x=cosine* *engine::config::Game_Constants_Field<float,0x11e78>();
    Query_ZF query; leaf_h::Init_Sentinel_Record(reinterpret_cast<leaf_h::SentinelRecord*>(&query));
    game_stl::Vector<std::uint32_t> ids{}; Get_Type_Dimensions_YX(type,&query.Width,&query.Height);
    query.Output=&ids; query.X=point[0]-back_x; query.Y=point[1]-back_y;
    query.Cosine=cosine; query.Sine=sine; query.EndX=point[0]; query.EndY=point[1];
    query.StartFrame=static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>()); query.EndFrame=query.StartFrame+115.0f; query.Layer=layer;
    if(!type->Layer) {
        query.Width=0; query.Height=0;
        for(std::int32_t i=0;i<type->Count;++i) {
            void* child=type->Children[i].Type; float offset[3]; Int_Triple_Table_Get(type,offset,i);
            float width,height; Get_Type_Dimensions_YX(child,&width,&height);
            float extent=std::fabs(offset[0])+width; if(extent>query.Width) query.Width=extent;
            extent=std::fabs(offset[1])+height; if(extent>query.Height) query.Height=extent;
        }
    }
    bool allowed=true;
    if(leaf::Query_Collision_Mask_Entry(placement->Grid,&query)) {
        if(type->Layer) allowed=false;
        else for(std::int32_t i=0;i<static_cast<std::int32_t>(ids.Last-ids.First);++i) {
            void* object=collision::Find_Object_By_Id(placement->Objects,ids.First[i]);
            if(object && static_cast<std::uint32_t>(Get_Object_Movement_Layer(reinterpret_cast<GameObjectClass*>(object),static_cast<std::uint8_t>(0)))!=4) { allowed=false; break; }
        }
    }
    if(allowed && ::leaf::Find_Element_By_Key_Int_20_Entry(placement->Grid,8)) { query.Layer=8; allowed=leaf::Query_Collision_Mask_Entry(placement->Grid,&query)==0; }
    if(ids.First) game_stl::Deallocate_Bytes(ids.First,(reinterpret_cast<std::uintptr_t>(ids.End)-reinterpret_cast<std::uintptr_t>(ids.First))&~std::uintptr_t{3});
    return allowed;
}
REIMPL_REPLACE(0x1404d6fd0,leaf::Can_Place_Type_ZF);
}

#include "game/leaf/leaf_ch/leaf_api_ch.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_rl/leaf_api_rl.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_tk/leaf_api_tk.hpp"
namespace {
struct Roll_Key_ZF { std::int32_t Frame,Kind; float Value,Rise,Fall; };
static_assert(sizeof(Roll_Key_ZF)==0x14);
static_assert(offsetof(Roll_Key_ZF,Frame)==0);
static_assert(offsetof(Roll_Key_ZF,Kind)==4);
static_assert(offsetof(Roll_Key_ZF,Value)==8);
static_assert(offsetof(Roll_Key_ZF,Rise)==0xc);
static_assert(offsetof(Roll_Key_ZF,Fall)==0x10);
struct Camera_Sample_ZF {
    std::uint8_t Pad00[0x50]; Roll_Key_ZF* RollKeys; std::int32_t RollCount;
    std::uint8_t Pad5c[0x34]; float Anchor[3],Position[3],PreviousAnchor[3],PreviousPosition[3],CachedPosition[3],CachedTarget[3]; float CachedRoll,CachedFov;
    std::uint8_t Pade0[0xdd]; std::uint8_t Predict;
    std::uint8_t Pad1be[0xb2]; float Blend;
    std::uint8_t Pad274[4]; std::uint8_t TimedEntries[0x18]; float TimedPosition[3]; float TimedRoll;
    std::uint8_t Pad2a0[0x75]; std::uint8_t FollowTerrain;
};
static_assert(offsetof(Camera_Sample_ZF,RollKeys)==0x50);
static_assert(offsetof(Camera_Sample_ZF,RollCount)==0x58);
static_assert(offsetof(Camera_Sample_ZF,Anchor)==0x90);
static_assert(offsetof(Camera_Sample_ZF,Position)==0x9c);
static_assert(offsetof(Camera_Sample_ZF,PreviousAnchor)==0xa8);
static_assert(offsetof(Camera_Sample_ZF,PreviousPosition)==0xb4);
static_assert(offsetof(Camera_Sample_ZF,CachedPosition)==0xc0);
static_assert(offsetof(Camera_Sample_ZF,CachedTarget)==0xcc);
static_assert(offsetof(Camera_Sample_ZF,CachedRoll)==0xd8);
static_assert(offsetof(Camera_Sample_ZF,CachedFov)==0xdc);
static_assert(offsetof(Camera_Sample_ZF,Predict)==0x1bd);
static_assert(offsetof(Camera_Sample_ZF,Blend)==0x270);
static_assert(offsetof(Camera_Sample_ZF,TimedEntries)==0x278);
static_assert(offsetof(Camera_Sample_ZF,TimedPosition)==0x290);
static_assert(offsetof(Camera_Sample_ZF,TimedRoll)==0x29c);
static_assert(offsetof(Camera_Sample_ZF,FollowTerrain)==0x315);
struct Camera_Scene_ZF { std::uint8_t Pad00[0x78]; std::uint8_t Disabled; };
static_assert(offsetof(Camera_Scene_ZF,Disabled)==0x78);
struct Terrain_Mode_ZF { std::uint8_t Pad00[0x338]; void* Terrain; };
static_assert(offsetof(Terrain_Mode_ZF,Terrain)==0x338);
void Identity_Matrix_ZF(float* matrix) { for(std::int32_t i=0;i<12;++i) matrix[i]=0; matrix[0]=matrix[5]=matrix[10]=1.0f; }
}
namespace leaf {
void Sample_Camera_ZF(void* self,std::int32_t frame,float* matrix,float* fov) {
    auto* camera=static_cast<Camera_Sample_ZF*>(self); Identity_Matrix_ZF(matrix);
    if(engine::camera::Last_Sampled_Frame()==frame) { *fov=camera->CachedFov; Look_At_Matrix_CH(matrix,camera->CachedPosition,camera->CachedTarget,camera->CachedRoll); return; }
    engine::camera::Last_Sampled_Frame()=frame;
    float temporary[3]; auto* anchor=static_cast<float*>(Sample_Anchor_Position_SQ(self,temporary,frame));
    for(std::int32_t i=0;i<3;++i) camera->Anchor[i]=anchor[i];
    auto* position=Sample_Orbit_Position_TK(self,temporary,frame); for(std::int32_t i=0;i<3;++i) camera->Position[i]=position[i];
    float radians=(3.1415927410125732f*2.0f)/360.0f,roll=radians*0.0f;
    if(camera->RollCount) {
        auto* keys=camera->RollKeys; std::int32_t count=camera->RollCount;
        if(count==1) { if(keys[0].Frame<=frame) roll=radians*keys[0].Value; }
        else if(keys[count-1].Frame<=frame) roll=radians*keys[count-1].Value;
        else if(keys[0].Frame<=frame) {
            std::int32_t i=1; while(i<count && keys[i].Frame<=frame) ++i;
            if(i==count) roll=radians*keys[count-1].Value;
            else if(keys[i-1].Kind==2) roll=keys[i-1].Value; // Original step path omits degrees-to-radians conversion.
            else {
                float a=keys[i-1].Value,b=keys[i].Value;
                float t=Integrated_Ramp_CA(reinterpret_cast<std::uintptr_t>(self),static_cast<float>(frame-keys[i-1].Frame)/static_cast<float>(keys[i].Frame-keys[i-1].Frame),keys[i-1].Rise,keys[i].Fall);
                roll=((b-a)*t+a)*radians;
            }
        }
    }
    *fov=Evaluate_Camera_Fov_YX(self,frame); camera->CachedFov=*fov;
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    if(mode) {
        // Signature from call site 14049cfaf: rcx mode only, rax scene. Slot 32.
        using Fn=Camera_Scene_ZF*(*)(void*); auto* scene=(*static_cast<Fn**>(mode))[32](mode);
        float a,b,out[3];
        if(!Interpolate_Keyframes_KZ(self,frame,&a,&b,out)) scene->Disabled=1;
        else { float copy[3]={out[0],out[1],out[2]}; scene->Disabled=0; reimpl::original<void(*)(void*,float,float,const float*,std::uint8_t)>(0x140276ac0)(scene,a,b,copy,1); }
    }
    mode=*engine::modes::Manager_Field<void*,0x38>(); float floor=-3.4028234663852886e+38f;
    if(mode && Mode_Kind_ZF(static_cast<Mode_ZF*>(mode))==1 && camera->FollowTerrain) {
        void* terrain=static_cast<Terrain_Mode_ZF*>(mode)->Terrain;
        if(terrain) { for(std::int32_t x=-1;x<=1;++x) for(std::int32_t y=-1;y<=1;++y) { float z=Terrain_Bilinear_Height_CE(terrain,static_cast<float>(x)*15.0f+camera->Position[0],static_cast<float>(y)*15.0f+camera->Position[1]); if(!(floor>z)) floor=z; } floor+=15.0f; }
    }
    if(floor>camera->Position[2]) camera->Position[2]=floor;
    float weight=camera->Blend;
    if(weight>0.0f && frame>0) { float inverse=1.0f-weight; for(std::int32_t i=2;i>=0;--i) camera->Position[i]=weight*camera->PreviousPosition[i]+inverse*camera->Position[i]; }
    float target[3]; Smooth_Predicted_Position_RL(self,target,frame,camera->Anchor,camera->Predict==0);
    Look_At_Matrix_CH(matrix,camera->Position,target,roll);
    Blend_Timed_Camera_Entries_KG(camera->TimedEntries,frame,matrix);
    float extra_roll=camera->TimedRoll*radians,delta[3];
    for(std::int32_t i=0;i<3;++i) delta[i]=target[i]-camera->Position[i];
    float length=std::sqrt(delta[1]*delta[1]+delta[0]*delta[0]+delta[2]*delta[2]);
    if(length>0.0f) { float inverse=1.0f/length; for(auto& value:delta) value*=inverse; }
    Identity_Matrix_ZF(matrix); extra_roll+=roll;
    for(std::int32_t i=0;i<3;++i) { camera->CachedPosition[i]=camera->TimedPosition[i]*0.1f+camera->Position[i]; camera->CachedTarget[i]=(delta[i]*1000.0f+camera->TimedPosition[i])+camera->Position[i]; }
    camera->CachedRoll=extra_roll; if(floor>camera->CachedPosition[2]) camera->CachedPosition[2]=floor;
    Look_At_Matrix_CH(matrix,camera->CachedPosition,camera->CachedTarget,extra_roll);
    for(std::int32_t i=0;i<3;++i) camera->PreviousAnchor[i]=camera->Anchor[i];
    for(std::int32_t i=0;i<3;++i) camera->PreviousPosition[i]=camera->Position[i];
}
REIMPL_REPLACE(0x14049cd00,leaf::Sample_Camera_ZF);
}

#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/leaf/leaf_ss/leaf_api_ss.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_yj/leaf_api_yj.hpp"
namespace {
struct Thread_Record_ZF { void* State; void* Function; game_stl::String Name; std::uint32_t Id; std::uint8_t Flag; std::uint8_t Pad35[3]; void* Context; };
static_assert(sizeof(Thread_Record_ZF)==0x40);
static_assert(offsetof(Thread_Record_ZF,State)==0);
static_assert(offsetof(Thread_Record_ZF,Function)==8);
static_assert(offsetof(Thread_Record_ZF,Name)==0x10);
static_assert(offsetof(Thread_Record_ZF,Id)==0x30);
static_assert(offsetof(Thread_Record_ZF,Flag)==0x34);
static_assert(offsetof(Thread_Record_ZF,Context)==0x38);
struct Loading_Script_ZF { std::uint8_t Pad00[0x28]; std::uint8_t Identity[0x18]; game_stl::Vector<Thread_Record_ZF> Threads; void* State; std::uint8_t Pad60[8]; game_stl::String Name; std::uint8_t Pad88[0x40]; void* Reader; std::uint8_t Padd0[8]; void* Value; std::uint8_t Pade0[0x45]; std::uint8_t ShouldCRC; };
static_assert(offsetof(Loading_Script_ZF,Identity)==0x28);
static_assert(offsetof(Loading_Script_ZF,Threads)==0x40);
static_assert(offsetof(Loading_Script_ZF,State)==0x58);
static_assert(offsetof(Loading_Script_ZF,Name)==0x68);
static_assert(offsetof(Loading_Script_ZF,Reader)==0xc8);
static_assert(offsetof(Loading_Script_ZF,Value)==0xd8);
static_assert(offsetof(Loading_Script_ZF,ShouldCRC)==0x125);
struct Lua_Bool_ZF { std::uint8_t Pad00[0x10]; std::uint8_t Value; };
static_assert(offsetof(Lua_Bool_ZF,Value)==0x10);
}
namespace leaf {
std::uint32_t Load_Script_ZF(void* self,void* input) {
    auto* script=static_cast<Loading_Script_ZF*>(self); auto* reader=static_cast<ChunkReaderClass*>(input);
    std::uint8_t status=1; std::uint32_t unused=0; std::uint64_t identity; std::int32_t next=0;
    game_stl::String name; game_stl::Construct_Empty(&name);
    while(reader->Open_Chunk()) {
        switch(reader->Cur_Chunk_Id()) {
        case 0:
            while(reader->Open_Micro_Chunk()) {
                switch(reader->Cur_Micro_Chunk_Id()) {
                case 1: identity=0; status &= static_cast<std::uint8_t>(reader->Read(&identity,8,nullptr)); foundation::register_saved_identity(identity,reinterpret_cast<std::uintptr_t>(self)); break;
                case 3: reader->Read(&unused,4,nullptr); break;
                case 5:
                    reader->Read_String(reinterpret_cast<std::string*>(&name),nullptr);
                    if(name.Size) Create_Script_Thread_YV(self,name.c_str(),nullptr,1);
                    else {
                        auto& v=script->Threads; std::uint64_t count=v.Last-v.First,wanted=count+1;
                        if(wanted<count) { auto* end=v.First+wanted; for(auto* t=end;t!=v.Last;++t) Destroy_Lua_Record_RI(t); v.Last=end; }
                        else if(count<wanted) {
                            if(static_cast<std::uint64_t>(v.End-v.First)<wanted) Resize_ScriptRecord64_Reallocate_SS(&v,wanted);
                            else { auto* t=v.Last; t->State=nullptr; t->Function=nullptr; game_stl::Construct_Empty(&t->Name); t->Id=0; t->Flag=0; t->Context=nullptr; ++v.Last; }
                        }
                    }
                    break;
                case 7: identity &= 0xffffffff00000000ull; reader->Read(&identity,4,nullptr); script->Threads.Last[-1].Id=static_cast<std::uint32_t>(identity); break;
                case 8: identity=0; status &= static_cast<std::uint8_t>(reader->Read(&identity,8,nullptr)); foundation::register_saved_identity(identity,self?reinterpret_cast<std::uintptr_t>(script->Identity):0); break;
                }
                reader->Close_Micro_Chunk();
            }
            break;
        case 2: status &= Load_Lua_Value_VO(reader,&script->Value,self); break;
        case 4: {
            while(!script->Threads.First[next].State) ++next;
            std::int32_t count=static_cast<std::int32_t>(script->Threads.Last-script->Threads.First),step=count-next; std::uint32_t last=1;
            for(std::int32_t i=next+1;i<count;++i) if(script->Threads.First[i].State) { step=1; last=0; break; }
            script->Reader=reader;
            reimpl::original<std::int32_t(*)(void*,void*,void*,const char*,void*,std::uint32_t)>(0x1407b9e60)(script->Threads.First[next].State,reinterpret_cast<void*>(reimpl::original<void*(*)(void*,void*,std::int64_t*)>(0x140246f10)),self,script->Name.c_str(),reinterpret_cast<void*>(&leaf::Lua_User_Value_Callback_ON),last);
            next+=step; break;
        }
        case 6:
            script->Reader=reader;
            reimpl::original<std::int32_t(*)(void*,void*,void*,const char*,void*,std::uint32_t)>(0x1407b9e60)(script->State,reinterpret_cast<void*>(reimpl::original<void*(*)(void*,void*,std::int64_t*)>(0x140246f10)),self,script->Name.c_str(),reinterpret_cast<void*>(&leaf::Lua_User_Value_Callback_ON),1); break;
        }
        reader->Close_Chunk();
    }
    // LuaValue slots 0 retain, 1 release, 4 type chain; signatures from
    // call sites 14024669d/6a5/6db/6ee/6fb and 14024677b/783/892/8a1/8e1.
    for(std::int32_t i=0;i<static_cast<std::int32_t>(script->Threads.Last-script->Threads.First);++i) {
        if(script->Threads.First[i].State && !script->Threads.First[i].Function) {
            void* state=script->State;
            reimpl::original<void(*)(void*,const char*)>(0x1407b9540)(state,script->Threads.First[i].Name.c_str());
            reimpl::original<void(*)(void*,std::int32_t)>(0x1407b8e90)(state,-10001);
            void* raw=Read_Lua_Value_YJ(state,0,1,0); void* value=nullptr;
            if(raw) { Retain_ZF(raw); if(Has_Lua_Type_ZF(raw,0x140a15820)) value=raw; }
            auto& target=script->Threads.First[i].Function;
            if(target!=value) { Release_ZF(target); target=value; if(value) Retain_ZF(value); }
            Release_ZF(raw);
        }
    }
    void* state=script->State;
    reimpl::original<void(*)(void*,const char*)>(0x1407b9540)(state,"ScriptShouldCRC");
    reimpl::original<void(*)(void*,std::int32_t)>(0x1407b8e90)(state,-10001);
    void* raw=Read_Lua_Value_YJ(state,0,1,0); void* flag=nullptr;
    if(raw) { Retain_ZF(raw); if(Has_Lua_Type_ZF(raw,0x140a157b0)) { flag=raw; Retain_ZF(flag); } Release_ZF(raw); if(flag) script->ShouldCRC=static_cast<Lua_Bool_ZF*>(flag)->Value; }
    if(void* listener=engine::lua::Script_Debug_Observer()) {
        // Signature from call site 1402468ce: rcx listener, rdx script, slot 6, return unused.
        using Fn=void(*)(void*,void*); (*static_cast<Fn**>(listener))[6](listener,self);
    }
    Release_ZF(flag); game_stl::Tidy(&name); return status;
}
REIMPL_REPLACE(0x140246310,leaf::Load_Script_ZF);
}

#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
namespace {
// Projectile locomotor fields evidenced by 14059d4a0.
struct Projectile_Turn_ZF {
    std::uint8_t Pad0[0xb8];
    float Start[3];
    float End[3];
    void* Object;
    std::uint8_t Padd8[0x18];
    float Speed;
    float TurnRate;
    float Radius;
    std::uint8_t Padfc[0x4];
    std::uint32_t Id;
    std::uint32_t OtherId;
    std::uint8_t Pad108[0x10];
    float DistanceFactor;
    float TurnFactor;
    std::uint8_t Pad120[0x1];
    std::uint8_t Override;
    std::uint8_t Pad122[0x6];
    std::uint32_t Mask;
    std::uint8_t Pad12c[0x54];
    float Time;
    float TurnTime;
    float Distance;
    float TurnDistance;
    float OtherTurnDistance;
    float CachedSpeed;
    float Angle;
    float TurnRadius;
    float OtherRadius;
    float ChordX;
    float ChordY;
    float OtherChordX;
    float OtherChordY;
    float Bounds[4];
    std::uint8_t Pad1c4[0x4];
    void* Grid;
    void* OtherGrid;
    std::uint8_t Pad1d8[0x4];
    float RadiusFactor;
    std::uint8_t Pad1e0[0xc];
    float Acceleration;
    float Deceleration;
    float ObjectSpeed;
    float PositiveAngle;
    float NegativeAngle;
};
static_assert(offsetof(Projectile_Turn_ZF,Start)==0xb8);
static_assert(offsetof(Projectile_Turn_ZF,End)==0xc4);
static_assert(offsetof(Projectile_Turn_ZF,Object)==0xd0);
static_assert(offsetof(Projectile_Turn_ZF,Speed)==0xf0);
static_assert(offsetof(Projectile_Turn_ZF,TurnRate)==0xf4);
static_assert(offsetof(Projectile_Turn_ZF,Radius)==0xf8);
static_assert(offsetof(Projectile_Turn_ZF,Id)==0x100);
static_assert(offsetof(Projectile_Turn_ZF,OtherId)==0x104);
static_assert(offsetof(Projectile_Turn_ZF,DistanceFactor)==0x118);
static_assert(offsetof(Projectile_Turn_ZF,TurnFactor)==0x11c);
static_assert(offsetof(Projectile_Turn_ZF,Override)==0x121);
static_assert(offsetof(Projectile_Turn_ZF,Mask)==0x128);
static_assert(offsetof(Projectile_Turn_ZF,Time)==0x180);
static_assert(offsetof(Projectile_Turn_ZF,TurnTime)==0x184);
static_assert(offsetof(Projectile_Turn_ZF,Distance)==0x188);
static_assert(offsetof(Projectile_Turn_ZF,TurnDistance)==0x18c);
static_assert(offsetof(Projectile_Turn_ZF,OtherTurnDistance)==0x190);
static_assert(offsetof(Projectile_Turn_ZF,CachedSpeed)==0x194);
static_assert(offsetof(Projectile_Turn_ZF,Angle)==0x198);
static_assert(offsetof(Projectile_Turn_ZF,TurnRadius)==0x19c);
static_assert(offsetof(Projectile_Turn_ZF,OtherRadius)==0x1a0);
static_assert(offsetof(Projectile_Turn_ZF,ChordX)==0x1a4);
static_assert(offsetof(Projectile_Turn_ZF,ChordY)==0x1a8);
static_assert(offsetof(Projectile_Turn_ZF,OtherChordX)==0x1ac);
static_assert(offsetof(Projectile_Turn_ZF,OtherChordY)==0x1b0);
static_assert(offsetof(Projectile_Turn_ZF,Bounds)==0x1b4);
static_assert(offsetof(Projectile_Turn_ZF,Grid)==0x1c8);
static_assert(offsetof(Projectile_Turn_ZF,OtherGrid)==0x1d0);
static_assert(offsetof(Projectile_Turn_ZF,RadiusFactor)==0x1dc);
static_assert(offsetof(Projectile_Turn_ZF,Acceleration)==0x1ec);
static_assert(offsetof(Projectile_Turn_ZF,Deceleration)==0x1f0);
static_assert(offsetof(Projectile_Turn_ZF,ObjectSpeed)==0x1f4);
static_assert(offsetof(Projectile_Turn_ZF,PositiveAngle)==0x1f8);
static_assert(offsetof(Projectile_Turn_ZF,NegativeAngle)==0x1fc);

struct Moving_Data_ZF { std::uint8_t Pad00[0xec]; float Speed; };
static_assert(offsetof(Moving_Data_ZF,Speed)==0xec);
struct Projectile_Object_ZF { std::uint8_t Pad00[0x78]; float X,Y; std::uint8_t Pad80[4]; std::uint8_t Orientation[0x24]; Moving_Data_ZF* Movement; std::uint8_t Padb0[0x1e8]; void* Type; };
static_assert(offsetof(Projectile_Object_ZF,X)==0x78);
static_assert(offsetof(Projectile_Object_ZF,Y)==0x7c);
static_assert(offsetof(Projectile_Object_ZF,Orientation)==0x84);
static_assert(offsetof(Projectile_Object_ZF,Movement)==0xa8);
static_assert(offsetof(Projectile_Object_ZF,Type)==0x298);
}
namespace leaf {
void Prepare_Projectile_Turn_ZF(void* self) {
    auto* p=static_cast<Projectile_Turn_ZF*>(self); auto* object=static_cast<Projectile_Object_ZF*>(p->Object);
    float turn=*engine::config::Game_Constants_Field<float,0x1428>()/p->TurnFactor,original_rate=p->TurnRate,rate=original_rate,speed=p->Speed,radius=p->Radius;
    auto mode_kind=[]() { auto* mode=*engine::modes::Manager_Field<Mode_ZF*,0x38>(); return mode?Mode_Kind_ZF(mode):*engine::modes::Manager_Field<std::int32_t,0x1c>(); };
    float distance=*engine::config::Game_Constants_Offset<float>(mode_kind()==2?0x1424:0x147c)*p->DistanceFactor;
    float dx=p->Start[0]-p->End[0],dy=p->Start[1]-p->End[1],dz=p->Start[2]-p->End[2];
    float length=foundation::Square_Root((dx*dx+dy*dy)+dz*dz);
    if(distance*2.0f>length) { float half=length/2.0f; distance=50.0f>half?50.0f:half; }
    if(p->Override) distance=*engine::config::Game_Constants_Field<float,0x1458>();
    float time=distance/speed; p->Time=1.0f>time?1.0f:time;
    rate=(360.0f/turn)/rate; p->TurnTime=rate; rate*=speed;
    p->RadiusFactor=*engine::config::Game_Constants_Offset<float>(mode_kind()==2?0x1444:0x1448);
    float other=rate*p->RadiusFactor;
    float angle=Wrap_Degrees_To_0_360(original_rate*p->TurnTime);
    engine::pathfinding::Space_Search_Grid().Scale[0]=1.5f/(speed*p->Time);
    engine::pathfinding::Space_Search_Grid().Scale[1]=1.5f/(speed*p->Time);
    engine::pathfinding::Space_Search_Grid().Scale[2]=static_cast<float>(static_cast<double>(turn+1.0f)/360.0);
    engine::pathfinding::Space_Search_Grid().Origin[0]=p->Start[0]; engine::pathfinding::Space_Search_Grid().Origin[1]=p->Start[1];
    constexpr float pi=3.1415927410125732f;
    float turn_radius=(rate/(pi*2.0f))*(360.0f/angle),other_radius=(other/(pi*2.0f))*(360.0f/angle);
    float half_angle=((pi*2.0f)/360.0f)*(angle*0.5f);
    float chord=turn_radius*2.0f*Sine_ZF(half_angle),other_chord=other_radius*2.0f*Sine_ZF(half_angle);
    p->ChordX=Cosine_ZF(half_angle)*chord; p->ChordY=std::fabs(Sine_ZF(half_angle)*chord);
    p->OtherChordX=Cosine_ZF(half_angle)*other_chord;
    float other_y=Sine_ZF(half_angle)*other_chord;
    p->TurnRadius=turn_radius; p->OtherRadius=other_radius; p->Acceleration=p->Speed;
    p->OtherChordY=std::fabs(other_y); p->Deceleration=p->Speed;
    p->TurnDistance=speed*p->TurnTime; p->CachedSpeed=speed; p->Distance=speed*p->Time;
    p->Grid=nullptr; p->Angle=angle; p->OtherGrid=nullptr; p->OtherTurnDistance=(speed*p->TurnTime)*p->RadiusFactor;
    if(object) {
        float extent=(radius* *engine::config::Game_Constants_Field<float,0x1430>())*2.0f;
        p->Bounds[0]=0; p->Bounds[1]=0; p->Bounds[2]=extent; p->Bounds[3]=extent;
        void* mode=*engine::modes::Manager_Field<void*,0x38>();
        // Signature from call site 14059da40: rcx mode, slot 71, rax grid.
        using GridFn=void*(*)(void*); void* grid=(*static_cast<GridFn**>(mode))[71](mode);
        if(grid) { auto layer=static_cast<std::uint32_t>(Get_Object_Movement_Layer(reinterpret_cast<GameObjectClass*>(object),static_cast<std::uint8_t>(1))); p->Grid=::leaf::Find_Element_By_Key_Int_20_Entry(grid,static_cast<std::int32_t>(layer)); p->OtherGrid=::leaf::Find_Element_By_Key_Int_20_Entry(grid,8); }
        // Signatures from call sites 14059da8b, da9c, dab0: object slot 2
        // receives edx=1; returned receiver slots 91/92 return xmm0 floats.
        using ObjectFn=void*(*)(void*,std::uint32_t); void* data=(*reinterpret_cast<ObjectFn**>(p->Object))[2](p->Object,1);
        if(data) { using Fn=float(*)(void*); p->Acceleration=(*static_cast<Fn**>(data))[91](data); p->Deceleration=(*static_cast<Fn**>(data))[92](data); }
    }
    p->ObjectSpeed=0; if(object->Movement) p->ObjectSpeed=object->Movement->Speed;
    p->PositiveAngle=0; p->NegativeAngle=0;
    if(!p->Grid) return;
    object=static_cast<Projectile_Object_ZF*>(p->Object); if(!object->Type || !object->Movement) return;
    float current_speed=p->Speed,object_speed=object->Movement->Speed,x=object->X,y=object->Y;
    float reach=std::fabs(current_speed*current_speed-object_speed*object_speed)/(p->Acceleration*2.0f)+p->TurnRadius;
    float duration=reach/current_speed,frame=static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>());
    Query_ZF query; leaf_h::Init_Sentinel_Record(reinterpret_cast<leaf_h::SentinelRecord*>(&query));
    Get_Type_Dimensions_YX(object->Type,&query.Width,&query.Height);
    query.Id=p->Id; query.OtherId=p->OtherId; query.X=x; query.Y=y;
    float orientation[4]; float* direction=Degrees_To_Cos_Sin_LB_Entry(object->Orientation,orientation);
    float forward_y=reach*direction[1],forward_x=reach*direction[0];
    auto scan=[&](float step) {
        float degrees=0;
        do {
            float radians=degrees*((pi*2.0f)/360.0f),cosine=Cosine_ZF(radians),sine=Sine_ZF(radians);
            float a=cosine*forward_x-sine*forward_y,b=cosine*forward_y+sine*forward_x;
            query.Cosine=a; query.Sine=b;
            float magnitude=foundation::Square_Root(b*b+a*a);
            if(magnitude!=0.0f) { query.Cosine=static_cast<float>(static_cast<double>(query.Cosine)/static_cast<double>(magnitude)); query.Sine=static_cast<float>(static_cast<double>(query.Sine)/static_cast<double>(magnitude)); }
            query.EndY=query.Y+b; query.EndX=query.X+a;
            query.StartFrame=std::fabs(degrees/p->TurnRate)+frame; query.EndFrame=query.StartFrame+duration;
            bool second=p->OtherGrid && (p->Mask&0x3e);
            std::uint32_t result=Query_Swept_Ellipse_YW(p->Grid,&query);
            if(second) { Query_ZF copy; leaf::Copy_Ellipse_Query_Record_T(&copy,&query); copy.Height+=*engine::config::Game_Constants_Field<float,0x1414>(); result|=Query_Swept_Ellipse_YW(p->OtherGrid,&copy); }
            if(!(p->Mask&result)) break;
            degrees+=step;
        } while(step>0?degrees<180.0f:degrees> -180.0f);
        return (step>0?degrees<180.0f:degrees> -180.0f)?degrees:0.0f;
    };
    p->PositiveAngle=scan(10.0f); p->NegativeAngle=scan(-10.0f);
}
REIMPL_REPLACE(0x14059d4a0,leaf::Prepare_Projectile_Turn_ZF);
}

#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include <cstring>
namespace {
struct Definition_ZF;
struct Definition_Link_ZF { std::uint64_t Tag; Definition_ZF* Type; };
static_assert(sizeof(Definition_Link_ZF)==0x10);
static_assert(offsetof(Definition_Link_ZF,Type)==8);
struct Definition_Dynamic_ZF { void* Vtable; void** Items; std::int32_t Count; std::uint32_t CapacityFlags; };
static_assert(offsetof(Definition_Dynamic_ZF,Items)==8);
static_assert(offsetof(Definition_Dynamic_ZF,Count)==0x10);
static_assert(offsetof(Definition_Dynamic_ZF,CapacityFlags)==0x14);
static_assert(sizeof(Definition_Dynamic_ZF)==0x18);
struct Definition_Flags_ZF { std::uint8_t First,Second; std::uint8_t Pad02[3]; std::uint8_t Sixth; };
static_assert(offsetof(Definition_Flags_ZF,Second)==1);
static_assert(offsetof(Definition_Flags_ZF,Sixth)==5);
struct Definition_Script_ZF { std::uint8_t Pad00[0x122]; std::uint8_t Ready; };
static_assert(offsetof(Definition_Script_ZF,Ready)==0x122);
struct Definition_Weapon_ZF { std::uint8_t Pad00[0x23c]; float Range; };
static_assert(offsetof(Definition_Weapon_ZF,Range)==0x23c);
struct Definition_Final_ZF { std::uint8_t Pad00[0xe3]; std::uint8_t Ready; };
static_assert(offsetof(Definition_Final_ZF,Ready)==0xe3);
struct Definition_Dependency_ZF { std::uint64_t Tag; Definition_ZF* Type; std::uint64_t Tail; };
static_assert(sizeof(Definition_Dependency_ZF)==0x18);
static_assert(offsetof(Definition_Dependency_ZF,Type)==8);
struct Definition_Pair_ZF { game_stl::String First,Second; void* FirstValue; void* SecondValue; };
static_assert(sizeof(Definition_Pair_ZF)==0x50);
static_assert(offsetof(Definition_Pair_ZF,First)==0);
static_assert(offsetof(Definition_Pair_ZF,Second)==0x20);
static_assert(offsetof(Definition_Pair_ZF,FirstValue)==0x40);
static_assert(offsetof(Definition_Pair_ZF,SecondValue)==0x48);
// GameObjectTypeClass: fields are the loads/stores in 140377500.
struct Definition_ZF {
    std::uint8_t Pad0[0x21];
    std::uint8_t SkipDependencies;
    std::uint8_t Pad22[0x2];
    std::uint8_t Category;
    std::uint8_t Pad25[0x4];
    std::uint8_t IsSquadronChild;
    std::uint8_t IsCompanyChild;
    std::uint8_t Pad2b[0x3c];
    std::uint8_t WeightChildren;
    std::uint8_t Pad68[0x258];
    Definition_Dynamic_ZF TextureReferences;
    std::uint8_t Pad2d8[0x48];
    game_stl::String FirstName;
    std::uint32_t FirstIndex;
    std::uint8_t Pad344[0x4];
    game_stl::String SecondName;
    std::uint32_t SecondIndex;
    std::uint8_t Pad36c[0x10];
    float MinimumExtent;
    std::uint8_t Pad380[0xc];
    float MinimumScale;
    std::uint8_t Pad390[0x1c];
    float MaximumExtent;
    std::uint8_t Pad3b0[0x4];
    float Extent;
    std::uint8_t Pad3b8[0x14c];
    float Range;
    std::uint8_t Pad508[0x140];
    float MinimumRadius;
    std::uint8_t Pad64c[0x8c];
    game_stl::String* Categories;
    std::int32_t CategoryCount;
    std::uint8_t Pad6e4[0x7c];
    Definition_Flags_ZF* FirstFlags;
    std::uint8_t Pad768[0x8];
    Definition_Flags_ZF* SecondFlags;
    std::uint8_t Pad778[0x18];
    Definition_Flags_ZF* ScaleFlags;
    std::uint8_t Pad798[0xd4];
    std::int32_t Cost;
    std::uint8_t Pad870[0xc8];
    Definition_Link_ZF* Parents;
    std::int32_t ParentCount;
    std::uint8_t Pad944[0x14];
    Definition_Link_ZF* Companies;
    std::int32_t CompanyCount;
    std::uint8_t Pad964[0x14];
    Definition_Link_ZF* Squadrons;
    std::int32_t SquadronCount;
    std::uint8_t Pad984[0x14c];
    game_stl::Vector<Definition_Dependency_ZF> Dependencies[6];
    std::uint8_t Padb60[0x290];
    float Weight;
    std::uint8_t Paddf4[0xc];
    game_stl::Vector<game_stl::String> Names;
    std::uint8_t Pade18[0x8];
    game_stl::String* WeaponNames;
    std::int32_t WeaponNameCount;
    std::uint8_t Pade2c[0xc];
    void** Weapons;
    std::int32_t WeaponCount;
    std::uint32_t WeaponCapacityFlags;
    std::uint8_t Pade48[0xa8];
    game_stl::Vector<void*> ResolvedNames;
    std::uint8_t Padf08[0x630];
    game_stl::Vector<Definition_Pair_ZF> Pairs;
    std::uint8_t Pad1550[0xf8];
    std::uint64_t Mask1;
    std::uint64_t Mask2;
    std::uint64_t Mask3;
    std::uint8_t Pad1660[0x2c];
    std::int32_t DefaultZero;
    std::uint8_t Pad1690[0x468];
    Definition_Script_ZF* Script;
    std::uint8_t Pad1b00[0x298];
    game_stl::String FirstCRCName;
    std::uint32_t FirstCRC;
    std::uint8_t Pad1dbc[0x4];
    game_stl::String SecondCRCName;
    std::uint32_t SecondCRC;
    std::uint8_t Pad1de4[0x60];
    std::int32_t ActiveChildren;
    std::uint8_t Pad1e48[0x2e0];
    std::int32_t FirstLimit;
    std::int32_t SecondLimit;
    std::uint8_t Pad2130[0x1c0];
    Definition_Final_ZF* Final;
};
static_assert(offsetof(Definition_ZF,SkipDependencies)==0x21);
static_assert(offsetof(Definition_ZF,Category)==0x24);
static_assert(offsetof(Definition_ZF,IsSquadronChild)==0x29);
static_assert(offsetof(Definition_ZF,IsCompanyChild)==0x2a);
static_assert(offsetof(Definition_ZF,WeightChildren)==0x67);
static_assert(offsetof(Definition_ZF,TextureReferences)==0x2c0);
static_assert(offsetof(Definition_ZF,FirstName)==0x320);
static_assert(offsetof(Definition_ZF,FirstIndex)==0x340);
static_assert(offsetof(Definition_ZF,SecondName)==0x348);
static_assert(offsetof(Definition_ZF,SecondIndex)==0x368);
static_assert(offsetof(Definition_ZF,MinimumExtent)==0x37c);
static_assert(offsetof(Definition_ZF,MinimumScale)==0x38c);
static_assert(offsetof(Definition_ZF,MaximumExtent)==0x3ac);
static_assert(offsetof(Definition_ZF,Extent)==0x3b4);
static_assert(offsetof(Definition_ZF,Range)==0x504);
static_assert(offsetof(Definition_ZF,MinimumRadius)==0x648);
static_assert(offsetof(Definition_ZF,Categories)==0x6d8);
static_assert(offsetof(Definition_ZF,CategoryCount)==0x6e0);
static_assert(offsetof(Definition_ZF,FirstFlags)==0x760);
static_assert(offsetof(Definition_ZF,SecondFlags)==0x770);
static_assert(offsetof(Definition_ZF,ScaleFlags)==0x790);
static_assert(offsetof(Definition_ZF,Cost)==0x86c);
static_assert(offsetof(Definition_ZF,Parents)==0x938);
static_assert(offsetof(Definition_ZF,ParentCount)==0x940);
static_assert(offsetof(Definition_ZF,Companies)==0x958);
static_assert(offsetof(Definition_ZF,CompanyCount)==0x960);
static_assert(offsetof(Definition_ZF,Squadrons)==0x978);
static_assert(offsetof(Definition_ZF,SquadronCount)==0x980);
static_assert(offsetof(Definition_ZF,Dependencies)==0xad0);
static_assert(offsetof(Definition_ZF,Weight)==0xdf0);
static_assert(offsetof(Definition_ZF,Names)==0xe00);
static_assert(offsetof(Definition_ZF,WeaponNames)==0xe20);
static_assert(offsetof(Definition_ZF,WeaponNameCount)==0xe28);
static_assert(offsetof(Definition_ZF,Weapons)==0xe38);
static_assert(offsetof(Definition_ZF,WeaponCount)==0xe40);
static_assert(offsetof(Definition_ZF,WeaponCapacityFlags)==0xe44);
static_assert(offsetof(Definition_ZF,ResolvedNames)==0xef0);
static_assert(offsetof(Definition_ZF,Pairs)==0x1538);
static_assert(offsetof(Definition_ZF,Mask1)==0x1648);
static_assert(offsetof(Definition_ZF,Mask2)==0x1650);
static_assert(offsetof(Definition_ZF,Mask3)==0x1658);
static_assert(offsetof(Definition_ZF,DefaultZero)==0x168c);
static_assert(offsetof(Definition_ZF,Script)==0x1af8);
static_assert(offsetof(Definition_ZF,FirstCRCName)==0x1d98);
static_assert(offsetof(Definition_ZF,FirstCRC)==0x1db8);
static_assert(offsetof(Definition_ZF,SecondCRCName)==0x1dc0);
static_assert(offsetof(Definition_ZF,SecondCRC)==0x1de0);
static_assert(offsetof(Definition_ZF,ActiveChildren)==0x1e44);
static_assert(offsetof(Definition_ZF,FirstLimit)==0x2128);
static_assert(offsetof(Definition_ZF,SecondLimit)==0x212c);
static_assert(offsetof(Definition_ZF,Final)==0x22f0);

std::int32_t Definition_Mode_ZF() { auto* mode=*engine::modes::Manager_Field<Mode_ZF*,0x38>(); return mode?Mode_Kind_ZF(mode):*engine::modes::Manager_Field<std::int32_t,0x1c>(); }
float Definition_Weight_ZF(Definition_ZF* type,std::int32_t mode) {
    if(!mode) return type->Weight;
    std::int32_t count=type->CompanyCount; auto* children=type->Companies;
    if(count<=0) { count=type->SquadronCount; children=type->Squadrons; if(count<=0) return type->Weight; }
    if(!children[0].Type->WeightChildren) return type->Weight;
    float ratio=static_cast<float>(type->ActiveChildren)/static_cast<float>(count);
    if(0.0f>ratio) return 0.0f*type->Weight;
    return (1.0f<ratio?1.0f:ratio)*type->Weight;
}
float Definition_Scale_ZF(std::int32_t mode) {
    float factor=1.0f;
    if(mode==2) factor=*engine::config::Game_Constants_Field<float,0x15c0>();
    else if(mode==1) factor=*engine::config::Game_Constants_Field<float,0x15c4>();
    else if(mode==0) factor=*engine::config::Game_Constants_Field<float,0x15bc>();
    return factor* *(&engine::gameobject::Definition_Scale());
}
std::int32_t Definition_Capacity_ZF(std::uint32_t flags) { return static_cast<std::int32_t>(flags<<1)>>1; }
}
namespace leaf {
void Free_Definition_Weapons_ZF(void* self) {
    auto* type=static_cast<Definition_ZF*>(self);
    if(!type->Weapons) return;
    if(type->WeaponCapacityFlags&0x80000000u) {
        HeapFree(GetProcessHeap(),0,type->Weapons);
    } else game_stl::Game_Delete(type->Weapons,0);
    type->WeaponCapacityFlags&=0x80000000u; type->Weapons=nullptr; type->WeaponCount=0;
}
void Add_Definition_Weapon_ZF(void* self,void* weapon) {
    auto* type=static_cast<Definition_ZF*>(self);
    std::int32_t capacity=Definition_Capacity_ZF(type->WeaponCapacityFlags),index=type->WeaponCount;
    if(index>=capacity) {
        std::int32_t growth=capacity/10; if(growth<10) growth=10;
        std::int32_t wanted=static_cast<std::int32_t>(static_cast<std::uint32_t>(capacity)+static_cast<std::uint32_t>(growth));
        if(!wanted) { if(type->Weapons) { Free_Definition_Weapons_ZF(type); index=0; } }
        else {
            bool heap=(type->WeaponCapacityFlags&0x80000000u)!=0;
            std::uint64_t count=static_cast<std::uint64_t>(static_cast<std::int64_t>(wanted));
            std::uint64_t bytes=count>UINT64_MAX/8?UINT64_MAX:count*8;
            void** data;
            if(heap) {
                HANDLE handle=GetProcessHeap();
                if(type->Weapons) data=static_cast<void**>(HeapReAlloc(handle,0,type->Weapons,count*8));
                else data=static_cast<void**>(HeapAlloc(handle,0,count*8));
            } else {
                data=static_cast<void**>(foundation::Allocate(bytes));
                if(type->Weapons) { std::int32_t copy=Definition_Capacity_ZF(type->WeaponCapacityFlags); if(wanted<copy) copy=wanted; for(std::int32_t i=0;i<copy;++i) data[i]=type->Weapons[i]; game_stl::Game_Delete(type->Weapons,0); }
            }
            bool had_data=type->Weapons!=nullptr; type->Weapons=data;
            type->WeaponCapacityFlags=(type->WeaponCapacityFlags&0x80000000u)|(static_cast<std::uint32_t>(wanted)&0x7fffffffu);
            index=had_data?(type->WeaponCount<wanted?type->WeaponCount:wanted):0; type->WeaponCount=index;
        }
    }
    type->Weapons[index]=weapon; ++type->WeaponCount;
}
}
namespace leaf {
void Resolve_Type_Definitions_ZF(void* self) {
    auto* type=static_cast<Definition_ZF*>(self);
    if(type->DefaultZero== -1) type->DefaultZero=0;
    if(type->Cost<0) {
        std::uint32_t cost=0;
        if(type->ParentCount>0 && type->Parents[0].Type) cost=static_cast<std::uint32_t>(type->Parents[0].Type->Cost);
        for(std::int32_t i=0;i<type->CompanyCount;++i) cost+=static_cast<std::uint32_t>(type->Companies[i].Type->Cost);
        for(std::int32_t i=0;i<type->SquadronCount;++i) cost+=static_cast<std::uint32_t>(type->Squadrons[i].Type->Cost);
        type->Cost=static_cast<std::int32_t>(cost);
    }
    // GameModeClass slot 28 (+e0) returns the mode; call sites
    // 14037773c/86c/91f/997. LuaValue slot 1 releases at 140377eb0/fe4.
    std::int32_t count=type->CompanyCount;
    if(count>0) {
        std::uint64_t first=0,second=0,third=0; float weight=0;
        for(std::int32_t i=0;i<count;++i) { auto* child=type->Companies[i].Type; first|=child->Mask1; second|=child->Mask2; third|=child->Mask3; child->IsCompanyChild=1; weight+=Definition_Weight_ZF(child,Definition_Mode_ZF()); }
        type->Weight=weight; type->Mask1=first; type->Mask2=second; type->Mask3=third;
    }
    count=type->SquadronCount;
    if(count>0) {
        std::uint64_t first=0,second=0; float weight=0,minimum=1.0e18f,scale=1.0e18f,minimum_radius=1.0e18f,maximum=0;
        for(std::int32_t i=0;i<count;++i) {
            auto* child=type->Squadrons[i].Type; first|=child->Mask1; second|=child->Mask2; child->IsSquadronChild=1;
            std::int32_t mode=Definition_Mode_ZF(); weight+=Definition_Weight_ZF(child,mode);
            auto* flags=child->ScaleFlags; float factor=1;
            if(!(flags->Second&1)) { factor=Definition_Scale_ZF(Definition_Mode_ZF()); flags=child->ScaleFlags; }
            float extent=factor*child->Extent;
            minimum=minimum<child->MinimumExtent?minimum:child->MinimumExtent;
            maximum=maximum>extent?maximum:extent;
            factor=1; if(!(flags->Second&1)) factor=Definition_Scale_ZF(Definition_Mode_ZF());
            float child_scale=factor*child->MinimumScale;
            minimum_radius=minimum_radius<child->MinimumRadius?minimum_radius:child->MinimumRadius;
            type->Category=child->Category; scale=scale<child_scale?scale:child_scale;
        }
        type->Weight=weight; type->MinimumRadius=minimum_radius; type->MinimumExtent=minimum;
        type->MaximumExtent=maximum; type->MinimumScale=scale; type->Extent=maximum; type->Mask1=first; type->Mask2=second;
    }
    type->ResolvedNames.Last=type->ResolvedNames.First;
    std::int32_t names=static_cast<std::int32_t>(type->Names.Last-type->Names.First);
    auto append=[&](void* value) { auto& v=type->ResolvedNames; if(v.Last==v.End) Insert_Qword_Memmove_SY(&v,v.Last,&value); else *v.Last++=value; };
    if(!names) {
        auto* value=static_cast<game_stl::String*>(First_Element_With_Flag_108((&engine::factions::Primary())));
        if(value) {
            game_stl::String text; game_stl::Construct_Empty(&text); Assign_String_TA(&text,value->c_str(),std::strlen(value->c_str()));
            auto& v=type->Names;
            if(v.Last==v.End) { Insert_String_Move_Reallocate_TD(&v,v.Last,&text); game_stl::Tidy(&text); }
            else { *v.Last=text; ++v.Last; }
            append(value);
        }
    } else if(names>0) for(std::int32_t i=0;i<names;++i) { void* value=Find_Named_Element_Entry((&engine::factions::Primary()),&type->Names.First[i]); if(value) append(value); }
    Free_Definition_Weapons_ZF(type); Tidy_Texture_References_OU(&type->TextureReferences);
    std::int32_t weapons=type->WeaponNameCount;
    for(std::int32_t i=0;i<weapons;++i) {
        void* weapon=Lookup_Type_Name_KL(engine::resources::Hardpoints(),&type->WeaponNames[i]); if(!weapon) continue;
        Add_Definition_Weapon_ZF(type,weapon);
        auto& v=type->TextureReferences; std::int32_t capacity=Definition_Capacity_ZF(v.CapacityFlags);
        if(v.Count>=capacity) { std::int32_t growth=capacity/10; if(growth<10) growth=10; Resize_Texture_References_PO(&v,static_cast<std::int32_t>(static_cast<std::uint32_t>(growth)+static_cast<std::uint32_t>(capacity)),0,1); }
        std::int32_t index=v.Count; void** items=v.Items; ++v.Count;
        if(items[index]) { Release_ZF(items[index]); items[index]=nullptr; }
        bool include=true; std::int32_t categories=type->CategoryCount;
        for(std::int32_t j=0;j<categories;++j) if(!foundation::Compare_Case_Insensitive("WEAPON",type->Categories[j].c_str())) { include=false; break; }
        if(include) { float range=static_cast<Definition_Weapon_ZF*>(weapon)->Range; type->Range=type->Range>range?type->Range:range; }
    }
    if(type->Script && type->Script->Ready) { void* result; Invoke_Named_Callback_YW(type->Script,&result,engine::lua::callback_names::Base_Definitions,nullptr,0); Release_ZF(result); }
    if(!type->SkipDependencies) for(std::uint32_t category=0;category<6;++category) {
        auto& v=type->Dependencies[category];
        for(std::uint32_t i=0;i<static_cast<std::uint64_t>(v.Last-v.First);++i) if(v.First[i].Type) Add_Type_Dependency(v.First[i].Type,self,category);
    }
    for(std::uint32_t i=0;i<static_cast<std::uint64_t>(type->Pairs.Last-type->Pairs.First);++i) {
        type->Pairs.First[i].FirstValue=nullptr; type->Pairs.First[i].SecondValue=nullptr;
        void* first=Find_Name_Record_String_BX(foundation::Type_Directory_Field<void,0x0>(),reinterpret_cast<const std::string*>(&type->Pairs.First[i].First));
        if(first) { void* second=Find_Name_Value_Sentinel18_Pointer_Entry(audio::Primary_Sound_Manager_Field<void,0x0>(),&type->Pairs.First[i].Second); if(second) { type->Pairs.First[i].FirstValue=first; type->Pairs.First[i].SecondValue=second; } }
    }
    if(type->FirstCRCName.Size) type->FirstCRC=crc32_bytes_Entry(type->FirstCRCName.c_str(),static_cast<std::uint32_t>(type->FirstCRCName.Size),0);
    if(type->SecondCRCName.Size) type->SecondCRC=crc32_bytes_Entry(type->SecondCRCName.c_str(),static_cast<std::uint32_t>(type->SecondCRCName.Size),0);
    if(type->FirstName.Size) type->FirstIndex=Lookup_Name_Index_KL(engine::graphics::Shadow_Materials(),&type->FirstName);
    if(type->SecondName.Size) type->SecondIndex=Lookup_Name_Index_KL(engine::graphics::Shadow_Materials(),&type->SecondName);
    if((type->SecondFlags->Sixth&0x10) && type->FirstLimit) type->FirstLimit=0;
    if((type->FirstFlags->Sixth&0x10) && type->SecondLimit) type->SecondLimit=0;
    if(type->Final) type->Final->Ready=1;
}
REIMPL_REPLACE(0x140377500,leaf::Resolve_Type_Definitions_ZF);
}
