#include "game/ai/galactic_evaluators.hpp"
#include "game/render/draw_primitive_registry.hpp"
#include "game/render/skeleton_count.hpp"
#include "game/ai/perceptual_wrappers.hpp"
#include "game/modes/terrain_grid.hpp"
#include "game/modes/manager.hpp"
#include "game/render/draw_text.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/render/global_colors.hpp"
#include "game/render/transform_state.hpp"
#include "game/threading/thread_identity.hpp"
// leaf_nm: indirect-call recovery; descriptive names where original names are unknown.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "leaf_api_nm.hpp"
#include "game/leaf/leaf_bj/leaf_api_bj.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/ability/perceptual_evaluator.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/statics/msvc_stl.hpp"
#include <winsock2.h>
#include <windows.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <xmmintrin.h>

namespace {
#define FIELD(T,M,O) static_assert(offsetof(T,M)==O)
template<class Fn> Fn Slot(void* object, std::size_t slot) { return (*reinterpret_cast<Fn* const*>(object))[slot]; }
using WordMethod = std::uintptr_t (*)(void*);
using ReleaseMethod = std::uint32_t (*)(void*);
// alHModel animation binding; 14012d220 reads flags +30 and skeleton +e8.
struct AnimationModel { std::uint8_t Pad[0x30]; std::uint8_t Flags; std::uint8_t Pad31[0xb7]; void* Skeleton; };
FIELD(AnimationModel,Flags,0x30); FIELD(AnimationModel,Skeleton,0xe8);
struct SkeletonCount { std::uint8_t Pad[8]; std::uint32_t Count; };
FIELD(SkeletonCount,Count,8);
// alHModel child pairs, constructor 14012b330; child is an alRenderable.
struct ModelChild { std::uint64_t Bone; void* Renderable; };
FIELD(ModelChild,Bone,0); FIELD(ModelChild,Renderable,8); static_assert(sizeof(ModelChild)==16);
struct Model { std::uint8_t Pad[0xf0]; ModelChild* First; ModelChild* Last; };
FIELD(Model,First,0xf0); FIELD(Model,Last,0xf8);
struct PointerRange { void** First; void** Last; };
FIELD(PointerRange,First,0); FIELD(PointerRange,Last,8);
// Intrusive MultiLinkedListClass nodes and inline sentinel; 14020ac80 writes 8-byte out token.
struct Link { Link* Previous; Link* Next; void* MembershipNext; void* Value; };
FIELD(Link,Previous,0); FIELD(Link,Next,8); FIELD(Link,MembershipNext,0x10); FIELD(Link,Value,0x18);
struct IntrusiveList { void* VTable; Link Head; std::uint8_t Tail[0x20]; };
FIELD(IntrusiveList,VTable,0); FIELD(IntrusiveList,Head,8); static_assert(sizeof(IntrusiveList)==0x48);
// alParticleGroup, children reset by 1401610d0; 140172ed0 reads these fields.
struct ParticleGroup { std::uint8_t Pad[0xcc]; std::uint32_t State; void** First; void** Last; };
FIELD(ParticleGroup,State,0xcc); FIELD(ParticleGroup,First,0xd0); FIELD(ParticleGroup,Last,0xd8);
// alD3dEffect: intrusive membership at +10; ID3DXEffect at +68 (1401ae720).
struct Effect { std::uint8_t Pad[0x10]; std::uint8_t Membership[0x10]; std::uint8_t Pad20[0x48]; void* Interface; };
FIELD(Effect,Membership,0x10); FIELD(Effect,Interface,0x68);
// alDrawPrimitive, constructor 140195430: reference base +0, membership +10.
struct Primitive { void* VTable; std::uint8_t Pad8[8]; std::uint8_t Membership[0x10]; };
FIELD(Primitive,VTable,0); FIELD(Primitive,Membership,0x10);
// GUIGadgetTextClass children are DrawTextClass pointers (1401edf00).
struct GadgetText { std::uint8_t Pad[0x78]; std::uint8_t Dirty; std::uint8_t Pad79[0x27]; void** Children; std::int32_t Count; };
FIELD(GadgetText,Dirty,0x78); FIELD(GadgetText,Children,0xa0); FIELD(GadgetText,Count,0xa8);
struct SocketOwner { std::uint8_t Pad[0x10]; SOCKET Socket; };
FIELD(SocketOwner,Socket,0x10);
// Lua map record: string key and reference-counted LuaVar value (140249eb0).
struct LuaRecord { game_stl::String Name; void* Value; };
FIELD(LuaRecord,Name,0); FIELD(LuaRecord,Value,0x20);
struct Color { float R,G,B,A; };
FIELD(Color,R,0); FIELD(Color,G,4); FIELD(Color,B,8); FIELD(Color,A,12); static_assert(sizeof(Color)==16);
// DrawTextClass copy constructor 14025afb0 constructs TextureRectClass at +c0.
struct DrawTextLayout { std::uint8_t Pad[8]; Color ColorValue; std::uint8_t Pad18[0x88]; Color FirstColor; Color SecondColor; void* Rectangle; };
FIELD(DrawTextLayout,ColorValue,8); FIELD(DrawTextLayout,FirstColor,0xa0); FIELD(DrawTextLayout,SecondColor,0xb0); FIELD(DrawTextLayout,Rectangle,0xc0);
struct ObjectLists { std::uint8_t Pad[0x550]; IntrusiveList* Lists; };
FIELD(ObjectLists,Lists,0x550);
// GameObjectClass primary RootClass interface, membership +18 (140388720).
struct GameObject { void* VTable; std::uint8_t Pad8[0x10]; std::uint8_t Membership[0x10]; std::uint8_t Pad28[0x288]; GameObject* LinkedObject; std::uint8_t Pad2b8[0xc9]; std::uint8_t Garrison4f; std::uint8_t Garrison50; std::uint8_t Pad383[5]; std::uint8_t Garrison56; };
FIELD(GameObject,VTable,0); FIELD(GameObject,Membership,0x18); FIELD(GameObject,LinkedObject,0x2b0); FIELD(GameObject,Garrison4f,0x381); FIELD(GameObject,Garrison50,0x382); FIELD(GameObject,Garrison56,0x388);
// BaseComponentClass, slot 50 overridden by TextButtonComponentClass 140354760.
struct Component { std::uint8_t Pad[0xc0]; std::uint8_t Flags; };
FIELD(Component,Flags,0xc0);
struct UIState { std::uint8_t Pad[0x2160]; Component* ComponentObject; std::uint8_t Pad2168[0x41]; std::uint8_t ControlDown; std::uint8_t ShiftDown; };
FIELD(UIState,ComponentObject,0x2160); FIELD(UIState,ControlDown,0x21a9); FIELD(UIState,ShiftDown,0x21aa);
// SpecialAbilityClass array in GameObjectTypeClass, used by 14037b580.
struct ObjectType { std::uint8_t Pad[0x1a98]; void** Abilities; void** AbilitiesEnd; };
FIELD(ObjectType,Abilities,0x1a98); FIELD(ObjectType,AbilitiesEnd,0x1aa0);
struct AbilityOwner { std::uint8_t Pad[0x10]; void* Object; ObjectType* Type; };
FIELD(AbilityOwner,Object,0x10); FIELD(AbilityOwner,Type,0x18);
// LandMode grid, 1403b7f50; cells are 0x1c bytes, two uint16 keys at the end.
struct Cell { std::uint8_t Pad[0x18]; std::uint16_t First, Second; };
FIELD(Cell,First,0x18); FIELD(Cell,Second,0x1a); static_assert(sizeof(Cell)==0x1c);
struct Grid { std::int32_t Width, Height; float CellWidth,CellHeight,OffsetX,OffsetY; Cell* Cells; };
FIELD(Grid,Width,0); FIELD(Grid,Height,4); FIELD(Grid,CellWidth,8); FIELD(Grid,CellHeight,12); FIELD(Grid,OffsetX,16); FIELD(Grid,OffsetY,20); FIELD(Grid,Cells,24);
struct CoordinatorSystem { void* VTable; void** First; void** Last; };
FIELD(CoordinatorSystem,VTable,0); FIELD(CoordinatorSystem,First,8); FIELD(CoordinatorSystem,Last,0x10);
struct Behavior { std::uint8_t Pad[0x28]; GameObject* Owner; };
FIELD(Behavior,Owner,0x28);
// StorySubPlotClass's hash-list nodes: StoryEventClass* at +18.
struct StoryNode { StoryNode* Next; StoryNode* Previous; std::uint64_t Key; void* Event; };
FIELD(StoryNode,Next,0); FIELD(StoryNode,Previous,8); FIELD(StoryNode,Key,0x10); FIELD(StoryNode,Event,0x18);
struct StoryPlot { std::uint8_t Pad[0x20]; StoryNode* Head; };
FIELD(StoryPlot,Head,0x20);
// JetPackLocomotorBehaviorClass owner -> locomotor data pack, type +48.
struct LocomotorData { std::uint8_t Pad[0x48]; std::uint32_t Type; };
FIELD(LocomotorData,Type,0x48);
struct LocomotorObject { std::uint8_t Pad[0xa8]; LocomotorData* Data; };
FIELD(LocomotorObject,Data,0xa8);
struct Locomotor { std::uint8_t Pad[0x28]; LocomotorObject* Owner; };
FIELD(Locomotor,Owner,0x28);
// Perceptual evaluator constructors establish primary and SignalGenerator vtables.
struct TypeEvaluator { void* VTable; std::uint8_t Pad8[0x10]; void* SignalVTable; std::uint8_t Pad20[0x68]; void* Type; };
FIELD(TypeEvaluator,VTable,0); FIELD(TypeEvaluator,SignalVTable,0x18); FIELD(TypeEvaluator,Type,0x88); static_assert(sizeof(TypeEvaluator)==0x90);
struct PlayerEvaluator { void* VTable; std::uint8_t Pad8[0x10]; void* SignalVTable; std::uint8_t Pad20[0x68]; void* ListenerVTable; std::uint8_t Pad90[0x18]; std::int64_t FirstId, SecondId; };
FIELD(PlayerEvaluator,VTable,0); FIELD(PlayerEvaluator,SignalVTable,0x18); FIELD(PlayerEvaluator,ListenerVTable,0x88); FIELD(PlayerEvaluator,FirstId,0xa8); FIELD(PlayerEvaluator,SecondId,0xb0); static_assert(sizeof(PlayerEvaluator)==0xb8);
struct PlanetEvaluator { std::uint8_t Pad[0x98]; void* Planet; };
FIELD(PlanetEvaluator,Planet,0x98);
#undef FIELD
std::uint64_t Span(const void* first,const void* last,unsigned shift) { return static_cast<std::uint64_t>(static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(last)-reinterpret_cast<std::uintptr_t>(first))>>shift); }
}

namespace leaf {
// Native implementation in game/net/nat_utility.cpp.

std::uint64_t alHModel_Attach_Children_NM(void* self,void* scene) {
    auto* model=static_cast<Model*>(self); auto count=Span(model->First,model->Last,4);
    if (count) { std::uint32_t i=0; do {
        void* child=model->First[i].Renderable;
        // alRenderable slot 13: alEmitter 14013c060, alLightSource 14014ab40,
        // alParticleGroup 140172750: (self,alScene*); return not used.
        Slot<void (*)(void*,void*)>(child,13)(child,scene);
        ++i; count=Span(model->First,model->Last,4);
        if (static_cast<std::uint64_t>(i)>=count) break;
    } while (true); }
    return count;
}

std::uint64_t alHModel_Detach_Children_NM(void* self,void* scene) {
    auto* model=static_cast<Model*>(self); auto count=Span(model->First,model->Last,4);
    if (count) { std::uint32_t i=0; do {
        void* child=model->First[i].Renderable;
        // alRenderable slot 14: alEmitter 14013c140, alLightSource 14014abb0,
        // alParticleGroup 140172770: same two pointer parameters.
        Slot<void (*)(void*,void*)>(child,14)(child,scene);
        ++i; count=Span(model->First,model->Last,4);
        if (static_cast<std::uint64_t>(i)>=count) break;
    } while (true); }
    return count;
}


std::uintptr_t alHModel_Attach_Animation_NM(void* self,void* animation,float rate) {
    auto* model=static_cast<AnimationModel*>(self);
    if(animation) {
        // alRawAnim slot 8 = 14019f3d0; alQuantizedAnim = 1401a1c70.
        // Both read only self; low EAX is the bone count used by this call.
        const auto count=Slot<std::uint32_t (*)(void*)>(animation,8)(animation);
        const auto required=engine::graphics::Skeleton_Count(model->Skeleton);
        if(required!=count+1U) animation=nullptr;
    }
    // 140147330's public void declaration omits its residual RAX. Rule 5
    // requires the integer ABI bridge here: its only calls are AddRef/Release,
    // and no path returns XMM0. Preserve that result across the flags store.
    const auto result=reimpl::original<std::uintptr_t (*)(void*,void*,float)>(0x140147330)(model->Skeleton,animation,rate);
    model->Flags|=0x20;
    return result;
}
REIMPL_REPLACE(0x14012d220,leaf::alHModel_Attach_Animation_NM);

void* Release_Reference_Vector_NM(void* self) {
    auto* range=static_cast<PointerRange*>(self); void** item=range->First; void** end=range->Last;
    if(item!=end) {
        do { if(*item) {
            // RefCountClass slot 1, 1401f92c0; used for alAssetManager and land obstacles.
            Slot<ReleaseMethod>(*item,1)(*item);
        } ++item; } while(item!=end);
        range->Last=range->First; return range->First;
    }
    range->Last=item; return nullptr; // Empty path leaves incoming RAX unspecified.
}
REIMPL_REPLACE(0x1401456b0,leaf::Release_Reference_Vector_NM);

std::uint64_t Reset_Particle_Children_NM(void* self) {
    const auto thread=GetCurrentThreadId();
    if(thread==*engine::threading::Main_Id_Field<std::uint32_t>() && *engine::graphics::Render_Pass_Active_Field<std::uint8_t>()) return thread;
    auto* group=static_cast<ParticleGroup*>(self); auto count=Span(group->First,group->Last,3);
    if(count) { std::uint32_t i=0; do {
        Reset_State_And_Record_Indices_BV(group->First[i]);
        ++i; count=Span(group->First,group->Last,3);
        if(static_cast<std::uint64_t>(i)>=count) break;
    } while(true); }
    group->State=0; return count;
}
REIMPL_REPLACE(0x140172ed0,leaf::Reset_Particle_Children_NM);

std::uintptr_t Release_Draw_Primitives_NM() {
    auto* list=reinterpret_cast<IntrusiveList*>(&engine::graphics::Draw_Primitive_Registry());
    for(;;) {
        auto* node=list->Head.Next;
        if(node==&list->Head) return reinterpret_cast<std::uintptr_t>(node);
        if(!node->Value) return 0;
        if(reinterpret_cast<std::uintptr_t>(node->Value)==0x10) return 0x10;
        void* token;
        void* membership=net::Take_Membership(list,&token);
        if(membership) {
            void* object=reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(membership)-0x10);
            // alDrawPrimitive primary RefCountClass slot 1, 1401f92c0.
            if(object) Slot<ReleaseMethod>(object,1)(object);
        }
    }
}
REIMPL_REPLACE(0x140195730,leaf::Release_Draw_Primitives_NM);



void Destroy_Lua_Map_Record_NM(void* self) {
    auto* record=static_cast<LuaRecord*>(self);
    // LuaVar derives RefCountClass, slot 1 = 1401f92c0, uint32(self).
    if(record->Value) Slot<ReleaseMethod>(record->Value,1)(record->Value);
    game_stl::Tidy(&record->Name);
}
REIMPL_REPLACE(0x140249d90,leaf::Destroy_Lua_Map_Record_NM);
std::uintptr_t DrawTextClass_Set_Color_NM(void* self,const void* color) {
    engine::graphics::Set_Draw_Text_Color(self,color);return reinterpret_cast<std::uintptr_t>(self);
}
REIMPL_REPLACE(0x14025bbd0,leaf::DrawTextClass_Set_Color_NM);
std::uintptr_t Attach_Player_Object_List_NM(void* self,std::int32_t player,void* object) {
    if(player<0) return 0;
    const auto count=Span(*::players::Primary_Field<void*>(),*::players::Primary_Field<void*, 0x8>(),3);
    if(player>=static_cast<std::int32_t>(count)) return count;
    auto* lists=static_cast<ObjectLists*>(self)->Lists;
    if(!lists) return count;
    auto* target=static_cast<GameObject*>(object);
    const auto result=reimpl::original<std::uintptr_t (*)(void*,void*,std::uint8_t)>(0x14020a9b0)(&lists[player],target ? target->Membership : nullptr,1);
    if(static_cast<std::uint8_t>(result)!=1) return result;
    // GameObjectClass RootClass slot 0 = 14033fb50 -> RefCountClass::AddRef.
    return Slot<ReleaseMethod>(object,0)(object);
}
REIMPL_REPLACE(0x1402b5f70,leaf::Attach_Player_Object_List_NM);
bool Clear_UI_Modifier_NM(void* self,std::int32_t key) {
    auto* state=static_cast<UIState*>(self);
    if(key==0x11) state->ControlDown=0; else if(key==0x10) state->ShiftDown=0;
    auto* component=state->ComponentObject;
    if(component && (component->Flags&8)) {
        const bool down=state->ControlDown && reimpl::original<std::uint8_t (*)(void*)>(0x14034b330)(component)!=0;
        component=state->ComponentObject;
        // BaseComponentClass slot 50: empty base, TextButtonComponentClass 140354760,
        // (self,uint8 enabled). This call's result is discarded by xor al,al.
        Slot<void (*)(void*,std::uint8_t)>(component,50)(component,static_cast<std::uint8_t>(down));
    }
    return false;
}
REIMPL_REPLACE(0x1402f6bc0,leaf::Clear_UI_Modifier_NM);
std::uintptr_t Detach_Object_Abilities_NM(void* self) {
    auto* owner=static_cast<AbilityOwner*>(self); auto* type=owner->Type;
    std::uintptr_t result=0;
    for(void** entry=type->Abilities;entry!=type->AbilitiesEnd;++entry) {
        void* ability=*entry;
        if(ability) {
            // SpecialAbilityClass slot 15: 14048f1e0 and overrides 1406f3aa0,
            // 140713710: (ability,GameObject*,int32); overrides using fewer args ignore them.
            Slot<void (*)(void*,void*,std::int32_t)>(ability,15)(ability,owner->Object,0);
            // The public void helper omits residual RAX; retain the integer ABI
            // result of its erase/deallocation paths (CODEX_INDIRECT rule 5).
            result=reimpl::original<std::uintptr_t (*)(void*,void*)>(0x14037bb10)(self,ability);
        }
    }
    return result;
}
REIMPL_REPLACE(0x14037de80,leaf::Detach_Object_Abilities_NM);
void* LandModeClass_Find_Grid_Object_NM(void* self,const float* position) {
    auto* grid=reinterpret_cast<Grid*>(&engine::modes::Terrain_Grid());
    const auto x=_mm_cvttss_si32(_mm_set_ss((grid->OffsetX+position[0])/grid->CellWidth));
    const auto y=_mm_cvttss_si32(_mm_set_ss((grid->OffsetY+position[1])/grid->CellHeight));
    if(x<0 || x>=grid->Width || y<0 || y>=grid->Height) return nullptr;
    // EAX multiply/add wraps at 32 bits before sign extension.
    const auto index=static_cast<std::int32_t>(static_cast<std::uint32_t>(y)*static_cast<std::uint32_t>(grid->Width)+static_cast<std::uint32_t>(x));
    auto* cell=reinterpret_cast<Cell*>(reinterpret_cast<std::uintptr_t>(grid->Cells)+static_cast<std::int64_t>(index)*sizeof(Cell));
    if(!cell) return nullptr;
    // LandModeClass slot 55, 1403b7c10: pointer(self,uint32,uint32).
    return Slot<void* (*)(void*,std::uint32_t,std::uint32_t)>(self,55)(self,cell->First,cell->Second);
}
REIMPL_REPLACE(0x1403b7f50,leaf::LandModeClass_Find_Grid_Object_NM);
std::uint64_t Remove_Object_From_Coordinators_NM(void* self,void* object) {
    auto* system=static_cast<CoordinatorSystem*>(self); auto count=Span(system->First,system->Last,3);
    if(count) { std::uint32_t i=0; do {
        void* coordinator=system->First[i];
        // MovementCoordinatorClass slot 4: 1404f7d30 and space 1405d5130,
        // (self,GameObject*); 140426010 constructs land/space receivers.
        Slot<void (*)(void*,void*)>(coordinator,4)(coordinator,object);
        ++i; count=Span(system->First,system->Last,3);
        if(static_cast<std::uint64_t>(i)>=count) break;
    } while(true); }
    return count;
}
REIMPL_REPLACE(0x140426d50,leaf::Remove_Object_From_Coordinators_NM);
bool Begin_Linked_Garrison_Action_NM(void* self) {
    auto* behavior=static_cast<Behavior*>(self); auto* linked=behavior->Owner->LinkedObject;
    if(!linked) return false;
    std::int32_t type;
    if(linked->Garrison50!=0xff) type=0x50;
    else if(linked->Garrison4f!=0xff) type=0x4f;
    else if(linked->Garrison56!=0xff) type=0x56;
    else return false;
    // GameObjectClass slot 2, 140395ac0: pointer(self,int32 behavior type).
    void* action=Slot<void* (*)(void*,std::int32_t)>(linked,2)(linked,type);
    if(!action) return false;
    return reimpl::original<bool (*)(void*,void*)>(0x140444d90)(action,behavior->Owner);
}
REIMPL_REPLACE(0x140444490,leaf::Begin_Linked_Garrison_Action_NM);
std::uintptr_t StorySubPlot_Replace_Event_Parameter_NM(void* self,void* first,void* second) {
    auto* plot=static_cast<StoryPlot*>(self);
    auto result=reinterpret_cast<std::uintptr_t>(plot->Head);
    for(auto* node=plot->Head->Next;node!=plot->Head;node=node->Next) {
        if(node->Event) {
            // StoryEventClass slot 6 = 14045e020 -> 14045db20, overrides
            // 14045dcf0/14045def0/14045e030/14045e230/14045e360 all take two string pointers.
            result=Slot<std::uintptr_t (*)(void*,void*,void*)>(node->Event,6)(node->Event,first,second);
        }
    }
    return result;
}
REIMPL_REPLACE(0x14052fba0,leaf::StorySubPlot_Replace_Event_Parameter_NM);
std::uint32_t JetPackLocomotorBehaviorClass_Get_State_NM(void* self) {
    auto* data=static_cast<Locomotor*>(self)->Owner->Data;
    if(!data) return 2;
    // Byte table 140640fd8: 0,15..19 -> entry 0 (140640fca); others -> entry 1 (140640fc4).
    switch(data->Type) { case 0: case 15: case 16: case 17: case 18: case 19: return 2; default: return 1; }
}
REIMPL_REPLACE(0x140640f90,leaf::JetPackLocomotorBehaviorClass_Get_State_NM);
void* Create_Type_Evaluator_NM(void* type) {return engine::ai::New_Type_Evaluator(type);}
REIMPL_REPLACE(0x14064fcb0,leaf::Create_Type_Evaluator_NM);
bool Planet_Evaluator_Has_Special_Behavior_NM(void* self,void*,double* output) {
    void* planet=static_cast<PlanetEvaluator*>(self)->Planet;
    if(!planet) return false;
    // GameObjectClass slot 2, 140395ac0, retrieves behavior type 3.
    void* behavior=Slot<void* (*)(void*,std::int32_t)>(planet,2)(planet,3);
    *output=reimpl::original<bool (*)(void*)>(0x1403fa0d0)(behavior) ? 1.0 : 0.0;
    return true;
}
REIMPL_REPLACE(0x14065f350,leaf::Planet_Evaluator_Has_Special_Behavior_NM);
void* Create_Galactic_Player_Evaluator_NM(void* player) {
    auto* object=static_cast<PlayerEvaluator*>(reimpl::call<void*>(0x140769c58,std::size_t{0xb8}));
    if(object) {
        Construct_PlayerPerceptualEvaluator(object,player);
        object->FirstId=-1;
        engine::ai::Install_Galactic_Player_Evaluator_Tables(object);
        object->SecondId=-1;
    }
    // GalacticPlayerPerceptualEvaluatorClass slot 8, 14066b9f0: only RCX read.
    // Allocation failure deliberately still dereferences null, as in the original.
    Slot<void (*)(void*)>(object,8)(object);
    return object;
}
REIMPL_REPLACE(0x1406667d0,leaf::Create_Galactic_Player_Evaluator_NM);
bool Evaluate_Active_Tactical_Mode_NM(void*,void*,double* output) {
    auto* mode=game::Active_Game_Mode();
    // GameModeClass slot 28: galactic 14017d070, land 14018ceb0, space 14018cec0.
    const auto type=mode ? static_cast<std::int32_t>(mode->Get_Sub_Mode_Type()) : *engine::modes::Manager_Field<std::int32_t,0x1c>();
    if(type!=0 && !leaf_c::Item_After_Match(engine::modes::Manager_Field<leaf_c::PointerArrayOwner,0x0>(),game::Active_Game_Mode())) *output=0.0;
    else *output=1.0;
    return true;
}
REIMPL_REPLACE(0x1406e1ff0,leaf::Evaluate_Active_Tactical_Mode_NM);
} // namespace leaf

// Native planet evaluator callback ABI adapters.
namespace engine::ai {
bool Planet_Callback_65f350(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Planet_Evaluator_Has_Special_Behavior_NM(self,context,const_cast<double*>(output)))!=0;}
}
