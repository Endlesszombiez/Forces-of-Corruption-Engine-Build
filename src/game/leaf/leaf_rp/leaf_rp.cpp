#include "game/leaf/leaf_l/flag_value_positive.hpp"
#include "game/leaf/leaf_gw/entry_vector.hpp"
#include "game/gameobject/hardpoint_count.hpp"
#include "game/render/cull_queries.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/render/query_segment.hpp"
#include "game/statics/static_templates.hpp"
#include "game/foundation/modifier_functors.hpp"
#include "game/behaviors/locomotor_runtime.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/render/radar_database.hpp"
#include "game/config/game_constants.hpp"
#include "game/camera/tactical_runtime.hpp"
#include "game/simulation/random_state.hpp"
#include "game/lua/script/game_object_wrapper.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/foundation/math_runtime.hpp"
#include <cmath>
#include "game/render/graphics_startup.hpp"
#include "game/render/terrain_patch.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_rg/leaf_api_rg.hpp"
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"
#include "game/leaf/leaf_rb/leaf_api_rb.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_nb/leaf_api_nb.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_op/leaf_api_op.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_nx/leaf_api_nx.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_ng/leaf_api_ng.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_je/leaf_api_je.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_o/leaf_api_o.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/collision/collision_common.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/leaf/leaf_mb/leaf_api_mb.hpp"
#include "game/leaf/leaf_lw/leaf_api_lw.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/statics/singletons.hpp"
#include "game/statics/msvc_stl.hpp"
#include <d3d9.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <intrin.h>

namespace {
using U32 = std::uint32_t;
using I32 = std::int32_t;
using U64 = std::uint64_t;
using Byte = std::uint8_t;
template<class Fn> Fn Slot(void* object, std::size_t slot) {
    return reinterpret_cast<Fn>((*static_cast<void***>(object))[slot]);
}
#define CHECK(T, F, O) static_assert(offsetof(T, F) == O)
// Original names unknown unless RTTI is given. Fields follow the assigned instructions.
struct Fighter {
    void* VTable; void* Secondary; Byte Unknown10[8]; void* Tertiary;
    Byte Unknown20[0x20]; void* References[4];
};
CHECK(Fighter,VTable,0); CHECK(Fighter,Secondary,8); CHECK(Fighter,Tertiary,0x18); CHECK(Fighter,References,0x40);
static_assert(sizeof(Fighter)==0x60);
struct ObjectFlags { Byte Unknown[0x3a0]; Byte Flags; };
CHECK(ObjectFlags,Flags,0x3a0);
struct LuaWrapper { Byte Unknown[0x68]; void* Script; Byte Persist; };
CHECK(LuaWrapper,Script,0x68); CHECK(LuaWrapper,Persist,0x70);
struct CacheNode { Byte Unknown[0x20]; LuaWrapper* Value; };
CHECK(CacheNode,Value,0x20);
struct CacheResult { CacheNode* Node; Byte Inserted; Byte Padding[7]; };
CHECK(CacheResult,Node,0); CHECK(CacheResult,Inserted,8);
struct CacheKey { void* Object; void* Script; U64 Zero; };
CHECK(CacheKey,Object,0); CHECK(CacheKey,Script,8); CHECK(CacheKey,Zero,0x10);
struct Timer { Byte Unknown[0x10]; I32 Current; };
CHECK(Timer,Current,0x10);
struct ProgressRecord { Byte Active; Byte Unknown01[0xb]; I32 Start; Byte Unknown10[0x68]; };
CHECK(ProgressRecord,Active,0); CHECK(ProgressRecord,Start,0xc); static_assert(sizeof(ProgressRecord)==0x78);
struct ProgressOwner { Byte Unknown[8]; Timer* Clock; Byte Unknown10[0x10]; ProgressRecord* Records; I32 Count; };
CHECK(ProgressOwner,Clock,8); CHECK(ProgressOwner,Records,0x20); CHECK(ProgressOwner,Count,0x28);
struct ModelReference { void* VTable; Byte Unknown08[0xb0]; void* Model; };
CHECK(ModelReference,VTable,0); CHECK(ModelReference,Model,0xb8);
struct AnimationRequest { Byte Storage[0x30]; };
static_assert(sizeof(AnimationRequest)==0x30);
// ModelClass RTTI, vtables 0x140859718 and 0x140859788.
struct Model {
    void* VTable; Byte Unknown08[8]; Byte Links[0x38]; ModelReference* Render;
    Byte Unknown50[0x18]; void* Resource; void* ResourceState;
    Byte Unknown78[0x38]; void* Animation; AnimationRequest Requests[3]; U32 Count;
};
CHECK(Model,VTable,0); CHECK(Model,Links,0x10); CHECK(Model,Render,0x48); CHECK(Model,Resource,0x68);
CHECK(Model,ResourceState,0x70); CHECK(Model,Animation,0xb0); CHECK(Model,Requests,0xb8); CHECK(Model,Count,0x148);
// All release calls below: signature from call site, rcx is the member;
// no other argument is defined after the preceding call (CODEX_INDIRECT rule 6).
void Release(void*& object) {
    if(object) { Slot<void(*)(void*)>(object,1)(object); object=nullptr; }
}
struct GuiOwner { Byte Unknown[0xfc0]; void* Camera; Byte Unknownfc8[0x1154]; U32 Mode; };
CHECK(GuiOwner,Camera,0xfc0); CHECK(GuiOwner,Mode,0x211c);
struct Vec3 { float X,Y,Z; };
static_assert(sizeof(Vec3)==12);
struct TargetObject;
struct TargetType { Byte Unknown[0x85]; Byte Allowed; };
CHECK(TargetType,Allowed,0x85);
struct TargetObject {
    void* VTable; Byte Unknown08[0x30]; Byte Signals[0x18]; U32 Id;
    Byte Unknown54[0x84]; void* RecentTargets; Byte UnknownE0[0x30]; void* Group;
    Byte Unknown118[0x180]; TargetType* Type; Byte Unknown2a0[0x10]; TargetObject* Parent;
    Byte Unknown2b8[0x7b]; Byte State333; Byte Unknown334[0x14]; Byte State348;
};
CHECK(TargetObject,VTable,0); CHECK(TargetObject,Signals,0x38); CHECK(TargetObject,Id,0x50);
CHECK(TargetObject,RecentTargets,0xd8); CHECK(TargetObject,Group,0x110); CHECK(TargetObject,Type,0x298);
CHECK(TargetObject,Parent,0x2b0); CHECK(TargetObject,State333,0x333); CHECK(TargetObject,State348,0x348);
struct Behavior { Byte Unknown[0x18]; Byte Listener[0x10]; TargetObject* Owner; };
CHECK(Behavior,Listener,0x18); CHECK(Behavior,Owner,0x28);
struct RecentEntry { Byte Unknown[0x14]; I32 Frame; };
CHECK(RecentEntry,Frame,0x14);
struct Group {
    Byte Unknown[0x10]; TargetObject** Members; I32 Count; Byte Unknown1c[0x14]; TargetObject* Target;
    I32 Index; Byte Unknown3c[9]; Byte Flag; Byte Unknown46[2]; I32 State;
};
CHECK(Group,Members,0x10); CHECK(Group,Count,0x18); CHECK(Group,Target,0x30); CHECK(Group,Index,0x38);
CHECK(Group,Flag,0x45); CHECK(Group,State,0x48);
struct StateType { Byte Unknown[0x48]; U32 Kind; };
CHECK(StateType,Kind,0x48);
struct StateObject { Byte Unknown[0x20]; StateType* Type; };
CHECK(StateObject,Type,0x20);
struct Evaluator { Byte Unknown[0x98]; void* Player; };
CHECK(Evaluator,Player,0x98);
struct EvaluationOwner { Byte Unknown[0x40]; void* Registry; Byte Unknown48[8]; void* Player; };
CHECK(EvaluationOwner,Registry,0x40); CHECK(EvaluationOwner,Player,0x50);
struct EvaluationContext { Byte Unknown[0x58]; EvaluationOwner* Owner; };
CHECK(EvaluationContext,Owner,0x58);
struct PerceivedObject { Byte Unknown[0xd0]; void* Values; };
CHECK(PerceivedObject,Values,0xd0);
// MSVC unordered_map<pair<integer,reference>,...>, fields confirmed by both insertions.
template<class N> struct Bucket { N* First; N* Last; };
template<class N> struct PairMap {
    U32 Unknown; float MaxLoad; N* Head; U64 Size; Bucket<N>* Buckets;
    void* BucketEnd; void* BucketCapacity; U64 Mask; U64 BucketCount;
};
struct PairKey { U64 First; void* Reference; };
struct ValueNode { ValueNode* Next; ValueNode* Prev; PairKey Key; U64 Value; };
struct VectorNode { VectorNode* Next; VectorNode* Prev; PairKey Key; game_stl::Vector<void*> Values; };
static_assert(sizeof(ValueNode)==0x28); static_assert(sizeof(VectorNode)==0x38);
CHECK(ValueNode,Next,0); CHECK(ValueNode,Prev,8); CHECK(ValueNode,Key,0x10); CHECK(ValueNode,Value,0x20);
CHECK(VectorNode,Next,0); CHECK(VectorNode,Prev,8); CHECK(VectorNode,Key,0x10); CHECK(VectorNode,Values,0x20);
CHECK(PairKey,First,0); CHECK(PairKey,Reference,8);
using CheckedMap=PairMap<ValueNode>;
CHECK(CheckedMap,MaxLoad,4); CHECK(CheckedMap,Head,8); CHECK(CheckedMap,Size,0x10); CHECK(CheckedMap,Buckets,0x18);
CHECK(CheckedMap,Mask,0x30); CHECK(CheckedMap,BucketCount,0x38);
template<class N> struct InsertResult { N* Node; Byte Inserted; Byte Padding[7]; };
float Unsigned_Float(U64 value) {
    if(value>>63) { float half=static_cast<float>(static_cast<std::int64_t>((value>>1)|(value&1))); return half+half; }
    return static_cast<float>(static_cast<std::int64_t>(value));
}
template<class N> N* Insertion_Position(PairMap<N>* map,const PairKey& key,U64 hash,N** found) {
    auto& bucket=map->Buckets[hash&map->Mask]; N* position=map->Head; N* node=bucket.Last;
    if(node!=map->Head) for(;;) {
        if(node->Key.First<=key.First) {
            if(node->Key.First!=key.First) { position=node->Next; break; }
            if(reinterpret_cast<U64>(node->Key.Reference)<=reinterpret_cast<U64>(key.Reference)) {
                position=node->Next;
                if(node->Key.Reference==key.Reference) *found=node;
                break;
            }
        }
        position=node;
        if(node==bucket.First) break;
        node=node->Prev;
    }
    return position;
}
template<class N> void Link_Node(PairMap<N>* map,N* node,N* position,U64 hash) {
    N* before=position->Prev; ++map->Size;
    node->Next=position; node->Prev=before; before->Next=node; position->Prev=node;
    auto& bucket=map->Buckets[hash&map->Mask];
    if(bucket.First==map->Head) { bucket.First=node; bucket.Last=node; }
    else if(bucket.First==position) bucket.First=node;
    else if(bucket.Last==before) bucket.Last=node;
}
} // namespace

namespace leaf {

void* FighterLocomotor_Create_RP() {
    behaviors::Native_Locomotor_Dispatch(behaviors::LocomotorKind::Fighter);
    behaviors::Locomotor_Curve_Basis();
    auto* object=static_cast<Fighter*>(game_stl::Game_New(0x60));
    if(!object) return nullptr;
    try {
        Construct_Locomotor_Common_RG(object);
        behaviors::Install_Locomotor_Dispatch(object,behaviors::LocomotorKind::Fighter);
        for(auto& reference:object->References) reference=nullptr;
        return object;
    } catch(...) {game_stl::Game_Delete(object,0x60);throw;}
}
REIMPL_REPLACE(0x1405c9c10,leaf::FighterLocomotor_Create_RP);

void* Wrap_Game_Object_RP(void* self,void* script,Byte persist) {
    return engine::lua::Wrap_Game_Object(self,script,persist);
}
REIMPL_REPLACE(0x1405751d0,leaf::Wrap_Game_Object_RP);

float Child_Progress_RP(void* self,I32 index) {
    auto* owner=static_cast<ProgressOwner*>(self);
    if(index<0 || index>=owner->Count) return 0.0f;
    auto* record=owner->Records+index; const I32 current=owner->Clock->Current;
    if(!record->Active) return 0.0f;
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    if(mode) {
        // signature from call site 0x140495299: rcx receiver, edx still entry index; rax pointer result.
        void* status=Slot<void*(*)(void*,I32)>(mode,68)(mode,index);
        if(status) {
            if(!reimpl::original<bool(*)(void*)>(0x140527550)(status)) return 0.0f;
            if(reimpl::original<bool(*)(void*)>(0x14028af80)(engine::modes::Manager_Field<void,0x0>()) ||
               leaf_f::Has_Kind3_Pointer_Not_Kind1(engine::modes::Manager_Field<leaf_f::KindOwner,0x0>())) return 1.0f;
        }
    }
    I32 end=Child_Path_Countdown_QL(record,current);
    if(current>=end) return 1.0f;
    I32 start=record->Start;
    if(end<=start || start==-1 || current<=start) return 0.0f;
    return static_cast<float>(static_cast<I32>(static_cast<U32>(current)-static_cast<U32>(start))) /
           static_cast<float>(static_cast<I32>(static_cast<U32>(end)-static_cast<U32>(start)));
}
REIMPL_REPLACE(0x140495250,leaf::Child_Progress_RP);


bool Credits_Screen_Bounds_RP(void* self,float* minimum,float* maximum) {
    auto* owner=static_cast<GuiOwner*>(self); if(owner->Mode-2u>=2) return false;
    void* gadget=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0xf1)); if(!gadget) return false;
    Vec3 center;
    // signature from call site 0x1402f610d: rcx gadget, rdx output, r8 loaded vtable; output has 0x10 stack bytes.
    struct PositionOutput { Vec3 Position; U32 Padding; } output;
    Slot<void(*)(void*,void*,void*)>(gadget,10)(gadget,&output,*static_cast<void**>(gadget));
    auto* dimensions=static_cast<const float*>(statics::Field_Subobject_Or_Null<0x80, 0x2e0>(gadget));
    const float width=dimensions[0],height=dimensions[1];
    center={output.Position.X-width/2.0f,height/2.0f+output.Position.Y,output.Position.Z};
    Project_World_Point_BW(owner->Camera,&center,minimum,minimum+1,nullptr);
    minimum[1]=-((minimum[1]-0.5f)*2.0f); minimum[0]=(minimum[0]-0.5f)*2.0f;
    center.Y=center.Y-height; center.X=center.X+width;
    Project_World_Point_BW(owner->Camera,&center,maximum,maximum+1,nullptr);
    maximum[1]=-((maximum[1]-0.5f)*2.0f); maximum[0]=(maximum[0]-0.5f)*2.0f;
    return true;
}
REIMPL_REPLACE(0x1402f60a0,leaf::Credits_Screen_Bounds_RP);

void Record_Recent_Target_RP(void* self,void* target) {
    auto* behavior=static_cast<Behavior*>(self); auto* object=behavior->Owner;
    void* recent=object->RecentTargets; if(!recent || !target) return;
    // signature from call site 0x14062e48e: rcx object, edx interface 1.
    void* movement=Slot<void*(*)(void*,U32)>(object,2)(object,1);
    object=behavior->Owner;
    // signature from call site 0x14062e4a0: rcx object, edx 9, r8 vtable loaded for call.
    void* locomotor=Slot<void*(*)(void*,U32,void*)>(object,2)(object,9,object->VTable);
    if(!locomotor) {
        auto* parent=behavior->Owner->Parent;
        if(!movement) goto record;
        // signature from call site 0x14062e4c2: rcx movement, al tested (slot 69).
        if(Slot<bool(*)(void*)>(movement,69)(movement) && parent) {
            // signature from call site 0x14062e4dc: rcx parent, edx 9.
            locomotor=Slot<void*(*)(void*,U32)>(parent,2)(parent,9);
        }
    }
    // signature from call site 0x14062e4ea: rcx locomotor, al tested (slot 28).
    if(locomotor && Slot<bool(*)(void*)>(locomotor,28)(locomotor)) return;
    if(movement && !behavior->Owner->Type->Allowed) {
        // signature from call site 0x14062e513: rcx movement, al tested (slot 34).
        if(Slot<bool(*)(void*)>(movement,34)(movement)) return;
    }
record:
    U32 key=static_cast<TargetObject*>(target)->Id;
    struct IteratorOutput { RecentEntry* Node; U64 Extra; } output;
    struct RecentMap { Byte Unknown[0x10]; Byte Map[1]; };
    CHECK(RecentMap,Map,0x10);
    auto* result=static_cast<IteratorOutput*>(Insert_Integer_Value_QL(&static_cast<RecentMap*>(recent)->Map,&output,&key));
    result->Node->Frame=_mm_cvttss_si32(_mm_set_ss(static_cast<float>(*engine::simulation::Synchronizer_Field<I32,0x20>())* *engine::config::Game_Constants_Field<float,0x117a8>()));
}
REIMPL_REPLACE(0x14062e450,leaf::Record_Recent_Target_RP);

void Group_Set_Target_RP(void* self,void* target,I32 index) {
    auto* behavior=static_cast<Behavior*>(self); auto* group=static_cast<Group*>(behavior->Owner->Group); if(!group)return;
    auto* object=static_cast<TargetObject*>(target);
    if(object) { if(object->Parent && object->Parent->State348!=0xff)object=object->Parent; group->State=10; }
    if(group->Target) Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),group->Target->Signals,behavior->Listener,0x28);
    group->Target=object;
    if(object) Attach_Signal_If_Present_QP(statics::Signal_Generator(),object->Signals,behavior->Listener,0x28);
    group->Index=index; void* state=index==-1?nullptr:Vector_Element_Or_Null(object,index);
    for(I32 i=0;i<group->Count;++i) {
        auto* member=group->Members[i];
        // signature from call site 0x140406453: rcx member, edx interface 9.
        void* locomotor=Slot<void*(*)(void*,U32)>(member,2)(member,9);
        if(locomotor) {
            // signature from call site 0x140406471: rcx receiver, rdx target, r8 state, r9d zero-extended flag, stack byte flag.
            Slot<void(*)(void*,void*,void*,U32,Byte)>(locomotor,26)(locomotor,object,state,group->Flag,group->Flag);
        }
        for(I32 j=0;j<gameobject::Hardpoint_Count(member);++j) {
            auto* child=static_cast<StateObject*>(Vector_Element_Or_Null(member,j));
            if(child->Type->Kind-5u<6) Set_Target_State_KR(child,object,state);
        }
    }
}
REIMPL_REPLACE(0x140406370,leaf::Group_Set_Target_RP);

bool Evaluate_Visible_Player_RP(void* self,void* context,double* result) {
    auto* evaluator=static_cast<Evaluator*>(self); auto* evaluation=static_cast<EvaluationContext*>(context);
    if(evaluator->Player!=evaluation->Owner->Player)return false;
    U32 index=0xffffffff; Lookup_Lua_Dword_NL(context,*engine::ai::Perception_Token_Field<U32,0x140a43ed0>(),&index); if(index==0xffffffff)return false;
    void* registry=evaluation->Owner->Registry;
    // signature from call site 0x1406675e5: rcx registry; full rax vector pointer (slot 8).
    auto* objects=Slot<game_stl::Vector<void*>*(*)(void*)>(registry,8)(registry);
    *result=0.0; double maximum=0.0; I32 count=0;
    for(U32 i=0;static_cast<U64>(i)<objects->size();++i) {
        void* entry=objects->First[i];
        // signature from call site 0x14066761d: rcx entry, rdx vector begin loaded before loop; rax object (slot 6).
        void* object=Slot<void*(*)(void*,void*)>(entry,6)(entry,objects->First);
        // signature from call site 0x14066762b: rcx object, edx 3, r8 object vtable (slot 2).
        void* perception=Slot<void*(*)(void*,U32,void*)>(object,2)(object,3,*static_cast<void**>(object));
        // signature from call site 0x140667638: rcx perception, rdx its vtable, rax pointer (slot 19).
        void* player=Slot<void*(*)(void*,void*)>(perception,19)(perception,*static_cast<void**>(perception));
        if(!leaf::Flag_Clear_And_Value_Positive_Entry(player,evaluator->Player))continue;
        entry=objects->First[i];
        // signature from call site 0x14066765f: rcx entry, rdx entry vtable (slot 6).
        object=Slot<void*(*)(void*,void*)>(entry,6)(entry,*static_cast<void**>(entry));
        I32 visible=reimpl::original<I32(*)(void*,void*)>(0x1403f8aa0)(perception,object);
        if(visible<1) {
            entry=objects->First[i];
            // signature from call site 0x14066767b: rcx entry only (slot 6).
            object=Slot<void*(*)(void*)>(entry,6)(entry);
            if(reimpl::original<I32(*)(void*,void*)>(0x1403f8b30)(perception,object)<1)continue;
        }
        entry=objects->First[i];
        // signature from call site 0x140667697: rcx entry only (slot 6).
        object=Slot<void*(*)(void*)>(entry,6)(entry);
        void* value=Pointer_Pair_At_38(static_cast<PerceivedObject*>(object)->Values,static_cast<I32>(index));
        const double amount=static_cast<double>(static_cast<I32>(Count_Object_Groups_ML(value)));
        *result=amount+*result; if(!(maximum>amount))maximum=amount; ++count;
    }
    if(*result!=0.0)*result=(*result/static_cast<double>(count))/maximum;
    return true;
}
REIMPL_REPLACE(0x140667570,leaf::Evaluate_Visible_Player_RP);

void* Insert_Reference_Value_RP(void* self,void* output,const void* value) {
    auto* map=static_cast<PairMap<ValueNode>*>(self); auto* out=static_cast<InsertResult<ValueNode>*>(output);
    struct Input { PairKey Key; U64 Value; }; CHECK(Input,Key,0); CHECK(Input,Value,0x10);
    auto* input=static_cast<const Input*>(value);
    U64 hash=(input->Key.First^0xdeadbeefULL)+(reinterpret_cast<U64>(input->Key.Reference)^0xdeadbeefULL);
    ValueNode* found=nullptr; auto* position=Insertion_Position(map,input->Key,hash,&found);
    if(found) { out->Node=found; out->Inserted=0; return out; }
    if(map->Size==0x666666666666666ULL) { reimpl::original<void(*)(const char*)>(0x1407408dc)(reimpl::at<const char>(0x140800768)); __assume(0); }
    auto* node=static_cast<ValueNode*>(reimpl::original<void*(*)(U64)>(0x140769c58)(0x28));
    node->Key=input->Key;
    if(node->Key.Reference) {
        // signature from call site 0x140585597: rcx reference, rdx loaded vtable; result unused (slot 0).
        Slot<void(*)(void*,void*)>(node->Key.Reference,0)(node->Key.Reference,*static_cast<void**>(node->Key.Reference));
    }
    node->Value=input->Value;
    if(Unsigned_Float(map->Size+1)/Unsigned_Float(map->BucketCount)>map->MaxLoad) { Grow_Pair_Table_NB(map); position=Insertion_Position(map,node->Key,hash,&found); }
    Link_Node(map,node,position,hash); out->Node=node; out->Inserted=1; return out;
}
REIMPL_REPLACE(0x1405854d0,leaf::Insert_Reference_Value_RP);

void* Insert_Reference_Vector_RP(void* self,void* output,const void* value) {
    auto* map=static_cast<PairMap<VectorNode>*>(self); auto* out=static_cast<InsertResult<VectorNode>*>(output);
    auto* key=static_cast<const PairKey*>(value);
    U64 hash=(reinterpret_cast<U64>(key->Reference)^0xdeadbeefULL)+(key->First^0xdeadbeefULL);
    VectorNode* found=nullptr; auto* position=Insertion_Position(map,*key,hash,&found);
    if(found) { out->Node=found; out->Inserted=0; return out; }
    if(map->Size==0x492492492492492ULL) { reimpl::original<void(*)(const char*)>(0x1407408dc)(reimpl::at<const char>(0x140800768)); __assume(0); }
    auto* node=static_cast<VectorNode*>(reimpl::original<void*(*)(U64)>(0x140769c58)(0x38)); node->Key=*key;
    if(node->Key.Reference) {
        // signature from call site 0x140585347: rcx reference, rdx loaded vtable; result unused (slot 0).
        Slot<void(*)(void*,void*)>(node->Key.Reference,0)(node->Key.Reference,*static_cast<void**>(node->Key.Reference));
    }
    node->Values={nullptr,nullptr,nullptr};
    if(Unsigned_Float(map->Size+1)/Unsigned_Float(map->BucketCount)>map->MaxLoad) { Grow_Pair_Table_NB(map); position=Insertion_Position(map,node->Key,hash,&found); }
    Link_Node(map,node,position,hash); out->Node=node; out->Inserted=1; return out;
}
REIMPL_REPLACE(0x140585280,leaf::Insert_Reference_Vector_RP);
} // namespace leaf

namespace {
// Query layout: rsp+0x20..0x70 in 0x1402acb90, including the 0x38-byte ray.
struct Ray { Vec3 Start,End,Delta,Direction; float LengthSquared,Length; };
static_assert(sizeof(Ray)==0x38); CHECK(Ray,Direction,0x24);
struct IntersectionQuery { void* Result; void* Component; Byte Flag; Byte Padding[3]; U32 Mode; Ray Segment; };
CHECK(IntersectionQuery,Result,0); CHECK(IntersectionQuery,Component,8); CHECK(IntersectionQuery,Flag,0x10);
CHECK(IntersectionQuery,Mode,0x14); CHECK(IntersectionQuery,Segment,0x18); static_assert(sizeof(IntersectionQuery)==0x50);
struct CollisionType { Byte Unknown[0x41]; Byte NormalEnabled,AlternateEnabled; Byte Unknown43[0x4a1]; float RadiusScale; };
CHECK(CollisionType,NormalEnabled,0x41); CHECK(CollisionType,AlternateEnabled,0x42); CHECK(CollisionType,RadiusScale,0x4e4);
struct CollisionObject {
    Byte Unknown[0x28]; void* Spatial; Byte Unknown30[0x48]; Vec3 Position; Byte Unknown84[0x214];
    CollisionType* Type; Byte Unknown2a0[0x100]; Byte Flags;
};
CHECK(CollisionObject,Spatial,0x28); CHECK(CollisionObject,Position,0x78); CHECK(CollisionObject,Type,0x298); CHECK(CollisionObject,Flags,0x3a0);
struct CollisionNode { Byte Unknown[8]; void* Member; Byte Unknown10[8]; CollisionNode* Next; };
CHECK(CollisionNode,Member,8); CHECK(CollisionNode,Next,0x18);
struct CollisionBucket { Byte Unknown[8]; CollisionNode* Head; Byte Unknown10[0x28]; };
CHECK(CollisionBucket,Head,8); static_assert(sizeof(CollisionBucket)==0x38);
struct CollisionRegistry { Byte Unknown[0xd0]; CollisionBucket* Buckets; };
CHECK(CollisionRegistry,Buckets,0xd0);
struct CollisionBounds { Byte Unknown[0xc]; float X,Y,Z; };
CHECK(CollisionBounds,X,0xc); CHECK(CollisionBounds,Y,0x10); CHECK(CollisionBounds,Z,0x14);
struct HitOutput { Byte Unknown[0xc]; Vec3 Normal; Vec3 Position; };
CHECK(HitOutput,Normal,0xc); CHECK(HitOutput,Position,0x18);
float Distance(Vec3 delta) {
    float square=(delta.Y*delta.Y+delta.X*delta.X)+delta.Z*delta.Z;
    float distance=foundation::Square_Root(square);
    return static_cast<float>(foundation::Absolute(static_cast<double>(distance)));
}
struct InspectionRecord { Byte Storage[0x1a8]; };
static_assert(sizeof(InspectionRecord)==0x1a8);
// The temporary has 0x1b0 bytes in the original frame, not merely the moved record's fields.
void Swap_Inspection(InspectionRecord* a,InspectionRecord* b) {
    alignas(16) Byte temporary[0x1b0];
    leaf::Move_Inspection_Record_OK(temporary,a); leaf::Move_Inspect_Record_OW(a,b);
    leaf::Move_Inspect_Record_OW(b,temporary); leaf::Destroy_Inspection_Record_OK(temporary);
}
struct Color4 { float Values[4]; };
static_assert(sizeof(Color4)==16);
struct SceneDefaults {
    void* Root; Byte Unknown08[0x60]; void* Reference; U32 State; float Limits[4]; Byte Unknown84[4];
    game_stl::String FirstName; U64 FirstValue; Color4 ColorB0; U32 UnknownC0;
    Color4 ColorC4,ColorD4; float SecondLimits[4]; U32 UnknownF4; game_stl::String SecondName;
    U64 SecondValue; Color4 Color120; Byte Unknown130[0x10]; void* Tree; U64 TreeSize;
    Byte Defaults[0x308]; game_stl::String Name458; U32 State478; U32 Unknown47c;
    game_stl::String Name480; U64 State4a0,ScaleBits; std::uint16_t Flags; Byte Unknown4b2[0xe];
    game_stl::Vector<void*> Objects; Color4 Color4d8; U32 State4e8; Byte Enabled; Byte Unknown4ed[3];
    game_stl::String Name4f0; Byte Unknown510[0xd]; Byte Enabled51d;
};
CHECK(SceneDefaults,Root,0); CHECK(SceneDefaults,Reference,0x68); CHECK(SceneDefaults,State,0x70); CHECK(SceneDefaults,Limits,0x74);
CHECK(SceneDefaults,FirstName,0x88); CHECK(SceneDefaults,FirstValue,0xa8); CHECK(SceneDefaults,ColorB0,0xb0);
CHECK(SceneDefaults,ColorC4,0xc4); CHECK(SceneDefaults,ColorD4,0xd4); CHECK(SceneDefaults,SecondLimits,0xe4);
CHECK(SceneDefaults,SecondName,0xf8); CHECK(SceneDefaults,SecondValue,0x118); CHECK(SceneDefaults,Color120,0x120);
CHECK(SceneDefaults,Tree,0x140); CHECK(SceneDefaults,TreeSize,0x148); CHECK(SceneDefaults,Defaults,0x150);
CHECK(SceneDefaults,Name458,0x458); CHECK(SceneDefaults,State478,0x478); CHECK(SceneDefaults,Name480,0x480);
CHECK(SceneDefaults,State4a0,0x4a0); CHECK(SceneDefaults,ScaleBits,0x4a8); CHECK(SceneDefaults,Flags,0x4b0);
CHECK(SceneDefaults,Objects,0x4c0); CHECK(SceneDefaults,Color4d8,0x4d8); CHECK(SceneDefaults,State4e8,0x4e8);
CHECK(SceneDefaults,Enabled,0x4ec); CHECK(SceneDefaults,Name4f0,0x4f0); CHECK(SceneDefaults,Enabled51d,0x51d);
struct TreeSentinel { void* Left; void* Parent; void* Right; std::uint16_t Flags; Byte Unknown[0x16]; };
CHECK(TreeSentinel,Left,0); CHECK(TreeSentinel,Parent,8); CHECK(TreeSentinel,Right,0x10); CHECK(TreeSentinel,Flags,0x18);
static_assert(sizeof(TreeSentinel)==0x30);
void Initialize_String_Prefix(game_stl::String& value) { value.Pointer=nullptr; value.Capacity=15; value.Size=0; }
struct Pointer28 { Byte Unknown[0x28]; Pointer28* Next; };
CHECK(Pointer28,Next,0x28);
struct TrackingOwner {
    Byte Unknown[0x28]; Byte Listener[0x10]; Pointer28* Context; Byte Unknown40[0xa0]; Byte Map[0x40];
};
CHECK(TrackingOwner,Listener,0x28); CHECK(TrackingOwner,Context,0x38); CHECK(TrackingOwner,Map,0xe0);
struct TrackedObject { Byte Unknown[0x38]; Byte Signals[1]; Byte Unknown39[0x25f]; void* Type; };
CHECK(TrackedObject,Signals,0x38); CHECK(TrackedObject,Type,0x298);
struct TrackingRecord { U64 Zero; void* Type; I32 Kind; U32 Padding; void* Object; };
CHECK(TrackingRecord,Zero,0); CHECK(TrackingRecord,Type,8); CHECK(TrackingRecord,Kind,0x10); CHECK(TrackingRecord,Object,0x18);
static_assert(sizeof(TrackingRecord)==0x20);
struct TrackingValue { U32 Id; U32 Padding; TrackingRecord Record; };
CHECK(TrackingValue,Id,0); CHECK(TrackingValue,Record,8); static_assert(sizeof(TrackingValue)==0x28);
struct CameraSettings { Byte Unknown[0xe0]; float Near,Far,MinDistance,MaxDistance; };
CHECK(CameraSettings,Near,0xe0); CHECK(CameraSettings,Far,0xe4); CHECK(CameraSettings,MinDistance,0xe8); CHECK(CameraSettings,MaxDistance,0xec);
struct CameraController {
    Byte Unknown[0x44]; float FieldOfView; Byte Unknown48[0x44]; Byte Override; Byte Unknown8d[0x3b];
    U32 Transform[12]; Byte UnknownF8[0x16]; Byte UseSettings; Byte Unknown10f[0x39]; CameraSettings* Settings;
};
CHECK(CameraController,FieldOfView,0x44); CHECK(CameraController,Override,0x8c); CHECK(CameraController,Transform,0xc8);
CHECK(CameraController,UseSettings,0x10e); CHECK(CameraController,Settings,0x148);
struct CameraProjection { Byte Unknown[0x30]; float Near,Far; Byte Unknown38[4]; float MaxDistance,MinDistance; };
CHECK(CameraProjection,Near,0x30); CHECK(CameraProjection,Far,0x34); CHECK(CameraProjection,MaxDistance,0x3c); CHECK(CameraProjection,MinDistance,0x40);
struct Camera { Byte Unknown[0x40]; CameraProjection* Projection; };
CHECK(Camera,Projection,0x40);
struct ModeDistances { Byte Unknown[0x228]; float MinDistance,MaxDistance; };
CHECK(ModeDistances,MinDistance,0x228); CHECK(ModeDistances,MaxDistance,0x22c);
} // namespace

namespace leaf {
void* Find_Segment_Object_RP(void* self,I32 index,const float* start,const float* end,void* hit,void** component,void* excluded,U32 flags) {
    if(component)*component=nullptr;
    IntersectionQuery query; query.Result=hit; query.Component=nullptr; query.Flag=0; query.Mode=flags;
    engine::graphics::Set_Query_Segment(&query.Segment,start,end);
    Ray segment;
    engine::graphics::Set_Query_Segment(&segment,start,end);
    auto* bucket=static_cast<CollisionRegistry*>(self)->Buckets+index;
    (+[](void* owner,void* ray)->void{::engine::graphics::Build_Cull_Ray_Chain(owner,static_cast<const void*>(ray));})(bucket,&segment);
    for(auto* node=bucket->Head;node;node=node->Next) {
        auto* object=node->Member ? reinterpret_cast<CollisionObject*>(static_cast<Byte*>(node->Member)-offsetof(CollisionObject,Spatial)):nullptr;
        if(!object || object==excluded)continue;
        if(((object->Flags&0x40)?object->Type->AlternateEnabled:object->Type->NormalEnabled)!=1)continue;
        if(Intersect_Model_RI(object,&query)) {
            if(component && query.Component) {
                // signature from call site 0x1402acf46: rcx component only, full rax result, slot 6.
                *component=Slot<void*(*)(void*)>(query.Component,6)(query.Component);
            }
            return object;
        }
        const float scale=object->Type->RadiusScale; if(!(scale>1.0f))continue;
        // signature from call site 0x1402acd0d: rcx embedded spatial interface; rax bounds pointer, slot 1.
        auto* bounds=Slot<CollisionBounds*(*)(void*)>(&object->Spatial,1)(&object->Spatial);
        const float xy=bounds->X>bounds->Y?bounds->X:bounds->Y;
        const float radius=(xy>bounds->Z?xy:bounds->Z)*scale;
        const Vec3 position=object->Position;
        bool within=Distance({start[0]-position.X,start[1]-position.Y,start[2]-position.Z})<radius;
        if(!within)within=Distance({end[0]-position.X,end[1]-position.Y,end[2]-position.Z})<radius;
        if(!within)within=Distance({(start[0]+end[0])*0.5f-position.X,(start[1]+end[1])*0.5f-position.Y,(start[2]+end[2])*0.5f-position.Z})<radius;
        if(!within)continue;
        if(component && query.Component) {
            // signature from call site 0x1402aced4: rcx component only, full rax result, slot 6.
            *component=Slot<void*(*)(void*)>(query.Component,6)(query.Component);
        }
        auto* output=static_cast<HitOutput*>(hit); output->Position={start[0],start[1],start[2]};
        output->Normal={-segment.Direction.X,-segment.Direction.Y,-segment.Direction.Z}; return object;
    }
    return nullptr;
}
REIMPL_REPLACE(0x1402acb90,leaf::Find_Segment_Object_RP);

void* Partition_Inspection_Records_RP(void* output,void* first,void* last,bool(*compare)(void*,void*)) {
    auto* begin=static_cast<InspectionRecord*>(first); auto* end=static_cast<InspectionRecord*>(last);
    auto* high=end-1; auto* middle=begin+((end-begin)>>1); auto* low=begin;
    auto count=high-begin;
    if(count>40) {
        auto step=(count+1)>>3; low=begin+step;
        Sort_Three_Inspection_Records_RI(begin,low,begin+step*2,compare);
        Sort_Three_Inspection_Records_RI(middle-step,middle,middle+step,compare);
        high-=step; Sort_Three_Inspection_Records_RI(end-1-step*2,high,end-1,compare);
    }
    Sort_Three_Inspection_Records_RI(low,middle,high,compare);
    auto* left=middle;
    // signature from call site 0x14010d56d/57a/596/5a3/5cb/5d8/64a/657:
    // rcx and rdx record pointers; al is tested. The callback's entry parameter fixes its type.
    while(begin<left) { auto* previous=left-1; if(compare(previous,left) || compare(left,previous))break; left=previous; }
    auto* right=middle+1;
    while(right<end) { if(compare(right,left) || compare(left,right))break; ++right; }
    auto* scanRight=right; auto* scanLeft=left; auto* pivot=left;
    for(;;) {
        while(scanRight<end) {
            if(compare(pivot,scanRight)) { ++scanRight; continue; }
            if(compare(scanRight,pivot))break;
            if(right!=scanRight)Swap_Inspection(right,scanRight);
            ++right; ++scanRight;
        }
        while(begin<scanLeft) {
            auto* previous=scanLeft-1;
            if(!compare(previous,pivot)) {
                if(compare(pivot,previous))break;
                --pivot; if(pivot!=previous)Swap_Inspection(pivot,previous);
            }
            --scanLeft;
        }
        if(scanLeft==begin) {
            if(scanRight==end) { auto** out=static_cast<void**>(output); out[0]=pivot; out[1]=right; return output; }
            if(right!=scanRight)Swap_Inspection(pivot,right);
            ++right; Swap_Inspection(pivot,scanRight); ++pivot; ++scanRight;
        } else {
            --scanLeft;
            if(scanRight==end) {
                --pivot; if(scanLeft!=pivot)Swap_Inspection(scanLeft,pivot);
                --right; Swap_Inspection(pivot,right);
            } else { Swap_Inspection(scanRight,scanLeft); ++scanRight; }
        }
    }
}
REIMPL_REPLACE(0x14010d450,leaf::Partition_Inspection_Records_RP);

void* Initialize_Scene_Defaults_RP(void* self) {
 engine::graphics::Construct_Radar_Manager(*static_cast<engine::graphics::Radar_Manager*>(self));return self;
}
REIMPL_REPLACE(0x140355650,leaf::Initialize_Scene_Defaults_RP);

void Track_Interface_Target_RP(void* self,void* target) {
    if(!target)return;
    auto* object=static_cast<TargetObject*>(target); auto* owner=static_cast<TrackingOwner*>(self);
    if(object->State333!=0xff)return;
    void* root=owner->Context->Next->Next->Next;
    if(!Child_Id_Lookup_Then_Flag_Clear(object,root,0))return;
    // signature from call site 0x1404d29f7: rcx object, edx interface 0x29; rax pointer, slot 2.
    void* targetInterface=Slot<void*(*)(void*,U32)>(object,2)(object,0x29); if(!targetInterface)return;
    TrackingRecord record; record.Zero=0; record.Type=nullptr; record.Kind=-1;
    auto* tracked=static_cast<TrackedObject*>(gameobject::Tactical_Build_Reference(targetInterface,object));
    record.Object=tracked;
    if(tracked) {
        record.Type=tracked->Type; record.Kind=2;
        Attach_Signal_If_Present_QP(statics::Signal_Generator(),tracked->Signals,owner->Listener,0x10);
    }
    TrackingValue value; value.Id=object->Id; std::memcpy(&value.Record,&record,sizeof record);
    // Original iterator output occupies rsp+0x20..0x40, reusing the now-copied record.
    alignas(16) Byte result[0x20]; Insert_Signed_Block_NG(owner->Map,result,&value);
    Attach_Signal_If_Present_QP(statics::Signal_Generator(),object->Signals,owner->Listener,0x10);
    Attach_Signal_If_Present_QP(statics::Signal_Generator(),object->Signals,owner->Listener,0x1a);
}
REIMPL_REPLACE(0x1404d29a0,leaf::Track_Interface_Target_RP);

void Apply_Tactical_Camera_RP(void* self,void* camera) {
    auto* controller=static_cast<CameraController*>(self); auto* out=static_cast<Camera*>(camera);
    auto* settings=controller->UseSettings?controller->Settings:engine::camera::Tactical_Settings_As<CameraSettings>(engine::camera::Tactical_Kind::Unlocked);
    TacticalCameraControllerClass_Update_Transform_NX(self);
    U32 matrix[12]; std::memcpy(matrix,controller->Transform,sizeof matrix); Copy_Block48_LS_Entry(camera,matrix);
    // 0x1408007dc=pi, 0x1408007d4=2, 0x1408007f4=360; preserve the mul/div order.
    float radians=((3.1415927410125732f*2.0f)/360.0f)*controller->FieldOfView;
    if(engine::graphics::Graphics_Aspect()>4.0f/3.0f) {
        float tangent=std::tan((controller->FieldOfView/2.0f)*((3.1415927410125732f*2.0f)/360.0f));
        radians=std::atan((16.0f/9.0f)*((3.0f/4.0f)*tangent))*2.0f;
    }
    float aspect=engine::graphics::Graphics_Aspect(); Set_Sub_Floats_LS_Entry(camera,radians,aspect);
    if(auto* projection=out->Projection) {
        projection->Near=settings->Near; projection->Far=settings->Far;
        Dispatch_Box_Layout_By_Mode(projection); Update_Camera_Frusta_QP(projection);
    }
    auto* mode=*engine::modes::Manager_Field<ModeDistances*,0x38>();
    if(mode) {
        float minimum=100000.0f,maximum=100000.0f;
        if(settings->MinDistance!=-1.0f && settings->MaxDistance!=-1.0f && !controller->Override) { minimum=settings->MinDistance; maximum=settings->MaxDistance; }
        if(out->Projection) {
            out->Projection->MinDistance=minimum;
            if(out->Projection) { out->Projection->MaxDistance=maximum; Update_Camera_Frusta_QP(out->Projection); }
        }
        mode->MinDistance=minimum; mode->MaxDistance=maximum;
    }
}
REIMPL_REPLACE(0x1402d03f0,leaf::Apply_Tactical_Camera_RP);
} // namespace leaf

namespace {
template<class T> struct RawArray { void* VTable; T* Data; I32 Count; U32 Capacity; };
using ByteArray=RawArray<Byte>;
CHECK(ByteArray,VTable,0); CHECK(ByteArray,Data,8); CHECK(ByteArray,Count,0x10); CHECK(ByteArray,Capacity,0x14);
static_assert(sizeof(ByteArray)==0x18);
template<class T> void Free_Raw_Array(RawArray<T>& array) {
    if(!array.Data)return;
    if(array.Capacity&0x80000000u) {
        using Heap=void* (WINAPI*)(); using Free=BOOL (WINAPI*)(void*,DWORD,void*);
        void* heap=(*reimpl::at<Heap>(reimpl::Import::KERNEL32_GetProcessHeap))();
        (*reimpl::at<Free>(reimpl::Import::KERNEL32_HeapFree))(heap,0,array.Data);
    } else reimpl::original<void(*)(void*,U64)>(0x140769c94)(array.Data,0); // rule 8: size ignored.
    array.Capacity&=0x80000000u; array.Data=nullptr; array.Count=0;
}
struct TerrainPass { Byte Unknown[0x18]; IUnknown* Buffer; void* Resource; };
CHECK(TerrainPass,Buffer,0x18); CHECK(TerrainPass,Resource,0x20); static_assert(sizeof(TerrainPass)==0x28);
struct TerrainPatch {
    Byte Unknown[0x20]; IUnknown* Buffer20; IUnknown* Buffer28; Byte Unknown30[0x10];
    TerrainPass* Pass40; void* Pass48; Byte Unknown50[0x18]; RawArray<TerrainPass*> Passes;
    RawArray<TerrainPass*> DualPasses; void* Reference98; void* ReferenceA0; Byte UnknownA8[0x18]; ByteArray Storage;
};
CHECK(TerrainPatch,Buffer20,0x20); CHECK(TerrainPatch,Buffer28,0x28); CHECK(TerrainPatch,Pass40,0x40); CHECK(TerrainPatch,Pass48,0x48);
CHECK(TerrainPatch,Passes,0x68); CHECK(TerrainPatch,DualPasses,0x80); CHECK(TerrainPatch,Reference98,0x98);
CHECK(TerrainPatch,ReferenceA0,0xa0); CHECK(TerrainPatch,Storage,0xc0);

struct PlanetData;
struct PlanetObject { Byte Unknown[0xb8]; PlanetData* Planet; Byte UnknownC0[0x1f8]; void* Context; };
CHECK(PlanetObject,Planet,0xb8); CHECK(PlanetObject,Context,0x2b8);
struct Peer { Byte Unknown[0x18]; PlanetObject* Object; };
CHECK(Peer,Object,0x18); static_assert(sizeof(Peer)==0x20);
struct Route { U64 Key; void* Render; };
CHECK(Route,Key,0); CHECK(Route,Render,8); static_assert(sizeof(Route)==0x10);
struct PlanetData {
    Byte Unknown[0x38]; RawArray<Route> Routes; RawArray<Peer> Peers; Byte Unknown68[0x58];
    ByteArray ArrayC0; ByteArray ArrayD8; Byte UnknownF0[0x90]; void* Ref180; void* Ref188; void* Ref190; void* Ref198;
    Byte Unknown1A0[0x160]; U64 State;
};
CHECK(PlanetData,Routes,0x38); CHECK(PlanetData,Peers,0x50); CHECK(PlanetData,ArrayC0,0xc0); CHECK(PlanetData,ArrayD8,0xd8);
CHECK(PlanetData,Ref180,0x180); CHECK(PlanetData,Ref188,0x188); CHECK(PlanetData,Ref190,0x190); CHECK(PlanetData,Ref198,0x198); CHECK(PlanetData,State,0x300);
struct SceneContext { Byte Unknown[0x20]; void* Mode; };
CHECK(SceneContext,Mode,0x20);
struct EnumeratedArray { U32 Kind; U32 Padding; void* Data; U32 ElementSize; U32 Count; U64 Unknown; };
CHECK(EnumeratedArray,Count,0x14); static_assert(sizeof(EnumeratedArray)==0x20);
struct DeviceEnumeration {
    IDirect3D9* D3D; void* Unknown08; bool(*Accept)(const D3DCAPS9*,U32,D3DFORMAT);
    Byte Unknown18[0xc]; U32 MinimumColorBits,MinimumDepthBits,MinimumStencilBits;
    Byte UseDepth,AllowSoftware,SkipFullscreen,SkipWindowed;
};
CHECK(DeviceEnumeration,D3D,0); CHECK(DeviceEnumeration,Accept,0x10); CHECK(DeviceEnumeration,MinimumColorBits,0x24);
CHECK(DeviceEnumeration,MinimumDepthBits,0x28); CHECK(DeviceEnumeration,MinimumStencilBits,0x2c); CHECK(DeviceEnumeration,UseDepth,0x30);
CHECK(DeviceEnumeration,AllowSoftware,0x31); CHECK(DeviceEnumeration,SkipFullscreen,0x32); CHECK(DeviceEnumeration,SkipWindowed,0x33);
struct DeviceDescription {
    U32 Adapter; D3DDEVTYPE DeviceType; D3DCAPS9 Caps; EnumeratedArray* Combinations;
};
CHECK(DeviceDescription,Adapter,0); CHECK(DeviceDescription,DeviceType,4); CHECK(DeviceDescription,Caps,8); CHECK(DeviceDescription,Combinations,0x138);
struct DeviceCombination {
    U32 Adapter; D3DDEVTYPE DeviceType; D3DFORMAT AdapterFormat,BackBufferFormat; Byte Windowed; Byte Padding[7];
    EnumeratedArray* DepthFormats; EnumeratedArray* Multisamples; EnumeratedArray* Qualities;
    EnumeratedArray* Conflicts; EnumeratedArray* Processing; EnumeratedArray* Intervals;
};
CHECK(DeviceCombination,Adapter,0); CHECK(DeviceCombination,DeviceType,4); CHECK(DeviceCombination,AdapterFormat,8);
CHECK(DeviceCombination,BackBufferFormat,0xc); CHECK(DeviceCombination,Windowed,0x10); CHECK(DeviceCombination,DepthFormats,0x18);
CHECK(DeviceCombination,Multisamples,0x20); CHECK(DeviceCombination,Qualities,0x28); CHECK(DeviceCombination,Conflicts,0x30);
CHECK(DeviceCombination,Processing,0x38); CHECK(DeviceCombination,Intervals,0x40); static_assert(sizeof(DeviceCombination)==0x48);






} // namespace

namespace leaf {
void TerrainPatch_Clear_RP(void* self) {
    engine::graphics::Clear_Terrain_Patch(self);
}

void Clear_Planet_Rendering_RP(void*,void* object) {
    auto* planet=static_cast<PlanetObject*>(object); auto* data=planet->Planet;
    for(I32 count=data->Peers.Count;count!=0;count=data->Peers.Count) {
        auto* peer=data->Peers.Data[count-1].Object;
        if(peer) {
            auto* other=peer->Planet;
            for(I32 i=0;i<other->Peers.Count;++i) if(other->Peers.Data[i].Object==planet) {
                Erase_Entry_At_Index_GW(&other->Peers,i); break;
            }
        }
        Erase_Entry_At_Index_GW(&data->Peers,count-1);
    }
    for(I32 count=data->Routes.Count;count!=0;count=data->Routes.Count) {
        I32 index=count-1; TradeRouteLineClass_Clear_Render_OP(data->Routes.Data[index].Render);
        if(index>=0 && index<data->Routes.Count) {
            I32 remaining=data->Routes.Count-index-1;
            if(remaining) {
                if(data->Routes.Capacity&0x80000000u) std::memmove(data->Routes.Data+index,data->Routes.Data+count,static_cast<std::int64_t>(remaining)*sizeof(Route));
                else if(remaining>0) for(I32 i=0;i<remaining;++i)data->Routes.Data[index+i]=data->Routes.Data[count+i];
            }
            --data->Routes.Count;
        }
    }
    if(*engine::modes::Manager_Field<void*,0x38>()) {
        if(data->Ref180) {
            void* mode=static_cast<SceneContext*>(planet->Context)->Mode;
            // signature from call site 0x1403fee1c: rcx mode, full rax scene, slot 32.
            void* scene=Slot<void*(*)(void*)>(mode,32)(mode);
            if(scene) {
                // signature from call site 0x1403fee34: rcx scene, rdx reference, r8 scene vtable, slot 6.
                Slot<void(*)(void*,void*,void*)>(scene,6)(scene,data->Ref180,*static_cast<void**>(scene));
            }
            // signature from call site 0x1403fee47: rcx reference only, slot 1.
            Release(data->Ref180);
        }
        void* mode=static_cast<SceneContext*>(planet->Context)->Mode;
        // signature from call site 0x1403fee5f: rcx mode, rax scene, slot 32.
        void* scene=Slot<void*(*)(void*)>(mode,32)(mode);
        if(scene) {
            if(data->Ref190) {
                // signature from call site 0x1403fee83: rcx scene, rdx reference, r8 vtable, slot 6.
                Slot<void(*)(void*,void*,void*)>(scene,6)(scene,data->Ref190,*static_cast<void**>(scene));
                // signature from call site 0x1403fee96: rcx reference only, slot 1.
                Release(data->Ref190);
            }
            if(data->Ref188) {
                // signature from call site 0x1403feeb2: rcx scene, rdx reference, slot 6.
                Slot<void(*)(void*,void*)>(scene,6)(scene,data->Ref188);
                // signature from call site 0x1403feec4: rcx reference only, slot 1.
                Release(data->Ref188);
            }
            // Preserve the original's second test of Ref190, even though the normal path cleared it.
            if(data->Ref190) {
                // signature from call site 0x1403feee4: rcx scene, rdx Ref198, slot 6.
                Slot<void(*)(void*,void*)>(scene,6)(scene,data->Ref198);
                // signature from call site 0x1403feef6: rcx Ref198 only, slot 1.
                Release(data->Ref198);
            }
        }
    }
    Free_Raw_Array(data->ArrayC0); Free_Raw_Array(data->ArrayD8); data->State=0;
}
REIMPL_REPLACE(0x1403fec30,leaf::Clear_Planet_Rendering_RP);


} // namespace leaf

namespace {
struct ModifierTree {
    void* Head; U64 Count; float Value,Extra; Byte Flags[2]; Byte Padding[6];
};
CHECK(ModifierTree,Head,0); CHECK(ModifierTree,Count,8); CHECK(ModifierTree,Value,0x10);
CHECK(ModifierTree,Extra,0x14); CHECK(ModifierTree,Flags,0x18); static_assert(sizeof(ModifierTree)==0x20);
struct ModifierAggregate { ModifierTree Trees[11]; };
CHECK(ModifierAggregate,Trees,0); static_assert(sizeof(ModifierAggregate)==0x160);
struct ProductionType { Byte Unknown[0x4f0]; U32 Value; };
CHECK(ProductionType,Value,0x4f0);
struct ProductionObject { Byte Unknown[0x298]; void* Type; Byte Unknown2a0[0x84]; I32 Index; };
CHECK(ProductionObject,Type,0x298); CHECK(ProductionObject,Index,0x324);
struct ProductionValues { Byte Unknown[0x24]; U32 Time,Value; };
CHECK(ProductionValues,Time,0x24); CHECK(ProductionValues,Value,0x28);
} // namespace

namespace leaf {
void Compute_Production_Values_RP(void* self,void* output) {
    auto* object=static_cast<ProductionObject*>(self); auto* values=static_cast<ProductionValues*>(output);
    void* type=object->Type;
    if(Front_Entry_Is_Type_3C(type)) {
        void* entry=Entry_Value_At_Or_Null(object->Type,object->Index); if(entry)type=entry;
    }
    float base=Float_4E8_Per_Count_158(type,nullptr)*static_cast<float>(*engine::simulation::Synchronizer_Field<I32,0x20>());
    U32 ticks=static_cast<U32>(_mm_cvttss_si64(_mm_set_ss(base)));
    I32 random=foundation::random_integer(engine::simulation::Random_State_Field<U32>(),0,10);
    values->Time=static_cast<U32>(random)+ticks;
    float factor=collision::Object_Behavior_Factor(self,1);
    if(1.0f>factor)values->Time=static_cast<U32>(_mm_cvttss_si32(_mm_set_ss(static_cast<float>(values->Time)*factor+0.5f)));
    values->Value=static_cast<ProductionType*>(type)->Value;
    factor=collision::Object_Behavior_Factor(self,9);
    // rsp+0x20..0x180 is one aggregate: constructor 0x140535cb0 writes eleven 0x20-byte trees.
    // The reducer's rsp+0xe0 input is Trees[6], not a separate uninitialized local.
    ModifierAggregate modifiers;
    Construct_Eleven_Tree_Settings_LA(&modifiers); Merge_Object_Parameters_MC(self,&modifiers);
    void* greater; void* plus;
    greater=engine::modifiers::Float_Greater_Table(); plus=engine::modifiers::Float_Plus_Table();
    factor=factor*(Reduce_Float_Modifiers_OV(&modifiers.Trees[6],&plus,&greater)+1.0f);
    values->Time=factor>0.0f?static_cast<U32>(_mm_cvttss_si64(_mm_set_ss(static_cast<float>(values->Time)/factor))):0;
    factor=factor>0.0f?factor:0.0f; // MAXSS chooses its zero second operand for NaN.
    values->Value=static_cast<U32>(_mm_cvttss_si64(_mm_set_ss(factor*static_cast<float>(values->Value))));
    Destroy_Eleven_Trees_QQ(&modifiers);
}
REIMPL_REPLACE(0x14054cef0,leaf::Compute_Production_Values_RP);
} // namespace leaf

namespace {
struct HealingData { Byte Unknown[0x260]; void* TerrainBlob; void* SpaceBlob; };
CHECK(HealingData,TerrainBlob,0x260); CHECK(HealingData,SpaceBlob,0x268);
struct HealingObject { Byte Unknown[0x100]; HealingData* Data; Byte Unknown108[0x1b0]; SceneContext* Context; };
CHECK(HealingObject,Data,0x100); CHECK(HealingObject,Context,0x2b8);
} // namespace

namespace leaf {
std::uintptr_t ForceHealing_Remove_Blobs_RP(void* self,void* object,I32 force) {
    SpecialAbilityClass_Visit_Targets_MB(self,object,force);
    auto* owner=static_cast<HealingObject*>(object);
    // 0x14048f1e0's null-object and null-Data paths execute no calls or RAX writes.
    // These are incoming-RAX early returns under CODEX_INDIRECT rule 5, so return zero.
    // Every remaining path below overwrites that helper's RAX before returning.
    if(!owner || !owner->Data)return 0;
    auto* data=owner->Data;
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    U32 type;
    if(mode) {
        // signature from call site 0x1406fc2b5: rcx mode, eax read, slot 28.
        type=Slot<U32(*)(void*)>(mode,28)(mode);
        mode=*engine::modes::Manager_Field<void*,0x38>();
    } else type=*engine::modes::Manager_Field<U32,0x1c>();
    std::uintptr_t result=*engine::modes::Manager_Field<U32,0x1c>();
    if(type==1) {
        if(!data->TerrainBlob)return result;
        void* contextMode=owner->Context->Mode;
        // signature from call site 0x1406fc2ef: rcx context mode, edx computed mode type 1, rax scene, slot 32.
        void* scene=Slot<void*(*)(void*,U32)>(contextMode,32)(contextMode,type);
        if(!scene)return 0;
        void* root=SceneClass_Get_Root_LW(scene); if(!root)return 0;
        root=SceneClass_Get_Root_LW(scene);
        result=Remove_Reference_NT(root,data->TerrainBlob);
        if(data->TerrainBlob) {
            // signature from call site 0x1406fc33c: rcx blob only, slot 1; returned RAX passes through under rule 5.
            result=Slot<std::uintptr_t(*)(void*)>(data->TerrainBlob,1)(data->TerrainBlob);
            data->TerrainBlob=nullptr;
        }
        return result;
    }
    if(mode) {
        // signature from call site 0x1406fc35d: rcx mode, edx still first computed type, eax returned, slot 28.
        result=Slot<U32(*)(void*,U32)>(mode,28)(mode,type);
        mode=*engine::modes::Manager_Field<void*,0x38>();
    }
    if(result!=2 || !data->SpaceBlob || !mode)return result;
    // signature from call site 0x1406fc381: rcx mode only, rax scene, slot 32.
    void* scene=Slot<void*(*)(void*)>(mode,32)(mode);
    // signature from call site 0x1406fc38d: rcx scene, rdx scene vtable, rax backend, slot 15.
    void* backend=Slot<void*(*)(void*,void*)>(scene,15)(scene,*static_cast<void**>(scene));
    // signature from call site 0x1406fc39d: rcx backend, rdx blob, r8 backend vtable; RAX forwarded, slot 22.
    result=Slot<std::uintptr_t(*)(void*,void*,void*)>(backend,22)(backend,data->SpaceBlob,*static_cast<void**>(backend));
    if(data->SpaceBlob) {
        // signature from call site 0x1406fc3b3: rcx blob only, slot 1; RAX forwarded under rule 5.
        result=Slot<std::uintptr_t(*)(void*)>(data->SpaceBlob,1)(data->SpaceBlob);
        data->SpaceBlob=nullptr;
    }
    return result;
}
REIMPL_REPLACE(0x1406fc270,leaf::ForceHealing_Remove_Blobs_RP);
} // namespace leaf

namespace engine::ai {
bool Galactic_Player_Callback_667570(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Visible_Player_RP(p,in,const_cast<double*>(out)))!=0;}
}
