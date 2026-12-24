#include "game/foundation/byte_calculation.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/foundation/modifier_functors.hpp"
#include "game/players/index_lookup.hpp"
#include "game/resources/black_market_items.hpp"
#include "game/foundation/movie_database.hpp"
#include "game/ability/ability_runtime.hpp"
#include "game/lua/script/type_wrapper.hpp"
#include "game/modes/manager.hpp"
#include "game/render/texture_rect.hpp"
#include "game/render/terrain_shadow_resources.hpp"
#include "game/render/transform_state.hpp"
#include "game/threading/thread_identity.hpp"
// Original names unknown except RTTI names; layouts follow the assigned disassembly.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_nk/leaf_api_nk.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_in/leaf_api_in.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include <limits>

namespace {
#define FIELD(T, M, O) static_assert(offsetof(T, M) == O)
template<class F> F Slot(void* object, std::size_t slot) { return (*static_cast<F**>(object))[slot]; }
// IRefCountClass slots 0/1, RefCountClass 1401f92b0 / 1401f92c0:
// both read only self and return the 32-bit reference count.
std::uint32_t AddRef(void* p) { return Slot<std::uint32_t(*)(void*)>(p,0)(p); }
std::uint32_t Release(void* p) { return Slot<std::uint32_t(*)(void*)>(p,1)(p); }
struct HashNode { HashNode* Next; HashNode* Previous; std::uint64_t Key; void* Resource; };
FIELD(HashNode,Next,0); FIELD(HashNode,Previous,8); FIELD(HashNode,Key,0x10); FIELD(HashNode,Resource,0x18);
struct ResourceHash { std::uint64_t Unknown; HashNode* Head; std::uint64_t Size; HashNode** Buckets; HashNode** BucketsEnd; std::uint8_t Pad28[0x10]; std::uint64_t Mask; };
FIELD(ResourceHash,Head,8); FIELD(ResourceHash,Size,0x10); FIELD(ResourceHash,Buckets,0x18); FIELD(ResourceHash,BucketsEnd,0x20); FIELD(ResourceHash,Mask,0x38);
struct ReferenceArray { std::uint64_t Unknown; void** Data; std::int32_t Count; std::uint32_t CapacityFlags; };
FIELD(ReferenceArray,Data,8); FIELD(ReferenceArray,Count,0x10); FIELD(ReferenceArray,CapacityFlags,0x14);
struct ReferenceOwner { std::uint8_t Pad[0x140]; ReferenceArray References; };
FIELD(ReferenceOwner,References,0x140);
// The same pointer-array erase logic occurs in 136ba0 and 48f8c0.
void EraseReference(ReferenceArray* a, std::int32_t i) {
    if (i < 0 || i >= a->Count) return;
    const std::int32_t remaining = a->Count-i-1;
    if (remaining != 0) {
        if ((a->CapacityFlags & 0x80000000U) != 0) {
            std::memmove(a->Data+i,a->Data+static_cast<std::int64_t>(i)+1,static_cast<std::size_t>(remaining)*8);
        } else if (remaining > 0) {
            for (std::int32_t j=0;j<remaining;++j) a->Data[static_cast<std::int64_t>(i)+j]=a->Data[static_cast<std::int64_t>(i)+j+1];
        }
    }
    --a->Count;
}
struct SelectionInfo { std::uint8_t Pad[0x410]; std::int32_t Id; std::uint8_t Selected; };
FIELD(SelectionInfo,Id,0x410); FIELD(SelectionInfo,Selected,0x414);
struct SelectionItem { std::uint8_t Pad[0x118]; SelectionInfo* Info; };
FIELD(SelectionItem,Info,0x118);
struct SelectionOwner { std::uint8_t Pad[0xc8]; std::uint8_t Active; std::uint8_t Padc9[7]; SelectionItem** First; SelectionItem** Last; std::uint64_t Capacity; std::int32_t SelectedIndex; };
FIELD(SelectionOwner,Active,0xc8); FIELD(SelectionOwner,First,0xd0); FIELD(SelectionOwner,Last,0xd8); FIELD(SelectionOwner,SelectedIndex,0xe8);
struct TextureRect { std::uint8_t DrawPrimitive[0x40]; void* ReferenceVtable; std::uint32_t ReferenceCount; std::uint8_t Pad4c[4]; game_stl::String Name; std::uint8_t Flag; std::uint8_t Pad71[7]; void* Texture; std::uint32_t Coordinates[4]; };
FIELD(TextureRect,ReferenceVtable,0x40); FIELD(TextureRect,ReferenceCount,0x48); FIELD(TextureRect,Name,0x50); FIELD(TextureRect,Flag,0x70); FIELD(TextureRect,Texture,0x78); FIELD(TextureRect,Coordinates,0x80);
struct ModelAnims { void* Vtable; std::uint64_t ReferenceState; game_stl::Vector<void*> Animations[0x77]; game_stl::Vector<std::uint32_t> Indices[0x77]; };
FIELD(ModelAnims,Animations,0x10); FIELD(ModelAnims,Indices,0xb38); static_assert(sizeof(ModelAnims)==0x1660);
struct ModifierNode { ModifierNode* Next; ModifierNode* Previous; union { float Float; std::uint32_t Integer; std::uint8_t Byte; } Value; std::uint32_t Expires; std::uint8_t Pad18[8]; std::uint8_t KeyRecord[0x20]; };
FIELD(ModifierNode,Next,0); FIELD(ModifierNode,Previous,8); FIELD(ModifierNode,Value,0x10); FIELD(ModifierNode,Expires,0x14); FIELD(ModifierNode,KeyRecord,0x20); static_assert(sizeof(ModifierNode)==0x40);
struct ModifierList { ModifierNode* Head; std::uint64_t Size; };
FIELD(ModifierList,Head,0); FIELD(ModifierList,Size,8);
struct FloatModifiers { std::uint8_t Pad[0x270]; ModifierList Values; float Minimum, Maximum; std::uint8_t UseMinimum, UseMaximum; };
FIELD(FloatModifiers,Values,0x270); FIELD(FloatModifiers,Minimum,0x280); FIELD(FloatModifiers,Maximum,0x284); FIELD(FloatModifiers,UseMinimum,0x288); FIELD(FloatModifiers,UseMaximum,0x289);
struct BoolModifiers { std::uint8_t Pad[0x410]; ModifierList Values; std::uint8_t Minimum, Maximum, UseMinimum, UseMaximum; };
FIELD(BoolModifiers,Values,0x410); FIELD(BoolModifiers,Minimum,0x420); FIELD(BoolModifiers,Maximum,0x421); FIELD(BoolModifiers,UseMinimum,0x422); FIELD(BoolModifiers,UseMaximum,0x423);
void Expire(ModifierList* list, std::uint32_t time) {
    for (auto* node=list->Head->Next;node!=list->Head;) {
        auto* next=node->Next;
        if (node->Expires<time) {
            node->Previous->Next=next; node->Next->Previous=node->Previous; --list->Size;
            leaf::Clear_Object_Key_Record(node->KeyRecord); game_stl::Game_Delete(node,0x40);
        }
        node=next;
    }
}
struct Membership { Membership* Unknown; Membership* Next; std::uint64_t Reserved; void* ObjectInterface; };
FIELD(Membership,Next,8); FIELD(Membership,ObjectInterface,0x18);
struct QueryList { void* Vtable; Membership Sentinel; std::uint8_t Pad28[0x20]; };
FIELD(QueryList,Sentinel,8); static_assert(sizeof(QueryList)==0x48);
struct QueryOwner { std::uint8_t Pad[0x38]; QueryList All; std::uint8_t Pad80[0x48]; QueryList* Categories; };
FIELD(QueryOwner,All,0x38); FIELD(QueryOwner,Categories,0xc8);
struct ObjectType { std::uint8_t Pad[0x21f4]; float Radius; };
FIELD(ObjectType,Radius,0x21f4);
struct QueryObject { void* Vtable; std::uint8_t Pad8[0x50]; std::int32_t Id; std::uint8_t Pad5c[0x1c]; float Position[3]; std::uint8_t Pad84[0x214]; ObjectType* Type; std::uint8_t Pad2a0[0x92]; std::int8_t Behaviors[0x6e]; std::uint8_t Flags; };
FIELD(QueryObject,Id,0x58); FIELD(QueryObject,Position,0x78); FIELD(QueryObject,Type,0x298); FIELD(QueryObject,Behaviors,0x332); FIELD(QueryObject,Flags,0x3a0);
struct LandObjects { std::uint8_t Pad[0x2f0]; Membership Sentinel; };
FIELD(LandObjects,Sentinel,0x2f0);
struct LandLookup { std::uint8_t Pad[0x18]; LandObjects* Objects; };
FIELD(LandLookup,Objects,0x18);
struct BehaviorData { std::uint8_t Pad[0x1c8]; void* Mode; };
FIELD(BehaviorData,Mode,0x1c8);
struct Behavior { std::uint8_t Pad[0x28]; BehaviorData* Data; };
FIELD(Behavior,Data,0x28);
struct BehaviorMode { std::uint8_t Pad[8]; std::int32_t Mode; };
FIELD(BehaviorMode,Mode,8);
struct ResourceRecord { game_stl::String Name; void* Reference; std::uint8_t Member[0x30]; game_stl::Vector<std::uint32_t> First,Second; };
FIELD(ResourceRecord,Name,0); FIELD(ResourceRecord,Reference,0x20); FIELD(ResourceRecord,Member,0x28); FIELD(ResourceRecord,First,0x58); FIELD(ResourceRecord,Second,0x70); static_assert(sizeof(ResourceRecord)==0x88);
struct Ability { std::uint8_t Pad[0x18]; game_stl::String Name; std::uint8_t Pad38[4]; std::int32_t Activation; std::uint8_t Pad40; std::uint8_t Despawn; std::uint8_t Pad42[0x12]; float MinimumRespawn,MaximumRespawn; };
FIELD(Ability,Name,0x18); FIELD(Ability,Activation,0x3c); FIELD(Ability,Despawn,0x41); FIELD(Ability,MinimumRespawn,0x54); FIELD(Ability,MaximumRespawn,0x58);
struct Visibility { ModifierList Values; std::int32_t Minimum,Maximum; std::uint8_t UseMinimum,UseMaximum; };
FIELD(Visibility,Values,0); FIELD(Visibility,Minimum,0x10); FIELD(Visibility,Maximum,0x14); FIELD(Visibility,UseMinimum,0x18); FIELD(Visibility,UseMaximum,0x19);
struct VisibilityData { std::uint8_t Pad[0x1a8]; std::int32_t Current; std::uint8_t Pad1ac[0xc]; Visibility** Players; };
FIELD(VisibilityData,Current,0x1a8); FIELD(VisibilityData,Players,0x1b8);
struct VisibilityOwner { std::uint8_t Pad[0xb8]; VisibilityData* Data; };
FIELD(VisibilityOwner,Data,0xb8);
struct PlayerIndex { std::uint8_t Pad[0x48]; std::int32_t Index; };
FIELD(PlayerIndex,Index,0x48);
struct ProgressRecord { std::uint8_t Active,Immediate; std::uint8_t Pad2[2]; std::int32_t End,Offset; std::uint8_t Padc[4]; std::int32_t Start; std::uint8_t Pad14[0xc]; std::uint8_t Relative; std::uint8_t Pad21[0x1f]; std::uint8_t IgnoreMode; std::uint8_t Pad41[7]; };
FIELD(ProgressRecord,Active,0); FIELD(ProgressRecord,Immediate,1); FIELD(ProgressRecord,End,4); FIELD(ProgressRecord,Offset,8); FIELD(ProgressRecord,Start,0x10); FIELD(ProgressRecord,Relative,0x20); FIELD(ProgressRecord,IgnoreMode,0x40); static_assert(sizeof(ProgressRecord)==0x48);
struct Clock { std::uint8_t Pad[0x10]; std::int32_t Time; };
FIELD(Clock,Time,0x10);
struct ProgressOwner { std::uint64_t Unknown; Clock* Timer; std::uint8_t Pad10[0x10]; ProgressRecord* Records; std::int32_t Count; };
FIELD(ProgressOwner,Timer,8); FIELD(ProgressOwner,Records,0x20); FIELD(ProgressOwner,Count,0x28);
struct Wrapper { void* Vtable; std::uint8_t Pad8[0x20]; void* Type; std::uint64_t Key; };
FIELD(Wrapper,Type,0x28); FIELD(Wrapper,Key,0x30);
struct WrapperNode { WrapperNode* Next; WrapperNode* Previous; std::uintptr_t Type,Key; Wrapper* Value; };
FIELD(WrapperNode,Next,0); FIELD(WrapperNode,Previous,8); FIELD(WrapperNode,Type,0x10); FIELD(WrapperNode,Key,0x18); FIELD(WrapperNode,Value,0x20);
struct WrapperBucket { WrapperNode* First; WrapperNode* Last; };
FIELD(WrapperBucket,First,0); FIELD(WrapperBucket,Last,8);
struct WrapperHash { std::uint64_t Unknown; WrapperNode* Head; std::uint64_t Size; WrapperBucket* Buckets; std::uint8_t Pad20[0x10]; std::uintptr_t Mask; };
FIELD(WrapperHash,Head,8); FIELD(WrapperHash,Size,0x10); FIELD(WrapperHash,Buckets,0x18); FIELD(WrapperHash,Mask,0x30);
struct LuaRecord { void* Reference; std::uint64_t Value; game_stl::Vector<std::uint32_t> Values; std::uint32_t Kind; std::uint8_t Pad2c[4]; std::uint64_t Data; std::uint8_t FirstFlag,SecondFlag; std::uint8_t Pad3a[6]; std::uint64_t Other; std::uint32_t Index,Count; };
FIELD(LuaRecord,Reference,0); FIELD(LuaRecord,Value,8); FIELD(LuaRecord,Values,0x10); FIELD(LuaRecord,Kind,0x28); FIELD(LuaRecord,Data,0x30); FIELD(LuaRecord,FirstFlag,0x38); FIELD(LuaRecord,SecondFlag,0x39); FIELD(LuaRecord,Other,0x40); FIELD(LuaRecord,Index,0x48); FIELD(LuaRecord,Count,0x4c); static_assert(sizeof(LuaRecord)==0x50);
struct ModeView { void* Vtable; std::uint8_t Pad8[0x10]; void* Lookup; };
FIELD(ModeView,Lookup,0x18);
struct FlagState { std::uint8_t Pad[0x28]; std::uint8_t Enabled; };
FIELD(FlagState,Enabled,0x28);
struct ModeItem { std::uint8_t Pad[0x158]; FlagState* State; };
FIELD(ModeItem,State,0x158);
struct PlayerOptions { std::uint8_t Pad[0x10b]; std::uint8_t Enabled; };
FIELD(PlayerOptions,Enabled,0x10b);
struct PlayerView { std::uint8_t Pad[0x68]; PlayerOptions* Options; };
FIELD(PlayerView,Options,0x68);
struct ObjectArray { std::uint64_t Unknown; void** Data; std::int32_t Count; };
FIELD(ObjectArray,Data,8); FIELD(ObjectArray,Count,0x10);

// Text crawl descriptor (constructor 1405db4f0). +a0 is written by
// 140489c40 with the Draw3DTextCrawlClass constructed at 1405d8840.
struct TextCrawlDescriptor { game_stl::String Name; std::uint64_t Unknown20; game_stl::String OtherName; game_stl::List Lists[5]; std::uint64_t Unknown98; void* Crawl; game_stl::String CrawlName; };
FIELD(TextCrawlDescriptor,Name,0); FIELD(TextCrawlDescriptor,OtherName,0x28); FIELD(TextCrawlDescriptor,Lists,0x48); FIELD(TextCrawlDescriptor,Crawl,0xa0); FIELD(TextCrawlDescriptor,CrawlName,0xa8);
std::uintptr_t TidyReturning(game_stl::String* text,std::uintptr_t result) {
    if(text->Capacity>=16) {
        void* block=text->Pointer; auto bytes=text->Capacity+1;
        if(bytes>=0x1000) {
            void* allocation=static_cast<void**>(block)[-1]; bytes+=0x27;
            if(reinterpret_cast<std::uintptr_t>(block)-reinterpret_cast<std::uintptr_t>(allocation)-8>0x1f) game_stl::Invalid_Parameter();
            block=allocation;
        }
        // Preserve the residual RAX of the runtime deallocator (indirect brief rule 5).
        result=reimpl::original<std::uintptr_t(*)(void*,std::uint64_t)>(0x140769c94)(block,bytes);
    }
    text->Size=0; text->Capacity=15; text->Buffer[0]=0;
    return result;
}

}

namespace leaf {
std::uintptr_t Reset_Mode_Object_Flags_NT() {
    auto* mode=*engine::modes::Manager_Field<ModeView*,0x38>(); if(!mode) return 0;
    void* registry=::players::Primary_Field<void>();
    auto count=(+[](void*) -> std::int32_t { return static_cast<std::int32_t>(::tiny::Return_Constant<3>()); })(mode);
    for(std::int32_t i=0;i<count;) {
        const auto player=Current_Pointer_Field_4C(registry);
        auto* item=reimpl::original<ModeItem*(*)(void*,std::int32_t,std::int32_t)>(0x14035e4d0)(mode,player,i);
        if(item && item->State && item->State->Enabled==1) item->State->Enabled=0;
        ++i; count=(+[](void*) -> std::int32_t { return static_cast<std::int32_t>(::tiny::Return_Constant<3>()); })(mode);
    }
    // GameModeClass slot 28: Land 14018ceb0, Space 14018cec0,
    // Galactic 14018ced0; no arguments beyond self, EAX mode id.
    const auto kind=Slot<std::uint32_t(*)(void*)>(mode,28)(mode);
    if(kind!=2) return kind;
    auto* player=static_cast<PlayerView*>(Current_Pointer(registry));
    if(player->Options->Enabled!=1) return reinterpret_cast<std::uintptr_t>(player);
    const float point[3]={0,0,0};
    auto* objects=static_cast<ObjectArray*>(Filter_Objects_KX((*engine::modes::Manager_Field<ModeView*,0x38>())->Lookup,0x5c,-1,-1,point,0.0f,0x7fffffff,-1));
    std::uintptr_t result=reinterpret_cast<std::uintptr_t>(objects);
    if(objects && objects->Count>0) {
        for(std::int32_t i=0;i<objects->Count;++i) {
            void* object=objects->Data[i]; if(!object) continue;
            void* current=Current_Pointer(registry);
            result=reimpl::original<std::uintptr_t(*)(void*,void*,std::uint8_t)>(0x14039a2c0)(object,current,0);
            if(static_cast<std::uint8_t>(result)==1) {
                void* hardpoint=reimpl::original<void*(*)(void*)>(0x140394e60)(object);
                if(!hardpoint) return 0;
                // 140387d20 always leaves its loaded +20 target in RAX.
                return reimpl::original<std::uintptr_t(*)(void*,std::uint8_t)>(0x140387d20)(hardpoint,0);
            }
        }
    }
    return result;
}
REIMPL_REPLACE(0x140036da0,leaf::Reset_Mode_Object_Flags_NT);

std::uintptr_t Clear_Resource_Hash_NT(void* self) {
    auto* map=static_cast<ResourceHash*>(self);
    if (!map->Size) return 0;
    if (map->Size<(map->Mask>>3)) return reinterpret_cast<std::uintptr_t>(Erase_Resource_Hash_Range_NK(self,map->Head->Next,map->Head));
    map->Head->Previous->Next=nullptr;
    for (auto* node=map->Head->Next;node;) {
        auto* next=node->Next; if (node->Resource) Release(node->Resource);
        game_stl::Game_Delete(node,0x20); node=next;
    }
    map->Head->Next=map->Head; map->Head->Previous=map->Head; map->Size=0;
    const auto begin=reinterpret_cast<std::uintptr_t>(map->Buckets),end=reinterpret_cast<std::uintptr_t>(map->BucketsEnd);
    const auto count=begin>end?0:((end-begin+7)>>3);
    for (std::uint64_t i=0;i<count;++i) map->Buckets[i]=map->Head;
    return reinterpret_cast<std::uintptr_t>(map->Head);
}
REIMPL_REPLACE(0x140048cc0,leaf::Clear_Resource_Hash_NT);

std::uintptr_t Remove_Reference_NT(void* self,void* reference) { return engine::graphics::Detach_Terrain_Shadow(self,reference); }




void* TextureRectClass_Copy_NT(void* self,const void* source) {
    return engine::graphics::Copy_Texture_Rect(self,source);
}
REIMPL_REPLACE(0x1401caf90,leaf::TextureRectClass_Copy_NT);



float Evaluate_Float_Modifiers_NT(void* self) {
    auto* p=static_cast<FloatModifiers*>(self); if (!p->Values.Size) return 1.0f;
    Expire(&p->Values,static_cast<std::uint32_t>(Get_Registry_Value10()));
    void* functor=engine::modifiers::Float_Plus_Table(); float value=0.0f;
    for (auto* n=p->Values.Head->Next;n!=p->Values.Head;n=n->Next) {
        if (n==p->Values.Head->Next) value=n->Value.Float;
        else {
            // Plus<float> slot 0, 14027f1f0: (self, const float*, const float*) -> float.
            value=Slot<float(*)(void*,const float*,const float*)>(&functor,0)(&functor,&value,&n->Value.Float);
        }
    }
    if (p->UseMinimum==1 && p->Minimum>value) value=p->Minimum;
    if (p->UseMaximum==1 && !(p->Maximum>value) && value!=p->Maximum) value=p->Maximum;
    value=value+1.0f; if (0.0f>=value) value=0.0001f;
    return value;
}
REIMPL_REPLACE(0x140281960,leaf::Evaluate_Float_Modifiers_NT);

std::uint32_t Evaluate_Bool_Modifiers_NT(void* self) {
    auto* p=static_cast<BoolModifiers*>(self); Expire(&p->Values,static_cast<std::uint32_t>(Get_Registry_Value10()));
    if (!p->Values.Size) return 1;
    return engine::calculation::And_Values(&p->Values);
}
REIMPL_REPLACE(0x140282290,leaf::Evaluate_Bool_Modifiers_NT);

void* Find_Closest_Filtered_Object_NT(void* self,const float* point,void* type,std::int32_t required,std::int32_t absent,std::int32_t category,std::int32_t excludedId,void* predicate_raw,void* excluded) {
    auto predicate=reinterpret_cast<bool(*)(void*)>(predicate_raw);
    auto* p=static_cast<QueryOwner*>(self); auto* list=category==-1?&p->All:&p->Categories[category];
    double best=std::numeric_limits<double>::max(); void* result=nullptr;
    for (auto* n=list->Sentinel.Next;n!=&list->Sentinel;n=n->Next) {
        auto* object=n->ObjectInterface?reinterpret_cast<QueryObject*>(static_cast<std::uint8_t*>(n->ObjectInterface)-0x18):nullptr;
        if (object==excluded || (object->Flags&2) || object->Id==excludedId || (type && object->Type!=type)) continue;
        if (required!=-1 && object->Behaviors[required]==-1) continue;
        if (absent!=-1 && object->Behaviors[absent]!=-1) continue;
        // Caller callbacks 1403ffda0, 1403ffdf0, 1403ffe50,
        // 1406e65e0 and 1406ea9c0 all consume self only and return AL.
        if (predicate && !predicate(object)) continue;
        float copy[3]={point[0],point[1],point[2]};
        const double distance=reimpl::original<double(*)(void*,const float*)>(0x140397640)(object,copy);
        if (best>distance) { best=distance; result=object; }
    }
    return result;
}
REIMPL_REPLACE(0x1402a8c40,leaf::Find_Closest_Filtered_Object_NT);

bool In_Land_Object_Radius_NT(void* self,const float* point,void* player,std::uint8_t matches) {
    auto* objects=static_cast<LandLookup*>(self)->Objects;
    for (auto* n=objects->Sentinel.Next;n!=&objects->Sentinel;n=n->Next) {
        auto* object=n->ObjectInterface?reinterpret_cast<QueryObject*>(static_cast<std::uint8_t*>(n->ObjectInterface)-0x18):nullptr;
        if (!object || object->Behaviors[0x39]==-1) continue;
        // GameObjectClass / IRootClass slot 2, 140395ac0, (self,int32) -> interface pointer.
        auto* behavior=static_cast<Behavior*>(Slot<void*(*)(void*,std::int32_t)>(object,2)(object,0x10));
        if (!behavior || !behavior->Data || !behavior->Data->Mode || static_cast<BehaviorMode*>(behavior->Data->Mode)->Mode!=1) continue;
        const float radius=object->Type->Radius; if (0.0f>=radius) continue;
        if (player && static_cast<std::uint8_t>(Child_Id_Lookup_Then_Flag_Clear(object,player,0))!=matches) continue;
        const float x=point[0]-object->Position[0],y=point[1]-object->Position[1],z=point[2]-object->Position[2];
        const float squared=(x*x+y*y)+z*z;
        if (radius*radius>squared) return true;
    }
    return false;
}
REIMPL_REPLACE(0x1403b8790,leaf::In_Land_Object_Radius_NT);

void* Delete_Resource_Record_NT(void* self,std::uint32_t flags) {
    auto* p=static_cast<ResourceRecord*>(self);
    if (p->Second.First) game_stl::Free_Storage(&p->Second);
    if (p->First.First) game_stl::Free_Storage(&p->First);
    Remove_From_Global_Vector_Then_Destroy(p->Member);
    if (p->Reference) Release(p->Reference);
    game_stl::Tidy(&p->Name);
    if (flags&1) game_stl::Game_Delete(p,0x88);
    return self;
}
REIMPL_REPLACE(0x140483c40,leaf::Delete_Resource_Record_NT);

std::uintptr_t Validate_Special_Ability_NT(void* self) {
    auto* p=static_cast<Ability*>(self);
    std::uintptr_t result=static_cast<std::uint32_t>(p->Activation)-1U;
    if(result<=11) result=static_cast<std::uintptr_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(result)));
    auto warn=[&](const char* format) {engine::abilities::Warn(format,p->Name.c_str());result=0;};
    // Jump-table entries 1..5 and 12 -> 48f2eb; 6..11 -> 48f349.
    switch(p->Activation) {
    case 1: case 2: case 3: case 4: case 5: case 12:
        if (p->Despawn==1) { warn("Error: (%s) Automatic special abilities must have Causes_Despawn=false."); p->Despawn=0; } break;
    case 6: case 7: case 8: case 9: case 10: case 11: break;
    default: warn("Error: (%s) Unknown special ability activation type!"); break;
    }
    if (0.0f>p->MinimumRespawn && 0.0f>p->MaximumRespawn && p->Despawn==1) { warn("Error: (%s) Min_Respawn_Time and Max_Respawn_Time must be values of 0.0 or greater!"); p->MinimumRespawn=0; p->MaximumRespawn=0; return 0; }
    if (p->MinimumRespawn>p->MaximumRespawn) { warn("Error: (%s) Min_Respawn_Time cannot be greater than Max_Respawn_Time!"); const float old=p->MinimumRespawn; p->MinimumRespawn=p->MaximumRespawn; p->MaximumRespawn=old; std::uint32_t bits; std::memcpy(&bits,&p->MinimumRespawn,4); result=bits; }
    return result;
}
REIMPL_REPLACE(0x14048f2c0,leaf::Validate_Special_Ability_NT);

std::uint32_t Delete_Pointer_Array_Elements_NT(void* self) {
    engine::resources::Clear_Black_Market_Items(*static_cast<engine::resources::Black_Market_List*>(self));return 0;
}
REIMPL_REPLACE(0x14048f8c0,leaf::Delete_Pointer_Array_Elements_NT);

std::int32_t Get_Player_Visibility_NT(void* self,void* player_raw) {
    auto* player=static_cast<std::int32_t*>(player_raw);
    if(!self) return 0; auto* p=static_cast<VisibilityOwner*>(self)->Data; if(!p) return 0;
    void* registry=::players::Primary_Field<void>();
    if(*player==-1 || *player==Current_Pointer_Field_4C(registry)) { *player=Current_Pointer_Field_4C(registry); return p->Current; }
    auto* info=::players::Native_Index_Lookup<PlayerIndex*(*)(void*,std::int32_t)>()(registry,*player);
    if(!info) return 0;
    auto* v=p->Players[info->Index]; std::int32_t value=0;
    for(auto* n=v->Values.Head->Next;n!=v->Values.Head;n=n->Next) {
        if(n==v->Values.Head->Next) value=static_cast<std::int32_t>(n->Value.Integer);
        // BitwiseOr<tVisibilityLevelType> slot 0, 1403f3780: dword operands/result.
        else value=static_cast<std::int32_t>(leaf::Or_Dword_Inputs_RX(nullptr,reinterpret_cast<const std::uint32_t*>(&value),&n->Value.Integer));
    }
    if(v->UseMinimum==1 && value<v->Minimum) value=v->Minimum;
    if(v->UseMaximum==1 && value>v->Maximum) value=v->Maximum;
    return value;
}
REIMPL_REPLACE(0x14050c550,leaf::Get_Player_Visibility_NT);

float Get_Record_Progress_NT(void* self,std::int32_t index) {
    auto* p=static_cast<ProgressOwner*>(self); if(index<0 || index>=p->Count) return 0;
    auto* record=&p->Records[index]; const std::int32_t time=p->Timer->Time;
    if(!record->Active) return 0;
    if(!record->IgnoreMode) {
        void* mode=*engine::modes::Manager_Field<void*,0x38>();
        if(mode) {
            // GameModeClass slot 68: Land 1403b7d40, Space 1404d7610
            // both read EDX (index), return the selected object pointer in RAX.
            void* object=Slot<void*(*)(void*,std::int32_t)>(mode,68)(mode,index);
            if(object) {
                if(!reimpl::original<bool(*)(void*)>(0x1405275a0)(object)) return 0;
                if(reimpl::original<bool(*)(void*)>(0x14028af80)(engine::modes::Manager_Field<void,0x0>()) || reimpl::original<bool(*)(void*)>(0x14028b060)(engine::modes::Manager_Field<void,0x0>())) return 1.0f;
            }
        }
    }
    std::int32_t end=-1;
    if(record->Active) {
        if(record->Immediate && !record->Relative) return 1.0f;
        end=record->Relative?static_cast<std::int32_t>(static_cast<std::uint32_t>(record->Offset)+static_cast<std::uint32_t>(time)):record->End;
    }
    if(time>=end) return 1.0f;
    const std::int32_t start=record->Start;
    if(end<=start || start==-1 || time<=start) return 0;
    return static_cast<float>(static_cast<std::int32_t>(static_cast<std::uint32_t>(time)-static_cast<std::uint32_t>(start)))/static_cast<float>(static_cast<std::int32_t>(static_cast<std::uint32_t>(end)-static_cast<std::uint32_t>(start)));
}
REIMPL_REPLACE(0x1405294d0,leaf::Get_Record_Progress_NT);

std::uintptr_t Destroy_Text_Crawl_Descriptor_NT(void* self) {engine::resources::Destroy_Movie_Definition(self);return 0;}
REIMPL_REPLACE(0x1405db720,leaf::Destroy_Text_Crawl_Descriptor_NT);

void* GameObjectTypeWrapper_Destroy_NT(void* self) {
    engine::lua::Delete_Type_Wrapper(self,0);return self;
}
REIMPL_REPLACE(0x140605040,leaf::GameObjectTypeWrapper_Destroy_NT);

void* Copy_Lua_Record_Range_NT(void* context,void* begin,void* end,void* output) {
    auto* dst=static_cast<LuaRecord*>(output);
    for(auto* src=static_cast<LuaRecord*>(begin);src!=end;++src,++dst) {
        dst->Reference=src->Reference; if(dst->Reference) AddRef(dst->Reference);
        dst->Value=src->Value; dst->Values={nullptr,nullptr,nullptr};
        auto* first=src->Values.First; auto* last=src->Values.Last;
        if(first!=last) {
            const auto count=static_cast<std::uint64_t>(last-first);
            dst->Values.First=static_cast<std::uint32_t*>(Allocate_Count_Dwords_IY(&dst->Values,count));
            dst->Values.Last=dst->Values.First; dst->Values.End=dst->Values.First+count;
            std::memmove(dst->Values.First,first,static_cast<std::size_t>(count*4)); dst->Values.Last=dst->Values.First+count;
        }
        dst->Kind=src->Kind; dst->Data=src->Data; dst->FirstFlag=src->FirstFlag; dst->SecondFlag=src->SecondFlag;
        dst->Other=src->Other; dst->Index=src->Index; dst->Count=src->Count;
    }
    // Original tail calls Destroy_range(dst,dst,context). Its empty-range
    // path leaves incoming RAX (context); the recovered helper returns null.
    Destroy_Lua_Record_Range_MC(dst,dst);
    return context;
}
REIMPL_REPLACE(0x1406c61d0,leaf::Copy_Lua_Record_Range_NT);
}
