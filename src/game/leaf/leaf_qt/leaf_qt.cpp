#include <cstdio>
#include "game/events/fleet_runtime.hpp"
#include "game/foundation/owned_trivial_vector.hpp"
#include "game/ai/planet_target.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/ai/perception_manager.hpp"
#include "game/players/control_source_query.hpp"
#include "game/lua/script/wrapped_object_value.hpp"
#include "game/foundation/modifier_functors.hpp"
#include "game/render/scene_root.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/config/game_constants.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/players/registry_access.hpp"
#include "game/collision/collision_common.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_qt/leaf_api_qt.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_md/leaf_api_md.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/lua/lua_bg/leaf_api_lua_bg.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include "game/statics/static_templates.hpp"
#include <cstddef>
#include <cstdint>
#include <cmath>
#include <windows.h>

namespace {
// Original names unknown. The layouts follow the fields used by 0x140614590.
struct PlayerQT { std::uint8_t Padding[0x478]; std::int32_t PerceptionId; };
static_assert(offsetof(PlayerQT, PerceptionId)==0x478);
struct PlannerOwnerQT { std::uint8_t Padding[0x28]; PlayerQT* Player; };
static_assert(offsetof(PlannerOwnerQT, Player)==0x28);
struct PlannerQT {
    std::uint8_t Padding[0x28]; PlannerOwnerQT* Owner;
    std::uint32_t Unknown30; std::int32_t State; std::uint64_t Context;
};
static_assert(offsetof(PlannerQT, Owner)==0x28);
static_assert(offsetof(PlannerQT, State)==0x34);
static_assert(offsetof(PlannerQT, Context)==0x38);
struct AllocationQT {
    std::uint8_t Padding[0x38]; float Cost; std::uint32_t Allocated;
    std::uint32_t Unknown40; std::uint8_t Dirty;
};
static_assert(offsetof(AllocationQT, Cost)==0x38);
static_assert(offsetof(AllocationQT, Allocated)==0x3c);
static_assert(offsetof(AllocationQT, Dirty)==0x44);
struct BudgetQT {
    std::uint8_t Padding[0x30]; void* Evaluator; std::uint32_t Unknown38;
    float Weight; std::uint32_t Unknown40; float Available; std::uint32_t Limit;
    float OriginalAvailable; std::uint32_t OriginalLimit; std::uint8_t Pad54[0x14];
    AllocationQT** First; AllocationQT** Last;
};
static_assert(offsetof(BudgetQT, Evaluator)==0x30);
static_assert(offsetof(BudgetQT, Weight)==0x3c);
static_assert(offsetof(BudgetQT, Available)==0x44);
static_assert(offsetof(BudgetQT, Limit)==0x48);
static_assert(offsetof(BudgetQT, OriginalAvailable)==0x4c);
static_assert(offsetof(BudgetQT, OriginalLimit)==0x50);
static_assert(offsetof(BudgetQT, First)==0x68);
static_assert(offsetof(BudgetQT, Last)==0x70);
struct BudgetNodeQT { BudgetNodeQT* Next; std::uint8_t Padding[0x10]; BudgetQT* Budget; };
static_assert(offsetof(BudgetNodeQT,Next)==0);
static_assert(offsetof(BudgetNodeQT,Budget)==0x18);
struct BudgetManagerQT {
    std::uint8_t Padding[0x30]; BudgetNodeQT* Head; std::uint64_t Count;
    std::uint8_t Pad40[0x38]; PlannerQT* Planner;
};
static_assert(offsetof(BudgetManagerQT, Head)==0x30);
static_assert(offsetof(BudgetManagerQT, Count)==0x38);
static_assert(offsetof(BudgetManagerQT, Planner)==0x78);
// 0x58 bytes, from rsp+0x20 to the xmm7 save at rsp+0x78. The object itself
// is a 0x40-byte map followed by context/player/target fields.
struct PerceptionContextQT { std::uint8_t Map[0x40]; std::uint64_t Context; void* Target; PlayerQT* Player; };
static_assert(sizeof(PerceptionContextQT)==0x58);
static_assert(offsetof(PerceptionContextQT, Player)==0x50);
// 0x1402a6840 uses a lookup owner's +0x20 key and a map at result+0x40.
struct PersistentOwnerQT { std::uint8_t Padding[0x20]; void* Key; };
static_assert(offsetof(PersistentOwnerQT, Key)==0x20);
struct PersistentMapQT { std::uint8_t Padding[0x40]; std::uint8_t Map[0x40]; };
static_assert(offsetof(PersistentMapQT, Map)==0x40);
struct PersistentNodeQT { std::uint8_t Padding[0x18]; DynamicVectorClass<std::uint32_t> Ids; };
static_assert(offsetof(PersistentNodeQT, Ids)==0x18);
// PlanetAITargetLocationClass, RTTI vtables 0x1408b4780 / 0x1408b4800;
// constructor fields from 0x140665581..0x1406655a5.
struct PlanetLocationQT {
    void* VTable; std::uint32_t References; std::uint32_t Uninitialized0c;
    void* Owner; void* ListenerVTable; std::uint64_t ListenerLink;
    GameObjectClass* Planet; void* Reachability;
};
static_assert(sizeof(PlanetLocationQT)==0x38);
static_assert(offsetof(PlanetLocationQT,References)==8);
static_assert(offsetof(PlanetLocationQT,Owner)==0x10);
static_assert(offsetof(PlanetLocationQT,ListenerVTable)==0x18);
static_assert(offsetof(PlanetLocationQT,ListenerLink)==0x20);
static_assert(offsetof(PlanetLocationQT,Planet)==0x28);
static_assert(offsetof(PlanetLocationQT,Reachability)==0x30);
// Listener and pending-object table in 0x1406ad960 (original class name unknown).
struct ForceListenerQT {
    std::uint8_t Padding[0x30]; std::uint8_t Listener[0x10];
    std::uint8_t Failed; std::uint8_t Pad41[7]; luascript::LuaTable* Objects;
    GameObjectClass* Generator; std::int32_t OwnerIndex;
};
static_assert(offsetof(ForceListenerQT,Listener)==0x30);
static_assert(offsetof(ForceListenerQT,Failed)==0x40);
static_assert(offsetof(ForceListenerQT,Objects)==0x48);
static_assert(offsetof(ForceListenerQT,Generator)==0x50);
static_assert(offsetof(ForceListenerQT,OwnerIndex)==0x58);
struct ForceUserQT { std::uint8_t Padding[0x28]; std::uint8_t Listener[0x18]; };
static_assert(offsetof(ForceUserQT,Listener)==0x28);
inline GameObjectClass* Wrapped_Object_QT(void* wrapper) {
    return ::engine::lua::Wrapped_Object_Value<GameObjectClass*>(wrapper);
}
inline bool Is_Object_Wrapper_QT(luascript::LuaVar* object) {
    // LuaVar slot 4, shared lua_script.hpp signature and type record chain.
    for(auto* info=object->Get_Type_Info();info;info=info->Parent)
        if(engine::lua::Type_Matches(info,0x140a43b18)) return true;
    return false;
}
} // namespace

namespace leaf {
// Original name unknown. Recompute weights, clear allocations, then normalize.
void Recompute_Planner_Budgets_QT(void* self) {
    auto* owner=static_cast<BudgetManagerQT*>(self);
    PerceptionContextQT context;
    Construct_Hash_Map_U32_JL(&context,owner->Planner->Context);
    auto* player=owner->Planner->Owner->Player;
    Insert_Evaluator_Alias_QQ(&context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c4c>(),player->PerceptionId);
    if(Owner_Index_Lookup_Field30(owner->Planner)) {
        auto* found=static_cast<PlayerQT*>(Owner_Index_Lookup_Field30(owner->Planner));
        Insert_Evaluator_Alias_QQ(&context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c50>(),found->PerceptionId);
    }
    if(auto* found=static_cast<PlayerQT*>(First_Flagged62_Element_Entry(::players::Primary_Field<void>())))
        Insert_Evaluator_Alias_QQ(&context,*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c5c>(),found->PerceptionId);
    float sum=0.0f;
    context.Player=player;
    for(auto* node=owner->Head->Next;node!=owner->Head;node=node->Next) {
        auto* budget=node->Budget;
        if(budget->Evaluator) {
            double weight=static_cast<double>(budget->Weight);
            // Imported PerceptionFunctionClass::Evaluate at IAT 0x1407fd668.
            using Evaluate=bool (*)(void*,void*,double*);
            engine::ai::Evaluate_Perception(budget->Evaluator,&context,&weight);
            node->Budget->Weight=static_cast<float>(weight);
            if(node->Budget->Weight<0.0f) node->Budget->Weight=0.0f;
            sum=sum+node->Budget->Weight;
        } else budget->Weight=0.0f;
        if(owner->Planner->State==0) {
            node->Budget->Available=node->Budget->OriginalAvailable;
            node->Budget->Limit=node->Budget->OriginalLimit;
            for(auto** item=node->Budget->First;item!=node->Budget->Last;++item) {
                node->Budget->Available=node->Budget->Available-(*item)->Cost;
                (*item)->Allocated=0;
                (*item)->Dirty=1;
            }
        }
    }
    for(auto* node=owner->Head->Next;node!=owner->Head;node=node->Next) {
        if(sum==0.0f) {
            const auto count=owner->Count;
            float denominator;
            if(count>>63) {
                denominator=static_cast<float>(static_cast<std::int64_t>((count>>1)|(count&1)));
                denominator=denominator+denominator;
            } else denominator=static_cast<float>(static_cast<std::int64_t>(count));
            node->Budget->Weight=1.0f/denominator;
        } else node->Budget->Weight=node->Budget->Weight/sum;
    }
    statics::Destroy_Hash_Map_Trivial<0x20>(context.Map);
}
REIMPL_REPLACE(0x140614590,leaf::Recompute_Planner_Budgets_QT);

void Mark_Persistent_Group_QT(void* self,std::uint32_t key) {
    auto* owner=static_cast<PersistentOwnerQT*>(self);
    auto* lookup=static_cast<PersistentMapQT*>(Find_Successor_Field_498_Entry(engine::modes::Manager_Field<void,0x0>(),owner->Key));
    if(!lookup) return;
    // rsp+0x20..+0x30, the complete map iterator output.
    void* iterator[2];
    auto** result=static_cast<void**>(Insert_Persistent_Units_QP(lookup->Map,iterator,&key));
    auto* node=static_cast<PersistentNodeQT*>(*result);
    if(reinterpret_cast<std::uintptr_t>(node)==std::uintptr_t(-0x18)) return;
    for(std::int32_t i=0;i<node->Ids.ActiveCount;++i) {
        auto* object=reimpl::original<GameObjectClass* (*)(void*,void*,std::uint32_t)>(0x14028aa50)(engine::modes::Manager_Field<void,0x0>(),owner->Key,node->Ids.Vector[i]);
        if(!object) continue;
        // Unknown330 packs the per-behavior signed byte indices; 0x336/337.
        const auto indices=static_cast<std::uint16_t>(object->Unknown330[3]);
        if((indices&0xff)!=0xff) {
            DynamicVectorClass<GameObjectClass*> objects{};
            reimpl::use_original_vtable(&objects,0x140800488);
            Append_Contained_Objects_CF(object,&objects,1);
            for(std::int32_t j=0;j<objects.ActiveCount;++j) objects.Vector[j]->Flags3A0|=4;
            reimpl::use_original_vtable(&objects,0x140800488);
            if(objects.Vector) {
                if(objects.IsAllocated) {
                    using GetHeap=HANDLE (*)(); using FreeHeap=BOOL (*)(HANDLE,DWORD,LPVOID);
                    HANDLE heap=(*reimpl::at<GetHeap>(reimpl::Import::KERNEL32_GetProcessHeap))();
                    (*reimpl::at<FreeHeap>(reimpl::Import::KERNEL32_HeapFree))(heap,0,objects.Vector);
                } else reimpl::original<void (*)(void*)>(0x140769c94)(objects.Vector);
            }
        } else if((indices>>8)!=0xff) {
            auto* objects=gameobject::Get_Transport_Objects(object);
            if(objects) for(std::int32_t j=0;j<objects->ActiveCount;++j) static_cast<GameObjectClass*>(objects->Vector[j])->Flags3A0|=4;
        } else object->Flags3A0|=4;
    }
}
REIMPL_REPLACE(0x1402a6840,leaf::Mark_Persistent_Group_QT);

void* Construct_Planet_Target_QT(void* owner,void* planet,void* context) {
    auto* object=static_cast<GameObjectClass*>(planet);
    // IRootClass slot 2 Get_Interface, shared root_class.hpp signature.
    if(!object || !object->Get_Interface(3)) return nullptr;
    auto* location=static_cast<PlanetLocationQT*>(game_stl::Game_New(0x38));
    if(location)engine::ai::Construct_Planet_Target_Header(location,owner);
    auto* previous=location->Planet;
    if(previous!=object) {
        if(previous) Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),static_cast<SignalGeneratorClass*>(previous),&location->ListenerVTable,0);
        Attach_Signal_If_Present_QP(statics::Signal_Generator(),static_cast<SignalGeneratorClass*>(object),&location->ListenerVTable,0);
        location->Planet=object;
    }
    void* storage=game_stl::Game_New(0x208);
    void* reachability=storage?Construct_Planet_Reachability_MD(storage,location,context):nullptr;
    if(location->Reachability!=reachability) {
        if(void* old=location->Reachability) {
            auto** table=*static_cast<void***>(old);
            // signature from call site 0x14066562b: rcx object, rdx loaded dispatch vtable.
            reinterpret_cast<void (*)(void*,void**)>(table[1])(old,table);
        }
        location->Reachability=reachability;
        if(reachability) {
            auto** table=*static_cast<void***>(reachability);
            // signature from call site 0x14066563d: rcx object, rdx loaded dispatch vtable.
            reinterpret_cast<void (*)(void*,void**)>(table[0])(reachability,table);
        }
    }
    return location;
}
REIMPL_REPLACE(0x140665530,leaf::Construct_Planet_Target_QT);

void Subscribe_Force_Objects_QT(void* self,void* wrapper,void* table,void* generator) {
    auto* listener=static_cast<ForceListenerQT*>(self);
    auto* source=static_cast<luascript::LuaVar*>(wrapper);
    auto* objects=static_cast<luascript::LuaTable*>(table);
    if(!source || !Is_Object_Wrapper_QT(source)) { listener->Failed=1; return; }
    Set_Ref_Field_28(self,wrapper);
    if(listener->Objects!=objects) {
        if(listener->Objects) listener->Objects->Release(); // LuaVar slot 1.
        listener->Objects=objects;
        if(!objects) { listener->Failed=1; return; }
        objects->AddRef(); // LuaVar slot 0.
    }
    auto* current=listener->Objects;
    if(!current || ((reinterpret_cast<std::uintptr_t>(current->Value.Last)-reinterpret_cast<std::uintptr_t>(current->Value.First))&~std::uintptr_t(7))==0) {
        listener->Failed=1; return;
    }
    listener->Generator=static_cast<GameObjectClass*>(generator);
    if(generator) {
        Attach_Signal_If_Present_QP(statics::Signal_Generator(),static_cast<SignalGeneratorClass*>(static_cast<GameObjectClass*>(generator)),listener->Listener,0x10);
        auto* p=listener->Generator;
        Attach_Signal_If_Present_QP(statics::Signal_Generator(),p?static_cast<SignalGeneratorClass*>(p):nullptr,listener->Listener,0x1a);
    }
    for(std::int32_t i=0;i<static_cast<std::int32_t>(listener->Objects->Value.Last-listener->Objects->Value.First);) {
        auto* value=listener->Objects->Value.First[i];
        bool valid=false;
        if(value && Is_Object_Wrapper_QT(value) && Wrapped_Object_QT(value) && !(Wrapped_Object_QT(value)->Flags3A0&2)) {
            auto* object=Wrapped_Object_QT(value);
            listener->OwnerIndex=object->OwnerIndex;
            for(std::int32_t signal: {9,10,11,16,26})
                Attach_Signal_If_Present_QP(statics::Signal_Generator(),static_cast<SignalGeneratorClass*>(object),listener->Listener,signal);
            valid=true;
        }
        if(valid) ++i;
        else {
            // out iterator occupies entry shadow space rsp+0x48..+0x50 (8 bytes).
            void* output;
            Erase_Reference_Vector_OU(&listener->Objects->Value,&output,listener->Objects->Value.First+i);
        }
    }
}
REIMPL_REPLACE(0x1406ad960,leaf::Subscribe_Force_Objects_QT);

void* Add_Force_With_Signals_QT(void* self,void* script,void* parameters) {
    auto* params=static_cast<luascript::LuaTable*>(parameters);
    if(((reinterpret_cast<std::uintptr_t>(params->Value.Last)-reinterpret_cast<std::uintptr_t>(params->Value.First))&~std::uintptr_t(7))==0) return nullptr;
    auto* value=*params->Value.First;
    luascript::LuaVar* retained=nullptr;
    if(value) {
        value->AddRef(); // LuaVar slot 0.
        if(Is_Object_Wrapper_QT(value)) { value->AddRef(); retained=value; }
        value->Release(); // LuaVar slot 1.
    }
    void* result=nullptr;
    if(retained) {
        if(Wrapped_Object_QT(retained)) {
            void* listener=self?static_cast<ForceUserQT*>(self)->Listener:nullptr;
            auto* object=Wrapped_Object_QT(retained);
            Attach_Signal_If_Present_QP(statics::Signal_Generator(),object?static_cast<SignalGeneratorClass*>(object):nullptr,listener,0x18);
            listener=self?static_cast<ForceUserQT*>(self)->Listener:nullptr;
            object=Wrapped_Object_QT(retained);
            Attach_Signal_If_Present_QP(statics::Signal_Generator(),object?static_cast<SignalGeneratorClass*>(object):nullptr,listener,0x2a);
            object=Wrapped_Object_QT(retained);
            // IRootClass slot 2 Get_Interface(18), declared in shared root_class.hpp.
            if(void* interfaceObject=object->Get_Interface(0x12))
                statics::Set_Nested_Byte<0x108,0x38>(static_cast<std::uint8_t*>(interfaceObject),0);
            result=TaskForceClass_Add_Force(static_cast<luascript::LuaUserVar*>(self),static_cast<luascript::LuaScriptClass*>(script),params);
        }
        retained->Release(); // LuaVar slot 1.
    }
    return result;
}
REIMPL_REPLACE(0x1406e4e30,leaf::Add_Force_With_Signals_QT);
} // namespace leaf

#include "game/gameobject/go_d/go_d.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_cs/leaf_api_cs.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_op/leaf_api_op.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_py/leaf_api_py.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/statics/singletons.hpp"

namespace {
// Original class names unknown: the team behavior accesses the owner's +0x110 state.
struct QTObjVec3 { float X, Y, Z; };
static_assert(sizeof(QTObjVec3)==0xc);
struct QTObjTeam {
    std::uint8_t Pad00[8]; void* MemberVtable; void** Members;
    std::int32_t Count; std::uint32_t Capacity;
    std::uint8_t Pad20[0x30]; void* Positions; std::uint8_t Pad58[8];
    QTObjVec3 Average; std::uint8_t Pad6c[4];
    void* ZeroVectorVtable; QTObjVec3* ZeroPositions; std::int32_t ZeroCount; std::uint32_t ZeroCapacity;
    std::uint8_t Pad88[0x1c]; QTObjVec3 CurrentPosition; QTObjVec3 InitialPosition;
};
static_assert(offsetof(QTObjTeam,MemberVtable)==8);
static_assert(offsetof(QTObjTeam,Members)==0x10);
static_assert(offsetof(QTObjTeam,Count)==0x18);
static_assert(offsetof(QTObjTeam,Capacity)==0x1c);
static_assert(offsetof(QTObjTeam,Positions)==0x50);
static_assert(offsetof(QTObjTeam,Average)==0x60);
static_assert(offsetof(QTObjTeam,ZeroVectorVtable)==0x70);
static_assert(offsetof(QTObjTeam,ZeroPositions)==0x78);
static_assert(offsetof(QTObjTeam,ZeroCount)==0x80);
static_assert(offsetof(QTObjTeam,ZeroCapacity)==0x84);
static_assert(offsetof(QTObjTeam,CurrentPosition)==0xa4);
static_assert(offsetof(QTObjTeam,InitialPosition)==0xb0);
struct QTObjTeamOwner { std::uint8_t Pad[0x110]; QTObjTeam* Team; };
static_assert(offsetof(QTObjTeamOwner,Team)==0x110);
struct QTObjTeamBehavior { std::uint8_t Pad00[0x18]; std::uint8_t Listener[0x10]; QTObjTeamOwner* Owner; };
static_assert(offsetof(QTObjTeamBehavior,Listener)==0x18);
static_assert(offsetof(QTObjTeamBehavior,Owner)==0x28);
struct QTObjMember {
    void** Vtable; std::uint8_t Pad08[0x30]; std::uint8_t Signal[0x40]; QTObjVec3 Position;
    std::uint8_t Pad84[0x22c]; QTObjTeamOwner* Linked;
    std::uint8_t Pad2b8[0x7b]; std::int8_t TeamKind;
};
static_assert(offsetof(QTObjMember,Vtable)==0);
static_assert(offsetof(QTObjMember,Signal)==0x38);
static_assert(offsetof(QTObjMember,Position)==0x78);
static_assert(offsetof(QTObjMember,Linked)==0x2b0);
static_assert(offsetof(QTObjMember,TeamKind)==0x333);

// Eleven 0x20-byte modifier groups occupy exactly 0x160 bytes in this stack frame.
struct QTObjModifierGroup { std::uint8_t Data[0x20]; };
struct QTObjSettings { QTObjModifierGroup Groups[11]; };
static_assert(sizeof(QTObjSettings)==0x160);
static_assert(offsetof(QTObjSettings,Groups)==0);
struct QTObjExtension { std::uint8_t Pad[0x138]; void* Modifiers; };
static_assert(offsetof(QTObjExtension,Modifiers)==0x138);
struct QTObjType { std::uint8_t Pad[0x1e48]; float TerrainMultiplier; };
static_assert(offsetof(QTObjType,TerrainMultiplier)==0x1e48);
struct QTObjDamageObject {
    std::uint8_t Pad00[0x58]; std::int32_t PlayerId;
    std::uint8_t Pad5c[0x1c]; float Position[3]; std::uint8_t Pad84[0x6c]; QTObjExtension* Extension;
    std::uint8_t Padf8[0x1a0]; QTObjType* Type;
};
static_assert(offsetof(QTObjDamageObject,PlayerId)==0x58);
static_assert(offsetof(QTObjDamageObject,Position)==0x78);
static_assert(offsetof(QTObjDamageObject,Extension)==0xf0);
static_assert(offsetof(QTObjDamageObject,Type)==0x298);
struct QTObjPlayer { std::uint8_t Pad00[0x62]; std::uint8_t Human; std::uint8_t Pad63[0x2fd]; void* AI; };
static_assert(offsetof(QTObjPlayer,Human)==0x62);
static_assert(offsetof(QTObjPlayer,AI)==0x360);
struct QTObjAdjustment { std::uint8_t Pad[0x24]; float Multiplier; };
static_assert(offsetof(QTObjAdjustment,Multiplier)==0x24);
struct QTObjTerrainRecord { std::uint8_t Pad00[0x84]; std::uint32_t Kind; std::uint8_t Pad88[0x28]; };
static_assert(offsetof(QTObjTerrainRecord,Kind)==0x84);
static_assert(sizeof(QTObjTerrainRecord)==0xb0);
struct QTObjTerrain { std::uint8_t Pad[0xc8]; QTObjTerrainRecord* Records; };
static_assert(offsetof(QTObjTerrain,Records)==0xc8);
struct QTObjCell { std::uint8_t Pad[2]; std::uint8_t TypeIndex; };
static_assert(offsetof(QTObjCell,TypeIndex)==2);
template<class F> F QTObjSlot(void* self,std::size_t slot) { return reinterpret_cast<F>((*static_cast<void***>(self))[slot]); }
QTObjPlayer* QTObjFindPlayer(std::int32_t id) {
    return static_cast<QTObjPlayer*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),id));
}
}
namespace leaf {
// Original name unknown. Null team still reaches the unconditional final position test in the original.
void Add_Team_Member_QT(void* self,void* object) {
    auto* behavior=static_cast<QTObjTeamBehavior*>(self);
    auto* member=static_cast<QTObjMember*>(object);
    auto* team=behavior->Owner->Team;
    if(team && member->Linked!=behavior->Owner) {
        if(auto* mode=game::Active_Game_Mode()) {
            // GameModeClass slot 69, declared in game_interfaces.hpp (land 0x1403b8070).
            if(auto* coordinators=mode->Get_Movement_Coordinator_System()) Remove_Object_From_Coordinators_NM(coordinators,object);
        }
        auto capacity=static_cast<std::int32_t>(team->Capacity<<1)>>1;
        if(team->Count>=capacity) Resize_Pointer_Vector_BV(&team->MemberVtable,static_cast<std::uint32_t>(capacity+(capacity/10<10?10:capacity/10)),0,1);
        team->Members[team->Count]=object;
        ++team->Count;
        gameobject::Set_Linked_Object(reinterpret_cast<GameObjectClass*>(object),reinterpret_cast<GameObjectClass*>(behavior->Owner));
        Attach_Signal_If_Present_QP(statics::Signal_Generator(),member->Signal,behavior->Listener,0x28);
        if(member->TeamKind!=-1) {
            if(team->Count==1) Ensure_Squad_Leader_Locomotor_PY(self);
            else if(void* first=team->Members[0]) {
                // GameObjectClass slot 2 (0x140395ac0), interface query with edx=0x15.
                auto* locomotor=QTObjSlot<void*(*)(void*,std::int32_t)>(first,2)(first,0x15);
                Forward_Container_Locomotor_OP(locomotor,object);
            }
            const float previous=static_cast<float>(team->Count-1);
            team->Average.X=previous*team->Average.X;
            team->Average.Y=previous*team->Average.Y;
            team->Average.Z=previous*team->Average.Z;
            // [rsp+0x20, rsp+0x30): 16-byte original output local, including trailing padding.
            alignas(16) std::uint8_t position[0x10];
            auto* value=static_cast<QTObjVec3*>(Int_Triple_Table_Get(team->Positions,position,team->Count-1));
            team->Average.X=team->Average.X+value->X;
            team->Average.Y=value->Y+team->Average.Y;
            team->Average.Z=value->Z+team->Average.Z;
            const float inverse=1.0f/static_cast<float>(team->Count);
            team->Average.X=inverse*team->Average.X;
            team->Average.Y=inverse*team->Average.Y;
            team->Average.Z=inverse*team->Average.Z;
            capacity=static_cast<std::int32_t>(team->ZeroCapacity<<1)>>1;
            if(team->ZeroCount>=capacity) Resize_Vector3_Vector_CE(&team->ZeroVectorVtable,capacity+(capacity/10<10?10:capacity/10),false,true);
            const auto index=team->ZeroCount;
            team->ZeroCount=index+1;
            team->ZeroPositions[index]={0.0f,0.0f,0.0f};
        }
    }
    // 0x140800804 is the original single-precision 1e18 sentinel; NaNs fail equality.
    if(team->InitialPosition.X==1e18f && team->InitialPosition.Y==1e18f && team->InitialPosition.Z==1e18f) {
        team->InitialPosition=member->Position;
        team->CurrentPosition=member->Position;
    }
}
REIMPL_REPLACE(0x140404190,leaf::Add_Team_Member_QT);

// Original name unknown; combines player/object modifiers with AI and terrain adjustments.
float Object_Modifier_Scale_QT(void* self,void* opponent) {
    auto* object=static_cast<QTObjDamageObject*>(self);
    auto* other=static_cast<QTObjDamageObject*>(opponent);
    QTObjSettings ownSettings,otherSettings;
    Construct_Eleven_Tree_Settings_LA(&ownSettings);
    Construct_Eleven_Tree_Settings_LA(&otherSettings);
    // GameModeClass slot 68 (land 0x1403b7d40; space 0x1404d7610).
    auto* playerModifiers=game::Active_Game_Mode()->Get_Player_Record(object->PlayerId);
    void* extensionModifiers=object->Extension?object->Extension->Modifiers:nullptr;
    if(playerModifiers) Merge_Eleven_Parameter_Groups_CS(&ownSettings,playerModifiers);
    if(extensionModifiers) Merge_Eleven_Parameter_Groups_CS(&ownSettings,extensionModifiers);
    if(other) {
        playerModifiers=game::Active_Game_Mode()->Get_Player_Record(other->PlayerId);
        extensionModifiers=other->Extension?other->Extension->Modifiers:nullptr;
        if(playerModifiers) Merge_Eleven_Parameter_Groups_CS(&otherSettings,playerModifiers);
        if(extensionModifiers) Merge_Eleven_Parameter_Groups_CS(&otherSettings,extensionModifiers);
    }
    void* greater=engine::modifiers::Float_Greater_Table(); // RTTI GreaterThan<float>.
    void* plus=engine::modifiers::Float_Plus_Table(); // RTTI Plus<float>.
    float result=Reduce_Float_Modifiers_OV(&otherSettings.Groups[1],&plus,&greater);
    result=result+1.0f;
    greater=engine::modifiers::Float_Greater_Table(); plus=engine::modifiers::Float_Plus_Table();
    const float own=Reduce_Float_Modifiers_OV(&ownSettings,&plus,&greater);
    result=result*(1.0f-own);
    if(other && object->PlayerId!=other->PlayerId && QTObjFindPlayer(other->PlayerId)) {
        auto* player=QTObjFindPlayer(other->PlayerId);
        if( ::players::Control_Source_Present<bool, void*>(player)==true && player->Human==0) {
            player=QTObjFindPlayer(other->PlayerId);
            auto* adjustment=static_cast<QTObjAdjustment*>(Get_Adjustment_KZ(player->AI));
            result=result*adjustment->Multiplier;
        }
    }
    // GameModeClass slot 28: sub-mode enum, land implementation 0x14018ceb0.
    if(object->Type->TerrainMultiplier!=1.0f && game::Active_Game_Mode()->Get_Sub_Mode_Type()==game::SubGameModeType::Land) {
        if(auto* mode=game::Active_Game_Mode()) {
            // GameModeClass slot 32: land/space 0x1403b81a0, galactic 0x1404b2070; pointer returns, no extra parameters.
            auto* scene=QTObjSlot<void*(*)(void*)>(mode,32)(mode);
            if(scene) {
                // signature from call site 0x14038e2d0: rcx=scene, rdx=loaded scene vtable; rax pointer is consumed.
                auto* alScene=QTObjSlot<void*(*)(void*,void*)>(scene,15)(scene,*static_cast<void**>(scene));
                auto* terrain=engine::graphics::Scene_Root<QTObjTerrain*>(alScene);
                if(terrain) {
                    auto* cell=static_cast<QTObjCell*>(Heightmap_Cell_At_Position_CB(terrain,object->Position));
                    if(terrain->Records[cell->TypeIndex].Kind-9u<3u) result=result*object->Type->TerrainMultiplier;
                }
            }
        }
    }
    Destroy_Eleven_Trees_QQ(&otherSettings);
    Destroy_Eleven_Trees_QQ(&ownSettings);
    return result;
}
REIMPL_REPLACE(0x14038e0c0,leaf::Object_Modifier_Scale_QT);
}

#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_qn/leaf_api_qn.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"

namespace {
// Perceptual-evaluator owner: the name map occupies +0x40..+0x80;
// 0x14064e256/28a/15e identify its sentinel, buckets, mask and saved value.
struct Evaluator_Name_Node_QT {
    Evaluator_Name_Node_QT* Next;
    Evaluator_Name_Node_QT* Previous;
    std::int32_t Key;
    std::uint32_t Padding;
    void* Evaluator;
};
struct Evaluator_Name_Bucket_QT {
    Evaluator_Name_Node_QT* First;
    Evaluator_Name_Node_QT* Last;
};
struct Evaluator_Name_Owner_QT {
    std::uint8_t Padding_00[0x48];
    Evaluator_Name_Node_QT* Sentinel;
    std::uint8_t Padding_50[8];
    Evaluator_Name_Bucket_QT* Buckets;
    std::uint8_t Padding_60[0x10];
    std::uint64_t Mask;
    std::uint8_t Padding_78[8];
    std::uint64_t Saved_Value;
};
static_assert(offsetof(Evaluator_Name_Node_QT, Next) == 0);
static_assert(offsetof(Evaluator_Name_Node_QT, Previous) == 8);
static_assert(offsetof(Evaluator_Name_Node_QT, Key) == 0x10);
static_assert(offsetof(Evaluator_Name_Node_QT, Evaluator) == 0x18);
static_assert(sizeof(Evaluator_Name_Bucket_QT) == 0x10);
static_assert(offsetof(Evaluator_Name_Bucket_QT, First) == 0);
static_assert(offsetof(Evaluator_Name_Bucket_QT, Last) == 8);
static_assert(offsetof(Evaluator_Name_Owner_QT, Sentinel) == 0x48);
static_assert(offsetof(Evaluator_Name_Owner_QT, Buckets) == 0x58);
static_assert(offsetof(Evaluator_Name_Owner_QT, Mask) == 0x70);
static_assert(offsetof(Evaluator_Name_Owner_QT, Saved_Value) == 0x80);

struct Plan_Evaluator_Flags_QT {
    std::uint8_t Padding_00[0x20];
    std::uint32_t Flags;
};
struct Plan_Evaluator_Definition_QT {
    Plan_Evaluator_Flags_QT* Data;
    void* Function;
};
struct Evaluated_Plan_QT {
    void** Vtable;
    std::uint8_t Padding_08[0x40];
    Plan_Evaluator_Definition_QT* Definition;
    std::uint8_t Padding_50[8];
    void* Target;
};
struct Evaluated_Plan_Vector_QT {
    Evaluated_Plan_QT** First;
    Evaluated_Plan_QT** Last;
};
struct Evaluated_Plan_Node_QT {
    Evaluated_Plan_Node_QT* Next;
    std::uint8_t Padding_08[0x10];
    Evaluated_Plan_Vector_QT* Plans;
};
struct Evaluated_Plan_Owner_QT {
    std::uint8_t Padding_00[0x48];
    Evaluated_Plan_Node_QT* Head;
};
struct Evaluated_Context_Link_QT {
    std::uint8_t Padding_00[0x28];
    void* Link;
};
struct Evaluated_Actor_QT {
    std::uint8_t Padding_00[0x360];
    void* Object_Type;
    std::uint8_t Padding_368[0x110];
    std::int32_t Perception_Id;
};
// The frame spans rbp-0x59 through rbp-1 before saved xmm6: 0x58 bytes.
// The constructor initializes +0x40 to the source and clears +0x48/+0x50;
// this caller overwrites the last two qwords before Evaluate.
struct Plan_Perception_Context_QT {
    std::uint8_t Map_And_State[0x48];
    void* Target;
    Evaluated_Actor_QT* Actor;
};
static_assert(offsetof(Plan_Evaluator_Flags_QT, Flags) == 0x20);
static_assert(offsetof(Plan_Evaluator_Definition_QT, Data) == 0);
static_assert(offsetof(Plan_Evaluator_Definition_QT, Function) == 8);
static_assert(offsetof(Evaluated_Plan_QT, Vtable) == 0);
static_assert(offsetof(Evaluated_Plan_QT, Definition) == 0x48);
static_assert(offsetof(Evaluated_Plan_QT, Target) == 0x58);
static_assert(offsetof(Evaluated_Plan_Vector_QT, First) == 0);
static_assert(offsetof(Evaluated_Plan_Vector_QT, Last) == 8);
static_assert(offsetof(Evaluated_Plan_Node_QT, Next) == 0);
static_assert(offsetof(Evaluated_Plan_Node_QT, Plans) == 0x18);
static_assert(offsetof(Evaluated_Plan_Owner_QT, Head) == 0x48);
static_assert(offsetof(Evaluated_Context_Link_QT, Link) == 0x28);
static_assert(offsetof(Evaluated_Actor_QT, Object_Type) == 0x360);
static_assert(offsetof(Evaluated_Actor_QT, Perception_Id) == 0x478);
static_assert(offsetof(Plan_Perception_Context_QT, Target) == 0x48);
static_assert(offsetof(Plan_Perception_Context_QT, Actor) == 0x50);
static_assert(sizeof(Plan_Perception_Context_QT) == 0x58);

void Set_Plan_Context_Aliases_QT(Plan_Perception_Context_QT* context,
                                 Evaluated_Context_Link_QT* source,
                                 Evaluated_Actor_QT* actor) {
    leaf::Insert_Evaluator_Alias_QQ(context, *engine::ai::Perception_Token_Field<std::int32_t,0x140a43c4c>(), actor->Perception_Id);
    if (leaf::Owner_Index_Lookup_Field30(source->Link)) {
        auto* owner = static_cast<Evaluated_Actor_QT*>(leaf::Owner_Index_Lookup_Field30(source->Link));
        leaf::Insert_Evaluator_Alias_QQ(context, *engine::ai::Perception_Token_Field<std::int32_t,0x140a43c50>(), owner->Perception_Id);
    }
    auto* first = static_cast<Evaluated_Actor_QT*>(leaf::First_Flagged62_Element_Entry(::players::Primary_Field<void>()));
    if (first) leaf::Insert_Evaluator_Alias_QQ(context, *engine::ai::Perception_Token_Field<std::int32_t,0x140a43c5c>(), first->Perception_Id);
}
}

namespace leaf {
// Original name unknown. EAX is zero-extended from DIL at 0x14064e31f.
std::uint32_t Load_Perceptual_Evaluator_QT(void* self, void* input) {
    auto* owner = static_cast<Evaluator_Name_Owner_QT*>(self);
    auto* reader = static_cast<ChunkReaderClass*>(input);
    std::uint8_t success = 1;
    const auto chunk = reader->Cur_Chunk_Id();
    if (chunk != 0) {
        if (chunk != 3) return 0;
        while (reader->Open_Micro_Chunk()) {
            const auto id = reader->Cur_Micro_Chunk_Id();
            if (id == 1) {
                std::uint64_t saved = 0;
                success &= static_cast<std::uint8_t>(reader->Read(&saved, 8, nullptr));
                foundation::register_saved_identity(saved, reinterpret_cast<std::uint64_t>(self));
            } else if (id == 5) {
                reader->Read(&owner->Saved_Value, 8, nullptr);
            }
            reader->Close_Micro_Chunk();
        }
        return success;
    }
    success = static_cast<std::uint8_t>(reader->Open_Chunk()) & 1;
    success &= static_cast<std::uint8_t>(reader->Open_Micro_Chunk());
    // Eight bytes of home space were available to the output pointer.
    struct Name_Key_Result { std::int32_t Key; std::uint32_t Padding; } key{-1, 0};
    game_stl::String name;
    name.Pointer = nullptr;
    name.Size = 0;
    name.Capacity = 15;
    if (reader->Cur_Micro_Chunk_Id() == 0) {
        reader->Read_String(reinterpret_cast<std::string*>(&name), nullptr);
    }
    success &= static_cast<std::uint8_t>(reader->Close_Micro_Chunk());
    success &= static_cast<std::uint8_t>(reader->Close_Chunk());
    auto* names = *reinterpret_cast<void**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));
    using Find_Name = std::uint8_t (*)(void*, game_stl::String*, Name_Key_Result*);
    // Unknown name registry, slot 4: signature from call site 0x14064e22b;
    // RCX registry, RDX local string, R8 eight-byte key output; AL consumed.
    success &= (*static_cast<Find_Name**>(names))[4](names, &name, &key);

    const std::uint32_t seed = (static_cast<std::uint32_t>(key.Key) ^ 0xdeadbeefU) & 0x7fffffffU;
    const std::uint32_t raw = (seed % 0x1f31dU) * 0x41a7U - (seed / 0x1f31dU) * 0xb14U;
    const std::int32_t hash = static_cast<std::int32_t>(raw) < 0
        ? static_cast<std::int32_t>(raw + 0x7fffffffU) : static_cast<std::int32_t>(raw);
    auto* bucket = owner->Buckets + (static_cast<std::uint64_t>(static_cast<std::int64_t>(hash)) & owner->Mask);
    auto* node = bucket->Last;
    bool absent = node == owner->Sentinel;
    if (!absent) {
        while (node->Key > key.Key) {
            if (node == bucket->First) { absent = true; break; }
            node = node->Previous;
        }
        if (!absent && node->Key < key.Key) absent = true;
        if (!node) node = owner->Sentinel;
        if (node == owner->Sentinel) absent = true;
    }
    if (absent) {
        success &= static_cast<std::uint8_t>(leaf::Load_Perception_Name_References_QN(self, input, static_cast<std::uint32_t>(key.Key)));
    } else {
        void* evaluator = node->Evaluator;
        if (!evaluator) {
            success = 0;
        } else {
            success &= static_cast<std::uint8_t>(reader->Open_Chunk());
            std::uint8_t loaded = 1;
            while (reader->Open_Chunk()) {
                using Load = bool (*)(void*, void*);
                // Unknown evaluator, slot 7: signature from call site
                // 0x14064e359; RCX evaluator, RDX reader, AL tested.
                if (!(*static_cast<Load**>(evaluator))[7](evaluator, input)) {
                    reader->Cur_Chunk_Id();
                    loaded = 0;
                }
                reader->Close_Chunk();
            }
            success &= static_cast<std::uint8_t>(reader->Close_Chunk()) & loaded;
        }
    }
    if(!success)std::fprintf(stderr,"Fork evaluator child rejected: name=%s key=%d absent=%u\n",name.c_str(),key.Key,unsigned(absent));
    if (name.Capacity >= 16) game_stl::Deallocate_Bytes(name.Pointer, name.Capacity + 1);
    return success;
}
REIMPL_REPLACE(0x14064e0f0, leaf::Load_Perceptual_Evaluator_QT);

// Original name unknown; preserve the repeated owner lookups and retain/release
// around every individual plan while evaluator callbacks may mutate the lists.
void Evaluate_Plan_Priorities_QT(void* self, void* state) {
    auto* source = static_cast<Evaluated_Context_Link_QT*>(state);
    if (!source || !source->Link) return;
    auto* middle = static_cast<Evaluated_Context_Link_QT*>(source->Link);
    if (!middle->Link) return;
    auto* inner = static_cast<Evaluated_Context_Link_QT*>(middle->Link);
    auto* actor = static_cast<Evaluated_Actor_QT*>(inner->Link);
    if (!actor) return;
    auto* owner = static_cast<Evaluated_Plan_Owner_QT*>(self);
    for (auto* node = owner->Head->Next; node != owner->Head; node = node->Next) {
        auto* plans = node->Plans;
        if (!plans || plans->Last - plans->First == 0) continue;
        std::uint32_t index = 0;
        do {
            auto* plan = plans->First[index];
            if (plan) {
                using Retain = void (*)(void*, std::uint32_t);
                // Unknown plan, slot 0: signature from call site 0x140722383;
                // RCX plan, EDX retains the explicitly computed vector index.
                reinterpret_cast<Retain>(plan->Vtable[0])(plan, index);
                auto* definition = plan->Definition;
                if (definition && definition->Function) {
                    void* function = definition->Function;
                    void* target = plan->Target;
                    bool evaluate = false;
                    if (target) {
                        using Matches = bool (*)(void*, std::uint32_t, void*, void**);
                        auto** table = *static_cast<void***>(target);
                        // Unknown target, slot 4: signature from call site
                        // 0x140722473; RCX target, EDX flags, R8 actor type,
                        // R9 explicitly holds the dispatch table.
                        evaluate = reinterpret_cast<Matches>(table[4])(target, definition->Data->Flags, actor->Object_Type, table);
                    } else {
                        evaluate = (definition->Data->Flags & 0x10) != 0;
                    }
                    if (evaluate) {
                        Plan_Perception_Context_QT context;
                        leaf::Construct_Hash_Map_U32_JL(&context, reinterpret_cast<std::uint64_t>(state));
                        if (target) {
                            using Get_Value = void* (*)(void*);
                            // Unknown target, slot 5: signature from call site
                            // 0x140722491; RCX target; full RAX passed onward.
                            void* value = (*static_cast<Get_Value**>(target))[5](target);
                            leaf::Lookup_Key_Ptr_Flag_Entry(&context, *engine::ai::Perception_Token_Field<std::int32_t,0x140a43c58>(), value);
                        }
                        Set_Plan_Context_Aliases_QT(&context, source, actor);
                        double result = 0.0;
                        context.Target = target;
                        context.Actor = actor;
                        using Evaluate = bool (*)(void*, void*, double*);
                        // PerceptionFunctionClass::Evaluate import, same slot at
                        // 0x14072244b/528: RCX function, RDX context, R8 double*.
                        if (engine::ai::Evaluate_Perception(function, &context, &result)) {
                            leaf::Clamp_Store_Value_50(plan, static_cast<float>(result));
                        }
                        statics::Destroy_Hash_Map_Trivial<0x20>(reinterpret_cast<std::uint8_t*>(&context));
                    }
                }
                using Release = void (*)(void*);
                // Unknown plan, slot 1: signature from call site 0x140722552;
                // RCX plan is the only defined argument after the prior call.
                reinterpret_cast<Release>(plan->Vtable[1])(plan);
            }
            ++index;
        } while (static_cast<std::uint64_t>(index) < static_cast<std::uint64_t>(plans->Last - plans->First));
    }
}
REIMPL_REPLACE(0x1407222c0, leaf::Evaluate_Plan_Priorities_QT);
}

#include "game/collision/collision_common.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/events/ev_a/invade_event.hpp"
#include "game/application/development_session.hpp"
#include <cstdio>
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_api.hpp"
#include <windows.h>
#include <algorithm>
#include <limits>
namespace {
// GameObjectClass fields read by 0x140433eb0 and 0x14067f7b0.
struct QT_Large_Object {
    void** VTable; std::uint8_t Pad08[0x48]; std::int32_t Id;
    std::uint8_t Pad54[4]; std::int32_t Player;
    std::uint8_t Pad5c[0x1c]; float Position[3]; float Facing;
    std::uint8_t Pad88[0x20]; void* Movement;
    std::uint8_t Padb0[0x10]; void* Fleet;
    std::uint8_t Padc8[0x1d0]; void* Type;
    std::uint8_t Pad2a0[0x97]; std::int8_t FleetKind;
};
static_assert(offsetof(QT_Large_Object, Id)==0x50);
static_assert(offsetof(QT_Large_Object, Player)==0x58);
static_assert(offsetof(QT_Large_Object, Position)==0x78);
static_assert(offsetof(QT_Large_Object, Facing)==0x84);
static_assert(offsetof(QT_Large_Object, Movement)==0xa8);
static_assert(offsetof(QT_Large_Object, Fleet)==0xc0);
static_assert(offsetof(QT_Large_Object, Type)==0x298);
static_assert(offsetof(QT_Large_Object, FleetKind)==0x337);
struct QT_Large_Fleet { std::uint8_t Pad0[0x40]; QT_Large_Object* Planet; std::uint8_t Pad48[0x38]; QT_Large_Object* Location; };
static_assert(offsetof(QT_Large_Fleet, Planet)==0x40);
static_assert(offsetof(QT_Large_Fleet, Location)==0x80);
template<class Fn> Fn QT_Large_Slot(void* object, std::size_t slot) { return reinterpret_cast<Fn>((*static_cast<void***>(object))[slot]); }
void QT_Large_Ref(void* object, std::size_t slot) { QT_Large_Slot<void(*)(void*)>(object,slot)(object); }
}
namespace leaf {
// Original name unknown. Emits invade/fleet-management events for a planet's fleets.
std::uint8_t Dispatch_Planet_Fleet_Events_QT(void* self,void* object) {
    auto* planet=static_cast<QT_Large_Object*>(object);
    if(!planet || !planet->Fleet) return 0;
    auto* owner=static_cast<QT_Large_Fleet*>(planet->Fleet)->Planet;
    if(!owner || !(Flag_B9_Or_Linked_2C8_Entry(owner->Type,owner)&0xff)) return 0;
    // GameObjectClass slot 2, signature from call site 0x140433f23: rcx object, edx=3; rax consumed.
    void* behavior=QT_Large_Slot<void*(*)(void*,std::uint32_t)>(owner,2)(owner,3);
    std::int32_t remaining=*engine::config::Game_Constants_Field<std::int32_t,0x10c8>()-Count_Entries_Without_Flag2_Entry(behavior,owner);
    const auto source_id=planet->Id;
    foundation::OwnedTrivialVector<QT_Large_Object*> fleets;
    Append_Contained_Objects_CF(planet,fleets.Storage(),0);
    std::uint8_t result=0;
    for(std::int32_t index=0;index<fleets.ActiveCount;++index) {
        auto* fleet=fleets.Vector[index];
        if(!fleet || fleet->FleetKind==-1) continue;
        void* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),fleet->Player);
        if(!Child_Id_Lookup_Then_Flag_Clear(owner,player,1)) {
            // GameObjectClass slot 2, signature from call site 0x140433fc3: rcx fleet, edx=0x13; rax consumed.
            void* invasion=QT_Large_Slot<void*(*)(void*,std::uint32_t)>(fleet,2)(fleet,0x13);
            if(!invasion) continue;
            // signature from call sites 0x140433fdc/0x140434114: rcx smart-pointer member only.
            QT_Large_Ref(invasion,0);
            // signature from call site 0x140433fe4: rcx invasion behavior; al tested.
            const auto state=QT_Large_Slot<std::uint8_t(*)(void*)>(invasion,0x138/8)(invasion);
            if(state==1) {
                // An ordinary landing sends the first transport. A raid at its
                // designated planet brings the rest of the fleet in the same event.
                foundation::OwnedTrivialVector<QT_Large_Object*> targets;
                targets.Append(fleet);
                if(Selection_Matches_Masks_OW(self,planet) && static_cast<QT_Large_Fleet*>(planet->Fleet)->Location==owner) {
                    for(++index;index<fleets.Count();++index)targets.Append(fleets[index]);
                }
                auto* event=new InvadeEventClass();
                event->AddRef();
                Copy_Values_Into_Table_Record_Entry(event,targets.Storage(),owner,targets[targets.Count()-1]->Player,0);
                if(engine::development::Background()&&engine::development::Environment("EAW_FORK_REBEL_RAID")=="1"){
                    for(int i=0;i<event->Field_244;++i)
                        std::fprintf(stderr,"Fork rebel arrival: fleet=%d planet=%d unit=%d player=%d flag=%u\n",
                            source_id,event->Mask_248,event->Entries_48[i],event->PlayerID,unsigned(event->Flag_24c));
                    std::fflush(stderr);
                }
                event->Execute();
                event->Release();
                result=1; QT_Large_Ref(invasion,1); break;
            }
            QT_Large_Ref(invasion,1);
        } else if(remaining>0 && events::Try_Land_From_Fleet(owner->Id,source_id,fleet->Id,fleet->Player)) {
            result=1;
            --remaining;
            if(remaining==0) break;
        }
    }
    return result;
}
REIMPL_REPLACE(0x140433eb0,leaf::Dispatch_Planet_Fleet_Events_QT);
}

#include "game/leaf/leaf_ae/leaf_api_ae.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_ix/leaf_api_ix.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_nr/leaf_api_nr.hpp"
#include "game/leaf/leaf_pi/leaf_api_pi.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_qn/leaf_api_qn.hpp"
namespace {
// Original class name unknown: movement-conflict owner, vector at +0x40.
struct QT_Movement_Conflict {
    std::uint8_t Pad00[0x40]; QT_Large_Object** First; QT_Large_Object** Last;
    std::uint8_t Pad50[0x5c]; std::int32_t Preferred; std::int32_t PreferenceDisabled;
};
static_assert(offsetof(QT_Movement_Conflict, First)==0x40);
static_assert(offsetof(QT_Movement_Conflict, Last)==0x48);
static_assert(offsetof(QT_Movement_Conflict, Preferred)==0xac);
static_assert(offsetof(QT_Movement_Conflict, PreferenceDisabled)==0xb0);
struct QT_Collision_Type { std::uint8_t Pad00[0x169c]; std::int32_t Priority; };
static_assert(offsetof(QT_Collision_Type, Priority)==0x169c);
struct QT_Movement_Record { std::uint8_t Pad00[0x110]; std::int32_t State; };
static_assert(offsetof(QT_Movement_Record, State)==0x110);
struct QT_Formation_Record { std::uint8_t Pad00[0x10]; leaf_h::PointerSpanOwner Span; };
static_assert(offsetof(QT_Formation_Record, Span)==0x10);
}
namespace leaf {
// Original name unknown. Resolves the first pair of competing movement objects.
bool Resolve_Movement_Conflict_QT(void* self,std::uint32_t* reason,std::int32_t* firstId,std::int32_t* secondId,std::uint32_t* action,std::uint8_t* allow) {
    auto* conflict=static_cast<QT_Movement_Conflict*>(self);
    *reason=0; *action=0; *firstId=0x3fffff; *secondId=0x3fffff; *allow=1;
    const auto count=(reinterpret_cast<std::uintptr_t>(conflict->Last)-reinterpret_cast<std::uintptr_t>(conflict->First))>>3;
    if(count<2) return false;
    void* manager=*engine::modes::Manager_Field<void*,0x38>();
    // signature from call site 0x14067f819: rcx global receiver; entry rdx/r8/r9 remain defined.
    void* formations=QT_Large_Slot<void*(*)(void*,void*,void*,void*)>(manager,0x228/8)(manager,reason,firstId,secondId);
    if(!formations) return false;
    auto* a=conflict->First[0]; auto* b=conflict->First[1];
    auto order=[&](QT_Large_Object* first,QT_Large_Object* second,std::uint32_t why) { *firstId=first->Id; *secondId=second->Id; *reason=why; };
    *firstId=a->Id; *secondId=b->Id;
    if(!Moving_Paths_Intersect_NR(a,b,*engine::config::Game_Constants_Field<float,0x14e0>(),0.0f)) { *reason=8; return true; }
    if(conflict->PreferenceDisabled==0 && conflict->Preferred!=0x3fffff) {
        *firstId=conflict->Preferred; *secondId=conflict->Preferred==a->Id?b->Id:a->Id; *reason=15; return true;
    }
    // GameObjectClass slot 2: Get_Behavior, rcx object and edx=1 at 0x14067f905/0x14067f91b.
    void* moveA=QT_Large_Slot<void*(*)(void*,std::uint32_t)>(a,2)(a,1);
    void* moveB=QT_Large_Slot<void*(*)(void*,std::uint32_t)>(b,2)(b,1);
    // Original by-address locals: rsp+0x20..0x30 and rsp+0x30..0x40 are 16 bytes each;
    // the sin/cos pair occupies the 8-byte home slot at rsp+0x150..0x158.
    alignas(16) float scratch[4]; float direction[2];
    Degrees_To_Cos_Sin_LB_Entry(&a->Facing,direction);
    // signature from call site 0x14067f949: rcx behavior; al tested (slot 54).
    if(QT_Large_Slot<bool(*)(void*)>(moveA,0x1b0/8)(moveA)) {
        // signature from call site 0x14067f969: rcx behavior, rdx 16-byte output, r8d=0; rax consumed.
        void* angle=QT_Large_Slot<void*(*)(void*,void*,std::uint32_t)>(moveA,0x1f8/8)(moveA,scratch,0);
        Degrees_To_Cos_Sin_LB_Entry(angle,direction);
    }
    float ax=direction[0], ay=direction[1];
    Degrees_To_Cos_Sin_LB_Entry(&b->Facing,direction);
    // signature from call site 0x14067f9be: rcx behavior; al tested (slot 54).
    if(QT_Large_Slot<bool(*)(void*)>(moveB,0x1b0/8)(moveB)) {
        // signature from call site 0x14067f9db: rcx behavior, rdx 16-byte output, r8d=0; rax consumed.
        void* angle=QT_Large_Slot<void*(*)(void*,void*,std::uint32_t)>(moveB,0x1f8/8)(moveB,scratch,0);
        Degrees_To_Cos_Sin_LB_Entry(angle,direction);
    }
    float bx=direction[0], by=direction[1];
    const float aY=a->Position[1], aX=a->Position[0];
    float length=foundation::Square_Root(ax*ax+ay*ay);
    if(static_cast<double>(length)>0.0) { const float inv=1.0f/length; ax*=inv; ay*=inv; }
    const float bY=b->Position[1], bX=b->Position[0];
    length=foundation::Square_Root(by*by+bx*bx);
    if(static_cast<double>(length)>0.0) { const float inv=1.0f/length; bx*=inv; by*=inv; }
    const auto priorityA=static_cast<QT_Collision_Type*>(a->Type)->Priority;
    const auto priorityB=static_cast<QT_Collision_Type*>(b->Type)->Priority;
    const float projectionA=(bX-aX)*ax+ay*(bY-aY);
    const float projectionB=by*(aY-bY)+(aX-bX)*bx;
    const bool pairedKind=static_cast<std::uint32_t>(priorityA-5)<2 && static_cast<std::uint32_t>(priorityB-5)<2;
    auto* formationA=static_cast<QT_Formation_Record*>(gameobject::Locomotor_Formation(formations,a));
    if(formationA && Ptr_A8_Field_1f0_Equals(reinterpret_cast<std::uint64_t>(formationA),b)) {
        void* movementA=a->Movement; void* movementB=b->Movement;
        alignas(16) float stateA[4]; alignas(16) float stateB[4];
        Record12_Copy_Current_Or_Default_Entry(movementA,stateA);
        Record12_Copy_Current_Or_Default_Entry(movementB,stateB);
        // Both comparisons use JA, so unordered values follow the fall-through path.
        const bool yieldB=stateB[0]>stateA[0] && static_cast<double>(ay*(bY-aY)+(bX-aX)*ax)<-0.001;
        const bool yieldA=!yieldB && stateA[0]>stateB[0] && static_cast<double>(by*(aY-bY)+(aX-bX)*bx)<-0.001;
        if(yieldA || yieldB) {
            auto* first=yieldB?b:a; auto* second=yieldB?a:b;
            if(pairedKind) { order(first,second,11); return true; }
            if(reimpl::original<bool(*)(void*,void*,void*)>(0x14067ea40)(self,a,b)) { order(first,second,13); return true; }
            if(static_cast<QT_Movement_Record*>(yieldB?movementB:movementA)->State==0) { order(first,second,4); *action=1; return true; }
        }
        if(projectionB>projectionA) order(a,b,2); else order(b,a,2);
        return true;
    }
    // signature from call sites 0x14067fd27/0x14067fd3c/0x14067fd5b/0x14067fd70:
    // rcx movement behavior only; al tested, slot 58.
    if(QT_Large_Slot<bool(*)(void*)>(moveA,0x1d0/8)(moveA) && !QT_Large_Slot<bool(*)(void*)>(moveB,0x1d0/8)(moveB)) {
        order(a,b,1); *action=2; *allow=0; return true;
    }
    if(QT_Large_Slot<bool(*)(void*)>(moveB,0x1d0/8)(moveB) && !QT_Large_Slot<bool(*)(void*)>(moveA,0x1d0/8)(moveA)) {
        order(b,a,1); *action=2; *allow=0; return true;
    }
    const auto classification=Classify_Movement_Collision_PU(a,b);
    if(pairedKind) {
        if(((classification-16)&0xffffffefU)!=0) order(b,a,3);
        else if(projectionB>projectionA) order(a,b,2); else order(b,a,2);
        return true;
    }
    const bool relatedA=reimpl::original<bool(*)(void*,void*)>(0x1405c8900)(a,b);
    const bool peerA=relatedA && reimpl::original<bool(*)(void*)>(0x1405c8890)(b);
    const bool relatedB=reimpl::original<bool(*)(void*,void*)>(0x1405c8900)(b,a);
    const bool peerB=relatedB && reimpl::original<bool(*)(void*)>(0x1405c8890)(a);
    if(by*ay+bx*ax>0.0f) {
        if(static_cast<double>(ay*(bY-aY)+(bX-aX)*ax)<-0.001) {
            if(!relatedB) {
                if(Can_Intercept_Moving_Object_QN(self,b,a)) { order(b,a,4); *action=1; }
                else order(a,b,6);
                return true;
            }
        } else if(static_cast<double>(by*(aY-bY)+(aX-bX)*bx)<-0.001 && !relatedA) {
            if(Can_Intercept_Moving_Object_QN(self,a,b)) { order(a,b,4); *action=1; }
            else order(b,a,6);
            return true;
        }
    }
    if(priorityA==9 && priorityB!=9 && (!relatedA || peerA)) {
        order(a,b,1); *action=2; *allow=0; return true;
    }
    if(priorityA!=9 && priorityB==9 && (!relatedB || peerB)) {
        order(b,a,1); *action=2; *allow=0; return true;
    }
    // Decoded two-level jump table 0x1406803e0/0x1406803f4: 0,2 -> 0x140680399;
    // 4 -> 0x1406800be; 8 -> 0x140680251; 16,32 -> 0x140680322; other values -> return.
    switch(classification) {
    case 0: case 2:
        order(b,a,relatedB?7:1);
        if(!relatedB) { *action=2; if(relatedA) *allow=0; }
        break;
    case 4: {
        if(relatedA && !peerA) { order(a,b,7); return true; }
        if(relatedB && !peerB) { order(b,a,7); return true; }
        auto* formationB=static_cast<QT_Formation_Record*>(gameobject::Locomotor_Formation(formations,b));
        bool bFirst;
        if(priorityA<priorityB) bFirst=true;
        else if(priorityA>priorityB) bFirst=false;
        else if(!formationA || !formationB) {
            const float speedA=collision::Collision_Type_Speed(a->Type,a);
            const float speedB=collision::Collision_Type_Speed(b->Type,b);
            bFirst=speedA>speedB;
        } else {
            const float clearanceA=Formation_Clearance_PI(&formationA->Span);
            const float clearanceB=Formation_Clearance_PI(&formationB->Span);
            if(clearanceB>clearanceA) bFirst=true;
            else if(clearanceA>clearanceB) bFirst=false;
            else {
                auto* one=static_cast<QT_Large_Object*>(leaf_h::Pointer_Span_At_Or_Null(reinterpret_cast<leaf_h::PointerSpanOwner*>(formationA),0));
                auto* two=static_cast<QT_Large_Object*>(leaf_h::Pointer_Span_At_Or_Null(reinterpret_cast<leaf_h::PointerSpanOwner*>(formationB),0));
                bFirst=one && two && one->Id<two->Id;
            }
        }
        if(bFirst) order(b,a,1); else order(a,b,1);
        *action=2; if(relatedA || relatedB) *allow=0;
        break;
    }
    case 8:
        if(relatedA && peerA) { order(a,b,1); *allow=0; }
        else if((!relatedA && relatedB) || (relatedA && !peerA && relatedB)) {
            if(!peerB) { order(a,b,7); return true; }
            order(b,a,1); if(relatedA || relatedB) *allow=0;
        } else if(relatedA) { order(a,b,7); return true; }
        else {
            const float distanceB=by*(a->Position[1]-bY)+(a->Position[0]-bX)*bx;
            const float distanceA=ay*(b->Position[1]-aY)+(b->Position[0]-aX)*ax;
            if(distanceA>distanceB) order(b,a,1); else order(a,b,1);
        }
        *action=2; break;
    case 16: case 32: {
        const float distanceB=by*(a->Position[1]-bY)+(a->Position[0]-bX)*bx;
        const float distanceA=ay*(b->Position[1]-aY)+(b->Position[0]-aX)*ax;
        if(distanceB>distanceA) order(a,b,6); else order(b,a,6);
        break;
    }
    default: break;
    }
    return true;
}
REIMPL_REPLACE(0x14067f7b0,leaf::Resolve_Movement_Conflict_QT);
}
