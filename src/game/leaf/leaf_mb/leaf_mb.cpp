#include "game/ui/command_bar_runtime.hpp"
#include "game/config/game_constants.hpp"
#include "game/ai/targeting_priority_manager.hpp"
#include "game/ui/frame_control.hpp"
#include "game/render/global_colors.hpp"
// Recovery group mb. Original name unknown for non-RTTI routines; names describe behavior.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "leaf_api_mb.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_je/leaf_api_je.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_cp/leaf_api_cp.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/collision/collision_common.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include <windows.h>
#include <d3d9.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
namespace game { std::uint32_t crc32_words(const void*, std::uint32_t, std::uint32_t) noexcept; }
namespace leaf_dv { void* TargetingBehaviorClass_Store_Byte_F4_Unless_Set(void*, std::uint8_t); }
namespace {
#define MB_FIELD(T, F, O) static_assert(offsetof(T, F) == O)
// Unknown settings record; microchunk destinations are established by 140053b30.
struct Settings { std::uint8_t Pad0[8]; game_stl::WString Name; std::uint8_t Pad28[0x30]; std::uint32_t Value58, Value5c, Value60, Value64, Value68; std::uint8_t Flag6c; };
MB_FIELD(Settings, Name,8); MB_FIELD(Settings,Value58,0x58); MB_FIELD(Settings,Value5c,0x5c); MB_FIELD(Settings,Value60,0x60); MB_FIELD(Settings,Value64,0x64); MB_FIELD(Settings,Value68,0x68); MB_FIELD(Settings,Flag6c,0x6c);
// alD3dEffectParamInterface and alD3dTextureEffectParam: constructor 14018c6d0.
struct EffectParam { void** VTable; std::uint8_t Pad8[0x10]; RefCountClass* Texture; game_stl::String Name; };
MB_FIELD(EffectParam,VTable,0); MB_FIELD(EffectParam,Texture,0x18); MB_FIELD(EffectParam,Name,0x20);
// alD3dEffectInstance: pointer key +28, parameter vector +38, accumulated CRC +5c.
struct EffectInstance { std::uint8_t Pad0[0x28]; std::uintptr_t Key; std::uint8_t Pad30[8]; EffectParam** First; EffectParam** Last; std::uint8_t Pad48[0x14]; std::uint32_t Crc; };
MB_FIELD(EffectInstance,Key,0x28); MB_FIELD(EffectInstance,First,0x38); MB_FIELD(EffectInstance,Last,0x40); MB_FIELD(EffectInstance,Crc,0x5c);
// Constructor 140260490 identifies the 0x90-byte GUI vector elements as TextureRectClass.
struct TextureRect { void** VTable; std::uint8_t Rest[0x88]; };
MB_FIELD(TextureRect,VTable,0); static_assert(sizeof(TextureRect)==0x90);
struct Editbox { std::uint8_t Pad0[0x78]; std::uint8_t Dirty; std::uint8_t Pad79[0xe7]; TextureRect* First; TextureRect* Last; };
MB_FIELD(Editbox,Dirty,0x78); MB_FIELD(Editbox,First,0x160); MB_FIELD(Editbox,Last,0x168);
struct Frame { std::uint8_t Pad0[0x98]; TextureRect* First; TextureRect* Last; };
MB_FIELD(Frame,First,0x98); MB_FIELD(Frame,Last,0xa0);
// ReferenceListClass<PacketClass>, two embedded lists in the packet queue constructor.
struct PacketLink { PacketLink* Next; PacketLink* Prev; void* Value; void* Extra; std::uint64_t Tail; };
MB_FIELD(PacketLink,Next,0); MB_FIELD(PacketLink,Prev,8); MB_FIELD(PacketLink,Value,0x10); MB_FIELD(PacketLink,Extra,0x18); MB_FIELD(PacketLink,Tail,0x20);
struct PacketList { void* VTable; PacketLink Head; std::uint32_t Count, Grow, Limit, Pad3c; std::uint64_t Tail; };
MB_FIELD(PacketList,VTable,0); MB_FIELD(PacketList,Head,8); MB_FIELD(PacketList,Count,0x30); MB_FIELD(PacketList,Grow,0x34); MB_FIELD(PacketList,Limit,0x38); MB_FIELD(PacketList,Tail,0x40); static_assert(sizeof(PacketList)==0x48);
struct PacketQueue { std::uint32_t State; std::uint32_t Pad4; PacketList Pending, Complete; std::uint64_t Reserved98; CRITICAL_SECTION Lock; };
MB_FIELD(PacketQueue,State,0); MB_FIELD(PacketQueue,Pending,8); MB_FIELD(PacketQueue,Complete,0x50); MB_FIELD(PacketQueue,Reserved98,0x98); MB_FIELD(PacketQueue,Lock,0xa0);
// IDirect3D9 CheckDeviceMultiSampleType request, from 1401a9450/1401a9530.
struct RawArray { std::uint8_t Pad[0x14]; std::uint32_t Count; }; MB_FIELD(RawArray,Count,0x14);
struct SampleProbe { std::uint32_t Adapter, DeviceType; std::uint8_t Pad8[8]; std::uint8_t Windowed; std::uint8_t Pad11[7]; RawArray* Formats; RawArray* SampleTypes; std::uint8_t Pad28[8]; void* FailedPairs; };
MB_FIELD(SampleProbe,Adapter,0); MB_FIELD(SampleProbe,DeviceType,4); MB_FIELD(SampleProbe,Windowed,0x10); MB_FIELD(SampleProbe,Formats,0x18); MB_FIELD(SampleProbe,SampleTypes,0x20); MB_FIELD(SampleProbe,FailedPairs,0x30);
struct D3dOwner { IDirect3D9* Interface; }; MB_FIELD(D3dOwner,Interface,0);
struct EventNode { EventNode* Next; EventNode* Prev; luascript::LuaVar* Value; };
MB_FIELD(EventNode,Next,0); MB_FIELD(EventNode,Prev,8); MB_FIELD(EventNode,Value,0x10);
struct EventList { EventNode* Head; std::uint64_t Count; }; MB_FIELD(EventList,Head,0); MB_FIELD(EventList,Count,8); static_assert(sizeof(EventList)==0x10);
struct GetEventFields { std::uint8_t Pad[0x28]; EventList* First; EventList* Last; };
MB_FIELD(GetEventFields,First,0x28); MB_FIELD(GetEventFields,Last,0x30);
struct ScriptContext { std::uint8_t Pad[0x60]; std::int32_t Index; }; MB_FIELD(ScriptContext,Index,0x60);
// TargetingPrioritySetManagerClass: name map +8, string +48, vector +68.
struct ManagerNode { ManagerNode* Next; std::uint8_t Pad8[0x28]; void* Object; };
MB_FIELD(ManagerNode,Next,0); MB_FIELD(ManagerNode,Object,0x30);
struct PriorityManager { void** VTable; std::uint64_t MapState; ManagerNode* Head; std::uint8_t MapRest[0x30]; game_stl::String Name; game_stl::Vector<std::uint8_t> Records; };
MB_FIELD(PriorityManager,VTable,0); MB_FIELD(PriorityManager,MapState,8); MB_FIELD(PriorityManager,Head,0x10); MB_FIELD(PriorityManager,Name,0x48); MB_FIELD(PriorityManager,Records,0x68);
struct Vec3 { float X,Y,Z; }; static_assert(sizeof(Vec3)==12);
struct MovementState { std::uint8_t Pad0[8]; Vec3 Destination; std::uint8_t Pad14[0x3c]; std::uint32_t State; };
MB_FIELD(MovementState,Destination,8); MB_FIELD(MovementState,State,0x50);
struct ModeFields { game::GameModeVTable* VTable; std::uint8_t Pad8[0x10]; void* Registry; std::uint8_t Pad20[0x318]; void* Terrain; };
MB_FIELD(ModeFields,VTable,0); MB_FIELD(ModeFields,Registry,0x18); MB_FIELD(ModeFields,Terrain,0x338);
struct ModeHolder { std::uint8_t Pad[0x20]; ModeFields* Mode; }; MB_FIELD(ModeHolder,Mode,0x20);
struct StarshipObject { std::uint8_t Pad[0xa8]; MovementState* Movement; std::uint8_t Padb0[0x208]; ModeHolder* Context; };
MB_FIELD(StarshipObject,Movement,0xa8); MB_FIELD(StarshipObject,Context,0x2b8);
struct ObjectMember { std::uint8_t Pad[0xf0]; void* Targeting; }; MB_FIELD(ObjectMember,Targeting,0xf0);
struct TargetingData { std::uint8_t Pad[0xf4]; std::uint8_t Enabled; }; MB_FIELD(TargetingData,Enabled,0xf4);
struct BehaviorFields { std::uint8_t Pad[0x28]; void* Owner; }; MB_FIELD(BehaviorFields,Owner,0x28);
struct AbilityFields { void** VTable; std::uint8_t Pad8[0x10]; std::uint8_t Key[0x20]; std::uint8_t Pad38[9]; std::uint8_t Suppressed; };
MB_FIELD(AbilityFields,VTable,0); MB_FIELD(AbilityFields,Key,0x18); MB_FIELD(AbilityFields,Suppressed,0x41);
struct AbilityOwner { std::uint8_t Pad[0x100]; void* AbilityData; }; MB_FIELD(AbilityOwner,AbilityData,0x100);
struct IdNode { IdNode* Next; IdNode* Prev; std::uint32_t Id; }; MB_FIELD(IdNode,Next,0); MB_FIELD(IdNode,Prev,8); MB_FIELD(IdNode,Id,0x10);
struct IdList { IdNode* Head; std::uint64_t Count; }; MB_FIELD(IdList,Head,0); MB_FIELD(IdList,Count,8);
struct OwnerRecord { std::uint32_t Unused, PlayerId; }; MB_FIELD(OwnerRecord,PlayerId,4);
struct TacticalFlags { std::uint8_t Pad[0xee]; std::uint8_t Enabled, Started; }; MB_FIELD(TacticalFlags,Enabled,0xee); MB_FIELD(TacticalFlags,Started,0xef);
struct Selection { std::uint8_t Pad[0x68]; void* Object; }; MB_FIELD(Selection,Object,0x68);
struct LocomotorObject { std::uint8_t Pad0[0x78]; Vec3 Direction, Position; std::uint8_t Pad90[0x18]; void* Movement; }; MB_FIELD(LocomotorObject,Direction,0x78); MB_FIELD(LocomotorObject,Position,0x84); MB_FIELD(LocomotorObject,Movement,0xa8);
struct Locomotor { void** VTable; std::uint8_t Pad8[0x20]; LocomotorObject* Owner; }; MB_FIELD(Locomotor,VTable,0); MB_FIELD(Locomotor,Owner,0x28);
struct Ticket { std::uint8_t Pad[0x60]; std::uint32_t Index; }; MB_FIELD(Ticket,Index,0x60);
#undef MB_FIELD
}
namespace leaf {
bool Read_Settings_MB(void*, void* reader, void* output) {
    auto* r=static_cast<ChunkReaderClass*>(reader); auto* s=static_cast<Settings*>(output);
    // Table at 140053bec decoded as 0,1,2,3,4,5,6 -> b9f,b93,b99,b8d,b87,b7b,bb0.
    while(r->Open_Micro_Chunk()) {
        switch(r->Cur_Micro_Chunk_Id()) {
        case 0:r->Read_WString(reinterpret_cast<std::wstring*>(&s->Name),nullptr);break;
        case 1:r->Read(&s->Value5c,4,nullptr);break;
        case 2:r->Read(&s->Value58,4,nullptr);break;
        case 3:r->Read(&s->Value60,4,nullptr);break;
        case 4:r->Read(&s->Value64,4,nullptr);break;
        case 5:r->Read(&s->Flag6c,1,nullptr);break;
        case 6:r->Read(&s->Value68,4,nullptr);break;
        default:break;
        }
        r->Close_Micro_Chunk();
    }
    return true;
}
REIMPL_REPLACE(0x140053b30,leaf::Read_Settings_MB);
void* Probe_Multisample_Pairs_MB(void* self, void* request) {
    auto* owner=static_cast<D3dOwner*>(self); auto* q=static_cast<SampleProbe*>(request);
    for(std::uint32_t i=0;i<q->Formats->Count;++i) {
        const auto format=*static_cast<std::uint32_t*>(Get_Element_Address_By_Mode_Entry(q->Formats,i));
        for(std::uint32_t j=0;j<q->SampleTypes->Count;++j) {
            const auto samples=*static_cast<std::uint32_t*>(Get_Element_Address_By_Mode_Entry(q->SampleTypes,j));
            // IDirect3D9 slot 11, confirmed by neighboring format probes in 1401a92a0/1401a9450.
            if(FAILED(owner->Interface->CheckDeviceMultiSampleType(q->Adapter,static_cast<D3DDEVTYPE>(q->DeviceType),static_cast<D3DFORMAT>(format),q->Windowed,static_cast<D3DMULTISAMPLE_TYPE>(samples),nullptr))) {
                std::uint32_t pair[2]={format,samples}; Append_Raw_Array_Element_BY(q->FailedPairs,reinterpret_cast<std::uintptr_t>(pair));
            }
        }
    }
    return q->Formats; // RAX is the last outer-bound reload, including the empty path.
}
REIMPL_REPLACE(0x1401a9530,leaf::Probe_Multisample_Pairs_MB);
std::uintptr_t GUIGadgetEditboxClass_Reset_Colors_MB(void* self) {
    auto* e=static_cast<Editbox*>(self);
    for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(e->Last-e->First);++i) {
        auto* rect=e->First+i; float color[4]; Float4_Set_One(color);
        // TextureRectClass slot 5, 14026f7d0: (this, color pointer), integer/pointer residual RAX.
        using Set=std::uintptr_t(*)(void*,const float*); reinterpret_cast<Set>(rect->VTable[5])(rect,color);
        tiny::Do_Nothing();
    }
    e->Dirty=1; return (e->Last-e->First)<0 ? 1u:0u;
}
REIMPL_REPLACE(0x1401e5240,leaf::GUIGadgetEditboxClass_Reset_Colors_MB);
std::uintptr_t GUIGadgetFrameClass_Set_Opacity_MB(void* self, float value) {
    engine::ui::Set_Frame_Control_Opacity(self,value);return 0;
}
REIMPL_REPLACE(0x1401f9120,leaf::GUIGadgetFrameClass_Set_Opacity_MB);
// Native implementation in game/net/nat_utility.cpp.
// Native sample-handle pool ownership lives in game/audio/sample_handles.cpp.
void* GetEvent_Pop_MB(void* self, void* script) {
    auto* e=static_cast<GetEventFields*>(self); auto index=static_cast<ScriptContext*>(script)->Index;
    if(index<0 || e->First==e->Last || index>=e->Last-e->First) return nullptr;
    auto& list=e->First[index]; if(!list.Count) return nullptr;
    auto* result=luascript::Return_Variable(static_cast<luascript::LuaUserVar*>(self),list.Head->Next->Value);
    auto* node=list.Head->Next; auto* next=node->Next; --list.Count; node->Prev->Next=next; next->Prev=node->Prev;
    // LuaVar/RefCountClass slot 1: Release, 1401f92c0.
    if(node->Value) luascript::Release(node->Value);
    game_stl::Game_Delete(node,0x18); return result;
}
REIMPL_REPLACE(0x14025a190,leaf::GetEvent_Pop_MB);
void* TargetingPrioritySetManagerClass_Delete_MB(void* self, std::uint32_t flags) { return engine::ai::Delete_Targeting_Priority_Registry(self,flags); }
REIMPL_REPLACE(0x140483d80,leaf::TargetingPrioritySetManagerClass_Delete_MB);
void SpecialAbilityClass_Visit_Targets_MB(void* self, void* object, std::int32_t force) {
    auto* a=static_cast<AbilityFields*>(self);if(!object || (!force && a->Suppressed==1)) return;
    auto* data=static_cast<AbilityOwner*>(object)->AbilityData;if(!data)return;
    auto* list=static_cast<IdList*>(Find_Crc_Keyed_Entry(data,*reinterpret_cast<const std::string*>(&a->Key)));
    for(auto* n=list->Head->Next;n!=list->Head;) {
        auto* target=collision::Find_Object_By_Id(static_cast<ModeFields*>(static_cast<void*>(game::Active_Game_Mode()))->Registry,n->Id);auto* next=n->Next;
        if(!target) { n->Prev->Next=next;n->Next->Prev=n->Prev;--list->Count;game_stl::Game_Delete(n,0x18); }
        else {
            // SpecialAbilityClass slot 31: bool(this, source, target), e.g. 1406f40c0.
            // Base 14013b7d0 ignores parameters; subclass implementations preserve these positions.
            using Apply=bool(*)(void*,void*,void*);reinterpret_cast<Apply>(a->VTable[31])(a,object,target);
        }
        n=next;
    }
}
REIMPL_REPLACE(0x14048f1e0,leaf::SpecialAbilityClass_Visit_Targets_MB);
bool StarshipLocomotorBehaviorClass_Set_Destination_MB(void*, const float* position, void* object) {
    auto* o=static_cast<StarshipObject*>(object);auto* state=o->Movement;if(!state)return false;
    float x=position[0], y=position[1], z=position[2];auto* mode=o->Context->Mode;
    // GameModeClass slot 28: integer sub-mode; land 14018ceb0, space 14018cec0, galactic 14017d070.
    if(mode && mode->VTable->Get_Sub_Mode_Type(reinterpret_cast<game::GameModeClass*>(mode))==game::SubGameModeType::Land) {
        if(mode->Terrain) z=Terrain_Bilinear_Height_CE(mode->Terrain,position[0],position[1]);z=z+65.0f;
    }
    state->Destination={x,y,z};state->State=10;return true;
}
REIMPL_REPLACE(0x140623530,leaf::StarshipLocomotorBehaviorClass_Set_Destination_MB);
std::uintptr_t TeamTargetingBehaviorClass_Set_Enabled_MB(void* self, std::uint8_t enabled) {
    auto* baseResult=leaf_dv::TargetingBehaviorClass_Store_Byte_F4_Unless_Set(self,enabled);auto* b=static_cast<BehaviorFields*>(self);if(!b->Owner)return reinterpret_cast<std::uintptr_t>(baseResult);
    // GameObjectClass/IRootClass slot 2, 140395ac0: Get_Interface(int).
    using Get=void*(*)(void*,std::int32_t);auto fn=(*reinterpret_cast<Get**>(b->Owner))[2];auto* team=fn(b->Owner,0x16);if(!team)return 0;
    auto count=collision::Interface_Member_Count(team);
    std::uintptr_t result=static_cast<std::uint32_t>(count);
    for(std::int32_t i=0;i<count;++i) { auto* member=static_cast<ObjectMember*>(collision::Interface_Member_At(team,i));result=reinterpret_cast<std::uintptr_t>(member);if(member && member->Targeting) static_cast<TargetingData*>(member->Targeting)->Enabled=enabled; }
    return result;
}
REIMPL_REPLACE(0x14062f4c0,leaf::TeamTargetingBehaviorClass_Set_Enabled_MB);
bool GalaxyWideUpgradeAbilityClass_Apply_MB(void* self, void* object, void* target) {
    // GalaxyWideUpgradeAbilityClass slot 5, 1406ff760 reads rdx AND r8.
    using Check=bool(*)(void*,void*,void*);auto fn=(*reinterpret_cast<Check**>(self))[5];
    if(!fn(self,object,target) || !Int32_2F4_Of_Sub_B8_Or_Minus1(object))return false;
    auto* rec=static_cast<OwnerRecord*>(Get_Cached_Owner_Value_KR(object));auto* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),rec->PlayerId);
    if(Apply_Player_Type_Effect_CP(self,object,player)!=true)return false;
    Apply_Named_Object_Effect(self,object,target,1,1);return true;
}
REIMPL_REPLACE(0x1406ff530,leaf::GalaxyWideUpgradeAbilityClass_Apply_MB);
void Begin_Tactical_Selection_MB(void* self) {
    auto* f=static_cast<TacticalFlags*>(self);
    if(*engine::ui::Command_Bar_At<std::uint8_t,0x140b2a012>()==1 || *engine::ui::Command_Bar_At<std::uint8_t,0x140b29fc4>()!=0 || statics::Is_Key_Down<0x12>() || !f->Enabled || f->Started) return;
    auto* mode=game::Active_Game_Mode();
    // GameModeClass slot 30: Is_Tactical, land/space 14017dc70; galactic 14013b7d0.
    if(!mode || !mode->Is_Tactical())return;
    f->Started=1;auto* selection=static_cast<Selection*>(Current_Pointer(::players::Primary_Field<void>()));if(!selection->Object)return;
    float color[4];Copy_Float4(color,static_cast<const float*>(Select_Field_By_Current(selection->Object,0)));
    if(*engine::config::Game_Constants_Field<std::uint8_t,0x321>()) { float overrideColor[4];Copy_Float4(overrideColor,engine::config::Game_Constants_Field<float,0x324>());std::memcpy(color,overrideColor,sizeof color);tiny::Do_Nothing(); }
    engine::graphics::Set_Tactical_Selection_Colors(color);tiny::Do_Nothing();
}
REIMPL_REPLACE(0x140039420,leaf::Begin_Tactical_Selection_MB);
void* LocomotorCommonClass_Get_Position_MB(void* self, void* output, std::uint8_t flag) {
    auto* l=static_cast<Locomotor*>(self);auto* out=static_cast<Vec3*>(output);
    if(!l->Owner->Movement) { *out=l->Owner->Position;return out; }
    auto* ticket=static_cast<Ticket*>(collision::Collision_Last_Ticket(l->Owner->Movement));
    if(!ticket){*out=l->Owner->Position;return out;}
    // LocomotorCommonClass slot 62: output pointer and 6 more arguments.
    // 14042c600/14042c630 ignore extras; 1405ad380,14061dff0,140639ab0 read matching pointer/int/byte positions.
    using Get=void*(*)(void*,void*,void*,std::uint32_t,const Vec3*,const Vec3*,std::uint8_t,std::uint8_t);
    reinterpret_cast<Get>(l->VTable[62])(l,out,ticket,ticket->Index,&l->Owner->Direction,&l->Owner->Position,flag,0);return out;
}
REIMPL_REPLACE(0x14042c9f0,leaf::LocomotorCommonClass_Get_Position_MB);
}
