#include "game/statics/tiny_templates.hpp"
#include "game/ui/preview_lists.hpp"
#include "game/ai/perceptual_wrappers.hpp"
#include "game/text/text_crawl.hpp"
#include "game/lua/script/target_wrapper.hpp"
#include "game/lua/script/script_proxy.hpp"
#include "game/render/simple_scene_membership.hpp"
#include "game/render/renderable.hpp"
#include "game/render/light_source.hpp"
#include "game/net/connection.hpp"
// Indirect recovery group ny. Layouts follow the assigned instructions.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include <windows.h>
#include <immintrin.h>
#include <bit>
#include <cstddef>
#include <cstdint>

namespace {
#define FIELD(T, F, O) static_assert(offsetof(T, F) == O)
template<class F> F Slot(void* object, std::size_t slot) { return (*static_cast<F**>(object))[slot]; }
// alHModel children (14012b330), each an alRenderable at the second qword.
struct Child { std::uintptr_t Bone; void* Renderable; };
static_assert(sizeof(Child)==0x10); FIELD(Child,Renderable,8);
struct Model { std::uint8_t Pad[0x31]; std::uint8_t Flags; std::uint8_t Pad32[0xbe]; Child* First; Child* Last; };
FIELD(Model,Flags,0x31); FIELD(Model,First,0xf0); FIELD(Model,Last,0xf8);
std::uint64_t ChildCount(Model* m) { return static_cast<std::uint64_t>(std::bit_cast<std::int64_t>(std::uintptr_t(m->Last)-std::uintptr_t(m->First)) >> 4); }
// alScene dynamic reference vector, used by 140137070 and 1405f0d40.
struct ReferenceOwner { std::uint8_t Pad[0x128]; DynamicVectorClass<void*> References; };
FIELD(ReferenceOwner,References,0x128);
// alRenderable parent chain; Get_Type is alObject slot 4.
struct Renderable { game::RenderTypeVTable* VTable; std::uint8_t Pad[0xa8]; Renderable* Parent; std::uint8_t PadB8[0x68]; void* Light; };
FIELD(Renderable,VTable,0); FIELD(Renderable,Parent,0xb0); FIELD(Renderable,Light,0x120);
struct QueryNode { void* Unknown; void* CullObject; void* Unknown10; QueryNode* Next; };
FIELD(QueryNode,CullObject,8); FIELD(QueryNode,Next,0x18);
struct CulledRenderable { std::uint8_t Pad[0x20]; std::uint8_t CullObject; };
FIELD(CulledRenderable,CullObject,0x20);
struct QueryChain { void* Unknown; QueryNode* First; };
FIELD(QueryChain,First,8);
// GUI manager list and GUI dialog entry, as in 1401c2960/1401e1ef0.
struct Node { Node* Next; Node* Previous; void* Value; };
FIELD(Node,Next,0); FIELD(Node,Value,0x10);
struct Dialog { std::int32_t Id; std::uint8_t Pad[0xdc]; std::uint8_t Hidden; };
FIELD(Dialog,Id,0); FIELD(Dialog,Hidden,0xe0);
struct DialogManager { std::uint8_t Pad[0x90]; Node* Head; std::uint64_t Count; };
FIELD(DialogManager,Head,0x90); FIELD(DialogManager,Count,0x98);
void* FindGadget(void* self,std::int32_t id,const std::string* name,std::uintptr_t& miss) {
    miss=0;
    auto* manager=static_cast<DialogManager*>(self);
    if(!manager->Count) return nullptr;
    auto* head=manager->Head;
    miss=reinterpret_cast<std::uintptr_t>(head);
    for(auto* node=head->Next;node!=head;node=node->Next) {
        auto* dialog=static_cast<Dialog*>(node->Value);
        if(!dialog->Hidden && dialog->Id==id) { miss=0; return dialog ? leaf::Find_Entry_By_Name(dialog,name) : nullptr; }
    }
    return nullptr;
}
// Constructor 1402096a0: two unaligned dwords at +34/+38 are zeroed together.
struct IntWord { std::int32_t Value; std::uint16_t Flags; std::uint16_t Padding; };
struct SyncRecord {
    std::uint32_t State; std::uint8_t Pad4[4]; void* First; void* Second;
    std::int32_t Index; std::uint8_t Active; std::uint8_t Pad1d[3];
    void* Third; void* Fourth; std::uint8_t Enabled; std::uint8_t Pad31[3];
    std::uint32_t Low,High; std::uint8_t Pad3c[4]; IntWord Value;
    Node* Head; std::uint64_t Count; void* Pending; void* Owner; CRITICAL_SECTION Lock;
};
FIELD(SyncRecord,State,0); FIELD(SyncRecord,First,8); FIELD(SyncRecord,Second,0x10);
FIELD(SyncRecord,Index,0x18); FIELD(SyncRecord,Active,0x1c); FIELD(SyncRecord,Third,0x20);
FIELD(SyncRecord,Fourth,0x28); FIELD(SyncRecord,Enabled,0x30); FIELD(SyncRecord,Low,0x34);
FIELD(SyncRecord,High,0x38); FIELD(SyncRecord,Value,0x40); FIELD(SyncRecord,Head,0x48);
FIELD(SyncRecord,Count,0x50); FIELD(SyncRecord,Pending,0x58); FIELD(SyncRecord,Owner,0x60); FIELD(SyncRecord,Lock,0x68);
// LuaScriptWrapper/AITargetLocationWrapper constructors install a listener at
// +28 and keep their LuaScriptClass / AITargetLocation reference at +38.
struct Wrapper { void* VTable; std::uint8_t Pad8[0x20]; void* ListenerVTable; void* Links; void* Resource; };
FIELD(Wrapper,ListenerVTable,0x28); FIELD(Wrapper,Resource,0x38);
struct Listener { void* VTable; void* Links; void* Resource; };
FIELD(Listener,Resource,0x10);
using Release = std::uint32_t (*)(void*);
// DrawPrimitiveClass/TextureRectClass (14025ff10): position and extent floats.
struct RectangleLayout { void* VTable; std::uint8_t Pad8[0x14]; float X,Y,Width,Height; };
FIELD(RectangleLayout,X,0x1c); FIELD(RectangleLayout,Y,0x20); FIELD(RectangleLayout,Width,0x24); FIELD(RectangleLayout,Height,0x28);
float PixelFloor(float value) {
    const auto truncated=_mm_cvttss_si32(_mm_set_ss(value));
    if(truncated==INT32_MIN) return value;
    // UCOMISS sets ZF on unordered, so NaN follows the equality path too.
    if(static_cast<float>(truncated)==value) return value;
    const auto sign=static_cast<std::int32_t>(std::bit_cast<std::uint32_t>(value)>>31);
    return static_cast<float>(truncated-sign);
}
// AnimatedObjectClass resource links at +68/+70 (3893e0 calls the cleanup).
struct ResourceLinks { std::uint8_t Pad[0x68]; void* Resource; void* Owner; };
FIELD(ResourceLinks,Resource,0x68); FIELD(ResourceLinks,Owner,0x70);
// 1402713b0 creates RtsSceneClass (272100) and stores it at +0.
struct SceneRecord { void* Scene; void* Camera; std::uint8_t Pad[0xd]; std::uint8_t Disabled; std::uint8_t CameraFlag; };
FIELD(SceneRecord,Scene,0); FIELD(SceneRecord,Camera,8); FIELD(SceneRecord,Disabled,0x1d); FIELD(SceneRecord,CameraFlag,0x1e);
std::uintptr_t RenderScenes(std::uintptr_t global) {
    engine::ui::Preview_List(false);engine::ui::Preview_List(true);engine::ui::Preview_Traversal traversal;
    auto* head=*engine::ui::Preview_Head<Node>(global==0x140b0a2e8);
    for(auto* node=head->Next;node!=head;node=node->Next) {
        auto* record=static_cast<SceneRecord*>(node->Value);
        if(!record->Disabled && record->Scene) {
            if(record->Camera) reimpl::original<void (*)(void*,std::uint8_t,std::uint8_t,std::uint8_t)>(0x140261870)(record->Camera,record->CameraFlag,1,1);
            // SceneClass slot 10: SimpleScene 140267c90, RtsScene 1402754f0.
            Slot<std::uintptr_t (*)(void*,std::int32_t)>(record->Scene,10)(record->Scene,0);
            head=*engine::ui::Preview_Head<Node>(global==0x140b0a2e8);
        }
    }
    return reinterpret_cast<std::uintptr_t>(head);
}
struct Record72 { std::uint8_t Data[0x48]; };
static_assert(sizeof(Record72)==0x48);
struct ObjectManager { std::uint8_t Pad[0x548]; Record72* Lists; };
FIELD(ObjectManager,Lists,0x548);
struct ObjectState { std::uint8_t Pad[0x198]; std::uint32_t Active; };
FIELD(ObjectState,Active,0x198);
// GameObjectClass and its owner/transport relationships (566aa0).
struct GameObject { void* VTable; std::uint8_t Pad8[0x10]; std::uint8_t Membership[0x10]; std::uint8_t Pad28[0x30]; std::int32_t PlayerId; std::uint8_t Pad5c[0x1c]; float Position[3]; std::uint8_t Pad84[0x6c]; ObjectState* State; std::uint8_t PadF8[0x1a0]; void* Type; void* Renderable; std::uint8_t Pad2a8[8]; GameObject* Linked; std::uint8_t Pad2b8[0x90]; std::uint8_t TransportIndex; };
FIELD(GameObject,Membership,0x18); FIELD(GameObject,PlayerId,0x58); FIELD(GameObject,Position,0x78); FIELD(GameObject,State,0xf0); FIELD(GameObject,Type,0x298); FIELD(GameObject,Renderable,0x2a0); FIELD(GameObject,Linked,0x2b0); FIELD(GameObject,TransportIndex,0x348);
struct Transport { std::uint8_t Pad[0x148]; GameObject* Object; };
FIELD(Transport,Object,0x148);
struct OwnerObject { std::uint8_t Pad[0x78]; float Position[3]; std::uint8_t Pad84[0x6c]; Transport* TransportData; };
FIELD(OwnerObject,Position,0x78); FIELD(OwnerObject,TransportData,0xf0);
struct Behavior { std::uint8_t Pad[0x28]; OwnerObject* Owner; };
FIELD(Behavior,Owner,0x28);
// Draw3DTextCrawl database: 489d30 inserts 5d8b20-constructed objects.
struct CrawlNode { CrawlNode* Left; CrawlNode* Parent; CrawlNode* Right; std::uint8_t Pad18[0x10]; void* Crawl; };
FIELD(CrawlNode,Left,0); FIELD(CrawlNode,Crawl,0x28);
struct CrawlDatabase { std::uint8_t Enabled; std::uint8_t Pad1[0x2f]; CrawlNode* Head; std::uint64_t Count; };
FIELD(CrawlDatabase,Enabled,0); FIELD(CrawlDatabase,Head,0x30); FIELD(CrawlDatabase,Count,0x38);
struct Ability { void* VTable; std::uint8_t Pad8[0x39]; std::uint8_t Enabled; std::uint8_t Pad42[0x12e]; void* Context; };
FIELD(Ability,Enabled,0x41); FIELD(Ability,Context,0x170);
struct TypeEvaluator { void* VTable; std::uint8_t Pad8[0x10]; void* SignalVTable; std::uint8_t Pad20[0x68]; void* Type; };
FIELD(TypeEvaluator,SignalVTable,0x18); FIELD(TypeEvaluator,Type,0x88);
struct ObjectEvaluator { std::uint8_t Pad[0x98]; GameObject* Object; };
FIELD(ObjectEvaluator,Object,0x98);
} // namespace

namespace leaf {
std::uint64_t alHModel_Set_Child_Flag_NY(void* self,std::uint8_t flag) {
    auto* model=static_cast<Model*>(self);
    model->Flags=static_cast<std::uint8_t>((model->Flags&0xbf)|(flag<<6));
    auto count=ChildCount(model);
    if(count) { std::uint32_t i=0; do {
        void* child=model->First[i].Renderable;
        // alRenderable slot 17: 14012f150, alHModel 14012cf90,
        // alRenderableMesh 14014c8f0, all (self,byte), no XMM return.
        Slot<std::uintptr_t (*)(void*,std::uint8_t)>(child,17)(child,flag);
        ++i; count=ChildCount(model);
        if(static_cast<std::uint64_t>(i)>=count) break;
    } while(true); }
    return count;
}

std::uintptr_t Append_Renderable_Reference_NY(void* self,void* object) {
    auto& vector=static_cast<ReferenceOwner*>(self)->References;
    auto count=vector.ActiveCount; const auto capacity=vector.VectorMax;
    if(count>=capacity) { auto growth=capacity/10; if(growth<10)growth=10; Resize_Reference_Vector_BV(&vector,static_cast<std::uint32_t>(capacity+growth),0,1); count=vector.ActiveCount; }
    vector.Vector[count]=object; ++vector.ActiveCount;
    // alRenderable/RefCountClass slot 0, 1401f92b0 reads only RCX.
    return Slot<std::uintptr_t (*)(void*)>(object,0)(object);
}
REIMPL_REPLACE(0x140137070,leaf::Append_Renderable_Reference_NY);
void* Find_Scene_Child_NY(void* self) {
    auto* current=static_cast<Renderable*>(self);
    while(current->Parent) {
        auto* parent=current->Parent;
        // alObject slot 4, e.g. alScene 14019a5b0 returns a descriptor.
        for(auto* type=parent->VTable->Get_Type(reinterpret_cast<game::RenderTypeObject*>(parent));type;type=type->Parent)
            if(type==reinterpret_cast<const game::RenderTypeDescriptor*>(engine::graphics::Scene_Renderable_Type())) return current;
        current=current->Parent;
    }
    return nullptr;
}
REIMPL_REPLACE(0x14013fee0,leaf::Find_Scene_Child_NY);
std::uintptr_t alLightSource_Detach_NY(void* self,void* scene) {
 static_cast<engine::graphics::Light_Source*>(self)->Detach_Scene(scene);return 0;
}
std::uint32_t Query_Renderable_Chain_NY(void* self,void* chain,void* query) {return engine::graphics::Intersect_Scene_Cull_Chain(self,chain,query);}
std::uintptr_t Set_Gadget_Visible_NY(void* self,std::int32_t id,const std::string* name,std::uint8_t visible) {
    std::uintptr_t miss; void* gadget=FindGadget(self,id,name,miss); if(!gadget)return miss;
    // GUIGadgetClass slot 10, 1401e3f30; derived checkbox 1401f1080,
    // listbox 1401d1790, combobox 1401e98a0 all take one byte.
    return Slot<std::uintptr_t (*)(void*,std::uint8_t)>(gadget,10)(gadget,visible);
}
REIMPL_REPLACE(0x1401c30d0,leaf::Set_Gadget_Visible_NY);
std::uintptr_t Set_Gadget_Text_NY(void* self,std::int32_t id,const std::string* name,void* text) {
    std::uintptr_t miss; void* gadget=FindGadget(self,id,name,miss); if(!gadget)return miss;
    // GUIGadgetClass slot 20: text 1401ee3f0, editbox 1401e7640,
    // IME 1401f7130 and button 1401f0270 use the wide-string pointer.
    // Base 14001fa90 and locale indicator 1401f8430 ignore that argument;
    // their integer/residual results are passed through (indirect rule 5).
    return Slot<std::uintptr_t (*)(void*,void*)>(gadget,20)(gadget,text);
}
REIMPL_REPLACE(0x1401c8ea0,leaf::Set_Gadget_Text_NY);

// Entry implemented by game/net/connection.cpp.
std::uintptr_t LuaScriptWrapper_Invalidate_NY(void* self,void* signal) {
    auto* listener=static_cast<Listener*>(self);
    auto* whole=reinterpret_cast<void*>(std::uintptr_t(self)-offsetof(Wrapper,ListenerVTable));
    Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),signal,whole?self:nullptr,0x2f);
    engine::lua::Remove_Script_Proxy_Token(whole);
    std::uintptr_t result=0;
    if(listener->Resource) { // LuaScriptClass slot 1, 1401f92c0.
        result=Slot<Release>(listener->Resource,1)(listener->Resource); listener->Resource=nullptr;
    }
    return result;
}
REIMPL_REPLACE(0x140258960,leaf::LuaScriptWrapper_Invalidate_NY);
std::uintptr_t TextureRect_Align_Bottom_NY(void* self,float bottom) {
    auto* rectangle=static_cast<RectangleLayout*>(self); const float pixels=static_cast<float>(Read_Second_Of_Zeroed_Pair());
    // .rdata 1408007c0 is 0.5f; preserve MULSS/ADDSS/DIVSS order.
    const float y=(PixelFloor(pixels*bottom+0.5f)-0.5f)/pixels-rectangle->Y;
    // DrawPrimitiveClass/TextureRectClass slot 4, 14026f820 (self,float,float).
    return Slot<std::uintptr_t (*)(void*,float,float)>(self,4)(self,rectangle->Width,y);
}
REIMPL_REPLACE(0x1402607d0,leaf::TextureRect_Align_Bottom_NY);
std::uintptr_t TextureRect_Align_Right_NY(void* self,float right) {
    auto* rectangle=static_cast<RectangleLayout*>(self); const float pixels=static_cast<float>(Read_First_Of_Zeroed_Pair());
    const float x=(PixelFloor(pixels*right+0.5f)-0.5f)/pixels-rectangle->X;
    // DrawPrimitiveClass/TextureRectClass slot 4, 14026f820.
    return Slot<std::uintptr_t (*)(void*,float,float)>(self,4)(self,x,rectangle->Height);
}
REIMPL_REPLACE(0x140260850,leaf::TextureRect_Align_Right_NY);
std::uintptr_t Detach_Animated_Resource_NY(void* self) {
    auto* links=static_cast<ResourceLinks*>(self); if(!links->Resource || !links->Owner)return 0;
    auto result=Remove_Reference_NT(links->Owner,links->Resource);
    if(links->Resource) { // alRenderable slot 1, 1401f92c0.
        result=Slot<Release>(links->Resource,1)(links->Resource); links->Resource=nullptr;
    }
    links->Owner=nullptr; return result;
}
REIMPL_REPLACE(0x140264f00,leaf::Detach_Animated_Resource_NY);
std::uintptr_t Render_Primary_Scenes_NY() { return RenderScenes(0x140b0a2f8); }
REIMPL_REPLACE(0x140271740,leaf::Render_Primary_Scenes_NY);
std::uintptr_t Render_Secondary_Scenes_NY() { return RenderScenes(0x140b0a2e8); }
REIMPL_REPLACE(0x1402717c0,leaf::Render_Secondary_Scenes_NY);
std::uintptr_t Remove_Player_Object_NY(void* self,void* target) {
    auto* object=static_cast<GameObject*>(target); if(!object)return 0;
    const auto index=object->PlayerId; if(index<0)return 0;
    const auto bytes=std::bit_cast<std::int64_t>(*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>());
    if(index>=static_cast<std::int32_t>(bytes>>3))return static_cast<std::uintptr_t>(bytes>>3);
    auto* list=static_cast<ObjectManager*>(self)->Lists+index; if(!list)return 0;
    void* removed=leaf::Detach_Intrusive_Membership_BP(list,object->Membership);
    if(!removed)return 0;
    // GameObjectClass / RootClass slot 1, 140340890, Release takes only self.
    Slot<Release>(target,1)(target);
    auto* state=object->State;
    if(state)state->Active=0;
    return reinterpret_cast<std::uintptr_t>(state);
}
REIMPL_REPLACE(0x1402b6a20,leaf::Remove_Player_Object_NY);
std::uintptr_t Clear_Text_Crawl_Database_NY(void* self) {engine::text::Clear_Crawl_Manager(*static_cast<engine::text::Crawl_Manager*>(self));return 0;}
REIMPL_REPLACE(0x14048a180,leaf::Clear_Text_Crawl_Database_NY);
std::uintptr_t Execute_Special_Ability_NY(void* self,void* source,void* target,void* context,std::uint8_t* enabled) {
    if(!source || !enabled)return 0;
    auto* ability=static_cast<Ability*>(self); ability->Context=context;
    // SpecialAbilityClass slot 30: AbsorbBlaster 1406ee840, ArcSweep
    // 1406eec40, TacticalBribe 1405b07c0 read (self,source,target).
    // Stealth 1405926e0 ignores target; EnableAbility 1406f8f70 has a
    // residual integer return. None returns XMM0; rule 5 preserves RAX.
    auto result=Slot<std::uintptr_t (*)(void*,void*,void*)>(self,30)(self,source,target);
    ability->Context=nullptr; *enabled=static_cast<std::uint8_t>((result&0xff)!=0 && ability->Enabled==1);
    return result;
}
REIMPL_REPLACE(0x14048cc30,leaf::Execute_Special_Ability_NY);
void* Resolve_Transport_Target_NY(void* self,void* target) {
    auto* object=static_cast<GameObject*>(target); if(!object)return nullptr;
    auto* behavior=static_cast<Behavior*>(self);
    if(object->TransportIndex==0xff || !behavior->Owner->TransportData)return target;
    auto* transport=behavior->Owner->TransportData->Object;
    if(transport && transport->Linked==object)return transport;
    // GameObjectClass slot 2, 140395ac0: IRootClass::Get_Interface(int32).
    void* contain=Slot<void* (*)(void*,std::int32_t)>(target,2)(target,0x16);
    return Nearest_Contained_Object_CF(contain,behavior->Owner->Position);
}
REIMPL_REPLACE(0x140566aa0,leaf::Resolve_Transport_Target_NY);
void* Find_Object_Emitter_NY(void* self) {
    auto* object=*static_cast<GameObject**>(self); if(!object || !object->Renderable)return nullptr;
    auto* model=static_cast<game::RenderTypeObject*>(reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(object->Renderable)));
    if(!model)return nullptr;
    // alObject slot 4; alEmitter 14013cac0 -> descriptor 140a124d8.
    for(auto* type=model->VTable->Get_Type(model);type;type=type->Parent)
        if(type==engine::graphics::Emitter_Type<game::RenderTypeDescriptor>())return model;
    return nullptr;
}
REIMPL_REPLACE(0x1405ee500,leaf::Find_Object_Emitter_NY);
void* AITargetLocationWrapper_Delete_NY(void* self,std::uint32_t flags) {return engine::lua::Delete_Target_Wrapper(self,flags);}
REIMPL_REPLACE(0x14060e020,leaf::AITargetLocationWrapper_Delete_NY);
std::uintptr_t AITargetLocationWrapper_Invalidate_NY(void* self,void* signal) {return engine::lua::Invalidate_Target_Wrapper(self,signal);}
REIMPL_REPLACE(0x14060e890,leaf::AITargetLocationWrapper_Invalidate_NY);
void* Create_Planet_Type_Evaluator_NY(void* type) {
    if(!type || !leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(type),3,-1))return nullptr;
    return engine::ai::New_Type_Evaluator(type,true);
}
REIMPL_REPLACE(0x140651140,leaf::Create_Planet_Type_Evaluator_NY);
bool Object_Evaluator_Remaining_Count_NY(void* self,void*,double* output) {
    auto* evaluator=static_cast<ObjectEvaluator*>(self); if(!evaluator->Object)return false;
    // GameObjectClass slot 2, 140395ac0 (Get_Interface(3)).
    void* part=Slot<void* (*)(void*,std::int32_t)>(evaluator->Object,2)(evaluator->Object,3);
    const auto used=reimpl::original<std::int32_t (*)(void*,void*)>(0x1403f8af0)(part,evaluator->Object);
    const auto total=reimpl::original<std::int32_t (*)(void*,void*)>(0x140372740)(evaluator->Object->Type,evaluator->Object);
    *output=static_cast<double>(std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(total)-static_cast<std::uint32_t>(used)));
    return true;
}
REIMPL_REPLACE(0x14065e900,leaf::Object_Evaluator_Remaining_Count_NY);
} // namespace leaf

// Native planet evaluator callback ABI adapters.
namespace engine::ai {
bool Planet_Callback_65e900(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Object_Evaluator_Remaining_Count_NY(self,context,const_cast<double*>(output)))!=0;}
}
