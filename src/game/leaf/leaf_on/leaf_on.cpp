#include "game/leaf/leaf_w/leaf_api_w.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/modes/manager.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/render/teletype_text.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/render/simple_scene_membership.hpp"
#include "game/render/light_source.hpp"
// Indirect recovery group on. Descriptive method names where original symbols are absent.
#include "game/events/ev_d/object_lookup_access.hpp"
#include "core/hook.hpp"
#include "leaf_api_on.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_mu/leaf_api_mu.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_no/leaf_api_no.hpp"
#include "game/leaf/leaf_nq/leaf_api_nq.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/lua/lua_a/leaf_api_lua_a.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <xmmintrin.h>
#include <emmintrin.h>

namespace {
#define FIELD(T,M,O) static_assert(offsetof(T,M)==O)
template<class F> F Slot(void* object, std::size_t slot) { return (*static_cast<F**>(object))[slot]; }
// RefCountClass slot 1: 1401f92c0 consumes this only, returns EAX.
// alAnim, alEmitter, alHModel and alD3dEffect inherit this implementation.
void Release(void* object) { Slot<std::uint32_t(*)(void*)>(object,1)(object); }
struct DynamicReferences { void* VTable; void** Data; std::int32_t Count; std::uint32_t Capacity; };
FIELD(DynamicReferences,Data,8); FIELD(DynamicReferences,Count,0x10);
struct AssetNode { AssetNode* Next; std::uint8_t Pad8[0x28]; void* Resource; };
FIELD(AssetNode,Next,0); FIELD(AssetNode,Resource,0x30);
// alAssetManager: arrays populated by 140142170 / 140143190, hash by 140141fc0.
struct AssetManager {
    std::uint8_t Pad0[8]; DynamicReferences Models,Animations,Emitters;
    std::uint8_t HashPrefix[8]; AssetNode* Head; std::uint8_t Pad60[0x30];
    std::uint8_t References[0x18];
};
FIELD(AssetManager,Models,8); FIELD(AssetManager,Animations,0x20); FIELD(AssetManager,Emitters,0x38);
FIELD(AssetManager,HashPrefix,0x50); FIELD(AssetManager,Head,0x58); FIELD(AssetManager,References,0x90);
void ClearReferences(DynamicReferences* vector) {
    for(std::int32_t i=0;i<vector->Count;++i) {
        if(vector->Data[i]) { Release(vector->Data[i]); vector->Data[i]=nullptr; }
        vector->Data[i]=nullptr;
    }
    leaf::Reset_Pointer_Vector_Storage_CE(vector);
}
// alLightSource RTTI 1408196a0; destructor establishes all three subobject vptrs.
struct Light {
    void* VTable; std::uint8_t Pad8[8]; void* LinksVTable; std::uint8_t Pad18[8];
    void* CullVTable; std::uint8_t Pad28[0xa0]; game_stl::String Name;
    std::uint8_t PadE8[0x38]; void* Reference;
};
FIELD(Light,VTable,0); FIELD(Light,LinksVTable,0x10); FIELD(Light,CullVTable,0x20);
FIELD(Light,Name,0xc8); FIELD(Light,Reference,0x120);
// alD3dEffectInstance, RTTI 14081b370; parameter vector from 14018c050.
struct EffectInstance {
    void* VTable; std::uint8_t Pad8[8]; void* LinksVTable; std::uint8_t Pad18[0x18];
    void* Effect; game_stl::Vector<void*> Parameters;
};
FIELD(EffectInstance,VTable,0); FIELD(EffectInstance,LinksVTable,0x10);
FIELD(EffectInstance,Effect,0x30); FIELD(EffectInstance,Parameters,0x38);
// alRenderable's intrusive member is at +10; alScene uses the same member layout.
struct SceneMember { std::uint8_t ObjectPrefix[0x10]; std::uint8_t Membership[0x20]; };
FIELD(SceneMember,Membership,0x10);
struct SceneNode { void* Previous; SceneNode* Next; std::uint8_t Pad10[8]; void* Member; };
FIELD(SceneNode,Next,8); FIELD(SceneNode,Member,0x18);
struct SimpleScene { std::uint8_t Pad0[0x228]; SceneNode Sentinel; std::uint8_t Pad248[0x28]; void* FirstChain; void* SecondChain; };
FIELD(SimpleScene,Sentinel,0x228); FIELD(SimpleScene,FirstChain,0x270); FIELD(SimpleScene,SecondChain,0x278);
struct LuaScriptLayout { std::uint8_t Pad0[0xc8]; ChunkReaderClass* Reader; ChunkWriterClass* Writer; };
FIELD(LuaScriptLayout,Reader,0xc8); FIELD(LuaScriptLayout,Writer,0xd0);
struct LuaCallbackValue { void* Variable; void* MainThread; };
FIELD(LuaCallbackValue,Variable,0); FIELD(LuaCallbackValue,MainThread,8);
struct UserValue { std::uint8_t Pad0[0x20]; std::int32_t Serializable; };
FIELD(UserValue,Serializable,0x20);
struct Color { float R,G,B,A; };
static_assert(sizeof(Color)==0x10); FIELD(Color,A,0xc);
// TeletypeTextClass (14085a178), foreground and background transition colors.
struct Teletype {
    std::uint8_t Pad0[0xa0]; Color Current,Previous; void* Rectangle;
    std::uint8_t PadC8[8]; std::uint8_t Transition; std::uint8_t PadD1[0xb];
    Color Target,SecondaryTarget; std::uint8_t PadFC[0x24]; std::uint8_t SecondaryRectangle[0x90];
};
FIELD(Teletype,Current,0xa0); FIELD(Teletype,Previous,0xb0); FIELD(Teletype,Rectangle,0xc0);
FIELD(Teletype,Transition,0xd0); FIELD(Teletype,Target,0xdc); FIELD(Teletype,SecondaryTarget,0xec); FIELD(Teletype,SecondaryRectangle,0x120);
struct ModifierNode {
    ModifierNode* Next; ModifierNode* Previous; std::uint8_t Kind; std::uint8_t Pad11[0xf];
    std::uint8_t Key[0x18]; std::uint32_t Value; std::uint8_t Pad3C[4];
};
static_assert(sizeof(ModifierNode)==0x40); FIELD(ModifierNode,Next,0); FIELD(ModifierNode,Previous,8);
FIELD(ModifierNode,Kind,0x10); FIELD(ModifierNode,Key,0x20); FIELD(ModifierNode,Value,0x38);
struct ModifierList { ModifierNode* Head; std::uint64_t Count; };
FIELD(ModifierList,Head,0); FIELD(ModifierList,Count,8);
struct PlayerState { std::uint8_t Pad0[0x180]; std::uint8_t Modifiers[0x10]; };
FIELD(PlayerState,Modifiers,0x180);
struct PlayerRequest { std::uint8_t Pad0[0x4c]; std::int32_t Player; std::uint8_t Pad50[0x18]; void* Key; };
FIELD(PlayerRequest,Player,0x4c); FIELD(PlayerRequest,Key,0x68);
struct ScreenDimensions { std::uint8_t Pad0[0x2e0]; float Width,Height; };
FIELD(ScreenDimensions,Width,0x2e0); FIELD(ScreenDimensions,Height,0x2e4);
struct SceneHolder { void* Scene; };
FIELD(SceneHolder,Scene,0);
// ModelComponentClass's hierarchy, parent component, bone index and flags.
struct ModelComponent {
    std::uint8_t Pad0[0x80]; ScreenDimensions* Dimensions; ModelComponent* Parent;
    std::uint8_t Pad90[0x10]; std::int32_t Bone; std::uint8_t PadA4[0x1c]; std::uint8_t Flags;
    std::uint8_t PadC1[7]; SceneHolder* Scene;
};
FIELD(ModelComponent,Dimensions,0x80); FIELD(ModelComponent,Parent,0x88); FIELD(ModelComponent,Bone,0xa0);
FIELD(ModelComponent,Flags,0xc0); FIELD(ModelComponent,Scene,0xc8);
struct Matrix { float M[3][4]; };
static_assert(sizeof(Matrix)==0x30);
struct Player { std::uint8_t Pad0[0x68]; void* Identity; };
FIELD(Player,Identity,0x68);
struct PerceptionContext { std::uint8_t Pad0[0x50]; Player* Owner; };
FIELD(PerceptionContext,Owner,0x50);
struct PerceptionArgument { std::uint8_t Pad0[0x58]; PerceptionContext* Context; };
FIELD(PerceptionArgument,Context,0x58);
struct EvaluatorObject { std::uint8_t Pad0[0x98]; void* Object; };
FIELD(EvaluatorObject,Object,0x98);
struct ObjectWithGroups { std::uint8_t Pad0[0xd0]; void* Groups; };
FIELD(ObjectWithGroups,Groups,0xd0);
// GameObjectClass/IRootClass primary slot 2: 140395ac0, (self,int32)->interface.
void* Interface(void* object,std::int32_t id) { return Slot<void*(*)(void*,std::int32_t)>(object,2)(object,id); }
bool ReadIndex(void* argument,std::uint32_t& index) { index=0xffffffffU; leaf::Lookup_Lua_Dword_NL(argument,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43ed0>(),&index); return index!=0xffffffffU; }
bool SameOwner(EvaluatorObject* e,void* argument) {
    void* behavior=Interface(e->Object,3);
    void* owner=reimpl::original<void*(*)(void*,void*)>(0x1403f85e0)(behavior,e->Object);
    return owner==static_cast<PerceptionArgument*>(argument)->Context->Owner->Identity;
}
struct RootEvaluator { std::uint8_t Pad0[0x88]; std::int32_t Token; std::uint8_t Pad8C[4]; game_stl::String Name; };
FIELD(RootEvaluator,Token,0x88); FIELD(RootEvaluator,Name,0x90);
struct CableState { std::uint8_t Pad0[0x138]; std::int32_t Mode; std::uint8_t Pad13C[4]; std::int32_t TargetId; };
FIELD(CableState,Mode,0x138); FIELD(CableState,TargetId,0x140);
struct AbilityObject { std::uint8_t Pad0[0x50]; std::int32_t Id; std::uint8_t Pad54[0xac]; CableState* Cable; };
FIELD(AbilityObject,Id,0x50); FIELD(AbilityObject,Cable,0x100);
struct NamedAbility { std::uint8_t Pad0[0x18]; game_stl::String Name; };
FIELD(NamedAbility,Name,0x18);
struct KeyId { std::uint8_t Pad0[0x10]; std::int32_t Id; };
FIELD(KeyId,Id,0x10);
struct KeyEntry { KeyId** Data; std::uint64_t Count; };
FIELD(KeyEntry,Data,0); FIELD(KeyEntry,Count,8);
struct ModeRegistry { std::uint8_t Pad0[0x18]; void* Registry; };
FIELD(ModeRegistry,Registry,0x18);
} // namespace

namespace leaf {

void* alLightSource_Destroy_ON(void* self) {
 return engine::graphics::Destroy_Light(self);
}
std::uint32_t alSimpleScene_Query_ON(void* self,void* query) {return engine::graphics::Intersect_Simple_Scene(self,query);}

std::uint32_t Lua_User_Value_Callback_ON(void* state,std::int32_t mode,std::uintptr_t,void* value,std::uint64_t bytes,void* script) {
    // LuaVar slot 4: LuaScriptClass 140245770 / LuaUserVar 140245780,
    // pointer(this), with parent chain declared in lua_script.hpp.
    auto* var=static_cast<luascript::LuaVar*>(script);
    if(!var || !luascript::Is_Kind_Of(var,0x140a15740)) script=nullptr;
    reimpl::original<void(*)(void*,std::uint64_t)>(0x1402488a0)(script,reinterpret_cast<std::uint64_t>(state));
    auto* script_layout=static_cast<LuaScriptLayout*>(script);
    auto* out=static_cast<LuaCallbackValue*>(value);
    if(mode==0) {
        std::memset(value,0,static_cast<std::size_t>(bytes));
        auto* reader=script_layout->Reader;
        reader->Close_Chunk(); reader->Open_Chunk();
        out->MainThread=get_main_thread(static_cast<lua50::lua_State*>(state));
        Load_Lua_User_Value_NO(reader,script,reinterpret_cast<void**>(out),out);
        reader->Close_Chunk(); reader->Open_Chunk(); return 1;
    }
    var=static_cast<luascript::LuaVar*>(out->Variable);
    if(!var || !luascript::Is_Kind_Of(var,0x140a157a0) || !static_cast<UserValue*>(out->Variable)->Serializable) return 0;
    if(mode!=1) {
        auto* writer=script_layout->Writer;
        writer->End_Chunk(); writer->Begin_Chunk(0x37);
        Save_Lua_User_Variable_MU(writer,script,var);
        writer->End_Chunk(); writer->Begin_Chunk(0x3f);
    }
    return 1;
}
REIMPL_REPLACE(0x14024bce0,leaf::Lua_User_Value_Callback_ON);

std::uintptr_t TeletypeTextClass_Set_Color_ON(void* self,const void* raw) {return engine::graphics::Set_Teletype_Text_Color(self,raw);}
REIMPL_REPLACE(0x140278b90,leaf::TeletypeTextClass_Set_Color_ON);

std::uint32_t Player_Modifier_State_ON(void* self) {
    void* global=engine::modes::Manager_Field<void,0x0>();
    if(reimpl::original<bool(*)(void*)>(0x14028b060)(global)) return 1;
    if(reimpl::original<bool(*)(void*)>(0x14028af80)(global)) return 1;
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    // GameModeClass slot 28: Land 14018ceb0, Space 14018cec0,
    // Galactic 14017d070: uint32(this).
    if(Slot<std::uint32_t(*)(void*)>(mode,28)(mode)!=1) return 1;
    auto* request=static_cast<PlayerRequest*>(self);
    if(static_cast<std::uint8_t>(GameModeClass_Player_Boolean_OJ(*engine::modes::Manager_Field<void*,0x38>(),request->Player))!=1) {
        return leaf::Pointer_List_Does_Not_Contain_W(engine::tutorial::Field<void>(0x0),request->Key)?0U:1U;
    }
    mode=*engine::modes::Manager_Field<void*,0x38>();
    // GameModeClass slot 68: Land 1403b7d40 / Space 1404d7610,
    // pointer(this,int32 player); Galactic 14017d070 returns null.
    auto* state=Slot<PlayerState*(*)(void*,std::int32_t)>(mode,68)(mode,request->Player);
    if(!state) return 1;
    ModifierList list;
    list.Count=0;
    list.Head=static_cast<ModifierNode*>(game_stl::Game_New(0x40));
    list.Head->Next=list.Head; list.Head->Previous=list.Head;
    Copy_Key_Record_List_JK(state->Modifiers,&list);
    std::uint32_t result=3;
    for(auto* n=list.Head->Next;n!=list.Head;n=n->Next) if(n->Kind==1) { result=n->Value; break; }
    auto* head=list.Head;
    head->Previous->Next=nullptr;
    for(auto* n=head->Next;n;) { auto* next=n->Next; Clear_Object_Key_Record(n->Key); game_stl::Game_Delete(n,0x40); n=next; }
    game_stl::Game_Delete(head,0x40);
    return result;
}
REIMPL_REPLACE(0x1402825e0,leaf::Player_Modifier_State_ON);

std::uintptr_t ModelComponentClass_Update_Screen_Bounds_ON(void* self) {
    auto* c=static_cast<ModelComponent*>(self);
    if(c->Flags&2) return 0;
    auto* parent=c->Parent;
    if(parent && reimpl::original<bool(*)(void*)>(0x14034ce60)(parent)) return 1;
    if(!c->Scene || c->Bone==-1) return 0;
    void* model=game::Get_Hierarchy_Model(parent->Scene);
    Matrix matrix; // rsp+40..70: 0x30 bytes, written by 14012d2c0.
    alHModel_Copy_Matrix_NF(model,c->Bone,&matrix);
    float point[3]={matrix.M[0][3],matrix.M[1][3],matrix.M[2][3]};
    auto* dimensions=c->Dimensions;
    if(!dimensions) return 0;
    float half_height=(dimensions->Height/768.0f)/2.0f; // 14085d698, 1408007d4.
    float half_width=(dimensions->Width/1024.0f)/2.0f; // 14084e0ac, 1408007d4.
    void* camera=*engine::ui::Command_Bar_At<void*,0x140b28f20>();
    // CameraClass RefCountClass slots 0/1: 1401f92b0 / 1401f92c0.
    if(camera) Slot<std::uint32_t(*)(void*)>(camera,0)(camera);
    float x[2],y[2]; // separate 8-byte home-space locals at rsp+e0 / rsp+d0.
    Project_World_Point_BW(camera,point,x,y,nullptr);
    const float inverted=1.0f-y[0]; // 1407ffaf8.
    const float top=inverted+half_height, bottom=inverted-half_height;
    const float right=x[0]+half_width, left=x[0]-half_width;
    void* scene=c->Scene->Scene;
    void* scene_camera=nullptr;
    // SceneClass slot 9, SimpleScene/RtsScene 140266d00: pointer(this).
    if(scene) scene_camera=Slot<void*(*)(void*)>(scene,9)(scene);
    Set_Transform_Tail(scene_camera,left,right,top,bottom);
    if(camera) return Slot<std::uint32_t(*)(void*)>(camera,1)(camera);
    return 0;
}
REIMPL_REPLACE(0x14034fb10,leaf::ModelComponentClass_Update_Screen_Bounds_ON);

bool Evaluate_Recharge_Remaining_ON(void* self,void* argument,double* result) {
    auto* e=static_cast<EvaluatorObject*>(self); if(!e->Object) return false;
    std::uint32_t index; if(!ReadIndex(argument,index)) return false;
    if(!SameOwner(e,argument)) { *result=0; return true; }
    void* behavior=Interface(e->Object,6);
    float ratio[2]; // original rsp+58..60, first float written by callee.
    if(Get_First_Recharge_Entry_BU(behavior,e->Object,static_cast<std::int32_t>(index),ratio,nullptr,nullptr)) *result=static_cast<double>(1.0f-ratio[0]);
    else *result=0;
    return true;
}
REIMPL_REPLACE(0x14065b800,leaf::Evaluate_Recharge_Remaining_ON);
bool Evaluate_Object_Group_Count_ON(void* self,void* argument,double* result) {
    auto* e=static_cast<EvaluatorObject*>(self); if(!e->Object) return false;
    std::uint32_t index; if(!ReadIndex(argument,index)) return false;
    if(!SameOwner(e,argument)) { *result=0; return true; }
    void* entry=Pointer_Pair_At_38(static_cast<ObjectWithGroups*>(e->Object)->Groups,static_cast<std::int32_t>(index));
    *result=static_cast<double>(static_cast<std::int32_t>(Count_Object_Groups_ML(entry)));
    return true;
}
REIMPL_REPLACE(0x14065b920,leaf::Evaluate_Object_Group_Count_ON);
bool Evaluate_Type_Count_ON(void* self,void* argument,double* result) {
    auto* e=static_cast<EvaluatorObject*>(self); if(!e->Object) return false;
    double requested=1.0; // 140854f30.
    Lookup_Lua_Number_Bits_NL(argument,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43df0>(),reinterpret_cast<std::uint64_t*>(&requested));
    const auto count=_mm_cvttsd_si32(_mm_set_sd(requested+0.5)); // 140854fb0, preserves indefinite conversion.
    if(count<=0) return false;
    void* behavior=Interface(e->Object,3);
    const auto actual=static_cast<std::int32_t>(tiny::Get_Dword_Through_Second<0xb8,0x130>(behavior,e->Object));
    *result=actual<count?0.0:1.0; return true;
}
REIMPL_REPLACE(0x14065c420,leaf::Evaluate_Type_Count_ON);

std::uint8_t RootLookupPerceptualEvaluatorClass_Save_ON(void* self,void* writer,std::uint8_t mode) {
    auto* e=static_cast<RootEvaluator*>(self);
    if(e->Name.Size==0 && e->Token!=-1) {
        game_stl::String temporary; // rsp+20..40, full 0x20-byte string out buffer.
        // EnumConversionClass<PerceptionTokenType> slot 5, 1401dc0c0:
        // (this,String* out,int32 value)->String*; initialized by 14046ea70.
        auto* table=*reinterpret_cast<game::EnumConversionClass<std::int32_t>**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));
        auto* name=table->Enum_To_String(&temporary,e->Token);
        if(&e->Name!=name) {
            game_stl::Tidy(&e->Name);
            std::memcpy(&e->Name,name,0x20);
            game_stl::Construct_Empty(name);
        }
        if(temporary.Capacity>=16) game_stl::Deallocate_Bytes(temporary.Pointer,temporary.Capacity+1);
    }
    auto ok=static_cast<std::uint8_t>(PerceptualEvaluatorClass_Save_NQ(self,writer,mode));
    auto* out=static_cast<ChunkWriterClass*>(writer);
    ok&=static_cast<std::uint8_t>(out->Begin_Chunk(0x10000));
    ok&=static_cast<std::uint8_t>(out->Begin_Micro_Chunk(0));
    ok&=static_cast<std::uint8_t>(out->Write_String(e->Name.c_str(),nullptr));
    ok&=static_cast<std::uint8_t>(out->End_Micro_Chunk());
    ok&=static_cast<std::uint8_t>(out->End_Chunk());
    return ok;
}
REIMPL_REPLACE(0x1406df910,leaf::RootLookupPerceptualEvaluatorClass_Save_ON);
bool CableAttackAbilityClass_Activate_ON(void* self,void* source,void* target) {
    // CableAttackAbilityClass slot 5, 1406f2b40: bool(this,source,target).
    if(!Slot<bool(*)(void*,void*,void*)>(self,5)(self,source,target)) return false;
    if(!CableAttackAbilityClass_Range_Clear_OJ(self,source,target)) return false;
    auto* from=static_cast<AbilityObject*>(source); auto* to=static_cast<AbilityObject*>(target);
    if(from->Cable) {
        auto* state=from->Cable;
        auto* name=&static_cast<NamedAbility*>(self)->Name;
        auto* entry=static_cast<KeyEntry*>(Find_Crc_Keyed_Entry(state,*reinterpret_cast<const std::string*>(name)));
        std::int32_t id;
        if(entry->Count) id=entry->Data[0]->Id;
        else { id=state->TargetId; if(id<0) goto activate; }
        {
            auto* mode=*engine::modes::Manager_Field<ModeRegistry*,0x38>();
            if(collision::Find_Object_By_Id(mode->Registry,static_cast<std::uint32_t>(id))) return true;
        }
    }
activate:
    Apply_Named_Object_Effect(self,source,target,0,0);
    from->Cable->Mode=2; from->Cable->TargetId=to->Id;
    return true;
}
REIMPL_REPLACE(0x1406f2850,leaf::CableAttackAbilityClass_Activate_ON);
// 1406f70a0 was examined but is not registered: at 1406f70fa / 1406f7148,
// Log_Warn_Message_Popup consumes R8/R9 left by the formatting call. Those
// volatile values cannot be reproduced by a C++ caller (see REPORT.txt).
} // namespace leaf

// Native planet evaluator callback ABI adapters.
namespace engine::ai {
bool Planet_Callback_65b800(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Recharge_Remaining_ON(self,context,const_cast<double*>(output)))!=0;}
bool Planet_Callback_65b920(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Object_Group_Count_ON(self,context,const_cast<double*>(output)))!=0;}
bool Planet_Callback_65c420(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Type_Count_ON(self,context,const_cast<double*>(output)))!=0;}
}
