#include "game/statics/static_templates.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/camera/effect_parameters.hpp"
#include "game/players/index_lookup.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/render/radar_database.hpp"
#include "game/modes/manager.hpp"
#include "game/signals/runtime.hpp"
#include "game/signals/registry.hpp"
#include "game/signals/map_resources.hpp"
#include "game/signals/list_resources.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/camera/random.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
// Recovery group or. Original names unknown except RTTI class names.
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_ach/leaf_api_ach.hpp"
#include "game/modes/mode_vectors.hpp"
#include "core/hook.hpp"
#include "game/core/camera_signal_trace.hpp"
#include "game/leaf/leaf_or/leaf_api_or.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_nd/leaf_api_nd.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include <windows.h>
#include <intrin.h>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
#define FIELD(T, F, O) static_assert(offsetof(T, F) == O)
template<class F> F Slot(void* object, std::size_t slot) { return (*static_cast<F**>(object))[slot]; }
// GameModeClass, global 140b15418; Land/Space slot 28 -> 14018ceb0/14018cec0.
struct Mode { void* VTable; std::uint8_t Pad08[0x10]; void* Registry; std::uint8_t Pad20[0x70]; void* Camera; std::uint8_t Pad98[0x148]; void* PlayerObjects; std::int32_t PlayerCount; };
FIELD(Mode,Registry,0x18); FIELD(Mode,Camera,0x90); FIELD(Mode,PlayerObjects,0x1e0); FIELD(Mode,PlayerCount,0x1e8);
Mode* Current_Mode() { return *engine::modes::Manager_Field<Mode*,0x38>(); }
std::int32_t Mode_Kind(void* mode) { return Slot<std::int32_t(*)(void*)>(mode,28)(mode); }
// DynamicVectorClass layout, also used for the pointer result of 1402a9ff0.
struct Array { void* VTable; void** Data; std::int32_t Count; std::uint32_t Capacity; };
FIELD(Array,VTable,0); FIELD(Array,Data,8); FIELD(Array,Count,0x10); FIELD(Array,Capacity,0x14); static_assert(sizeof(Array)==0x18);
struct PlayerInfo { std::uint8_t Pad[0x10b]; std::uint8_t Special; };
FIELD(PlayerInfo,Special,0x10b);
struct Player { std::uint8_t Pad[0x68]; PlayerInfo* Info; };
FIELD(Player,Info,0x68);
Player* Find_Player(std::int32_t id) { return ::players::Native_Index_Lookup<Player*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),id); }
// GameObjectClass fields evidenced by the selection and range queries below.
struct Object { void* VTable; std::uint8_t Pad08[0x10]; std::uint8_t Membership[0x10]; std::uint8_t Pad28[0x50]; float Position[3]; std::uint8_t Pad84[0x24]; void* Geometry; std::uint8_t PadB0[8]; void* Owner; std::uint8_t PadC0[0x50]; void* Children; std::uint8_t Pad118[0x38]; void* ParentLinks; std::uint8_t Pad158[0x140]; void* Type; std::uint8_t Pad2a0[0x10]; Object* Parent; std::uint8_t Pad2b8[0x90]; std::int8_t ChildIndex; };
FIELD(Object,Membership,0x18); FIELD(Object,Position,0x78); FIELD(Object,Geometry,0xa8); FIELD(Object,Owner,0xb8); FIELD(Object,Children,0x110); FIELD(Object,ParentLinks,0x150); FIELD(Object,Type,0x298); FIELD(Object,Parent,0x2b0); FIELD(Object,ChildIndex,0x348);
// GameObjectClass slot 2 -> 140395ac0 reads this and int32 behavior id, returns pointer.
void* Behavior(Object* object,std::int32_t id) { return Slot<void*(*)(void*,std::int32_t)>(object,2)(object,id); }
// GameObjectClass slot 0 -> 14033fb50 -> 1401f92b0: Add_Ref, not deletion.
void Add_Ref(Object* object) { Slot<std::uint32_t(*)(void*)>(object,0)(object); }
// CameraShakeEffectClass factory kind 0 (1407d93a0), parameter list +10.
struct Effect { void* VTable; std::uint8_t Pad08[8]; std::uint8_t Parameters[0x18]; };
FIELD(Effect,Parameters,0x10);
struct Parameter { std::uint8_t Pad[0x20]; float Value; };
FIELD(Parameter,Value,0x20);
Effect* New_Shake() { return static_cast<Effect*>(leaf::Create_Camera_Effect_KF(0)); }
Parameter* Effect_Parameter(Effect* effect,std::uintptr_t name) {
    auto index=leaf::Find_Parameter_ACH(effect->Parameters,engine::camera::Camera_Parameter_Literal(name));
    return static_cast<Parameter*>(engine::camera::Parameter_At(effect->Parameters,index));
}
void Heap_Free(void* p) {
    using GetHeap=HANDLE(WINAPI*)(); using FreeHeap=BOOL(WINAPI*)(HANDLE,DWORD,LPVOID);
    auto heap=(*reimpl::at<GetHeap>(reimpl::Import::KERNEL32_GetProcessHeap))();
    (*reimpl::at<FreeHeap>(reimpl::Import::KERNEL32_HeapFree))(heap,0,p);
}
// Linked node owning a DynamicVectorClass<string>, vtable 140802d68.
struct TextNode { TextNode* Next; TextNode* Previous; game_stl::String Key; void* VectorVTable; game_stl::String* Strings; std::int32_t Count; std::uint32_t Capacity; };
FIELD(TextNode,Next,0); FIELD(TextNode,Key,0x10); FIELD(TextNode,VectorVTable,0x30); FIELD(TextNode,Strings,0x38); FIELD(TextNode,Count,0x40); FIELD(TextNode,Capacity,0x44); static_assert(sizeof(TextNode)==0x48);
struct NodeRange { TextNode* First; TextNode** TailLink; };
FIELD(NodeRange,First,0); FIELD(NodeRange,TailLink,8);
// SignalListClass, primary vtable 1408559e0 and RefCount subobject 1408559f8.
struct SignalList { void* VTable; std::uint64_t Sentinel; void* Last; void* First; std::uint64_t Zero20; std::uint64_t Zero28; std::int32_t Count; std::int32_t State; std::int32_t Cache; std::uint32_t Pad3c; void* Cached; void* RefVTable; std::int32_t References; std::uint32_t Pad54; void* Owner; };
FIELD(SignalList,Sentinel,8); FIELD(SignalList,Last,0x10); FIELD(SignalList,First,0x18); FIELD(SignalList,Zero20,0x20); FIELD(SignalList,Zero28,0x28); FIELD(SignalList,Count,0x30); FIELD(SignalList,State,0x34); FIELD(SignalList,Cache,0x38); FIELD(SignalList,Cached,0x40); FIELD(SignalList,RefVTable,0x48); FIELD(SignalList,References,0x50); FIELD(SignalList,Owner,0x58); static_assert(sizeof(SignalList)==0x60);
struct SignalNode { SignalNode* Next; SignalNode* Previous; std::int32_t Key; std::uint32_t Pad14; SignalList* Value; };
FIELD(SignalNode,Previous,8); FIELD(SignalNode,Next,0); FIELD(SignalNode,Key,0x10); FIELD(SignalNode,Value,0x18);
struct SignalMap { std::uint8_t Flag; std::uint8_t Pad01[3]; float LoadFactor; SignalNode* Head; std::uint64_t Size; std::uint64_t Buckets[3]; std::uint64_t Mask; std::uint64_t MaxIndex; };
FIELD(SignalMap,Flag,0); FIELD(SignalMap,LoadFactor,4); FIELD(SignalMap,Head,8); FIELD(SignalMap,Size,0x10); FIELD(SignalMap,Buckets,0x18); FIELD(SignalMap,Mask,0x30); FIELD(SignalMap,MaxIndex,0x38); static_assert(sizeof(SignalMap)==0x40);
struct SignalOwner { std::uint8_t Pad[0x10]; SignalMap* Map; };
FIELD(SignalOwner,Map,0x10);
struct InsertResult { SignalNode* Node; std::uint8_t Inserted; std::uint8_t Pad[7]; };
FIELD(InsertResult,Node,0); FIELD(InsertResult,Inserted,8);
struct ListenerLink { ListenerLink* Previous; ListenerLink* Next; void* ObjectNext; void* Listener; };
FIELD(ListenerLink,Next,8); FIELD(ListenerLink,Listener,0x18);
struct KeyNode { KeyNode* Next; KeyNode* Previous; std::uint8_t Enabled; std::uint8_t Pad11[0xf]; std::uint8_t Record[0x18]; std::int32_t Value; std::uint32_t Pad3c; };
FIELD(KeyNode,Next,0); FIELD(KeyNode,Previous,8); FIELD(KeyNode,Enabled,0x10); FIELD(KeyNode,Record,0x20); FIELD(KeyNode,Value,0x38); static_assert(sizeof(KeyNode)==0x40);
struct KeyList { KeyNode* Head; std::uint64_t Count; };
FIELD(KeyList,Head,0); FIELD(KeyList,Count,8);
struct PlayerRequest { std::uint8_t Pad[0x4c]; std::int32_t Id; };
FIELD(PlayerRequest,Id,0x4c);
struct KeyOwner { std::uint8_t Pad[0x180]; KeyList Keys; };
FIELD(KeyOwner,Keys,0x180);
struct ParentLinks { std::uint8_t Pad[8]; Object* First; Object* Second; };
FIELD(ParentLinks,First,8); FIELD(ParentLinks,Second,0x10);
struct ChildArray { std::uint8_t Pad[0x10]; Object** Data; std::int32_t Count; };
FIELD(ChildArray,Data,0x10); FIELD(ChildArray,Count,0x18);
struct MembershipList { std::uint8_t Bytes[0x48]; };
static_assert(sizeof(MembershipList)==0x48);
struct MembershipOwner { std::uint8_t Pad[0x1c0]; MembershipList* Lists; };
FIELD(MembershipOwner,Lists,0x1c0);
struct ShakeSource { std::uint8_t Pad[0x2130]; float Strength; };
FIELD(ShakeSource,Strength,0x2130);
struct ShakeOwner { std::uint8_t Pad[0x154]; std::uint32_t Duration; std::uint8_t Pad158[0x1f2]; std::uint8_t Allowed; std::uint8_t Pad34b[2]; std::uint8_t Enabled; };
FIELD(ShakeOwner,Duration,0x154); FIELD(ShakeOwner,Allowed,0x34a); FIELD(ShakeOwner,Enabled,0x34d);
struct Geometry { std::uint8_t Pad[0x114]; float OffsetX; float OffsetY; std::uint8_t Pad11c[0x10]; float ExtraX; float ExtraY; };
FIELD(Geometry,OffsetX,0x114); FIELD(Geometry,OffsetY,0x118); FIELD(Geometry,ExtraX,0x12c); FIELD(Geometry,ExtraY,0x130);
struct BehaviorOwner { std::uint8_t Pad[0x28]; Object* Owner; };
FIELD(BehaviorOwner,Owner,0x28);
struct TypeRanges { std::uint8_t Pad[0xbb]; std::uint8_t OwnerRestricted; std::uint8_t Padbc[0x1d40]; float Radius; std::uint8_t Pad1e00[0x3f4]; float ShieldRadius; };
FIELD(TypeRanges,OwnerRestricted,0xbb); FIELD(TypeRanges,Radius,0x1dfc); FIELD(TypeRanges,ShieldRadius,0x21f4);
struct ShieldState { std::uint8_t Pad[8]; std::int32_t State; };
FIELD(ShieldState,State,8);
struct ShieldHolder { std::uint8_t Pad[0x1c8]; ShieldState* Shield; };
FIELD(ShieldHolder,Shield,0x1c8);
struct ShieldBehavior { std::uint8_t Pad[0x28]; ShieldHolder* Holder; };
FIELD(ShieldBehavior,Holder,0x28);
struct OwnerRecord { std::uint8_t Pad[0x13c]; std::int32_t Index; std::uint8_t Pad140[0x1b4]; std::int32_t SpecialIndex; };
FIELD(OwnerRecord,Index,0x13c); FIELD(OwnerRecord,SpecialIndex,0x2f4);
struct ShakeRecord { std::uint32_t Start; std::int32_t Duration; float Period; float Y; float X; float EaseOut; float EaseIn; };
FIELD(ShakeRecord,Start,0); FIELD(ShakeRecord,Duration,4); FIELD(ShakeRecord,Period,8); FIELD(ShakeRecord,Y,0xc); FIELD(ShakeRecord,X,0x10); FIELD(ShakeRecord,EaseOut,0x14); FIELD(ShakeRecord,EaseIn,0x18); static_assert(sizeof(ShakeRecord)==0x1c);
struct ShakeSequence { std::uint8_t Pad[0x68]; ShakeRecord* Records; std::int32_t Count; std::uint8_t Pad74[0x204]; std::uint8_t Trackers[0x28]; void* Active; };
FIELD(ShakeSequence,Records,0x68); FIELD(ShakeSequence,Count,0x70); FIELD(ShakeSequence,Trackers,0x278); FIELD(ShakeSequence,Active,0x2a0);
// Command-bar callback field: 14030ae50 stores argument 15; 14004b250
// supplies 140037410, which reads float[2], dl and r8b then calls 14003b090.
using MapClick = std::uintptr_t(*)(const float*,std::uint8_t,std::uint8_t);
struct CommandBar {
    std::uint8_t Pad[0x1008]; float Width; float Height;
    std::uint8_t Pad1010[0x110c]; std::int32_t Mode;
    std::uint8_t Pad2120[0xc]; float CursorX; float CursorY;
    std::uint8_t Pad2134[0x77]; std::uint8_t Alternate;
    std::uint8_t Pad21ac[0x78]; std::uint8_t Blocked;
    std::uint8_t Pad2225[0x1b]; std::uint8_t Pressed; std::uint8_t Button;
    std::uint8_t Pad2242[0x5ce]; MapClick Click;
};
FIELD(CommandBar,Width,0x1008); FIELD(CommandBar,Height,0x100c);
FIELD(CommandBar,Mode,0x211c); FIELD(CommandBar,CursorX,0x212c); FIELD(CommandBar,CursorY,0x2130);
FIELD(CommandBar,Alternate,0x21ab); FIELD(CommandBar,Blocked,0x2224);
FIELD(CommandBar,Pressed,0x2240); FIELD(CommandBar,Button,0x2241); FIELD(CommandBar,Click,0x2810);
struct ModeInput { std::uint8_t Pad[0x1f8]; std::int32_t Selection; std::uint8_t Pad1fc[0xd5]; std::uint8_t Disabled; };
FIELD(ModeInput,Selection,0x1f8); FIELD(ModeInput,Disabled,0x2d1);
struct MembershipCount { std::uint8_t Pad[0x30]; std::int32_t Count; };
FIELD(MembershipCount,Count,0x30);
#undef FIELD
}

namespace leaf {
void Destroy_Text_Node_Range_OR(void*,void* range) {
    auto* r=static_cast<NodeRange*>(range); *r->TailLink=nullptr;
    for(auto* node=r->First;node;) {
        auto* next=node->Next;
        engine::modes::Install_Vector_Table(&node->VectorVTable,engine::modes::Vector_Kind::Strings);
        if(node->Strings) {
            if(node->Capacity&0x80000000u) Heap_Free(node->Strings);
            else {
                auto* count=reinterpret_cast<std::uint64_t*>(node->Strings)-1;
                for(auto i=*count;i!=0;--i) game_stl::Tidy(&node->Strings[i-1]);
                reimpl::call<void>(0x140769ca4,count,*count*0x20+8);
            }
            node->Capacity&=0x80000000u; node->Strings=nullptr; node->Count=0;
        }
        game_stl::Tidy(&node->Key); game_stl::Game_Delete(node,0x48); node=next;
    }
}
REIMPL_REPLACE(0x1401bebf0,leaf::Destroy_Text_Node_Range_OR);


std::uint8_t SignalGenerator_Save_OR(void* object,void* output) {
    auto* self=static_cast<SignalOwner*>(object); if(!self->Map) return 1;
    auto* writer=static_cast<ChunkWriterClass*>(output);
    std::uint8_t ok=static_cast<std::uint8_t>(writer->Begin_Chunk(3))&1;
    std::int32_t count=static_cast<std::int32_t>(self->Map->Size);
    auto* node=self->Map->Head->Next;
    ok&=static_cast<std::uint8_t>(writer->Write(&count,4,nullptr));
    for(std::int32_t i=0;i<count;++i,node=node->Next) {
        ok&=static_cast<std::uint8_t>(writer->Write(&node->Key,4,nullptr));
        auto* list=node->Value; auto* sentinel=reinterpret_cast<ListenerLink*>(&list->Sentinel);
        std::int32_t saved=0;
        // SignalListenerClass slot 2: 14017dc70 true, LuaScriptWrapper 1402583f0,
        // LuaExternalFunction 1400479f0 read only this and return a boolean byte.
        for(auto* link=static_cast<ListenerLink*>(list->Last);link!=sentinel;link=link->Next)
            if(Slot<std::uint8_t(*)(void*)>(link->Listener,2)(link->Listener)) ++saved;
        ok&=static_cast<std::uint8_t>(writer->Write(&saved,4,nullptr));
        for(auto* link=static_cast<ListenerLink*>(list->Last);link!=sentinel;link=link->Next) {
            void* listener=link->Listener;
            if(Slot<std::uint8_t(*)(void*)>(listener,2)(listener)) ok&=static_cast<std::uint8_t>(writer->Write(&listener,8,nullptr));
        }
    }
    return static_cast<std::uint8_t>(writer->End_Chunk())&ok;
}
REIMPL_REPLACE(0x140240bb0,leaf::SignalGenerator_Save_OR);

std::int32_t Player_Activity_State_OR(void* object) {
    auto* request=static_cast<PlayerRequest*>(object);
    if(reimpl::original<bool(*)(void*)>(0x14028b060)(engine::modes::Manager_Field<void,0x0>())) return 1;
    if(reimpl::original<bool(*)(void*)>(0x14028af80)(engine::modes::Manager_Field<void,0x0>())) return 1;
    if(Mode_Kind(Current_Mode())!=2 || *engine::modes::Manager_Field<std::int32_t,0x18>()==3) return 1;
    if(GameModeClass_Player_Boolean_OJ(Current_Mode(),request->Id)==1) {
        // LandModeClass/SpaceModeClass slot 68 -> 1403b7d40/1404d7610,
        // both take this, int32 player and return pointer.
        auto* owner=Slot<KeyOwner*(*)(void*,std::int32_t)>(Current_Mode(),68)(Current_Mode(),request->Id);
        if(!owner) return 1;
        KeyList list; list.Count=0; list.Head=static_cast<KeyNode*>(game_stl::Game_New(0x40));
        list.Head->Next=list.Head; list.Head->Previous=list.Head;
        Copy_Key_Record_List_JK(&owner->Keys,&list);
        bool found=false; std::int32_t value=0;
        for(auto* node=list.Head->Next;node!=list.Head;node=node->Next) if(node->Enabled==1) { found=true; value=node->Value; break; }
        list.Head->Previous->Next=nullptr;
        for(auto* node=list.Head->Next;node;) { auto* next=node->Next; Clear_Object_Key_Record(node->Record); game_stl::Game_Delete(node,0x40); node=next; }
        game_stl::Game_Delete(list.Head,0x40); if(found) return value;
    }
    float point[4]={0,0,0,0};
    auto* result=static_cast<Array*>(Filter_Objects_KX(Current_Mode()->Registry,0x2c,request->Id,-1,point,0.0f,0x7fffffff,-1));
    return result && result->Count>0 ? 6:0;
}
REIMPL_REPLACE(0x140282750,leaf::Player_Activity_State_OR);

void* Register_Object_And_Children_OR(void* object,void* target,std::int32_t index) {
    auto* list=&static_cast<MembershipOwner*>(object)->Lists[index]; auto* item=static_cast<Object*>(target);
    if(Value_List_Contains(list,item?item->Membership:nullptr)) return nullptr;
    if(item->Parent && item->Parent->ChildIndex!=-1) item=item->Parent;
    if(item->ParentLinks) {
        auto* links=static_cast<ParentLinks*>(item->ParentLinks);
        if(links->Second) item=links->Second; else if(links->First) item=links->First;
        if(Value_List_Contains(list,item?item->Membership:nullptr)) return nullptr;
    }
    auto attach=[&](Object* entry) {
        if(::gameobject::Is_Selection_Flag_Set(reinterpret_cast<GameObjectClass*>(entry)))
            if(Attach_Intrusive_Membership_BP(list,entry?entry->Membership:nullptr,1)==1) Add_Ref(entry);
        reimpl::original<void(*)(void*,std::int32_t)>(0x1403a6b30)(entry,index);
    };
    attach(item);
    if(item->ChildIndex!=-1) {
        auto* children=static_cast<ChildArray*>(item->Children);
        for(std::int32_t i=0;i<children->Count;++i) { auto* child=children->Data[i]; if(child && !Value_List_Contains(list,child->Membership)) attach(child); }
    }
    return item;
}
REIMPL_REPLACE(0x1402bd360,leaf::Register_Object_And_Children_OR);

std::uintptr_t Apply_Camera_Noise_OR(void* object,const float* position,void* source,std::uint8_t fixedDistance) {
    auto* self=static_cast<ShakeOwner*>(object);
    if(!self->Enabled) return 0; auto* mode=Current_Mode(); if(!mode) return 0;
    auto kind=Mode_Kind(mode); if(kind!=2 && Mode_Kind(mode)!=1) return 0;
    if(!self->Allowed) return 0;
    float matrix[12]; reimpl::original<void(*)(void*,float*)>(0x1402619f0)(mode->Camera,matrix);
    float z=position[2]-matrix[11], y=position[1]-matrix[7], x=position[0]-matrix[3];
    float distance=fixedDistance?100.0f:foundation::Square_Root((x*x+y*y)+z*z)+0.1f;
    float strength=static_cast<ShakeSource*>(source)->Strength;
    auto tick=*engine::simulation::Synchronizer_Field<std::int32_t,0x20>();
    const auto values=engine::camera::Build_Noise_Parameters(strength,distance,tick);
    auto* effect=New_Shake();
    const std::uintptr_t names[]={0x14085c330,0x14085c340,0x14085c350,0x14085c360,0x14085c370,0x14085c380,0x14085c388};
    for(int i=0;i<7;++i) Effect_Parameter(effect,names[i])->Value=values[i];
    return reimpl::original<std::uintptr_t(*)(void*,void*,std::uintptr_t,std::uintptr_t)>(0x140499c40)(self,effect,self->Duration,static_cast<std::uint32_t>(tick));
}
REIMPL_REPLACE(0x1402cdc00,leaf::Apply_Camera_Noise_OR);

bool GameMode_Player_Has_Active_Ability_OR(void* object,std::int32_t player) {
    auto* mode=static_cast<Mode*>(object); if(player<0) return false;
    if(player<mode->PlayerCount) {
        auto* arrays=static_cast<Array*>(mode->PlayerObjects); auto* list=&arrays[player];
        for(std::int32_t i=0;i<list->Count;++i) {
            auto* item=static_cast<Object*>(list->Data[i]); if(!item) continue;
            if(auto* behavior=Behavior(item,0x2f))
                if(reimpl::original<std::uint8_t(*)(void*,void*)>(0x140491f60)(behavior,item)==1) return true;
        }
    }
    if(Mode_Kind(mode)!=2) return false;
    auto* owner=Find_Player(player); if(!owner || !owner->Info || owner->Info->Special!=1 || !mode->Registry) return false;
    float point[4]={0,0,0,0}; auto* list=static_cast<Array*>(Filter_Objects_KX(mode->Registry,0x5c,-1,-1,point,0.0f,0x7fffffff,-1));
    if(!list) return false;
    for(std::int32_t i=0;i<list->Count;++i) {
        void* item=list->Data[i];
        if(item && reimpl::original<std::uint8_t(*)(void*,void*,std::uint8_t)>(0x14039a2c0)(item,owner,0)==1) {
            auto* hardpoint=reimpl::original<void*(*)(void*)>(0x140394e60)(item);
            return hardpoint && reimpl::original<std::uint8_t(*)(void*)>(0x140385ac0)(hardpoint)==1;
        }
    }
    return false;
}
REIMPL_REPLACE(0x14035f7b0,leaf::GameMode_Player_Has_Active_Ability_OR);

bool Position_Is_Outside_Protection_OR(void*,std::int32_t player,const float* position) {
    if(GameModeClass_Grid_Point_OJ(Current_Mode(),player,position,1)) return false;
    float point[4]={0,0,0,0}; auto* list=static_cast<Array*>(Filter_Objects_KX(Current_Mode()->Registry,0x39,-1,-1,point,0.0f,0x7fffffff,-1));
    if(list) for(std::int32_t i=0;i<list->Count;++i) {
        auto* item=static_cast<Object*>(list->Data[i]); if(!item) continue;
        float radius=static_cast<TypeRanges*>(item->Type)->ShieldRadius; if(!(radius>0.0f)) continue;
        auto* shield=static_cast<ShieldBehavior*>(Behavior(item,0x39));
        if(!shield || !shield->Holder || !shield->Holder->Shield || shield->Holder->Shield->State!=1) continue;
        float x=position[0]-item->Position[0], y=position[1]-item->Position[1], z=position[2]-item->Position[2];
        if(radius>foundation::Square_Root((x*x+y*y)+z*z)) return false;
    }
    std::memset(point,0,sizeof(point)); list=static_cast<Array*>(Filter_Objects_KX(Current_Mode()->Registry,-1,-1,player,point,0.0f,0x7fffffff,-1));
    if(!list) return false; const auto count=list->Count;
    for(std::int32_t i=0;i<count;++i) {
        auto* item=static_cast<Object*>(list->Data[i]); if(!item) continue;
        auto radius=static_cast<TypeRanges*>(item->Type)->Radius;
        // comiss zero,radius; jae skips zero/negative but lets NaN continue.
        if(0.0f>=radius) continue;
        float x=item->Position[0]-position[0], y=item->Position[1]-position[1], z=item->Position[2]-position[2];
        if(radius*radius >= (y*y+x*x)+z*z) return false;
    }
    return true;
}
REIMPL_REPLACE(0x140494540,leaf::Position_Is_Outside_Protection_OR);

std::uintptr_t Rebuild_Camera_Shake_Sequence_OR(void* object) {
    auto* self=static_cast<ShakeSequence*>(object);
    auto result=reinterpret_cast<std::uintptr_t>(Release_Reference_Vector_NM(self->Trackers));
    if(self->Active) {
        // CameraEffectClass IRefCount slot 1 -> 1401f92c0, returns uint32 count.
        result=Slot<std::uint32_t(*)(void*)>(self->Active,1)(self->Active); self->Active=nullptr;
    }
    auto count=static_cast<std::int64_t>(self->Count);
    for(std::int64_t i=0;i<count;++i) {
        auto* effect=New_Shake(); result=reinterpret_cast<std::uintptr_t>(effect);
        ShakeRecord record=self->Records[i];
        float frequency=static_cast<float>(record.Duration)*(record.Period/1000.0f);
        if(!effect) continue;
        // CameraShakeEffectClass slot 5 -> 14017d070 returns int32 kind 0;
        // CameraAnimeSpiralEffectClass -> 14018ceb0 returns int32 kind 1.
        auto kind=Slot<std::int32_t(*)(void*)>(effect,5)(effect);
        if(kind==0) {
            const std::uintptr_t names[]={0x14085c330,0x14085c350,0x14085c360,0x14085c380,0x14085c388};
            const float values[]={frequency,record.X,record.Y,record.EaseIn,record.EaseOut};
            for(int j=0;j<5;++j) Effect_Parameter(effect,names[j])->Value=values[j];
        }
        result=Create_Camera_Effect_Tracker(self->Trackers,effect,record.Start,static_cast<std::uint32_t>(record.Duration));
    }
    return result;
}
REIMPL_REPLACE(0x14049fd70,leaf::Rebuild_Camera_Shake_Sequence_OR);

bool Object_Is_Visible_Or_Special_OR(void* object,std::int32_t player) {
    auto* self=static_cast<Object*>(object); std::int32_t adjusted=player;
    auto flags=static_cast<std::uint32_t>(Get_Player_Visibility_NT(self,&adjusted)); const auto ownerId=adjusted;
    if(self && self->Owner && static_cast<OwnerRecord*>(self->Owner)->SpecialIndex!=-1) {
        auto* owner=Find_Player(adjusted); if(owner && owner->Info && owner->Info->Special==1) return true;
    }
    auto allowed=[&](std::int32_t id) {
        if(!static_cast<TypeRanges*>(self->Type)->OwnerRestricted) return true;
        auto* owner=Find_Player(id); if(!owner || !self->Owner) return false;
        auto index=static_cast<OwnerRecord*>(self->Owner)->Index;
        return index==-1 || Flag_Table_Is_Clear(owner,index);
    };
    if(!allowed(ownerId)) return false;
    if(flags&0x20) return true;
    adjusted=ownerId; flags=static_cast<std::uint32_t>(Get_Player_Visibility_NT(self,&adjusted));
    if(allowed(adjusted) && (flags&0x10000)) return true;
    Array scratch{nullptr,nullptr,0,0x80000000u}; engine::modes::Install_Vector_Table(&scratch,engine::modes::Vector_Kind::Object_Pointers);
    auto* children=static_cast<Array*>(::statics::Field_Subobject_Or_Null<0xb8, 0xc0>(self));
    bool result=false;
    if(children) for(std::int32_t i=0;i<children->Count && !result;++i) {
        auto* child=children->Data[i]; if(!child) continue;
        scratch.Count=0; Append_Contained_Objects_CF(child,&scratch,1);
        for(std::int32_t j=0;j<scratch.Count;++j) {
            auto* item=static_cast<Object*>(scratch.Data[j]);
            if(item && Has_Super_Category_NF(item->Type)==1) { result=true; break; }
        }
    }
    if(!result) result=Object_Is_Visible_To_Owner_BU(self,ownerId)==1;
    engine::modes::Install_Vector_Table(&scratch,engine::modes::Vector_Kind::Object_Pointers);
    if(scratch.Data) { if(scratch.Capacity&0x80000000u) Heap_Free(scratch.Data); else reimpl::original<void(*)(void*)>(0x140769c94)(scratch.Data); }
    return result;
}
REIMPL_REPLACE(0x14050b5a0,leaf::Object_Is_Visible_Or_Special_OR);

bool Locomotor_Parent_Offset_Position_OR(void* object,float* output) {
    auto* self=static_cast<BehaviorOwner*>(object); auto* parent=self->Owner->Parent; if(!parent) return false;
    auto* locomotor=Behavior(parent,1); if(!locomotor) return false;
    // LocomotorCommonClass slot 63 -> 14042c9f0; Fleet override 14042c630.
    // Both return output, write three floats and accept byte third parameter.
    // Original reserves 0x10 bytes before the next local at rsp+30.
    float angles[4]; Slot<float*(*)(void*,float*,std::uint8_t)>(locomotor,63)(locomotor,angles,0);
    float x=parent->Position[0], y=parent->Position[1], z=parent->Position[2];
    auto* geometry=static_cast<Geometry*>(self->Owner->Geometry); if(!geometry) return false;
    // .rdata floats: pi, 2, 360; keep single precision operation order.
    float angle=(3.1415927410125732f*2.0f)/360.0f;
    angle=angle*angles[2];
    float offsetY=geometry->OffsetY+geometry->ExtraY, offsetX=geometry->OffsetX+geometry->ExtraX;
    std::uint32_t bits; std::memcpy(&bits,&angle,4); bool useTrig=(bits&0x7f800000u)>0x1d000000u;
    float sine=useTrig?foundation::Sine(angle):angle;
    float cosine=useTrig?foundation::Cosine(angle):1.0f;
    float length=foundation::Square_Root(cosine*cosine+sine*sine);
    if(length>0.0f) { float inv=1.0f/length; sine=inv*sine; cosine=inv*cosine; }
    float dx=offsetX*cosine, dy=offsetX*sine;
    x=x+dx; float resultX=(offsetY*(-sine))+x; y=y+dy;
    z=z+0.0f; z=z+0.0f; float resultY=y+(offsetY*cosine);
    output[0]=resultX; output[2]=z; output[1]=resultY; return true;
}
REIMPL_REPLACE(0x14062c180,leaf::Locomotor_Parent_Offset_Position_OR);
}

namespace leaf {
std::uintptr_t CommandBar_Map_Click_OR(void* object,std::uint8_t pressed,std::uint8_t button,std::uint8_t dispatch) {
    auto* self=static_cast<CommandBar*>(object);
    if(reinterpret_cast<ModeInput*>(Current_Mode())->Disabled==1) return 0;
    if(static_cast<std::uint32_t>(self->Mode)-2u>1u) return 0;
    auto value=leaf_c::Global_Table72_Value(0xf1);
    if(pressed && *engine::camera::Motion_Field<std::uint8_t,0x349>()) {
        auto* mode=reinterpret_cast<ModeInput*>(Current_Mode());
        if(mode && mode->Selection!=-1) { *engine::camera::Motion_Field<std::uint8_t,0x349>()=0; mode->Selection=-1; }
    }
    if(!value) return 0;
    if(self->Pressed && self->Button==button && !pressed) { self->Pressed=pressed; return value; }
    self->Pressed=pressed; self->Button=button;
    auto index=Current_Pointer_Field_4C(::players::Primary_Field<void>());
    auto* members=reinterpret_cast<MembershipCount*>(leaf_c::Entry72_At(static_cast<leaf_c::Entry72Owner*>(Current_Mode()->Registry),index));
    float y=-((self->CursorY/self->Height-0.5f)*2.0f);
    float x=(self->CursorX/self->Width-0.5f)*2.0f;
    // Stack output is rsp+28..30 (two floats); 140269b30 writes exactly these.
    float mapped[2];
    auto* converted=reimpl::original<float*(*)(void*,float*,float,float)>(0x140269b30)(*engine::graphics::Radar_Field<void*,0x0>(),mapped,x,y);
    auto result=reinterpret_cast<std::uintptr_t>(converted);
    if((!button && self->Alternate) || (button && !self->Alternate)) {
        auto* mode=Current_Mode();
        // GameModeClass slot 61: Land/Space 1403b8190 -> pointer, Galactic
        // 14017d070 -> eax zero. No implementation returns an xmm0 result.
        auto camera=Slot<std::uintptr_t(*)(void*)>(mode,61)(mode);
        return reimpl::original<std::uintptr_t(*)(std::uintptr_t,const float*)>(0x1402d03d0)(camera,mapped);
    }
    auto callback=self->Click;
    if(callback && dispatch && !self->Blocked && members->Count>0) {
        float normalized[2]={x,y};
        // 140037410 returns the residual rax of 14003b090 (void); rule 5.
        result=callback(normalized,pressed,1);
    }
    return result;
}
REIMPL_REPLACE(0x1402fdce0,leaf::CommandBar_Map_Click_OR);
}
