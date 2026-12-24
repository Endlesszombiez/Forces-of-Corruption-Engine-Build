#include "game/lua/script/space_ambush_status.hpp"
#include "game/behaviors/locomotor_runtime.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/modes/manager.hpp"
#include "game/ui/custom_image.hpp"
#include "game/render/simple_scene_membership.hpp"
#include "game/render/fill_rect.hpp"
#include "game/render/ref_count.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/collision/collision_common.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_mr/leaf_api_mr.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_jm/leaf_api_jm.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/foundation/root_class.hpp"
#include <cstddef>
#include <cstdint>

namespace {
template<class F> F Slot(void* object, std::size_t slot) { return (*reinterpret_cast<F* const*>(object))[slot]; }
using Delete = void* (*)(void*, std::uint32_t);
using Ref = std::uint32_t (*)(void*);
using Residual = std::uintptr_t (*)(void*);
// TextureRectClass, constructor 140260490; complete primary object is 0x90 bytes.
struct Texture { void* VTable; std::uint8_t Rest[0x88]; };
static_assert(sizeof(Texture)==0x90);
static_assert(offsetof(Texture,VTable)==0);
struct TextureRange { Texture* First; Texture* Last; Texture* End; };
static_assert(offsetof(TextureRange,First)==0);
static_assert(offsetof(TextureRange,Last)==8);
std::int64_t Count(const TextureRange& range) {
    return (static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(range.Last)-reinterpret_cast<std::uintptr_t>(range.First)))/0x90;
}
// GUIGadgetTrackbarSliderClass: ctor 1401d49e0 and update 1401d7a10.
struct Slider { std::uint8_t Pad[0xe0]; TextureRange Pieces; Texture Left; Texture Middle; Texture Right; };
static_assert(offsetof(Slider,Pieces)==0xe0);
static_assert(offsetof(Slider,Left)==0xf8);
static_assert(offsetof(Slider,Middle)==0x188);
static_assert(offsetof(Slider,Right)==0x218);
// GUIGadgetCustomImageClass: allocation/initialization in 1401ea7f0.
struct CustomImage { std::uint8_t Pad[0x98]; Texture Image; std::uint8_t Pad128[0x10]; TextureRange Pieces; Texture Auxiliary; std::uint8_t Text[0xc8]; };
static_assert(offsetof(CustomImage,Image)==0x98);
static_assert(offsetof(CustomImage,Pieces)==0x138);
static_assert(offsetof(CustomImage,Text)==0x1e0);
// GUIGadgetProgressbarClass: ctor 1401f2250.
struct Progress { std::uint8_t Pad[0x78]; std::uint8_t Dirty; std::uint8_t Pad79[0x27]; Texture Background; Texture Fill; TextureRange Pieces; };
static_assert(offsetof(Progress,Dirty)==0x78);
static_assert(offsetof(Progress,Background)==0xa0);
static_assert(offsetof(Progress,Fill)==0x130);
static_assert(offsetof(Progress,Pieces)==0x1c0);
// DrawRectClass, ctor 14026c4e0: edges are FillRectClass from 140268200.
struct Rectangle_MR { void* VTable; float Color[4]; std::uint32_t Flags; float X,Y,Width,Height; std::uint8_t Pad2c[0xc]; void* Renderer; void* RefVTable; std::uint8_t Pad48[8]; void* Top; void* Left; void* Bottom; void* Right; float Thickness; };
static_assert(offsetof(Rectangle_MR,X)==0x1c);
static_assert(offsetof(Rectangle_MR,Y)==0x20);
static_assert(offsetof(Rectangle_MR,Width)==0x24);
static_assert(offsetof(Rectangle_MR,Height)==0x28);
static_assert(offsetof(Rectangle_MR,Renderer)==0x38);
static_assert(offsetof(Rectangle_MR,RefVTable)==0x40);
static_assert(offsetof(Rectangle_MR,Top)==0x50);
static_assert(offsetof(Rectangle_MR,Left)==0x58);
static_assert(offsetof(Rectangle_MR,Bottom)==0x60);
static_assert(offsetof(Rectangle_MR,Right)==0x68);
static_assert(offsetof(Rectangle_MR,Thickness)==0x70);
// ReferenceListClass<alRenderable> membership (+0x10), CullObject (+0x20).
struct Renderable { void* VTable; std::uint8_t Pad08[8]; std::uint8_t Membership[0x10]; std::uint8_t Cull[0x90]; void* Scene; };
static_assert(offsetof(Renderable,Membership)==0x10);
static_assert(offsetof(Renderable,Cull)==0x20);
static_assert(offsetof(Renderable,Scene)==0xb0);
struct Link { Link* Previous; Link* Next; void* ObjectNext; void* Membership; };
static_assert(offsetof(Link,Next)==8);
static_assert(offsetof(Link,Membership)==0x18);
// alSimpleScene: TreeCullClass fields constructed by 1401b39f0/1401b3d60.
struct Scene { std::uint8_t Pad[0x220]; void* ListVTable; Link Sentinel; std::uint8_t Pad248[0x28]; void* Cull; void* AlternateCull; };
static_assert(offsetof(Scene,ListVTable)==0x220);
static_assert(offsetof(Scene,Sentinel)==0x228);
static_assert(offsetof(Scene,Cull)==0x270);
static_assert(offsetof(Scene,AlternateCull)==0x278);
Renderable* Renderable_From_Membership(void* member) { return member?reinterpret_cast<Renderable*>(reinterpret_cast<std::uintptr_t>(member)-offsetof(Renderable,Membership)):nullptr; }
// BehaviorClass owner, confirmed by IRootClass header and behavior ctor.
struct Behavior { std::uint8_t Pad[0x28]; GameObjectClass* Owner; };
static_assert(offsetof(Behavior,Owner)==0x28);
// GameObjectClass marker read at 1406387be / 140638887.
struct MarkedObject { std::uint8_t Pad[0x337]; std::uint8_t Marker; };
static_assert(offsetof(MarkedObject,Marker)==0x337);
struct MemberBehavior { std::uint8_t Pad[0x28]; void* Owner; };
static_assert(offsetof(MemberBehavior,Owner)==0x28);
// Perceptual evaluator's planet, set by PlanetPerceptualEvaluator constructor.
struct PlanetEvaluator { std::uint8_t Pad[0x98]; GameObjectClass* Planet; };
static_assert(offsetof(PlanetEvaluator,Planet)==0x98);
// Evaluation context -> AI player -> AIPerceptionSystemClass (1406b8590).
struct AIPlayer { std::uint8_t Pad[0x40]; void* Perception; };
static_assert(offsetof(AIPlayer,Perception)==0x40);
struct EvaluationContext { std::uint8_t Pad[0x58]; AIPlayer* Player; };
static_assert(offsetof(EvaluationContext,Player)==0x58);
struct TargetVector { void** First; void** Last; };
static_assert(offsetof(TargetVector,First)==0);
static_assert(offsetof(TargetVector,Last)==8);
struct PlanetType { std::uint8_t Pad[0x298]; void* Type; };
static_assert(offsetof(PlanetType,Type)==0x298);
struct TargetProperties { std::uint8_t Pad[0x204]; std::uint8_t Flag; };
static_assert(offsetof(TargetProperties,Flag)==0x204);
// Retreat prevention list owner, list node contains a 0x20-byte object key.
struct KeyNode { KeyNode* Next; KeyNode* Previous; std::uint8_t Pad10[0x10]; std::uint8_t Key[0x20]; };
static_assert(offsetof(KeyNode,Next)==0);
static_assert(offsetof(KeyNode,Previous)==8);
static_assert(offsetof(KeyNode,Key)==0x20);
struct RetreatOwner { std::uint8_t Pad[0x180]; KeyNode* Head; std::uint64_t Size; };
static_assert(offsetof(RetreatOwner,Head)==0x180);
static_assert(offsetof(RetreatOwner,Size)==0x188);
struct OwnerId { std::uint8_t Pad[0x58]; std::int32_t Id; };
static_assert(offsetof(OwnerId,Id)==0x58);
void Set_Opacity(void* object,float opacity) {
    // TextureRectClass slot 8, 1401d14a0: only (this, xmm1 float).
    // DrawTextClass slot 8, 14025bc50 forwards the same float to its text object.
    Slot<void(*)(void*,float)>(object,8)(object,opacity);
}
std::uintptr_t Update_Pieces(TextureRange& pieces,float opacity) {
    std::uint32_t index=0;
    if(Count(pieces)!=0) do { Set_Opacity(pieces.First+index,opacity); ++index; } while(static_cast<std::uint64_t>(index)<static_cast<std::uint64_t>(Count(pieces)));
    // Final sar/shr sign correction is left in rax by the original.
    return Count(pieces)<0?1:0;
}
std::int32_t Member_Count(void* team) { return collision::Interface_Member_Count(team); }
GameObjectClass* Member_At(void* team,std::int32_t index) { return static_cast<GameObjectClass*>(collision::Interface_Member_At(team,index)); }
std::uint32_t Child_Count(MemberBehavior* behavior) { return reimpl::original<std::uint32_t(*)(void*,void*)>(0x1404f3ba0)(behavior,behavior->Owner); }
GameObjectClass* Child_At(MemberBehavior* behavior,std::uint32_t index) { return reimpl::original<GameObjectClass*(*)(void*,void*,std::uint32_t)>(0x1404f3b80)(behavior,behavior->Owner,index); }
}

namespace leaf {
std::uintptr_t GUIGadgetTrackbarSliderClass_Set_Opacity_MR(void* self,float opacity) {
    auto* s=static_cast<Slider*>(self); Set_Opacity(&s->Left,opacity); Set_Opacity(&s->Middle,opacity); Set_Opacity(&s->Right,opacity); return Update_Pieces(s->Pieces,opacity);
}
REIMPL_REPLACE(0x1401d7a10,leaf::GUIGadgetTrackbarSliderClass_Set_Opacity_MR);
std::uintptr_t GUIGadgetCustomImageClass_Set_Opacity_MR(void* self,float opacity) {
    engine::ui::Set_Custom_Image_Opacity(self,opacity); return 0;
}
REIMPL_REPLACE(0x1401eb7e0,leaf::GUIGadgetCustomImageClass_Set_Opacity_MR);
std::uintptr_t GUIGadgetProgressbarClass_Reset_Color_MR(void* self) {
    auto* s=static_cast<Progress*>(self);
    auto reset=[](Texture* item) {
        // TextureRectClass slot 5, 14026f7d0 (this, float4 color), integer residual rax.
        auto fn=Slot<std::uintptr_t(*)(void*,const float*)>(item,5);
        float color[4]; fn(item,Float4_Set_One(color));
        // 1401f9440 is the empty color destructor.

    };
    reset(&s->Background); reset(&s->Fill);
    std::uint32_t index=0;
    if(Count(s->Pieces)!=0) do { reset(s->Pieces.First+index); ++index; } while(static_cast<std::uint64_t>(index)<static_cast<std::uint64_t>(Count(s->Pieces)));
    const std::uintptr_t result=Count(s->Pieces)<0?1:0; s->Dirty=1; return result;
}
REIMPL_REPLACE(0x1401f2a80,leaf::GUIGadgetProgressbarClass_Reset_Color_MR);
void* DrawRectClass_Delete_MR(void* self,std::uint32_t flags) {
    auto* s=static_cast<Rectangle_MR*>(self); engine::graphics::Bind_Draw_Rect(self);
    if(s->Renderer) Remove_From_Six_Render_Lists_CE(s->Renderer,self);
    // FillRectClass slot 0, 1402682c0 (this, deleting flags) -> this.
    if(s->Top) Slot<Delete>(s->Top,0)(s->Top,1);
    if(s->Left) Slot<Delete>(s->Left,0)(s->Left,1);
    if(s->Bottom) Slot<Delete>(s->Bottom,0)(s->Bottom,1);
    if(s->Right) Slot<Delete>(s->Right,0)(s->Right,1);
    s->Top=nullptr; s->Left=nullptr; s->Bottom=nullptr; s->Right=nullptr;
    reinterpret_cast<RefCountClass*>(&s->RefVTable)->RefCountClass::~RefCountClass(); Destroy_Draw_Primitive_LU(self);
    if(flags&1) game_stl::Game_Delete(self,std::size_t{0x78}); return self;
}
REIMPL_REPLACE(0x14026c710,leaf::DrawRectClass_Delete_MR);
std::uintptr_t DrawRectClass_Set_Position_MR(void* self,float x,float y) {
    auto* s=static_cast<Rectangle_MR*>(self); s->X=x; s->Y=(1.0f-y)-s->Height;
    // FillRectClass slot 2, 140268330 (this, xmm1 x, xmm2 y), tail slot 9.
    // Slot 9 is the empty 14001fa90; preserve integer rax under indirect rule 5.
    using Position=std::uintptr_t(*)(void*,float,float);
    Slot<Position>(s->Top,2)(s->Top,x,y); Slot<Position>(s->Left,2)(s->Left,x,y);
    const float t=s->Thickness; Slot<Position>(s->Bottom,2)(s->Bottom,t+x,(y+s->Height)-t);
    const float rightX=x+s->Width; const float thickness=s->Thickness;
    return Slot<Position>(s->Right,2)(s->Right,rightX-thickness,thickness+y);
}
REIMPL_REPLACE(0x14026c8c0,leaf::DrawRectClass_Set_Position_MR);
std::uintptr_t alSimpleScene_Remove_Renderable_MR(void* self,void* object) {return engine::graphics::Remove_Simple_Scene_Object(self,object);}
std::uintptr_t alSimpleScene_Clear_Culling_MR(void* self) {return engine::graphics::Clear_Simple_Scene_Culling(self);}
std::uintptr_t LandTeamContainerLocomotorBehaviorClass_Forward_Position_MR(void* self,const float* position) {
    auto* s=static_cast<Behavior*>(self); if(!s->Owner) return 0;
    void* team=s->Owner->Get_Interface(0x16); if(!team) return 0;
    const auto count=static_cast<std::uint32_t>(Member_Count(team)); std::uintptr_t result=count;
    for(std::uint32_t i=0;i<count;++i) {
        auto* member=Member_At(team,static_cast<std::int32_t>(i)); result=reinterpret_cast<std::uintptr_t>(member);
        if(member) { void* locomotor=member->Get_Interface(1); result=reinterpret_cast<std::uintptr_t>(locomotor);
            // LocomotorBehaviorClass slot 94: Walk 140620710, infantry 14062d400,
            // base 14001fa90; all use (this, position), integer residual rax.
            if(locomotor) result=Slot<std::uintptr_t(*)(void*,const float*)>(locomotor,94)(locomotor,position);
        }
    }
    return result;
}
REIMPL_REPLACE(0x1405ade20,leaf::LandTeamContainerLocomotorBehaviorClass_Forward_Position_MR);
std::uint32_t TeamLocomotorBehaviorClass_Has_Active_Orders_MR(void* self) {
    const auto initial=behaviors::Common_Locomotor_Has_Active_Orders(self);
    auto* s=static_cast<Behavior*>(self); void* team=s->Owner->Get_Interface(0x16); if(!team)return 0;
    auto result=static_cast<std::uint8_t>(initial);
    for(std::int32_t i=0;i<Member_Count(team);++i) {
        auto* member=Member_At(team,i); if(!member)continue; void* locomotor=member->Get_Interface(1); if(!locomotor)continue;
        // LocomotorBehaviorClass slot 68: 14017dc70/14013b7d0/Team 1406305a0,
        // no extra parameters. Slot 42: common 14042c890/Team 14062fa00.
        if(Slot<std::uint8_t(*)(void*)>(locomotor,68)(locomotor)) result&=Slot<std::uint8_t(*)(void*)>(locomotor,42)(locomotor);
    }
    return result;
}
REIMPL_REPLACE(0x14062fa00,leaf::TeamLocomotorBehaviorClass_Has_Active_Orders_MR);
float CombatantBehaviorClass_Max_Ability_Value_MR(void* self) {
    auto* s=static_cast<Behavior*>(self); float value=gameobject::Get_Special_Ability_Float_90(s->Owner);
    if(static_cast<MarkedObject*>(static_cast<void*>(s->Owner))->Marker==0xff)return value;
    auto* owner=s->Owner; auto* child=static_cast<MemberBehavior*>(owner?owner->Get_Interface(5):nullptr);
    // CombatantBehaviorClass slots 0/1, 1404c2ee0/1404c2f00 forward AddRef/Release.
    if(child) reinterpret_cast<IRootClass*>(child)->AddRef();
    if(Child_Count(child)) { std::uint32_t i=0; do {
        auto* object=Child_At(child,i); if(object) { const float next=gameobject::Get_Special_Ability_Float_90(object); value=next>value?next:value; }
        ++i; if(i>=Child_Count(child))break;
    } while(true); }
    reinterpret_cast<IRootClass*>(child)->Release(); return value;
}
REIMPL_REPLACE(0x1406387a0,leaf::CombatantBehaviorClass_Max_Ability_Value_MR);
bool CombatantBehaviorClass_Any_Ability_Flag_MR(void* self) {
    auto* s=static_cast<Behavior*>(self); if(static_cast<std::uint8_t>(gameobject::Get_Special_Ability_Byte_99(s->Owner)))return true;
    if(static_cast<MarkedObject*>(static_cast<void*>(s->Owner))->Marker==0xff)return false;
    auto* owner=s->Owner; auto* child=static_cast<MemberBehavior*>(owner?owner->Get_Interface(5):nullptr);
    // Same CombatantBehaviorClass AddRef/Release slots as 1406387a0.
    if(child) reinterpret_cast<IRootClass*>(child)->AddRef();
    if(Child_Count(child)) { std::uint32_t i=0; do {
        auto* object=Child_At(child,i); if(object&&static_cast<std::uint8_t>(gameobject::Get_Special_Ability_Byte_99(object))) { reinterpret_cast<IRootClass*>(child)->Release(); return true; }
        ++i; if(i>=Child_Count(child))break;
    } while(true); }
    reinterpret_cast<IRootClass*>(child)->Release(); return false;
}
REIMPL_REPLACE(0x140638860,leaf::CombatantBehaviorClass_Any_Ability_Flag_MR);
bool Evaluate_Planet_Max_Ratio_MR(void* self,void* context,double* out) {
    auto* s=static_cast<PlanetEvaluator*>(self); if(!s->Planet)return false;
    void* perception=static_cast<EvaluationContext*>(context)->Player->Perception; if(!perception)return false;
    // AIPerceptionSystemClass slot 8: Galactic 1404e1e00, Land/Space 1406b9130.
    auto* targets=Slot<TargetVector*(*)(void*)>(perception,8)(perception); std::int32_t maximum=0;
    std::uint32_t i=0;
    if(targets->Last-targets->First!=0) do {
        void* target=targets->First[i];
        // PlanetAITargetLocationClass slot 6, 1406021a0 -> GameObjectClass*.
        auto* first=Slot<GameObjectClass*(*)(void*)>(target,6)(target); auto* second=Slot<GameObjectClass*(*)(void*)>(target,6)(target);
        auto count=Int_From_Owner_Or_Object_Sub(static_cast<PlanetType*>(static_cast<void*>(second))->Type,first); if(count>maximum)maximum=count;
        ++i;
    } while(static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(targets->Last-targets->First));
    double result=0;
    if(maximum) { const auto count=Int_From_Owner_Or_Object_Sub(static_cast<PlanetType*>(static_cast<void*>(s->Planet))->Type,s->Planet); const double ratio=static_cast<double>(count)/static_cast<double>(maximum); if(!(0.0>ratio))result=ratio>1.0?1.0:ratio; }
    *out=result; return true;
}
REIMPL_REPLACE(0x14065aec0,leaf::Evaluate_Planet_Max_Ratio_MR);
bool Evaluate_Planet_Target_Flag_MR(void* self,void* context,double* out) {
    auto* s=static_cast<PlanetEvaluator*>(self); if(!s->Planet)return false;
    void* perception=static_cast<EvaluationContext*>(context)->Player->Perception;
    void* planet=s->Planet->Get_Interface(3);
    const auto index=gameobject::Planetary_Index(planet);
    // AIPerceptionSystemClass slot 8; PlanetAITargetLocationClass slot 7,
    // 140665760 returns the pointer at +0x30 with no additional arguments.
    auto* targets=Slot<TargetVector*(*)(void*)>(perception,8)(perception); void* target=targets->First[index];
    auto* properties=Slot<TargetProperties*(*)(void*)>(target,7)(target); *out=properties->Flag?1.0:0.0; return true;
}
REIMPL_REPLACE(0x14065bbd0,leaf::Evaluate_Planet_Target_Flag_MR);
bool RetreatPreventionAbilityClass_Remove_Matching_MR(void* self,void* object,void* other) {
    // RetreatPreventionAbilityClass slot 5, 1406eff20: reads both rdx and r8.
    if(!Slot<bool(*)(void*,void*,void*)>(self,5)(self,object,other))return false;
    void* mode=*engine::modes::Manager_Field<void*,0x38>(); if(!mode)return false;
    // GameModeClass slot 30: Land/Space 14017dc70, Galactic 14013b7d0.
    if(!Slot<bool(*)(void*)>(mode,30)(mode))return false;
    // Slot 68: Land 1403b7d40 / Space 1404d7610 (this, owner id) -> object.
    auto* owner=Slot<RetreatOwner*(*)(void*,std::int32_t)>(mode,68)(mode,static_cast<OwnerId*>(object)->Id); if(!owner)return false;
    std::uint8_t key[0x20]; void* selected=Init_Object_Key_From_Name(self,key,object,4); std::int32_t removed=0;
    for(auto* node=owner->Head->Next;node!=owner->Head;) {
        const bool matches=leaf_h::Record_Key_Equal_Raw(node->Key,selected); auto* next=node->Next;
        if(matches) { node->Previous->Next=next; node->Next->Previous=node->Previous; --owner->Size; Clear_Object_Key_Record(node->Key); reimpl::call<void>(0x140769c94,node,std::size_t{0x40}); ++removed; }
        node=next;
    }
    Clear_Object_Key_Record(key); return removed>0;
}
REIMPL_REPLACE(0x14070d460,leaf::RetreatPreventionAbilityClass_Remove_Matching_MR);

// SpaceAmbushBlockStatus lists are constructed in 14073a650 as
// MultiLinkedListClass<GameObjectClass>; +0x28 is the LuaScriptClass reference
// assigned by BlockingStatus::Init (1407d9080).
void* SpaceAmbushBlockStatus_Delete_MR(void* self,std::uint32_t flags) {return engine::lua::Delete_Space_Ambush_Status(self,flags);}
REIMPL_REPLACE(0x14073a000,leaf::SpaceAmbushBlockStatus_Delete_MR);

bool LocomotorCommonClass_Can_Replace_Collision_MR(void* self,std::uint32_t id) {
    struct CollisionData { std::uint8_t Pad[0x248]; std::uint32_t Id; };
    static_assert(offsetof(CollisionData,Id)==0x248);
    auto* s=static_cast<Behavior*>(self); if(!s->Owner||!s->Owner->LocomotorData)return false;
    const auto previous=static_cast<CollisionData*>(static_cast<void*>(s->Owner->LocomotorData))->Id;
    if(previous==id||previous==0)return true;
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    // GameModeClass slot 70: Land 1403b7f20 returns CollisionSystemClass*,
    // Galactic/Space 14017d070 return null; no extra parameters.
    void* system=Slot<void*(*)(void*)>(mode,70)(mode); if(!system)return false;
    void* next=Find_Int_Keyed_Value_JM(system,id); if(!next)return false;
    void* old=Find_Int_Keyed_Value_JM(system,previous); if(!old)return true;
    // CollisionClass slot 6 is float(this). Base 14035deb0; derived
    // MovingVsMoving 140680ce0, MovingVsStopped 140684650,
    // StoppedVsStopped 1406873e0, Terrain 140687e80 all return xmm0 float.
    // Map insertion 1405049e0 and factory 140680420 establish these receivers.
    const float oldPriority=Slot<float(*)(void*)>(old,6)(old);
    const float nextPriority=Slot<float(*)(void*)>(next,6)(next);
    return nextPriority>oldPriority; // comiss/jbe rejects unordered too.
}
REIMPL_REPLACE(0x14042c7d0,leaf::LocomotorCommonClass_Can_Replace_Collision_MR);
}

// Native planet evaluator callback ABI adapters.
namespace engine::ai {
bool Planet_Callback_65aec0(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Planet_Max_Ratio_MR(self,context,const_cast<double*>(output)))!=0;}
bool Planet_Callback_65bbd0(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Planet_Target_Flag_MR(self,context,const_cast<double*>(output)))!=0;}
}
