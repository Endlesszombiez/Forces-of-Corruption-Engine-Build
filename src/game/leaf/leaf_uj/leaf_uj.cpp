#include <vector>
#include "game/leaf/leaf_kn/leaf_api_kn.hpp"
#include "game/modes/land_search.hpp"
#include "game/modes/terrain_grid.hpp"
#include "game/modes/land_pathfinder.hpp"
#include "game/modes/perception_grid_lists.hpp"
#include "game/ai/perception_scratch.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/story/dialog_runtime.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/statics/static_templates.hpp"
#include "game/foundation/formation_member_count.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/render/game_scene.hpp"
#include "game/ui/ime_editbox.hpp"
#include "game/render/draw_text.hpp"
#include "game/foundation/wide_strings.hpp"
#include "game/foundation/memory.hpp"
#include <memory>
#include <stdexcept>
#include "game/config/game_constants.hpp"
#include "game/ai/proposal_manager.hpp"
#include <cstdint>
#include <string>
std::int64_t Name_Hash_Schrage(std::uint64_t,const std::string*);
#include "game/foundation/fixed_enums.hpp"
#include "game/story/name_registry.hpp"
#include "game/lua/cleanup.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/render/global_colors.hpp"
#include "game/foundation/integer_parsing.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/net/primary_network.hpp"
#include "game/net/packet_filter.hpp"
#include "game/net/packet_pool.hpp"
// Recovered leaf group uj. Original names unknown unless noted.
#include "game/players/registry_access.hpp"
#include "leaf_api_uj.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_w/leaf_api_w.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_ue/leaf_api_ue.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include <intrin.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <algorithm>
#include <cmath>

namespace {
using I32=std::int32_t;
using U32=std::uint32_t;
using U64=std::uint64_t;
using UP=std::uintptr_t;
using game_stl::Vector;
using game_stl::String;
template<class F> F Slot(void* p,std::size_t index) { return (*static_cast<F**>(p))[index]; }
struct ThreadEpoch { std::uint8_t Pad[0xd4]; I32 Epoch; };
static_assert(offsetof(ThreadEpoch,Epoch)==0xd4);
// TacticalPerceptionGridClass, RTTI 0x1408b4470; vector offsets in 1406536a0.
struct TacticalGrid {
    void* Vtable; U64 Unknown08; Vector<void*> Objects;
    Vector<Vector<U32>> Dwords28; Vector<Vector<U64>> Qwords40;
    Vector<Vector<U32>> Dwords58; Vector<Vector<U32>> Dwords70;
    Vector<void*> Lists88;
};
static_assert(offsetof(TacticalGrid,Objects)==0x10);
static_assert(offsetof(TacticalGrid,Dwords28)==0x28);
static_assert(offsetof(TacticalGrid,Qwords40)==0x40);
static_assert(offsetof(TacticalGrid,Dwords58)==0x58);
static_assert(offsetof(TacticalGrid,Dwords70)==0x70);
static_assert(offsetof(TacticalGrid,Lists88)==0x88);
struct TypeKey { U32 Unknown; I32 Index; };
static_assert(offsetof(TypeKey,Index)==4);
struct TypeFlags { std::uint8_t Pad[0x20a8]; std::uint8_t Available; };
static_assert(offsetof(TypeFlags,Available)==0x20a8);
struct PlayerType { std::uint8_t Pad[0x68]; TypeFlags* Type; };
static_assert(offsetof(PlayerType,Type)==0x68);
// Circular text buffer, fields read by 140530e10.
struct TextRing { std::uint8_t Pad[0x58]; std::uint8_t Full; std::uint8_t Pad59[3]; I32 Count; I32 Next; I32 LastRead; String* Lines; };
static_assert(offsetof(TextRing,Full)==0x58);
static_assert(offsetof(TextRing,Count)==0x5c);
static_assert(offsetof(TextRing,Next)==0x60);
static_assert(offsetof(TextRing,LastRead)==0x64);
static_assert(offsetof(TextRing,Lines)==0x68);
struct OwnedRecord80 { std::uint8_t Storage[0x50]; };
static_assert(sizeof(OwnedRecord80)==0x50);
}
namespace leaf {
void Register_Ground_Conflict_Callback_UJ() { Set_Deferred_Callback_UB(8,const_cast<char*>("Ground_Conflict_Begin")); }
REIMPL_REPLACE(0x14001a170,leaf::Register_Ground_Conflict_Callback_UJ);
void Register_Unit_Destroyed_Callback_UJ() { Set_Deferred_Callback_UB(2,const_cast<char*>("Unit_Destroyed")); }
REIMPL_REPLACE(0x14001b2c0,leaf::Register_Unit_Destroyed_Callback_UJ);
void Register_Target_In_Range_Callback_UJ() { Set_Deferred_Callback_UB(12,const_cast<char*>("Target_In_Range")); }
REIMPL_REPLACE(0x14001ce40,leaf::Register_Target_In_Range_Callback_UJ);
bool Find_Localized_Text_UJ(void* self,U32 key,void* output) { return Find_Localized_Text_TZ(self,key,output); }
REIMPL_REPLACE(0x1401fa450,leaf::Find_Localized_Text_UJ);

bool Has_Available_Types_UJ(void* self,void* owner,void* entity) {
    if(!Owner_Entity_Field_Check(self,owner,entity)) return false;
    auto* key=static_cast<TypeKey*>(Get_Cached_Owner_Value_KR(entity));
    auto* player=static_cast<PlayerType*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),key->Index));
    if(!player || !player->Type->Available) return false;
    Vector<void*> found{};
    Collect_Available_Types_TY(self,&found,owner);
    const bool result=found.First!=found.Last;
    if(found.First) game_stl::Deallocate_Bytes(found.First,static_cast<U64>(found.End-found.First)*8);
    return result;
}
REIMPL_REPLACE(0x140619040,leaf::Has_Available_Types_UJ);




void Append_Unread_Text_UJ(void* self,void* output,std::uint8_t* incremental,std::uint8_t* valid) {
    auto* ring=static_cast<TextRing*>(self);
    *valid=1;
    I32 index=ring->Next;
    if(ring->Full) {
        I32 visited=0;
        std::int64_t position=index;
        if(ring->Count>0) do {
            const bool inRange=index<ring->Count;
            position=inRange?position:0;
            index=inRange?index:0;
            auto& text=ring->Lines[position];
            Append_String_TY(output,text.c_str(),text.Size);
            index=static_cast<I32>(static_cast<U32>(index)+1);
            ++position;
            ++visited;
        } while(visited<ring->Count);
        ring->LastRead=static_cast<I32>(static_cast<U32>(index)-1);
        *incremental=0;
        ring->Full=0;
    } else {
        index=static_cast<I32>(static_cast<U32>(ring->LastRead)+1);
        std::int64_t position=index;
        while(index!=ring->Next) {
            if(index<ring->Count) {
                auto& text=ring->Lines[position];
                Append_String_TY(output,text.c_str(),text.Size);
            } else { index=-1; position=-1; }
            index=static_cast<I32>(static_cast<U32>(index)+1);
            ++position;
        }
        index=static_cast<I32>(static_cast<U32>(index)-1);
        if(index<0) index=ring->Count-1;
        ring->LastRead=index;
        *incremental=1;
    }
}
REIMPL_REPLACE(0x140530e10,leaf::Append_Unread_Text_UJ);

void Assign_Owned_Record_Vector_UJ(void* self,void* first,void* last) {
    auto* v=static_cast<Vector<OwnedRecord80>*>(self);
    auto* source=static_cast<OwnedRecord80*>(first);
    auto* end=static_cast<OwnedRecord80*>(last);
    const U64 count=static_cast<U64>(end-source);
    U64 size=v->size();
    if(size<count) {
        const U64 capacity=v->capacity();
        if(capacity<count) {
            constexpr U64 maximum=0x333333333333333;
            if(count>maximum) Throw_Container_Length_RX();
            U64 grown=maximum;
            if(capacity<=maximum-(capacity>>1)) grown=std::max(count,capacity+(capacity>>1));
            size=0;
            if(v->First) {
                Destroy_Owned_Record_Range_RC(v->First,v->Last);
                game_stl::Free_Storage(v);
            }
            v->First=static_cast<OwnedRecord80*>(Allocate_Count_Records_80_IY(v,grown));
            v->Last=v->First;v->End=v->First+grown;
        }
        auto* middle=source+size;
        Copy_Wide_Owned_Records_TZ(source,middle,v->First);
        v->Last=static_cast<OwnedRecord80*>(Copy_Owned_Records_RJ(middle,end,v->Last,v));
    } else {
        auto* newEnd=v->First+count;
        Copy_Wide_Owned_Records_TZ(source,end,v->First);
        Destroy_Owned_Record_Range_RC(newEnd,v->Last);
        v->Last=newEnd;
    }
}
REIMPL_REPLACE(0x1401c9ab0,leaf::Assign_Owned_Record_Vector_UJ);
} // namespace leaf

namespace leaf {
}

#include "game/leaf/leaf_ud/leaf_api_ud.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
namespace {
// Link and RTTI ancestry records used by the evaluator's signal callback.
struct TypeAncestry { void* Unknown; TypeAncestry* Parent; };
static_assert(offsetof(TypeAncestry,Parent)==8);
struct SignalPayload { void* Vtable; U64 Unknown08; void* Object; };
static_assert(offsetof(SignalPayload,Object)==0x10);
struct Link28 { std::uint8_t Pad[0x28]; Link28* Next; };
static_assert(offsetof(Link28,Next)==0x28);
struct SignalOwner { std::uint8_t Pad[0x18]; Link28* Source; };
static_assert(offsetof(SignalOwner,Source)==0x18);
// Ability evaluator at +0x10; chain fields are independently evidenced by 140663810.
struct Query48 { std::uint8_t Pad[0x48]; void* Query; };
struct Query50 { std::uint8_t Pad[0x50]; Query48* State; };
struct Query28 { std::uint8_t Pad[0x28]; Query50* Owner; };
struct QueryReceiver { void* Vtable; U64 Unknown08; Query28* State; };
struct QueryEvaluator { std::uint8_t Pad[0x10]; QueryReceiver* Receiver; };
static_assert(offsetof(Query48,Query)==0x48);
static_assert(offsetof(Query50,State)==0x50);
static_assert(offsetof(Query28,Owner)==0x28);
static_assert(offsetof(QueryReceiver,State)==0x10);
static_assert(offsetof(QueryEvaluator,Receiver)==0x10);
struct TerrainEdge { U32 Index; float Weight; U32 Unknown08; U32 Mask; std::uint8_t Flag; std::uint8_t Pad[3]; };
static_assert(sizeof(TerrainEdge)==0x14);
static_assert(offsetof(TerrainEdge,Weight)==4);
static_assert(offsetof(TerrainEdge,Mask)==0xc);
static_assert(offsetof(TerrainEdge,Flag)==0x10);
struct TerrainFallback {float Weight;U32 Unknown04,Mask;std::uint8_t Flag;};
static_assert(offsetof(TerrainFallback,Weight)==0);
static_assert(offsetof(TerrainFallback,Unknown04)==4);
static_assert(offsetof(TerrainFallback,Mask)==8);
static_assert(offsetof(TerrainFallback,Flag)==12);
struct TerrainNode { std::uint8_t Pad[0x38]; Vector<TerrainEdge> Edges; };
static_assert(offsetof(TerrainNode,Edges)==0x38);
struct TerrainGraph { std::uint8_t Pad[8]; Vector<TerrainNode*> Nodes; };
static_assert(offsetof(TerrainGraph,Nodes)==8);
// Lobby/game setup record moved by 14007aa00: strings, scalars, clans and vectors.
struct LobbyRecord {
    game_stl::WString Name,Password,Description;
    U32 Value60; std::uint8_t Pad64[4]; U64 Values68[5];
    U32 Values90[9]; std::uint16_t ValueB4; std::uint8_t PadB6[2];
    U32 ValueB8; std::uint8_t FlagsBC[11]; std::uint8_t PadC7;
    game_stl::WString TextC8,TextE8; U32 Values108[6];
    std::uint8_t Clans[0x18]; U32 Value138; std::uint8_t Pad13c[4];
    Vector<void*> Items140; U32 Values158[3]; std::uint8_t Flags164[2]; std::uint8_t Pad166[2];
    String Text168,Text188; std::uint8_t Flags1a8[3]; std::uint8_t Pad1ab;
    U32 Value1ac; std::uint8_t Flag1b0; std::uint8_t Pad1b1[7];
    std::uint8_t Points[0x18]; U32 Values1d0[2];
};
static_assert(offsetof(LobbyRecord,Password)==0x20);
static_assert(offsetof(LobbyRecord,Description)==0x40);
static_assert(offsetof(LobbyRecord,Value60)==0x60);
static_assert(offsetof(LobbyRecord,Values68)==0x68);
static_assert(offsetof(LobbyRecord,Values90)==0x90);
static_assert(offsetof(LobbyRecord,ValueB4)==0xb4);
static_assert(offsetof(LobbyRecord,ValueB8)==0xb8);
static_assert(offsetof(LobbyRecord,FlagsBC)==0xbc);
static_assert(offsetof(LobbyRecord,TextC8)==0xc8);
static_assert(offsetof(LobbyRecord,TextE8)==0xe8);
static_assert(offsetof(LobbyRecord,Values108)==0x108);
static_assert(offsetof(LobbyRecord,Clans)==0x120);
static_assert(offsetof(LobbyRecord,Value138)==0x138);
static_assert(offsetof(LobbyRecord,Items140)==0x140);
static_assert(offsetof(LobbyRecord,Values158)==0x158);
static_assert(offsetof(LobbyRecord,Flags164)==0x164);
static_assert(offsetof(LobbyRecord,Text168)==0x168);
static_assert(offsetof(LobbyRecord,Text188)==0x188);
static_assert(offsetof(LobbyRecord,Flags1a8)==0x1a8);
static_assert(offsetof(LobbyRecord,Value1ac)==0x1ac);
static_assert(offsetof(LobbyRecord,Flag1b0)==0x1b0);
static_assert(offsetof(LobbyRecord,Points)==0x1b8);
static_assert(offsetof(LobbyRecord,Values1d0)==0x1d0);
void Move_Wide_Name(game_stl::WString& d,game_stl::WString& s) {
    d.Pointer=nullptr; d.Size=0;d.Capacity=0;
    std::memmove(d.Buffer,s.Buffer,16);d.Size=s.Size;d.Capacity=s.Capacity;
    s.Size=0;s.Capacity=7;s.Buffer[0]=0;
}
void Move_Narrow_Name(String& d,String& s) {
    d.Pointer=nullptr;d.Size=0;d.Capacity=0;
    std::memmove(d.Buffer,s.Buffer,16);d.Size=s.Size;d.Capacity=s.Capacity;
    s.Size=0;s.Capacity=15;s.Buffer[0]=0;
}
}
namespace leaf {
float Evaluate_Path_Threshold_UJ(void* self,void* target,I32 mode) {
    auto* e=static_cast<QueryEvaluator*>(self);
    if(!target) return (0x1.bc16d6p+59f);
    auto* state=e->Receiver->State->Owner->State;
    void* query=state->Query;
    if(!query) return (0x1.bc16d6p+59f);
    // Signatures from call sites: 140663864 leaves rdx=target, r8=mode,
    // r9=state; 140663877/883/89a/8a6 define only rcx (rdx is vtable scratch).
    if(!Slot<void*(*)(void*,void*,I32,Query48*)>(target,6)(target,target,mode,state)) return (0x1.bc16d6p+59f);
    auto* a=Slot<void*(*)(void*)>(e->Receiver,6)(e->Receiver);
    auto* b=Slot<void*(*)(void*)>(target,6)(target);
    if(a==b) return 0.0f;
    a=Slot<void*(*)(void*)>(e->Receiver,6)(e->Receiver);
    b=Slot<void*(*)(void*)>(target,6)(target);
    auto* path=Reconstruct_Path_TX(query,reinterpret_cast<U64>(b),reinterpret_cast<U64>(a));
    float threshold=0.0f;
    switch(mode) {
        case 0:case 2:case 3:case 4:case 6:threshold=(0x1.a36e2ep-14f);break;
        case 1:case 5:case 10:threshold=(0x1.bc16d6p+59f);break;
        case 7:threshold=*engine::config::Game_Constants_Field<float,0x157c>();break;
        case 8:threshold=*engine::config::Game_Constants_Field<float,0x1580>();break;
        case 9:threshold=*engine::config::Game_Constants_Field<float,0x1584>();break;
        default:break;
    }
    U32 end=1000;
    if(mode==4) end=static_cast<U32>(Pointer_Range_Count_RX(path))-2;
    if(!reimpl::original<bool(*)(void*,float,U32,U32)>(0x1406913a0)(path,threshold,0,end)) return (0x1.bc16d6p+59f);
    return reimpl::original<float(*)(void*)>(0x140691370)(path);
}
REIMPL_REPLACE(0x140663810,leaf::Evaluate_Path_Threshold_UJ);

void Draw_Full_Weight_Terrain_Edges_UJ(void* self) {
    auto* graph=static_cast<TerrainGraph*>(self);
    if(static_cast<I32>(graph->Nodes.size())==0) return;
    U32 i=0;
    do {
        auto* node=i<graph->Nodes.size()?graph->Nodes.First[i]:nullptr;
        U64 remaining=static_cast<U32>(node->Edges.size());
        if(static_cast<I32>(remaining)!=0) {
            U64 j=0;
            do {
                U32 index=j<node->Edges.size()?node->Edges.First[j].Index:0xffffffff;
                auto* other=index<graph->Nodes.size()?graph->Nodes.First[index]:nullptr;
                auto** blocks=reinterpret_cast<ThreadEpoch**>(__readgsqword(0x58));
                auto* guard=reimpl::at<I32>(0x140b3a1f0);
                if(*guard>blocks[*reimpl::at<U32>(0x140b3b9a0)]->Epoch) {
                    reimpl::call<void>(0x14076a054,guard);
                    if(*guard==-1) {
                        auto* fallback=reimpl::at<TerrainFallback>(0x140b3a1e0);
                        // The fallback is the edge's +4 subrecord, not its index.
                        fallback->Weight=1.0f;fallback->Unknown04=0;fallback->Mask=0x3fffff;fallback->Flag=0;
                        reimpl::call<I32>(0x140769ee4,reimpl::at<void>(0x1407f7fd0));
                        reimpl::call<void>(0x140769ff4,guard);
                    }
                }
                float weight=j<node->Edges.size()?node->Edges.First[j].Weight:*reimpl::at<float>(0x140b3a1e0);
                if(weight==1.0f) Draw_Terrain_Line_UD(self,reinterpret_cast<const float*>(node),reinterpret_cast<const float*>(other));
                ++j;
            } while(--remaining);
        }
        ++i;
    } while(i<static_cast<U32>(graph->Nodes.size()));
}
REIMPL_REPLACE(0x14067a5c0,leaf::Draw_Full_Weight_Terrain_Edges_UJ);

void* Move_Lobby_Record_UJ(void* self,void* source) {
    auto* d=static_cast<LobbyRecord*>(self);auto* s=static_cast<LobbyRecord*>(source);
    Move_Wide_Name(d->Name,s->Name);Move_Wide_Name(d->Password,s->Password);Move_Wide_Name(d->Description,s->Description);
    d->Value60=s->Value60;
    for(unsigned i=0;i<5;++i)d->Values68[i]=s->Values68[i];
    for(unsigned i=0;i<9;++i)d->Values90[i]=s->Values90[i];
    d->ValueB4=s->ValueB4;d->ValueB8=s->ValueB8;
    for(unsigned i=0;i<11;++i)d->FlagsBC[i]=s->FlagsBC[i];
    Move_Wide_Name(d->TextC8,s->TextC8);Move_Wide_Name(d->TextE8,s->TextE8);
    for(unsigned i=0;i<6;++i)d->Values108[i]=s->Values108[i];
    Copy_Clan_Vector_TY(d->Clans,s->Clans);d->Value138=s->Value138;
    const auto items=s->Items140;s->Items140.End=nullptr;s->Items140.Last=nullptr;s->Items140.First=nullptr;d->Items140=items;
    for(unsigned i=0;i<3;++i)d->Values158[i]=s->Values158[i];
    for(unsigned i=0;i<2;++i)d->Flags164[i]=s->Flags164[i];
    Move_Narrow_Name(d->Text168,s->Text168);Move_Narrow_Name(d->Text188,s->Text188);
    for(unsigned i=0;i<3;++i)d->Flags1a8[i]=s->Flags1a8[i];
    d->Value1ac=s->Value1ac;d->Flag1b0=s->Flag1b0;
    DynamicVector_Vector2_Copy_OV(d->Points,s->Points);
    d->Values1d0[0]=s->Values1d0[0];d->Values1d0[1]=s->Values1d0[1];return self;
}
REIMPL_REPLACE(0x14007aa00,leaf::Move_Lobby_Record_UJ);
}

#include <windows.h>
#include "game/chunk/chunk_reader.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_tn/leaf_api_tn.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_lr/leaf_api_lr.hpp"
namespace {
struct StoryLists { std::uint8_t Pad[0x360]; Vector<String> Names360,Names378; };
static_assert(offsetof(StoryLists,Names360)==0x360);
static_assert(offsetof(StoryLists,Names378)==0x378);
void Append_Name(Vector<String>& v,String& name) {
    if(v.Last==v.End) leaf::Insert_String_Copy_Reallocate_TD(&v,v.Last,&name);
    else { leaf::Copy_String_Construct(v.Last,&name); ++v.Last; }
}
struct HashEntry { HashEntry* Next; HashEntry* Prev; String Key; void* Value; };
static_assert(offsetof(HashEntry,Prev)==8);
static_assert(offsetof(HashEntry,Key)==0x10);
static_assert(offsetof(HashEntry,Value)==0x30);
struct Bucket { HashEntry* First; HashEntry* Last; };
struct HashTable { void* Vtable; U64 Unknown08; HashEntry* Head; U64 Size; Bucket* Buckets; U64 Unknown28; U64 Unknown30; U64 Mask; };
static_assert(offsetof(HashTable,Head)==0x10);
static_assert(offsetof(HashTable,Buckets)==0x20);
static_assert(offsetof(HashTable,Mask)==0x38);
struct ScopeNode { ScopeNode* Next; std::uint8_t Pad[0x28]; HashTable* Table; };
static_assert(offsetof(ScopeNode,Table)==0x30);
struct ScopeOwner { std::uint8_t Pad[0x10]; ScopeNode* Head; };
static_assert(offsetof(ScopeOwner,Head)==0x10);
struct SpeedType { std::uint8_t Pad[0x648]; float Speed; std::uint8_t Pad64c[0x2ec]; SpeedType** Alternatives; I32 Count; };
static_assert(offsetof(SpeedType,Speed)==0x648);
static_assert(offsetof(SpeedType,Alternatives)==0x938);
static_assert(offsetof(SpeedType,Count)==0x940);
struct SpeedScale { std::uint8_t Pad[0x230]; float Scale; };
struct SpeedScaleOwner { std::uint8_t Pad[0x20]; SpeedScale* Scale; };
struct SpeedObject { std::uint8_t Pad[0x2b0]; SpeedObject* Parent; SpeedScaleOwner* Scale; std::uint8_t Pad2c0[0x75]; std::int8_t Kind; };
static_assert(offsetof(SpeedScale,Scale)==0x230);
static_assert(offsetof(SpeedScaleOwner,Scale)==0x20);
static_assert(offsetof(SpeedObject,Parent)==0x2b0);
static_assert(offsetof(SpeedObject,Scale)==0x2b8);
static_assert(offsetof(SpeedObject,Kind)==0x335);
struct SpeedMultiplier { std::uint8_t Pad[0x3b0]; float Value; };
struct SpeedPlayer { std::uint8_t Pad[0x68]; SpeedMultiplier* Type; };
static_assert(offsetof(SpeedMultiplier,Value)==0x3b0);
static_assert(offsetof(SpeedPlayer,Type)==0x68);
struct TargetSource { std::uint8_t Pad[0xf0]; void* Target; };
static_assert(offsetof(TargetSource,Target)==0xf0);
struct SpeedEvaluator { std::uint8_t Pad[0x68]; SpeedObject* Object; std::uint8_t Pad70[0x18]; SpeedType* Type; U64 Unknown90; void* Target; TargetSource* Context; std::uint8_t Pada8[0x34]; float Result; };
static_assert(offsetof(SpeedEvaluator,Object)==0x68);
static_assert(offsetof(SpeedEvaluator,Type)==0x88);
static_assert(offsetof(SpeedEvaluator,Target)==0x98);
static_assert(offsetof(SpeedEvaluator,Context)==0xa0);
static_assert(offsetof(SpeedEvaluator,Result)==0xdc);
struct QwordDwordVectors { Vector<U64> Qwords; Vector<U32> Dwords; };
static_assert(offsetof(QwordDwordVectors,Dwords)==0x18);
struct ChatMessage { U32 Kind; std::uint8_t Pad04[4]; String Text; U64 Data; };
static_assert(offsetof(ChatMessage,Text)==8);
static_assert(offsetof(ChatMessage,Data)==0x28);
#pragma pack(push,1)
struct ChatPacket { std::uint8_t Version; U32 Kind; U64 Data; U32 Length; char Text[1]; };
#pragma pack(pop)
static_assert(offsetof(ChatPacket,Kind)==1);
static_assert(offsetof(ChatPacket,Data)==5);
static_assert(offsetof(ChatPacket,Length)==0xd);
static_assert(offsetof(ChatPacket,Text)==0x11);
void Invalid_Copy_Argument() {
    *reimpl::original<unsigned long*(*)()>(0x140780a40)()=22;
    reimpl::call<void>(0x1407711ac);
}
struct EnvironmentRecord { std::uint8_t Storage[0x198]; };
static_assert(sizeof(EnvironmentRecord)==0x198);
struct EnvironmentVector { void* Vtable; EnvironmentRecord* Data; I32 Count; U32 Flags; };
static_assert(offsetof(EnvironmentVector,Data)==8);
static_assert(offsetof(EnvironmentVector,Count)==0x10);
static_assert(offsetof(EnvironmentVector,Flags)==0x14);
I32 Capacity(U32 flags) { return static_cast<I32>(flags<<1)>>1; }
EnvironmentRecord* New_Environments(U64 count) {
    const U64 bytes=count>(~U64{0}-8)/0x198?~U64{0}:count*0x198+8;
    auto* raw=static_cast<U64*>(reimpl::call<void*>(0x140769c9c,bytes));
    if(!raw) return nullptr;
    *raw=count;auto* data=reinterpret_cast<EnvironmentRecord*>(raw+1);
    U64 i=0;do { leaf::Construct_Environment_QJ(data+i);++i; } while(i<count);
    return data;
}
}
namespace leaf {
std::uint32_t Load_Story_Name_Lists_UJ(void* self,void* input) {
    auto* o=static_cast<StoryLists*>(self);auto* reader=static_cast<ChunkReaderClass*>(input);
    U32 result=1;Resize_Strings_UA(&o->Names378,0);Resize_Strings_UA(&o->Names360,0);
    String name;name.Pointer=nullptr;game_stl::Construct_Empty(&name);
    while(reader->Open_Chunk()) {
        U32 id=reader->Cur_Chunk_Id();
        if(id==0x19) result&=static_cast<std::uint8_t>(Load_Story_Fields_TN(self,input));
        else if(id==0x1a) {
            while(reader->Open_Micro_Chunk()) {
                U32 micro=reader->Cur_Micro_Chunk_Id();
                if(micro==0x25 || micro==0x28) {
                    result&=static_cast<U32>(reader->Read_String(reinterpret_cast<std::string*>(&name),nullptr));
                    Append_Name(micro==0x25?o->Names378:o->Names360,name);
                }
                reader->Close_Micro_Chunk();
            }
        }
        reader->Close_Chunk();
    }
    game_stl::Tidy(&name);return result;
}
REIMPL_REPLACE(0x14045a680,leaf::Load_Story_Name_Lists_UJ);

void* Find_Scoped_Value_UJ(void* self,const void* key) {
    auto* o=static_cast<ScopeOwner*>(self);
    for(auto* scope=o->Head->Next;scope!=o->Head;scope=scope->Next) {
        auto* table=scope->Table;
        auto* text=static_cast<const String*>(Uppercase_Thread_String_UB(key));
        const auto hash=Name_Hash_Schrage(reinterpret_cast<std::uint64_t>(&table->Unknown08),reinterpret_cast<const std::string*>(text));
        auto bucket=table->Buckets[hash&table->Mask];auto* found=table->Head;
        for(auto* node=bucket.Last;node!=table->Head;) {
            const int cmp=std::memcmp(text->c_str(),node->Key.c_str(),std::min(text->Size,node->Key.Size));
            if(cmp>0 || (cmp==0 && text->Size>=node->Key.Size)) {
                const int back=std::memcmp(node->Key.c_str(),text->c_str(),std::min(text->Size,node->Key.Size));
                if(back>0 || (back==0 && node->Key.Size>=text->Size)) { if(node) found=node; }
                break;
            }
            if(node==bucket.First) break;
            node=node->Prev;
        }
        if(found!=table->Head && found->Value) return found->Value;
    }
    return nullptr;
}
REIMPL_REPLACE(0x1405e5e20,leaf::Find_Scoped_Value_UJ);

bool Compute_Path_Travel_Time_UJ(void* self) {
    auto* e=static_cast<SpeedEvaluator*>(self);
    if(!e->Target || !e->Object) return false;
    auto* object=e->Object;while(object->Parent) object=object->Parent;
    if(object->Kind==-1) return false;
    auto* type=e->Type;
    if(type->Count>0 && type->Alternatives[1]) type=type->Alternatives[1];
    float speed=type->Speed;
    auto* player=reimpl::original<SpeedPlayer*(*)(void*)>(0x1405f7020)(e->Context->Target);
    speed=speed*player->Type->Value;
    speed=speed*static_cast<float>(*engine::simulation::Synchronizer_Field<I32,0x20>());
    speed=speed*e->Object->Scale->Scale->Scale;
    if(0.0f>=speed) return false;
    auto* target=static_cast<Query28*>(Get_Target_Child_Value_UB(e->Context->Target));
    void* query=target->Owner->State->Query;
    auto* path=Reconstruct_Path_TX(query,reinterpret_cast<U64>(object),reinterpret_cast<U64>(e->Target));
    QwordDwordVectors copy;
    reimpl::original<void*(*)(void*,const void*)>(0x1406479e0)(&copy,path);
    e->Result=reimpl::original<float(*)(void*)>(0x140691370)(&copy)/speed;
    if(copy.Dwords.First) game_stl::Free_Storage(&copy.Dwords);
    if(copy.Qwords.First) game_stl::Deallocate_Bytes(copy.Qwords.First,static_cast<U64>(copy.Qwords.End-copy.Qwords.First)*8);
    return true;
}
REIMPL_REPLACE(0x140648e80,leaf::Compute_Path_Travel_Time_UJ);

void Encode_Steam_Chat_Message_UJ(void* self,void* output) {
    auto* message=static_cast<ChatMessage*>(self);auto* v=static_cast<Vector<std::uint8_t>*>(output);
    Debug_Printf("%s -- Type: %d, Data: %lld, Text: %s\012","SimpleSteamChatMessageClass::Encode",message->Kind,message->Data,message->Text.c_str());
    Resize_Zero_Bytes_UC(output,0x80);
    auto* packet=reinterpret_cast<ChatPacket*>(v->First);
    packet->Version=0;
    if(reinterpret_cast<UP>(&packet->Kind)==0) Invalid_Copy_Argument();else packet->Kind=message->Kind;
    if(reinterpret_cast<UP>(&packet->Data)==0) Invalid_Copy_Argument();
    else if(reinterpret_cast<UP>(&message->Data)==0) {
        std::memset(&packet->Data,0,0x7b);Invalid_Copy_Argument();
    } else packet->Data=message->Data;
    const U32 length=static_cast<U32>(message->Text.Size);
    if(reinterpret_cast<UP>(&packet->Length)==0) Invalid_Copy_Argument();else packet->Length=length;
    Resize_Zero_Bytes_UC(output,static_cast<U64>(length)+0x12);
    packet=reinterpret_cast<ChatPacket*>(v->First);
    const U32 bytes=length+1;
    if(bytes) {
        if(reinterpret_cast<UP>(packet->Text)!=0) {
            const auto* text=message->Text.c_str();
            if(text) { std::memmove(packet->Text,text,bytes);return; }
            std::memset(packet->Text,0,bytes);
        }
        Invalid_Copy_Argument();
    }
}
REIMPL_REPLACE(0x14006c650,leaf::Encode_Steam_Chat_Message_UJ);

void Capture_Screenshot_UJ() {
    SYSTEMTIME time;
    (*reimpl::at<void(WINAPI*)(LPSYSTEMTIME)>(reimpl::Import::KERNEL32_GetLocalTime))(&time);
    char date[64],clock[64],filename[272];
    Format_Narrow_Unbounded_Flagged_IY(date,"%d%.2d%.2d",static_cast<U32>(time.wYear),static_cast<U32>(time.wMonth),static_cast<U32>(time.wDay));
    Format_Narrow_Unbounded_Flagged_IY(clock,"%.2d%.2d%.2d%.2d",static_cast<U32>(time.wHour),static_cast<U32>(time.wMinute),static_cast<U32>(time.wSecond),static_cast<U32>(time.wMilliseconds/10));
    Format_Narrow_Unbounded_Flagged_IY(filename,"%s_%s_%s.tga",reimpl::at<char>(0x1408034ec),date,clock);
    String base;base.Pointer=nullptr;game_stl::Construct_Empty(&base);Assign_String_TA(&base,filename,std::strlen(filename));
    String folder;auto* built=static_cast<String*>(Build_User_Data_Path_UA(&folder,reimpl::at<char>(0x140803500)));
    const U64 length=built->Size;
    if(built->Capacity-length<1) built=static_cast<String*>(Grow_String_Append_SW(built,1,0,"\\",1));
    else { built->Size=length+1;auto* text=const_cast<char*>(built->c_str());text[length]='\\';text[length+1]=0; }
    String path=*built;game_stl::Construct_Empty(built);
    String full;
    // 1400667ad loads an uninitialized home byte into the unused ABI position.
    Concatenate_Moved_Strings_SV(&full,0,&path,&base);
    game_stl::Tidy(&path);game_stl::Tidy(&folder);game_stl::Tidy(&base);
    auto* directory=static_cast<String*>(Build_User_Data_Path_UA(&path,reimpl::at<char>(0x140803500)));
    Create_Path_All_PB(directory->c_str());game_stl::Tidy(&path);
    Debug_Printf("Writing screen shot file: %s\012",full.c_str());
    Save_Back_Buffer_SA(&full);game_stl::Tidy(&full);
}
REIMPL_REPLACE(0x140066670,leaf::Capture_Screenshot_UJ);

void Resize_Environment_Vector_UJ(void* self,U32 count,std::uint8_t setCount,std::uint8_t preserve) {
    engine::graphics::Resize_Environment_Vector(self,count,setCount,preserve);
}
REIMPL_REPLACE(0x140275520,leaf::Resize_Environment_Vector_UJ);
}

#include "game/leaf/leaf_pi/leaf_api_pi.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_tq/leaf_api_tq.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
namespace {
struct FormationPair { void* Destination; void* Source; };
static_assert(sizeof(FormationPair)==16);
static_assert(offsetof(FormationPair,Source)==8);
struct FormationOwner { void* Vtable; U64 Unknown08; Vector<void*> Formations; };
static_assert(offsetof(FormationOwner,Formations)==0x10);
// Shared capacity survives each merge pass; both pair elements are borrowed.
struct Formation_Merge_Scratch_UJ {
    Vector<FormationPair> Pairs{};
    void Release() { if (Pairs.First) game_stl::Free_Storage(&Pairs); }
    ~Formation_Merge_Scratch_UJ() { Release(); }
};
Formation_Merge_Scratch_UJ& Formation_Merge_Storage_UJ() {
    static Formation_Merge_Scratch_UJ storage;
    return storage;
}
void Release_Formation_Merge_Scratch_UJ() { Formation_Merge_Storage_UJ().Release(); }
REIMPL_REPLACE(0x1407f5900, Release_Formation_Merge_Scratch_UJ);
struct DynamicObjects { void* Vtable; void** Data; I32 Count; U32 Flags; };
static_assert(offsetof(DynamicObjects,Data)==8);
static_assert(offsetof(DynamicObjects,Count)==0x10);
static_assert(offsetof(DynamicObjects,Flags)==0x14);
struct EvaluatorContext50 { std::uint8_t Pad[0x50]; void* Value; };
static_assert(offsetof(EvaluatorContext50,Value)==0x50);
struct EvaluatorContext { std::uint8_t Pad[0x58]; EvaluatorContext50* State; };
static_assert(offsetof(EvaluatorContext,State)==0x58);
struct Evaluator98 { void* Vtable; std::uint8_t Pad[0x90]; void* Object; };
static_assert(offsetof(Evaluator98,Object)==0x98);
struct MatchObject { std::uint8_t Pad[0x58]; I32 Player; std::uint8_t Pad5c[0x344]; std::uint8_t Flags; };
static_assert(offsetof(MatchObject,Player)==0x58);
static_assert(offsetof(MatchObject,Flags)==0x3a0);
struct PlayerName { std::uint8_t Pad[0x68]; String* Name; };
static_assert(offsetof(PlayerName,Name)==0x68);
struct OwnerID4c { std::uint8_t Pad[0x4c]; I32 ID; };
static_assert(offsetof(OwnerID4c,ID)==0x4c);
struct OwnerManager { std::uint8_t Pad[0x18]; void* Manager; };
static_assert(offsetof(OwnerManager,Manager)==0x18);
struct IntrusiveLink { U64 Unknown00; IntrusiveLink* Next; U64 Unknown10; void* ObjectMember; };
static_assert(offsetof(IntrusiveLink,Next)==8);
static_assert(offsetof(IntrusiveLink,ObjectMember)==0x18);
struct IntrusiveList { void* Vtable; IntrusiveLink Sentinel; };
static_assert(offsetof(IntrusiveList,Sentinel)==8);
struct AttachedObject { void* Vtable; std::uint8_t Pad[0x330]; std::int8_t Kind; };
static_assert(offsetof(AttachedObject,Kind)==0x338);
struct CategoryType { std::uint8_t Pad[0xf8]; String Name; std::uint8_t Pad118[0x1530]; U64 Categories; };
static_assert(offsetof(CategoryType,Name)==0xf8);
static_assert(offsetof(CategoryType,Categories)==0x1648);
struct CategoryObject { void* Vtable; std::uint8_t Pad08[0x290]; CategoryType* Type; std::uint8_t Pad2a0[0x97]; std::int8_t Kind; };
static_assert(offsetof(CategoryObject,Type)==0x298);
static_assert(offsetof(CategoryObject,Kind)==0x337);
void Clear_String_Elements(Vector<String>& v) {
    if(v.size()!=0) { auto* first=v.First;auto* end=v.Last;for(auto* p=first;p!=end;++p)game_stl::Tidy(p);v.Last=first; }
}
bool Same_String(const String& a,const String& b) { return a.Size==b.Size && std::memcmp(a.c_str(),b.c_str(),a.Size)==0; }
}
namespace leaf {
void Merge_Compatible_Formations_UJ(void* self,void* other) {
    auto& pairs=Formation_Merge_Storage_UJ().Pairs;
    if(pairs.size()!=0) pairs.Last=pairs.First;
    auto* a=static_cast<FormationOwner*>(self);auto* b=static_cast<FormationOwner*>(other);
    for(I32 i=0;i<static_cast<I32>(a->Formations.size());++i) {
        void* destination=a->Formations.First[i];
        for(I32 j=0;j<static_cast<I32>(b->Formations.size());++j) {
            void* source=b->Formations.First[j];I32 k=0;const auto count=static_cast<I32>(pairs.size());
            while(k<count && pairs.First[k].Source!=source)++k;
            if(k==count && Compatible_Path_Groups_PI(destination,source)) {
                FormationPair pair{destination,source};
                if(pairs.Last==pairs.End) Insert_Quad_Vector_TB(&pairs,pairs.Last,&pair);else *pairs.Last++=pair;
            }
        }
    }
    for(I32 i=0;i<static_cast<I32>(pairs.size());++i) {
        const auto pair=pairs.First[i];
        for(I32 j=0;j<static_cast<I32>(foundation::Formation_Member_Count(pair.Source));++j) {
            auto fn=Slot<void(*)(void*,void*,std::uint8_t)>(self,3);
            void* object=reimpl::original<void*(*)(void*,U32)>(0x14041b450)(pair.Source,static_cast<U32>(j));
            // Signature from call site 1405d6aa7: slot 3, rcx=self,
            // rdx=object and r8b=1; all other volatile registers are undefined.
            fn(self,object,1);
        }
        Merge_Formation_UE(pair.Destination,pair.Source,1);
    }
}
REIMPL_REPLACE(0x1405d68c0,leaf::Merge_Compatible_Formations_UJ);

bool Evaluate_Matching_Object_Name_UJ(void* self,void* context,double* result) {
    auto* e=static_cast<Evaluator98*>(self);
    if(!e->Object) return false;
    auto* objects=static_cast<DynamicObjects*>(::statics::Field_Subobject_Or_Null<0xb8, 0xd8>(e->Object));
    if(!objects) return false;
    if(objects->Count!=0) {
        
        auto& names=engine::ai::Perception_Name_Scratch(0x140b3ab40);Clear_String_Elements(names);
        Gather_Script_Strings_TX(context,*engine::ai::Perception_Token_Field<I32,0x140a43dec>(),&names);
        void* state=static_cast<EvaluatorContext*>(context)->State->Value;
        for(I32 i=0;i<objects->Count;++i) {
            auto* object=static_cast<MatchObject*>(objects->Data[i]);
            if(object->Flags&2) continue;
            // Signature from call site 1406d9a8f: evaluator slot 11,
            // rcx=self, rdx=object, r8=context value; AL tested.
            if(!Slot<bool(*)(void*,void*,void*)>(self,11)(self,object,state)) continue;
            if(names.size()==0) { *result=1.0;return true; }
            U32 j=0;
            while(static_cast<U64>(j)<names.size()) {
                object=static_cast<MatchObject*>(objects->Data[i]);
                auto* player=static_cast<PlayerName*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),object->Player));
                auto* first=names.First;
                if(Same_String(first[j],*player->Name)) { *result=1.0;return true; }
                ++j;
                // The original compares against the saved begin pointer after memcmp.
                if(static_cast<U64>(j)>=static_cast<U64>(names.Last-first)) break;
            }
        }
    }
    *result=0.0;return true;
}
REIMPL_REPLACE(0x1406d9930,leaf::Evaluate_Matching_Object_Name_UJ);

bool Evaluate_Required_Unit_Types_UJ(void* self,void* context,double* result) {
    auto* e=static_cast<Evaluator98*>(self);if(!e->Object) return false;
    
    auto& names=engine::ai::Perception_Name_Scratch(0x140b3a0d0);Clear_String_Elements(names);
    Gather_Script_Strings_TX(context,*engine::ai::Perception_Token_Field<I32,0x140a43c68>(),&names);
    if(names.First==names.Last) return false;
    
    auto& types=engine::ai::Required_Unit_Types_Scratch();if(types.size()!=0)types.Last=types.First;
    U32 i=0;while(static_cast<U64>(i)<names.size()) {
        void* type=Find_Name_Record_String_BX(foundation::Type_Directory_Field<void,0x0>(),reinterpret_cast<const std::string*>(names.First+i));
        if(types.Last==types.End) reimpl::original<void*(*)(void*,void*,const void*)>(0x140045580)(&types,types.Last,&type);
        else *types.Last++=type;
        ++i;
    }
    U32 remaining=1;Lookup_Lua_Dword_NL(context,*engine::ai::Perception_Token_Field<U32,0x140a43df4>(),&remaining);
    U64 number=0;Lookup_Lua_Number_Bits_NL(context,*engine::ai::Perception_Token_Field<U32,0x140a43df8>(),&number);double value;std::memcpy(&value,&number,8);
    *result=0.0;const bool skipAttached=value>0.0;
    auto* manager=*engine::modes::Manager_Field<OwnerManager*,0x38>();
    auto* list=static_cast<IntrusiveList*>(Record72_At_Index_Entry(manager->Manager,static_cast<OwnerID4c*>(e->Object)->ID));
    for(auto* link=list->Sentinel.Next;link!=&list->Sentinel;link=link->Next) {
        if(static_cast<I32>(remaining)<1) { *result=1.0;return true; }
        auto* object=link->ObjectMember?reinterpret_cast<AttachedObject*>(static_cast<std::uint8_t*>(link->ObjectMember)-0x18):nullptr;
        if(!object) continue;
        for(U32 j=0;static_cast<U64>(j)<types.size();++j) {
            auto* first=types.First;
            auto* type=GameObject_Get_Effective_Type_OV(object);
            if(first[j]==type) { --remaining;break; }
        }
        if(!skipAttached && object->Kind!=-1) {
            // Signature from call site 140668fd1: GameObject slot 2,
            // rcx=object, edx=6; full RAX is the behavior pointer.
            auto* behavior=Slot<void*(*)(void*,U32)>(object,2)(object,6);
            if(behavior) for(U32 j=0;static_cast<U64>(j)<types.size();++j)
                remaining-=static_cast<U32>(reimpl::original<I32(*)(void*,void*,void*)>(0x140401ac0)(behavior,object,types.First[j]));
        }
    }
    *result=static_cast<I32>(remaining)>0?0.0:1.0;return true;
}
REIMPL_REPLACE(0x140668cd0,leaf::Evaluate_Required_Unit_Types_UJ);

bool Evaluate_Contained_Category_Mask_UJ(void* self,void* context,double* result) {
    auto* e=static_cast<Evaluator98*>(self);if(!e->Object)return false;
    
    auto& names=engine::ai::Perception_Name_Scratch(0x140b3ab60);Clear_String_Elements(names);
    Gather_Script_Strings_TX(context,*engine::ai::Perception_Token_Field<I32,0x140a43c68>(),&names);
    
    auto& categories=engine::ai::Perception_Category_Scratch();if(categories.size()!=0)categories.Last=categories.First;
    Collect_Void_Pointers_TQ(context,*engine::ai::Perception_Token_Field<U32,0x140a43c60>(),&categories);
    if(names.size()==0 && categories.size()==0)return false;
    void* state=static_cast<EvaluatorContext*>(context)->State->Value;
    auto* objects=static_cast<DynamicObjects*>(::statics::Field_Subobject_Or_Null<0xb8, 0xc0>(e->Object));
    U32 mask=0;
    for(I32 i=0;i<objects->Count;++i) {
        // Signature from call site 1406da402: evaluator slot 11, rcx=self,
        // rdx=object and r8=context value, AL tested.
        if(!Slot<bool(*)(void*,void*,void*)>(self,11)(self,objects->Data[i],state))continue;
        DynamicObjects contained{};engine::modes::Install_Vector_Table(&contained,engine::modes::Vector_Kind::Object_Pointers);
        Append_Contained_Objects_CF(objects->Data[i],&contained,1);
        for(I32 j=0;j<contained.Count;++j) {
            auto* object=static_cast<CategoryObject*>(contained.Data[j]);
            if(object->Kind==-1) {
                const U64 nameCount=names.size();U32 bit=1;
                for(U32 k=0;static_cast<U64>(k)<nameCount;++k) {
                    if(Same_String(object->Type->Name,names.First[k])) {mask|=bit;break;}
                    bit=(bit<<1)|(bit>>31);
                }
                const U64 categoryCount=categories.size();
                for(U32 k=0;static_cast<U64>(k)<categoryCount;++k) {
                    const U64 category=categories.First[k];
                    if(!category || (object->Type->Categories&category))mask|=U32{1}<<((k+static_cast<U32>(nameCount))&31);
                }
            } else {
                auto* members=static_cast<DynamicObjects*>(static_cast<void*>(::gameobject::Get_Transport_Objects(reinterpret_cast<GameObjectClass*>(object))));
                const U64 nameCount=names.size(),categoryCount=categories.size();
                for(std::int64_t k=0;k<members->Count;++k) {
                    auto* member=static_cast<CategoryObject*>(members->Data[k]);U32 bit=1;
                    for(U32 n=0;static_cast<U64>(n)<nameCount;++n) {
                        if(Same_String(member->Type->Name,names.First[n])) {mask|=bit;break;}
                        bit=(bit<<1)|(bit>>31);
                    }
                    for(U32 n=0;static_cast<U64>(n)<categoryCount;++n) {
                        const U64 category=categories.First[n];
                        if(!category || (static_cast<CategoryObject*>(members->Data[k])->Type->Categories&category))mask|=U32{1}<<((n+static_cast<U32>(nameCount))&31);
                    }
                }
            }
        }
        engine::modes::Install_Vector_Table(&contained,engine::modes::Vector_Kind::Object_Pointers);
        if(contained.Data) {
            if(contained.Flags&0x80000000) {
                auto heap=::GetProcessHeap();
                ::HeapFree(heap,0,contained.Data);
            } else game_stl::Game_Delete(contained.Data,0);
        }
    }
    *result=static_cast<double>(mask);return true;
}
REIMPL_REPLACE(0x1406da230,leaf::Evaluate_Contained_Category_Mask_UJ);
}

#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
namespace {
struct GridMemberObject {
 void* Vtable; std::uint8_t Pad08[0x10]; U64 Membership[4]; U64 Signal;
 std::uint8_t Pad40[0x18]; I32 Player; std::uint8_t Pad5c[0x23c]; CategoryType* Type;
 std::uint8_t Pad2a0[0x97]; std::int8_t Kind;
};
static_assert(offsetof(GridMemberObject,Membership)==0x18);
static_assert(offsetof(GridMemberObject,Signal)==0x38);
static_assert(offsetof(GridMemberObject,Player)==0x58);
static_assert(offsetof(GridMemberObject,Type)==0x298);
static_assert(offsetof(GridMemberObject,Kind)==0x337);
struct GridEntry {
 U64 Header[2]; void* Object; I32 Index; U32 Scalar; U32 Pair[2]; U32 Triple[3]; U32 Unknown34; U32 State; U32 Unknown3c;
 U32* Scalars; U64 Unknown48[2]; U32 (*Pairs)[2]; U64 Unknown60[2]; U32 (*Triples)[3]; U64 Unknown78[5]; U32* States;
};
static_assert(offsetof(GridEntry,Object)==0x10);
static_assert(offsetof(GridEntry,Index)==0x18);
static_assert(offsetof(GridEntry,Scalar)==0x1c);
static_assert(offsetof(GridEntry,Pair)==0x20);
static_assert(offsetof(GridEntry,Triple)==0x28);
static_assert(offsetof(GridEntry,State)==0x38);
static_assert(offsetof(GridEntry,Scalars)==0x40);
static_assert(offsetof(GridEntry,Pairs)==0x58);
static_assert(offsetof(GridEntry,Triples)==0x70);
static_assert(offsetof(GridEntry,States)==0xa0);
struct ComponentInfo { std::uint8_t Pad[0x48]; U32 Kind; std::uint8_t Enabled; };
static_assert(offsetof(ComponentInfo,Kind)==0x48);
static_assert(offsetof(ComponentInfo,Enabled)==0x4c);
struct GridComponent { std::uint8_t Pad[0x20]; ComponentInfo* Info; };
static_assert(offsetof(GridComponent,Info)==0x20);
struct GridCategory { std::uint8_t Pad[0xc8]; U64 Mask; };
static_assert(offsetof(GridCategory,Mask)==0xc8);
struct GridPlayer { std::uint8_t Pad[0x48]; I32 Index; };
static_assert(offsetof(GridPlayer,Index)==0x48);
}
namespace leaf {

}

namespace {
struct AbilityEntry { std::uint8_t Pad[0x2b]; std::uint8_t Enabled; std::uint8_t Tail[4]; };
static_assert(offsetof(AbilityEntry,Enabled)==0x2b);
static_assert(sizeof(AbilityEntry)==0x30);
}
namespace leaf {
void* Make_Ability_Description_Key_UJ(void* self,void* output,U32 ability) {
 auto* out=static_cast<String*>(output);
 if(ability>76 || !static_cast<AbilityEntry*>(self)[ability].Enabled) {
  out->Pointer=nullptr;out->Size=0;out->Capacity=15;return output;
 }
 auto* prefix=static_cast<char*>(game_stl::Game_New(32));
 std::memcpy(prefix,"TEXT_TOOLTIP_ABILITY_\000",22);
 String suffix;std::memcpy(suffix.Buffer,"_DESCRIPTION\000",13);suffix.Size=12;suffix.Capacity=15;
 String name;
 void* manager=*(&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Unit_Ability));
 // Signature from call site 14043f0b9: rcx manager, rdx output,
 // r8d ability; remaining argument registers volatile after allocation.
 Slot<void(*)(void*,String*,U32)>(manager,5)(manager,&name,ability);
 if(!name.Size) { *out=name;game_stl::Construct_Empty(&name);game_stl::Game_Delete(prefix,32);return output; }
 if(name.Size>0x7fffffffffffffeaULL)Throw_Vector_Too_Long_RW();
 String combined{};combined.Size=name.Size+21;
 combined.Capacity=std::min<U64>(combined.Size|15,0x7fffffffffffffffULL);
 combined.Capacity=std::max<U64>(combined.Capacity,22);
 combined.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(combined.Capacity+1));
 std::memcpy(combined.Pointer,prefix,21);std::memmove(combined.Pointer+21,name.c_str(),name.Size);combined.Pointer[combined.Size]=0;
 Concatenate_And_Move_String_TY(output,&combined,&suffix);
 game_stl::Tidy(&combined);game_stl::Tidy(&name);game_stl::Tidy(&suffix);game_stl::Game_Delete(prefix,32);return output;
}
REIMPL_REPLACE(0x14043eff0,leaf::Make_Ability_Description_Key_UJ);
}
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
namespace {
struct LobbyPeer {
 std::uint8_t Pad[0x90]; std::int8_t Side;std::uint8_t Pad91[3];std::int8_t Team;std::uint8_t Pad95[3];std::int8_t Color;std::uint8_t Pad99[3];U32 ID;
 std::int8_t Status;std::uint8_t Pada1[0xb7];std::int8_t Flag;std::uint8_t Pad159[0x7f];
};
static_assert(sizeof(LobbyPeer)==0x1d8);
static_assert(offsetof(LobbyPeer,Side)==0x90);
static_assert(offsetof(LobbyPeer,Team)==0x94);
static_assert(offsetof(LobbyPeer,Color)==0x98);
static_assert(offsetof(LobbyPeer,ID)==0x9c);
static_assert(offsetof(LobbyPeer,Status)==0xa0);
static_assert(offsetof(LobbyPeer,Flag)==0x158);
struct LobbyBroadcast {
 game_stl::WString Name;I32 Side,Team,Color,Status;U32 Mode;U32 Unknown34;
 game_stl::WString GameName,Map,Password,Description;U32 Settings[3];std::uint8_t Locked;
 std::uint8_t Padc5[0x23];LobbyPeer* Peers;I32 PeerCount;std::uint8_t Padf4[0x34];U32 LastUpdate;
 std::uint8_t Pad12c[0x25];std::uint8_t Flag;std::uint8_t Pad152[0xc6];U32 Sequence,ID,Options;
 std::uint8_t Pad224[4];std::uint8_t ExtraFlag;std::uint8_t Pad229[0xf];float (*Points)[2];I32 PointCount;U32 Unknown244;float Position[2];
};
static_assert(offsetof(LobbyBroadcast,Name)==0x0);
static_assert(offsetof(LobbyBroadcast,Side)==0x20);
static_assert(offsetof(LobbyBroadcast,Team)==0x24);
static_assert(offsetof(LobbyBroadcast,Color)==0x28);
static_assert(offsetof(LobbyBroadcast,Status)==0x2c);
static_assert(offsetof(LobbyBroadcast,Mode)==0x30);
static_assert(offsetof(LobbyBroadcast,GameName)==0x38);
static_assert(offsetof(LobbyBroadcast,Map)==0x58);
static_assert(offsetof(LobbyBroadcast,Password)==0x78);
static_assert(offsetof(LobbyBroadcast,Description)==0x98);
static_assert(offsetof(LobbyBroadcast,Settings)==0xb8);
static_assert(offsetof(LobbyBroadcast,Locked)==0xc4);
static_assert(offsetof(LobbyBroadcast,Peers)==0xe8);
static_assert(offsetof(LobbyBroadcast,PeerCount)==0xf0);
static_assert(offsetof(LobbyBroadcast,LastUpdate)==0x128);
static_assert(offsetof(LobbyBroadcast,Flag)==0x151);
static_assert(offsetof(LobbyBroadcast,Sequence)==0x218);
static_assert(offsetof(LobbyBroadcast,ID)==0x21c);
static_assert(offsetof(LobbyBroadcast,Options)==0x220);
static_assert(offsetof(LobbyBroadcast,ExtraFlag)==0x228);
static_assert(offsetof(LobbyBroadcast,Points)==0x238);
static_assert(offsetof(LobbyBroadcast,PointCount)==0x240);
static_assert(offsetof(LobbyBroadcast,Position)==0x248);
struct PacketHeader { void* Vtable;std::uint8_t Pad[0x70];U32 Active;U32 Unknown7c;U32 Sequence; };
static_assert(offsetof(PacketHeader,Active)==0x78);
static_assert(offsetof(PacketHeader,Sequence)==0x80);
void Write_Bits(void* packet,U32 value,I32 bits) { reimpl::original<bool(*)(void*,U32,I32)>(0x1402046f0)(packet,value,bits); }
}
namespace leaf {
void Broadcast_Lobby_Record_UJ(void* self,U32 update) {
 void* sender=net::Primary_Handler_As<void>();if(!sender)return;
 auto* state=static_cast<LobbyBroadcast*>(self);
 auto prepare=[&](void* packet) {
  // Signature from call sites 140333717 / 14033395f: rcx packet;
  // rdx is the vtable scratch, other argument registers volatile.
  Slot<void(*)(void*)>(packet,0)(packet);
  auto* header=static_cast<PacketHeader*>(packet);header->Active=1;header->Sequence=state->Sequence++;
  net::Write_Packet_Filter(net::Packet_Filter(net::PacketFilterId::Kind4),packet);
  Write_Bits(packet,state->ID,32);
 };
 void* packet=Acquire_Packet_PO(net::Primary_Packet_Pool(),0);
 if(packet) {
  prepare(packet);Write_Bits(packet,1,8);Write_Bits(packet,static_cast<std::uint8_t>(state->Mode),8);
  Write_Bits(packet,static_cast<I32>(static_cast<std::int8_t>(state->Side)),8);
  Write_Bits(packet,static_cast<I32>(static_cast<std::int8_t>(state->Team)),8);
  Write_Bits(packet,static_cast<I32>(static_cast<std::int8_t>(state->Color)),8);
  Write_Bits(packet,0,1);Write_Bits(packet,static_cast<I32>(static_cast<std::int8_t>(state->Status)),8);
  Write_Bits(packet,state->Locked,1);
  Write_Wide_Text_TX(packet,&state->Name);Write_Wide_Text_TX(packet,&state->GameName);Write_Wide_Text_TX(packet,&state->Map);Write_Wide_Text_TX(packet,&state->Password);
  Write_Bits(packet,state->ExtraFlag,1);Write_Wide_Text_TX(packet,&state->Description);
  Write_Bits(packet,state->Options,32);Write_Bits(packet,state->PointCount,32);
  for(I32 i=0;i<state->PointCount;++i) {Write_Quantized_Field(packet,state->Points[i][0],1);Write_Quantized_Field(packet,state->Points[i][1],2);}
  Write_Quantized_Field(packet,state->Position[0],1);Write_Quantized_Field(packet,state->Position[1],2);
  Write_Bits(packet,state->Settings[0],32);Write_Bits(packet,state->Settings[1],32);Write_Bits(packet,state->Settings[2],32);Write_Bits(packet,state->Flag,1);
  Broadcast_And_Remove_Packet_TC(self,packet,sender);state->LastUpdate=update;
 }
 if(state->Mode==1 && (packet=Acquire_Packet_PO(net::Primary_Packet_Pool(),0))) {
  prepare(packet);Write_Bits(packet,11,8);Write_Wide_Text_TX(packet,&state->GameName);Write_Bits(packet,state->PeerCount,32);
  for(I32 i=0;i<state->PeerCount;++i) {
   const auto* peer=state->Peers+i;Write_Bits(packet,peer->ID,32);
   Write_Bits(packet,peer->Side,8);Write_Bits(packet,peer->Team,8);Write_Bits(packet,peer->Color,8);Write_Bits(packet,peer->Status,8);Write_Bits(packet,peer->Flag,8);
  }
  Broadcast_And_Remove_Packet_TC(self,packet,sender);
 }
}
REIMPL_REPLACE(0x1403336c0,leaf::Broadcast_Lobby_Record_UJ);
}

#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
namespace {
struct StoryEnumNode { StoryEnumNode *Left,*Parent,*Right;std::uint8_t Color,Nil;std::uint8_t Pad[2];U32 Key,Value; };
static_assert(offsetof(StoryEnumNode,Left)==0);
static_assert(offsetof(StoryEnumNode,Parent)==8);
static_assert(offsetof(StoryEnumNode,Right)==16);
static_assert(offsetof(StoryEnumNode,Nil)==0x19);
static_assert(offsetof(StoryEnumNode,Key)==0x1c);
static_assert(offsetof(StoryEnumNode,Value)==0x20);
struct DynamicDwords { void* Vtable;U32* Data;I32 Count;U32 Flags; };
static_assert(offsetof(DynamicDwords,Data)==8);
static_assert(offsetof(DynamicDwords,Count)==0x10);
static_assert(offsetof(DynamicDwords,Flags)==0x14);
struct StoryParameterEvent { std::uint8_t Pad[0x18];String Name;std::uint8_t Pad38[0x32c];I32 Count;U32 Enum,Mode;DynamicDwords Enums;Vector<String> Planets; };
static_assert(offsetof(StoryParameterEvent,Name)==0x18);
static_assert(offsetof(StoryParameterEvent,Count)==0x364);
static_assert(offsetof(StoryParameterEvent,Enum)==0x368);
static_assert(offsetof(StoryParameterEvent,Mode)==0x36c);
static_assert(offsetof(StoryParameterEvent,Enums)==0x370);
static_assert(offsetof(StoryParameterEvent,Planets)==0x388);
U32 Story_Enum(const char* text) {
 if(!text)return 0;
 const auto hash=leaf::crc32_bytes_Entry(text,static_cast<U32>(std::strlen(text)),0);
 auto* head=*engine::story::Name_Registry_As<StoryEnumNode*>();auto* candidate=head;auto* node=head->Parent;
 while(!node->Nil) {if(node->Key<hash)node=node->Right;else{candidate=node;node=node->Left;}}
 return !candidate->Nil && candidate->Key<=hash && candidate!=head?candidate->Value:0;
}
}
namespace leaf {
void Parse_Story_Parameter_UJ(void* self,I32 parameter,void* input) {
 auto* event=static_cast<StoryParameterEvent*>(self);auto* values=static_cast<Vector<String>*>(input);
 if(parameter==0) {event->Count=foundation::Parse_Integer(values->First->c_str());return;}
 if(parameter==1) {event->Enum=Story_Enum(values->First->c_str());return;}
 if(parameter==2) {
  event->Enums.Count=0;if(values->size()<=1)return;
  event->Mode=leaf_h::Hashed_Name_Value(values->First->c_str());
  for(U32 i=1;static_cast<U64>(i)<values->size();++i) {
   auto value=Story_Enum(values->First[i].c_str());auto& v=event->Enums;auto capacity=Capacity(v.Flags);
   if(capacity<=v.Count)foundation::set_dword_vector_capacity(&v,capacity+std::max<I32>(capacity/10,10),0,1);
   v.Data[v.Count]=value;++v.Count;
  }
 } else if(parameter==3) {
  Resize_Strings_UA(&event->Planets,0);
  for(U32 i=0;static_cast<U64>(i)<values->size();++i) {
   if(!values->First[i].Size)continue;
   char planet[256];std::strcpy(planet,values->First[i].c_str());foundation::Uppercase(planet);
   String copy{};game_stl::Construct_Empty(&copy);
   engine::lua::With_Cleanup(&copy,engine::lua::Tidy_String,[&]{
    Assign_String_TA(&copy,planet,std::strlen(planet));auto& list=event->Planets;
    if(list.Last==list.End)Insert_String_Copy_Reallocate_TD(&list,list.Last,&copy);
    else {Copy_String_Construct(list.Last,&copy);++list.Last;}
    if(!Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),planet))Story_Log_Printf_NL("Error!  Story Mode - Event %s, invalid planet name %s\015\012",event->Name.c_str(),planet);
   });
  }
 }
}
REIMPL_REPLACE(0x140466f40,leaf::Parse_Story_Parameter_UJ);
}

#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_cc/leaf_api_cc.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/foundation/identity_map.hpp"
namespace {
struct GridSavedFields { std::uint8_t Pad[0xa0];U64 ValueA0,ValueA8;U32 ValueB0,ValueB4;U64 ValueB8;U32 ValueC0;U32 UnknownC4;U64 Categories; };
static_assert(offsetof(GridSavedFields,ValueA0)==0xa0);
static_assert(offsetof(GridSavedFields,ValueA8)==0xa8);
static_assert(offsetof(GridSavedFields,ValueB0)==0xb0);
static_assert(offsetof(GridSavedFields,ValueB4)==0xb4);
static_assert(offsetof(GridSavedFields,ValueB8)==0xb8);
static_assert(offsetof(GridSavedFields,ValueC0)==0xc0);
static_assert(offsetof(GridSavedFields,Categories)==0xc8);
// MultiLinkedListClass<GameObjectClass>, RTTI 14085b970.
struct GridObjectList {void* Vtable;void* Next;void* Previous;U64 Owner,Value,Extra;U32 Count,Enabled;I32 Index;U32 Unknown3c;U64 Tail;};
static_assert(offsetof(GridObjectList,Next)==0x8);
static_assert(offsetof(GridObjectList,Previous)==0x10);
static_assert(offsetof(GridObjectList,Owner)==0x18);
static_assert(offsetof(GridObjectList,Value)==0x20);
static_assert(offsetof(GridObjectList,Extra)==0x28);
static_assert(offsetof(GridObjectList,Count)==0x30);
static_assert(offsetof(GridObjectList,Enabled)==0x34);
static_assert(offsetof(GridObjectList,Index)==0x38);
static_assert(offsetof(GridObjectList,Tail)==0x40);
static_assert(sizeof(GridObjectList)==0x48);
void Append_Empty_Dword_Vector(Vector<Vector<U32>>& vectors) {
 Vector<U32> empty{};
 if(vectors.Last==vectors.End)leaf::Insert_Triple_Vector_SO(&vectors,vectors.Last,&empty);else *vectors.Last++=empty;
 if(empty.First)game_stl::Free_Storage(&empty);
}
}
namespace leaf {
U32 Load_Tactical_Perception_Grid_UJ(void* self,void* input) {
 auto* grid=static_cast<TacticalGrid*>(self);auto* fields=static_cast<GridSavedFields*>(self);auto* reader=static_cast<ChunkReaderClass*>(input);
 std::uint8_t result=1;
 // Switch targets decoded from 140657990 and 1406579d8.
 while(reader->Open_Chunk()) {
  switch(reader->Cur_Chunk_Id()) {
  case 0: {
   std::uint8_t micro=1;
   while(reader->Open_Micro_Chunk()) {
    switch(reader->Cur_Micro_Chunk_Id()) {
    case 1:case 2: {U64 saved=0;micro&=static_cast<std::uint8_t>(reader->Read(&saved,8,nullptr));foundation::register_saved_identity(saved,reinterpret_cast<U64>(self));break;}
    case 3:reader->Read(&fields->ValueA0,8,nullptr);break;
    case 4:reader->Read(&fields->ValueA8,8,nullptr);break;
    case 5:reader->Read(&fields->ValueB0,4,nullptr);break;
    case 6:reader->Read(&fields->ValueB4,4,nullptr);break;
    case 7:reader->Read(&fields->ValueB8,8,nullptr);break;
    case 8:reader->Read(&fields->ValueC0,4,nullptr);break;
    case 9:reader->Read(&fields->Categories,8,nullptr);break;
    default:micro=0;break;
    }
    reader->Close_Micro_Chunk();
   }
   result&=micro;break;
  }
  case 10:result&=static_cast<std::uint8_t>(Load_Grid_Vector_UC(self,input,&grid->Objects));break;
  case 11: {
   auto& vectors=grid->Qwords40;Vector<U64> empty{};
   if(vectors.Last==vectors.End)Insert_Triple_Move_Reallocate_TD(&vectors,vectors.Last,&empty);else *vectors.Last++=empty;
   if(empty.First)game_stl::Free_Storage(&empty);
   result&=static_cast<std::uint8_t>(Load_Grid_Vector_UC(self,input,vectors.Last-1));break;
  }
  case 13:Append_Empty_Dword_Vector(grid->Dwords28);result&=static_cast<std::uint8_t>(Load_Float_Tokens_UB(self,input,grid->Dwords28.Last-1));break;
  case 14:Append_Empty_Dword_Vector(grid->Dwords58);result&=static_cast<std::uint8_t>(Load_Float_Tokens_UB(self,input,grid->Dwords58.Last-1));break;
  case 16:
   Append_Empty_Dword_Vector(grid->Dwords70);
   while(reader->Open_Chunk()) {
    if(reader->Cur_Chunk_Id()==15)result&=static_cast<std::uint8_t>(Load_Dword_Micro_Vector_CC(reader,grid->Dwords70.Last-1));else result=0;
    reader->Close_Chunk();
   }
   break;
  case 17: {
   auto* list=static_cast<GridObjectList*>(engine::modes::New_Perception_List(engine::modes::Perception_List_Kind::Objects));
   auto& lists=grid->Lists88;
   if(lists.Last==lists.End)reimpl::original<void*(*)(void*,void*,const void*)>(0x140045580)(&lists,lists.Last,&list);else *lists.Last++=list;
   while(reader->Open_Chunk()) {
    if(reader->Cur_Chunk_Id()==18)result&=static_cast<std::uint8_t>(Load_Membership_List_UC(input,lists.Last-1));else result=0;
    reader->Close_Chunk();
   }
   break;
  }
  default:result=0;break;
  }
  reader->Close_Chunk();
 }
 return result;
}
REIMPL_REPLACE(0x140657470,leaf::Load_Tactical_Perception_Grid_UJ);
}

#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_jb/leaf_api_jb.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
namespace {
struct TooltipRow {void* Label;void* Filled;void* Empty;void* Value;float Width,Height;};
static_assert(offsetof(TooltipRow,Label)==0);
static_assert(offsetof(TooltipRow,Filled)==8);
static_assert(offsetof(TooltipRow,Empty)==16);
static_assert(offsetof(TooltipRow,Value)==24);
static_assert(offsetof(TooltipRow,Width)==32);
static_assert(offsetof(TooltipRow,Height)==36);
static_assert(sizeof(TooltipRow)==40);
struct TooltipRows {std::uint8_t Pad[0x10];void* Background;void* Border;std::uint8_t Pad20[0x60];DynamicObjects Rows;float LabelWidth;U32 Unknown9c;void* DrawGroup;U32 Unknowna8;float Width,Height;std::uint8_t Padb4[0x14];void* Font;};
static_assert(offsetof(TooltipRows,Background)==0x10);
static_assert(offsetof(TooltipRows,Border)==0x18);
static_assert(offsetof(TooltipRows,Rows)==0x80);
static_assert(offsetof(TooltipRows,LabelWidth)==0x98);
static_assert(offsetof(TooltipRows,DrawGroup)==0xa0);
static_assert(offsetof(TooltipRows,Width)==0xac);
static_assert(offsetof(TooltipRows,Height)==0xb0);
static_assert(offsetof(TooltipRows,Font)==0xc8);
}
namespace leaf {
UP Append_Tooltip_Progress_Row_UJ(void* self,const void* label,float fraction,const void* value,const void* fillColor,const void* emptyColor) {
 auto* tooltip=static_cast<TooltipRows*>(self);auto* row=static_cast<TooltipRow*>(game_stl::Game_New(40));if(row)*row={};
 void* font=tooltip->Font;const float height=Field_Over_Probe_Ratio(font,0,0),barHeight=height*0.4f;float width=0.0f;
 auto makeText=[&](const void* text) {
  void* memory=game_stl::Game_New(200);void* draw=nullptr;
  if(memory) {float color[4];Copy_Float4(color,engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Tooltip_Text));draw=Construct_Positioned_Draw_Text_TZ(memory,text,0.0f,0.0f,color,font,0,0);}
  return draw;
 };
 auto attach=[&](void* draw) {if(void* scene=engine::ui::Tooltip_Scene_For(self))engine::ui::Append_UI_Primitive(scene,draw);};
 if(static_cast<const game_stl::WString*>(label)->Size) {
  const auto measured=leaf_f::Measure_Text_Width_Ratio(reinterpret_cast<const std::wstring*>(label),font,0);
  tooltip->LabelWidth=measured>tooltip->LabelWidth?measured:tooltip->LabelWidth;
  width=measured+0.0f;row->Label=makeText(label);attach(row->Label);
 }
 width+=0.1f;
 if(fraction>0.0f) {
  void* memory=game_stl::Game_New(64);row->Filled=memory?Construct_Draw_Primitive_LU(memory,0.0f,0.0f,fraction*0.1f,barHeight):nullptr;
  // Signature from call site 1403b1345: rcx primitive, rdx color.
  Slot<void(*)(void*,const void*)>(row->Filled,5)(row->Filled,fillColor);attach(row->Filled);
 }
 if(fraction<1.0f) {
  void* memory=game_stl::Game_New(64);row->Empty=memory?Construct_Draw_Primitive_LU(memory,0.0f,0.0f,(1.0f-fraction)*0.1f,barHeight):nullptr;
  // Signature from call site 1403b13b9: rcx primitive, rdx color.
  Slot<void(*)(void*,const void*)>(row->Empty,5)(row->Empty,emptyColor);attach(row->Empty);
 }
 if(static_cast<const game_stl::WString*>(value)->Size) {
  width+=leaf_f::Measure_Text_Width_Ratio(reinterpret_cast<const std::wstring*>(value),font,0);row->Value=makeText(value);attach(row->Value);
 }
 row->Height=height;row->Width=0.1f;
 auto& rows=tooltip->Rows;const auto capacity=Capacity(rows.Flags);
 if(rows.Count>=capacity)Resize_Pointer_Vector_BV(&rows,capacity+std::max<I32>(capacity/10,10),0,1);
 rows.Data[rows.Count]=row;++rows.Count;
 const float newHeight=height+tooltip->Height;
 const float newWidth=tooltip->Width>width?tooltip->Width:width;
 tooltip->Height=newHeight;tooltip->Width=newWidth;
 const float border=0x1.cac084p-9f; // Shipped0x140866e58 bytes4260653b.
 // Signature from call site 1403b1523: rcx border, xmm1 width,
 // xmm2 height; no defined integer arguments in positions 2/3.
 Slot<void(*)(void*,float,float)>(tooltip->Border,4)(tooltip->Border,(newWidth+border)+border,(newHeight+border)+border);
 // Signature from call site 1403b154d: same slot and defined registers.
 Slot<void(*)(void*,float,float)>(tooltip->Background,4)(tooltip->Background,(tooltip->Width+border)+border,(tooltip->Height+border)+border);
 return Layout_Tooltip_PU(self);
}
REIMPL_REPLACE(0x1403b11b0,leaf::Append_Tooltip_Progress_Row_UJ);
}

#include "game/leaf/leaf_im/leaf_api_im.hpp"
namespace {
struct DrawTextOwner {std::uint8_t Pad[0xb8];void* Font;std::uint8_t Padc0[0x24];std::uint8_t Image,Flag;};
static_assert(offsetof(DrawTextOwner,Font)==0xb8);
static_assert(offsetof(DrawTextOwner,Image)==0xe4);
static_assert(offsetof(DrawTextOwner,Flag)==0xe5);
float Pixel_Ceiling(float value) {
 const auto integer=_mm_cvtt_ss2si(_mm_set_ss(value));
 if(integer==INT32_MIN || static_cast<float>(integer)==value)return value;
 return static_cast<float>(static_cast<I32>(static_cast<U32>(integer)+static_cast<U32>(!std::signbit(value))));
}
}
namespace leaf {
void Append_Positioned_Text_UJ(void* self,void* output,const wchar_t* text,const float* position,float* color,void* secondary,I32 count) {
    if(!position || !output || !count || !text || !*text)return;
    const auto length=std::wcslen(text);if(count<0)count=static_cast<I32>(length);
    if(static_cast<std::size_t>(count)>length)throw std::out_of_range("IME substring exceeds text");
    const float screenWidth=static_cast<float>(Read_First_Of_Zeroed_Pair()),screenHeight=static_cast<float>(Read_Second_Of_Zeroed_Pair());
    game_stl::WString copied{};copied.Capacity=7;
    struct Text_Guard{game_stl::WString& Text;~Text_Guard(){game_stl::Tidy(&Text);}} text_guard{copied};
    foundation::Assign_Wide_String(&copied,text,static_cast<std::size_t>(count));
    std::unique_ptr<void,decltype(&foundation::Deallocate)> memory(game_stl::Game_New(sizeof(engine::graphics::Draw_Text)),foundation::Deallocate);
    auto* owner=static_cast<DrawTextOwner*>(self);float copiedColor[4];Copy_Float4(copiedColor,color);
    engine::graphics::Construct_Draw_Text_Positioned(memory.get(),&copied,Pixel_Ceiling(position[0])/screenWidth,Pixel_Ceiling(position[1])/screenHeight,copiedColor,owner->Font,owner->Image,owner->Flag);
    struct Guard{void* Object;~Guard(){if(Object)engine::graphics::Destroy_Draw_Text(Object);}} guard{memory.get()};
    Slot<void(*)(void*,void*)>(memory.get(),24)(memory.get(),color);Slot<void(*)(void*,void*)>(memory.get(),25)(memory.get(),secondary);
    engine::ui::Reserve_IME_Render_Publication(output);engine::ui::Publish_IME_Render(output,memory.get());guard.Object=nullptr;memory.release();
}

REIMPL_REPLACE(0x1401f3650,leaf::Append_Positioned_Text_UJ);
}

#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/foundation/reference_fixups.hpp"
namespace leaf {
U32 Load_Story_Dialog_Records_UJ(void* input) {
 auto* reader=static_cast<ChunkReaderClass*>(input);auto& records=engine::story::Dialog_Records_State();
 bool result=true;String name{};game_stl::Construct_Empty(&name);I32 count=0;engine::story::Clear_Dialog_Records();U64 index=0;bool hasCount=false;
 while(reader->Open_Chunk()) {
  const auto chunk=reader->Cur_Chunk_Id();
  if(chunk==1) {
   while(reader->Open_Micro_Chunk()) {
    switch(reader->Cur_Micro_Chunk_Id()) {
    case 0:if(reader->Read_Engine_String(&name,nullptr))Load_Story_Dialog_UA(name.c_str(),nullptr);else result=false;break;
    case 3:
     if(hasCount||!reader->Read(&count,4,nullptr)||count<0||static_cast<U64>(count)*8>reader->Get_File_Size())result=0;
     else hasCount=true;
     break;
    case 11:result&=reader->Read(&engine::story::Story_Summary_Frame(),4,nullptr);break;
    }
    reader->Close_Micro_Chunk();
   }
  }else if(chunk==2) {
   if(!hasCount||index>=static_cast<U64>(count)){result=0;reader->Close_Chunk();continue;}
   if(!index)engine::story::Allocate_Dialog_Records(count);
   auto* record=records.Data+index++;bool loaded=true;
   // Switch targets decoded from 14047e9b4; unknown micros are ignored.
   while(reader->Open_Micro_Chunk()) {
    switch(reader->Cur_Micro_Chunk_Id()) {
    case 4:loaded&=reader->Read_Engine_String(&record->Text,nullptr);break;
    case 5:loaded&=reader->Read_Engine_String(&record->Voice,nullptr);break;
    case 6:loaded&=reader->Read_Engine_String(&record->Animation,nullptr);break;
    case 7:loaded&=reader->Read(&record->ID,4,nullptr);break;
    case 8:loaded&=reader->Read(&record->Flags[0],1,nullptr);break;
    case 9:
     loaded&=reader->Read(&record->Object,8,nullptr);
     if(record->Object)foundation::enqueue_reference_fixup(reinterpret_cast<U64>(&record->Object),reinterpret_cast<U64>(record->Object),0,0);
     break;
    case 10:loaded&=reader->Read(&record->Flags[1],1,nullptr);break;
    case 12:loaded&=reader->Read(&record->Flags[3],1,nullptr);break;
    case 13:loaded&=reader->Read(&record->Flags[2],1,nullptr);break;
    }
    reader->Close_Micro_Chunk();
   }
   result&=loaded;
  }
  reader->Close_Chunk();
 }
 game_stl::Tidy(&name);
 if(!result||index!=static_cast<U64>(count)){engine::story::Clear_Dialog_Records();return 0;}
 return 1;
}
REIMPL_REPLACE(0x14047e340,leaf::Load_Story_Dialog_Records_UJ);
}

#include "game/leaf/leaf_cp/leaf_api_cp.hpp"
#include "game/leaf/leaf_mu/leaf_api_mu.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
namespace {
struct Cell {I32 X,Y;};
static_assert(sizeof(Cell)==8);
static_assert(offsetof(Cell,X)==0);
static_assert(offsetof(Cell,Y)==4);
struct GridRectangle {I32 X,Y;U32 Width,Height;};
static_assert(offsetof(GridRectangle,X)==0);
static_assert(offsetof(GridRectangle,Y)==4);
static_assert(offsetof(GridRectangle,Width)==8);
static_assert(offsetof(GridRectangle,Height)==12);
struct PackedBits {Vector<U32> Words;U64 Count;};
static_assert(offsetof(PackedBits,Words)==0);
static_assert(offsetof(PackedBits,Count)==24);
struct PackedGrid {void* Callback;GridRectangle Bounds;PackedBits Bits;};
static_assert(offsetof(PackedGrid,Callback)==0);
static_assert(offsetof(PackedGrid,Bounds)==8);
static_assert(offsetof(PackedGrid,Bits)==24);
static_assert(sizeof(PackedGrid)==56);
struct MaskGrid {void* Callback;GridRectangle Bounds;Vector<U32> Masks;};
static_assert(offsetof(MaskGrid,Callback)==0);
static_assert(offsetof(MaskGrid,Bounds)==8);
static_assert(offsetof(MaskGrid,Masks)==24);
struct PathLink {U32 Index;float Cost;U32 IsObject,ID;std::uint8_t Blocked;std::uint8_t Padding[3];};
static_assert(sizeof(PathLink)==20);
static_assert(offsetof(PathLink,Index)==0);
static_assert(offsetof(PathLink,Cost)==4);
static_assert(offsetof(PathLink,IsObject)==8);
static_assert(offsetof(PathLink,ID)==12);
static_assert(offsetof(PathLink,Blocked)==16);
struct PathPoint {float Position[3],QueryPosition[3];I32 Kind;U32 Unknown1c;void* Object;I32 CellX,CellY;float Direction[2];Vector<PathLink> Edges;};
static_assert(offsetof(PathPoint,Position)==0);
static_assert(offsetof(PathPoint,QueryPosition)==12);
static_assert(offsetof(PathPoint,Kind)==24);
static_assert(offsetof(PathPoint,Object)==32);
static_assert(offsetof(PathPoint,CellX)==40);
static_assert(offsetof(PathPoint,CellY)==44);
static_assert(offsetof(PathPoint,Direction)==48);
static_assert(offsetof(PathPoint,Edges)==56);
static_assert(sizeof(PathPoint)==80);
struct PathPointsOwner {void* Vtable;Vector<PathPoint*> Points;};
static_assert(offsetof(PathPointsOwner,Points)==8);
bool Cell_Within(const GridRectangle& r,I32 x,I32 y) {
 return x>=r.X && x<static_cast<I32>(static_cast<U32>(r.X)+r.Width) && y>=r.Y && y<static_cast<I32>(static_cast<U32>(r.Y)+r.Height);
}
U32 Cell_Index(const GridRectangle& r,I32 x,I32 y) {return (static_cast<U32>(y)-static_cast<U32>(r.Y))*r.Width-static_cast<U32>(r.X)+static_cast<U32>(x);}
bool Read_Cell(const PackedGrid& grid,I32 x,I32 y) {if(!Cell_Within(grid.Bounds,x,y))return false;const U32 index=Cell_Index(grid.Bounds,x,y);return (grid.Bits.Words.First[index>>5]>>(index&31))&1;}
void Write_Cell(PackedGrid& grid,I32 x,I32 y,bool value) {
 if(!Cell_Within(grid.Bounds,x,y))return;const U32 index=Cell_Index(grid.Bounds,x,y);auto& word=grid.Bits.Words.First[index>>5];const U32 mask=U32{1}<<(index&31);if(value)word|=mask;else word&=~mask;
}
U32 Read_Mask(const MaskGrid& grid,I32 x,I32 y) {return Cell_Within(grid.Bounds,x,y)?grid.Masks.First[Cell_Index(grid.Bounds,x,y)]:0;}
void Init_Packed_Grid(PackedGrid& grid,void* callback) {
 grid.Callback=callback;grid.Bounds=*reinterpret_cast<GridRectangle*>(engine::pathfinding::Search().Bounds);grid.Bits={};
 leaf::Resize_Bit_Vector_UB(&grid.Bits,static_cast<U64>(static_cast<std::int64_t>(static_cast<I32>(grid.Bounds.Width*grid.Bounds.Height))),0);
}
void Release_Dwords(Vector<U32>& words) {
 if(words.First) {reimpl::original<void(*)(void*,void*,U64)>(0x140048da0)(&words,words.First,static_cast<U64>(words.End-words.First));words={};}
}
}
namespace leaf {
U32 Build_Reachable_Path_Points_UJ(void* self) {
 // Cardinal expansion order from 0x140a44420.
 constexpr Cell directions[]{{1,0},{0,1},{-1,0},{0,-1}};
 PackedGrid passable;Init_Packed_Grid(passable,reinterpret_cast<void*>(&Current_Path_Cell_Is_Passable_CP));
 for(I32 y=0;y<static_cast<I32>(passable.Bounds.Height);++y)for(I32 x=0;x<static_cast<I32>(passable.Bounds.Width);++x) {
  I32 cell[2]{passable.Bounds.X+x,passable.Bounds.Y+y};
  // The callback is fixed to 14067cd80 at 140677ed3; both original
  // direct/indirect branches pass rcx=&cell and consume AL.
  const bool value=Current_Path_Cell_Is_Passable_CP(cell);
  const auto index=static_cast<U64>(static_cast<std::int64_t>(static_cast<I32>(static_cast<U32>(y)*passable.Bounds.Width+static_cast<U32>(x))));
  const U32 mask=U32{1}<<(index&31);auto& word=passable.Bits.Words.First[index>>5];if(value)word|=mask;else word&=~mask;
 }
 PackedGrid reachable;Init_Packed_Grid(reachable,nullptr);
 const I32 startX=_mm_cvtt_ss2si(_mm_set_ss((engine::modes::Terrain_Grid().Offset_X+engine::pathfinding::Query().Start[0])/ engine::modes::Terrain_Grid().Cell_Width));
 const I32 startY=_mm_cvtt_ss2si(_mm_set_ss((engine::modes::Terrain_Grid().Offset_Y+engine::pathfinding::Query().Start[1])/ engine::modes::Terrain_Grid().Cell_Height));
 std::vector<Cell> pending{{startX,startY}};
 Write_Cell(reachable,startX,startY,true);
 while(!pending.empty()) {
  const Cell cell=pending.back();
  pending.pop_back();
  for(int i=0;i<4;++i) {
   const I32 x=cell.X+directions[i].X,y=cell.Y+directions[i].Y;
   if(Read_Cell(passable,x,y) && !Read_Cell(reachable,x,y)) {pending.push_back({x,y});Write_Cell(reachable,x,y,true);}
  }
 }
 const I32 endX=_mm_cvtt_ss2si(_mm_set_ss((engine::modes::Terrain_Grid().Offset_X+engine::pathfinding::Query().End[0])/ engine::modes::Terrain_Grid().Cell_Width));
 const I32 endY=_mm_cvtt_ss2si(_mm_set_ss((engine::modes::Terrain_Grid().Offset_Y+engine::pathfinding::Query().End[1])/ engine::modes::Terrain_Grid().Cell_Height));
 U32 result=0;
 if(Read_Cell(reachable,endX,endY)) {
  MaskGrid masks{};masks.Callback=reinterpret_cast<void*>(&Blocked_Neighbor_Mask_KN);masks.Bounds=*reinterpret_cast<GridRectangle*>(engine::pathfinding::Search().Bounds);
  U32 zero=0;const I32 count=static_cast<I32>(masks.Bounds.Width*masks.Bounds.Height);
  if(count)Grow_Filled_Dwords_ST(&masks.Masks,static_cast<U64>(static_cast<std::int64_t>(count)),&zero);
  for(I32 y=0;y<static_cast<I32>(masks.Bounds.Height);++y)for(I32 x=0;x<static_cast<I32>(masks.Bounds.Width);++x) {
   const I32 cell[]{masks.Bounds.X+x,masks.Bounds.Y+y};
   masks.Masks.First[Cell_Index(masks.Bounds,cell[0],cell[1])]=Blocked_Neighbor_Mask_KN(cell);
  }
  PackedGrid candidates;Init_Packed_Grid(candidates,nullptr);
  auto predicate=reimpl::original<bool(*)(void*,U32*)>(0x14067ce80);
  if(Transform_Grid_To_Bits_MU(&masks,&candidates,predicate)) {
   auto& bounds=*reinterpret_cast<GridRectangle*>(engine::pathfinding::Search().Bounds);
   for(U32 y=0;y<bounds.Height;++y)for(U32 x=0;x<bounds.Width;++x) {
    const I32 cellX=static_cast<I32>(static_cast<U32>(bounds.X)+x),cellY=static_cast<I32>(static_cast<U32>(bounds.Y)+y);
    if(!Read_Cell(candidates,cellX,cellY))continue;
    bool remove=!Read_Cell(reachable,cellX,cellY);
    if(!remove) {
     const auto mask=static_cast<std::uint8_t>(Read_Mask(masks,cellX,cellY));
     const bool left=Read_Cell(candidates,cellX-1,cellY),right=Read_Cell(candidates,cellX+1,cellY),up=Read_Cell(candidates,cellX,cellY-1),down=Read_Cell(candidates,cellX,cellY+1);
     remove=((mask&0xda)==10 && right && down)||((mask&0x7a)==0x12 && down && left)||((mask&0x5b)==0x50 && left && up)||((mask&0x5e)==0x48 && up && right);
    }
    if(remove)Write_Cell(candidates,cellX,cellY,false);
   }
   for(U32 y=0;y<bounds.Height;++y)for(U32 x=0;x<bounds.Width;++x) {
    const I32 cellX=static_cast<I32>(static_cast<U32>(bounds.X)+x),cellY=static_cast<I32>(static_cast<U32>(bounds.Y)+y);
    if(!Read_Cell(candidates,cellX,cellY))continue;
    const U32 mask=Read_Mask(masks,cellX,cellY);
    const U32 nw=Read_Mask(masks,cellX-1,cellY+1),sw=Read_Mask(masks,cellX-1,cellY-1),se=Read_Mask(masks,cellX+1,cellY-1),ne=Read_Mask(masks,cellX+1,cellY+1);
    if((mask==32 && (nw&0x81)==0x81)||(mask==1 && (sw&0x24)==0x24)||(mask==4 && (se&0x81)==0x81)||(mask==128 && (ne&0x24)==0x24)) {Write_Cell(candidates,cellX,cellY,false);continue;}
    const float worldX=static_cast<float>(cellX)* engine::modes::Terrain_Grid().Cell_Width,worldY=static_cast<float>(cellY)* engine::modes::Terrain_Grid().Cell_Height;
    auto* point=static_cast<PathPoint*>(game_stl::Game_New(80));
    if(point) {
     point->Position[0]=worldX;point->Position[1]=worldY;point->QueryPosition[0]=worldX;point->QueryPosition[1]=worldY;point->Position[2]=0;point->QueryPosition[2]=0;
     point->Kind=4;point->Object=nullptr;point->CellX=cellX;point->CellY=cellY;point->Direction[0]=0;point->Direction[1]=0;point->Edges={};
    }
    auto& points=static_cast<PathPointsOwner*>(self)->Points;
    if(points.Last==points.End)Insert_Qword_SV(&points,points.Last,&point);else *points.Last++=point;
   }
   result=1;
  }
  Release_Dwords(candidates.Bits.Words);Release_Dwords(masks.Masks);
 }
 Release_Dwords(reachable.Bits.Words);Release_Dwords(passable.Bits.Words);return result;
}
REIMPL_REPLACE(0x140677e40,leaf::Build_Reachable_Path_Points_UJ);
}

#include "game/leaf/leaf_km/leaf_api_km.hpp"
#include "game/leaf/leaf_pz/leaf_api_pz.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_uf/leaf_api_uf.hpp"
namespace {
struct PathLinkOwner {void* Vtable;Vector<PathPoint*> Points;std::uint8_t Pad20[0x140];Vector<void*> Objects;std::uint8_t Pad178[0x1c];std::uint8_t Enabled;};
static_assert(offsetof(PathLinkOwner,Points)==8);
static_assert(offsetof(PathLinkOwner,Objects)==0x160);
static_assert(offsetof(PathLinkOwner,Enabled)==0x194);
struct PathQueryObject {std::uint8_t Pad[0x50];U32 ID;std::uint8_t Pad54[0x244];void* Type;};
static_assert(offsetof(PathQueryObject,ID)==0x50);
static_assert(offsetof(PathQueryObject,Type)==0x298);
struct PathQueryType {std::uint8_t Pad[0x1688];U32 Movement;};
static_assert(offsetof(PathQueryType,Movement)==0x1688);
struct SegmentQuery {float Axis[4],First[2],Last[2],Radius[2];U32 FirstID,LastID;U64 Zero30;U32 Zero38,Padding;Vector<U32>* IDs;};
static_assert(offsetof(SegmentQuery,Axis)==0);
static_assert(offsetof(SegmentQuery,First)==16);
static_assert(offsetof(SegmentQuery,Last)==24);
static_assert(offsetof(SegmentQuery,Radius)==32);
static_assert(offsetof(SegmentQuery,FirstID)==40);
static_assert(offsetof(SegmentQuery,LastID)==44);
static_assert(offsetof(SegmentQuery,Zero30)==48);
static_assert(offsetof(SegmentQuery,Zero38)==56);
static_assert(offsetof(SegmentQuery,IDs)==64);
static_assert(sizeof(SegmentQuery)==72);
struct LinkEvaluation {float Cost;U32 IsObject,ID;std::uint8_t Blocked;};
static_assert(sizeof(LinkEvaluation)==16);
static_assert(offsetof(LinkEvaluation,Cost)==0);
static_assert(offsetof(LinkEvaluation,IsObject)==4);
static_assert(offsetof(LinkEvaluation,ID)==8);
static_assert(offsetof(LinkEvaluation,Blocked)==12);
void Normalize_Approximate(float& x,float& y) {
 float squared=x*x+y*y;if(!(squared>0.0f))return;
 I32 bits;std::memcpy(&bits,&squared,4);bits=0x5f375a86-(bits>>1);float inverse;std::memcpy(&inverse,&bits,4);
 const float half=squared*0.5f;inverse*=1.5f-(half*inverse)*inverse;inverse*=1.5f-(half*inverse)*inverse;
 x*=inverse;y*=inverse;
}
void Append_Path_Link(PathPoint* point,U32 index,const LinkEvaluation& value) {
 PathLink link;link.Index=index;link.Cost=value.Cost;link.IsObject=value.IsObject;link.ID=value.ID;link.Blocked=value.Blocked;
 auto& edges=point->Edges;
 if(edges.Last==edges.End)leaf::Insert_Record20_Reallocate_SQ(&edges,edges.Last,&link);
 else {auto* dst=edges.Last;dst->Index=link.Index;dst->Cost=link.Cost;dst->IsObject=link.IsObject;dst->ID=link.ID;dst->Blocked=link.Blocked;++edges.Last;}
}
}
namespace leaf {
void Connect_Path_Points_UJ(void* self,void* spatial,UP collisionContext) {
 auto* owner=static_cast<PathLinkOwner*>(self);const bool filter=owner->Enabled && owner->Objects.size()!=0;
 // Constants at 1408007dc, 1408007d4, 1408007f4 and 14085d688.
 float angle=((3.1415927410125732421875f*2.0f)/360.0f)*44.0f;U32 bits;std::memcpy(&bits,&angle,4);
 const float threshold=static_cast<std::uint8_t>(bits>>23)>0x3a?foundation::Cosine(angle):1.0f;
 I32 scratch=0;auto* mainObject=static_cast<PathQueryObject*>(engine::pathfinding::Query().Object);
 const U32 movement=static_cast<PathQueryType*>(mainObject->Type)->Movement;
 Vector<U32> ids{};
 struct Cleanup { Vector<U32>& ids; ~Cleanup(){Release_Dwords(ids);} } cleanup{ids};
 SegmentQuery query;leaf_h::Init_Sentinel_Record(reinterpret_cast<leaf_h::SentinelRecord*>(&query));
 const float radius=static_cast<float>(*engine::simulation::Synchronizer_Field<I32,0x0>());
 query.Axis[0]=0;query.Axis[1]=0;query.Axis[2]=1;query.Axis[3]=0;query.Radius[0]=radius;query.Radius[1]=radius;query.IDs=&ids;
 for(U32 i=0;i<static_cast<U32>(owner->Points.size());++i) {
  auto* first=static_cast<U64>(i)<owner->Points.size()?owner->Points.First[i]:nullptr;const I32 firstKind=first->Kind;
  query.First[0]=first->QueryPosition[0];query.First[1]=first->QueryPosition[1];
  query.FirstID=first->Object?static_cast<PathQueryObject*>(first->Object)->ID:(firstKind==5?(static_cast<PathQueryObject*>(engine::pathfinding::Query().Object))->ID:0x3fffff);
  for(U32 j=i+1;j<static_cast<U32>(owner->Points.size());++j) {
   auto* last=static_cast<U64>(j)<owner->Points.size()?owner->Points.First[j]:nullptr;const I32 lastKind=last->Kind;
   if(first->Object==last->Object) {
    if((firstKind==0 && (lastKind==2 || lastKind==8)) || (firstKind==2 && lastKind==0) || (firstKind==3 && (lastKind==1 || lastKind==8)) || (firstKind==1 && lastKind==3) || (firstKind==7 && lastKind==8))continue;
    if(firstKind==8 && (lastKind==0 || lastKind==3 || lastKind==7))continue;
    if(((static_cast<U32>(firstKind)-1<=1 || firstKind==8) && lastKind==7)||((static_cast<U32>(lastKind)-1<=1 || lastKind==8)&&firstKind==7))continue;
   }else {
    if(first->Object && static_cast<U32>(firstKind)-7>1) {
     float dx=last->QueryPosition[0]-first->QueryPosition[0],dy=last->QueryPosition[1]-first->QueryPosition[1];Normalize_Approximate(dx,dy);
     if(dy*first->Direction[1]+dx*first->Direction[0]>=threshold)continue;
    }
    if(last->Object) {
     float dx=first->QueryPosition[0]-last->QueryPosition[0],dy=first->QueryPosition[1]-last->QueryPosition[1];Normalize_Approximate(dx,dy);
     if(dy*last->Direction[1]+dx*last->Direction[0]>=threshold)continue;
    }
    if(static_cast<U32>(firstKind)-7<2 && lastKind!=5)continue;
    if(static_cast<U32>(lastKind)-7<2) {
     float dx=last->Direction[0],dy=last->Direction[1];const float distance=foundation::Square_Root(dx*dx+dy*dy);
     if(static_cast<double>(distance)>0.0) {const float reciprocal=1.0f/distance;dx*=reciprocal;dy*=reciprocal;}
     const float dot=(first->QueryPosition[1]-last->QueryPosition[1])*dy+dx*(first->QueryPosition[0]-last->QueryPosition[0]);
     // comisd threshold,dot; jbe also rejects unordered.
     if(!((-0x1.0624dd2f1a9fcp-10)>static_cast<double>(dot)))continue;
    }
   }
   if(lastKind==5 && filter && firstKind!=7 && firstKind!=8)continue;
   auto* finder=engine::modes::Land_Pathfinder();
   if(!reimpl::original<bool(*)(void*,void*,void*,U32,I32*)>(0x1405a4c10)(finder,first,last,movement,&scratch))continue;
   query.Last[0]=last->QueryPosition[0];query.Last[1]=last->QueryPosition[1];
   query.LastID=last->Object?static_cast<PathQueryObject*>(last->Object)->ID:(lastKind==5?(static_cast<PathQueryObject*>(engine::pathfinding::Query().Object))->ID:0x3fffff);
   const U32 check=Query_Spatial_Segment_UF(spatial,&query,query.First,query.Last);
   LinkEvaluation forward{1.0f,0,0x3fffff,0};Evaluate_Movement_Collision_PZ(self,first,last,&query,static_cast<I32>(check),collisionContext,&forward);Append_Path_Link(first,j,forward);
   LinkEvaluation reverse{1.0f,0,0x3fffff,0};Evaluate_Movement_Collision_PZ(self,last,first,&query,static_cast<I32>(check),collisionContext,&reverse);Append_Path_Link(last,i,reverse);
  }
 }
}
REIMPL_REPLACE(0x140678e80,leaf::Connect_Path_Points_UJ);
}

namespace engine::ai {
bool Planet_Callback_6d9930(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Matching_Object_Name_UJ(self,context,const_cast<double*>(output)))!=0;}
}

namespace engine::ai {
bool Planet_Callback_6da230(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Contained_Category_Mask_UJ(self,context,const_cast<double*>(output)))!=0;}
}
