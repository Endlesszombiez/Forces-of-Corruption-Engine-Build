#include "game/leaf/leaf_ch/leaf_api_ch.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_qt/leaf_api_qt.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/foundation/owned_trivial_vector.hpp"
#include "game/leaf/leaf_zh/leaf_api_zh.hpp"
#include "game/application/space_restore_trace.hpp"
#include "game/core/debug.hpp"
#include "game/application/content_title.hpp"
#include "game/application/tactical_controls.hpp"
#include "game/modes/formation_order.hpp"
#include "game/story/queued_events.hpp"
#include "game/anim/animation_math.hpp"
#include "game/leaf/leaf_o/leaf_api_o.hpp"
#include "game/leaf/leaf_cq/leaf_api_cq.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include <bit>
#include "game/leaf/leaf_zt/leaf_api_zt.hpp"
#include "game/leaf/leaf_mp/leaf_api_mp.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_ne/leaf_api_ne.hpp"
#include "game/leaf/leaf_cd/leaf_api_cd.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/foundation/movement_order_fallback.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/leaf/leaf_iv/leaf_api_iv.hpp"
#include "game/leaf/leaf_t/leaf_api_t.hpp"
#include "game/leaf/leaf_ws/leaf_api_ws.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/statics/static_templates.hpp"
#include "game/foundation/memory.hpp"
#include "game/pathfinding/space_pathfinder.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_oi/leaf_api_oi.hpp"
#include "game/leaf/leaf_zk/leaf_api_zk.hpp"
#include "game/leaf/leaf_xn/leaf_api_xn.hpp"
#include "game/leaf/leaf_xa/leaf_api_xa.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/leaf/leaf_xb/leaf_api_xb.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_zl/leaf_api_zl.hpp"
#include "game/leaf/leaf_pz/leaf_api_pz.hpp"
#include "game/leaf/leaf_ve/leaf_api_ve.hpp"
#include "game/leaf/leaf_bc/leaf_api_bc.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/foundation/last_formation_order.hpp"
#include "game/render/query_segment.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include <cmath>
#include "game/gameobject/movement_layer.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/config/game_constants.hpp"
#include "game/simulation/random_state.hpp"
#include "game/visibility/fog_state.hpp"
#include "game/ability/registry.hpp"
#include "game/modes/perception_grid.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/save_load_state.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/render/model_access.hpp"
#include "game/players/registry_access.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
// Original names unknown; layouts and calls recovered from the listed disassembly.
#include "core/hook.hpp"
#include "game/leaf/leaf_zj/leaf_api_zj.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_zb/leaf_api_zb.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_tg/leaf_api_tg.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_ck/leaf_api_ck.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <intrin.h>
#include <immintrin.h>
#include <windows.h>
// The original moves an unwritten source ID into queued damage records.
#pragma warning(disable: 4700 4701)
namespace {
struct Vec3_ZJ { float X, Y, Z; };
struct Damage_Record_ZJ { std::uint32_t Type; float Damage; std::int32_t SourceOwner; std::int32_t Frames; std::int32_t SourceId; std::uint32_t Padding; game_stl::String Name; };
static_assert(sizeof(Damage_Record_ZJ)==0x38);
static_assert(offsetof(Damage_Record_ZJ,Name)==0x18);
// GameObjectClass: offsets used by 3a8380, 2a64f0, 37a060 and the damage routines.
struct Object_ZJ {
    void** Vtable; std::uint8_t Pad08[0x10];
    std::uint8_t Link[0x20]; std::uint8_t Signal[0x18];
    std::uint32_t ObjectIndex; std::uint32_t OwnerIndex;
    std::uint8_t Pad58[0x20]; Vec3_ZJ Position; Vec3_ZJ Rotation;
    std::uint8_t Pad90[0x58]; void* SourceData;
    std::uint8_t PadF0[0x10]; void* ActiveEvents;
    std::uint8_t Pad108[8]; void* Team;
    std::uint8_t Pad118[0x178]; std::uint32_t RemovalTime; std::uint8_t Pad294[4];
    void* Type; void* Model;
    std::uint8_t Pad2A8[0x8c]; std::int8_t Category334;
    std::uint8_t Pad335[2]; std::int8_t Category337;
    std::uint8_t Pad338[0xc]; std::int8_t Category344;
    std::uint8_t Pad345; std::int8_t Category346;
    std::uint8_t Pad347[0x57]; std::uint8_t QueueDamage;
    std::uint8_t Pad39F; std::uint8_t Flags;
};
static_assert(offsetof(Object_ZJ,Link)==0x18);
static_assert(offsetof(Object_ZJ,Signal)==0x38);
static_assert(offsetof(Object_ZJ,ObjectIndex)==0x50);
static_assert(offsetof(Object_ZJ,OwnerIndex)==0x54);
// The owner ID used by these functions is the dword at +58, distinct from +54.
struct Owner_Id_ZJ { std::uint8_t Pad[0x58]; std::int32_t Id; };
static_assert(offsetof(Owner_Id_ZJ,Id)==0x58);
static_assert(offsetof(Object_ZJ,Position)==0x78);
static_assert(offsetof(Object_ZJ,Rotation)==0x84);
static_assert(offsetof(Object_ZJ,SourceData)==0xe8);
static_assert(offsetof(Object_ZJ,ActiveEvents)==0x100);
static_assert(offsetof(Object_ZJ,Team)==0x110);
static_assert(offsetof(Object_ZJ,RemovalTime)==0x290);
static_assert(offsetof(Object_ZJ,Type)==0x298);
static_assert(offsetof(Object_ZJ,Model)==0x2a0);
static_assert(offsetof(Object_ZJ,Category334)==0x334);
static_assert(offsetof(Object_ZJ,Category337)==0x337);
static_assert(offsetof(Object_ZJ,Category344)==0x344);
static_assert(offsetof(Object_ZJ,Category346)==0x346);
static_assert(offsetof(Object_ZJ,QueueDamage)==0x39e);
static_assert(offsetof(Object_ZJ,Flags)==0x3a0);
struct Team_State_ZJ { std::uint8_t Pad[0x18]; std::int32_t Count; };
static_assert(offsetof(Team_State_ZJ,Count)==0x18);
struct Player_ZJ { std::uint8_t Pad[0x360]; void* Controller; };
static_assert(offsetof(Player_ZJ,Controller)==0x360);
struct Controller_ZJ { std::uint8_t Pad[0x58]; void* Counters; };
static_assert(offsetof(Controller_ZJ,Counters)==0x58);
struct Effect_Type_ZJ { std::uint8_t Pad[0x3b]; std::uint8_t Ground; std::uint8_t Pad3C[0x66]; std::uint8_t Special; };
static_assert(offsetof(Effect_Type_ZJ,Ground)==0x3b);
static_assert(offsetof(Effect_Type_ZJ,Special)==0xa2);
struct Effect_Object_ZJ { std::uint8_t Pad[0x375]; std::int8_t Category375; std::uint8_t Pad376[2]; std::int8_t Category378; };
static_assert(offsetof(Effect_Object_ZJ,Category375)==0x375);
static_assert(offsetof(Effect_Object_ZJ,Category378)==0x378);
struct Behavior_ZJ { std::uint8_t Pad[0x28]; Object_ZJ* Object; };
static_assert(offsetof(Behavior_ZJ,Object)==0x28);
struct Bounds_Node_ZJ { std::uint8_t Pad[0xf4]; std::uint8_t Planes[0x60]; };
static_assert(offsetof(Bounds_Node_ZJ,Planes)==0xf4);
struct Mode_Node_ZJ { std::uint8_t Pad[0x40]; Bounds_Node_ZJ* Bounds; };
static_assert(offsetof(Mode_Node_ZJ,Bounds)==0x40);
struct Mode_ZJ { void** Vtable; std::uint8_t Pad08[0x10]; void* Ground; void* Space; std::uint8_t Pad28[0x68]; Mode_Node_ZJ* Node; std::uint8_t Pad98[8]; std::uint8_t Grid[8]; };
static_assert(offsetof(Mode_ZJ,Ground)==0x18);
static_assert(offsetof(Mode_ZJ,Space)==0x20);
static_assert(offsetof(Mode_ZJ,Node)==0x90);
static_assert(offsetof(Mode_ZJ,Grid)==0xa0);
struct Damage_Owner_ZJ { std::uint8_t Pad[0x60]; game_stl::Vector<Damage_Record_ZJ> Queue; std::uint8_t Pad78[0x326]; std::uint8_t Enabled; };
static_assert(offsetof(Damage_Owner_ZJ,Queue)==0x60);
static_assert(offsetof(Damage_Owner_ZJ,Enabled)==0x39e);
struct Source_Id_ZJ { std::uint8_t Pad[0x68]; std::int32_t Id; };
static_assert(offsetof(Source_Id_ZJ,Id)==0x68);
struct Type_State_ZJ { std::uint8_t Pad[0xe3]; std::uint8_t Successor; };
static_assert(offsetof(Type_State_ZJ,Successor)==0xe3);
struct Link_ZJ { Link_ZJ* Next; Link_ZJ* Previous; void* Unknown10; void* ObjectLink; };
static_assert(offsetof(Link_ZJ,Previous)==8);
static_assert(offsetof(Link_ZJ,ObjectLink)==0x18);
struct Pointer_Vector_ZJ { void** Vtable; Object_ZJ** Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(sizeof(Pointer_Vector_ZJ)==0x18);
static_assert(offsetof(Pointer_Vector_ZJ,Data)==8);
static_assert(offsetof(Pointer_Vector_ZJ,Count)==0x10);
static_assert(offsetof(Pointer_Vector_ZJ,Capacity)==0x14);
struct Removal_Manager_ZJ { std::uint8_t Pad[0x20]; void* Context; std::uint8_t Pad28[0x18]; Link_ZJ Objects; std::uint8_t Pad60[0x378]; Pointer_Vector_ZJ Pending; };
static_assert(offsetof(Removal_Manager_ZJ,Context)==0x20);
static_assert(offsetof(Removal_Manager_ZJ,Objects)==0x40);
static_assert(offsetof(Removal_Manager_ZJ,Pending)==0x3d8);
std::int32_t Owner_ZJ(void* p) { return static_cast<Owner_Id_ZJ*>(p)->Id; }
Mode_ZJ* Current_Mode_ZJ() { return *engine::modes::Manager_Field<Mode_ZJ*,0x38>(); }
void* Find_Player_ZJ(std::int32_t id) { return collision::Find_Owner_By_Index(::players::Primary_Field<void>(),id); }
// Signature from call site: RCX receiver and EDX interface ID; RAX is read as a pointer.
void* Query_ZJ(void* p, std::uint32_t id) { return (*static_cast<void* (***)(void*,std::uint32_t)>(p))[2](p,id); }
}
namespace leaf {
void Mark_Object_For_Removal_ZJ(void* self) {
    auto* s=static_cast<Object_ZJ*>(self);
    s->Flags|=2; s->RemovalTime=0;
    if(s->Model) Remove_Attached_Model_PT(s);
    if(s->ActiveEvents) Remove_Active_Events_UR(static_cast<std::uint8_t*>(s->ActiveEvents)+8);
    if(s->Category346!=-1) { void* grid=Query_ZJ(s,0x14); if(grid) Remove_Object_From_Terrain_Grid_ZB(grid,s); }
    if(!foundation::load_flag() && s->Category344!=-1) {
        auto* mode=Current_Mode_ZJ();
        // Signature from call site 0x1403a8409: only RCX is defined, AL is tested (slot 30).
        if(reinterpret_cast<bool(*)(void*)>(mode->Vtable[30])(mode) && Find_Player_ZJ(Owner_ZJ(s))) {
            void* player=Find_Player_ZJ(Owner_ZJ(s));
            if(collision::Field<std::uint64_t>(player,0x360)!=0 && s->Category337==-1) {
                auto* owner=static_cast<Player_ZJ*>(Find_Player_ZJ(Owner_ZJ(s)));
                auto* current=static_cast<Controller_ZJ*>(Find_Current_Global_Child_ST(owner->Controller,0));
                if(current) {
                    void* counters=current->Counters;
                    float speed=Get_Speed_Fraction_RN(s);
                    // COMISS zero,speed: unordered does not take JAE.
                    std::uint8_t active=(speed<=0.0f || (s->Team && !static_cast<Team_State_ZJ*>(s->Team)->Count))?0:1;
                    void* type=GameObject_Get_Effective_Type_OV(s);
                    reimpl::original<void(*)(void*,void*,std::uint8_t)>(0x14058a9a0)(counters,type,active);
                }
            }
        }
    }
    Dispatch_Optional_Signal_UB(statics::Signal_Generator(),s->Signal,0x10,0);
}
REIMPL_REPLACE(0x1403a8380,leaf::Mark_Object_For_Removal_ZJ);
void* Create_Damage_Effect_ZJ(void* self,void* type,void* object,const float* position) {
    auto* t=static_cast<Effect_Type_ZJ*>(type); auto* o=static_cast<Object_ZJ*>(object);
    if(!t) return nullptr;
    using Create=void*(*)(void*,void*,std::int32_t,const float*,const float*,std::uint8_t,std::uint8_t);
    if(!t->Ground) {
        Vec3_ZJ rotation{0,0,o->Rotation.Z};
        auto* s=static_cast<Behavior_ZJ*>(self);
        void* result=reimpl::original<Create>(0x14029f810)(Current_Mode_ZJ()->Ground,type,Owner_ZJ(s->Object),position,&rotation.X,1,0);
        if(result) {
            auto* e=static_cast<Effect_Object_ZJ*>(result);
            if(e->Category375!=-1) {
                void* behavior=Query_ZJ(result,0x43);
                // Signature from call site 0x1404ca858: only RCX defined, return unused, slot 23.
                (*static_cast<void(***)(void*)>(behavior))[23](behavior);
            }
            if(e->Category378!=-1) { void* behavior=Query_ZJ(result,0x43); if(behavior) reimpl::original<void(*)(void*,std::int32_t)>(0x14042fde0)(behavior,0x27); }
        }
        return result;
    }
    if(!t->Special || (o && !static_cast<Effect_Type_ZJ*>(o->Type)->Special)) {
        void* current=Current_Pointer(::players::Primary_Field<void>());
        if(reimpl::original<bool(*)(void*,std::int32_t)>(0x1402824d0)(current,Owner_ZJ(o))) return nullptr;
    }
    if(Classify_Point_Six_Planes_CK(Current_Mode_ZJ()->Node->Bounds->Planes,position)==1) return nullptr;
    auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>());
    std::uint8_t gate=engine::visibility::Fog_Of_War_Enabled();
    bool visible=o?Check_Mode_Grid_Points_PC(Current_Mode_ZJ(),player,o,0):GameModeClass_Grid_Point_OJ(Current_Mode_ZJ(),player,position,0);
    if((gate&static_cast<std::uint8_t>(visible)) || !reimpl::original<bool(*)(void*)>(0x1403751f0)(type)) return nullptr;
    return reimpl::original<Create>(0x14029f810)(Current_Mode_ZJ()->Space,type,Owner_ZJ(o),position,&o->Rotation.X,1,0);
}
REIMPL_REPLACE(0x1404ca6c0,leaf::Create_Damage_Effect_ZJ);
void Apply_Or_Queue_Damage_ZJ(void* self,std::uint32_t type,float damage,void* source,float delay,const char* name) {
    auto* s=static_cast<Damage_Owner_ZJ*>(self);
    if(!s->Enabled) { leaf::Take_Damage_ZT(self,type,damage,source,nullptr,nullptr,nullptr,0,0,0xffffffff,0,nullptr,0,nullptr); return; }
    if(type==0xffffffff || damage==0.0f) return;
    if(delay==0.0f) { leaf::Take_Damage_ZT(self,type,damage,source,name,nullptr,nullptr,0,0,0xffffffff,0,nullptr,0,nullptr); return; }
    Damage_Record_ZJ record;
    record.Type=type; record.Damage=damage;
    game_stl::Construct_Empty(&record.Name);
    if(name)leaf::Assign_String_TA(&record.Name,name,std::strlen(name));
    std::int32_t sourceId=0;
    if(source) {
        auto* object=static_cast<Object_ZJ*>(source);
        record.SourceOwner=Owner_ZJ(source);
        if(object->SourceData) sourceId=static_cast<Source_Id_ZJ*>(object->SourceData)->Id;
    } else { record.SourceOwner=-1; sourceId=0; }
    record.SourceId=sourceId;
    auto frames=_mm_cvttss_si32(_mm_set_ss(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*delay));
    record.Frames=frames>0?frames:1;
    if(s->Queue.Last!=s->Queue.End) {
        auto* out=s->Queue.Last;
        out->Frames=record.Frames; out->Damage=record.Damage; out->Type=record.Type; out->SourceOwner=record.SourceOwner; out->SourceId=record.SourceId;
        leaf::Copy_String_Construct(&out->Name,&record.Name);
        ++s->Queue.Last;
    } else reimpl::original<void*(*)(void*,void*,const void*)>(0x140388100)(&s->Queue,s->Queue.Last,&record);
    game_stl::Tidy(&record.Name);
}
REIMPL_REPLACE(0x1403ab650,leaf::Apply_Or_Queue_Damage_ZJ);
// Opt-in observation only: reads/logging never alter enqueue or retain decisions.
namespace {
bool Selected_Queue_Trace_Enabled_ZJ() {
    static const bool enabled = [] {
        const DWORD saved_error = GetLastError();
        wchar_t value[2]{};
        const bool result = GetEnvironmentVariableW(L"REIMPL_CAMERA_LIFETIME_TRACE", value, 2) == 1 && value[0] == L'1';
        SetLastError(saved_error);
        return result;
    }();
    return enabled;
}
void Trace_Selected_Queue_ZJ(const char* phase, void* registry, void* object, bool callers) {
    if (!Selected_Queue_Trace_Enabled_ZJ()) return;
    struct CameraState { std::uint8_t Pad[0x360]; void* Object; std::uint32_t Id; };
    static_assert(offsetof(CameraState, Object) == 0x360 && offsetof(CameraState, Id) == 0x368);
    const auto* camera = engine::camera::Motion_Field<CameraState,0x0>();
    if (!object || camera->Object != object) return;
    const DWORD saved_error = GetLastError();
    std::uint32_t refcount = 0, id = 0;
    void* owner = nullptr;
    unsigned readable = 0;
    auto read = [&](std::size_t offset, void* out, std::size_t size, unsigned bit) {
        SIZE_T count = 0;
        if (ReadProcessMemory(GetCurrentProcess(), reinterpret_cast<const void*>(reinterpret_cast<std::uintptr_t>(object) + offset),
                              out, size, &count) && count == size) readable |= bit;
    };
    read(0x10, &refcount, sizeof(refcount), 1);
    read(0x50, &id, sizeof(id), 2);
    read(0x2b8, &owner, sizeof(owner), 4);
    reimpl::log("camera selected enqueue: phase=%s registry=%p object=%p object_id=%u refcount=%u owner=%p readable=%u stored_id=%u thread=%lu",
                phase, registry, object, id, refcount, owner, readable, camera->Id, GetCurrentThreadId());
    if (callers) {
        void* frames[12]{};
        const USHORT count = CaptureStackBackTrace(1, 12, frames, nullptr);
        for (USHORT i = 0; i < count; ++i)
            reimpl::log("camera selected enqueue frame %u: %p", static_cast<unsigned>(i), frames[i]);
    }
    SetLastError(saved_error);
}
}  // namespace

void Queue_Object_Removal_ZJ(void* self,void* object) {
    Trace_Selected_Queue_ZJ("entry", self, object, true);
    auto* s=static_cast<Removal_Manager_ZJ*>(self); auto* o=static_cast<Object_ZJ*>(object);
    if(s->Pending.Data) for(std::int32_t i=0;i<s->Pending.Count;++i) if(s->Pending.Data[i]==o) return;
    if(o->OwnerIndex!=0x3fffff) {
        void* successor=o->Type; bool found=false;
        if(static_cast<Type_State_ZJ*>(successor)->Successor==1) {
            auto* origin=reimpl::original<Object_ZJ*(*)(void*,void*)>(0x14028aa50)(engine::modes::Manager_Field<void,0x0>(),s->Context);
            successor=origin?origin->Type:nullptr;
            for(auto* link=s->Objects.Previous;link!=&s->Objects;link=link->Previous) {
                auto* candidate=link->ObjectLink?reinterpret_cast<Object_ZJ*>(static_cast<std::uint8_t*>(link->ObjectLink)-offsetof(Object_ZJ,Link)):nullptr;
                if(candidate->Type==o->Type && candidate!=o && Child_Id_Lookup_Then_Flag_Clear(candidate,Find_Player_ZJ(Owner_ZJ(o)),0)) {
                    auto flags=candidate->Flags;
                    if(!(flags&0x40) && !(flags&0x80) && !(flags&2)) {found=true;break;}
                }
            }
        }
        if(!found && successor) Mark_Successor_Owner_TG(s,o->OwnerIndex,successor,o);
    }
    // Signature from call site 0x1402a6643: RCX only, slot 0, return unused (reference acquisition).
    reinterpret_cast<void(*)(void*)>(o->Vtable[0])(o);
    Trace_Selected_Queue_ZJ("after-retain", self, object, false);
    std::int32_t capacity=static_cast<std::int32_t>(s->Pending.Capacity<<1)>>1;
    if(s->Pending.Count>=capacity) Resize_Pointer_Vector_BV(&s->Pending,static_cast<std::uint32_t>(capacity+(capacity/10<10?10:capacity/10)),0,1);
    s->Pending.Data[s->Pending.Count]=o; ++s->Pending.Count;
    Trace_Selected_Queue_ZJ("queued", self, object, false);
    Mark_Object_For_Removal_ZJ(o);
    if(o->Category334!=-1 || ::gameobject::Has_Type_Flags_13_14(reinterpret_cast<GameObjectClass*>(o))) engine::story::Post_Removed_Object_Types(Current_Mode_ZJ()->Grid,o);
    auto* mode=Current_Mode_ZJ();
    // Signature from call site 0x1402a66d1: RCX only, AL compared with 1, slot 30.
    if(reinterpret_cast<std::uint8_t(*)(void*)>(mode->Vtable[30])(mode)==1 && leaf::Type_Mode_Flag_O(o->Type,-1)) Query_Related_Player_Flag_OK(s,o,nullptr);
}
REIMPL_REPLACE(0x1402a64f0,leaf::Queue_Object_Removal_ZJ);
}

namespace {
// Additional GameObjectClass fields used by 37a060 and 35c520.
struct Transfer_Object_ZJ {
    std::uint8_t Pad[0x158]; void* Stack;
    std::uint8_t Pad160[0x1d3]; std::int8_t Locomotor;
    std::uint8_t Pad334[7]; std::int8_t Interface9; std::int8_t Interface10; std::int8_t Interface11;
    std::uint8_t Pad33E[0xa]; std::int8_t TeamInterface;
    std::uint8_t Pad349[0x18]; std::int8_t Category361;
    std::uint8_t Pad362[7]; std::int8_t Category369;
    std::uint8_t Pad36A[0x3d]; std::uint8_t TransferFlag;
};
static_assert(offsetof(Transfer_Object_ZJ,Stack)==0x158);
static_assert(offsetof(Transfer_Object_ZJ,Locomotor)==0x333);
static_assert(offsetof(Transfer_Object_ZJ,Interface9)==0x33b);
static_assert(offsetof(Transfer_Object_ZJ,Interface10)==0x33c);
static_assert(offsetof(Transfer_Object_ZJ,Interface11)==0x33d);
static_assert(offsetof(Transfer_Object_ZJ,TeamInterface)==0x348);
static_assert(offsetof(Transfer_Object_ZJ,Category361)==0x361);
static_assert(offsetof(Transfer_Object_ZJ,Category369)==0x369);
static_assert(offsetof(Transfer_Object_ZJ,TransferFlag)==0x3a7);
struct Transfer_Owner_ZJ { std::uint8_t Pad[0x18]; Pointer_Vector_ZJ Objects; };
static_assert(offsetof(Transfer_Owner_ZJ,Objects)==0x18);
struct Nested_Vector_ZJ { void* Vtable; Pointer_Vector_ZJ* Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(sizeof(Nested_Vector_ZJ)==0x18);
static_assert(offsetof(Nested_Vector_ZJ,Data)==8);
static_assert(offsetof(Nested_Vector_ZJ,Count)==0x10);
static_assert(offsetof(Nested_Vector_ZJ,Capacity)==0x14);
struct Stack_Manager_ZJ { std::uint8_t Pad[0x1d8]; Nested_Vector_ZJ Stacks; };
static_assert(offsetof(Stack_Manager_ZJ,Stacks)==0x1d8);
struct Stack_Type_ZJ { std::uint8_t Pad[0x1de4]; std::int32_t Slot; };
static_assert(offsetof(Stack_Type_ZJ,Slot)==0x1de4);
struct Stack_Count_ZJ { std::uint8_t Pad[0x20]; std::uint32_t Count; };
static_assert(offsetof(Stack_Count_ZJ,Count)==0x20);
void* Process_Heap_ZJ() { return (*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))(); }
void* Heap_Allocate_ZJ(std::uint64_t bytes) { return (*reimpl::at<void*(*)(void*,std::uint32_t,std::uint64_t)>(reimpl::Import::KERNEL32_HeapAlloc))(Process_Heap_ZJ(),0,bytes); }
void Free_Vector_Buffer_ZJ(Pointer_Vector_ZJ* v) {
    if(!v->Data) return;
    if(v->Capacity&0x80000000) (*reimpl::at<std::int32_t(*)(void*,std::uint32_t,void*)>(reimpl::Import::KERNEL32_HeapFree))(Process_Heap_ZJ(),0,v->Data);
    else reimpl::original<void(*)(void*,std::uint64_t)>(0x140769c94)(v->Data,0);
    v->Capacity&=0x80000000; v->Data=nullptr; v->Count=0;
}
void Reset_Transfer_Object_ZJ(Object_ZJ* o,Object_ZJ* target) {
    if(o->Model) { leaf::Set_Flag_Pair(o->Model,0); leaf_f::Set_Flag_Bit7(static_cast<leaf_f::FlagOwner*>(static_cast<void*>(o->Model)),1); }
    auto* t=reinterpret_cast<Transfer_Object_ZJ*>(o);
    // Signature from call sites 37a15b/183/1b3/285/2ad/2dd: RCX+EDX, slot 2.
    // The b8/208 calls (37a169/191/1c1/1e9/293/2bb/2eb/313) define only RCX;
    // RDX is the scratch vtable, return unused: slots 23 and 65, signature from call site.
    auto reset=[&](std::int8_t present,std::uint32_t id,std::uint32_t slot) {
        if(present!=-1) if(void* p=Query_ZJ(o,id)) (*static_cast<void(***)(void*)>(p))[slot](p);
    };
    reset(t->Interface9,9,23); reset(t->Interface10,10,23);
    reimpl::original<void(*)(void*)>(0x140393b20)(o);
    reset(t->Interface11,11,23); reset(t->Locomotor,1,65);
    t->TransferFlag=0;
    reimpl::original<void(*)(void*,const float*,std::uint8_t)>(0x1403a8f90)(o,&target->Position.X,0);
    reimpl::original<void(*)(void*,const float*)>(0x1403a8710)(o,&target->Rotation.X);
    if(reimpl::original<std::uint8_t(*)(void*)>(0x14039b090)(target)==1)
        reimpl::original<void*(*)(void*,void*,std::int32_t)>(0x1402bd360)(Current_Mode_ZJ()->Ground,o,Owner_ZJ(o));
}
}
namespace leaf {
bool Transfer_Contained_Objects_ZJ(void* self,void* target) {
    if(!target) return false;
    auto* s=static_cast<Transfer_Owner_ZJ*>(self); auto* destination=static_cast<Object_ZJ*>(target);
    for(std::int32_t i=0;i<s->Objects.Count;++i) {
        auto* o=s->Objects.Data[i]; if(!o) continue;
        if(reinterpret_cast<Transfer_Object_ZJ*>(o)->TeamInterface!=-1) {
            void* team=Query_ZJ(o,0x16);
            if(team) for(std::int32_t j=0;j<collision::Interface_Member_Count(team);++j) {
                auto* child=static_cast<Object_ZJ*>(collision::Interface_Member_At(team,j));
                if(child) Reset_Transfer_Object_ZJ(child,destination);
            }
        }
        Reset_Transfer_Object_ZJ(o,destination);
        reimpl::original<void(*)(void*)>(0x14039bcb0)(o);
        if(Is_Unit_Ability_Enabled_VU(o,0x12,1)) {
            Vec3_ZJ zero{0,0,0};
            ::leaf::Perform_Ability_ZH(o,0x12,0,&zero,-1,0x3fffff);
            Dispatch_Optional_Signal_UB(statics::Signal_Generator(),o->Signal,0x29,0);
        }
    }
    Free_Vector_Buffer_ZJ(&s->Objects);
    return true;
}
REIMPL_REPLACE(0x14037a060,leaf::Transfer_Contained_Objects_ZJ);

}

namespace {
struct Path_Key_ZJ { Vec3_ZJ Position; Vec3_ZJ Direction; std::uint32_t Value; float Orientation[4]; std::uint32_t Flags, Extra; };
static_assert(sizeof(Path_Key_ZJ)==0x34);
struct Path_ZJ { game_stl::Vector<Path_Key_ZJ> Keys; game_stl::Vector<std::uint32_t> Words; std::uint32_t Mode, Value34; float Scalar; std::uint32_t Extra3C, Extra40; std::uint8_t Direct; std::uint8_t Pad45[3]; };
static_assert(sizeof(Path_ZJ)==0x48);
static_assert(offsetof(Path_ZJ,Mode)==0x30);
static_assert(offsetof(Path_ZJ,Direct)==0x44);
struct Command_ZJ {
    Vec3_ZJ Position; std::uint32_t Padding0C;
    std::uint64_t Data10,Data18; std::uint32_t Data20; std::int32_t Kind;
    Object_ZJ* Target; void* Context; std::uint32_t Data38,Data3C,Data40;
    float Heading; std::uint32_t Flags,Data4C; std::int32_t Id;
    std::uint32_t Data54,Data58;
    std::uint8_t Flag5C,Flag5D,Flag5E,Flag5F,Flag60,Flag61,Flag62,Flag63;
    std::uint32_t Padding64;
};
static_assert(sizeof(Command_ZJ)==0x68);
static_assert(offsetof(Command_ZJ,Kind)==0x24);
static_assert(offsetof(Command_ZJ,Target)==0x28);
static_assert(offsetof(Command_ZJ,Context)==0x30);
static_assert(offsetof(Command_ZJ,Heading)==0x44);
static_assert(offsetof(Command_ZJ,Flags)==0x48);
static_assert(offsetof(Command_ZJ,Id)==0x50);
static_assert(offsetof(Command_ZJ,Flag5E)==0x5e);
static_assert(offsetof(Command_ZJ,Flag61)==0x61);
// Movement group: 0x278-byte value in the vector passed to 438c10.
struct Formation_ZJ {
    game_stl::Vector<Object_ZJ*> Objects; std::uint8_t Pad18[0x40];
    Path_ZJ Path; std::uint8_t PadA0[0x30]; game_stl::Vector<std::uint32_t> Indices;
    game_stl::Vector<Command_ZJ> Commands; std::uint8_t Pad100[0xc0];
    std::int32_t State; std::uint8_t Pad1C4[8]; std::int32_t LastTry;
    std::uint8_t Pad1D0[0x48]; std::int32_t Kind; std::uint8_t Pad21C[0x20]; float Angle;
    std::uint8_t Pad240[0x38];
};
static_assert(sizeof(Formation_ZJ)==0x278);
static_assert(offsetof(Formation_ZJ,Objects)==0);
static_assert(offsetof(Formation_ZJ,Path)==0x58);
static_assert(offsetof(Formation_ZJ,Indices)==0xd0);
static_assert(offsetof(Formation_ZJ,Commands)==0xe8);
static_assert(offsetof(Formation_ZJ,State)==0x1c0);
static_assert(offsetof(Formation_ZJ,LastTry)==0x1cc);
static_assert(offsetof(Formation_ZJ,Kind)==0x218);
static_assert(offsetof(Formation_ZJ,Angle)==0x23c);
struct Moving_Object_ZJ { std::uint8_t Pad[0xa8]; void* Locomotor; };
static_assert(offsetof(Moving_Object_ZJ,Locomotor)==0xa8);
struct Moving_Data_ZJ { std::uint8_t Pad[0xec]; float Speed; std::uint8_t PadF0[0x30]; Vec3_ZJ Destination; std::uint8_t Pad12C[0x34]; std::uint8_t Active; std::uint8_t Pad161[0xe7]; std::int32_t ClearFlag; };
static_assert(offsetof(Moving_Data_ZJ,Speed)==0xec);
static_assert(offsetof(Moving_Data_ZJ,Destination)==0x120);
static_assert(offsetof(Moving_Data_ZJ,Active)==0x160);
static_assert(offsetof(Moving_Data_ZJ,ClearFlag)==0x248);
struct Path_Result_ZJ { std::uint8_t Pad[0x54]; std::uint32_t Frame; std::uint8_t Pad58[0x10]; float Offset; std::uint8_t Pad6C; std::uint8_t Facing; std::uint8_t Pad6E[2]; };
static_assert(sizeof(Path_Result_ZJ)==0x70);
static_assert(offsetof(Path_Result_ZJ,Frame)==0x54);
static_assert(offsetof(Path_Result_ZJ,Offset)==0x68);
static_assert(offsetof(Path_Result_ZJ,Facing)==0x6d);
struct Path_Type_ZJ { std::uint8_t Pad[0x1688]; std::uint32_t Value1688; std::uint8_t Pad168C[0xc]; std::uint32_t Value1698; };
static_assert(offsetof(Path_Type_ZJ,Value1688)==0x1688);
static_assert(offsetof(Path_Type_ZJ,Value1698)==0x1698);
struct Path_Query_ZJ {
    Vec3_ZJ Start,End; void* Object; std::uint32_t TypeValue,TypeExtra;
    std::uint64_t Zero; float One; float Scale; std::uint32_t Zero28;
    std::uint16_t Flags; std::uint8_t Flag2E,Flag2F; std::uint16_t Flags30; std::uint8_t Padding[6];
};
static_assert(sizeof(Path_Query_ZJ)==0x48);
static_assert(offsetof(Path_Query_ZJ,Object)==0x18);
static_assert(offsetof(Path_Query_ZJ,Flags)==0x3c);
struct Delay_Node_ZJ { Delay_Node_ZJ* Next; Delay_Node_ZJ* Previous; std::int32_t Key; float Delay; };
static_assert(sizeof(Delay_Node_ZJ)==0x18);
static_assert(offsetof(Delay_Node_ZJ,Key)==0x10);
static_assert(offsetof(Delay_Node_ZJ,Delay)==0x14);
struct Delay_Map_ZJ { std::uint8_t Flag; std::uint8_t Pad01[3]; float Load; Delay_Node_ZJ* Head; std::uint64_t Size; game_stl::Vector<Delay_Node_ZJ*> Buckets; std::uint64_t Mask,Count; };
static_assert(sizeof(Delay_Map_ZJ)==0x40);
static_assert(offsetof(Delay_Map_ZJ,Head)==8);
static_assert(offsetof(Delay_Map_ZJ,Buckets)==0x18);
static_assert(offsetof(Delay_Map_ZJ,Mask)==0x30);
static_assert(offsetof(Delay_Map_ZJ,Count)==0x38);
Command_ZJ* Last_Command_ZJ(Formation_ZJ* s) { auto count=s->Commands.Last-s->Commands.First; return count?s->Commands.First+count-1:static_cast<Command_ZJ*>(foundation::Last_Formation_Order_Fallback()); }
Object_ZJ* Formation_Object_ZJ(Formation_ZJ* s,std::uint32_t i) { return i<s->Objects.size()?s->Objects.First[i]:nullptr; }
bool Mask_ZJ(void* s,std::uint32_t mask) { return ::leaf::Has_Mask_Bits_SD(s,mask); }
float Sqrt_ZJ(float value) { return foundation::Square_Root(value); }
float Sin_ZJ(float value) { std::uint32_t bits; std::memcpy(&bits,&value,4); return (bits&0x7f800000)>0x1d000000?foundation::Sine(value):value; }
float Cos_ZJ(float value) { std::uint32_t bits; std::memcpy(&bits,&value,4); return (bits&0x7f800000)>0x1d000000?foundation::Cosine(value):1.0f; }
void Normalize_ZJ(Vec3_ZJ* p) { leaf::Normalize_Vector3_Fast_BP(p); }
float Path_Length_ZJ(Path_ZJ* path) { return leaf::Compute_Path_Length_BU(path); }
Path_Key_ZJ* Path_Key_At_ZJ(Path_ZJ* p,std::uint32_t index) { return static_cast<Path_Key_ZJ*>(leaf::Get_Entry_Clamped(p,index)); }
void Append_Empty_ZJ(Formation_ZJ* s) { leaf::Append_Empty_Parallel_Records_UA(s); }
void Pop_Command_ZJ(Formation_ZJ* s) { leaf::Pop_Movement_Order_ZL(s); }
void Signal_ZJ(Object_ZJ* object,std::uint32_t code) { leaf::Dispatch_Optional_Signal_UB(statics::Signal_Generator(),object?object->Signal:nullptr,code,0); }
// Locomotor slots 39,41,49,50,67; signature from call sites in 41c1a0:
// 41c519/635 read EAX; 41c524/640 pass EDX; 41c6b7/cc98 pass RDX;
// 41c9b1 reads RAX, 41c3f7 passes RDX. Other volatile registers are scratch.
void Loco_Set_State_ZJ(void* p,std::uint32_t state) { (*static_cast<void(***)(void*,std::uint32_t)>(p))[39](p,state); }
void Loco_Clear_ZJ(void* p) { (*static_cast<void(***)(void*,std::uint32_t)>(p))[41](p,0); }
void Loco_Reset_State_ZJ(void* p) { auto** table=*static_cast<void***>(p); auto value=reinterpret_cast<std::uint32_t(*)(void*)>(table[49])(p); reinterpret_cast<void(*)(void*,std::uint32_t)>(table[39])(p,value); }
void Append_Path_Key_ZJ(Path_ZJ* p,const Path_Key_ZJ* key) {
    if(p->Keys.Last==p->Keys.End) reimpl::original<void*(*)(void*,void*,const void*)>(0x14040b910)(p,p->Keys.Last,key);
    else {reimpl::original<void*(*)(void*,const void*)>(0x14054e450)(p->Keys.Last,key);++p->Keys.Last;}
}
}
namespace leaf {
bool Prepare_Formation_Path_ZJ(void* self,std::uint32_t orders) {
    auto* s=static_cast<Formation_ZJ*>(self); const auto count=static_cast<std::uint32_t>(s->Objects.size());
    if(orders>1) leaf::Clear_Two_Vectors_Keep_Capacity_BC(s);
    if(!count) {s->State=3;return false;}
    Vec3_ZJ centroid{0,0,0};
    void* reference=leaf::Nearest_Eligible_To_Centroid_PZ(s,&centroid.X);
    if(!reference) return false;
    leaf::Update_Movement_Region_VE(s,reference);
    const auto commandCount=static_cast<std::uint32_t>(s->Commands.size()); if(!commandCount) return false;
    auto* command=Last_Command_ZJ(s);
    if(command->Flag61) {Append_Empty_ZJ(s);return true;}
    if(command->Kind==4) {
        if(orders<2) return false;
        for(std::uint32_t i=0;i<count;++i) {
            void* loco=Query_ZJ(Formation_Object_ZJ(s,i),1);
            if(loco) {
                // Keep the original MUL/DIV/MUL order (pi*2/360*heading).
                float angle=((0x1.921fb6p+1f)* (2.0f))/ (360.0f);
                angle*=command->Heading; float sine=Sin_ZJ(angle); float cosine=Cos_ZJ(angle);
                Vec3_ZJ direction{cosine,sine,0}; (*static_cast<void(***)(void*,const Vec3_ZJ*)>(loco))[67](loco,&direction);
            }
        }
        Append_Empty_ZJ(s);return true;
    }
    if(count==1 && command->Kind!=3) {
        auto* object=Formation_Object_ZJ(s,0);
        if(!Mask_ZJ(command,0x10) && !Mask_ZJ(command,0x20)) {
            Vec3_ZJ temporary;
            auto* point=reinterpret_cast<Vec3_ZJ*>(leaf::Clamp_Forecast_Target_XB(command,&temporary.X,object));
            const float dy=point->Y-object->Position.Y; const float dx=point->X-object->Position.X;
            float distance=Sqrt_ZJ(dx*dx+dy*dy);
            float radius=collision::Collision_Object_Radius(object);
            if(radius>distance) {
                if(orders<2) return false;
                if(commandCount!=1) {Pop_Command_ZJ(s);return false;}
                Signal_ZJ(object,10);void* loco=Query_ZJ(object,1); if(!loco) return false;
                Loco_Reset_State_ZJ(loco);Append_Empty_ZJ(s);s->State=3;return false;
            }
        }
    }
    if(command->Target && !(command->Flags&2) && leaf::Can_Formation_Reach_Target_XA(s)) {
        if(orders<2) return false;
        if(s->Kind==1) {
            for(std::uint32_t i=0;i<count;++i) if(auto* object=Formation_Object_ZJ(s,i)) if(void* loco=Query_ZJ(object,1)) Loco_Reset_State_ZJ(loco);
            Append_Empty_ZJ(s);return true;
        }
        if(commandCount>1) {
            auto* object=Formation_Object_ZJ(s,0); if(!object) return false;
            if(static_cast<std::int32_t>(Get_Object_Movement_Layer(reinterpret_cast<GameObjectClass*>(object),static_cast<std::uint8_t>(0)))!=0) {
                void* loco=Query_ZJ(object,1); if(!loco)return false;
                Loco_Set_State_ZJ(loco,0);Signal_ZJ(object,10);s->State=3;return false;
            }
        }
    }
    if(orders>1) {
        if(command->Target && !(command->Flags&2)) leaf::Clear_Entry_Flags_140_BC(s);
        bool eligible=false;
        for(std::uint32_t i=0;i<count;++i) if(auto* object=Formation_Object_ZJ(s,i)) {
            if(!(leaf::Byte_D1_Of_Ptr_298_Or_Zero(object)!=0) ||
               ((!leaf::GameObject_Can_Move_OT(object) && !leaf::GameObjectClass_Is_Locomotor_State24_OI(object)) ||
                (gameobject::Get_Type_Flag_Byte(reinterpret_cast<GameObjectClass*>(object),true)!=0))) {eligible=true;break;}
        }
        if(!eligible) return false;
    }
    const auto elapsed=static_cast<std::int32_t>(static_cast<std::uint32_t>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>())-static_cast<std::uint32_t>(s->LastTry));
    const auto interval=static_cast<std::int32_t>(static_cast<std::uint32_t>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*2);
    if(elapsed<=interval) return false;
    if(!leaf::Build_Coordinator_Path_ZK(s,reference,&centroid.X,orders)) {
        if(orders>1)s->LastTry=*engine::simulation::Synchronizer_Field<std::int32_t,0x0>();return false;
    }
    auto placed=leaf::Place_Formation_XN(s,orders,1);
    if(orders<2)return static_cast<std::uint8_t>(placed)!=0;
    Vec3_ZJ direction{0,0,0};
    if(s->Path.Keys.size()>1) {auto* a=Path_Key_At_ZJ(&s->Path,0);auto* b=Path_Key_At_ZJ(&s->Path,1);direction.X=b->Position.X-a->Position.X;direction.Y=b->Position.Y-a->Position.Y;Normalize_ZJ(&direction);}
    Delay_Map_ZJ map;map.Flag=0;map.Size=0;
    map.Head=static_cast<Delay_Node_ZJ*>(foundation::Allocate(0x18));
    map.Head->Next=map.Head;map.Head->Previous=map.Head;
    map.Buckets={nullptr,nullptr,nullptr};map.Mask=7;map.Count=8;map.Load=1.0f;
    leaf::Assign_Qword_Storage_KO(&map.Buckets,0x10,reinterpret_cast<std::uint64_t>(map.Head));
    leaf::Compute_Formation_Delays_WS(s,&map);
    auto* mode=Current_Mode_ZJ();auto modeKind=reinterpret_cast<std::int32_t(*)(void*)>(mode->Vtable[28])(mode);const auto kind=s->Kind;
    for(std::uint32_t i=0;i<count;++i) {
        auto* object=Formation_Object_ZJ(s,i);if(!object)continue;
        if((gameobject::Get_Type_Flag_Byte(reinterpret_cast<GameObjectClass*>(object),true)!=0)) reimpl::original<std::uintptr_t(*)(void*,float)>(0x1403ac100)(object,Path_Length_ZJ(&s->Path));
        void* loco=Query_ZJ(object,1); auto* data=static_cast<Moving_Data_ZJ*>(reinterpret_cast<Moving_Object_ZJ*>(object)->Locomotor);
        if(!loco || !data)continue;
        data->Active=0; reinterpret_cast<::LocomotorDataPackClass*>(data)->Clear_Queued_Elements(object,data->ClearFlag);
        auto* pathResult=(*static_cast<Path_Result_ZJ*(***)(void*,void*)>(loco))[50](loco,&s->Path);
        std::uint32_t hashed=(object->ObjectIndex^0xdeadbeef)&0x7fffffff;
        std::int32_t h=static_cast<std::int32_t>((hashed%0x1f31d)*0x41a7-(hashed/0x1f31d)*0xb14);
        if(h<0)h=static_cast<std::int32_t>(static_cast<std::uint32_t>(h)+0x7fffffff);
        auto* node=map.Buckets.First[2*(static_cast<std::uint64_t>(h)&map.Mask)+1];
        auto* first=map.Buckets.First[2*(static_cast<std::uint64_t>(h)&map.Mask)];
        if(node!=map.Head) {
            bool missing=false;
            while(node->Key>static_cast<std::int32_t>(object->ObjectIndex)) {if(node==first){missing=true;break;}node=node->Previous;}
            if(!missing && node!=map.Head && node->Key>=static_cast<std::int32_t>(object->ObjectIndex)) {
                const float delay=node->Delay;
                std::uint32_t last=static_cast<std::uint32_t>(s->Indices.size())-1;
                float distance=Path_Length_ZJ(&s->Path);
                auto index=static_cast<std::uint32_t>(_mm_cvttss_si64(_mm_set_ss((distance+delay)/ engine::pathfinding::Path_Sample_Interval()+0.5f)));
                if(index<=last)last=index;
                std::uint32_t value=last<s->Indices.size()?s->Indices.First[last]:0;
                // 556710 receives a full 0x88-byte output region in the original frame.
                struct Sample_ZJ { Vec3_ZJ Position; std::uint8_t Pad[0x7c]; } sample;
                auto* point=static_cast<Vec3_ZJ*>(leaf::Record12_Copy_At_Index_Or_Zero(data,&sample,value));
                float y=point->Y;float angle=s->Angle;float cosine=Cos_ZJ(angle);float sine=Sin_ZJ(angle);
                pathResult->Offset=cosine*delay-sine*y;
            }
        }
        bool direct=!s->Path.Direct && *engine::config::Game_Constants_Field<std::uint8_t,0x149c>()!=0;
        if(count==1 || (direct && modeKind==1)) {
            if(kind!=1)Loco_Clear_ZJ(loco);
            auto* result=static_cast<Path_Result_ZJ*>(collision::Collision_Last_Ticket(reinterpret_cast<Moving_Object_ZJ*>(object)->Locomotor));
            if(result) {
                if(data->Speed==0.0f && reinterpret_cast<Transfer_Object_ZJ*>(object)->TeamInterface==-1 && Mask_ZJ(Last_Command_ZJ(s),8)) {
                    auto random=reimpl::original<std::int32_t(*)(void*,std::int32_t,std::int32_t)>(0x1401ffb40)(engine::simulation::Random_State_Field<void>(),0,*engine::config::Game_Constants_Field<std::int32_t,0x1538>());
                    result->Frame=static_cast<std::uint32_t>(random)+*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>();
                }
                if(leaf::Can_Use_Path_Facing_RN(object))result->Facing=1;
            }
        } else if(kind==1) {
            Path_ZJ path;reimpl::original<void*(*)(void*)>(0x14054e620)(&path);
            bool valid=true;
            if(!Mask_ZJ(command,0x20)) {
                Path_Query_ZJ query;
                query.Start=object->Position;query.End=data->Destination;query.Zero=0;query.One=1.0f;query.Scale=1.5f;query.Zero28=0;query.Flags=1;query.Flag2E=0;query.Flag2F=1;query.Flags30=0;
                query.TypeValue=static_cast<Path_Type_ZJ*>(GameObject_Get_Effective_Type_OV(object))->Value1688;
                query.TypeExtra=static_cast<Path_Type_ZJ*>(GameObject_Get_Effective_Type_OV(object))->Value1698;query.Object=object;
                void* planner=reimpl::original<void*(*)()>(0x1403b7cb0)();
                if(!reimpl::original<std::uint32_t(*)(void*,const void*,void*)>(0x1405a2830)(planner,&query,&path)) {Loco_Set_State_ZJ(loco,0);valid=false;}
            } else {
                reinterpret_cast<LocomotorSubObject*>(&path)->Reset();Vec3_ZJ zero{0,0,0};Path_Key_ZJ key;
                auto* a=reimpl::original<Path_Key_ZJ*(*)(void*,const Vec3_ZJ*,const Vec3_ZJ*)>(0x14054e4a0)(&key,&object->Position,&zero);Append_Path_Key_ZJ(&path,a);
                zero={0,0,0};a=reimpl::original<Path_Key_ZJ*(*)(void*,const Vec3_ZJ*,const Vec3_ZJ*)>(0x14054e4a0)(&key,&data->Destination,&zero);Append_Path_Key_ZJ(&path,a);path.Direct=1;
            }
            if(valid && Path_Length_ZJ(&path)>0.0f) {
                path.Mode=2;reinterpret_cast<LocomotorSubObject*>(&path)->Set_Key_Direction(static_cast<std::uint32_t>(path.Keys.size())-1,&direction.X);
                (*static_cast<void(***)(void*,void*)>(loco))[50](loco,&path);Loco_Clear_ZJ(loco);
            }
            reinterpret_cast<LocomotorSubObject*>(&path)->~LocomotorSubObject();
        } else Loco_Clear_ZJ(loco);
    }
    statics::Destroy_Hash_Map_Trivial<0x18>(reinterpret_cast<std::uint8_t*>(&map));return true;
}
REIMPL_REPLACE(0x14041c1a0,leaf::Prepare_Formation_Path_ZJ);
}

namespace {
struct Formation_Owner_ZJ { std::uint8_t Pad[0x10]; Formation_ZJ Formation; };
static_assert(offsetof(Formation_Owner_ZJ,Formation)==0x10);
struct Formation_Extra_ZJ {
    std::uint8_t Pad[0x68]; Path_ZJ Path;std::uint8_t PadB0[0x120];std::uint32_t Counter;
    std::uint8_t Pad1D4[0x3c];Vec3_ZJ Destination;float Distance;
    std::uint8_t Pad220[8];std::int32_t Kind;std::uint8_t Pad22C[4];void* Tracker;std::uint32_t TrackerIndex;
};
static_assert(offsetof(Formation_Extra_ZJ,Path)==0x68);
static_assert(offsetof(Formation_Extra_ZJ,Counter)==0x1d0);
static_assert(offsetof(Formation_Extra_ZJ,Destination)==0x210);
static_assert(offsetof(Formation_Extra_ZJ,Distance)==0x21c);
static_assert(offsetof(Formation_Extra_ZJ,Kind)==0x228);
static_assert(offsetof(Formation_Extra_ZJ,Tracker)==0x230);
static_assert(offsetof(Formation_Extra_ZJ,TrackerIndex)==0x238);
struct Target_Parent_ZJ { std::uint8_t Pad[0x2b0]; void* Parent; };
static_assert(offsetof(Target_Parent_ZJ,Parent)==0x2b0);
struct Command_Context_Type_ZJ { std::uint8_t Pad[0x4d]; std::uint8_t Enabled; };
static_assert(offsetof(Command_Context_Type_ZJ,Enabled)==0x4d);
struct Command_Context_ZJ { std::uint8_t Pad[0x20]; Command_Context_Type_ZJ* Type; float Value; };
static_assert(offsetof(Command_Context_ZJ,Type)==0x20);
static_assert(offsetof(Command_Context_ZJ,Value)==0x28);
void Copy_Command_ZJ(Command_ZJ* out,const Command_ZJ* in) { std::memcpy(out,in,0x64); }
void Append_Command_ZJ(game_stl::Vector<Command_ZJ>* v,const Command_ZJ* command) {
    if(v->Last==v->End)leaf::Insert_Record104_SW(v,v->Last,command);
    else {Copy_Command_ZJ(v->Last,command);++v->Last;}
}
}
namespace leaf {
void Arrange_Formation_Groups_ZJ(void* target,void* groups,void* excluded) {
    auto* command=static_cast<Command_ZJ*>(target); if(!command->Target)return;
    auto* all=static_cast<game_stl::Vector<Formation_ZJ>*>(groups);auto* others=static_cast<game_stl::Vector<Object_ZJ*>*>(excluded);
    engine::modes::Formation_Selection<Formation_ZJ> order;
    auto* selected=&order.Groups;
    for(std::uint32_t i=0;i<all->size();++i) {
        auto* group=all->First+i;
        if(static_cast<std::int32_t>(group->Commands.size())!=1)continue;
        auto* first=reimpl::original<Object_ZJ*(*)(void*,std::uint32_t)>(0x14041b480)(group,0);
        if(!first || static_cast<std::int32_t>(Get_Object_Movement_Layer(reinterpret_cast<GameObjectClass*>(first),static_cast<std::uint8_t>(1)))!=0x10)continue;
        bool add=false;
        for(std::uint32_t j=0;j<group->Objects.size();++j) {
            void* object=reimpl::original<void*(*)(void*,std::uint32_t)>(0x14041b480)(group,j);
            if(!Mask_ZJ(command,2)) {
                auto valid=reimpl::original<std::uintptr_t(*)(void*,void*,std::uintptr_t)>(0x140567350)(object,command->Target,0);
                if(!static_cast<std::uint8_t>(valid) || static_cast<std::uint8_t>(reimpl::original<std::uintptr_t(*)(void*,void*,void*)>(0x140568340)(object,command->Target,nullptr)))add=true;
            } else {
                float radius=::leaf::Get_Object_Scale_WI(first->Type,first);
                float cap=*engine::config::Game_Constants_Field<float,0x11ec4>();if(!(cap>radius))radius=cap;
                Vec3_ZJ temporary;auto* point=reinterpret_cast<Vec3_ZJ*>(leaf::Clamp_Position_To_Mode_PT(command,&temporary.X,first));
                float dy=point->Y-first->Position.Y;float dx=point->X-first->Position.X;
                if(dy*dy+dx*dx>radius*radius)add=true;
            }
            if(add) {
                if(selected->Last==selected->End)reimpl::original<void*(*)(void*,void*,const void*)>(0x140045580)(selected,selected->Last,&group);
                else {*selected->Last=group;++selected->Last;}break;
            }
        }
    }
    if(!selected->size())return;
    float radius=-1.0f;
    for(std::uint32_t i=0;i<others->size();++i)if(auto* object=others->First[i]) {
        float value=reimpl::original<float(*)(void*,void*)>(0x1404f6e40)(object,command);
        if(radius==-1.0f || radius>value)radius=value;
    }
    Vec3_ZJ sum{0,0,0};
    for(std::uint32_t i=0;i<selected->size();++i) {Vec3_ZJ point{0,0,0};leaf::Nearest_Eligible_To_Centroid_PZ(selected->First[i],&point.X);sum.X+=point.X;sum.Y+=point.Y;sum.Z+=point.Z;}
    float reciprocal=1.0f/static_cast<float>(selected->size());sum.X*=reciprocal;sum.Y*=reciprocal;sum.Z*=reciprocal;
    Formation_ZJ* nearest=nullptr;float best=-1.0f;
    for(std::uint32_t i=0;i<selected->size();++i) {auto* group=selected->First[i];Vec3_ZJ point{0,0,0};leaf::Nearest_Eligible_To_Centroid_PZ(group,&point.X);float dy=point.Y-sum.Y,dx=point.X-sum.X,dz=point.Z-sum.Z;float length=Sqrt_ZJ(dy*dy+dx*dx+dz*dz);if(!nearest || best>length){nearest=group;best=length;}}
    Prepare_Formation_Path_ZJ(nearest,1);auto* path=&nearest->Path;auto count=static_cast<std::uint32_t>(path->Keys.size());if(count<2)return;
    auto* a=Path_Key_At_ZJ(path,0);auto* b=Path_Key_At_ZJ(path,1);Vec3_ZJ start{b->Position.X-a->Position.X,b->Position.Y-a->Position.Y,0};
    a=Path_Key_At_ZJ(path,count-2);b=Path_Key_At_ZJ(path,count-1);Vec3_ZJ end{b->Position.X-a->Position.X,b->Position.Y-a->Position.Y,0};
    if(Sqrt_ZJ(end.Y*end.Y+end.X*end.X+0.0f)==0.0f)return;
    Normalize_ZJ(&start);Normalize_ZJ(&end);a=Path_Key_At_ZJ(path,0);
    order.Origin={a->Position.X,a->Position.Y,a->Position.Z};order.Direction={start.X,start.Y,start.Z};
    reimpl::original<void(*)(void**,void**,std::int64_t,bool(*)(const void*,const void*))>(0x1402998c0)(reinterpret_cast<void**>(selected->First),reinterpret_cast<void**>(selected->Last),static_cast<std::int64_t>(selected->size()),reimpl::original<bool(*)(const void*,const void*)>(0x14043b210));
    order.Direction={start.Y,-start.X,0};
    for(float fraction=*engine::config::Game_Constants_Field<float,0x154c>();fraction>-1.0f;fraction-=0.2f) {
        using Fit=std::uint32_t(*)(void*,void*,float,const float*,float,std::uint8_t,void*);
        if(static_cast<std::uint8_t>(reimpl::original<Fit>(0x14043d380)(selected,command,radius,&end.X,fraction,0,excluded))) {reimpl::original<Fit>(0x14043d380)(selected,command,radius,&end.X,fraction,1,excluded);return;}
    }
}
REIMPL_REPLACE(0x140438c10,leaf::Arrange_Formation_Groups_ZJ);
void Queue_Formation_Command_ZJ(void* self,void* input) {
    auto* owner=static_cast<Formation_Owner_ZJ*>(self);auto* s=&owner->Formation;auto* extra=static_cast<Formation_Extra_ZJ*>(self);auto* command=static_cast<Command_ZJ*>(input);
    auto* mode=Current_Mode_ZJ();std::int32_t modeKind=mode?reinterpret_cast<std::int32_t(*)(void*)>(mode->Vtable[28])(mode):*engine::modes::Manager_Field<std::int32_t,0x1c>();
    if(modeKind==2 && command->Target) {void* parent=reinterpret_cast<Target_Parent_ZJ*>(command->Target)->Parent;if(parent && static_cast<Transfer_Object_ZJ*>(parent)->TeamInterface!=-1)return;}
    if(!command->Kind || (command->Kind==3 && !command->Target) || (command->Target && (command->Target->Flags&2)))return;
    for(std::uint32_t i=0;i<s->Objects.size();++i)if(auto* object=Formation_Object_ZJ(s,i)) {
        if(GameObject_Has_Active_Locomotion_PF(object))return;
        if(Is_Unit_Ability_Enabled_VU(object,5,1)) {Vec3_ZJ zero{0,0,0};::leaf::Perform_Ability_ZH(object,5,0,&zero,-1,0x3fffff);}
    }
    while(static_cast<std::uint32_t>(s->Commands.size())>1) {
        auto* last=Last_Command_ZJ(s);
        if(command->Kind==3) {if(Mask_ZJ(last,2))break;last=Last_Command_ZJ(s);if(last->Flag5E || last->Id!=command->Id)break;}
        else if(last->Kind==3 || last->Flag5E)break;
        Pop_Command_ZJ(s);
    }
    auto* object=Formation_Object_ZJ(s,0);Command_ZJ copy;Copy_Command_ZJ(&copy,command);
    if(copy.Target && !Mask_ZJ(&copy,2)) {
        if(extra->Kind==1) {
            Formation_ZJ local;reimpl::original<void*(*)(void*,void*)>(0x14040d160)(&local,s);
            reimpl::original<void(*)(void*,std::uint32_t)>(0x140425c30)(&local.Commands,0);Append_Command_ZJ(&local.Commands,command);
            game_stl::Vector<Formation_ZJ> groups{nullptr,nullptr,nullptr};
            reimpl::original<void*(*)(void*,std::uint64_t,const void*)>(0x14040af80)(&groups,0,&local);
            Arrange_Formation_Groups_ZJ(&copy,&groups,s);
            if(static_cast<std::int32_t>(groups.First->Commands.size())!=0) {void* selected=static_cast<void*>(foundation::Last_Formation_Order(groups.First));reimpl::original<void*(*)(void*,const void*)>(0x14040d880)(&copy,selected);}
            if(groups.First) {for(auto* group=groups.First;group!=groups.Last;++group)reimpl::original<void(*)(void*)>(0x14040d940)(group);game_stl::Free_Storage(&groups);}
            reimpl::original<void(*)(void*)>(0x14040d940)(&local);
        }
        Vec3_ZJ point;void* reference=leaf::Nearest_Eligible_To_Centroid_PZ(s,&point.X);
        if(reference) {
            void* storage=game_stl::Game_New(0x70);
            void* tracker=storage?leaf::Construct_Path_Cursor_T(storage,&extra->Path):nullptr;
            float value=leaf::Distance_Along_Path_KR(self,reference);
            leaf::Advance_Path_Distance_CD(tracker,value);extra->Tracker=tracker;extra->TrackerIndex=0xffffffff;
        }
        auto* context=static_cast<Command_Context_ZJ*>(command->Context);
        if(!context || (context->Type && context->Type->Enabled==1 && context->Value<=0.0f)) {
            void* result=leaf::Find_Preferred_Attachment_NE(command->Target,object);if(result)copy.Context=result;
        }
    }
    Append_Command_ZJ(&s->Commands,&copy);
    if(engine::application::space_trace::hardpoints)
        engine::application::space_trace::Observe_Formation(self,"append",static_cast<int>(s->Commands.size())-1);
    if(object) {Vec3_ZJ out;extra->Destination=*reinterpret_cast<Vec3_ZJ*>(leaf::Clamp_Position_To_Mode_PT(&copy,&out.X,object));}
    if(copy.Target)for(std::uint32_t signal:{0x10u,0x1au,0x2eu}) {
        auto* source=command->Target;void* generator=source?source->Signal:nullptr;
        leaf::Attach_Signal_If_Present_QP(statics::Signal_Generator(),generator,self,signal);
    }
    extra->Distance=-1.0f;extra->Counter=0;leaf::Refresh_Object_Positions_MP(s);
}
REIMPL_REPLACE(0x14041fd30,leaf::Queue_Formation_Command_ZJ);
}

namespace {
struct Bounds_ZJ { Vec3_ZJ Center,Extent; };
struct Cell_ZJ { std::uint8_t Pad[0x90]; std::uint8_t Region[8]; };
static_assert(offsetof(Cell_ZJ,Region)==0x90);
}
namespace leaf {
void Evade_Damage_Source_ZJ(void* self,void* source) {
    if(!source)return;
    auto* owner=static_cast<Behavior_ZJ*>(self);auto* other=static_cast<Object_ZJ*>(source);auto* mode=Current_Mode_ZJ();
    // GameModeClass slot 69: shared game_interfaces.hpp declaration (movement system).
    void* system=reinterpret_cast<void*(*)(void*)>(mode->Vtable[69])(mode);if(!system)return;
    auto* object=owner->Object;void* member=object;
    if(reinterpret_cast<Transfer_Object_ZJ*>(object)->TeamInterface!=-1) member=reimpl::original<void*(*)(void*)>(0x1404ec820)(object->Team);
    void* group=gameobject::Locomotor_Formation(system,member);if(!group)return;
    const Vec3_ZJ position=owner->Object->Position;float otherY=other->Position.Y,otherX=other->Position.X;
    auto* point=static_cast<Vec3_ZJ*>(foundation::First_Movement_Order(group));Vec3_ZJ goal=*point;
    float dz=goal.Z-position.Z,dx=goal.X-position.X,dy=goal.Y-position.Y;
    float length=Sqrt_ZJ(dy*dy+dx*dx+dz*dz);
    if(length>0.0f){float inverse=1.0f/length;dx*=inverse;dy*=inverse;dz*=inverse;}
    Vec3_ZJ side;
    if(((otherY-goal.Y)*position.X-(position.Y-goal.Y)*otherX)+(position.Y-otherY)*goal.X>0.0f)side={-dy,dx,dz};
    else side={dy,-dx,dz};
    Vec3_ZJ diagonal{dx+side.X,dy+side.Y,0};Normalize_ZJ(&diagonal);
    float radius=::leaf::Get_Object_Scale_WI(other->Type,other);float distance=radius-length;
    Vec3_ZJ destination{position.X+distance*diagonal.X,distance*diagonal.Y+position.Y,distance*diagonal.Z+position.Z};
    Bounds_ZJ bounds;
    mode=Current_Mode_ZJ();
    // GameModeClass slot 65: 14035e390, 1403b8150, 1404d77e0 all write six floats to RDX.
    // XMM1 is a position temporary, not an argument (confirmed implementations).
    reinterpret_cast<Bounds_ZJ*(*)(void*,Bounds_ZJ*)>(mode->Vtable[65])(mode,&bounds);
    float low=bounds.Center.X-bounds.Extent.X;
    destination.X=low>destination.X?low:_mm_cvtss_f32(_mm_min_ss(_mm_set_ss(bounds.Extent.X+bounds.Center.X),_mm_set_ss(destination.X)));
    low=bounds.Center.Y-bounds.Extent.Y;
    destination.Y=low>destination.Y?low:_mm_cvtss_f32(_mm_min_ss(_mm_set_ss(bounds.Extent.Y+bounds.Center.Y),_mm_set_ss(destination.Y)));
    void* grid=*engine::modes::Tactical_Perception_Grid_Field<void*>();
    if(grid) {
        mode=Current_Mode_ZJ();auto kind=mode?reinterpret_cast<std::int32_t(*)(void*)>(mode->Vtable[28])(mode):*engine::modes::Manager_Field<std::int32_t,0x1c>();
        Vec3_ZJ* adjusted=nullptr;bool adjustedCalled=false;
        if(kind==1) {
            // GameModeClass slot 48: LandMode 1403b7f50 reads RCX,RDX and returns cell; others return zero.
            auto* cell=reinterpret_cast<Cell_ZJ*(*)(void*,const Vec3_ZJ*)>(Current_Mode_ZJ()->Vtable[48])(Current_Mode_ZJ(),&destination);
            if(cell) {adjustedCalled=true;void* player=Find_Player_ZJ(Owner_ZJ(owner->Object));adjusted=reimpl::original<Vec3_ZJ*(*)(void*,Vec3_ZJ*,void*,std::int64_t,void*)>(0x1406552a0)(*engine::modes::Tactical_Perception_Grid_Field<void*>(),&side,cell->Region,-1,player);}
        } else {
            adjustedCalled=true;float width=*engine::config::Game_Constants_Field<float,0x10d0>();float box[4]={destination.X-width/2.0f,destination.Y-width/2.0f,width,width};
            void* player=Find_Player_ZJ(Owner_ZJ(owner->Object));adjusted=reimpl::original<Vec3_ZJ*(*)(void*,Vec3_ZJ*,void*,std::int64_t,void*)>(0x140655070)(*engine::modes::Tactical_Perception_Grid_Field<void*>(),&side,box,-1,player);
        }
        if(adjustedCalled)destination=*adjusted;
    }
    Command_ZJ command;
    command.Position=destination;command.Padding0C=0;command.Data10=0;command.Data18=0x5d5e0b6b5d5e0b6b;command.Data20=0x5d5e0b6b;command.Kind=1;command.Target=nullptr;command.Context=nullptr;
    command.Data38=0;command.Data3C=0;command.Data40=0;command.Heading=0;command.Flags=0;command.Data4C=0x3f;command.Id=0;command.Data54=0x3c23d70a;command.Data58=0;
    command.Flag5C=0;command.Flag5D=0;command.Flag5E=0;command.Flag5F=0;command.Flag60=1;command.Flag61=0;command.Flag62=0;command.Flag63=1;
    object=owner->Object;
    if(reinterpret_cast<Transfer_Object_ZJ*>(object)->TeamInterface==-1) {
        reimpl::original<void(*)(void*,void*)>(0x140424850)(group,object);member=owner->Object;
    } else {
        member=reimpl::original<void*(*)(void*)>(0x1404ec820)(object->Team);
        reimpl::original<void(*)(void*,void*)>(0x140424850)(group,member);
    }
    group=gameobject::Locomotor_Formation(system,member);
    if(group) {
        // Original gives this temporary the region rbp-10..next local at +100 (0x110 bytes).
        struct Saved_Command_ZJ { Command_ZJ Command; std::uint8_t Pad[0xa8]; } saved;
        void* old=foundation::First_Movement_Order(group);
        reimpl::original<void*(*)(void*,const void*)>(0x14040d880)(&saved,old);
        Queue_Formation_Command_ZJ(group,&command);
        reimpl::original<void(*)(void*,void*,std::uint32_t)>(0x140423c10)(group,&saved,0);
    }
}
REIMPL_REPLACE(0x14058e370,leaf::Evade_Damage_Source_ZJ);
}

namespace {
struct Matrix_ZJ { float Row[3][4]; };
static_assert(sizeof(Matrix_ZJ)==0x30);
// Projectile type fields read by the damage/effect paths.
struct Impact_Type_ZJ {
 std::uint8_t Pad[0x41]; std::uint8_t Damageable; std::uint8_t Pad42[7]; std::uint8_t UsesVictimBone;
 std::uint8_t Pad4A[0x60]; std::uint8_t RadialFalloff; std::uint8_t PadAB[0xc]; std::uint8_t Attach;
 std::uint8_t PadB8[0x40]; game_stl::String Name;
 std::uint8_t Pad118[0x360]; float RandomDelay,Damage,Radius; std::int32_t Limit,Steps;
 std::uint8_t Pad48C[0x24]; void* Faction;
 std::uint8_t Pad4B8[0x7c8]; struct Effect_Record_ZJ* HitEffects; std::int32_t HitCount;
 std::uint8_t PadC8C[0x34]; struct Effect_Record_ZJ* DeathEffects; std::int32_t DeathCount;
 std::uint8_t PadCCC[0xd64]; void* HitEffect; std::uint8_t Pad1A38[8]; void* LowEffect;
 std::uint8_t Pad1A48[0x28]; void* DeathEffect; std::uint8_t Pad1A78[0x66c]; float Impulse;
 std::uint8_t Pad20E8[0x378]; float Propagation;
};
struct Effect_Record_ZJ { void* Unknown; Impact_Type_ZJ* Type; };
static_assert(sizeof(Effect_Record_ZJ)==0x10);
static_assert(offsetof(Impact_Type_ZJ,Damageable)==0x41);
static_assert(offsetof(Impact_Type_ZJ,UsesVictimBone)==0x49);
static_assert(offsetof(Impact_Type_ZJ,RadialFalloff)==0xaa);
static_assert(offsetof(Impact_Type_ZJ,Attach)==0xb7);
static_assert(offsetof(Impact_Type_ZJ,Name)==0xf8);
static_assert(offsetof(Impact_Type_ZJ,RandomDelay)==0x478);
static_assert(offsetof(Impact_Type_ZJ,Damage)==0x47c);
static_assert(offsetof(Impact_Type_ZJ,Radius)==0x480);
static_assert(offsetof(Impact_Type_ZJ,Limit)==0x484);
static_assert(offsetof(Impact_Type_ZJ,Steps)==0x488);
static_assert(offsetof(Impact_Type_ZJ,Faction)==0x4b0);
static_assert(offsetof(Impact_Type_ZJ,HitEffects)==0xc80);
static_assert(offsetof(Impact_Type_ZJ,HitCount)==0xc88);
static_assert(offsetof(Impact_Type_ZJ,DeathEffects)==0xcc0);
static_assert(offsetof(Impact_Type_ZJ,DeathCount)==0xcc8);
static_assert(offsetof(Impact_Type_ZJ,HitEffect)==0x1a30);
static_assert(offsetof(Impact_Type_ZJ,LowEffect)==0x1a40);
static_assert(offsetof(Impact_Type_ZJ,DeathEffect)==0x1a70);
static_assert(offsetof(Impact_Type_ZJ,Impulse)==0x20e4);
static_assert(offsetof(Impact_Type_ZJ,Propagation)==0x2460);
struct Impact_Source_ZJ { std::uint8_t Pad[0x58]; std::uint32_t ObjectId; std::uint8_t Pad5C[0x14]; std::uint32_t DamageType; std::uint8_t Pad74[0x24]; Vec3_ZJ Direction; };
static_assert(offsetof(Impact_Source_ZJ,ObjectId)==0x58);
static_assert(offsetof(Impact_Source_ZJ,DamageType)==0x70);
static_assert(offsetof(Impact_Source_ZJ,Direction)==0x98);
struct Bone_Metadata_ZJ { std::uint8_t Pad[0x4d]; std::uint8_t Active; std::uint8_t Pad4E[0x52]; game_stl::String Name; };
static_assert(offsetof(Bone_Metadata_ZJ,Active)==0x4d);
static_assert(offsetof(Bone_Metadata_ZJ,Name)==0xa0);
struct Bone_ZJ { std::uint8_t Pad[0x20]; Bone_Metadata_ZJ* Metadata; };
static_assert(offsetof(Bone_ZJ,Metadata)==0x20);
struct Impact_Model_ZJ { std::uint8_t Pad[0xa8]; std::int32_t Kind; };
static_assert(offsetof(Impact_Model_ZJ,Kind)==0xa8);
struct Impact_Object_ZJ { std::uint8_t Pad[0x2d0]; Pointer_Vector_ZJ* Bones; std::uint8_t Pad2D8[0x61]; std::int8_t ImpulseInterface; };
static_assert(offsetof(Impact_Object_ZJ,Bones)==0x2d0);
static_assert(offsetof(Impact_Object_ZJ,ImpulseInterface)==0x339);
using Create_ZJ=void*(*)(void*,void*,std::int32_t,const float*,const float*,std::uint8_t,std::uint8_t);
Matrix_ZJ Identity_ZJ() { return {{{1,0,0,0},{0,1,0,0},{0,0,1,0}}}; }
void Attach_Impact_ZJ(Object_ZJ* effect,Object_ZJ* victim,std::uint32_t bone,const Matrix_ZJ& inverse,const Vec3_ZJ& position,const Matrix_ZJ* rotation) {
 Matrix_ZJ local,combined;
 if(rotation) {local=*rotation;local.Row[0][3]=position.X;local.Row[1][3]=position.Y;local.Row[2][3]=position.Z;}
 for(int i=0;i<3;++i) {
  float a=inverse.Row[i][0],b=inverse.Row[i][1],c=inverse.Row[i][2];
  if(rotation)for(int j=0;j<3;++j)combined.Row[i][j]=(b*local.Row[1][j]+a*local.Row[0][j])+c*local.Row[2][j];
  else {
   // Keep zero multiplications: the original does not simplify its identity product.
   combined.Row[i][0]=(b*0.0f+a)+c*0.0f;
   combined.Row[i][1]=(a*0.0f+b)+c*0.0f;
   combined.Row[i][2]=(b*0.0f+a*0.0f)+c;
  }
  combined.Row[i][3]=((position.Y*b+position.X*a)+position.Z*c)+inverse.Row[i][3];
 }
 void* model=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(effect->Model));
 reimpl::original<void(*)(void*,const Matrix_ZJ*)>(0x14013f910)(model,&combined);
 Vec3_ZJ zero{0,0,0};reimpl::original<void(*)(void*,void*,std::uint32_t,const Vec3_ZJ*)>(0x14038d320)(effect,victim,bone,&zero);
}
}
namespace leaf {
void Apply_Projectile_Damage_ZJ(void* self,void* projectile,void* target,float damage,std::uint8_t flag,const float* position,const char* name,const float* normal,float* fraction,float delay,void* extra,std::uint8_t* output) {
 auto* source=static_cast<Object_ZJ*>(projectile);auto* victim=static_cast<Object_ZJ*>(target);
 if(!source || !victim || !source->Type || !source->SourceData)return;
 auto* type=static_cast<Impact_Type_ZJ*>(source->Type);auto* data=static_cast<Impact_Source_ZJ*>(source->SourceData);
 if(fraction)*fraction=1.0f;std::uint8_t shieldHit=0;if(output)*output=0;
 if(type->UsesVictimBone==1) {auto* bone=static_cast<Bone_ZJ*>(Select_Random_Active_Child_CQ(victim));if(bone && bone->Metadata && bone->Metadata->Name.Size>0)name=bone->Metadata->Name.c_str();}
 game_stl::String copied;game_stl::Construct_Empty(&copied);
 if(name)leaf::Assign_String_TA(&copied,name,std::strlen(name));
 if(type->RandomDelay>0.0f)delay=reimpl::original<float(*)(void*,float,float)>(0x1401ffbb0)(engine::simulation::Random_State_Field<void>(),type->RandomDelay*0.25f,type->RandomDelay);
 engine::application::Observe_Ion_Damage_Route(projectile,target,delay>0.0f?"delayed":"direct",data->DamageType,damage);
 if(delay>0.0f) {
  Debug_Printf("Delayed impact on %s (%u), damage %.3f type %u delay %.3f bone %s\n",
     static_cast<Impact_Type_ZJ*>(victim->Type)->Name.c_str(),victim->ObjectIndex,
     static_cast<double>(damage),data->DamageType,static_cast<double>(delay),copied.c_str());
  Apply_Or_Queue_Damage_ZJ(victim,data->DamageType,damage,projectile,delay,name);
  if(engine::application::Base_Title()){
   static bool observed=false;
   if(!observed){
    observed=true;
    std::fprintf(stderr,"Fork delayed impact returned: target=%u type=%u damage=%.4f delay=%.4f\n",
       unsigned(victim->ObjectIndex),data->DamageType,damage,delay);
   }
  }
 } else leaf::Take_Damage_ZT(victim,data->DamageType,damage,projectile,name,&shieldHit,fraction,0,0,0xffffffff,0,extra,flag,output);
 if(flag!=1 && position) {
  void* model=::game::Get_Hierarchy_Model(victim->Model);Matrix_ZJ inverse=Identity_ZJ();std::uint32_t bone=0;
  if(copied.Size) {auto index=std::bit_cast<std::int32_t>(Find_Resource_Name_Index_BS(model,copied.c_str()));if(index!=-1)bone=engine::graphics::Hierarchy_Key_As<std::uint32_t>(model,index);}
  alHModel_Copy_Matrix_NF(model,std::bit_cast<std::int32_t>(bone),&inverse);
  Matrix_ZJ transformed;Invert_Uniform_Scale_Transform_BW(&inverse,&transformed);inverse=transformed;
  auto* point=reinterpret_cast<const Vec3_ZJ*>(position);
  if(!shieldHit) {
   auto* effectType=type->LowEffect;
   if(!(*fraction<=0.75f) || !effectType)effectType=type->HitEffect;
   if(effectType) {auto* effect=static_cast<Object_ZJ*>(Create_Damage_Effect_ZJ(self,effectType,victim,position));if(effect && static_cast<Impact_Type_ZJ*>(effectType)->Attach)Attach_Impact_ZJ(effect,victim,bone,inverse,*point,nullptr);}
   auto* victimType=static_cast<Impact_Type_ZJ*>(victim->Type);
   if(victimType->HitCount>0) {
    auto index=reimpl::original<std::int32_t(*)(void*,std::int32_t,std::int32_t)>(0x1401ffb40)(engine::simulation::Random_State_Field<void>(),0,victimType->HitCount-1);
    auto* selected=static_cast<Impact_Type_ZJ*>(victim->Type)->HitEffects[index].Type;
    if(selected) {auto* effect=static_cast<Object_ZJ*>(Create_Damage_Effect_ZJ(self,selected,victim,position));if(selected->Attach)Attach_Impact_ZJ(effect,victim,bone,inverse,*point,nullptr);}
   }
   if(reinterpret_cast<Impact_Object_ZJ*>(victim)->ImpulseInterface!=-1) {
    // GameObjectClass slot 2 at 1404c7982: RCX victim, EDX=7, RAX interface.
    void* impulse=Query_ZJ(victim,7);reimpl::original<void(*)(void*,float,const Vec3_ZJ*)>(0x14062dde0)(impulse,type->Impulse,&data->Direction);
   }
  } else {
   Vec3_ZJ direction;
   if(static_cast<Impact_Model_ZJ*>(victim->Model)->Kind==-1) {direction={-data->Direction.X,-data->Direction.Y,-data->Direction.Z};normalize_constraint_vector(reinterpret_cast<float*>(&direction));}
   else {direction=*reinterpret_cast<const Vec3_ZJ*>(normal);if((direction.Y*data->Direction.Y+direction.X*data->Direction.X)+direction.Z*data->Direction.Z>0.0f)direction={-direction.X,-direction.Y,-direction.Z};}
   // Output at rbp+68 has 0x30 bytes before the next saved-register region.
   struct Angles_Out_ZJ {Vec3_ZJ Value;std::uint8_t Pad[0x24];} out;
   Vec3_ZJ zero{0,0,0};auto* angle=static_cast<Vec3_ZJ*>(Direction_To_Euler_BV(&out,&zero,&direction));
   Vec3_ZJ angles{angle->X+0.0f,angle->Y+90.0f,angle->Z+0.0f};
   auto spawn=[&](Impact_Type_ZJ* selected) {
    if(!selected || !reimpl::original<bool(*)(void*)>(0x1403751f0)(selected))return;
    auto* effect=static_cast<Object_ZJ*>(reimpl::original<Create_ZJ>(0x14029f810)(Current_Mode_ZJ()->Space,selected,Owner_ZJ(victim),position,&angles.X,1,0));
    if(selected->Attach) {Matrix_ZJ rotation;reimpl::original<void(*)(const Vec3_ZJ*,Matrix_ZJ*)>(0x14020b350)(&angles,&rotation);Attach_Impact_ZJ(effect,victim,bone,inverse,*point,&rotation);}
   };
   spawn(static_cast<Impact_Type_ZJ*>(type->DeathEffect));
   auto* victimType=static_cast<Impact_Type_ZJ*>(victim->Type);
   if(victimType->DeathCount>0) {auto index=reimpl::original<std::int32_t(*)(void*,std::int32_t,std::int32_t)>(0x1401ffb40)(engine::simulation::Random_State_Field<void>(),0,victimType->DeathCount-1);spawn(static_cast<Impact_Type_ZJ*>(victim->Type)->DeathEffects[index].Type);}
  }
 }
 game_stl::Tidy(&copied);
}
REIMPL_REPLACE(0x1404c73d0,leaf::Apply_Projectile_Damage_ZJ);
}

namespace {
void Append_Pointer_ZJ(Pointer_Vector_ZJ* v,void* value) {
 std::int32_t capacity=static_cast<std::int32_t>(v->Capacity<<1)>>1;
 if(v->Count>=capacity) {
  std::int32_t growth=capacity/10;if(growth<10)growth=10;
  std::uint32_t next=static_cast<std::uint32_t>(capacity)+static_cast<std::uint32_t>(growth);
  if(!next)Free_Vector_Buffer_ZJ(v);
  else {
   auto bytes=static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(next)))*8;
   if(!v->Data) {v->Data=static_cast<Object_ZJ**>((v->Capacity&0x80000000)?Heap_Allocate_ZJ(bytes):reimpl::original<void*(*)(std::uint64_t)>(0x140769c9c)(static_cast<std::int32_t>(next)<0?UINT64_MAX:bytes));v->Count=0;}
   else {
    Object_ZJ** data;
    if(v->Capacity&0x80000000)data=static_cast<Object_ZJ**>((*reimpl::at<void*(*)(void*,std::uint32_t,void*,std::uint64_t)>(reimpl::Import::KERNEL32_HeapReAlloc))(Process_Heap_ZJ(),0,v->Data,bytes));
    else {data=static_cast<Object_ZJ**>(reimpl::original<void*(*)(std::uint64_t)>(0x140769c9c)(static_cast<std::int32_t>(next)<0?UINT64_MAX:bytes));auto count=static_cast<std::int32_t>(next)<capacity?static_cast<std::int32_t>(next):capacity;for(std::int32_t i=0;i<count;++i)data[i]=v->Data[i];reimpl::original<void(*)(void*,std::uint64_t)>(0x140769c94)(v->Data,0);}
    v->Data=data;if(static_cast<std::int32_t>(next)<v->Count)v->Count=static_cast<std::int32_t>(next);
   }
   v->Capacity=(v->Capacity&0x80000000)|(next&0x7fffffff);
  }
 }
 v->Data[v->Count]=static_cast<Object_ZJ*>(value);++v->Count;
}
struct Impact_Player_ZJ {std::uint8_t Pad[0x4c];std::int32_t Id;std::uint8_t Pad50[0x18];void* Faction;};
static_assert(offsetof(Impact_Player_ZJ,Id)==0x4c);
static_assert(offsetof(Impact_Player_ZJ,Faction)==0x68);
struct Player_Array_ZJ {void** First;void** Last;};
static_assert(offsetof(Player_Array_ZJ,Last)==8);
// Ray result at rbp-28; query at rbp+10; ray occupies rbp+28..f8.
struct Ray_Result_ZJ {std::uint8_t Valid,Inside;std::uint8_t Pad02[2];float Fraction;Vec3_ZJ Normal;float Data14[2];Vec3_ZJ Position;std::uint8_t Pad28[0x10];};
static_assert(sizeof(Ray_Result_ZJ)==0x38);
static_assert(offsetof(Ray_Result_ZJ,Inside)==1);
static_assert(offsetof(Ray_Result_ZJ,Fraction)==4);
static_assert(offsetof(Ray_Result_ZJ,Normal)==8);
static_assert(offsetof(Ray_Result_ZJ,Data14)==0x14);
static_assert(offsetof(Ray_Result_ZJ,Position)==0x1c);
struct Ray_Query_ZJ {Ray_Result_ZJ* Result;std::uint64_t Zero;std::uint8_t Flag;std::uint8_t Pad11[3];std::uint32_t Kind;std::uint8_t Ray[0xd0];};
static_assert(offsetof(Ray_Query_ZJ,Zero)==8);
static_assert(offsetof(Ray_Query_ZJ,Flag)==0x10);
static_assert(offsetof(Ray_Query_ZJ,Kind)==0x14);
static_assert(offsetof(Ray_Query_ZJ,Ray)==0x18);
float Min_ZJ(float a,float b) {return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a),_mm_set_ss(b)));}
}
namespace leaf {
void Apply_Area_Damage_ZJ(void* self,void* projectile,const float* center,void* excluded,const char* excludedBone) {
 auto* source=static_cast<Object_ZJ*>(projectile);if(!source || !source->Type)return;
 auto* type=static_cast<Impact_Type_ZJ*>(source->Type);void* owner=Find_Player_ZJ(Owner_ZJ(source));if(!owner)return;
 auto* players=::players::Primary_Field<Player_Array_ZJ>();auto playerCount=static_cast<std::int32_t>(players->Last-players->First);float propagation=type->Propagation;
 for(std::int32_t playerIndex=0;playerIndex<playerCount;++playerIndex) {
  auto* player=static_cast<Impact_Player_ZJ*>(Find_Player_ZJ(playerIndex));if(!player)continue;
  float radius=type->Radius;
  if(source->SourceData && static_cast<Impact_Source_ZJ*>(source->SourceData)->ObjectId!=0x3fffff) {
   void* object=::collision::Find_Object_By_Id(Current_Mode_ZJ()->Ground,static_cast<Impact_Source_ZJ*>(source->SourceData)->ObjectId);
   if(object)radius*=collision::Object_Behavior_Factor(object,10);
  }
  if(!collision::Owners_Related(owner,player) && !type->Faction)continue;
  Vec3_ZJ point=*reinterpret_cast<const Vec3_ZJ*>(center);
  void* found=reimpl::original<void*(*)(void*,std::int64_t,std::int32_t,const Vec3_ZJ*,float,std::uint32_t,std::uint8_t)>(0x1402a8fb0)(Current_Mode_ZJ()->Ground,-1,player->Id,&point,radius,0x7fffffff,0);
  Pointer_Vector_ZJ objects;reimpl::original<void*(*)(void*,const void*)>(0x140046190)(&objects,found);
  const float stepScale=static_cast<float>(type->Steps)/radius;const float fractionScale=1.0f/static_cast<float>(static_cast<std::int32_t>(static_cast<std::uint32_t>(type->Steps)+1));
  std::int32_t processed=0;
  for(std::int32_t index=0;index<objects.Count;++index) {
   auto* object=objects.Data[index];if(!object)continue;
   if(object==excluded && reimpl::original<std::int32_t(*)(void*)>(0x14038dff0)(object)<=0)continue;
   if(static_cast<Impact_Type_ZJ*>(object->Type)->Damageable!=1)continue;
   if(type->Faction) {auto* objectPlayer=static_cast<Impact_Player_ZJ*>(Find_Player_ZJ(Owner_ZJ(object)));if(objectPlayer && objectPlayer->Faction==type->Faction)continue;}
   ++processed;float dx=object->Position.X-center[0],dy=object->Position.Y-center[1];float distance=Sqrt_ZJ(dx*dx+dy*dy);float factor=1.0f;
   if(type->RadialFalloff && radius>0.0f) {
    Ray_Result_ZJ result;result.Valid=1;result.Inside=0;result.Fraction=1.0f;result.Normal={0,0,0};result.Data14[0]=1.0f;result.Data14[1]=0;result.Position={0,0,0};
    Ray_Query_ZJ query;query.Result=&result;query.Zero=0;query.Flag=0;query.Kind=1;
    engine::graphics::Set_Query_Segment(query.Ray,center,&object->Position.X);
    if(reimpl::original<bool(*)(void*,void*)>(0x14038f900)(object,&query)) {
     if(result.Inside)distance=0.0f;
     else {dx=result.Position.X-center[0];dy=result.Position.Y-center[1];distance=Min_ZJ(Sqrt_ZJ(dx*dx+dy*dy),distance);}
    }
    float rounded=std::floor(distance*stepScale);float value=1.0f-rounded*fractionScale;
    factor=value<0.0f?0.0f:Min_ZJ(1.0f,value);
   }
   float delay=0.0f;if(distance>=1.0f)delay=(distance/radius)*propagation;
   if(reimpl::original<std::int32_t(*)(void*)>(0x14038dff0)(object)<1)Apply_Projectile_Damage_ZJ(self,source,object,factor*type->Damage,1,nullptr,nullptr,nullptr,nullptr,delay,nullptr,nullptr);
   else {
    auto* extraObject=reinterpret_cast<Impact_Object_ZJ*>(object);Pointer_Vector_ZJ selected{nullptr,nullptr,0,0x80000000};
    if(extraObject->Bones && extraObject->Bones->Count) {selected.Capacity=static_cast<std::uint32_t>(extraObject->Bones->Count)|0x80000000;selected.Data=static_cast<Object_ZJ**>(Heap_Allocate_ZJ(static_cast<std::uint64_t>(static_cast<std::int64_t>(extraObject->Bones->Count))*8));}
    const float radiusSquared=radius*radius;
    for(std::int32_t i=0;i<(extraObject->Bones?extraObject->Bones->Count:0);++i) {
     auto* bone=reimpl::original<Bone_ZJ*(*)(void*,std::int32_t)>(0x140396cb0)(object,i);if(!bone || !bone->Metadata->Active)continue;
     if(object==excluded && bone->Metadata && reimpl::original<std::int32_t(*)(const char*,const char*,std::uint8_t,std::uint32_t)>(0x140200ea0)(excludedBone,bone->Metadata->Name.c_str(),1,0)==0)continue;
     Vec3_ZJ location;reimpl::original<Vec3_ZJ*(*)(void*,Vec3_ZJ*)>(0x140385c70)(bone,&location);
     float x=center[0]-location.X,y=center[1]-location.Y,z=center[2]-location.Z;
     if(radiusSquared>(x*x+y*y)+z*z)Append_Pointer_ZJ(&selected,bone);
    }
    const std::int32_t selectedCount=selected.Count;
    for(std::int32_t i=0;i<selectedCount;++i) {
     auto* bone=reinterpret_cast<Bone_ZJ*>(selected.Data[i]);const char* boneName=bone->Metadata?bone->Metadata->Name.c_str():nullptr;
     Vec3_ZJ location;reimpl::original<Vec3_ZJ*(*)(void*,Vec3_ZJ*)>(0x140385c70)(bone,&location);
     float x=center[0]-location.X,y=center[1]-location.Y,z=center[2]-location.Z;float length=Sqrt_ZJ((x*x+y*y)+z*z);
     Apply_Projectile_Damage_ZJ(self,source,object,(factor*type->Damage)/static_cast<float>(selectedCount),1,nullptr,boneName,nullptr,nullptr,(length/radius)*propagation,nullptr,nullptr);
    }
    Free_Vector_Buffer_ZJ(&selected);
   }
   if(processed>=type->Limit){Free_Vector_Buffer_ZJ(&objects);return;}
  }
  Free_Vector_Buffer_ZJ(&objects);
 }
}
REIMPL_REPLACE(0x1404c7f70,leaf::Apply_Area_Damage_ZJ);
}

namespace {
// GameObjectClass overlays used by its team recreation routine.
struct Team_Spawn_Object_ZJ {std::uint8_t Pad[0xa8];void* Movement;void* Control;std::uint8_t PadB8[0x1f8];Object_ZJ* Formation;void* Manager;std::uint8_t Pad2C0[0x3d0];void* Behavior2C;};
static_assert(offsetof(Team_Spawn_Object_ZJ,Movement)==0xa8);
static_assert(offsetof(Team_Spawn_Object_ZJ,Control)==0xb0);
static_assert(offsetof(Team_Spawn_Object_ZJ,Formation)==0x2b0);
static_assert(offsetof(Team_Spawn_Object_ZJ,Manager)==0x2b8);
static_assert(offsetof(Team_Spawn_Object_ZJ,Behavior2C)==0x690);
struct Team_Spawn_Type_ZJ {std::uint8_t Pad[0x1e58];void* Template;};
static_assert(offsetof(Team_Spawn_Type_ZJ,Template)==0x1e58);
struct Team_Template_ZJ {
 std::uint8_t Pad[0x978];Effect_Record_ZJ* Members;std::int32_t Count;
 std::uint8_t Pad984[0x1e44-0x984];std::int32_t GroupSize;
};
static_assert(offsetof(Team_Template_ZJ,GroupSize)==0x1e44);
static_assert(offsetof(Team_Template_ZJ,Members)==0x978);
static_assert(offsetof(Team_Template_ZJ,Count)==0x980);
struct Team_Movement_ZJ {std::uint8_t Pad[0x1f0];void* Coordinator;};
static_assert(offsetof(Team_Movement_ZJ,Coordinator)==0x1f0);
struct Team_Behavior_ZJ {std::uint8_t Pad[0x60];void* Effect;};
static_assert(offsetof(Team_Behavior_ZJ,Effect)==0x60);
struct Team_Control_ZJ {std::uint8_t Pad[8];std::uint8_t Enabled;};
static_assert(offsetof(Team_Control_ZJ,Enabled)==8);
Vec3_ZJ Team_Position_ZJ(const Matrix_ZJ& matrix,const Vec3_ZJ& offset,const Vec3_ZJ& position,bool existing) {
 Vec3_ZJ result;
 for(int row=0;row<3;++row) {
  float a=matrix.Row[row][0]*offset.X,b=matrix.Row[row][1]*offset.Y,c=matrix.Row[row][2]*offset.Z;
  // The existing-team loop uses x+y for rows zero and one, y+x for row two.
  float value=(existing && row<2)?a+b:b+a;
  value=(value+c)+matrix.Row[row][3];
  if(row==0)result.X=value+position.X;else if(row==1)result.Y=value+position.Y;else result.Z=value+position.Z;
 }
 return result;
}
}
namespace leaf {
bool Recreate_Team_ZJ(void* self,std::uint8_t enabled) {
 if(!enabled||!self)return false;
 auto* object=static_cast<Object_ZJ*>(self);auto* state=static_cast<Team_Spawn_Object_ZJ*>(self);
 if(!object->Type)return false;
 auto* type=static_cast<Team_Template_ZJ*>(static_cast<Team_Spawn_Type_ZJ*>(object->Type)->Template);
 if(!type||type->Count<=0||!type->Members)return false;
 if(!state->Formation&&type->GroupSize<=0)return false;
 for(std::int32_t i=state->Formation?0:1;i<type->Count;++i)
  if(!type->Members[i].Type)return false;
 const std::int32_t owner=Owner_ZJ(self);Vec3_ZJ rotation=object->Rotation;Matrix_ZJ matrix=Identity_ZJ();
 Euler_Degrees_Matrix_CH(&object->Rotation.X,&matrix.Row[0][0]);
 void* coordinator=state->Movement?static_cast<Team_Movement_ZJ*>(state->Movement)->Coordinator:nullptr;
 Object_ZJ* team=state->Formation;
 if(!team) {
  const std::int32_t count=type->Count;
  foundation::OwnedTrivialVector<Object_ZJ*> members,output;
  members.Append(object);
  for(std::int32_t i=1;i<count;++i) {
   Vec3_ZJ offset;auto* value=static_cast<Vec3_ZJ*>(Int_Triple_Table_Get(type,&offset,i));
   Vec3_ZJ position=Team_Position_ZJ(matrix,*value,object->Position,false);
   void* created=Create_Object_ZI(Current_Mode_ZJ()->Ground,type->Members[i].Type,owner,&position.X,&rotation.X,1,0);
   if(!created)return false;
   members.Append(static_cast<Object_ZJ*>(created));
   if(coordinator)::leaf::Add_Formation_Object_ZH(coordinator,created,1);
  }
  team=static_cast<Object_ZJ*>(Create_Team_ZI(Current_Mode_ZJ()->Ground,members.Storage(),type,0,output.Storage(),0));
  if(!team||!Query_ZJ(team,0x16))return false;
  if(coordinator)reimpl::original<void(*)(void*)>(0x140422040)(coordinator);
 } else {
  void* behavior=Query_ZJ(team,0x16);if(!behavior)return false;
  const auto count=collision::Interface_Member_Count(behavior);if(!count)return false;
  const std::int32_t desired=type->Count;if(count==desired)return true;
  for(std::int32_t i=0;i<desired;++i) {
   void* memberType=type->Members[i].Type;Vec3_ZJ offset;auto* value=static_cast<Vec3_ZJ*>(Int_Triple_Table_Get(type,&offset,i));
   Vec3_ZJ position=Team_Position_ZJ(matrix,*value,object->Position,true);
   if(memberType!=object->Type) {
    void* created=Create_Object_ZI(Current_Mode_ZJ()->Ground,memberType,owner,&position.X,&rotation.X,1,0);
    if(!created)return false;
    Add_Team_Member_QT(behavior,created);
    if(collision::Interface_Member_Count(behavior)==desired)break;
   }
  }
 }
 auto* teamState=reinterpret_cast<Team_Spawn_Object_ZJ*>(team);
 if(teamState->Movement && reinterpret_cast<Transfer_Object_ZJ*>(team)->Locomotor!=-1) {
  void* movement=Query_ZJ(team,1);
  // Signature from call site 1403a30a8: RCX receiver, EDX=0, AL tested, slot 56.
  if(movement && (*static_cast<bool(***)(void*,std::uint32_t)>(movement))[56](movement,0)) {
   void* leader=static_cast<Team_Movement_ZJ*>(teamState->Movement)->Coordinator;
   if(leader) {
    void* receiver=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x220>(leader));if(!receiver)return false;
    // Signature from call sites 1403a30e0/30f0: RCX receiver, RDX team; second adds R8D=0.
    (*static_cast<void(***)(void*,void*)>(receiver))[4](receiver,team);
    (*static_cast<void(***)(void*,void*,std::uint32_t)>(receiver))[3](receiver,team,0);
   }
  }
 }
 void* behavior;
 if(!engine::ability::Flag2a(engine::ability::Table_As<void>(),0x2c) && reinterpret_cast<Transfer_Object_ZJ*>(object)->TeamInterface!=-1) {
  behavior=nullptr;
  if(object->Team) {void* representative=Get_First_Node_Link(object->Team);behavior=::leaf::Scan_Records_From_Index_Entry(representative,0x2c);}
 } else behavior=state->Behavior2C;
 // A member may have left during formation creation. The effect is
 // optional and must not prevent ownership and recharge bookkeeping.
 void* effectType=behavior?static_cast<Team_Behavior_ZJ*>(behavior)->Effect:nullptr;
 if(effectType) {
  void* teamBehavior=Query_ZJ(team,0x16);if(!teamBehavior)return false;
  for(std::int32_t i=0;i<collision::Interface_Member_Count(teamBehavior);++i) {
   auto* child=static_cast<Object_ZJ*>(collision::Interface_Member_At(teamBehavior,i));
   void* effect=Create_Object_ZI(reinterpret_cast<Team_Spawn_Object_ZJ*>(child)->Manager,effectType,Owner_ZJ(child),&child->Position.X,&child->Rotation.X,0,0);
   if(effect) {Vec3_ZJ zero{0,0,0};reimpl::original<void(*)(void*,void*,std::uint32_t,const Vec3_ZJ*)>(0x14038d320)(effect,child,0,&zero);}
  }
 }
 if(state->Control && static_cast<Team_Control_ZJ*>(state->Control)->Enabled) {
  Detach_Player_Membership_RH(Current_Mode_ZJ()->Ground,team,owner,0);
  reimpl::original<void(*)(void*,void*,std::int32_t)>(0x1402bd360)(Current_Mode_ZJ()->Ground,team,owner);
 }
 if(reinterpret_cast<Effect_Object_ZJ*>(object)->Category378!=-1) {void* interface46=Query_ZJ(object,0x46);if(interface46)::leaf::Arm_Modified_Recharge_VV(interface46,0x2c);}
 return true;
}
REIMPL_REPLACE(0x1403a2970,leaf::Recreate_Team_ZJ);
}

namespace {
static_assert(offsetof(Vec3_ZJ,X)==0x0);
static_assert(offsetof(Vec3_ZJ,Y)==0x4);
static_assert(offsetof(Vec3_ZJ,Z)==0x8);
static_assert(offsetof(Damage_Record_ZJ,Type)==0x0);
static_assert(offsetof(Damage_Record_ZJ,Damage)==0x4);
static_assert(offsetof(Damage_Record_ZJ,SourceOwner)==0x8);
static_assert(offsetof(Damage_Record_ZJ,Frames)==0xc);
static_assert(offsetof(Damage_Record_ZJ,SourceId)==0x10);
static_assert(offsetof(Object_ZJ,Vtable)==0x0);
static_assert(offsetof(Mode_ZJ,Vtable)==0x0);
static_assert(offsetof(Pointer_Vector_ZJ,Vtable)==0x0);
static_assert(offsetof(Path_Key_ZJ,Position)==0x0);
static_assert(offsetof(Path_Key_ZJ,Direction)==0xc);
static_assert(offsetof(Path_Key_ZJ,Value)==0x18);
static_assert(offsetof(Path_Key_ZJ,Orientation)==0x1c);
static_assert(offsetof(Path_Key_ZJ,Flags)==0x2c);
static_assert(offsetof(Path_Key_ZJ,Extra)==0x30);
static_assert(offsetof(Path_ZJ,Keys)==0x0);
static_assert(offsetof(Path_ZJ,Words)==0x18);
static_assert(offsetof(Path_ZJ,Value34)==0x34);
static_assert(offsetof(Path_ZJ,Scalar)==0x38);
static_assert(offsetof(Path_ZJ,Extra3C)==0x3c);
static_assert(offsetof(Path_ZJ,Extra40)==0x40);
static_assert(offsetof(Command_ZJ,Position)==0x0);
static_assert(offsetof(Command_ZJ,Padding0C)==0xc);
static_assert(offsetof(Command_ZJ,Data10)==0x10);
static_assert(offsetof(Command_ZJ,Data18)==0x18);
static_assert(offsetof(Command_ZJ,Data20)==0x20);
static_assert(offsetof(Command_ZJ,Data38)==0x38);
static_assert(offsetof(Command_ZJ,Data3C)==0x3c);
static_assert(offsetof(Command_ZJ,Data40)==0x40);
static_assert(offsetof(Command_ZJ,Data4C)==0x4c);
static_assert(offsetof(Command_ZJ,Data54)==0x54);
static_assert(offsetof(Command_ZJ,Data58)==0x58);
static_assert(offsetof(Command_ZJ,Flag5C)==0x5c);
static_assert(offsetof(Command_ZJ,Flag5D)==0x5d);
static_assert(offsetof(Command_ZJ,Flag5F)==0x5f);
static_assert(offsetof(Command_ZJ,Flag60)==0x60);
static_assert(offsetof(Command_ZJ,Flag62)==0x62);
static_assert(offsetof(Command_ZJ,Flag63)==0x63);
static_assert(offsetof(Path_Query_ZJ,Start)==0x0);
static_assert(offsetof(Path_Query_ZJ,End)==0xc);
static_assert(offsetof(Path_Query_ZJ,TypeValue)==0x20);
static_assert(offsetof(Path_Query_ZJ,TypeExtra)==0x24);
static_assert(offsetof(Path_Query_ZJ,Zero)==0x28);
static_assert(offsetof(Path_Query_ZJ,One)==0x30);
static_assert(offsetof(Path_Query_ZJ,Scale)==0x34);
static_assert(offsetof(Path_Query_ZJ,Zero28)==0x38);
static_assert(offsetof(Path_Query_ZJ,Flag2E)==0x3e);
static_assert(offsetof(Path_Query_ZJ,Flag2F)==0x3f);
static_assert(offsetof(Path_Query_ZJ,Flags30)==0x40);
static_assert(offsetof(Delay_Node_ZJ,Next)==0x0);
static_assert(offsetof(Delay_Node_ZJ,Previous)==0x8);
static_assert(offsetof(Delay_Map_ZJ,Flag)==0x0);
static_assert(offsetof(Delay_Map_ZJ,Load)==0x4);
static_assert(offsetof(Delay_Map_ZJ,Size)==0x10);
static_assert(offsetof(Bounds_ZJ,Center)==0x0);
static_assert(offsetof(Bounds_ZJ,Extent)==0xc);
static_assert(offsetof(Matrix_ZJ,Row)==0x0);
static_assert(offsetof(Effect_Record_ZJ,Type)==0x8);
static_assert(offsetof(Player_Array_ZJ,First)==0x0);
static_assert(offsetof(Ray_Result_ZJ,Valid)==0x0);
static_assert(offsetof(Ray_Query_ZJ,Result)==0x0);
}
