#include "game/ai/land_evaluators.hpp"
#include "game/audio/speech_database.hpp"
#include "game/foundation/type_directory_lifetime.hpp"
#include "game/modes/manager.hpp"
#include "game/input/cursor_manager.hpp"
#include "game/application/menu_text.hpp"
#include "game/application/runtime.hpp"
#include "game/render/scene_end.hpp"
#include "game/render/render_target_state.hpp"
#include "game/render/resource_registry.hpp"
#include "game/render/model_access.hpp"
#include "game/render/device_state.hpp"
#include "game/threading/thread_identity.hpp"
// Indirect-call recovery group os. Original names unknown except RTTI classes.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "leaf_api_os.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_gd/leaf_api_gd.hpp"
#include "game/leaf/leaf_ns/leaf_api_ns.hpp"
#include "game/leaf/leaf_op/leaf_api_op.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_lz/leaf_api_lz.hpp"
#include "game/ability/perceptual_evaluator.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include <winsock2.h>
#include <windows.h>
#include <d3d9.h>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
using Word = std::uintptr_t;
template<class Fn> Fn Slot(void* self, std::size_t slot) { return (*static_cast<Fn**>(self))[slot]; }
using Unary = Word (*)(void*);
// RefCountClass base slots 0/1, 1401f92b0/1401f92c0: uint32 count.
std::uint32_t Release(void* p) { return Slot<std::uint32_t (*)(void*)>(p,1)(p); }
void AddRef(void* p) { Slot<std::uint32_t (*)(void*)>(p,0)(p); }
// RefCountClass secondary bases seen in the two pointer-copy instantiations.
struct Ref_At_18 { std::uint8_t Unknown[0x18]; void* RefVTable; };
struct Ref_At_08 { std::uint8_t Unknown[8]; void* RefVTable; };
static_assert(offsetof(Ref_At_18,RefVTable)==0x18);
static_assert(offsetof(Ref_At_08,RefVTable)==8);
template<class T> void** Copy_References(void** first,void** last,void** out) {
    while(first!=last) {
        void* source=*first;
        if(*out!=source) {
            if(*out) { Release(&static_cast<T*>(*out)->RefVTable); source=*first; }
            *out=source;
            if(source) AddRef(&static_cast<T*>(source)->RefVTable);
        }
        ++first; ++out;
    }
    return out;
}
// alD3dRenderTarget; constructor/deleting destructor 140198790 corroborates.
struct RenderTarget {
    void* VTable; std::uint8_t Pad08[8]; void* Links[2]; void* Resource[3];
    void* Texture; IDirect3DSurface9* Surface;
};
static_assert(offsetof(RenderTarget,VTable)==0);
static_assert(offsetof(RenderTarget,Links)==0x10);
static_assert(offsetof(RenderTarget,Resource)==0x20);
static_assert(offsetof(RenderTarget,Texture)==0x38);
static_assert(offsetof(RenderTarget,Surface)==0x40);
// alD3dDepthBuffer, same surface pair at 38/40.
struct DepthBuffer { std::uint8_t Pad[0x38]; IDirect3DSurface9* Saved; IDirect3DSurface9* Surface; };
static_assert(offsetof(DepthBuffer,Saved)==0x38);
static_assert(offsetof(DepthBuffer,Surface)==0x40);
// alD3dTransitionEffectLinearWipe, ctor 1401b1b10 obtains alD3dEffectInstance via 14013e0f0.
struct Wipe { std::uint8_t Pad[0x20]; float Direction[2]; std::uint8_t Pad28[0x18]; void* Effect; };
static_assert(offsetof(Wipe,Direction)==0x20);
static_assert(offsetof(Wipe,Effect)==0x40);
struct Socket { void* VTable; std::uint8_t Pad08[8]; SOCKET Handle; };
static_assert(offsetof(Socket,VTable)==0);
static_assert(offsetof(Socket,Handle)==0x10);
// Cursor manager: initialized flag, software cursor flags and thread-deferred request.
struct Cursor {
    std::uint8_t Initialized; std::uint8_t Pad1[0x10b9];
    std::uint8_t Hardware, Software, Requested, Deferred;
};
static_assert(offsetof(Cursor,Initialized)==0);
static_assert(offsetof(Cursor,Hardware)==0x10ba);
static_assert(offsetof(Cursor,Software)==0x10bb);
static_assert(offsetof(Cursor,Requested)==0x10bc);
static_assert(offsetof(Cursor,Deferred)==0x10bd);
struct ModelOwner { std::uint8_t Pad[0x48]; void* Model; };
struct TypeInfo { Word ID; TypeInfo* Parent; };
static_assert(offsetof(ModelOwner,Model)==0x48);
static_assert(offsetof(TypeInfo,Parent)==8);
// Animation/locomotion request record, disassembly 140278e80.
struct Request {
    void* Resource; std::uint32_t Value; std::int32_t Indices[3];
    std::uint32_t Count; float Rate; std::uint8_t Enabled; std::uint8_t Pad21[3];
    std::uint32_t Extra[3];
};
static_assert(offsetof(Request,Resource)==0);
static_assert(offsetof(Request,Value)==8);
static_assert(offsetof(Request,Indices)==0xc);
static_assert(offsetof(Request,Count)==0x18);
static_assert(offsetof(Request,Rate)==0x1c);
static_assert(offsetof(Request,Enabled)==0x20);
static_assert(offsetof(Request,Extra)==0x24);
struct PlayerKey { std::uint8_t Pad[0x4c]; std::int32_t Index; };
static_assert(offsetof(PlayerKey,Index)==0x4c);
struct PointerVector { void* VTable; void** Data; std::int32_t Count; std::uint32_t Flags; };
static_assert(sizeof(PointerVector)==0x18);
static_assert(offsetof(PointerVector,VTable)==0);
static_assert(offsetof(PointerVector,Data)==8);
static_assert(offsetof(PointerVector,Count)==0x10);
static_assert(offsetof(PointerVector,Flags)==0x14);
// RtsSceneClass in +fc8, as in 1402fab80; ten alRenderable references, stride 68.
struct RenderRecord { void* Renderable; std::uint8_t Active; std::uint8_t Pad09[0x5f]; };
static_assert(sizeof(RenderRecord)==0x68);
static_assert(offsetof(RenderRecord,Renderable)==0);
static_assert(offsetof(RenderRecord,Active)==8);
struct RenderOwner {
    std::uint8_t Pad0[0xfc8]; void* Scene; std::uint8_t Padfd0[0x2288-0xfd0];
    RenderRecord Records[10]; std::uint8_t Active;
};
static_assert(offsetof(RenderOwner,Scene)==0xfc8);
static_assert(offsetof(RenderOwner,Records)==0x2288);
static_assert(offsetof(RenderOwner,Active)==0x2698);
struct MapOwner {
    std::uint8_t Active; std::uint8_t Pad1[3]; std::uint32_t Count;
    foundation::IdentityMap Map; void* First48; void* Last50; std::uint8_t Pad58[8];
    void* First60; void* Last68; std::uint8_t Pad70[0x10];
    void* Storage; std::uint32_t Used; std::uint32_t Flags;
};
static_assert(offsetof(MapOwner,Active)==0);
static_assert(offsetof(MapOwner,Count)==4);
static_assert(offsetof(MapOwner,Map)==8);
static_assert(offsetof(MapOwner,First48)==0x48);
static_assert(offsetof(MapOwner,Last50)==0x50);
static_assert(offsetof(MapOwner,First60)==0x60);
static_assert(offsetof(MapOwner,Last68)==0x68);
static_assert(offsetof(MapOwner,Storage)==0x80);
static_assert(offsetof(MapOwner,Used)==0x88);
static_assert(offsetof(MapOwner,Flags)==0x8c);
struct BufferOwner {
    std::uint8_t Active; std::uint8_t Pad1[7]; void* Owner; std::uint32_t Count;
    std::uint8_t Pad14[0xc]; void* Storage; std::uint32_t Used; std::uint32_t Flags;
};
static_assert(offsetof(BufferOwner,Active)==0);
static_assert(offsetof(BufferOwner,Owner)==8);
static_assert(offsetof(BufferOwner,Count)==0x10);
static_assert(offsetof(BufferOwner,Storage)==0x20);
static_assert(offsetof(BufferOwner,Used)==0x28);
static_assert(offsetof(BufferOwner,Flags)==0x2c);
Word Free_Buffer(void* data,std::uint32_t flags) {
    if(flags&0x80000000u) {
        auto heap=(*reimpl::at<decltype(&GetProcessHeap)>(reimpl::Import::KERNEL32_GetProcessHeap))();
        return static_cast<std::uint32_t>((*reimpl::at<decltype(&HeapFree)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,data));
    }
    // CRT delete has no semantic return; preserve its residual RAX (indirect rule 5).
    return reimpl::original<Word (*)(void*)>(0x140769c94)(data);
}
struct StoryEvent { void* VTable; std::uint8_t Pad08[0x44]; std::uint8_t Triggered; };
static_assert(offsetof(StoryEvent,Triggered)==0x4c);
struct StoryNode { StoryNode* Next; std::uint8_t Pad08[0x10]; StoryEvent* Event; };
static_assert(offsetof(StoryNode,Next)==0);
static_assert(offsetof(StoryNode,Event)==0x18);
struct StoryPlot { std::uint8_t Pad[0x20]; StoryNode* Head; };
static_assert(offsetof(StoryPlot,Head)==0x20);
// AIDiagnosticsClass, ctor 1405f64f0; its cached AIDiagnosticsNodeClass.
struct Diagnostics { void* VTable; void* Owner; void* Node; };
static_assert(offsetof(Diagnostics,Node)==0x10);
struct MotionState { std::uint8_t Pad0[0x48]; std::int32_t Kind; std::uint8_t Pad4c[0x267]; std::uint8_t Special; };
static_assert(offsetof(MotionState,Kind)==0x48);
static_assert(offsetof(MotionState,Special)==0x2b3);
struct MotionOwner { std::uint8_t Pad0[0xa8]; MotionState* State; };
static_assert(offsetof(MotionOwner,State)==0xa8);
struct Walk { std::uint8_t Pad0[0x28]; MotionOwner* Owner; };
static_assert(offsetof(Walk,Owner)==0x28);
// Perceptual evaluator secondary vtables, RTTI confirmed.
struct LandGameEvaluator { void* VTable; std::uint8_t Pad08[0x10]; void* DiagnosticsVTable; };
struct LandLocationEvaluator {
    void* VTable; std::uint8_t Pad08[0x10]; void* DiagnosticsVTable;
    std::uint8_t Pad20[0x68]; void* LinksVTable;
};
static_assert(offsetof(LandGameEvaluator,VTable)==0);
static_assert(offsetof(LandLocationEvaluator,VTable)==0);
static_assert(offsetof(LandGameEvaluator,DiagnosticsVTable)==0x18);
static_assert(offsetof(LandLocationEvaluator,DiagnosticsVTable)==0x18);
static_assert(offsetof(LandLocationEvaluator,LinksVTable)==0x88);
struct HackTarget { std::uint8_t Pad0[0x110]; void* Team; std::uint8_t Pad118[0x230]; std::uint8_t TeamIndex; };
static_assert(offsetof(HackTarget,Team)==0x110);
static_assert(offsetof(HackTarget,TeamIndex)==0x348);
} // namespace

namespace leaf {
Word Position_Menu_Version_Text_OS() {return engine::application::Position_Menu_Version_Text();}
REIMPL_REPLACE(0x1400c6b80,leaf::Position_Menu_Version_Text_OS);
void** Copy_References_18_OS(void** first,void** last,void** out) { return Copy_References<Ref_At_18>(first,last,out); }
REIMPL_REPLACE(0x1400cc7b0,leaf::Copy_References_18_OS);
Word End_Scene_And_Release_Targets_OS() { return engine::graphics::End_Render_Scene(); }
REIMPL_REPLACE(0x1401781f0,leaf::End_Scene_And_Release_Targets_OS);




Word Request_Cursor_Visibility_OS(void* self,std::uint8_t show) {
 return engine::input::Request_Cursor_Visibility(self,show,*engine::threading::Main_Id_Field<std::uint32_t>());
}
REIMPL_REPLACE(0x140262490,leaf::Request_Cursor_Visibility_OS);
Word Set_Hierarchy_Model_Flag_OS(void* self,std::uint8_t value) {
    void* model=static_cast<ModelOwner*>(self)->Model;
    if(!model) return 0;
    // alRenderObject/alHModel slot 4 custom type; alHModel slot 17, 14012cf90.
    auto* type=Slot<TypeInfo* (*)(void*)>(model,4)(model);
    while(type) {
        if(type==engine::graphics::Hierarchy_Type<TypeInfo>()) return Slot<Word (*)(void*,std::uint8_t)>(model,17)(model,value);
        type=type->Parent;
    }
    return 0;
}
REIMPL_REPLACE(0x140265b70,leaf::Set_Hierarchy_Model_Flag_OS);
void* First_Player_With_Flag_OS(void* self) {
    PointerVector output{};
    foundation::Install_Type_Pointer_Vector_Table(&output);
    struct Cleanup {PointerVector* Value;~Cleanup(){foundation::Destroy_Type_Pointer_Vector(Value);}} cleanup{&output};
    Collect_Players_With_Flag_BT(::players::Primary_Field<void>(),static_cast<PlayerKey*>(self)->Index,&output);
    return output.Count>0?output.Data[0]:nullptr;
}
REIMPL_REPLACE(0x140281400,leaf::First_Player_With_Flag_OS);
Word Clear_Ten_Render_Records_OS(void* self) {
    auto* owner=static_cast<RenderOwner*>(self);
    Word result=0;
    for(auto& record:owner->Records) {
        // RtsSceneClass slot 6, 140267c10 (self,alRenderable*), residual RAX.
        if(owner->Scene) result=Slot<Word (*)(void*,void*)>(owner->Scene,6)(owner->Scene,record.Renderable);
        if(record.Renderable) { result=Release(record.Renderable); record.Renderable=nullptr; }
        record.Active=0;
    }
    owner->Active=0;
    return result;
}
REIMPL_REPLACE(0x1402e9c30,leaf::Clear_Ten_Render_Records_OS);
Word Reset_Map_And_Buffer_OS(void* self) {
    audio::Reset_Speech_Manager(*static_cast<audio::Speech_Manager*>(self),true,false);return 0;
}
REIMPL_REPLACE(0x140321220,leaf::Reset_Map_And_Buffer_OS);
void** Copy_References_08_OS(void** first,void** last,void** out) { return Copy_References<Ref_At_08>(first,last,out); }
REIMPL_REPLACE(0x140366a20,leaf::Copy_References_08_OS);
Word Reset_Owned_Buffer_OS(void* self) {
    auto* owner=static_cast<BufferOwner*>(self);
    Word result=0;
    if(owner->Storage) {
        result=Free_Buffer(owner->Storage,owner->Flags);
        owner->Flags&=0x80000000u; owner->Storage=nullptr; owner->Used=0;
    }
    owner->Owner=nullptr; owner->Active=0; owner->Count=0;
    return result;
}
REIMPL_REPLACE(0x14052af00,leaf::Reset_Owned_Buffer_OS);
Word StoryPlot_Reset_Events_OS(void* self) {
    auto* plot=static_cast<StoryPlot*>(self);
    StoryNode* node=plot->Head->Next;
    Word result=reinterpret_cast<Word>(plot->Head);
    while(node!=plot->Head) {
        if(node->Event) {
            auto* event=node->Event;
            event->Triggered=0;
            // StoryEventClass slot 4 Reset: 14045e480, destroy 14045e4b0,
            // elapsed 14045e550, single-name 14045e5c0, battles 14045e660.
            // No parameters beyond this; void/residual RAX. Preserve both calls.
            Slot<Unary>(event,4)(event);
            result=Slot<Unary>(event,4)(event);
        }
        node=node->Next;
    }
    return result;
}
REIMPL_REPLACE(0x14052fc10,leaf::StoryPlot_Reset_Events_OS);
Word Query_Targeting_At_Object_OS(void* self,void* target,void* context) {
    if(!self||!target) return 0;
    // IRootClass/GameObjectClass slot 2 (140395ac0), interface 9 TargetingBehaviorClass.
    void* targeting=Slot<void* (*)(void*,std::int32_t)>(self,2)(self,9);
    if(!targeting) return 0;
    // TargetingBehaviorClass and TeamTargetingBehaviorClass slot 45, 1405688c0;
    // slot 46 1405683a0 takes self,position,target,context and returns AL.
    return Slot<Word (*)(void*,void*,void*)>(targeting,45)(targeting,target,context);
}
REIMPL_REPLACE(0x140568340,leaf::Query_Targeting_At_Object_OS);
void* AIDiagnosticsClass_Get_Text_OS(void* self,void* output) {
    auto* diagnostics=static_cast<Diagnostics*>(self);
    void* node=diagnostics->Node;
    if(!node) {
        // AIDiagnosticsClass slot 1; AIPlayer 1404aff10, AIBudget 140612900,
        // AIPlanBehavior 1405f6e20 all return AIDiagnosticsNodeClass*.
        node=Slot<void* (*)(void*)>(self,1)(self);
        diagnostics->Node=node;
        if(!node) {
            auto* text=static_cast<game_stl::String*>(output);
            text->Pointer=nullptr; text->Capacity=15; text->Size=5;
            std::memmove(text->Buffer,"ERROR",5);
            text->Buffer[5]=0;
            return output;
        }
    }
    // AIDiagnosticsNodeClass slot 4, Root 1404765b0 / evaluator 14064dc30;
    // all concrete TSV targets construct a string in their second argument and return it.
    Slot<void* (*)(void*,void*)>(node,4)(node,output);
    return output;
}
REIMPL_REPLACE(0x1405f67f0,leaf::AIDiagnosticsClass_Get_Text_OS);
Word WalkLocomotorBehaviorClass_Stop_OS(void* self) {
    // WalkLocomotorBehaviorClass slot 46, 14042cba0: predicate in AL, residual RAX.
    const Word ready=Slot<Unary>(self,46)(self);
    if((ready&0xff)==0) return ready;
    auto* owner=static_cast<Walk*>(self)->Owner;
    MotionState* state=owner->State;
    if(!state) return reinterpret_cast<Word>(owner);
    if(state->Kind!=24&&state->Kind!=25&&state->Kind!=26&&!state->Special) {
        // 140559250 is the recovered void setter; incoming RAX remains owner.
        tiny::Set_Dword_Field<0x48>(state,22);
        return reinterpret_cast<Word>(owner);
    }
    // Slot 35, 14061d300: bool dl; no XMM return, residual RAX per rule 5.
    return Slot<Word (*)(void*,bool)>(self,35)(self,false);
}
REIMPL_REPLACE(0x14061e440,leaf::WalkLocomotorBehaviorClass_Stop_OS);
void* Create_Land_Game_Evaluator_OS() {
    auto* object=game_stl::Game_New(0x88);
    game::Construct_Perceptual_Evaluator(object);
    engine::ai::Install_Land_Game_Tables(object);
    Slot<bool(*)(void*)>(object,8)(object);
    return object;
}
REIMPL_REPLACE(0x1406d4d50,leaf::Create_Land_Game_Evaluator_OS);
void* Create_Land_Location_Evaluator_OS() {
    auto* object=game_stl::Game_New(0x108);
    Construct_Tactical_Location_Evaluator_LB(object);
    engine::ai::Install_Land_Location_Tables(object);
    Slot<bool(*)(void*)>(object,8)(object);
    return object;
}
REIMPL_REPLACE(0x1406d5620,leaf::Create_Land_Location_Evaluator_OS);
bool HackAbilityClass_Can_Hack_OS(void* self,void* target) {
    if(!target) return false;
    // GameModeClass slot 28: Galactic 14017d070, Land 14018ceb0, Space 14018cec0.
    auto* mode=*engine::modes::Manager_Field<game::GameModeClass*,0x38>();
    if(mode->Get_Sub_Mode_Type()!=game::SubGameModeType::Land) return false;
    auto* object=static_cast<HackTarget*>(target);
    if(object->TeamIndex!=0xff&&object->Team) {
        // HackAbilityClass slot 11, shared with RepairAbilityClass: 140701ad0,
        // (self,GameObjectClass*) -> GameObjectClass*.
        target=Slot<void* (*)(void*,void*)>(self,11)(self,target);
        if(!target) return false;
    }
    return gameobject::Get_Unknown2A0_Int_Or_Minus_One(static_cast<GameObjectClass*>(target))==90;
}
REIMPL_REPLACE(0x140701b60,leaf::HackAbilityClass_Can_Hack_OS);
std::uint32_t Compare_Ramp_And_Release_OS(void** first,void** second) {
    const auto left=reimpl::original<float (*)(void*)>(0x1406927f0)(*first);
    const auto right=reimpl::original<float (*)(void*)>(0x1406927f0)(*second);
    const bool result=left>right;
    // RefCountClass slot 1, 1401f92c0. Inputs are owning pointer temporaries.
    if(*first) Release(*first);
    if(*second) Release(*second);
    return result?1u:0u;
}
REIMPL_REPLACE(0x1407220c0,leaf::Compare_Ramp_And_Release_OS);
} // namespace leaf
