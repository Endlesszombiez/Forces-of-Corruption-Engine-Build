#include "game/modes/land_search.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/statics/static_templates.hpp"
#include "game/foundation/angle_wrap.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/players/index_lookup.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/leaf/leaf_aa/leaf_api_aa.hpp"
#include "game/render/galactic_camera.hpp"
#include "game/config/game_constants.hpp"
#include "game/modes/manager.hpp"
#include "game/events/batching.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/net/packet_handler.hpp"
#include "game/net/packet_filter.hpp"
#include "game/net/packet_pool.hpp"
// Recovery group px. Layouts and virtual signatures are checked against the image.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "leaf_api_px.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_at/leaf_api_at.hpp"
#include "game/leaf/leaf_bj/leaf_api_bj.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/leaf/leaf_pr/leaf_api_pr.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_nn/leaf_api_nn.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
#include "game/leaf/leaf_nx/leaf_api_nx.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/net/bit_stream.hpp"
#include "game/events/event.hpp"
#include "game/leaf/leaf_mm/leaf_api_mm.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/behaviors/behavior.hpp"
#include <Windows.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <xmmintrin.h>
#include <limits>

namespace leaf {void Get_Transform_Translation_Entry(void*,float*);}
namespace {
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
template<class F> F Slot(void* object,std::size_t slot) { return (*static_cast<F**>(object))[slot]; }
template<class T> struct Dynamic { void* VTable; T* Data; std::int32_t Count; std::uint32_t Flags; };
FIELD(Dynamic<void*>,VTable,0); FIELD(Dynamic<void*>,Data,8); FIELD(Dynamic<void*>,Count,0x10); FIELD(Dynamic<void*>,Flags,0x14);
std::int32_t Capacity(std::uint32_t flags) { return static_cast<std::int32_t>(flags<<1)>>1; }
// GameObjectTypeClass: collision layer and tread-distance multiplier in these bodies.
struct ObjectType { std::uint8_t Pad[0x169c]; std::int32_t Layer; std::uint8_t Pad16a0[0x4cc]; float TreadScale; };
FIELD(ObjectType,Layer,0x169c); FIELD(ObjectType,TreadScale,0x1b6c);
struct PairState { std::uint8_t Pad[0xc]; std::uint32_t OtherId; }; FIELD(PairState,OtherId,0xc);
struct Transform { float Rows[3][4]; }; static_assert(sizeof(Transform)==0x30);
struct PathPoint { float Position[3]; std::uint8_t Pad[0x28]; }; static_assert(sizeof(PathPoint)==0x34);
// LocomotorDataPackClass: path vector and previous/current world transforms.
struct Motion {
    std::uint8_t Pad[0xec]; float Speed; std::uint8_t PadF0[0x74];
    Transform Current,Previous; std::uint8_t Pad1c4[0x3c]; PathPoint* Begin; PathPoint* End;
    std::uint8_t Pad210[0x7c]; std::uint8_t PathFlag;
};
FIELD(Motion,Speed,0xec); FIELD(Motion,Current,0x164); FIELD(Motion,Previous,0x194); FIELD(Motion,Begin,0x200); FIELD(Motion,End,0x208); FIELD(Motion,PathFlag,0x28c);
// SpecialAbilityDataPackClass fields read by the flame thrower and effect removal.
struct AbilityData { std::uint8_t Pad[0x130]; std::uint32_t FlameActive; std::uint8_t Pad134[0x74]; Dynamic<void*> Effects,Targets; Dynamic<std::uint32_t> ValuesA,ValuesB; };
FIELD(AbilityData,FlameActive,0x130); FIELD(AbilityData,Effects,0x1a8); FIELD(AbilityData,Targets,0x1c0); FIELD(AbilityData,ValuesA,0x1d8); FIELD(AbilityData,ValuesB,0x1f0);
// GameObjectClass's byte behavior lookup table starts at +332 (140395ac0).
struct BehaviorTable { std::uint8_t Pad[0x332]; std::int8_t Indices[0x54]; };
FIELD(BehaviorTable,Indices,0x332);
const std::int8_t* Behavior_Indices(GameObjectClass* object) { return reinterpret_cast<BehaviorTable*>(object)->Indices; }
// GameObjectClass fields are shared; these casts only select the local views.
AbilityData* Abilities(GameObjectClass* object) { return reinterpret_cast<AbilityData*>(object->SpecialAbilityData); }
ObjectType* Type(GameObjectClass* object) { return reinterpret_cast<ObjectType*>(object->Type); }
Motion* Movement(GameObjectClass* object) { return reinterpret_cast<Motion*>(object->LocomotorData); }
// GameObjectClass slot 2, 140395ac0: IRootClass::Get_Interface(id).
void* Interface(GameObjectClass* object,std::int32_t id) { return object->Get_Interface(id); }
// LocomotorCommonClass slot 53 (14042cc60), FleetLocomotorBehaviorClass 14013b7d0.
bool Is_Moving(void* locomotor) { return Slot<bool(*)(void*)>(locomotor,53)(locomotor); }
// LocomotorCommonClass slot 54 (14042cd30), fleet 14013b7d0.
bool Is_Turning(void* locomotor) { return Slot<bool(*)(void*)>(locomotor,54)(locomotor); }
float Speed(void* type,void* object) { return collision::Collision_Type_Speed(type,object); }
float Root(float value) { return foundation::Square_Root(value); }
// Original name unknown: pair of object IDs, speed thresholds, remaining selections.
struct PairSelection { std::uint8_t Pad[0x7c]; std::uint32_t First,Second; float FirstLimit,SecondLimit; std::uint8_t Pad8c[0x20]; std::uint32_t Selected; std::int32_t Remaining; };
FIELD(PairSelection,First,0x7c); FIELD(PairSelection,Second,0x80); FIELD(PairSelection,FirstLimit,0x84); FIELD(PairSelection,SecondLimit,0x88); FIELD(PairSelection,Selected,0xac); FIELD(PairSelection,Remaining,0xb0);
struct ModeRegistry { std::uint8_t Pad[0x18]; void* Registry; }; FIELD(ModeRegistry,Registry,0x18);
void* Registry() { return (*engine::modes::Manager_Field<ModeRegistry*,0x38>())->Registry; }
// TreadScrollBehaviorClass, RTTI 1408af1c0; update 140629760.
struct Treads { std::uint8_t Pad[0x40]; float LeftOffset,RightOffset; void* Model; std::int32_t Owner; std::uint8_t Pad54[4]; void* Left; void* Right; float Radius; std::int32_t Revision,Parameter; };
FIELD(Treads,LeftOffset,0x40); FIELD(Treads,RightOffset,0x44); FIELD(Treads,Model,0x48); FIELD(Treads,Owner,0x50); FIELD(Treads,Left,0x58); FIELD(Treads,Right,0x60); FIELD(Treads,Radius,0x68); FIELD(Treads,Revision,0x6c); FIELD(Treads,Parameter,0x70);
// alShaderInstance/alD3dEffectInstance slots 13,14,16,20: 14017d070/14018ce90,
// 14018ce70, 14018b770, 1401b56e0/14018b8d0. Slot 14 returns a full pointer difference.
std::int32_t Shader_Revision(void* shader) { return static_cast<std::int32_t>(Slot<std::uintptr_t(*)(void*)>(shader,13)(shader)); }
std::int32_t Shader_Count(void* shader) { return static_cast<std::int32_t>(Slot<std::intptr_t(*)(void*)>(shader,14)(shader)); }
const char* Shader_Name(void* shader,std::int32_t index) { return Slot<const char*(*)(void*,std::int32_t)>(shader,16)(shader,index); }
void Shader_Set(void* shader,std::int32_t index,const float* value) { Slot<std::uintptr_t(*)(void*,std::int32_t,const float*)>(shader,20)(shader,index,value); }
float Wrap_UV(float value) {
    if(value>1.0f) return reimpl::original<float(*)(float,float)>(0x140782638)(value-1.0f,1.0f)+0.0f;
    if(value<0.0f) return 1.0f-reimpl::original<float(*)(float,float)>(0x140782638)(0.0f-value,1.0f);
    return value;
}
// Apply one inlined DynamicVector<GameObject*> erase with the native overlap direction.
void Erase_Target(AbilityData* data,std::int32_t index,std::int32_t source) {
    auto& v=data->Targets;
    if(index>=v.Count) return;
    const auto count=static_cast<std::uint32_t>(v.Count-index-1);
    if(count) {
        if(v.Flags&0x80000000u) std::memmove(v.Data+index,v.Data+source,static_cast<std::size_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(count)))*8);
        else if(static_cast<std::int32_t>(count)>0) {
            if(index>source) { std::int64_t from=v.Count-1,to=static_cast<std::int32_t>(static_cast<std::uint32_t>(index)-1+count); for(std::uint32_t n=count;n;--n) v.Data[to--]=v.Data[from--]; }
            else { for(std::uint32_t n=0;n<count;++n) v.Data[static_cast<std::int64_t>(index)+n]=v.Data[static_cast<std::int64_t>(index)+n+1]; }
        }
    }
    --v.Count;
}
// LightningEffectClass primary RefCountClass slot 1 -> 1401f92c0.
std::uintptr_t Remove_Effect(AbilityData* data,std::int32_t index,std::int32_t source,bool checked) {
    if(checked && index>=data->Effects.Count) return 0;
    std::uintptr_t result=reinterpret_cast<std::uintptr_t>(data->Effects.Data);
    if(data->Effects.Data[index]) {
        result=reimpl::original<std::uintptr_t(*)(void*)>(0x1407dcd00)(data->Effects.Data[index]);
        void** storage=data->Effects.Data; void* effect=storage[index];
        if(effect) { result=Slot<std::uint32_t(*)(void*)>(effect,1)(effect); storage[index]=nullptr; }
    }
    if(index<data->Effects.Count) {
        result=leaf::Move_Lightning_References_PF(&data->Effects,index,source,static_cast<std::uint32_t>(data->Effects.Count-index-1));
        --data->Effects.Count;
    }
    return result;
}
#undef FIELD
} // namespace

namespace leaf {
bool Select_Collision_Pair_PX(void* self) {
    auto* selection=static_cast<PairSelection*>(self);
    if(!selection->Remaining) return true;
    selection->Selected=0x3fffff;
    if(selection->First==0x3fffff || selection->Second==0x3fffff) return false;
    auto* a=static_cast<GameObjectClass*>(collision::Find_Object_By_Id(Registry(),selection->First));
    auto* b=static_cast<GameObjectClass*>(collision::Find_Object_By_Id(Registry(),selection->Second));
    if(!a || !b || !a->Type || !b->Type) return false;
    auto* mode=game::Active_Game_Mode(); void* system=mode->VTable->Unknown_Slot_70(mode);
    if(!system) return false;
    std::uint8_t flag[8]; flag[0]=0; // Original home-space local at +60, next local +68.
    float sa=Scaled_Movement_Speed_PS(a->Type,a);
    float sb=Scaled_Movement_Speed_PS(b->Type,b);
    constexpr float fallback_speed=0.05f; // 0x140a44444
    if(!(sa>0.0f)) sa=fallback_speed;
    if(!(sb>0.0f)) sb=fallback_speed;
    std::uint32_t chosen;
    if(sa>selection->FirstLimit) {
        const float speed=Speed(b->Type,b);
        if(!(sb>Minimum_Collision_Speed_OK(system,speed,b,flag))) return false;
        chosen=selection->First;
    } else {
        if(!(sb>selection->SecondLimit)) return false;
        const float speed=Speed(a->Type,a);
        if(!(sa>Minimum_Collision_Speed_OK(system,speed,a,flag))) return false;
        chosen=selection->Second;
    }
    --selection->Remaining; selection->Selected=chosen; return false;
}
REIMPL_REPLACE(0x140681d30,leaf::Select_Collision_Pair_PX);

bool Objects_Can_Separate_PX(void* first,void* second) {
    auto* a=static_cast<GameObjectClass*>(first); auto* b=static_cast<GameObjectClass*>(second);
    if(Behavior_Indices(a)[0x36]!=-1 && !Key_Absent_From_Owner_List(Interface(a,0x36),reinterpret_cast<std::uintptr_t>(b))) return false;
    if(Behavior_Indices(b)[0x36]!=-1 && !Key_Absent_From_Owner_List(Interface(b,0x36),reinterpret_cast<std::uintptr_t>(a))) return false;
    if(Behavior_Indices(a)[0x51]!=-1 && a->GarrisonData && reinterpret_cast<PairState*>(a->GarrisonData)->OtherId==static_cast<std::uint32_t>(b->Unknown50)) return false;
    if(Behavior_Indices(b)[0x51]!=-1 && b->GarrisonData && reinterpret_cast<PairState*>(b->GarrisonData)->OtherId==static_cast<std::uint32_t>(a->Unknown50)) return false;
    GameObjectClass* special=nullptr; GameObjectClass* other=nullptr;
    if(Type(a)->Layer==5) { special=a; other=b; } else if(Type(b)->Layer==5) { special=b; other=a; }
    if(special && Behavior_Indices(special)[0x16]==-1 && static_cast<std::uint32_t>(Type(other)->Layer-8)<=1) {
        float trig[2]; auto* direction=Degrees_To_Cos_Sin_LB_Entry(&special->Unknown84,trig);
        float input[4]={direction[0],direction[1],0.0f,0.0f}; float output[4];
        Compute_Avoidance_PR(output,special,input,other,1.0f);
        if(output[0]==0.0f && output[1]==0.0f && output[2]==0.0f) return false;
    }
    float left[8],right[8]; Construct_Rotated_Bounds_KR(a,left); Construct_Rotated_Bounds_KR(b,right);
    return Box_Overlap_Fraction(left,right)>*engine::config::Game_Constants_Field<float,0x14dc>();
}
REIMPL_REPLACE(0x140686500,leaf::Objects_Can_Separate_PX);

bool PersonalFlameThrowerAbilityClass_Activate_PX(void* self,void* source,void* target) {
    // PersonalFlameThrowerAbilityClass slot 5 -> 140705cd0 reads source and target.
    if(!Slot<bool(*)(void*,void*,void*)>(self,5)(self,source,target)) return false;
    auto* object=static_cast<GameObjectClass*>(source); auto* data=Abilities(object);
    if(!data) return false;
    if(data->FlameActive) return true;
    void* locomotor=Interface(object,1); if(locomotor && Is_Moving(locomotor)) return false;
    auto* effective=static_cast<GameObjectClass*>(target);
    if(gameobject::Has_Link_Object_With_Byte_348(effective)) effective=reinterpret_cast<GameObjectClass*>(effective->Unknown2B0);
    if(!Check_Target_With_Script_Override(self,source,effective,nullptr)) return false;
    if(Check_Target_Exclusion_With_Script_Override(self,source,effective,nullptr)) return false;
    Apply_Named_Object_Effect(self,source,target,0,0);
    Count_Selected_Behaviors_PU(source,1,1); Abilities(object)->FlameActive=1;
    Set_Interface_46_Value(object,0x10); return true;
}
REIMPL_REPLACE(0x140705bb0,leaf::PersonalFlameThrowerAbilityClass_Activate_PX);

std::uintptr_t ForceLightningAbilityClass_Remove_Target_PX(void*,void* source,void* target) {
    if(!source || !target) return 0;
    auto* data=Abilities(static_cast<GameObjectClass*>(source)); if(!data) return 0;
    const auto original=data->Targets.Count;
    for(std::int32_t i=original-1,from=original;i>=0;--i,--from) {
        if(data->Targets.Data[i]!=target) continue;
        Erase_Target(data,i,from); Erase_Dword_Vector_BP(&data->ValuesA,i); Erase_Dword_Vector_BP(&data->ValuesB,i);
        Remove_Effect(data,i,from,true);
    }
    if(original<=0) return 0;
    const auto count=static_cast<std::uint32_t>(data->Targets.Count);
    if(original!=data->Targets.Count && !count) return Count_Selected_Behaviors_PU(source,0,1);
    return count;
}
REIMPL_REPLACE(0x1406fd3d0,leaf::ForceLightningAbilityClass_Remove_Target_PX);

std::uintptr_t HackAbilityClass_Remove_Target_PX(void* self,void* source,void* target) {
    if(!source) return 0; auto* object=static_cast<GameObjectClass*>(source); void* affected=source; std::uintptr_t result=0;
    if(Behavior_Indices(object)[0x16]!=-1 && object->TeamData) {
        // HackAbilityClass/RepairAbilityClass slot 11 -> 140701ad0, (self, source).
        affected=Slot<void*(*)(void*,void*)>(self,11)(self,source); result=reinterpret_cast<std::uintptr_t>(affected); if(!affected) return result;
    }
    auto* data=Abilities(object); if(!data) return result;
    auto remaining=data->Targets.Count;
    for(std::int32_t i=remaining-1,from=remaining;i>=0;--i,--from) {
        result=reinterpret_cast<std::uintptr_t>(data->Targets.Data);
        if(data->Targets.Data[i]!=target) continue;
        Erase_Target(data,i,from); Erase_Dword_Vector_BP(&data->ValuesA,i); Erase_Dword_Vector_BP(&data->ValuesB,i);
        result=Remove_Effect(data,i,from,false);
    }
    if(remaining>0) remaining=data->Targets.Count;
    if(!remaining) return Count_Selected_Behaviors_PU(affected,0,1);
    return result;
}
REIMPL_REPLACE(0x140701860,leaf::HackAbilityClass_Remove_Target_PX);

std::uint32_t TreadScrollBehaviorClass_Update_PX(void* self,void* object,std::uint32_t frame) {
    static_cast<BehaviorClass*>(self)->BehaviorClass::Update(static_cast<GameObjectClass*>(object),static_cast<std::int32_t>(frame));
    auto* tread=static_cast<Treads*>(self); auto* obj=static_cast<GameObjectClass*>(object); auto* motion=Movement(obj);
    const Transform* current=motion ? &motion->Current : reinterpret_cast<Transform*>(&obj->Unknown248);
    const Transform* previous=motion ? &motion->Previous : reinterpret_cast<Transform*>(&obj->Unknown248);
    const float scale=Type(obj)->TreadScale;
    const float nx=-current->Rows[0][1],ny=-current->Rows[1][1],nz=-current->Rows[2][1];
    const auto delta=[&](float radius) {
        float before[3],after[3];
        for(int row=0;row<3;++row) {
            before[row]=((radius*previous->Rows[row][0]+previous->Rows[row][1]*0.0f)+previous->Rows[row][2]*0.0f)+previous->Rows[row][3];
            after[row]=((current->Rows[row][1]*0.0f+radius*current->Rows[row][0])+current->Rows[row][2]*0.0f)+current->Rows[row][3];
        }
        return (((after[1]-before[1])*ny+nx*(after[0]-before[0]))+(after[2]-before[2])*nz)*scale;
    };
    tread->LeftOffset=delta(tread->Radius)+tread->LeftOffset;
    tread->RightOffset=delta(-tread->Radius)+tread->RightOffset;
    tread->LeftOffset=Wrap_UV(tread->LeftOffset); tread->RightOffset=Wrap_UV(tread->RightOffset);
    void* model=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(obj->Unknown2A0));
    if(model!=tread->Model || tread->Owner!=obj->OwnerIndex) { tread->Model=model; tread->Owner=obj->OwnerIndex; Find_Tread_Shaders_PR(self,model); tread->Revision=-1; }
    void* shader=tread->Left ? tread->Left : tread->Right;
    if(shader && Shader_Revision(shader)!=tread->Revision) {
        tread->Revision=Shader_Revision(shader); tread->Parameter=-1;
        for(std::int32_t i=0;i<Shader_Count(shader);++i) {
            const char* name=Shader_Name(shader,i);
            if(!foundation::Compare_Case_Insensitive(name,"UVOffset")) { tread->Parameter=i; break; }
        }
    }
    if(tread->Left && tread->Parameter!=-1) { float value[4]={tread->LeftOffset,0,0,0}; Shader_Set(tread->Left,tread->Parameter,value); }
    if(tread->Right && tread->Parameter!=-1) { float value[4]={tread->RightOffset,0,0,0}; Shader_Set(tread->Right,tread->Parameter,value); }
    return 0;
}
REIMPL_REPLACE(0x140629760,leaf::TreadScrollBehaviorClass_Update_PX);
} // namespace leaf

namespace {
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
// BomberStateType (140492340/140492560): timeout state and three dynamic vectors.
struct BomberState {
    std::uint8_t Enabled,Pending,Pad02[2]; std::int32_t Deadline,Duration,Start;
    float Penalty,Base,Multiplier; std::uint8_t Pad1c[4]; void* Type; std::uint8_t Flag,Pad29[7];
    Dynamic<void*> Objects,Targets; Dynamic<std::uint32_t> States;
};
FIELD(BomberState,Enabled,0); FIELD(BomberState,Pending,1); FIELD(BomberState,Deadline,4); FIELD(BomberState,Duration,8); FIELD(BomberState,Start,0xc); FIELD(BomberState,Penalty,0x10); FIELD(BomberState,Base,0x14); FIELD(BomberState,Multiplier,0x18); FIELD(BomberState,Type,0x20); FIELD(BomberState,Flag,0x28); FIELD(BomberState,Objects,0x30); FIELD(BomberState,Targets,0x48); FIELD(BomberState,States,0x60); static_assert(sizeof(BomberState)==0x78);
struct BomberManager { std::uint8_t Enabled,Pad01[7]; void* Mode; std::int32_t Player,Duration; Dynamic<BomberState> States; };
FIELD(BomberManager,Enabled,0); FIELD(BomberManager,Mode,8); FIELD(BomberManager,Player,0x10); FIELD(BomberManager,Duration,0x14); FIELD(BomberManager,States,0x18);
template<class T> std::uintptr_t Free_Dynamic(Dynamic<T>& v,std::uintptr_t previous=0) {
    if(!v.Data) return previous;
    if(v.Flags&0x80000000u) return static_cast<std::uint32_t>(HeapFree(GetProcessHeap(),0,v.Data));
    return reimpl::original<std::uintptr_t(*)(void*)>(0x140769c94)(v.Data);
}
// Native copy assignment, no header declaration in its owning group.
void Copy_Bomber(BomberState* destination,BomberState* source) { reimpl::original<BomberState*(*)(BomberState*,BomberState*)>(0x140492560)(destination,source); }
// EventClass intrusive queue, as popped by 1403b03e0.
struct EventQueue { void* VTable; EventClass* First; EventClass* Last; std::int32_t Count; };
FIELD(EventQueue,First,8); FIELD(EventQueue,Last,0x10); FIELD(EventQueue,Count,0x18);
struct Player { std::uint8_t Pad[0x4c]; std::int32_t Id; std::uint8_t Pad50[0x18]; void* Faction; std::uint8_t Pad70[0x14]; std::int32_t MaxLevel; };
FIELD(Player,Id,0x4c); FIELD(Player,Faction,0x68); FIELD(Player,MaxLevel,0x84);
struct SelectionRecord { std::uint32_t Id; std::int32_t Owner,Index; };
FIELD(SelectionRecord,Id,0); FIELD(SelectionRecord,Owner,4); FIELD(SelectionRecord,Index,8);
struct LinkedNode { std::uint8_t Pad[8]; LinkedNode* Next; std::uint8_t Pad10[8]; void* Value; };
FIELD(LinkedNode,Next,8); FIELD(LinkedNode,Value,0x18);
struct CachedList { std::uint8_t Pad[0x10]; LinkedNode* First; std::uint8_t Pad18[0x18]; std::int32_t Count; std::uint8_t Pad34[4]; std::int32_t Index; std::uint8_t Pad3c[4]; LinkedNode* Current; };
FIELD(CachedList,First,0x10); FIELD(CachedList,Count,0x30); FIELD(CachedList,Index,0x38); FIELD(CachedList,Current,0x40);
struct BomberType { std::uint8_t Pad[0x650]; std::int32_t Kind; std::uint8_t Pad654[0x324]; struct TypePair* Pairs; std::int32_t Count; std::uint8_t Pad984[0x1604]; void* Ability; float Weight; };
struct TypePair { void* Key; BomberType* Type; }; static_assert(sizeof(TypePair)==16);
FIELD(BomberType,Kind,0x650); FIELD(BomberType,Pairs,0x978); FIELD(BomberType,Count,0x980); FIELD(BomberType,Ability,0x1f88); FIELD(BomberType,Weight,0x1f90);
struct FactionBombing { std::uint8_t Pad[0x20a8]; std::uint8_t Enabled; std::uint8_t Pad20a9[0xa4f]; void* Ability; };
FIELD(FactionBombing,Enabled,0x20a8); FIELD(FactionBombing,Ability,0x2af8);
struct PlayerArray { void** First; void** Last; }; FIELD(PlayerArray,First,0); FIELD(PlayerArray,Last,8);
std::int32_t Player_Count() { auto* a=::players::Primary_Field<PlayerArray>(); return static_cast<std::int32_t>(a->Last-a->First); }

#undef FIELD
} // namespace
namespace leaf {
bool Load_Bomber_Manager_PX(void* self,void* input) {
    auto* manager=static_cast<BomberManager*>(self); auto* reader=static_cast<ChunkReaderClass*>(input);
    auto& v=manager->States; const auto capacity=Capacity(v.Flags);
    if(v.Data) { if(v.Flags&0x80000000u) HeapFree(GetProcessHeap(),0,v.Data); else Delete_Bomber_States_PO(v.Data,3); v.Flags&=0x80000000u; v.Data=nullptr; v.Count=0; }
    Resize_Bomber_States_PR(&v,capacity,0,1);
    std::int32_t record=0,modeId=-1,size=0;
    while(reader->Open_Chunk()) {
        const auto id=reader->Cur_Chunk_Id();
        if(id==5) {
            while(reader->Open_Micro_Chunk()) {
                switch(reader->Cur_Micro_Chunk_Id()) {
                    case 0: reader->Read(&manager->Enabled,1,nullptr); break;
                    case 1: reader->Read(&modeId,4,nullptr); break;
                    case 2: reader->Read(&manager->Player,4,nullptr); break;
                    case 3: reader->Read(&manager->Duration,4,nullptr); break;
                    case 6: reader->Read(&size,4,nullptr); break;
                    default: break;
                }
                reader->Close_Micro_Chunk();
            }
            Resize_Bomber_States_PR(&v,size,1,1);
        } else if(id==4) Load_Data_Vectors_NN(v.Data+record++,reader);
        reader->Close_Chunk();
    }
    manager->Mode=Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),modeId); return true;
}
REIMPL_REPLACE(0x1404947a0,leaf::Load_Bomber_Manager_PX);

void Pack_Queued_Events_PX(void* self) { events::Pack_Outgoing_Events(self); }
REIMPL_REPLACE(0x1403b03e0,leaf::Pack_Queued_Events_PX);
} // namespace leaf

namespace leaf {
std::uintptr_t Initialize_Bomber_Manager_PX(void* self,void* modeObject) {
    auto* manager=static_cast<BomberManager*>(self);
    if(manager->Enabled) Release_Owned_Buffer(self);
    auto* mode=static_cast<game::GameModeClass*>(modeObject);
    if(!mode) return 0;
    const auto submode=mode->Get_Sub_Mode_Type();
    if(submode!=game::SubGameModeType::Land) return static_cast<std::uint32_t>(submode);
    const auto frameRate=*engine::simulation::Synchronizer_Field<std::int32_t,0x20>();
    manager->Mode=mode;
    manager->Duration=static_cast<std::int32_t>(_mm_cvttss_si64(_mm_set_ss(static_cast<float>(frameRate)* *engine::config::Game_Constants_Field<float,0x11e80>())));
    void* faction=First_Element_With_Flag_108((&engine::factions::Primary())); if(!faction) return 0;
    auto* player=reinterpret_cast<Player*>(leaf_c::Find_By_Key68(::players::Primary_Field<leaf_c::KeyedArrayOwner>(),faction)); if(!player) return 0;
    manager->Player=player->Id;
    BomberState initial; Initialize_Bomber_State_PF(&initial);
    const auto playerCount=Player_Count();
    for(std::int32_t i=0;i<playerCount;++i) {
        auto& v=manager->States; auto index=v.Count; const auto cap=Capacity(v.Flags);
        if(index>=cap) { const auto step=cap/10<10?10:cap/10; Resize_Bomber_States_PR(&v,cap+step,0,1); index=v.Count; }
        v.Count=index+1; Copy_Bomber(v.Data+index,&initial);
    }
    manager->Enabled=1;
    auto* owner=static_cast<ModeRegistry*>(leaf_c::Item_After_Match(engine::modes::Manager_Field<leaf_c::PointerArrayOwner,0x0>(),manager->Mode));
    if(!owner) {
        for(std::int32_t i=0;i<Player_Count();++i) {
            auto* p=::players::Native_Index_Lookup<Player*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),i);
            auto* definition=static_cast<FactionBombing*>(p->Faction);
            if(definition->Enabled==1 && definition->Ability) {
                auto& state=manager->States.Data[i]; state.Enabled=1; state.Pending=0; state.Flag=0;
                state.Type=definition->Ability; state.Duration=manager->Duration;
                // The mode's frame counter is +10, distinct from the object registry +18.
                struct Frame { std::uint8_t Pad[0x10]; std::int32_t Value; }; static_assert(offsetof(Frame,Value)==0x10);
                state.Deadline=static_cast<Frame*>(manager->Mode)->Value+state.Duration;
            }
        }
    } else {
        auto* selection=static_cast<SelectionRecord*>(Get_Head_If_Count_Entry(owner->Registry));
        void* planet=reimpl::original<void*(*)(void*,void*,std::uint32_t)>(0x14028aa50)(engine::modes::Manager_Field<void,0x0>(),manager->Mode,selection->Id);
        auto* list=static_cast<CachedList*>(Record72_At_Index_Entry(static_cast<ModeRegistry*>(manager->Mode)->Registry,selection->Index));
        float weight=0.0f;
        const auto bound=list->Count; auto* current=list->Current; auto cached=list->Index;
        for(std::int32_t i=0;i<bound;++i) {
            if(i==cached+1) { list->Index=++cached; current=current->Next; list->Current=current; }
            else if(i!=cached) {
                current=list->First; list->Current=current; cached=0; list->Index=0;
                while(cached<i) { current=current->Next; list->Current=current; list->Index=++cached; }
            }
            // The source stores a RefPtr<GameObjectClass> at node +18.
            auto* ref=static_cast<GameObjectClass*>(current->Value);
            struct BombObject { std::uint8_t Pad[0x280]; BomberType* Type; }; static_assert(offsetof(BombObject,Type)==0x280);
            auto* type=static_cast<BombObject*>(static_cast<void*>(ref))->Type;
            struct WeightType { std::uint8_t Pad[0x73]; std::uint8_t Enabled; std::uint8_t Pad74[0x1f1c]; float Weight; };
            static_assert(offsetof(WeightType,Enabled)==0x73); static_assert(offsetof(WeightType,Weight)==0x1f90);
            auto* w=reinterpret_cast<WeightType*>(type); if(w->Enabled) weight=weight+w->Weight;
        }
        auto* groups=static_cast<Dynamic<GameObjectClass*>*>(::statics::Field_Subobject_Or_Null<0xb8, 0xc0>(planet));
        Dynamic<GameObjectClass*> objects; engine::modes::Install_Vector_Table(&objects,engine::modes::Vector_Kind::Object_Pointers); objects.Data=nullptr; objects.Count=0; objects.Flags=0;
        std::int32_t count=0; BomberType* selected=nullptr; bool found=false;
        const auto groupCount=groups->Count;
        for(std::int32_t i=0;i<groupCount;++i) {
            auto* group=groups->Data[i]; if(group->OwnerIndex!=selection->Owner) continue;
            Append_Contained_Objects_CF(group,&objects,1); const auto objectCount=objects.Count;
            for(std::int32_t j=0;j<objectCount;++j) {
                auto* object=objects.Data[j]; auto* type=static_cast<BomberType*>(object->Type);
                if(type->Kind==1) { selected=type; found=true; ++count; continue; }
                auto* ownerPlayer=::players::Native_Index_Lookup<Player*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),group->OwnerIndex);
                const auto maximum=ownerPlayer->MaxLevel;
                for(std::int32_t level=0;level<=maximum;++level) {
                    const auto total=reimpl::original<std::int32_t(*)(void*,std::int32_t)>(0x140373fd0)(object->Type,level);
                    for(std::int32_t k=0;k<total;++k) {
                        auto* nested=reimpl::original<BomberType*(*)(void*,std::int32_t,std::int32_t)>(0x140373ee0)(object->Type,level,k);
                        if(!nested) continue;
                        const auto pairCount=nested->Count;
                        for(std::int32_t n=0;n<pairCount;++n) { auto* candidate=nested->Pairs[n].Type; if(candidate->Kind==1) { selected=candidate; found=true; ++count; } }
                    }
                }
            }
        }
        if(groupCount>0 && found) {
            if(count<3) count=3;
            auto& state=manager->States.Data[selection->Owner]; state.Base=weight; state.Enabled=1; state.Pending=0; state.Flag=0;
            const float penalty=static_cast<float>(static_cast<std::int32_t>(static_cast<std::uint32_t>(count)/3)-1)* *engine::config::Game_Constants_Field<float,0x11e88>();
            state.Penalty=penalty; float multiplier=(weight+1.0f)-penalty; if(!(multiplier>0.0f)) multiplier=0.0f; state.Multiplier=multiplier;
            const auto minimum=_mm_cvttss_si32(_mm_set_ss(static_cast<float>(frameRate)* *engine::config::Game_Constants_Field<float,0x11e84>()));
            const auto scaled=_mm_cvttss_si32(_mm_set_ss(static_cast<float>(static_cast<std::uint32_t>(manager->Duration))*multiplier));
            state.Duration=scaled>minimum?scaled:minimum; state.Type=selected->Ability;
            struct Frame { std::uint8_t Pad[0x10]; std::int32_t Value; }; static_assert(offsetof(Frame,Value)==0x10);
            state.Deadline=static_cast<Frame*>(manager->Mode)->Value+state.Duration;
            state.Start=static_cast<Frame*>(manager->Mode)->Value;
        }
        engine::modes::Delete_Object_Pointers(&objects,0);
    }
    // Preserve the final cleanup call result, including the native HeapFree tail jump.
    auto result=Free_Dynamic(initial.States); result=Free_Dynamic(initial.Targets,result);
    return Free_Dynamic(initial.Objects,result);
}
REIMPL_REPLACE(0x140493d50,leaf::Initialize_Bomber_Manager_PX);
} // namespace leaf

namespace {
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
// CameraTrack's +160 mode comes from 14049ebb0's game-mode argument.
struct CameraTrack { std::uint8_t Pad[0xa8]; float Rotation[3],Position[3]; std::uint8_t PadC0[0x8c]; std::uint32_t Frame,Ticks,KeyTime; std::uint8_t Pad158[8]; game::GameModeClass* Mode; };
FIELD(CameraTrack,Rotation,0xa8); FIELD(CameraTrack,Position,0xb4); FIELD(CameraTrack,Frame,0x14c); FIELD(CameraTrack,Ticks,0x150); FIELD(CameraTrack,KeyTime,0x154); FIELD(CameraTrack,Mode,0x160);
struct TacticalCamera { std::uint8_t Pad[0x24]; float Rotation[3]; std::uint8_t Pad30[0xa4]; float X; std::uint8_t PadD8[0xc]; float Y; std::uint8_t PadE8[0xc]; float Z; };
FIELD(TacticalCamera,Rotation,0x24); FIELD(TacticalCamera,X,0xd4); FIELD(TacticalCamera,Y,0xe4); FIELD(TacticalCamera,Z,0xf4);
struct DefaultCamera { std::uint8_t Pad[0xc]; float Rotation[3]; void* TransformOwner; };
FIELD(DefaultCamera,Rotation,0xc); FIELD(DefaultCamera,TransformOwner,0x18);
// Camera position key: 84 bytes, exactly the original rbp-80..rbp-2c local.
struct PositionKey { float Position[3],Tangents[6]; std::uint32_t Time,Enabled; std::int32_t Previous,Next; std::uint32_t Flag; float Ease[5]; std::uint32_t Limit; std::uint8_t Options[3],Pad53; };
FIELD(PositionKey,Position,0); FIELD(PositionKey,Tangents,0xc); FIELD(PositionKey,Time,0x24); FIELD(PositionKey,Enabled,0x28); FIELD(PositionKey,Previous,0x2c); FIELD(PositionKey,Next,0x30); FIELD(PositionKey,Flag,0x34); FIELD(PositionKey,Ease,0x38); FIELD(PositionKey,Limit,0x4c); FIELD(PositionKey,Options,0x50); static_assert(sizeof(PositionKey)==0x54);
struct IdRange { std::uint32_t* First; std::uint32_t* Last; }; FIELD(IdRange,First,0); FIELD(IdRange,Last,8);
// The path vector occupies +200 of LocomotorDataPackClass.
void* Path(Motion* motion) { return &motion->Begin; }
// LocomotorCommonClass slot63 14042c9f0, fleet 14042c630: result is out.
float* Heading(void* locomotor,float* out) { return Slot<float*(*)(void*,float*,std::uint8_t)>(locomotor,63)(locomotor,out,0); }
#undef FIELD
} // namespace
namespace leaf {
std::uint32_t Return_Camera_To_Current_PX(void* self,float seconds) {
    auto* track=static_cast<CameraTrack*>(self); if(!track->Mode) return 0;
    // GameModeClass slot61: land/space 1403b8190 -> TacticalCameraControllerClass;
    // galactic 14017d070 returns null, base slot is pure.
    auto* camera=Slot<TacticalCamera*(*)(void*)>(track->Mode,61)(track->Mode);
    float position[3]={0.0f,0.0f,1.0f},rotation[3]={0.0f,0.0f,0.0f};
    if(camera) {
        leaf::Set_Clamped_Fraction_Lerp_AA(camera,1.0f,1);
        TacticalCameraControllerClass_Update_Transform_NX(camera);
        position[0]=camera->X; position[1]=camera->Y; position[2]=camera->Z;
        std::memcpy(rotation,camera->Rotation,sizeof rotation);
    } else if(auto* fallback=engine::graphics::Galactic_Camera<DefaultCamera>()) {
        leaf::Get_Transform_Translation_Entry(fallback->TransformOwner,position);
        fallback=engine::graphics::Galactic_Camera<DefaultCamera>(); std::memcpy(rotation,fallback->Rotation,sizeof rotation);
    }
    Reset_Camera_Track_PU(self); track->KeyTime=0;
    PositionKey key; std::memcpy(key.Position,track->Position,sizeof key.Position); for(auto& value:key.Tangents) value=0.0f;
    key.Time=0; key.Enabled=1; key.Previous=-1; key.Next=-1; key.Flag=0;
    const float ease[]{0.5f,0.0f,0.0f,0.25f}; std::memcpy(key.Ease,ease,sizeof ease); key.Ease[4]=0.25f;
    key.Limit=300; key.Options[0]=0; key.Options[1]=0; key.Options[2]=0;
    Insert_Position_Key(self,&key);
    PositionKey rotationKey=key; std::memcpy(rotationKey.Position,track->Rotation,sizeof rotationKey.Position); Insert_Rotation_Key(self,&rotationKey);
    auto time=static_cast<std::uint32_t>(_mm_cvttss_si32(_mm_set_ss(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*seconds)));
    if(time==track->KeyTime) ++time;
    rotationKey.Time=time; key=rotationKey; std::memcpy(key.Position,position,sizeof position); Insert_Position_Key(self,&key);
    std::memcpy(rotationKey.Position,rotation,sizeof rotation); Insert_Rotation_Key(self,&rotationKey);
    Set_Registry_Value_And_Scaled(&track->Frame,100000.0f); return track->Ticks;
}
REIMPL_REPLACE(0x1404ac1d0,leaf::Return_Camera_To_Current_PX);

bool Build_Collision_Path_Bounds_PX(void* self,float* bounds,std::uint32_t* kind) {
    *kind=2; if(!self) return false;
    auto* object=static_cast<GameObjectClass*>(self);
    float nativeBounds[9]; auto* source=static_cast<float*>(Construct_Rotated_Bounds_KR(self,nativeBounds));
    if(bounds!=source) { bounds[0]=source[0]; bounds[1]=source[1]; bounds[2]=source[2]; bounds[3]=source[3]; }
    bounds[4]=source[4]; bounds[5]=source[5]; bounds[6]=source[6]; bounds[7]=source[7];
    bounds[6]=bounds[6]+1.0f; bounds[7]=bounds[7]+1.0f;
    void* locomotor=Interface(object,1); if(!locomotor || !Is_Moving(locomotor)) return true;
    *kind=1;
    float heading[4],trig[2]; auto* angles=Heading(locomotor,heading); auto* direction=Degrees_To_Cos_Sin_LB_Entry(angles,trig);
    float pathDirection[4]={direction[0],direction[1],0.0f,0.0f};
    auto* motion=Movement(object); if(!motion) return true;
    const bool turning=Is_Turning(locomotor) && motion->Speed==0.0f;
    const auto count=static_cast<std::uint32_t>(motion->End-motion->Begin); if(count<2) return true;
    if(count==2 || turning) {
        auto* second=static_cast<float*>(Get_Entry_Clamped(Path(motion),1)); auto* first=static_cast<float*>(Get_Entry_Clamped(Path(motion),0));
        if((first[0]==second[0] && first[1]==second[1] && first[2]==second[2]) || turning) {
            Heading(locomotor,heading); float result[4]; float rotation[4]; std::memcpy(rotation,&object->Unknown84,12);
            auto* delta=Subtract_Euler_Once_CE(heading,result,rotation);
            const float angle=::Wrap_Degrees_180(delta[2]);
            if(angle>10.0f) {
                bounds[1]=pathDirection[1]; bounds[0]=pathDirection[0]; bounds[2]=-pathDirection[1]; bounds[3]=pathDirection[0];
                const float size=bounds[6]>bounds[7]?bounds[6]:bounds[7]; bounds[6]=size; bounds[7]=size; return true;
            }
        }
    }
    auto* peer=static_cast<GameObjectClass*>((engine::pathfinding::Land_Search::Current ? engine::pathfinding::Query().Object : nullptr)); if(!peer) return true;
    void* peerType=peer->Type; void* objectType=object->Type;
    const float peerRadius=collision::Collision_Object_Radius(peer); const float objectRadius=collision::Collision_Object_Radius(object);
    const float radii=peerRadius+objectRadius;
    const float dx=peer->PositionX-object->PositionX,dy=peer->PositionY-object->PositionY,dz=peer->PositionZ-object->PositionZ;
    const float distance=Root((dy*dy+dx*dx)+dz*dz);
    const float peerSpeed=Speed(peerType,peer),objectSpeed=Speed(objectType,object);
    // COMISS 0,speed; JAE: unordered speeds continue, as in the native branches.
    if(objectSpeed<=0.0f || peerSpeed<=0.0f) return true;
    float vector[2]; Degrees_To_Cos_Sin_LB_Entry(&peer->Unknown84,vector); Normalize_Vec2_Fast_Entry(vector);
    const float vx=vector[0]*peerSpeed,vy=vector[1]*peerSpeed;
    Degrees_To_Cos_Sin_LB_Entry(&object->Unknown84,vector); Normalize_Vec2_Fast_Entry(vector);
    const float ox=vector[0]*objectSpeed,oy=vector[1]*objectSpeed;
    vector[0]=object->PositionX-peer->PositionX; vector[1]=object->PositionY-peer->PositionY; Normalize_Vec2_Fast_Entry(vector);
    const float approach=(ox*-vector[0]+oy*-vector[1])+(vector[1]*vy+vector[0]*vx);
    if(approach<=0.0f) return true;
    const float time=(distance-radii)/approach; float limited=0.0f>time?0.0f:time;
    const float maximum=*engine::config::Game_Constants_Field<float,0x14e0>()*30.0f; limited=maximum<limited?maximum:limited;
    const auto movement=Classify_Movement_Collision_PU(self,nullptr);
    float position[4]={object->PositionX,object->PositionY,object->PositionZ,0.0f}; const float travel=limited*objectSpeed;
    float pathDistance=travel;
    auto* ids=&engine::pathfinding::Search().Excluded; auto* id=ids->First; while(id!=ids->Last && *id!=static_cast<std::uint32_t>(object->Unknown50)) ++id;
    if(((movement-0x10u)&0xffffffefu)==0 && motion->PathFlag) {
        if(id==ids->Last || !(Compute_Path_Length_BU(Path(motion))>pathDistance)) pathDistance=Compute_Path_Length_BU(Path(motion));
    }
    reimpl::original<bool(*)(void*,float,float*,float*)>(0x14054eee0)(Path(motion),pathDistance,position,pathDirection);
    float y=position[1]-bounds[5],x=position[0]-bounds[4]; const float extent=Root(y*y+x*x);
    if(!(extent>0.0f)) {
        if(Is_Turning(locomotor)) { const float size=bounds[6]>bounds[7]?bounds[6]:bounds[7]; bounds[6]=size; bounds[7]=size; }
        return true;
    }
    const float middleX=(position[0]-bounds[4])*0.5f+bounds[4],middleY=(position[1]-bounds[5])*0.5f+bounds[5];
    const float length=Root(y*y+x*x); if(static_cast<double>(length)>0.0) { const float reciprocal=1.0f/length; x=x*reciprocal; y=reciprocal*y; }
    bounds[4]=middleX; bounds[5]=middleY; bounds[0]=x; bounds[1]=y; bounds[2]=-y; bounds[3]=x;
    bounds[6]=extent*0.5f+bounds[6]; const float originalWidth=bounds[7];
    const auto pathCount=static_cast<std::int32_t>(motion->End-motion->Begin); float accumulated=0.0f;
    for(std::uint32_t i=1;pathDistance>accumulated && i<static_cast<std::uint32_t>(pathCount);++i) {
        auto* point=static_cast<float*>(Get_Entry_Clamped(Path(motion),i)); const float px=point[0],py=point[1],pz=point[2];
        const float side=std::fabs(-y*(px-bounds[4])+(py-bounds[5])*x); const float extra=side-(bounds[7]-originalWidth);
        if(extra>0.0f) bounds[7]=extra+bounds[7];
        auto* previous=static_cast<float*>(Get_Entry_Clamped(Path(motion),i-1));
        const float sx=px-previous[0],sy=py-previous[1],sz=pz-previous[2]; accumulated=accumulated+Root((sx*sx+sy*sy)+sz*sz);
    }
    return true;
}
REIMPL_REPLACE(0x140677650,leaf::Build_Collision_Path_Bounds_PX);
} // namespace leaf
