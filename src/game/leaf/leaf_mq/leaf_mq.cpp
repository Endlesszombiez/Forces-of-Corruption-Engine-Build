#include "game/render/draw_primitive_registry.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/players/index_lookup.hpp"
#include "game/ui/ime_editbox.hpp"
#include "game/render/draw_primitive.hpp"
#include "game/foundation/memory.hpp"
#include <memory>
#include "game/lua/script/string_value.hpp"
#include "game/ui/pushbutton.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/render/global_colors.hpp"
#include "game/render/simple_scene_membership.hpp"
// Recovery group mq. Names describe behavior where original names are unknown.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "leaf_api_mq.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/foundation/root_class.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/statics/static_templates.hpp"
#include "game/lua/script/lua_script.hpp"
#include <cstddef>
#include <cstdint>
namespace {
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
template<class Fn> Fn Slot(void* object, std::size_t index) { return (*static_cast<Fn**>(object))[index]; }
// TextureRectClass, constructor 140260490, RTTI 14084ec88.
struct TextureRect { void* VTable; std::uint8_t Rest[0x88]; };
FIELD(TextureRect,VTable,0); static_assert(sizeof(TextureRect)==0x90);
// DrawPrimitiveClass slot 5 (14026f7d0) takes Color*, slot 8 (1401d14a0)
// takes float. TextureRectClass inherits both. Slot 8 writes no RAX;
// the editbox tail forward uses uintptr_t to preserve the callee's RAX.
std::uintptr_t Color(void* p) { return Slot<std::uintptr_t (*)(void*,const void*)>(p,5)(p,engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Gadget_Shade)); }
std::uintptr_t Animate(void* p,float value) { return Slot<std::uintptr_t (*)(void*,float)>(p,8)(p,value); }
struct RectVector { TextureRect *First,*Last,*End; };
FIELD(RectVector,First,0); FIELD(RectVector,Last,8); FIELD(RectVector,End,16);
std::uint64_t Count(const RectVector& v) { return static_cast<std::uint64_t>((reinterpret_cast<std::intptr_t>(v.Last)-reinterpret_cast<std::intptr_t>(v.First))/0x90); }
void Animate_Vector(RectVector& v,float value) { if(Count(v)!=0) { std::uint32_t i=0; do { Animate(v.First+i,value); ++i; } while(static_cast<std::uint64_t>(i)<Count(v)); } }
void Color_Vector(RectVector& v) { if(Count(v)!=0) { std::uint32_t i=0; do { Color(v.First+i); ++i; } while(static_cast<std::uint64_t>(i)<Count(v)); } }
// Offsets established by these gadget methods and their TextureRect constructors.
struct Slider { std::uint8_t Pad0[0x78]; std::uint8_t Dirty; std::uint8_t Pad79[0x67]; RectVector Frames; TextureRect Thumb,Track,Highlight; };
FIELD(Slider,Dirty,0x78); FIELD(Slider,Frames,0xe0); FIELD(Slider,Thumb,0xf8); FIELD(Slider,Track,0x188); FIELD(Slider,Highlight,0x218);
struct Editbox { std::uint8_t Pad0[0x160]; RectVector Frames; TextureRect Background; std::uint8_t Pad208[0x38]; TextureRect Text; };
FIELD(Editbox,Frames,0x160); FIELD(Editbox,Background,0x178); FIELD(Editbox,Text,0x240);
struct Scrollbar { std::uint8_t Pad0[0xb0]; RectVector Frames; TextureRect Up,Down,Thumb; };
FIELD(Scrollbar,Frames,0xb0); FIELD(Scrollbar,Up,0xc8); FIELD(Scrollbar,Down,0x158); FIELD(Scrollbar,Thumb,0x1e8);
struct Progressbar { std::uint8_t Pad0[0x78]; std::uint8_t Dirty; std::uint8_t Pad79[0x27]; TextureRect Background,Fill; RectVector Frames; };
FIELD(Progressbar,Dirty,0x78); FIELD(Progressbar,Background,0xa0); FIELD(Progressbar,Fill,0x130); FIELD(Progressbar,Frames,0x1c0);
// DrawRectClass constructor 14026c4e0 constructs four FillRectClass children.
struct DrawRect { std::uint8_t Pad0[0x1c]; float X,Y,Width,Height; std::uint8_t Pad2c[0x24]; void *Top,*Left,*Bottom,*Right; float Thickness; };
FIELD(DrawRect,X,0x1c); FIELD(DrawRect,Y,0x20); FIELD(DrawRect,Width,0x24); FIELD(DrawRect,Height,0x28); FIELD(DrawRect,Top,0x50); FIELD(DrawRect,Left,0x58); FIELD(DrawRect,Bottom,0x60); FIELD(DrawRect,Right,0x68); FIELD(DrawRect,Thickness,0x70);
// Pushbutton: texture smart pointer within second TextureRect at +78.
struct PixelRect { std::uint32_t Left,Top,Width,Height; };
FIELD(PixelRect,Left,0); FIELD(PixelRect,Top,4); FIELD(PixelRect,Width,8); FIELD(PixelRect,Height,12);
struct Button { std::uint8_t Pad0[0x78]; std::uint8_t Dirty; std::uint8_t Pad79[0x27]; TextureRect Normal; struct { std::uint8_t Prefix[0x78]; RefCountClass* Texture; std::uint8_t Tail[0x10]; } Active; TextureRect Pressed; std::uint8_t Pad250[0x30]; PixelRect NormalRect; std::uint8_t Pad290[0x30]; PixelRect ActiveRect; std::uint8_t Pad2d0[0x30]; PixelRect PressedRect; void* TextureMode; std::uint8_t Pad318[0x10]; RefCountClass* ActiveTexture; TextureRect Caption; std::uint8_t Pad3c0[0x58]; float CaptionX,CaptionY; };
FIELD(Button,Dirty,0x78); FIELD(Button,Normal,0xa0); static_assert(offsetof(Button,Active)+offsetof(decltype(Button::Active),Texture)==0x1a8); FIELD(Button,Active,0x130); FIELD(Button,Pressed,0x1c0); FIELD(Button,NormalRect,0x280); FIELD(Button,ActiveRect,0x2c0); FIELD(Button,PressedRect,0x300); FIELD(Button,TextureMode,0x310); FIELD(Button,ActiveTexture,0x328); FIELD(Button,Caption,0x330); FIELD(Button,CaptionX,0x418); FIELD(Button,CaptionY,0x41c);
void Pixel(void* p,const PixelRect& r) { leaf::Set_Texture_Pixel_Rect_BQ(p,r.Left,r.Top,r.Width,r.Height); }
struct PrimitiveVector { void* VTable; void** Data; std::int32_t Size; std::uint32_t CapacityFlags; };
FIELD(PrimitiveVector,Data,8); FIELD(PrimitiveVector,Size,0x10); FIELD(PrimitiveVector,CapacityFlags,0x14);

// alD3dEffect secondary interface at complete object +30. D3DXCreateEffect
// in 1401ae720 writes complete+68, hence +38 here.
struct EffectTexture { RefCountClass* Object; std::uint8_t Pad8[0x20]; const char* Handle; std::uint8_t Pad30[8]; };
FIELD(EffectTexture,Object,0); FIELD(EffectTexture,Handle,0x28); static_assert(sizeof(EffectTexture)==0x38);
struct EffectInterface { std::uint8_t Pad0[0x38]; void* Effect; std::uint8_t Pad40[0xe8]; EffectTexture* Textures; std::int32_t Count; };
FIELD(EffectInterface,Effect,0x38); FIELD(EffectInterface,Textures,0x128); FIELD(EffectInterface,Count,0x130);
// alD3dTransitionEffectAlphaFade, constructor 1401b20b0; texture +20,
// alD3dEffectInstance (14018b120 from 14013e0f0) +28.
struct Fade { void* VTable; std::uint8_t Pad8[8]; MultiLinkedListMember Membership; RefCountClass* Texture; RefCountClass* Effect; };
FIELD(Fade,VTable,0); FIELD(Fade,Membership,0x10); FIELD(Fade,Texture,0x20); FIELD(Fade,Effect,0x28);
// LandModeClass zone list (1403b5a60 adds the indexed refcounted zones).
struct Zone { void* VTable; std::uint8_t Pad8[0x148]; std::int32_t Index; };
FIELD(Zone,VTable,0); FIELD(Zone,Index,0x150);
struct LandMode { std::uint8_t Pad0[0x3a0]; Zone **First,**Last; };
FIELD(LandMode,First,0x3a0); FIELD(LandMode,Last,0x3a8);
// TeamLocomotorBehaviorClass has BehaviorClass owner +28.
struct TeamLocomotor { std::uint8_t Pad0[0x28]; IRootClass* Owner; };
FIELD(TeamLocomotor,Owner,0x28);
// Planetary evaluators: cached GameObjectClass +98. The perception is
// context+58 -> AIManagerClass +40 (see neighboring evaluator 14065b000).
struct Evaluator { std::uint8_t Pad0[0x98]; IRootClass* Planet; };
FIELD(Evaluator,Planet,0x98);
struct EvaluationManager { std::uint8_t Pad0[0x40]; void* Perception; };
FIELD(EvaluationManager,Perception,0x40);
struct EvaluationContext { std::uint8_t Pad0[0x58]; EvaluationManager* Manager; };
FIELD(EvaluationContext,Manager,0x58);
struct TargetTable { void** First; }; FIELD(TargetTable,First,0);
struct Reachability { std::uint8_t Pad0[0x205]; std::uint8_t Flag205,Flag206; };
FIELD(Reachability,Flag205,0x205); FIELD(Reachability,Flag206,0x206);
struct GoalDefinition { std::uint8_t Pad0[0x2c]; std::uint32_t Kind; }; FIELD(GoalDefinition,Kind,0x2c);
struct GoalType { GoalDefinition* Definition; }; FIELD(GoalType,Definition,0);
struct Goal { void* VTable; std::uint8_t Pad8[0x40]; GoalType* Type; std::uint8_t Pad50[8]; game::AITargetLocationClass* Target; };
FIELD(Goal,VTable,0); FIELD(Goal,Type,0x48); FIELD(Goal,Target,0x58);
struct GoalSystem { std::uint8_t Pad0[0x38]; std::uint8_t Goals[0x40]; }; FIELD(GoalSystem,Goals,0x38);
// EnableRadarAbilityClass +178 selects all players; per-mode player record
// holds its ObjectKeyRecord vector at +218.
struct Radar { std::uint8_t Pad0[0x178]; std::uint8_t AllPlayers; }; FIELD(Radar,AllPlayers,0x178);
struct Owner { std::uint8_t Pad0[0x58]; std::int32_t PlayerId; }; FIELD(Owner,PlayerId,0x58);
struct Player { std::uint8_t Pad0[0x4c]; std::int32_t Id; }; FIELD(Player,Id,0x4c);
struct PlayerRecord { std::uint8_t Pad0[0x218]; std::uint8_t Effects[0x18]; }; FIELD(PlayerRecord,Effects,0x218);
struct KeyRecord { void* Object; std::uint64_t Key; std::uint32_t Value; std::uint8_t Pad14[0xc]; };
FIELD(KeyRecord,Object,0); FIELD(KeyRecord,Key,8); FIELD(KeyRecord,Value,0x10); static_assert(sizeof(KeyRecord)==0x20);
struct PlayerTable { void **First,**Last; }; FIELD(PlayerTable,First,0); FIELD(PlayerTable,Last,8);
std::int32_t Player_Count() { auto* p=::players::Primary_Field<PlayerTable>(); return static_cast<std::int32_t>((reinterpret_cast<std::intptr_t>(p->Last)-reinterpret_cast<std::intptr_t>(p->First))>>3); }
// PlanetAITargetLocationClass slot 7 is 140665760 -> +30; constructor
// 140665530 stores PlanetReachabilityClass (140663530) in that member.
Reachability* Planet_Reachability(void* evaluator,void* context) {
    auto* s=static_cast<Evaluator*>(evaluator); auto* c=static_cast<EvaluationContext*>(context);
    void* perception=c->Manager->Perception;
    void* data=s->Planet->Get_Interface(3);
    const auto index=gameobject::Planetary_Index(data);
    // AIPerceptionSystemClass slot 8: Galactic 1404e1e00, tactical 1406b9130.
    auto* table=Slot<TargetTable* (*)(void*)>(perception,8)(perception);
    auto* target=static_cast<game::AITargetLocationClass*>(table->First[index]);
    return static_cast<Reachability*>(target->VTable->Unknown_Slot_7(target));
}

// ReferenceListClass<alDrawPrimitive>, constructor 140195430 registers
// the member at primitive+10. Node value at +18 is that member pointer.
struct Primitive { void* VTable; std::uint8_t Pad8[8]; MultiLinkedListMember Membership; std::uint32_t Vertices; std::uint8_t Removed; };
FIELD(Primitive,VTable,0); FIELD(Primitive,Membership,0x10); FIELD(Primitive,Vertices,0x20); FIELD(Primitive,Removed,0x24);
struct PrimitiveNode { PrimitiveNode *Prev,*Next; std::uint8_t Pad10[8]; MultiLinkedListMember* Member; };
FIELD(PrimitiveNode,Prev,0); FIELD(PrimitiveNode,Next,8); FIELD(PrimitiveNode,Member,0x18);
Primitive* Enclosing_Primitive(MultiLinkedListMember* member) { return member?reinterpret_cast<Primitive*>(reinterpret_cast<std::uintptr_t>(member)-offsetof(Primitive,Membership)):nullptr; }
// alRenderable, inherited RefCountClass and MultiLinkedListMember; culling
// subobject +20, membership +10, flags +32 and scene +b0 (1401b34a0).
struct Renderable { void* VTable; std::uint8_t Pad8[8]; MultiLinkedListMember Membership; std::uint8_t Cull[0x12]; std::uint8_t Flags; std::uint8_t Pad33[0x7d]; void* Scene; };
FIELD(Renderable,VTable,0); FIELD(Renderable,Membership,0x10); FIELD(Renderable,Cull,0x20); FIELD(Renderable,Flags,0x32); FIELD(Renderable,Scene,0xb0);
struct Scene { std::uint8_t Pad0[0x220]; std::uint8_t Members[0x48]; std::uint8_t Pad268[8]; void *StaticCull,*DynamicCull; };
FIELD(Scene,Members,0x220); FIELD(Scene,StaticCull,0x270); FIELD(Scene,DynamicCull,0x278);
// Queue constructor 14053b5c0 creates MultiLinkedListClass<AIPlanetBuildTaskClass>.
// Selected AIBuildTaskClass at +18 is assigned from task+38 by 14053cd60;
// task+38 is set from AIBuildTaskClass::Update by 140695720. Its RefCount
// subobject at +30 uses table 1408b3ba8 and slot 1 = 1401f92c0.
struct TaskList { void* VTable; std::uint8_t Pad8[0x28]; std::int32_t Count; };
FIELD(TaskList,VTable,0); FIELD(TaskList,Count,0x30);
struct BuildTask { std::uint8_t Pad0[0x30]; RefCountClass Reference; };
FIELD(BuildTask,Reference,0x30);
struct BuildQueue { MultiLinkedListMember Listener; TaskList* Tasks; BuildTask* Selected; std::uint8_t Pad20[0x18]; std::uint8_t* Records[3]; };
FIELD(BuildQueue,Listener,0); FIELD(BuildQueue,Tasks,0x10); FIELD(BuildQueue,Selected,0x18); FIELD(BuildQueue,Records,0x38);
#undef FIELD
}
namespace leaf {
std::uintptr_t GUIGadgetTrackbarSliderClass_Reset_MQ(void* self) {
    auto* s=static_cast<Slider*>(self); Color_Vector(s->Frames); Color(&s->Track); Color(&s->Highlight); auto result=Color(&s->Thumb); s->Dirty=0; return result;
}
REIMPL_REPLACE(0x1401d6000,leaf::GUIGadgetTrackbarSliderClass_Reset_MQ);
std::uintptr_t GUIGadgetEditboxClass_Animate_MQ(void* self,float value) {
    auto* s=static_cast<Editbox*>(self); Animate_Vector(s->Frames,value); Animate(&s->Background,value); return Animate(&s->Text,value);
}
REIMPL_REPLACE(0x1401e73d0,leaf::GUIGadgetEditboxClass_Animate_MQ);
std::uintptr_t GUIGadgetVScrollbarClass_Animate_MQ(void* self,float value) {
    auto* s=static_cast<Scrollbar*>(self); Animate(&s->Up,value); Animate(&s->Down,value); Animate(&s->Thumb,value); Animate_Vector(s->Frames,value); return 0;
}
REIMPL_REPLACE(0x1401ed620,leaf::GUIGadgetVScrollbarClass_Animate_MQ);
std::uintptr_t GUIGadgetPushbuttonClass_Reset_MQ(void* self) {
    engine::ui::Deactivate_Pushbutton(self); return 0;
}
REIMPL_REPLACE(0x1401ef380,leaf::GUIGadgetPushbuttonClass_Reset_MQ);
std::uintptr_t GUIGadgetProgressbarClass_Reset_MQ(void* self) {
    auto* s=static_cast<Progressbar*>(self); Color(&s->Background); Color(&s->Fill); Color_Vector(s->Frames); s->Dirty=0; return 0;
}
REIMPL_REPLACE(0x1401f29a0,leaf::GUIGadgetProgressbarClass_Reset_MQ);
std::uintptr_t GUIGadgetProgressbarClass_Animate_MQ(void* self,float value) {
    auto* s=static_cast<Progressbar*>(self); Animate(&s->Background,value); Animate(&s->Fill,value); Animate_Vector(s->Frames,value); return 0;
}
REIMPL_REPLACE(0x1401f2e60,leaf::GUIGadgetProgressbarClass_Animate_MQ);
std::uintptr_t DrawRectClass_Move_MQ(void* self,float x,float y) {
    auto* s=static_cast<DrawRect*>(self); s->X=x+s->X; s->Y=s->Y-y;
    // FillRectClass slot 3 is 140268310: (this,float,float), RAX forward.
    using Fn=std::uintptr_t (*)(void*,float,float);
    Slot<Fn>(s->Top,3)(s->Top,x,y); Slot<Fn>(s->Left,3)(s->Left,x,y);
    Slot<Fn>(s->Bottom,3)(s->Bottom,s->Thickness+x,(y+s->Height)-s->Thickness);
    const float rightX=(x+s->Width)-s->Thickness; const float rightY=s->Thickness+y;
    return Slot<Fn>(s->Right,3)(s->Right,rightX,rightY);
}
REIMPL_REPLACE(0x14026c820,leaf::DrawRectClass_Move_MQ);
bool PositionWrapper_Equals_MQ(void* self,void* other) {
    auto* s=static_cast<luascript::PositionWrapper*>(self); auto* var=static_cast<luascript::LuaVar*>(other);
    if(!var) return false;
    auto* type=var->Get_Type_Info();
    while(type && !engine::lua::Type_Matches(type,0x140a44290)) type=type->Parent;
    if(!type) return false;
    var->AddRef(); auto* p=static_cast<luascript::PositionWrapper*>(other);
    const bool equal=p->X==s->X && p->Y==s->Y && p->Z==s->Z; var->Release(); return equal;
}
REIMPL_REPLACE(0x14060ef00,leaf::PositionWrapper_Equals_MQ);
void Create_Draw_Primitive_MQ(void*,void* vector,const float* rect,const void* color) {
    namespace g=engine::graphics;
    const float horizontal=static_cast<float>(Read_First_Of_Zeroed_Pair()),vertical=static_cast<float>(Read_Second_Of_Zeroed_Pair());
    std::unique_ptr<void,decltype(&foundation::Deallocate)> memory(game_stl::Game_New(sizeof(g::Draw_Primitive)),foundation::Deallocate);
    g::Construct_Draw_Primitive(memory.get());
    struct Guard {void* Object;~Guard(){if(Object)engine::graphics::Destroy_Draw_Primitive(Object);}} guard{memory.get()};
    g::Set_Draw_Position(memory.get(),rect[0]/horizontal,rect[1]/vertical);
    g::Set_Draw_Extent(memory.get(),rect[2]/horizontal,rect[3]/vertical);g::Set_Draw_Color(memory.get(),color);
    engine::ui::Reserve_IME_Render_Publication(vector);engine::ui::Publish_IME_Render(vector,memory.get());guard.Object=nullptr;memory.release();
}

REIMPL_REPLACE(0x1401f3510,leaf::Create_Draw_Primitive_MQ);

std::uintptr_t LandModeClass_Remove_Zone_MQ(void* self,std::int32_t index) {
    auto* s=static_cast<LandMode*>(self); Zone** end=s->Last; Zone** dst=s->First+index; Zone** src=dst+1;
    // RefCountClass slots 0/1, implementations 1401f92b0 / 1401f92c0.
    if(src!=end) { do { auto* old=*dst; auto* next=*src;
        if(old!=next) { if(old) { Slot<std::uint32_t (*)(void*)>(old,1)(old); next=*src; } *dst=next; if(next) Slot<std::uint32_t (*)(void*)>(next,0)(next); }
        ++dst; ++src;
    } while(src!=end); end=s->Last; }
    if(end[-1]) { Slot<std::uint32_t (*)(void*)>(end[-1],1)(end[-1]); end=s->Last; }
    s->Last=end-1;
    auto count=static_cast<std::int64_t>(s->Last-s->First);
    for(std::int32_t i=0;i<static_cast<std::int32_t>(count);++i) { s->First[i]->Index=i; count=s->Last-s->First; }
    return static_cast<std::uintptr_t>(count);
}
REIMPL_REPLACE(0x1403baaf0,leaf::LandModeClass_Remove_Zone_MQ);
bool TeamLocomotorBehaviorClass_Set_Destination_MQ(void* self,const float* destination) {
    auto* s=static_cast<TeamLocomotor*>(self); void* team=s->Owner->Get_Interface(0x16); if(!team) return false;
    auto count=collision::Interface_Member_Count(team); std::int32_t i=0;
    if(count>0) do {
        auto* member=static_cast<IRootClass*>(collision::Interface_Member_At(team,i));
        if(member) { void* locomotor=member->Get_Interface(1); if(locomotor) {
            // LocomotorBehaviorClass slot 68: folded true/false, Team 1406305a0;
            // all read only self. Slot 67 takes Vector3*: Walk 14061e4b0,
            // Fighter 1405cb490, SimpleSpace 140625620, Team 14062fe10.
            if(Slot<bool (*)(void*)>(locomotor,68)(locomotor)) Slot<std::uintptr_t (*)(void*,const float*)>(locomotor,67)(locomotor,destination);
        } }
        ++i; count=collision::Interface_Member_Count(team);
    } while(i<count);
    return false;
}
REIMPL_REPLACE(0x14062fe10,leaf::TeamLocomotorBehaviorClass_Set_Destination_MQ);
bool Evaluate_Planet_Flag205_MQ(void* self,void* context,double* result) {
    if(!static_cast<Evaluator*>(self)->Planet) return false;
    *result=Planet_Reachability(self,context)->Flag205?(0x1p+0):0.0; return true;
}
REIMPL_REPLACE(0x14065bb30,leaf::Evaluate_Planet_Flag205_MQ);
bool Evaluate_Planet_Flag206_MQ(void* self,void* context,double* result) {
    if(!static_cast<Evaluator*>(self)->Planet) return false;
    *result=Planet_Reachability(self,context)->Flag206?(0x1p+0):0.0; return true;
}
REIMPL_REPLACE(0x14065bc70,leaf::Evaluate_Planet_Flag206_MQ);
bool GalacticGoalSystemClass_Contains_Or_Unreachable_MQ(void* self,void* goal) {
    auto* s=static_cast<GoalSystem*>(self); auto* g=static_cast<Goal*>(goal); void* reference=goal;
    // Goal objects inherit RefCountClass slots 0/1, 1401f92b0 / 1401f92c0.
    if(goal) Slot<std::uint32_t (*)(void*)>(goal,0)(goal);
    const bool found=Contains_Target_Predicate_KT(s->Goals,&reference);
    if(reference) Slot<std::uint32_t (*)(void*)>(reference,1)(reference);
    if(found) return true;
    if(!g->Target) return false;
    auto* target=g->Target;
    void* reachability=target->VTable->Unknown_Slot_7(target);
    // Reachability slot 6: Planet 140664450 / Zone 14073f710,
    // pointer(this,uint32 kind,int32 index,vector* exclude,vector* include).
    return Slot<void* (*)(void*,std::uint32_t,std::int32_t,void*,void*)>(reachability,6)(reachability,g->Type->Definition->Kind,-1,nullptr,nullptr)==nullptr;
}
REIMPL_REPLACE(0x1406b84f0,leaf::GalacticGoalSystemClass_Contains_Or_Unreachable_MQ);
bool EnableRadarAbilityClass_Remove_MQ(void* self,void* object,void* target) {
    // Slot 5 (1406eff20) reads both RDX and incoming R8 before any call.
    if(!Slot<bool (*)(void*,void*,void*)>(self,5)(self,object,target)) return false;
    auto* mode=game::Active_Game_Mode(); if(!mode) return false;
    auto remove=[&](void* record) {
        KeyRecord key;
        void* initialized=Init_Object_Key_From_Name(self,&key,object,0);
        const bool result=reimpl::original<bool (*)(void*,const void*)>(0x1403a5920)(static_cast<PlayerRecord*>(record)->Effects,initialized);
        Clear_Object_Key_Record(&key); return result;
    };
    if(static_cast<Radar*>(self)->AllPlayers) {
        bool result=true; std::int32_t i=0;
        if(Player_Count()>0) do {
            auto* player=::players::Native_Index_Lookup<Player* (*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),i);
            void* record=mode->Get_Player_Record(player->Id); if(record) result=static_cast<bool>(result & remove(record));
            ++i;
        } while(i<Player_Count());
        return result;
    }
    void* record=mode->Get_Player_Record(static_cast<Owner*>(object)->PlayerId);
    return record?remove(record):false;
}
REIMPL_REPLACE(0x1406f9830,leaf::EnableRadarAbilityClass_Remove_MQ);

std::uintptr_t Update_Draw_Primitives_MQ(float elapsed) {
    auto* node=reinterpret_cast<PrimitiveNode*>(engine::graphics::Draw_Primitive_Registry().Sentinel.RingNext); auto* head=reinterpret_cast<PrimitiveNode*>(&engine::graphics::Draw_Primitive_Registry().Sentinel);
    engine::graphics::Draw_Primitive_Vertex_Total()=0; std::uintptr_t result=0;
    while(node!=head) {
        auto* primitive=Enclosing_Primitive(node->Member);
        // alDrawPrimitive slot 5 (14001fa90, no-op) receives elapsed in XMM1.
        // Slot 4 (140195810) returns uint32 vertex count; slot 1 (1401f92c0)
        // releases this. No concrete slot-5 override is recorded in RTTI.
        Slot<void (*)(void*,float)>(primitive,5)(primitive,elapsed);
        const auto count=Slot<std::uint32_t (*)(void*)>(primitive,4)(primitive); primitive->Vertices=count; result=count;
        if(!primitive->Removed) { engine::graphics::Draw_Primitive_Vertex_Total()+=count; node=node->Next; }
        else { primitive=Enclosing_Primitive(node->Member); if(primitive) {
            node=node->Next; void* detached=Detach_Intrusive_Membership_BP(&engine::graphics::Draw_Primitive_Registry(),&primitive->Membership);
            result=reinterpret_cast<std::uintptr_t>(detached);
            if(detached) result=Slot<std::uint32_t (*)(void*)>(primitive,1)(primitive);
        } }
    }
    return result;
}
REIMPL_REPLACE(0x140195650,leaf::Update_Draw_Primitives_MQ);
std::uintptr_t alSimpleScene_Add_Renderable_MQ(void* self,void* renderable) {return engine::graphics::Add_Simple_Scene_Object(self,renderable);}
}

// Native planet evaluator callback ABI adapters.
namespace engine::ai {
bool Planet_Callback_65bb30(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Planet_Flag205_MQ(self,context,const_cast<double*>(output)))!=0;}
bool Planet_Callback_65bc70(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Planet_Flag206_MQ(self,context,const_cast<double*>(output)))!=0;}
}
