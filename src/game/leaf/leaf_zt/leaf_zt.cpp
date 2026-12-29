#include "game/application/tactical_controls.hpp"
#include "game/modes/land_pathfinder.hpp"
#include "game/leaf/leaf_gj/leaf_api_gj.hpp"
#include "game/leaf/leaf_dh/leaf_api_dh.hpp"
#include "game/leaf/leaf_ar/leaf_api_ar.hpp"
#include "game/gameobject/lifetime_resources.hpp"
#include "game/gameobject/registry_resources.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/foundation/movement_order_fallback.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/gameobject/go_c/position_query.hpp"
#include "game/players/control_source_query.hpp"
#include "game/gameobject/animation_state.hpp"
#include "game/leaf/leaf_g/ratio_predicate.hpp"
#include "game/leaf/leaf_bc/leaf_api_bc.hpp"
#include "game/leaf/leaf_f/masked_logging.hpp"
#include "game/foundation/modifier_functors.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/players/index_lookup.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/resources/black_market_items.hpp"
#include "game/audio/weather_audio.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/render/radar_database.hpp"
#include "game/ui/gameplay_resources.hpp"
#include "game/render/ref_count.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/gameobject/removal_runtime.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/render/renderable.hpp"
#include "game/render/model_animations.hpp"
#include "game/ability/registry.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/signals/runtime.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/text/font_manager.hpp"
#include "game/render/player_palette.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/texture_quality.hpp"
#include "game/render/mesh_snapshot.hpp"
#include "game/render/texture_loading.hpp"
#include "game/localization/database.hpp"
#include "game/players/registry_access.hpp"
#include "game/net/float_quantizer.hpp"
// Recovery group zt. Original names are unknown; names describe behavior.
#include "game/collision/collision_common.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/ui/listbox.hpp"
#include "game/leaf/leaf_zt/leaf_api_zt.hpp"
#include "game/application/tactical_controls.hpp"
#include "game/application/development_session.hpp"
#include <cstdio>
#include "game/foundation/owned_trivial_vector.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_zp/leaf_api_zp.hpp"
#include "game/leaf/leaf_ct/leaf_api_ct.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_nr/leaf_api_nr.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_ru/leaf_api_ru.hpp"
#include "game/leaf/leaf_tg/leaf_api_tg.hpp"
#include "game/leaf/leaf_zo/leaf_api_zo.hpp"
#include "game/leaf/leaf_ln/leaf_api_ln.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_zl/leaf_api_zl.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_zh/leaf_api_zh.hpp"
#include "game/leaf/leaf_ae/leaf_api_ae.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_jr/leaf_api_jr.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_xb/leaf_api_xb.hpp"
#include "game/leaf/leaf_cc/leaf_api_cc.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_jt/leaf_api_jt.hpp"
#include "game/leaf/leaf_tm/leaf_api_tm.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include <xmmintrin.h>
#include <string>
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_nr/leaf_api_nr.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_zj/leaf_api_zj.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include <cstring>
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_rs/leaf_api_rs.hpp"
#include "game/leaf/leaf_th/leaf_api_th.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_yv/leaf_api_yv.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_ci/leaf_api_ci.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_oi/leaf_api_oi.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_za/leaf_api_za.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
#include "game/leaf/leaf_cd/leaf_api_cd.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_zq/leaf_api_zq.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_pv/leaf_api_pv.hpp"
#include "game/leaf/leaf_vb/leaf_api_vb.hpp"
#include "game/leaf/leaf_co/leaf_api_co.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_qt/leaf_api_qt.hpp"
#include "game/leaf/leaf_cl/leaf_api_cl.hpp"
#include "game/leaf/leaf_fy/leaf_api_fy.hpp"
#include "game/leaf/leaf_km/leaf_api_km.hpp"
#include "game/leaf/leaf_p/leaf_api_p.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/leaf/leaf_xa/leaf_api_xa.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>

namespace {
template<class Fn> Fn Slot_ZT(void* object, std::size_t slot) {
    return (*reinterpret_cast<Fn* const*>(object))[slot];
}
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
// WeatherSystemClass: renderable and source read/written at 14046a300/14046a31f.
struct Weather_ZT { std::uint8_t Pad[0x440]; void* Renderable; std::uint8_t Pad448[0x38]; void* Source; };
FIELD(Weather_ZT,Renderable,0x440); FIELD(Weather_ZT,Source,0x480);
// ProductionSystem list serialization (1406bb490..1406bb52b).
struct Production_Type_ZT { std::uint8_t Pad[0x40]; game_stl::String Name; };
FIELD(Production_Type_ZT,Name,0x40);
struct Production_Node_ZT { Production_Node_ZT* Next; Production_Node_ZT* Previous; Production_Type_ZT* Type; std::uint32_t Count; };
FIELD(Production_Node_ZT,Next,0); FIELD(Production_Node_ZT,Type,0x10); FIELD(Production_Node_ZT,Count,0x18);
struct Production_System_ZT { std::uint8_t Pad[0x38]; void* ProductionList; std::uint8_t Pad40[0x10]; Production_Node_ZT* Head; };
FIELD(Production_System_ZT,ProductionList,0x38); FIELD(Production_System_ZT,Head,0x50);
struct Vec3_ZT { float X,Y,Z; };
static_assert(sizeof(Vec3_ZT)==12);
// GameObjectClass partial view at 1406250b2 and 14062513f..162.
struct Object_ZT { std::uint8_t Pad[0x78]; Vec3_ZT Position; Vec3_ZT Facing; std::uint8_t Pad90[0x18]; void* Movement; };
FIELD(Object_ZT,Position,0x78); FIELD(Object_ZT,Facing,0x84); FIELD(Object_ZT,Movement,0xa8);
struct Behavior_ZT { std::uint8_t Pad[0x28]; Object_ZT* Owner; };
FIELD(Behavior_ZT,Owner,0x28);
struct Movement_ZT { std::uint8_t Pad[0xec]; std::uint32_t Value; };
FIELD(Movement_ZT,Value,0xec);
// Movement order: stack rsp+20..87 in 140625090, callee copies 0x68 bytes.
struct Order_ZT {
    Vec3_ZT Position, Facing, Offset; std::int32_t Kind; void* Target;
    std::uint64_t Auxiliary; std::uint32_t Value; Vec3_ZT Direction;
    std::uint32_t Flags, Mask, Unknown50; float Weight; std::uint32_t Unknown58;
    std::uint8_t Options[8]; std::uint32_t Padding;
};
FIELD(Order_ZT,Position,0); FIELD(Order_ZT,Facing,0xc); FIELD(Order_ZT,Offset,0x18);
FIELD(Order_ZT,Kind,0x24); FIELD(Order_ZT,Target,0x28); FIELD(Order_ZT,Auxiliary,0x30);
FIELD(Order_ZT,Value,0x38); FIELD(Order_ZT,Direction,0x3c); FIELD(Order_ZT,Flags,0x48);
FIELD(Order_ZT,Mask,0x4c); FIELD(Order_ZT,Unknown50,0x50); FIELD(Order_ZT,Weight,0x54);
FIELD(Order_ZT,Unknown58,0x58); FIELD(Order_ZT,Options,0x5c); static_assert(sizeof(Order_ZT)==0x68);
Order_ZT Destination_Order_ZT(const Vec3_ZT& position) {
    Order_ZT order;
    const float sentinel=std::bit_cast<float>(0x5d5e0b6bu);
    order.Position=position; order.Facing={0,0,0}; order.Offset={sentinel,sentinel,sentinel};
    order.Kind=1; order.Target=nullptr; order.Auxiliary=0; order.Value=0;
    order.Direction={0,0,0}; order.Flags=0; order.Mask=0x3f; order.Unknown50=0;
    order.Weight=sentinel; order.Unknown58=0;
    order.Options[0]=0; order.Options[1]=0; order.Options[2]=0; order.Options[3]=0;
    order.Options[4]=1; order.Options[5]=0; order.Options[6]=0; order.Options[7]=1;
    return order;
}
}
namespace leaf {
void Set_Weather_Source_ZT(void* self, void* source) {
    auto* weather=static_cast<Weather_ZT*>(self);
    if(weather->Renderable) {
        // signature from call site 14046a30f: RCX renderable, no other defined arguments.
        Slot_ZT<void(*)(void*)>(weather->Renderable,1)(weather->Renderable);
        weather->Renderable=nullptr;
    }
    weather->Source=source;
    if((Refresh_Weather_ZP(self,1)&0xff)==0) Weather_Fade_Out_Active_Loop_BZ(static_cast<void*>(&audio::Weather_Audio()));
}
REIMPL_REPLACE(0x14046a2f0,leaf::Set_Weather_Source_ZT);

bool Initialize_Render_Window_ZT(void* window) {
    if(!engine::graphics::Render_Readiness().Application_Initialized) {
        if(!Initialize_D3D_Application_RU(window,nullptr,nullptr,0,1,800,600,60,nullptr)) return false;
        Reset_Render_Statistics_CT(); Reset_Render_Globals_KO();
        *engine::graphics::Indexed_Snapshot_Mode()=1;
        engine::graphics::Render_Readiness().Application_Initialized=1;
    }
    if(!engine::graphics::Render_Readiness().Resources_Initialized) {
        if(Recreate_Render_Device_ZO()<0) return false;
        if(!Initialize_Vertex_Declarations_NR()) return false;
        engine::graphics::Render_Readiness().Resources_Initialized=1;
        (void)engine::graphics::Fallback_Texture();
    }
    return Add_Window_Swap_Chain_TG(window);
}
REIMPL_REPLACE(0x14013efd0,leaf::Initialize_Render_Window_ZT);

std::uint32_t Save_Production_System_ZT(void* self,void* writer) {
    auto* system=static_cast<Production_System_ZT*>(self);
    auto* out=static_cast<ChunkWriterClass*>(writer);
    std::uint8_t result=ServicedAISystemClass_Save(self,writer)&1;
    result &= static_cast<std::uint8_t>(out->Begin_Chunk(0x30001));
    result &= static_cast<std::uint8_t>(Save_Production_List_ZO(system->ProductionList,writer));
    result &= static_cast<std::uint8_t>(out->End_Chunk());
    for(auto* node=system->Head->Next;node!=system->Head;node=node->Next) {
        result &= static_cast<std::uint8_t>(out->Begin_Chunk(0x30003));
        result &= static_cast<std::uint8_t>(out->Begin_Micro_Chunk(0));
        result &= static_cast<std::uint8_t>(out->Write_String(node->Type->Name.c_str(),nullptr));
        result &= static_cast<std::uint8_t>(out->End_Micro_Chunk());
        result &= static_cast<std::uint8_t>(out->Begin_Micro_Chunk(1));
        result &= static_cast<std::uint8_t>(out->Write(&node->Count,4,nullptr));
        result &= static_cast<std::uint8_t>(out->End_Micro_Chunk());
        result &= static_cast<std::uint8_t>(out->End_Chunk());
    }
    return result;
}
REIMPL_REPLACE(0x1406bb440,leaf::Save_Production_System_ZT);

void Attach_Locomotor_With_Destination_ZT(void* self,void* object) {
    static_cast<BehaviorClass*>(self)->BehaviorClass::Attach_To_Object(static_cast<GameObjectClass*>(object));
    auto* behavior=static_cast<Behavior_ZT*>(self);
    // signature from call site 1406250c0: RCX self, RDX owner's position.
    Slot_ZT<void(*)(void*,const Vec3_ZT*)>(self,95)(self,&behavior->Owner->Position);
    void* movement=behavior->Owner->Movement;
    if(!movement) return;
    tiny::Set_Dword_Field<0x48>(movement,0x16);
    static_cast<Movement_ZT*>(movement)->Value=0;
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    // signature from call site 140625101: RCX mode; RAX pointer result.
    void* system=Slot_ZT<void*(*)(void*)>(mode,69)(mode);
    if(!system) return;
    void* coordinator=Create_Movement_Coordinator_UA(system);
    if(!coordinator) return;
    // signature from call site 140625130: RCX coordinator, RDX object, R8D=0; R9 vtable scratch.
    Slot_ZT<void(*)(void*,void*,std::uint32_t)>(coordinator,3)(coordinator,object,0);
    Order_ZT order=Destination_Order_ZT(static_cast<Object_ZT*>(object)->Position);
    Set_Movement_Destination_ZL(coordinator,&order);
}
REIMPL_REPLACE(0x140625090,leaf::Attach_Locomotor_With_Destination_ZT);
}

namespace {
// Pair separation command: fields established by 1406abe06..1406ac143.
struct Separation_Type_ZT { std::uint8_t Pad[0x6c]; float Width; };
FIELD(Separation_Type_ZT,Width,0x6c);
struct Separation_ZT {
    std::uint8_t Pad[0x10]; Separation_Type_ZT* Type; Object_ZT* First; Object_ZT* Second;
    std::uint8_t Pad28[0x18]; std::uint32_t State; std::uint8_t Pad44[0x24];
    Vec3_ZT FirstDestination,SecondDestination;
};
FIELD(Separation_ZT,Type,0x10); FIELD(Separation_ZT,First,0x18); FIELD(Separation_ZT,Second,0x20);
FIELD(Separation_ZT,State,0x40); FIELD(Separation_ZT,FirstDestination,0x68); FIELD(Separation_ZT,SecondDestination,0x74);
struct Queue_Movement_ZT { std::uint8_t Pad[0x1f0]; void* Queue; };
FIELD(Queue_Movement_ZT,Queue,0x1f0);
struct Queued_Order_ZT { Order_ZT Order; };
FIELD(Queued_Order_ZT,Order,0);
}
namespace leaf {
void Separate_Object_Pair_ZT(void* self) {
    auto* pair=static_cast<Separation_ZT*>(self);
    pair->State=1;
    const float x=(pair->Second->Position.X+pair->First->Position.X)*0.5f;
    const float z=(pair->Second->Position.Z+pair->First->Position.Z)*0.5f;
    const float y=(pair->Second->Position.Y+pair->First->Position.Y)*0.5f;
    const float low=x-pair->Type->Width/2.0f, high=pair->Type->Width/2.0f+x;
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    // signature from call site 1406abea0: RCX mode; RAX pointer result.
    void* system=Slot_ZT<void*(*)(void*)>(mode,69)(mode);
    void* first=nullptr;
    if(Can_Move_Object_PU(system,pair->First)==1) {
        first=Create_Movement_Coordinator_UA(system); if(!first) return;
        Remove_Object_From_Coordinators_NM(system,pair->First);
        // signature from call site 1406abeec: RCX coordinator, RDX first, R8D zero.
        Slot_ZT<void(*)(void*,void*,std::uint32_t)>(first,3)(first,pair->First,0);
    }
    void* second=nullptr;
    if(Can_Move_Object_PU(system,pair->Second)==1) {
        second=Create_Movement_Coordinator_UA(system); if(!second) return;
        Remove_Object_From_Coordinators_NM(system,pair->Second);
        // signature from call site 1406abf38: RCX coordinator, RDX second, R8D zero.
        Slot_ZT<void(*)(void*,void*,std::uint32_t)>(second,3)(second,pair->Second,0);
    }
    auto send=[&](void* coordinator,float destination,Vec3_ZT& saved) {
        if(!coordinator) return;
        Order_ZT order=Destination_Order_ZT({destination,y,z});
        Set_Movement_Destination_ZL(coordinator,&order);
        saved={destination,y,z};
    };
    // COMISS/JBE at 1406abf40 also takes this branch for unordered inputs.
    if(!(x>pair->First->Position.X)) {
        send(second,low,pair->SecondDestination); send(first,high,pair->FirstDestination);
    } else {
        send(first,low,pair->FirstDestination); send(second,high,pair->SecondDestination);
    }
    if(pair->First) Lock_Current_Orders_ZH(pair->First,1);
    if(pair->Second) Lock_Current_Orders_ZH(pair->Second,1);
}
REIMPL_REPLACE(0x1406abde0,leaf::Separate_Object_Pair_ZT);

bool Check_Queued_Movement_ZT(void* self,void* target,void* argument) {
    if(!target) return false;
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    // signature from call site 14042d2ea: RCX mode; EAX mode enum.
    const std::int32_t kind=mode?Slot_ZT<std::int32_t(*)(void*)>(mode,28)(mode):*engine::modes::Manager_Field<std::int32_t,0x1c>();
    if(kind!=2) return true;
    auto* behavior=static_cast<Behavior_ZT*>(self);
    auto* movement=static_cast<Queue_Movement_ZT*>(behavior->Owner->Movement);
    if(!movement || !movement->Queue) return true;
    void* queue=movement->Queue;
    if(Find_Queued_Target_CF(queue,nullptr,0)) return true;
    auto* order=static_cast<Queued_Order_ZT*>(foundation::First_Movement_Order(queue));
    float forecast[4];
    Clamp_Forecast_Target_XB(order,forecast,behavior->Owner);
    // signature from call site 14042d35b: RCX owner, EDX=9; R8 vtable scratch.
    void* locomotor=Slot_ZT<void*(*)(void*,std::uint32_t)>(behavior->Owner,2)(behavior->Owner,9);
    // signature from call site 14042d373: RCX locomotor, RDX forecast, R8 target, R9 argument; AL tested.
    if(Slot_ZT<bool(*)(void*,const float*,void*,void*)>(locomotor,46)(locomotor,forecast,target,argument)) return true;
    Vec3_ZT output{0,0,0};
    // signature from call site 14042d3ae: same registers plus stack pointer to output.
    if(!Slot_ZT<bool(*)(void*,const float*,void*,void*,Vec3_ZT*)>(locomotor,43)(locomotor,forecast,target,argument,&output)) return true;
    if(order->Order.Flags&1) {
        if(!Vec104_Count_Is_One(queue)) return true;
        Remove_Object_From_Formation_ZH(queue,behavior->Owner);
        if(movement->Queue) {
            Order_ZT copy;
            Copy_Record_64_JR(&copy,order);
            copy.Flags=0;
            Set_Unit_Order_UU(movement->Queue,&copy,0);
        }
    }
    return false;
}
REIMPL_REPLACE(0x14042d2a0,leaf::Check_Queued_Movement_ZT);
}

namespace {
// Original87b318, exact 50 bytes including NUL.
constexpr char Degenerate_Move_Log_ZT[] = "Issue_Degenerate_Move, FID: %u, FOID: %d, OC: %d\n";
static_assert(sizeof(Degenerate_Move_Log_ZT) == 50);
// Movement command owner, 1404f7366..1404f7500. Order spans +40..a7.
struct Degenerate_Command_ZT {
    std::uint8_t Pad[0x28]; Object_ZT** First; Object_ZT** Last; void* End;
    Order_ZT Order; std::uint32_t Pending;
};
FIELD(Degenerate_Command_ZT,First,0x28); FIELD(Degenerate_Command_ZT,Last,0x30);
FIELD(Degenerate_Command_ZT,Order,0x40); FIELD(Degenerate_Command_ZT,Pending,0xa8);
struct Formation_Id_ZT { std::uint8_t Pad[0x288]; std::uint32_t Id; };
FIELD(Formation_Id_ZT,Id,0x288);
struct Object_Id_ZT { std::uint8_t Pad[0x50]; std::int32_t Id; };
FIELD(Object_Id_ZT,Id,0x50);
}
namespace leaf {
void Issue_Degenerate_Move_ZT(void* self) {
    auto* command=static_cast<Degenerate_Command_ZT*>(self);
    if(command->Last-command->First==0) return;
    void* formation=Create_Indexed_Formation_CC(self); if(!formation) return;
    Vec3_ZT sum{0,0,0};
    for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(command->Last-command->First);++i) {
        Add_Formation_Object_ZH(formation,command->First[i],1);
        auto* object=command->First[i];
        sum.X+=object->Position.X; sum.Y+=object->Position.Y; sum.Z+=object->Position.Z;
    }
    leaf_f::Log_Masked_Formatted(0x10,Degenerate_Move_Log_ZT,
        static_cast<Formation_Id_ZT*>(formation)->Id,reinterpret_cast<Object_Id_ZT*>(*command->First)->Id,
        static_cast<std::int32_t>(command->Last-command->First));
    command->Order.Kind=1;
    const float reciprocal=1.0f/static_cast<float>(static_cast<std::uint64_t>(command->Last-command->First));
    command->Order.Position={sum.X*reciprocal,sum.Y*reciprocal,sum.Z*reciprocal};
    void* object=*command->First;
    // GameObjectClass slot 2 Get_Interface; known signature, 1404f74bf.
    void* locomotor=Slot_ZT<void*(*)(void*,std::int32_t)>(object,2)(object,1);
    if(locomotor) {
        // signature from call site 1404f74dd: RCX locomotor, EAX value used.
        auto value=Slot_ZT<std::uint32_t(*)(void*)>(locomotor,71)(locomotor);
        tiny::Set_Dword_Field<0x228>(formation,value);
    }
    Set_Unit_Order_UU(formation,&command->Order,0);
    command->Pending=0;
    Reset_Sub_Vectors_Set_Mode_3_BC(formation);
}
REIMPL_REPLACE(0x1404f7360,leaf::Issue_Degenerate_Move_ZT);
}

namespace {
// GameObjectClass extension used by 140717d60 and 14062b920.
struct Ability_Object_ZT {
    std::uint8_t Pad[0xf0]; void* Combat; std::uint8_t Padf8[8]; void* AbilityData;
    std::uint8_t Pad108[0x198]; void* Model; std::uint8_t Pad2a8[0x10]; void* Mode;
    std::uint8_t Pad2c0[0x73]; std::int8_t LocomotorIndex;
};
FIELD(Ability_Object_ZT,Combat,0xf0); FIELD(Ability_Object_ZT,AbilityData,0x100);
FIELD(Ability_Object_ZT,Model,0x2a0); FIELD(Ability_Object_ZT,Mode,0x2b8); FIELD(Ability_Object_ZT,LocomotorIndex,0x333);
struct Mode_ZT { std::uint8_t Pad[0x18]; void* Registry; };
FIELD(Mode_ZT,Registry,0x18);
struct Connection_Data_ZT { std::uint8_t Pad[0x370]; std::int32_t Remaining; };
FIELD(Connection_Data_ZT,Remaining,0x370);
struct Connection_Record_ZT { std::uint8_t Pad[0x1a0]; void* Audio; };
FIELD(Connection_Record_ZT,Audio,0x1a0);
struct Id_Entry_ZT { std::uint8_t Pad[0x10]; std::uint32_t Id; };
FIELD(Id_Entry_ZT,Id,0x10);
struct Id_List_ZT { Id_Entry_ZT** Entries; std::uint64_t Count; };
FIELD(Id_List_ZT,Entries,0); FIELD(Id_List_ZT,Count,8);
struct Connection_Ability_ZT { std::uint8_t Pad[0x18]; game_stl::String Name; std::uint8_t Pad38[0x14c]; float Damage; };
FIELD(Connection_Ability_ZT,Name,0x18); FIELD(Connection_Ability_ZT,Damage,0x184);
struct Ion_Type_ZT { std::uint8_t Pad[0xac]; std::uint8_t Extend; std::uint8_t Padad[0x41f]; float Duration,Speed,FireRate; };
FIELD(Ion_Type_ZT,Extend,0xac); FIELD(Ion_Type_ZT,Duration,0x4cc); FIELD(Ion_Type_ZT,Speed,0x4d0); FIELD(Ion_Type_ZT,FireRate,0x4d4);
struct Ion_Behavior_ZT { std::uint8_t Pad[0x28]; Ability_Object_ZT* Owner; std::int32_t Until; };
FIELD(Ion_Behavior_ZT,Owner,0x28); FIELD(Ion_Behavior_ZT,Until,0x30);
struct Frame_Holder_ZT { std::uint8_t Pad[0x20]; void* Frame; };
FIELD(Frame_Holder_ZT,Frame,0x20);
struct Frame_ZT { std::uint8_t Pad[0x10]; std::int32_t Value; };
FIELD(Frame_ZT,Value,0x10);
struct Modifiers_ZT { std::uint8_t Pad[0xa0]; std::uint8_t Speed[0x20]; std::uint8_t FireRate[0x20]; };
FIELD(Modifiers_ZT,Speed,0xa0); FIELD(Modifiers_ZT,FireRate,0xc0);
struct Combat_Modifiers_ZT { std::uint8_t Pad[0x138]; Modifiers_ZT* Modifiers; };
FIELD(Combat_Modifiers_ZT,Modifiers,0x138);
struct Modifier_Key_ZT { std::uint32_t Id; std::uint32_t Pad; void* Type; std::uint64_t Index; std::uint32_t Flags; };
FIELD(Modifier_Key_ZT,Id,0); FIELD(Modifier_Key_ZT,Type,8); FIELD(Modifier_Key_ZT,Index,0x10); FIELD(Modifier_Key_ZT,Flags,0x18);
}
namespace leaf {
void Update_Galaxy_Connection_ZT(void* self,void* object) {
    if(!object) return;
    auto* o=static_cast<Ability_Object_ZT*>(object);
    auto* data=static_cast<Connection_Data_ZT*>(o->AbilityData); if(!data) return;
    if(data->Remaining<=0) {data->Remaining=0;return;}
    auto* record=static_cast<Connection_Record_ZT*>(Scan_Records_From_Index_Entry(object,0x3a));
    if(!record || !o->AbilityData) return;
    auto* ability=static_cast<Connection_Ability_ZT*>(self);
    auto* list=static_cast<Id_List_ZT*>(Find_Crc_Keyed_Entry(o->AbilityData,*reinterpret_cast<const std::string*>(&ability->Name)));
    if(!list->Count) return;
    auto* mode=*engine::modes::Manager_Field<Mode_ZT*,0x38>();
    void* target=collision::Find_Object_By_Id(mode->Registry,(*list->Entries)->Id); if(!target) return;
    auto fallback=[&]() {
        // signature from call sites 140717e3f/140717f49: RCX ability, RDX source, R8 target.
        Slot_ZT<void(*)(void*,void*,void*)>(self,31)(self,object,target);
    };
    if(!Can_Perform_Object_Action_VN(object,0x3a,0,1)) {fallback();return;}
    void* combat=static_cast<Ability_Object_ZT*>(target)->Combat;
    if((!combat || !::leaf::Ratio_104_Below_Limit_Entry(combat)) &&
        Check_Target_With_Script_Override(self,object,target,nullptr) &&
        !Check_Target_Exclusion_With_Script_Override(self,object,target,nullptr)) {
        --data->Remaining;
        if(data->Remaining>0) {
            // GameObjectClass slot 2 Get_Interface at 140717eb4.
            void* damage=Slot_ZT<void*(*)(void*,std::int32_t)>(target,2)(target,0x10); if(!damage) return;
            Apply_Shield_Damage_ZH(damage,target,1,ability->Damage/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()),object);
            // COMISS zero,result; JAE falls through for unordered and positive values.
            if(!(Clamped_Ratio_Of_Child_Value_Entry(target)<=0.0f)) {
                Update_Galaxy_Connection_TM(self,object,target);
                if(!record->Audio) return;
                Set_Object_Loop_Audio_BU(object,1,record->Audio);
                Set_Object_Loop_Audio_BU(target,1,record->Audio);return;
            }
        }
    }
    fallback();
}
REIMPL_REPLACE(0x140717d60,leaf::Update_Galaxy_Connection_ZT);

void Apply_Ion_Stun_ZT(void* self,void* object,void* type) {
    if(!type) return;
    auto* ion=static_cast<Ion_Type_ZT*>(type);
    const std::int32_t ticks=_mm_cvtt_ss2si(_mm_set_ss(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*ion->Duration));
    if(ticks<=0) return;
    auto* o=static_cast<Ability_Object_ZT*>(object);
    if(o->LocomotorIndex!=-1) {
        // GameObjectClass slot 2 Get_Interface, 14062b978.
        void* locomotor=Slot_ZT<void*(*)(void*,std::int32_t)>(object,2)(object,1);
        // signature from call site 14062b986: RCX locomotor, RDX vtable scratch; AL tested.
        if(locomotor && Slot_ZT<bool(*)(void*)>(locomotor,86)(locomotor)) return;
    }
    if(Has_Positive_Count_SB(self)) {
        // signature from call site 14062b9b1: RCX self only; result unused.
        Slot_ZT<void(*)(void*)>(self,23)(self);
    }
    auto* behavior=static_cast<Ion_Behavior_ZT*>(self);
    auto* frame=static_cast<Frame_ZT*>(static_cast<Frame_Holder_ZT*>(behavior->Owner->Mode)->Frame);
    float duration=static_cast<float>(ticks)/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    if(!ion->Extend || behavior->Until<frame->Value)
        behavior->Until=static_cast<std::int32_t>(static_cast<std::uint32_t>(frame->Value)+static_cast<std::uint32_t>(ticks));
    else {
        behavior->Until=static_cast<std::int32_t>(static_cast<std::uint32_t>(behavior->Until)+static_cast<std::uint32_t>(ticks));
        const auto delta=static_cast<std::int32_t>(static_cast<std::uint32_t>(behavior->Until)-static_cast<std::uint32_t>(frame->Value)+1);
        duration=static_cast<float>(delta)/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
    }
    if(Is_Unit_Ability_Enabled_VU(object,1,1)) {Vec3_ZT zero{0,0,0};Perform_Ability_ZH(object,1,0,&zero,-1,0x3fffff);}
    if(o->Model) Set_Visibility_State_VS(o->Model,2,1);
    auto* combat=static_cast<Combat_Modifiers_ZT*>(o->Combat);
    if(!combat || !combat->Modifiers) return;
    Modifier_Key_ZT key;
    reimpl::original<void*(*)(void*,void*,std::uint64_t,std::uint32_t)>(0x1404ad4f0)(&key,type,~std::uint64_t{0},0);
    float value=-ion->Speed;
    if(value!=0.0f) {std::int32_t index=1;Set_Keyed_Modifier_UA(combat->Modifiers->Speed,reinterpret_cast<const std::uint32_t*>(&value),&index,&key,"Ion Stun - Speed Reduced",duration);}
    value=-ion->FireRate;
    if(value!=0.0f) {std::int32_t index=1;Set_Keyed_Modifier_UA(combat->Modifiers->FireRate,reinterpret_cast<const std::uint32_t*>(&value),&index,&key,"Ion Stun - Fire Rate Reduced",duration);}
    Clear_Object_Key_Record(&key);
}
REIMPL_REPLACE(0x14062b920,leaf::Apply_Ion_Stun_ZT);
}

namespace {
// Spatial query constructor 140440be0 writes through +a8 (0xac bytes).
struct Spatial_Query_ZT {
    std::uint8_t Header[0x20]; std::int32_t State; Vec3_ZT Position,Facing;
    float AngleLimit,Scale; std::uint32_t ScalePad; float Radius; std::uint32_t RadiusPad;
    std::uint64_t Reserved; std::uint32_t Flags,Mode; std::uint8_t Enabled;
    std::uint8_t Pad61[0x4b];
};
FIELD(Spatial_Query_ZT,State,0x20); FIELD(Spatial_Query_ZT,Position,0x24); FIELD(Spatial_Query_ZT,Facing,0x30);
FIELD(Spatial_Query_ZT,AngleLimit,0x3c); FIELD(Spatial_Query_ZT,Scale,0x40); FIELD(Spatial_Query_ZT,Radius,0x48);
FIELD(Spatial_Query_ZT,Flags,0x58); FIELD(Spatial_Query_ZT,Mode,0x5c); FIELD(Spatial_Query_ZT,Enabled,0x60);
struct Query_Byte_ZT { std::uint8_t Pad[0x5f]; std::uint8_t Flag; };
FIELD(Query_Byte_ZT,Flag,0x5f);
struct Path_Point_ZT { Vec3_ZT Position; std::uint8_t Pad[0x28]; };
static_assert(sizeof(Path_Point_ZT)==0x34); FIELD(Path_Point_ZT,Position,0);
struct Path_ZT { std::uint8_t Pad[0x18]; game_stl::Vector<Path_Point_ZT> Points; };
FIELD(Path_ZT,Points,0x18);
}
namespace leaf {
void Find_And_Queue_Ring_Position_ZT(void* self) {
    auto* behavior=static_cast<Behavior_ZT*>(self);
    if(!behavior->Owner->Movement) return;
    auto* path=static_cast<Path_ZT*>(collision::Collision_Last_Ticket(behavior->Owner->Movement));
    const Vec3_ZT* target;
    if(path) target=reinterpret_cast<const Vec3_ZT*>(reinterpret_cast<LocomotorSubObject*>(&path->Points)->Key_Or_Default(static_cast<std::uint32_t>(static_cast<std::int32_t>(path->Points.Last-path->Points.First)-1)));
    else target=&behavior->Owner->Position;
    const Vec3_ZT position=*target;
    Spatial_Query_ZT query;
    Construct_Spatial_State_KL(&query,behavior->Owner);
    query.State=2;query.Position=position;query.Facing=behavior->Owner->Facing;
    query.Scale=50.0f;query.Mode=(query.Mode&0xffffff00u)|1u;
    Reset_Movement_Previews_UT(&query);
    reinterpret_cast<Query_Byte_ZT*>(&query)->Flag=0;
    float output[4];
    if(Find_Ring_Position_NR(engine::modes::Land_Position_Finder(),&query,output)) {
        void* mode=*engine::modes::Manager_Field<void*,0x38>();
        // signature from call site 140640a10: RCX mode; RAX movement system.
        void* system=Slot_ZT<void*(*)(void*)>(mode,69)(mode);
        if(system) {
            void* formation=gameobject::Locomotor_Formation(system,behavior->Owner);
            if(formation) {
                Order_ZT order=Destination_Order_ZT({output[0],output[1],output[2]});
                Queue_Formation_Command_ZJ(formation,&order);
            }
        }
    }
    Destroy_Path_Storage_UP(&query);
}
REIMPL_REPLACE(0x140640880,leaf::Find_And_Queue_Ring_Position_ZT);
}

namespace {
struct Refund_Behavior_ZT { std::uint8_t Pad[0x24]; std::int32_t Player; std::uint8_t Pad28[0x20]; std::uint32_t ObjectId; };
FIELD(Refund_Behavior_ZT,Player,0x24); FIELD(Refund_Behavior_ZT,ObjectId,0x48);
struct Refund_Object_ZT { std::uint8_t Pad[0x32c]; float Refund; std::uint8_t Pad330[7]; std::int8_t TeamIndex; };
FIELD(Refund_Object_ZT,Refund,0x32c); FIELD(Refund_Object_ZT,TeamIndex,0x337);
void* Find_Player_ZT(std::int32_t id) {
    return ::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),id);
}
void Free_Dynamic_ZT(DynamicVectorClass<void*>* vector) {
    if(!vector->Vector) return;
    if(vector->IsAllocated) {
        // Game import slots: GetProcessHeap 1407fd208, HeapFree 1407fd210.
        void* heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
        (*reimpl::at<std::int32_t(*)(void*,std::uint32_t,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,vector->Vector);
    } else reimpl::call<void>(0x140769c94,vector->Vector,std::size_t{0});
}
struct Spawn_Command_ZT { std::uint8_t Pad[0x48]; std::int32_t Type; Vec3_ZT Position,Facing; std::int32_t Player; };
FIELD(Spawn_Command_ZT,Type,0x48); FIELD(Spawn_Command_ZT,Position,0x4c); FIELD(Spawn_Command_ZT,Facing,0x58); FIELD(Spawn_Command_ZT,Player,0x64);
struct Spawn_Type_ZT { std::uint8_t Pad[0x13a0]; void* Sound; std::uint8_t Pad13a8[0x3f0]; game_stl::String EffectName; };
FIELD(Spawn_Type_ZT,Sound,0x13a0); FIELD(Spawn_Type_ZT,EffectName,0x1798);
}
namespace leaf {
void Destroy_Object_And_Refund_ZT(void* self) {
    auto* behavior=static_cast<Refund_Behavior_ZT*>(self);
    if(behavior->ObjectId==0x3fffff) return;
    auto* mode=*engine::modes::Manager_Field<Mode_ZT*,0x38>(); if(!mode) return;
    void* object=collision::Find_Object_By_Id(mode->Registry,behavior->ObjectId); if(!object) return;
    if(static_cast<Refund_Object_ZT*>(object)->TeamIndex!=-1) {
        auto* members=static_cast<DynamicVectorClass<void*>*>(static_cast<void*>(::gameobject::Get_Transport_Objects(reinterpret_cast<GameObjectClass*>(object))));
        if(members) for(std::int32_t i=0;i<members->ActiveCount;++i) Destroy_Object_ZI(members->Vector[i],1);
    }
    foundation::OwnedTrivialVector<void*> contained_owner;
    auto& contained=*contained_owner.Storage();
    Append_Contained_Objects_CF(object,&contained,1);
    for(std::int32_t i=0;i<contained.ActiveCount;++i) Destroy_Object_ZI(contained.Vector[i],1);
    const float refund=static_cast<Refund_Object_ZT*>(object)->Refund;
    std::int32_t amount=static_cast<std::int32_t>(Get_Type_Cost_VS(GameObject_Get_Effective_Type_OV(object),nullptr))/2;
    Destroy_Object_ZI(object,1);
    bool pay=true;
    if(refund>1.0f) amount=Round_Float_To_Int(refund/2.0f);
    else if(refund>0.0f) pay=false;
    if(pay && amount>0) if(void* player=Find_Player_ZT(behavior->Player)) Player_Add_Credits_NF(player,static_cast<float>(amount),0);
}
REIMPL_REPLACE(0x1405327a0,leaf::Destroy_Object_And_Refund_ZT);

void Spawn_Command_Object_ZT(void* self) {
    auto* command=static_cast<Spawn_Command_ZT*>(self);
    if(command->Type<0) return;
    void* types=foundation::Type_Directory_Field<void,0x0>();
    if(command->Type>=foundation::Type_Directory_Count(types)) return;
    auto* type=static_cast<Spawn_Type_ZT*>(foundation::Type_Directory_Element_As<void>(types,command->Type));
    if(!type) return;
    auto quantize=[](float value,std::int32_t index) {
        return net::Quantize_Range(net::Event_Quantizers().data(),value,index);
    };
    Vec3_ZT position{quantize(command->Position.X,1),quantize(command->Position.Y,2),quantize(command->Position.Z,3)};
    Vec3_ZT facing{quantize(command->Facing.X,9),quantize(command->Facing.Y,10),quantize(command->Facing.Z,11)};
    Vec3_ZT zero{0,0,0};
    auto* mode=*engine::modes::Manager_Field<Mode_ZT*,0x38>();
    auto* previous=static_cast<DynamicVectorClass<void*>*>(Filter_Objects_KX(mode->Registry,0x4d,command->Player,-1,&zero.X,0.0f,0x7fffffff,-1));
    if(previous) for(std::int32_t i=0;i<previous->ActiveCount;++i) if(previous->Vector[i]) Destroy_Object_ZI(previous->Vector[i],1);
    void* object=Create_Object_ZI((*engine::modes::Manager_Field<Mode_ZT*,0x38>())->Registry,type,command->Player,&position,&facing,1,0);
    if(!object) return;
    if(Relate_Flag_Owner_Pair_Entry(object,static_cast<std::uintptr_t>(static_cast<std::uint32_t>(Current_Pointer_Field_4C(::players::Primary_Field<void>()))),0)!=1) return;
    if(type->Sound) Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),type->Sound,0.0f,0,0);
    if(type->EffectName.Size) {
        game_stl::String name;game_stl::Construct_Empty(&name);
        const char* text=type->EffectName.c_str();
        Assign_String_TA(&name,text,std::strlen(text));
        Register_Named_Object_Effect_BT(engine::graphics::Radar_Field<void,0x0>(),reinterpret_cast<const std::string*>(&name),object);
        if(name.Capacity>=16) game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
    }
    if(engine::development::Background() && engine::development::Environment("EAW_FORK_COMBAT")=="1")
        std::fprintf(stderr,"Combat beacon placed: player=%d type=%d position=%.2f,%.2f,%.2f radar=%s\n",
                     command->Player,command->Type,position.X,position.Y,position.Z,type->EffectName.c_str());
}
REIMPL_REPLACE(0x140436540,leaf::Spawn_Command_Object_ZT);
}

namespace {
struct Deferred_Spawn_ZT { void* Type; std::int32_t Player,Mode; };
static_assert(sizeof(Deferred_Spawn_ZT)==16); FIELD(Deferred_Spawn_ZT,Type,0); FIELD(Deferred_Spawn_ZT,Player,8); FIELD(Deferred_Spawn_ZT,Mode,12);
struct Deferred_Owner_ZT { std::uint8_t Pad[0x20]; DynamicVectorClass<Deferred_Spawn_ZT> Entries; };
FIELD(Deferred_Owner_ZT,Entries,0x20);
struct Attachment_State_ZT { std::uint8_t Pad[0x30]; std::uint8_t Preserve; };
FIELD(Attachment_State_ZT,Preserve,0x30);
struct Landing_State_ZT {
    std::uint8_t Pad[0x14]; Vec3_ZT Direction; std::uint8_t Pad20[0xc]; Vec3_ZT Start;
    std::uint8_t Pad38[0x24]; std::int32_t Index; std::uint32_t Value;
};
FIELD(Landing_State_ZT,Direction,0x14); FIELD(Landing_State_ZT,Start,0x2c); FIELD(Landing_State_ZT,Index,0x5c); FIELD(Landing_State_ZT,Value,0x60);
struct Landing_Object_ZT { std::uint8_t Pad[0x2a0]; void* Model; std::uint8_t Pad2a8[0x10]; void* Mode; std::uint8_t Pad2c0[0xe2]; std::uint8_t Flags; };
FIELD(Landing_Object_ZT,Model,0x2a0); FIELD(Landing_Object_ZT,Mode,0x2b8); FIELD(Landing_Object_ZT,Flags,0x3a2);
struct Landing_Mode_ZT { std::uint8_t Pad[0x628]; Vec3_ZT Center; };
FIELD(Landing_Mode_ZT,Center,0x628);
float Sqrt_ZT(float x) {return foundation::Square_Root(x);}
void Sin_Cos_ZT(float angle,float& sine,float& cosine) {
    const bool large=(std::bit_cast<std::uint32_t>(angle)&0x7f800000u)>0x1d000000u;
    cosine=large?foundation::Cosine(angle):1.0f;
    sine=large?foundation::Sine(angle):angle;
}
}
namespace leaf {
void Process_Deferred_Spawns_ZT(void* registry,void* owner) {
    auto* entries=&static_cast<Deferred_Owner_ZT*>(owner)->Entries;
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    // signature from call site 1402afddb: RCX mode; EAX mode identifier.
    const auto kind=mode?Slot_ZT<std::int32_t(*)(void*)>(mode,28)(mode):*engine::modes::Manager_Field<std::int32_t,0x1c>();
    for(std::int32_t i=0;i<entries->ActiveCount;) {
        auto* record=&entries->Vector[i];
        if(!record->Type || record->Mode!=kind) {++i;continue;}
        auto* source=static_cast<Object_ZT*>(Find_Compatible_Allied_Unit_TH(registry,record->Type,record->Player,nullptr));
        if(!source) {
            if(i>=0 && i<entries->ActiveCount) {
                const auto remaining=entries->ActiveCount-i-1;
                if(remaining) {
                    if(entries->IsAllocated) std::memmove(entries->Vector+i,entries->Vector+i+1,static_cast<std::size_t>(remaining)*16);
                    else for(std::int32_t j=0;j<remaining;++j) entries->Vector[i+j]=entries->Vector[i+j+1];
                }
                --entries->ActiveCount;
            }
        } else {
            void* object=Create_Object_ZI(registry,record->Type,record->Player,&source->Position,&source->Facing,0,0);
            if(object) {
                void* state=reimpl::original<void*(*)(void*)>(0x140390740)(source);
                static_cast<Attachment_State_ZT*>(state)->Preserve=0;
                Attach_And_Detach_Object_RS(state,source,object,0); ++i;
            }
            // Failed creation leaves this index unchanged, as in the original.
        }
    }
}
REIMPL_REPLACE(0x1402afdb0,leaf::Process_Deferred_Spawns_ZT);

bool Begin_Transport_Landing_ZT(void* self,void* state,std::uint32_t* result) {
    auto* behavior=static_cast<Behavior_ZT*>(self);auto* landing=static_cast<Landing_State_ZT*>(state);
    *result=0x650000;Lock_Current_Orders_ZH(behavior->Owner,1);landing->Value=0;
    const Vec3_ZT start=behavior->Owner->Position;landing->Start=start;
    Vec3_ZT position=start;
    const float distance=*engine::camera::Motion_Field<float,0x16c>();
    const float pitch=behavior->Owner->Facing.Y,yaw=behavior->Owner->Facing.Z;
    constexpr float radians=(3.1415927410125732f*2.0f)/360.0f; // 1408007dc, 1408007d4, 1408007f4.
    float sp,cp,sy,cy;Sin_Cos_ZT(radians*pitch,sp,cp);
    const float rotatedX=sp*0.0f-cp*1.0f, rotatedZ=cp*0.0f-sp*-1.0f;
    Sin_Cos_ZT(radians*yaw,sy,cy);
    position.X=position.X+(cy*rotatedX-sy*0.0f)*distance;
    position.Y=position.Y+(sy*rotatedX+cy*0.0f)*distance;
    position.Z=position.Z+rotatedZ*distance;
    Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(behavior->Owner),&position.X,0);
    Sin_Cos_ZT(radians*pitch,sp,cp);
    const float forward=sp*0.0f+cp;
    const float vertical=cp*0.0f-sp;
    Sin_Cos_ZT(radians*yaw,sy,cy);
    const float dx=cy*forward-sy*0.0f,dy=sy*forward+cy*0.0f;
    landing->Direction={dx,dy,vertical};
    auto* object=reinterpret_cast<Landing_Object_ZT*>(behavior->Owner);
    if(!*events::Scheduled_Field<std::uint8_t,0xbe>()) {
        Set_Flag_Pair(object->Model,1);
        reinterpret_cast<Landing_Object_ZT*>(behavior->Owner)->Flags|=1;
    }
    const auto center=static_cast<Landing_Mode_ZT*>(reinterpret_cast<Landing_Object_ZT*>(behavior->Owner)->Mode)->Center;
    const float x=dx*distance+center.X,y=dy*distance+center.Y,z=vertical*distance+center.Z;
    float nx=center.X-x,ny=center.Y-y,nz=center.Z-z;
    const float length=Sqrt_ZT((nx*nx+ny*ny)+nz*nz);
    if(length>0.0f) {const float scale=1.0f/length;nx*=scale;ny*=scale;nz*=scale;}
    const float dot=(x*nx+ny*y)+nz*z;
    const float px=dot*nx-position.X,py=dot*ny-position.Y,pz=dot*nz-position.Z;
    const float denominator=((start.Y-position.Y)*ny+nx*(start.X-position.X))+(start.Z-position.Z)*nz;
    const float numerator=(py*ny+nx*px)+pz*nz;
    const float absolute=static_cast<float>(foundation::Absolute(static_cast<double>(denominator)));
    Vec3_ZT intersection{0,0,0};
    // COMISS/JB at 1405cd55d also zeros the intersection for NaN.
    if(absolute>=0.0001f) {
        const float factor=numerator/denominator;
        intersection.Z=position.Z+(start.Z-position.Z)*factor;
        intersection.Y=position.Y+(start.Y-position.Y)*factor;
        intersection.X=position.X+factor*(start.X-position.X);
    }
    const float ex=start.X-intersection.X,ey=start.Y-intersection.Y,ez=start.Z-intersection.Z;
    const float error=Sqrt_ZT((ex*ex+ey*ey)+ez*ez);
    if(error<*engine::camera::Motion_Field<float,0x1ac>()) *engine::camera::Motion_Field<float,0x1ac>()=error;
    if(error>*engine::camera::Motion_Field<float,0x1b0>()) *engine::camera::Motion_Field<float,0x1b0>()=error;
    landing->Index=-1;tiny::Set_Dword_Field<0x48>(state,4);
    *result=0x650000;return true;
}
REIMPL_REPLACE(0x1405cd010,leaf::Begin_Transport_Landing_ZT);
}

namespace {
struct Landing_Visibility_ZT {std::uint8_t Pad[0x34b];std::int8_t BehaviorIndex;std::uint8_t Pad34c[0x56];std::uint8_t Flags;std::uint8_t Pad3a3[4];std::uint8_t Active;};
FIELD(Landing_Visibility_ZT,BehaviorIndex,0x34b);FIELD(Landing_Visibility_ZT,Flags,0x3a2);FIELD(Landing_Visibility_ZT,Active,0x3a7);
struct Terrain_ZT {std::uint8_t Pad[8];std::uint32_t Kind;};FIELD(Terrain_ZT,Kind,8);
struct Dust_State_ZT {std::uint8_t Pad[0x50];std::uint32_t State;std::uint32_t Pad54;void* Effect;};
FIELD(Dust_State_ZT,State,0x50);FIELD(Dust_State_ZT,Effect,0x58);
struct Mode_Registry_ZT {std::uint8_t Pad[0x20];void* Registry;};FIELD(Mode_Registry_ZT,Registry,0x20);
struct Object_Player_ZT {std::uint8_t Pad[0x58];std::int32_t Player;};FIELD(Object_Player_ZT,Player,0x58);
struct RTTI_Link_ZT {void* Vtable; RTTI_Link_ZT* Next;};FIELD(RTTI_Link_ZT,Next,8);
struct Move_Pair_Lists_ZT {std::uint8_t Pad[0x30];DynamicVectorClass<void*> Sources,Targets;};
FIELD(Move_Pair_Lists_ZT,Sources,0x30);FIELD(Move_Pair_Lists_ZT,Targets,0x48);
struct Reference_Node_ZT {Reference_Node_ZT* Next;Reference_Node_ZT* Previous;void* Unknown;void* Member;};
FIELD(Reference_Node_ZT,Next,0);FIELD(Reference_Node_ZT,Previous,8);FIELD(Reference_Node_ZT,Member,0x18);
struct Reference_List_ZT {void* VTable;Reference_Node_ZT Head;void* Unknown;std::int32_t Count,One,Tag;std::uint32_t Padding;void* Tail;};
FIELD(Reference_List_ZT,VTable,0);FIELD(Reference_List_ZT,Head,8);FIELD(Reference_List_ZT,Unknown,0x28);
FIELD(Reference_List_ZT,Count,0x30);FIELD(Reference_List_ZT,One,0x34);FIELD(Reference_List_ZT,Tag,0x38);FIELD(Reference_List_ZT,Tail,0x40);static_assert(sizeof(Reference_List_ZT)==0x48);
struct Member_Object_ZT {std::uint8_t Pad[0x18];std::uint8_t Member[0x10];};FIELD(Member_Object_ZT,Member,0x18);
}
namespace leaf {
void Finish_Transport_Landing_ZT(void* self,void* state) {
    auto* behavior=static_cast<Behavior_ZT*>(self);bool visible=false;
    auto owner=[&](){return reinterpret_cast<Landing_Visibility_ZT*>(behavior->Owner);};
    if(owner()->BehaviorIndex==-1) {if(reinterpret_cast<Ability_Object_ZT*>(behavior->Owner)->Model) owner()->Flags&=0xfe;}
    else {
        // GameObjectClass slot 2 Get_Interface at 140642ca1.
        void* interface=Slot_ZT<void*(*)(void*,std::int32_t)>(behavior->Owner,2)(behavior->Owner,0x19);
        // signature from call site 140642caf: RCX interface; result unused, RDX vtable scratch.
        if(interface) Slot_ZT<void(*)(void*)>(interface,23)(interface);
        owner()->Active=0;
        if(!Check_Mode_Grid_Points_PC(*engine::modes::Manager_Field<void*,0x38>(),Current_Pointer_Field_4C(::players::Primary_Field<void>()),behavior->Owner,0)) {
            void* model=reinterpret_cast<Ability_Object_ZT*>(behavior->Owner)->Model;
            if(model) {Set_Flag_Pair(model,0);owner()->Flags&=0xfe;}
        } else {
            visible=true;
            if(tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>())==1) owner()->Flags&=0xfe;
        }
    }
    auto* terrain=static_cast<Terrain_ZT*>(static_cast<Frame_Holder_ZT*>(reinterpret_cast<Ability_Object_ZT*>(behavior->Owner)->Mode)->Frame);
    const char* name=nullptr;
    if(terrain) switch(terrain->Kind) {
    case 0:name="Transport_Landing_Dust_Temperate";break;
    case 1:name="Transport_Landing_Dust_Arctic";break;
    case 2:name="Transport_Landing_Dust_Desert";break;
    case 3:name="Transport_Landing_Dust_Forest";break;
    case 4:name="Transport_Landing_Dust_Swamp";break;
    case 5:name="Transport_Landing_Dust_Volcanic";break;
    case 6:name="Transport_Landing_Dust_Urban";break;
    }
    auto* dust=static_cast<Dust_State_ZT*>(state);
    if(name) if(void* type=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),name)) {
        const Vec3_ZT position=behavior->Owner->Position;Vec3_ZT facing{0,0,0};
        auto* mode=*engine::modes::Manager_Field<Mode_Registry_ZT*,0x38>();
        void* effect=Create_Object_ZI(mode->Registry,type,reinterpret_cast<Object_Player_ZT*>(behavior->Owner)->Player,&position,&facing,1,0);
        dust->Effect=effect;
        if(effect) {
            void* model=static_cast<Ability_Object_ZT*>(effect)->Model;
            if(model) {
                void* renderable=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(model));
                if(renderable) {
                    // signature from call site 140642e5e: RCX renderable; RDX vtable scratch; RAX RTTI chain.
                    auto* link=Slot_ZT<RTTI_Link_ZT*(*)(void*)>(renderable,4)(renderable);
                    for(;link;link=link->Next) if(link==engine::graphics::Emitter_Type<RTTI_Link_ZT>()) {
                        float zero=0.0f;
                        void* particle=reinterpret_cast<void*>(::tiny::Get_Qword_Field<0xd0>(renderable));
                        Set_Particle_Transition_YV(particle,0,&zero,0.0f);break;
                    }
                }
                if(visible) Set_Flag_Pair(model,1);
            }
        }
    }
    dust->State=1;
}
REIMPL_REPLACE(0x140642c70,leaf::Finish_Transport_Landing_ZT);

void Move_To_Nearest_Targets_ZT(void* self) {
    auto* lists=static_cast<Move_Pair_Lists_ZT*>(self);
    if(lists->Sources.ActiveCount<=0) return;
    Next_Mode_Record_PA(engine::modes::Manager_Field<void,0x0>());
    for(std::int32_t i=0;i<lists->Sources.ActiveCount;++i) {
        void* object=lists->Sources.Vector[i];
        if(!object || static_cast<Ability_Object_ZT*>(object)->LocomotorIndex==-1 || lists->Targets.ActiveCount<=0) continue;
        Object_ZT* nearest=nullptr;float distance=-1.0f;
        for(std::int32_t j=0;j<lists->Targets.ActiveCount;++j) {
            auto* target=static_cast<Object_ZT*>(lists->Targets.Vector[j]);if(!target)continue;
            const auto& source=static_cast<Object_ZT*>(object)->Position;
            const float x=source.X-target->Position.X,y=source.Y-target->Position.Y,z=source.Z-target->Position.Z;
            float current=Sqrt_ZT((x*x+y*y)+z*z);
            if(!nearest || current<distance) {nearest=target;distance=current;}
        }
        if(!nearest) continue;
        Vec3_ZT position=nearest->Position;
        Reference_List_ZT list;
        gameobject::Construct_Registry_Reference_List(&list);
        if(Attach_Intrusive_Membership_BP(&list,static_cast<Member_Object_ZT*>(object)->Member,1)==1) {
            // signature from call site 140535792: RCX object; slot 0 reference retain, no flags defined.
            Slot_ZT<void(*)(void*)>(object,0)(object);
        }
        Order_ZT order=Destination_Order_ZT(position);
        Move_Object_List_ZL((*engine::modes::Manager_Field<Mode_ZT*,0x38>())->Registry,&list,&position.X,&order,0,0);
        gameobject::Install_Registry_Reference_List_Table(&list);
        while(list.Head.Previous!=&list.Head) {
            void* member=list.Head.Previous->Member;
            if(!member || reinterpret_cast<std::uintptr_t>(member)==0x18) break;
            void* output;
            void* removed=Take_First_Membership(&list,&output);
            if(removed && reinterpret_cast<std::uintptr_t>(removed)!=0x18) {
                auto* referenced=reinterpret_cast<Member_Object_ZT*>(static_cast<std::uint8_t*>(removed)-offsetof(Member_Object_ZT,Member));
                // signature from call site 140535872: RCX member's object; no other defined arguments.
                Slot_ZT<void(*)(void*)>(referenced,1)(referenced);
            }
        }
        Set_Generic_Multi_Linked_List_Vtable_RW(&list);
    }
}
REIMPL_REPLACE(0x1405355d0,leaf::Move_To_Nearest_Targets_ZT);
}

namespace {
// Animation command state: fields read at 1406cc8e7..1406ccb94.
struct Animation_State_ZT { std::uint8_t Pad[0x158]; game_stl::String Name; std::int32_t Target; std::uint8_t Pending; };
FIELD(Animation_State_ZT,Name,0x158);FIELD(Animation_State_ZT,Target,0x178);FIELD(Animation_State_ZT,Pending,0x17c);
struct Animation_Object_ZT { std::uint8_t Pad[0x38]; std::uint8_t SignalMember[0xc8]; Animation_State_ZT* State; };
FIELD(Animation_Object_ZT,SignalMember,0x38);FIELD(Animation_Object_ZT,State,0x100);
struct Animation_Command_ZT {std::uint8_t Pad[0x18];game_stl::String Name;std::uint8_t Pad38[0x148];std::int32_t Group;float Threshold;};
FIELD(Animation_Command_ZT,Name,0x18);FIELD(Animation_Command_ZT,Group,0x180);FIELD(Animation_Command_ZT,Threshold,0x184);
}
namespace leaf {
void Update_Animation_Command_ZT(void* self,void* object) {
    if(!object)return;
    auto* command=static_cast<Animation_Command_ZT*>(self);
    auto* obj=static_cast<Animation_Object_ZT*>(object);auto* state=obj->State;
    if(!state)return;
    const auto chars=[](game_stl::String& value)->char* {return value.Capacity>15?value.Pointer:value.Buffer;};
    if(state->Name.Size!=command->Name.Size || std::memcmp(chars(state->Name),chars(command->Name),state->Name.Size))return;
    // GameObjectClass slot 2 Get_Interface. Other slots use signatures from call sites
    // 1406cc982/992/9a2/9bc/9f0/ab1/ad1/b57/b76: RCX receiver,
    // EDX=0 only at 9bc; other argument registers volatile or vtable scratch.
    auto interface=[&](std::uint32_t key){return Slot_ZT<void*(*)(void*,std::uint32_t)>(object,2)(object,key);};
    auto trigger=[&](){void* target=collision::Find_Object_By_Id((*engine::modes::Manager_Field<Mode_ZT*,0x38>())->Registry,static_cast<std::uint32_t>(state->Target));if(target)reimpl::original<std::uint8_t(*)(void*,void*,void*)>(0x1406ccbd0)(self,object,target);};
    if(state->Pending) {
        void* locomotor=interface(1);if(!locomotor)return;
        bool busy=Slot_ZT<bool(*)(void*)>(locomotor,53)(locomotor);
        if(!busy)busy=Slot_ZT<bool(*)(void*)>(locomotor,54)(locomotor);
        if(!busy)busy=Slot_ZT<bool(*)(void*)>(locomotor,55)(locomotor);
        bool other=Slot_ZT<bool(*)(void*,std::uint32_t)>(locomotor,56)(locomotor,0);
        if(other||busy)return;
        state->Pending=0;
        if(void* p=interface(1))Slot_ZT<void(*)(void*)>(p,24)(p);
        if(command->Group==-1)trigger();
        else Change_Object_Animation_YF(object,command->Group,0xffff,0,0.1f,1.0f,0,0,0,0);
    }
    auto clear=[&](){state->Name.Size=0;chars(state->Name)[0]=0;};
    auto unlock=[&](){if(void* p=interface(9))Slot_ZT<void(*)(void*)>(p,23)(p);if(void* p=interface(1))Slot_ZT<void(*)(void*)>(p,23)(p);Lock_Current_Orders_ZH(object,0);};
    if(::gameobject::Get_Unknown2A0_Int_Or_Minus_One(static_cast<GameObjectClass*>(object))!=command->Group) {
        clear();state->Target=0x3fffff;unlock();
    } else {
        float frame=::gameobject::Get_Unknown2A0_Float_Or_Minus_One(static_cast<GameObjectClass*>(object));
        if(frame>=command->Threshold && state->Target!=0x3fffff){trigger();state->Target=0x3fffff;}
        if(!Is_Animation_At_End_ST(object))return;
        unlock();clear();
    }
    Dispatch_Optional_Signal_UB(engine::signals::Get_Dispatcher(),obj->SignalMember,0x29,0);
}
REIMPL_REPLACE(0x1406cc8d0,leaf::Update_Animation_Command_ZT);
}

namespace {
// CameraClass stack object at rsp+30; inverse matrix output at +84.
struct Cube_Camera_ZT {float Transform[3][4];float Near,Far;std::uint8_t Pad38[0xc];std::uint32_t Projection;float Fov,Aspect;std::uint8_t Pad50[0x34];float Inverse[3][4];std::uint8_t Tail[0x290];};
FIELD(Cube_Camera_ZT,Transform,0);FIELD(Cube_Camera_ZT,Near,0x30);FIELD(Cube_Camera_ZT,Far,0x34);FIELD(Cube_Camera_ZT,Projection,0x44);FIELD(Cube_Camera_ZT,Fov,0x48);FIELD(Cube_Camera_ZT,Aspect,0x4c);FIELD(Cube_Camera_ZT,Inverse,0x84);
}
namespace leaf {
std::uint8_t Render_Cube_Faces_ZT(void* target,void* depth,void* scene,const float* position) {
    // signature from call site 140181e27: RCX/R8=scene, RDX=depth,
    // R9=position remain untouched incoming parameters; full RAX saved.
    void* saved=Slot_ZT<void*(*)(void*,void*,void*,const float*)>(scene,19)(scene,depth,scene,position);
    Cube_Camera_ZT camera;
    Construct_Float_Defaults_KJ(&camera);
    camera.Projection=0;camera.Fov=1.5707963705062866f;camera.Aspect=1.0f;
    Dispatch_Box_Layout_By_Mode(&camera);Update_Camera_Frusta_QP(&camera);
    camera.Near=10.0f;camera.Far=10000.0f;
    Dispatch_Box_Layout_By_Mode(&camera);Update_Camera_Frusta_QP(&camera);
    // signature from call sites 140181eae/140182074: RCX scene, RDX camera.
    Slot_ZT<void(*)(void*,void*)>(scene,18)(scene,&camera);
    std::uint8_t complete=1;
    for(std::uint32_t i=0;i<6;++i) {
        float dx=0,dy=0,dz=0,ux=0,uy=1,uz=0;
        switch(i){case 0:dx=1;break;case 1:dx=-1;break;case 2:dy=1;uy=0;uz=-1;break;case 3:dy=-1;uy=0;uz=1;break;case 4:dz=1;break;case 5:dz=-1;break;}
        const float nx=-dx,ny=-dy,nz=-dz;
        camera.Transform[0][0]=ny*uz-nz*uy;camera.Transform[0][1]=ux;camera.Transform[0][2]=nx;camera.Transform[0][3]=position[0];
        camera.Transform[1][0]=nz*ux-nx*uz;camera.Transform[1][1]=uy;camera.Transform[1][2]=ny;camera.Transform[1][3]=position[1];
        camera.Transform[2][0]=nx*uy-ny*ux;camera.Transform[2][1]=uz;camera.Transform[2][2]=nz;camera.Transform[2][3]=position[2];
        Invert_Affine_Matrix_RC(&camera,camera.Inverse);Update_Camera_Frusta_QP(&camera);
        if(!Begin_Render_Frame_ZO(target,depth,1,1,1,i)) {
            complete=0;
            break;
        }
        // signature from call site 140182055: RCX scene, EDX=1; result unused.
        Slot_ZT<void(*)(void*,std::uint32_t)>(scene,20)(scene,1);
        End_Scene_And_Release_Targets_OS();
    }
    Slot_ZT<void(*)(void*,void*)>(scene,18)(scene,saved);
    reimpl::original<void(*)(void*)>(0x140140500)(&camera);
    return complete;
}
REIMPL_REPLACE(0x140181db0,leaf::Render_Cube_Faces_ZT);
}

namespace {
// Movement coordinator listener hash node; offsets from 1404d4aa0 and 1404d2130.
struct Command_Node_ZT {Command_Node_ZT* Next;Command_Node_ZT* Previous;std::int32_t Key;std::uint32_t Padding;void* Command;void* Type;std::int32_t Status;std::uint32_t Unwritten;void* Object;};
FIELD(Command_Node_ZT,Next,0);FIELD(Command_Node_ZT,Previous,8);FIELD(Command_Node_ZT,Key,0x10);FIELD(Command_Node_ZT,Command,0x18);FIELD(Command_Node_ZT,Type,0x20);FIELD(Command_Node_ZT,Status,0x28);FIELD(Command_Node_ZT,Unwritten,0x2c);FIELD(Command_Node_ZT,Object,0x30);
struct Command_Bucket_ZT {Command_Node_ZT* First;Command_Node_ZT* Last;};
FIELD(Command_Bucket_ZT,First,0);FIELD(Command_Bucket_ZT,Last,8);
struct Command_Map_ZT {void* Allocator;Command_Node_ZT* Head;std::uint64_t Size;Command_Bucket_ZT* Buckets;std::uint8_t Pad20[0x10];std::uint64_t Mask;};
FIELD(Command_Map_ZT,Head,8);FIELD(Command_Map_ZT,Size,0x10);FIELD(Command_Map_ZT,Buckets,0x18);FIELD(Command_Map_ZT,Mask,0x30);
struct Command_Listener_ZT {std::uint8_t Pad[0xb8];Command_Map_ZT Map;};FIELD(Command_Listener_ZT,Map,0xb8);
struct Command_Owner_ZT {std::uint8_t Pad[0x28];Command_Listener_ZT Listener;};FIELD(Command_Owner_ZT,Listener,0x28);
struct Raw_Object_Type_ZT {std::uint8_t Pad[0x298];void* Type;};FIELD(Raw_Object_Type_ZT,Type,0x298);
struct Object_Key_ZT {std::uint8_t Pad[0x50];std::int32_t Key;};FIELD(Object_Key_ZT,Key,0x50);
}
namespace leaf {
void Handle_Command_Signal_ZT(void* self,void* source,std::int32_t signal) {
    auto* listener=static_cast<Command_Listener_ZT*>(self);
    auto* object=source?reinterpret_cast<Animation_Object_ZT*>(static_cast<std::uint8_t*>(source)-offsetof(Animation_Object_ZT,SignalMember)):nullptr;
    void* recipient=reinterpret_cast<std::uintptr_t>(self)==0x28?nullptr:self;
    auto remove=[&](void* generator,std::uint32_t key){Find_Dword_Key_Or_Return_Self_JZ(engine::signals::Get_Dispatcher(),generator,recipient,key);};
    if(signal==10||signal==11){remove(source,10);remove(source,11);Lock_Current_Orders_ZH(object,0);Restore_Type_Ability_States_CI(object);return;}
    auto& map=listener->Map;
    auto clear=[](Command_Node_ZT* node){node->Command=nullptr;node->Type=nullptr;node->Status=-1;node->Object=nullptr;};
    if(signal==0x10){for(auto* n=map.Head->Next;n!=map.Head;n=n->Next)if(n->Object==object){clear(n);break;}}
    else if(signal!=0x1a&&signal!=0x22)return;
    std::uint32_t value=(static_cast<std::uint32_t>(reinterpret_cast<Object_Key_ZT*>(object)->Key)^0xdeadbeef)&0x7fffffff;
    std::int32_t hash=static_cast<std::int32_t>((value%0x1f31d)*0x41a7-(value/0x1f31d)*0xb14);
    if(hash<0)hash=static_cast<std::int32_t>(static_cast<std::uint32_t>(hash)+0x7fffffff);
    auto& bucket=map.Buckets[static_cast<std::uint64_t>(hash)&map.Mask];auto* node=bucket.Last;
    const auto key=reinterpret_cast<Object_Key_ZT*>(object)->Key;
    if(node!=map.Head){while(key<node->Key){if(node==bucket.First){node=map.Head;break;}node=node->Previous;}if(node!=map.Head&&node->Key<key)node=map.Head;}
    if(!node)node=map.Head;
    if(signal==0x22) {
        if(node==map.Head)return;node->Status=2;
        // GameObjectClass slot 2 Get_Interface at 1404d4bbf, RCX object/EDX=0x29.
        void* behavior=Slot_ZT<void*(*)(void*,std::uint32_t)>(object,2)(object,0x29);if(!behavior)return;
        void* target=gameobject::Tactical_Build_Reference(behavior,object);
        if(!target)clear(node);
        else {node->Object=target;node->Type=static_cast<Raw_Object_Type_ZT*>(target)->Type;Attach_Signal_If_Present_QP(engine::signals::Get_Dispatcher(),static_cast<Animation_Object_ZT*>(target)->SignalMember,recipient,0x10);}
        remove(object->SignalMember,0x22);return;
    }
    if(node!=map.Head){Command_Node_ZT* next;reimpl::original<void*(*)(void*,Command_Node_ZT**,Command_Node_ZT*)>(0x1404d2130)(&map,&next,node);remove(source,0x10);remove(source,0x1a);}
    auto* owner=reinterpret_cast<Command_Owner_ZT*>(static_cast<std::uint8_t*>(self)-offsetof(Command_Owner_ZT,Listener));
    // signature from call site 1404d4d6c: RCX owner, RDX object; return unused.
    Slot_ZT<void(*)(void*,void*)>(owner,20)(owner,object);
}
REIMPL_REPLACE(0x1404d4aa0,leaf::Handle_Command_Signal_ZT);
}

namespace {
// Eleven modifier trees, each 0x20 bytes; seventh tree at +c0 passed at 140704ccc.
struct Modifier_Settings_ZT {std::uint8_t Prefix[0xc0];std::uint8_t Seventh[0x20];std::uint8_t Suffix[0x80];};
FIELD(Modifier_Settings_ZT,Seventh,0xc0);static_assert(sizeof(Modifier_Settings_ZT)==0x160);
struct Special_State_ZT {std::uint8_t Pad[0x270];void* Source;std::uint32_t TargetId;};FIELD(Special_State_ZT,Source,0x270);FIELD(Special_State_ZT,TargetId,0x278);
struct Ability_Type_ZT {std::uint8_t Pad[0x4f0];std::uint32_t Duration;};FIELD(Ability_Type_ZT,Duration,0x4f0);
struct Special_Object_ZT {std::uint8_t Pad[0xf0];void* Combat;std::uint8_t Padf8[8];Special_State_ZT* State;std::uint8_t Pad108[0x190];Ability_Type_ZT* Type;std::uint8_t Pad2a0[0xa8];std::int8_t ContainerIndex;};
FIELD(Special_Object_ZT,Combat,0xf0);FIELD(Special_Object_ZT,State,0x100);FIELD(Special_Object_ZT,Type,0x298);FIELD(Special_Object_ZT,ContainerIndex,0x348);
struct Combat_Timer_ZT {std::uint8_t Pad[0x24];std::uint32_t Elapsed;std::uint32_t Duration;};FIELD(Combat_Timer_ZT,Elapsed,0x24);FIELD(Combat_Timer_ZT,Duration,0x28);
struct Target_Id_ZT {std::uint8_t Pad[0x18];std::uint32_t Id;};FIELD(Target_Id_ZT,Id,0x18);
}
namespace leaf {
std::uint8_t Begin_Special_Ability_ZT(void* self,void* object,void* source,void* target) {
    auto* obj=static_cast<Special_Object_ZT*>(object);auto* state=obj->State;
    if(!state||Is_Unit_Ability_Enabled_VU(object,0x29,1)==1)return 0;
    // GameObjectClass slot 2 at 140704bb9/d2b, RCX object and EDX=0x16.
    auto container=[&](){return Slot_ZT<void*(*)(void*,std::uint32_t)>(object,2)(object,0x16);};
    auto count=[](void* p){return collision::Interface_Member_Count(p);};
    auto get=[](void* p,std::int32_t i){return collision::Interface_Member_At(p,i);};
    if(obj->ContainerIndex!=-1){void* p=container();auto n=count(p);for(std::int32_t i=0;i<n;++i)if(void* child=get(p,i))if(Is_Unit_Ability_Enabled_VU(child,0x29,1)==1)return 0;}
    Apply_Named_Object_Effect(self,object,source,0,0);
    auto start=[](void* p){Vec3_ZT zero{0,0,0};Perform_Ability_ZH(p,0x29,1,&zero,-1,0x3fffff);auto* combat=static_cast<Combat_Timer_ZT*>(static_cast<Special_Object_ZT*>(p)->Combat);if(combat)combat->Elapsed=0;return combat;};
    void* plus=engine::modifiers::Float_Plus_Table();void* greater=engine::modifiers::Float_Greater_Table();
    auto duration=[&](void* p,Modifier_Settings_ZT& settings,Combat_Timer_ZT* combat){
        float factor=collision::Object_Behavior_Factor(p,9);
        Construct_Eleven_Tree_Settings_LA(&settings);Merge_Object_Parameters_MC(p,&settings);
        float modifier=Reduce_Float_Modifiers_OV(settings.Seventh,&plus,&greater);
        float scaled=factor*(modifier+1.0f);scaled=static_cast<float>(obj->Type->Duration)*scaled;
        combat->Duration=static_cast<std::uint32_t>(_mm_cvttss_si64(_mm_set_ss(scaled)));
    };
    auto* combat=start(object);Modifier_Settings_ZT settings;duration(object,settings,combat);
    if(obj->ContainerIndex!=-1){void* p=container();auto n=count(p);for(std::int32_t i=0;i<n;++i)if(void* child=get(p,i)){auto* c=start(child);Modifier_Settings_ZT childSettings;duration(child,childSettings,c);Destroy_Eleven_Trees_QQ(&childSettings);}}
    state->Source=source;state->TargetId=target?static_cast<Target_Id_ZT*>(target)->Id:0xffffffff;
    engine::application::Observe_Ion_Transition("begin",object,-1,-1);
    Destroy_Eleven_Trees_QQ(&settings);return 1;
}
REIMPL_REPLACE(0x140704b50,leaf::Begin_Special_Ability_ZT);
}

namespace {
struct Release_Vector_ZT {void** Data;std::int32_t Count;std::uint32_t Capacity;std::uint64_t Unknown;};
FIELD(Release_Vector_ZT,Data,0);FIELD(Release_Vector_ZT,Count,8);FIELD(Release_Vector_ZT,Capacity,0xc);static_assert(sizeof(Release_Vector_ZT)==0x18);
struct Resource_Triple_ZT {void* First;void* Owner;void* Second;std::uint64_t Extra;};
FIELD(Resource_Triple_ZT,First,0);FIELD(Resource_Triple_ZT,Owner,8);FIELD(Resource_Triple_ZT,Second,0x10);
// ResourceManager partial layout from 140030770; 5 banks of 13 vectors at 138.
#pragma pack(push,1)
struct Resource_Manager_ZT {
 void* Initial[3];std::uint8_t Pad18[8];void** Owned;std::int32_t OwnedCount;std::uint32_t OwnedCapacity;
 std::uint8_t Pad30[8];std::uint8_t Enabled;std::uint8_t Pad39[0x1f];std::int32_t Index;std::uint8_t Pad5c[4];void* Ref60;void* Ref68;std::uint8_t Pad70[8];void* Ref78;std::uint8_t Pad80[8];Resource_Triple_ZT** Triples;std::int32_t TripleCount;std::uint8_t Pad94[4];void* Ref98;void* RefA0;std::uint8_t Pada8[0x28];void* RefD0;std::uint8_t Padd8[0xc];std::uint16_t FlagsE4;std::uint32_t FlagsE6;std::uint16_t FlagsEA;std::uint8_t Padec[2];std::uint16_t FlagsEE;std::uint32_t FlagsF0;std::uint8_t Padf4[8];std::uint8_t FlagFC;std::uint8_t Padfd[3];void* Ref100;std::uint8_t Pad108[8];std::uint16_t Flags110;std::uint8_t Pad112[2];std::uint32_t Flags114;void* Ref118;std::uint8_t Pad120[0x18];
 union {Release_Vector_ZT Banks[5][13];struct {std::uint8_t Pad[0x610];void* References[2][13];} ReferenceStorage;};std::uint8_t Pad818[8];void* Ref820;std::uint8_t Pad828[0x60];void* Ref888;void* Object;std::uint8_t Pad898[0x44];std::uint32_t Flags8DC;std::uint32_t Flags8E0;
 std::uint8_t Pad8E4[0x34];void* WaypointModel;
};
#pragma pack(pop)
FIELD(Resource_Manager_ZT,WaypointModel,0x918);
FIELD(Resource_Manager_ZT,Initial,0);FIELD(Resource_Manager_ZT,Owned,0x20);FIELD(Resource_Manager_ZT,OwnedCount,0x28);FIELD(Resource_Manager_ZT,OwnedCapacity,0x2c);FIELD(Resource_Manager_ZT,Enabled,0x38);FIELD(Resource_Manager_ZT,Index,0x58);FIELD(Resource_Manager_ZT,Ref60,0x60);FIELD(Resource_Manager_ZT,Ref68,0x68);FIELD(Resource_Manager_ZT,Ref78,0x78);FIELD(Resource_Manager_ZT,Triples,0x88);FIELD(Resource_Manager_ZT,TripleCount,0x90);FIELD(Resource_Manager_ZT,Ref98,0x98);FIELD(Resource_Manager_ZT,RefA0,0xa0);FIELD(Resource_Manager_ZT,RefD0,0xd0);FIELD(Resource_Manager_ZT,FlagsE4,0xe4);FIELD(Resource_Manager_ZT,FlagsE6,0xe6);FIELD(Resource_Manager_ZT,FlagsEA,0xea);FIELD(Resource_Manager_ZT,FlagsEE,0xee);FIELD(Resource_Manager_ZT,FlagsF0,0xf0);FIELD(Resource_Manager_ZT,FlagFC,0xfc);FIELD(Resource_Manager_ZT,Ref100,0x100);FIELD(Resource_Manager_ZT,Flags110,0x110);FIELD(Resource_Manager_ZT,Flags114,0x114);FIELD(Resource_Manager_ZT,Ref118,0x118);FIELD(Resource_Manager_ZT,Banks,0x138);FIELD(Resource_Manager_ZT,ReferenceStorage,0x138);static_assert(offsetof(Resource_Manager_ZT,ReferenceStorage)+offsetof(decltype(Resource_Manager_ZT::ReferenceStorage),References)==0x748);FIELD(Resource_Manager_ZT,Ref820,0x820);FIELD(Resource_Manager_ZT,Ref888,0x888);FIELD(Resource_Manager_ZT,Object,0x890);FIELD(Resource_Manager_ZT,Flags8DC,0x8dc);FIELD(Resource_Manager_ZT,Flags8E0,0x8e0);
void Release_Reference_ZT(void*& p){if(p){engine::graphics::Release_Owned_Render_Reference(static_cast<RefCountClass*>(p));p=nullptr;}}
void Free_Bank_ZT(Release_Vector_ZT& v){engine::ui::Clear_Gameplay_Texture_Bank(reinterpret_cast<unsigned char*>(&v)-8); }
}
namespace leaf {
void Clear_Resource_Manager_ZT(void* self) {
 auto* manager=static_cast<Resource_Manager_ZT*>(self);
 // signatures from call sites 140030788 onward: deleting slots RCX object,
 // EDX=1; reference-release slot 1 RCX only (remaining registers volatile/scratch).
 for(auto& p:manager->Initial)if(p){Slot_ZT<void*(*)(void*,std::uint32_t)>(p,0)(p,1);p=nullptr;}
 manager->Ref820=nullptr;
 for(std::size_t i=0;i<13;++i){
  for(auto& bank:manager->Banks){auto& v=bank[i];const auto n=v.Count;for(std::int64_t j=0;j<n;++j){void** data=v.Data;if(data[j]){engine::graphics::Release_Owned_Render_Reference(static_cast<RefCountClass*>(data[j]));data[j]=nullptr;}}}
  for(auto& bank:manager->Banks)Free_Bank_ZT(bank[i]);
  Release_Reference_ZT(manager->ReferenceStorage.References[0][i]);Release_Reference_ZT(manager->ReferenceStorage.References[1][i]);
 }
 for(std::int32_t i=0;i<manager->OwnedCount;++i)if(manager->Owned[i]){
  if(void* renderer=engine::ui::Primary_UI_Scene<void*>())Remove_From_Six_Render_Lists_CE(renderer,manager->Owned[i]);
  if(void* p=manager->Owned[i])Slot_ZT<void*(*)(void*,std::uint32_t)>(p,0)(p,1);
  manager->Owned[i]=nullptr;
 }
 if(manager->Owned){if(manager->OwnedCapacity&0x80000000){auto heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();(*reimpl::at<int(*)(void*,std::uint32_t,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,manager->Owned);}else game_stl::Game_Delete(manager->Owned,0);manager->OwnedCapacity&=0x80000000;manager->Owned=nullptr;manager->OwnedCount=0;}
 Release_Reference_ZT(manager->Ref60);Release_Reference_ZT(manager->Ref98);
 for(std::int32_t i=0;i<manager->TripleCount;++i)if(auto* r=manager->Triples[i]){
  // signature from call site 140030d19: owner slot 6, RCX owner and RDX second.
  if(r->Second&&r->Owner)Slot_ZT<void(*)(void*,void*)>(r->Owner,6)(r->Owner,r->Second);
  Release_Reference_ZT(r->Second);r->Owner=nullptr;Release_Reference_ZT(r->First);
  if(r->Second){Slot_ZT<void(*)(void*)>(r->Second,1)(r->Second);if(r->First)Slot_ZT<void(*)(void*)>(r->First,1)(r->First);}
  game_stl::Game_Delete(r,0x20);manager->Triples[i]=nullptr;
 }
 manager->RefA0=nullptr;
 engine::ui::Release_Gameplay_Fonts();
 manager->FlagsE6=0;manager->FlagsEE=0;manager->FlagsF0=0;manager->Ref888=nullptr;manager->FlagFC=0;manager->Ref100=nullptr;manager->Flags110=0;manager->Ref118=nullptr;manager->Flags114=0;manager->FlagsEA=0;manager->FlagsE4=0;manager->Index=-1;manager->Ref68=nullptr;manager->Ref78=nullptr;manager->Enabled=1;manager->Flags8E0=0;manager->RefD0=nullptr;
 Clear_Targeting_Reticles_PA(self);
 if(manager->Object){Destroy_Object_ZI(manager->Object,1);manager->Object=nullptr;}
 Flush_Resource_References_PB(self);Clear_Waypoint_References_UP(self,0,0,0);manager->Flags8DC=0;
 Release_Reference_ZT(manager->WaypointModel);
 engine::ui::Unregister_Gameplay_Removal_Callback();
}
REIMPL_REPLACE(0x140030770,leaf::Clear_Resource_Manager_ZT);
}

namespace {
struct Avoidance_State_ZT {std::uint8_t Pad[0x38];std::uint32_t Mode;std::uint8_t Pad3c[0x3c];std::uint32_t State;std::uint32_t ObjectId;};FIELD(Avoidance_State_ZT,Mode,0x38);FIELD(Avoidance_State_ZT,State,0x78);FIELD(Avoidance_State_ZT,ObjectId,0x7c);
struct Avoidance_Type_ZT {std::uint8_t Pad[0xcf];std::uint8_t Disposable;std::uint8_t Padd0[0x15cc];std::uint32_t Kind;std::uint8_t Pad16a0[0x38];float Speed;std::uint8_t Pad16dc[0xcd4];float Special;};FIELD(Avoidance_Type_ZT,Disposable,0xcf);FIELD(Avoidance_Type_ZT,Kind,0x169c);FIELD(Avoidance_Type_ZT,Speed,0x16d8);FIELD(Avoidance_Type_ZT,Special,0x23b0);
struct Avoidance_Parameters_ZT {Vec3_ZT Start;Vec3_ZT Destination;void* Object;std::uint32_t Unknown20,Unknown24,Unknown28;float Speed;std::uint32_t OriginalFlags,Flags;std::uint8_t Enabled;std::uint8_t Pad39[4];std::uint8_t SpeedEnabled;std::uint8_t Pad3e[2];std::uint32_t Mode;std::uint8_t Tail[8];};
FIELD(Avoidance_Parameters_ZT,Destination,0xc);FIELD(Avoidance_Parameters_ZT,Speed,0x2c);FIELD(Avoidance_Parameters_ZT,OriginalFlags,0x30);FIELD(Avoidance_Parameters_ZT,Flags,0x34);FIELD(Avoidance_Parameters_ZT,Enabled,0x38);FIELD(Avoidance_Parameters_ZT,SpeedEnabled,0x3d);FIELD(Avoidance_Parameters_ZT,Mode,0x40);static_assert(sizeof(Avoidance_Parameters_ZT)>=0x4c);
struct Avoidance_Path_ZT {std::uint8_t Pad[0x30];std::uint32_t Kind;std::uint8_t Tail[0x14];};FIELD(Avoidance_Path_ZT,Kind,0x30);static_assert(sizeof(Avoidance_Path_ZT)==0x48);
struct Path_Mark_ZT {std::uint8_t Pad[0x6d];std::uint8_t Avoid;};FIELD(Path_Mark_ZT,Avoid,0x6d);
struct Movement_Kind_ZT {std::uint8_t Pad[0x48];std::int32_t Kind;};FIELD(Movement_Kind_ZT,Kind,0x48);
}
namespace leaf {
std::uint8_t Move_Around_Collision_ZT(void* self) {
 auto* state=static_cast<Avoidance_State_ZT*>(self);
 auto fail=[&]()->std::uint8_t{state->State=6;return 0;};
 void* object=collision::Find_Object_By_Id((*engine::modes::Manager_Field<Mode_ZT*,0x38>())->Registry,state->ObjectId);
 if(!object||!static_cast<Object_ZT*>(object)->Movement)return fail();
 void* peer=reimpl::original<void*(*)(void*,void*)>(0x1405c7100)(self,object);if(!peer)return fail();
 auto type=[&](){return static_cast<Avoidance_Type_ZT*>(static_cast<Raw_Object_Type_ZT*>(peer)->Type);};
 if(static_cast<Ability_Object_ZT*>(peer)->LocomotorIndex==-1){if(!type()->Disposable)return 0;Destroy_Object_ZI(peer,1);return 1;}
 if(type()->Special<=0.0f){if(GameObject_Can_Move_OT(peer)||GameObjectClass_Is_Locomotor_State24_OI(peer))return 0;}
 void* movement=static_cast<Object_ZT*>(peer)->Movement;if(!movement)return fail();
 // GameObjectClass slot 2 at 140685a80/a9a: RCX object, EDX=1.
 void* locomotor=Slot_ZT<void*(*)(void*,std::uint32_t)>(peer,2)(peer,1);if(!locomotor)return fail();
 void* source=Slot_ZT<void*(*)(void*,std::uint32_t)>(object,2)(object,1);if(!source)return fail();
 Vec3_ZT angleBuffer;
 // signature from call site 140685abd: RCX source, RDX output, R8D=0; R9 vtable scratch.
 void* angle=Slot_ZT<void*(*)(void*,void*,std::uint32_t)>(source,63)(source,&angleBuffer,0);
 float direction[2];Degrees_To_Cos_Sin_LB_Entry(angle,direction);
 const auto& a=static_cast<Object_ZT*>(peer)->Position;const auto& b=static_cast<Object_ZT*>(object)->Position;
 const float cross=(a.X-b.X)*-direction[1]+(a.Y-b.Y)*direction[0];
 float radians=((0x1.921fb6p+1f))*((2.0f))/((360.0f));
 radians*=cross>0?45.0f:-45.0f;
 reimpl::original<void(*)(float*,float)>(0x1402bab90)(direction,radians);
 Vec3_ZT position=static_cast<Object_ZT*>(peer)->Position;Spatial_Query_ZT query;Construct_Spatial_State_KL(&query,peer);
 query.State=2;query.Position=static_cast<Object_ZT*>(peer)->Position;
 Vec3_ZT zero{0,0,0},toward{direction[0],direction[1],0},euler;
 auto* e=static_cast<Vec3_ZT*>(Direction_To_Euler_BV(&euler,&zero,&toward));query.Facing=*e;
 query.AngleLimit=static_cast<float>(3.141592653589793*0.25);
 query.Scale=0.33f;
 Collect_Active_Collision_Peers_UR(peer,&query);Reset_Movement_Previews_UT(&query);
 if(!Find_Ring_Position_NR(Get_Singleton_Token_TY(),&query,&position.X)){Destroy_Path_Storage_UP(&query);return 0;}
 const auto kind=type()->Kind;Avoidance_Parameters_ZT parameters;
 reimpl::original<void*(*)(void*)>(0x140673ac0)(&parameters);reimpl::original<std::uint8_t(*)(void*,void*)>(0x14067c9f0)(&parameters,peer);
 parameters.Destination=position;parameters.Enabled=0;parameters.Mode=0;parameters.OriginalFlags=parameters.Flags;
 if(((kind-5)&0xfffffffb)==0)parameters.Flags|=1;
 if(type()->Speed>0){parameters.SpeedEnabled=1;parameters.Speed=type()->Speed;}
 Avoidance_Path_ZT path;Init_Default_Record(&path);
 bool success=Find_Path_With_Retry_ZA(reimpl::original<void*(*)()>(0x140508e30)(),&parameters,&path);
 // signatures from call sites 140685d30/d40/d4e/d5f/d93: RCX locomotor;
 // EDX mode at d30/d5f, EAX return forwarded in EDX at d4e, RDX path at d93.
 if(success&&!Slot_ZT<bool(*)(void*,std::uint32_t)>(locomotor,47)(locomotor,state->Mode)) {
  auto mode=Slot_ZT<std::uint32_t(*)(void*)>(locomotor,49)(locomotor);
  Slot_ZT<void(*)(void*,std::uint32_t)>(locomotor,48)(locomotor,mode);
  success=Slot_ZT<bool(*)(void*,std::uint32_t)>(locomotor,47)(locomotor,state->Mode);
 }
 if(success){path.Kind=reimpl::original<bool(*)(void*,void*)>(0x1405c8900)(object,peer)?7:4;Slot_ZT<void(*)(void*,void*)>(locomotor,50)(locomotor,&path);auto* last=static_cast<Path_Mark_ZT*>(collision::Collision_Last_Ticket(movement));last->Avoid=1;auto movementKind=static_cast<Movement_Kind_ZT*>(movement)->Kind;if(movementKind==0x16||movementKind==0x25)tiny::Set_Dword_Field<0x48>(movement,0);}
 reinterpret_cast<LocomotorSubObject*>(&path)->~LocomotorSubObject();Destroy_Path_Storage_UP(&query);return success?1:0;
}
REIMPL_REPLACE(0x1406859a0,leaf::Move_Around_Collision_ZT);
}

namespace {
struct Connection_Object_ZT {std::uint8_t Pad[0x100];void* State;std::uint8_t Pad108[8];void* Container;std::uint8_t Pad118[0x198];void* Related;std::uint8_t Pad2b8[0x90];std::int8_t ContainerIndex;std::uint8_t Pad349[0x26];std::int8_t RelatedIndex;};
FIELD(Connection_Object_ZT,State,0x100);FIELD(Connection_Object_ZT,Container,0x110);FIELD(Connection_Object_ZT,Related,0x2b0);FIELD(Connection_Object_ZT,ContainerIndex,0x348);FIELD(Connection_Object_ZT,RelatedIndex,0x36f);
struct Connection_Tables_ZT {std::uint8_t Pad[0x1a8];void* EffectsVtable;void** Effects;std::int32_t EffectCount;std::uint32_t EffectCapacity;std::uint64_t EffectExtra;void** Objects;std::int32_t ObjectCount;std::uint32_t ObjectCapacity;std::uint64_t ObjectExtra;std::int32_t* SourceBones;std::uint8_t Pad1e8[0x10];std::int32_t* TargetBones;};
FIELD(Connection_Tables_ZT,EffectsVtable,0x1a8);FIELD(Connection_Tables_ZT,Effects,0x1b0);FIELD(Connection_Tables_ZT,EffectCount,0x1b8);FIELD(Connection_Tables_ZT,Objects,0x1c8);FIELD(Connection_Tables_ZT,ObjectCount,0x1d0);FIELD(Connection_Tables_ZT,SourceBones,0x1e0);FIELD(Connection_Tables_ZT,TargetBones,0x1f8);
struct Connection_Effect_ZT {std::uint8_t Pad[0x166];std::uint8_t Finished;};FIELD(Connection_Effect_ZT,Finished,0x166);
struct Animation_Mode_Type_ZT {std::uint8_t Pad[0x30];std::uint8_t Mode;};FIELD(Animation_Mode_Type_ZT,Mode,0x30);
struct Bone_Matrix_ZT {float Matrix[3][4];};FIELD(Bone_Matrix_ZT,Matrix,0);
}
namespace leaf {
void Update_Object_Connections_ZT(void* self,void* input) {
 if(!input)return;void* object=input;auto* original=static_cast<Connection_Object_ZT*>(input);
 if(original->ContainerIndex!=-1&&original->Container){
  // signature from call site 140701c56: RCX self, RDX incoming object; full RAX.
  object=Slot_ZT<void*(*)(void*,void*)>(self,11)(self,input);if(!object)return;
 }
 void* mode=*engine::modes::Manager_Field<void*,0x38>();std::int32_t modeKind;
 // signature from call site 140701c7c: RCX mode; RDX incoming object on bypass path.
 if(mode)modeKind=Slot_ZT<std::int32_t(*)(void*,void*)>(mode,28)(mode,input);else modeKind=*engine::modes::Manager_Field<std::int32_t,0x1c>();
 auto* data=static_cast<Connection_Tables_ZT*>(original->State);
 if(modeKind!=1||!data||leaf::Object_Model_Animation_Count_As<std::uint32_t>(object,0x5a)<1)return;
 if(::gameobject::Get_Unknown2A0_Int_Or_Minus_One(static_cast<GameObjectClass*>(object))==0x5a){
  if( ::gameobject::Object_Animation_State(object)==2){
   if(data->ObjectCount>0&&data->Objects[0]){
    Count_Selected_Behaviors_PU(object,0,1);
    auto* type=static_cast<Animation_Mode_Type_ZT*>(static_cast<Raw_Object_Type_ZT*>(object)->Type);
    auto group=reimpl::original<std::int32_t(*)(void*)>(0x140395920)(object);
    Change_Object_Animation_YF(object,group,0,type->Mode,0.0f,1.0f,0,0,0,0);
    auto change=[&](void* p){void* owner=::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),static_cast<Object_Player_ZT*>(p)->Player);Change_Object_Owner_ZH(p,static_cast<Object_Player_ZT*>(object)->Player,nullptr);if(reimpl::original<std::uint8_t(*)(void*,std::int32_t)>(0x140372230)(static_cast<Raw_Object_Type_ZT*>(p)->Type,-1)==1)Query_Related_Player_Flag_OK((*engine::modes::Manager_Field<Mode_ZT*,0x38>())->Registry,p,owner);};
    for(std::int32_t i=0;i<data->ObjectCount;++i)if(void* p=data->Objects[i]){change(p);void* related=static_cast<Connection_Object_ZT*>(p)->Related;if(related&&static_cast<Connection_Object_ZT*>(related)->RelatedIndex!=-1)change(related);}
    Release_Three_Dynamic_Buffers_CD(data);Clear_Targeting_OI(self,input);reimpl::original<void(*)(void*,void*)>(0x14048ce70)(self,input);
   }
   Dispatch_Optional_Signal_UB(engine::signals::Get_Dispatcher(),static_cast<Animation_Object_ZT*>(input)->SignalMember,0x29,0);
  }else{
   const auto count=data->ObjectCount<data->EffectCount?data->ObjectCount:data->EffectCount;
   for(std::int32_t i=0;i<count;++i)if(data->Objects[i]&&data->Effects[i]){
    Vec3_ZT source,target; ::gameobject::Position_With_Type_Offset<Vec3_ZT*, Vec3_ZT*>(object,&source); ::gameobject::Position_With_Type_Offset<Vec3_ZT*, Vec3_ZT*>(data->Objects[i],&target);
    Bone_Matrix_ZT matrix;
    auto bone=[&](void* p,std::int32_t index,Vec3_ZT& position){void* hierarchy=::game::Get_Hierarchy_Model(static_cast<Ability_Object_ZT*>(p)->Model);alHModel_Copy_Matrix_NF(hierarchy,index,&matrix);position={matrix.Matrix[0][3],matrix.Matrix[1][3],matrix.Matrix[2][3]};};
    if(data->SourceBones[i]>=0)bone(object,data->SourceBones[i],source);if(data->TargetBones[i]>=0)bone(data->Objects[i],data->TargetBones[i],target);
    reimpl::original<void(*)(void*,const Vec3_ZT*,const Vec3_ZT*)>(0x1407dd470)(data->Effects[i],&source,&target);
   }
  }
 }
 bool removed=false;
 for(std::int64_t i=static_cast<std::int64_t>(data->EffectCount)-1;i>=0;--i)if(void* effect=data->Effects[i])if(static_cast<Connection_Effect_ZT*>(effect)->Finished==1){reimpl::original<void(*)(void*)>(0x1407dcd00)(effect);void** effects=data->Effects;if(effects[i]){Slot_ZT<void(*)(void*)>(effects[i],1)(effects[i]);effects[i]=nullptr;}removed=true;}
 if(removed){for(std::int64_t i=static_cast<std::int64_t>(data->EffectCount)-1;i>=0;--i)if(data->Effects[i])return;Tidy_Texture_References_OU(&data->EffectsVtable);}
}
REIMPL_REPLACE(0x140701c10,leaf::Update_Object_Connections_ZT);
}

namespace {
struct Text_Column_ZT {game_stl::WString Text;std::uint8_t Color[16];std::uint8_t SelectionColor[16];std::uint32_t Flags;std::uint32_t Padding;void* Image;};
FIELD(Text_Column_ZT,Text,0);FIELD(Text_Column_ZT,Color,0x20);FIELD(Text_Column_ZT,SelectionColor,0x30);FIELD(Text_Column_ZT,Flags,0x40);FIELD(Text_Column_ZT,Image,0x48);static_assert(sizeof(Text_Column_ZT)==0x50);
struct Text_Key_Node_ZT {Text_Key_Node_ZT* Left;Text_Key_Node_ZT* Parent;Text_Key_Node_ZT* Right;std::uint8_t Color,Nil;std::uint8_t Pad[6];game_stl::String Key;};
FIELD(Text_Key_Node_ZT,Left,0);FIELD(Text_Key_Node_ZT,Parent,8);FIELD(Text_Key_Node_ZT,Right,0x10);FIELD(Text_Key_Node_ZT,Nil,0x19);FIELD(Text_Key_Node_ZT,Key,0x20);
int Compare_Text_ZT(const game_stl::String& a,const game_stl::String& b){auto n=a.Size<b.Size?a.Size:b.Size;int c=std::memcmp(a.c_str(),b.c_str(),n);if(c)return c;return a.Size<b.Size?-1:a.Size>b.Size?1:0;}
}
namespace leaf {
void Refresh_Text_Id_List_ZT() {
 game_stl::String control;std::memcpy(control.Buffer,"IDC_TEXTID_LIST\000",16);control.Size=15;control.Capacity=15;
 void* ui=engine::ui::Primary_GUI_Field<void,0>();
 void* gadget=engine::ui::Borrow_Named_Control(ui,*reimpl::at<std::int32_t>(0x140a12238),&control);
 game_stl::Tidy(&control);Clear_Listbox_Control_VV(ui,gadget,0);
 std::uint32_t count=localization::Row_Count(*reimpl::at<void*>(0x140a625f8));
 engine::ui::Reserve_Listbox_If_Kind11(ui,gadget,count);
 for(std::uint32_t i=0;i<count;++i){
  game_stl::Vector<Text_Column_ZT> columns{nullptr,nullptr,nullptr};Text_Column_ZT column;engine::ui::Construct_Listbox_Column(&column);
  auto* source=static_cast<game_stl::String*>(Get_Record32_SD(*reimpl::at<void*>(0x140a625f8),i));
  game_stl::String key;key.Pointer=nullptr;key.Size=0;key.Capacity=0;
  if(source->Size<16){std::memcpy(key.Buffer,source->c_str(),16);key.Capacity=15;}
  else {auto capacity=source->Size|15;if(capacity>0x7fffffffffffffff)capacity=0x7fffffffffffffff;key.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(capacity+1));std::memcpy(key.Pointer,source->c_str(),source->Size+1);key.Capacity=capacity;}
  key.Size=source->Size;
  std::memcpy(column.SelectionColor,engine::graphics::Palette_Color(10),16);
  std::memcpy(column.Color,engine::graphics::Palette_Color(10),16);
  auto* head=*reimpl::at<Text_Key_Node_ZT*>(0x140a62608);auto* candidate=head;auto* node=head->Parent;
  while(!node->Nil){if(Compare_Text_ZT(node->Key,key)<0)node=node->Right;else {candidate=node;node=node->Left;}}
  bool found=!candidate->Nil&&Compare_Text_ZT(key,candidate->Key)>=0&&candidate!=head;
  if(found||!*reimpl::at<std::uint8_t>(0x140a625f1)){
   if(!found&&*reimpl::at<std::uint8_t>(0x140a12240)){
    std::memcpy(column.SelectionColor,engine::graphics::Palette_Color(1),16);
    std::memcpy(column.Color,engine::graphics::Palette_Color(1),16);
   }
   game_stl::WString wide;auto* converted=static_cast<game_stl::WString*>(Construct_Wide_From_UTF8_BP(&wide,reinterpret_cast<const std::string*>(&key)));
   if(&column.Text!=converted){Tidy_WString_Member_Entry(&column.Text);column.Text=*converted;converted->Size=0;converted->Capacity=7;converted->Buffer[0]=0;}
   game_stl::Tidy(&wide);column.Flags=0;
   if(columns.Last==columns.End)Insert_Record80_SU(&columns,columns.Last,&column);else {engine::ui::Copy_Listbox_Column(columns.Last,&column);++columns.Last;}
   Dispatch_List_Row_ZP(ui,gadget,&columns,i,0,0,0,nullptr);
  }
  game_stl::Tidy(&key);engine::ui::Destroy_Listbox_Column(&column);
  if(columns.First){for(auto* c=columns.First;c!=columns.Last;++c)engine::ui::Destroy_Listbox_Column(c);game_stl::Deallocate_Bytes(columns.First,columns.capacity()*sizeof(Text_Column_ZT));}
 }
 Update_List_If_Type_ZQ(ui,gadget,reimpl::at<void>(0x140123c70),0);engine::ui::Refresh_Listbox_If_Kind11(ui,gadget);
}
REIMPL_REPLACE(0x140121940,leaf::Refresh_Text_Id_List_ZT);
}

namespace {
struct Market_Action_ZT {std::uint8_t Pad[0x180];float* Minimum;std::int32_t MinimumCount;std::uint8_t Pad18c[0xc];float* Maximum;};FIELD(Market_Action_ZT,Minimum,0x180);FIELD(Market_Action_ZT,MinimumCount,0x188);FIELD(Market_Action_ZT,Maximum,0x198);
struct Market_Player_ZT {std::uint8_t Pad[0x62];std::uint8_t Local;std::uint8_t Pad63[5];void* Faction;float Credits;};FIELD(Market_Player_ZT,Local,0x62);FIELD(Market_Player_ZT,Faction,0x68);FIELD(Market_Player_ZT,Credits,0x70);
struct Market_Faction_ZT {std::uint8_t Pad[0x610];void* SuccessSound;std::uint8_t Pad618[0x58];void* UnlockSound;};FIELD(Market_Faction_ZT,SuccessSound,0x610);FIELD(Market_Faction_ZT,UnlockSound,0x670);
struct Market_Offer_ZT {void* Item;float Cost;std::uint8_t Flag;std::uint8_t Padding[3];};FIELD(Market_Offer_ZT,Item,0);FIELD(Market_Offer_ZT,Cost,8);FIELD(Market_Offer_ZT,Flag,0xc);static_assert(sizeof(Market_Offer_ZT)==16);
struct Market_Weight_ZT {std::uint32_t Index;float Total;};FIELD(Market_Weight_ZT,Index,0);FIELD(Market_Weight_ZT,Total,4);
}
namespace leaf {
std::uint8_t Perform_Black_Market_Action_ZT(void* self,void* object,void* reference) {
 // signature from call site 14061a4c4: RCX action, RDX object/R8 reference
 // are untouched incoming arguments; AL tested.
 if(!Slot_ZT<bool(*)(void*,void*,void*)>(self,5)(self,object,reference))return 0;
 auto player=[&](void* p){return static_cast<Market_Player_ZT*>(::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),static_cast<Object_Player_ZT*>(p)->Player));};
 auto local=[](){return Current_Pointer_Field_4C(::players::Primary_Field<void>());};
 if(!Different_Main_Faction_PV(self,object,reference)){if(static_cast<Object_Player_ZT*>(object)->Player==local())Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),*audio::Audio_Constants_Field<void*,0x68>(),0,0,0);return 0;}
 game_stl::Vector<void*> items{nullptr,nullptr,nullptr};
 if(object)for(std::int32_t i=0;i<engine::resources::Black_Market_Items().ActiveCount;++i){void* item=engine::resources::Black_Market_Item_At(static_cast<void*>(&engine::resources::Black_Market_Items()),i);if(item){if(items.Last==items.End)Insert_Qword_SV(&items,items.Last,&item);else *items.Last++=item;}}
 std::uint8_t result=0;auto* buyer=player(object);
 if(buyer){
  game_stl::Vector<Market_Offer_ZT> offers{nullptr,nullptr,nullptr};Append_Production_Costs_TA(self,object,&items,&offers,reference);
  auto* action=static_cast<Market_Action_ZT*>(self);auto level=static_cast<std::uint32_t>(reimpl::original<std::int32_t(*)(void*)>(0x1402813c0)(buyer))-1;
  float delay=0;if(action->MinimumCount>0&&level<=4)delay=reimpl::original<float(*)(float,float)>(0x140532480)(action->Minimum[static_cast<std::int32_t>(level)],action->Maximum[static_cast<std::int32_t>(level)]);
  if(buyer==Current_Pointer(::players::Primary_Field<void>())&&buyer->Local)Open_Black_Market_VB(engine::ui::Command_Bar_At<void,0x140b27f60>(),&offers,static_cast<std::uint32_t>(reinterpret_cast<Object_Key_ZT*>(object)->Key),delay,reference);
  else if( ::players::Control_Source_Present<bool, void*>(buyer)==1){
   game_stl::Vector<Market_Weight_ZT> weights{nullptr,nullptr,nullptr};
   for(std::int32_t i=0;i<static_cast<std::int32_t>(offers.size());++i){const auto& offer=offers.First[i];if(offer.Cost<=buyer->Credits&&offer.Item&&offer.Cost>0){Market_Weight_ZT weight{static_cast<std::uint32_t>(i),(weights.Last==weights.First?0:weights.Last[-1].Total)+offer.Cost};if(weights.Last==weights.End)Insert_Qword_SU(&weights,weights.Last,&weight);else *weights.Last++=weight;}}
   if(weights.size()!=0){
    std::int32_t chosen=0;std::uint32_t last=static_cast<std::uint32_t>(weights.size()-1);
    if(weights.First[last].Total>0.0f){
     const float random=reimpl::original<float(*)(float,float)>(0x140532480)(0,weights.First[last].Total);
     std::uint32_t low=0,high=last,index=last;
     for(;;){auto middle=(high+low)>>1;float before=middle==0?0:weights.First[middle-1].Total;if(before<random){if(random<=weights.First[middle].Total)index=middle;else if(middle<last){low=middle+1;continue;}chosen=static_cast<std::int32_t>(weights.First[index].Index);break;}if(middle==0){chosen=static_cast<std::int32_t>(weights.First[0].Index);break;}high=middle-1;}
    }
    auto* offer=&offers.First[chosen];void* live=collision::Find_Object_By_Id((*engine::modes::Manager_Field<Mode_ZT*,0x38>())->Registry,static_cast<std::uint32_t>(reinterpret_cast<Object_Key_ZT*>(object)->Key));
    if(!live)Log_Warn_Message_Popup("Error - Cannot complete black market action because the buyer no longer exists!",0,0);
    else if(!(offer->Cost>player(live)->Credits)){
     Player_Add_Credits_NF(player(live),-offer->Cost,0);void* item=offer->Item;auto ownerId=static_cast<Object_Player_ZT*>(live)->Player;
     if(item){if(auto* owner=player(live)){Add_Unique_Registry_Object_CO(owner,item);if(ownerId==local()&&owner->Faction){void* sound=static_cast<Market_Faction_ZT*>(owner->Faction)->UnlockSound;if(sound)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0,0,0);}}}
     if(ownerId==local()){auto* owner=player(live);auto* faction=owner?static_cast<Market_Faction_ZT*>(owner->Faction):nullptr;if(faction->SuccessSound)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),faction->SuccessSound,0,0,0);}
     void* owner=player(live);if(owner==Current_Pointer(::players::Primary_Field<void>()))*engine::ui::Command_Bar_At<std::uint8_t,0x140b29088>()=0;
     Schedule_Hero_Respawn_ZI(live,reference,delay,1);reimpl::original<void(*)(void*)>(0x14048cf20)(live);result=1;
    }
   }
   if(weights.First)game_stl::Deallocate_Bytes(weights.First,weights.capacity()*8);
  }
  if(offers.First){for(auto* offer=offers.First;offer!=offers.Last;++offer){offer->Item=nullptr;offer->Cost=0;offer->Flag=0;}game_stl::Deallocate_Bytes(offers.First,offers.capacity()*16);}
 }
 if(items.First)game_stl::Deallocate_Bytes(items.First,items.capacity()*8);return result;
}
REIMPL_REPLACE(0x14061a4a0,leaf::Perform_Black_Market_Action_ZT);
}

namespace {
struct Entry_Position_Type_ZT {std::uint8_t Pad[0xf8];game_stl::String Name;};FIELD(Entry_Position_Type_ZT,Name,0xf8);
void Grow_Entry_Vector_ZT(DynamicVectorClass<void*>& v){
 const std::int32_t old=v.VectorMax;const std::int32_t extra=old/10<10?10:old/10;const auto capacity=old+extra;
 auto** data=static_cast<void**>(reimpl::original<void*(*)(std::size_t)>(0x140769c9c)(static_cast<std::size_t>(capacity)*8));
 if(v.Vector){for(std::int32_t i=0;i<old;++i)data[i]=v.Vector[i];game_stl::Game_Delete(v.Vector,0);}else v.ActiveCount=0;
 v.Vector=data;v.VectorMax=capacity;if(v.ActiveCount>capacity)v.ActiveCount=capacity;
}
}
namespace leaf {
void Arrange_Attacker_Entry_ZT(void* self){
 auto* list=&static_cast<Move_Pair_Lists_ZT*>(self)->Sources;if(list->ActiveCount<=0)return;
 foundation::OwnedTrivialVector<void*> sorted_owner;auto& sorted=*sorted_owner.Storage();
 for(std::int32_t i=0;i<list->ActiveCount;++i){void* object=list->Vector[i];if(!object||!static_cast<Ability_Object_ZT*>(object)->Model)continue;
  float speed=Get_Modified_Speed_RJ(static_cast<Raw_Object_Type_ZT*>(object)->Type,nullptr);std::int32_t at=0;
  for(;at<sorted.ActiveCount;++at){void* p=sorted.Vector[at];if(p&&speed>Get_Modified_Speed_RJ(static_cast<Raw_Object_Type_ZT*>(p)->Type,nullptr))break;}
  if(sorted.VectorMax<=sorted.ActiveCount)Grow_Entry_Vector_ZT(sorted);
  if(at<sorted.ActiveCount)Move_Qword_Range_JK(&sorted,at+1,at,static_cast<std::uint32_t>(sorted.ActiveCount-at));
  sorted.Vector[at]=object;++sorted.ActiveCount;
 }
 Vec3_ZT origin{0,0,0};auto* entries=static_cast<DynamicVectorClass<void*>*>(Filter_Objects_KX((*engine::modes::Manager_Field<Mode_ZT*,0x38>())->Registry,0x11,-1,-1,&origin.X,0,0x7fffffff,-1));
 const auto entryCount=entries->ActiveCount;
 if(entryCount>0){
  void* entry=nullptr;for(std::int64_t i=0;i<entryCount;++i){entry=entries->Vector[i];auto* type=static_cast<Entry_Position_Type_ZT*>(static_cast<Raw_Object_Type_ZT*>(entry)->Type);if(foundation::Compare_Case_Insensitive(type->Name.c_str(),"ATTACKER ENTRY POSITION")==0)break;}
  const Vec3_ZT base=static_cast<Object_ZT*>(entry)->Position;
  float yaw=static_cast<Object_ZT*>(entry)->Facing.Z+180.0f;while(yaw>=360.0f)yaw-=360.0f;
  Vec3_ZT facing{0,0,yaw},position=base;
  float radians=((0x1.921fb6p+1f)*(2.0f))/360.0f*yaw;
  const bool small=(std::bit_cast<std::uint32_t>(radians)&0x7f800000)<=0x1d000000;
  float cosine=small?1.0f:foundation::Cosine(radians);
  float sine=small?radians:foundation::Sine(radians);
  const Vec3_ZT departure_point{(cosine*10000.0f-sine*0.0f)+base.X,(sine*10000.0f+cosine*0.0f)+base.Y,base.Z+0.0f};
  for(std::int32_t i=0;i<sorted.ActiveCount;++i){void* object=sorted.Vector[i];
   // GameObjectClass slot 2 at 14053477e; signature from call site
   // 140534787: RCX locomotor, RDX vtable scratch, no other defined arguments.
   void* locomotor=Slot_ZT<void*(*)(void*,std::uint32_t)>(object,2)(object,1);Slot_ZT<void(*)(void*)>(locomotor,64)(locomotor);
   Vec3_ZT seed=base;Find_Free_Position_ZA((*engine::modes::Manager_Field<Mode_ZT*,0x38>())->Registry,&seed.X,&position.X,static_cast<Raw_Object_Type_ZT*>(object)->Type,2500.0f,yaw,nullptr);
   Set_Object_Position_Pair(object,&facing.X);Set_Position_Refresh(static_cast<GameObjectClass*>(object),&position.X,1);
  }
  Free_Dynamic_ZT(list);list->Vector=nullptr;list->VectorMax=0;list->ActiveCount=0;
  auto distance=[&](void* object){const auto& p=static_cast<Object_ZT*>(object)->Position;float x=departure_point.X-p.X,y=departure_point.Y-p.Y,z=departure_point.Z-p.Z;float length=Sqrt_ZT((x*x+y*y)+z*z);return static_cast<float>(foundation::Absolute(static_cast<double>(length)));};
  for(std::int32_t i=0;i<sorted.ActiveCount;++i){void* object=sorted.Vector[i];float length=distance(object);std::int32_t at=0;
   for(;at<list->ActiveCount;++at)if(length<distance(list->Vector[at]))break;
   const bool inserted=at<list->ActiveCount;
   if(list->VectorMax<=list->ActiveCount){auto n=list->VectorMax;auto extra=n/10<10?10:n/10;Resize_Pointer_Vector_BV(list,static_cast<std::uint32_t>(n+extra),0,1);}
   if(at<list->ActiveCount)Move_Qword_Range_JK(list,at+1,at,static_cast<std::uint32_t>(list->ActiveCount-at));list->Vector[at]=object;++list->ActiveCount;
   if(!inserted)if(void* model=static_cast<Ability_Object_ZT*>(object)->Model){bool enabled=Is_Unit_Ability_Enabled_VU(object,9,1)!=0;Set_Visibility_State_VS(model,enabled?1:0,1);Set_Particle_Transition_ZQ(model,0,0.1f,0.0f);}
  }
 }
 // sorted_owner releases only its borrowed-pointer array, including on unwind.
}
REIMPL_REPLACE(0x140534110,leaf::Arrange_Attacker_Entry_ZT);
}

namespace {
#pragma pack(push,1)
struct Damage_Object_ZT {
 std::uint8_t Pad0[0x50];
 std::int32_t Id;
 std::uint8_t Pad54[0x4];
 std::int32_t Player;
 float Health;
 std::uint8_t Pad60[0x18];
 Vec3_ZT Position;
 std::uint8_t Pad84[0x24];
 void* Movement;
 std::uint8_t Padb0[0x38];
 void* Projectile;
 void* Combat;
 std::uint8_t Padf8[0x8];
 void* AbilityData;
 std::uint8_t Pad108[0x8];
 void* Container;
 std::uint8_t Pad118[0x38];
 void* Redirect;
 std::uint8_t Pad158[0x18];
 void* Stealth;
 std::uint8_t Pad178[0x88];
 void* DamageMark;
 std::uint8_t Pad208[0x90];
 void* Type;
 std::uint8_t Pad2a0[0x10];
 void* Parent;
 void* Registry;
 std::uint8_t Pad2c0[0x10];
 DynamicVectorClass<void*>* Hardpoints;
 std::uint8_t Pad2d8[0x2c];
 std::int32_t LastDamageTick;
 std::uint8_t Pad308[0x2b];
 std::int8_t LocomotorIndex;
 std::uint8_t Pad334[0x6];
 std::int8_t ProjectileIndex;
 std::int8_t CombatIndex;
 std::uint8_t Pad33c[0x5];
 std::int8_t IonIndex;
 std::int8_t ShieldIndex;
 std::uint8_t Pad343[0x1];
 std::int8_t DamageBehaviorIndex;
 std::uint8_t Pad345[0x3];
 std::int8_t ContainerIndex;
 std::uint8_t Pad349[0x9];
 std::int8_t IndigenousIndex;
 std::uint8_t Pad353[0x9];
 std::int8_t DamageScaleIndex;
 std::uint8_t Pad35d[0x2];
 std::int8_t BurningIndex;
 std::uint8_t Pad360[0xb];
 std::int8_t SpecialShieldIndex;
 std::uint8_t Pad36c[0x4];
 std::int8_t AccumulatorIndex;
 std::uint8_t Pad371[0x2];
 std::int8_t RedirectIndex;
 std::int8_t EvadeIndex;
 std::uint8_t Pad375[0x8];
 std::int8_t DamageIndex;
 std::uint8_t Pad37e[0x22];
 std::uint8_t Flags;
 std::uint8_t Flags1;
 std::uint8_t Pad3a2[0x5];
 std::uint8_t Immune;
 std::uint8_t Pad3a8[0x248];
 void* LuckyAbility;
};
#pragma pack(pop)
FIELD(Damage_Object_ZT,Id,0x50);FIELD(Damage_Object_ZT,Player,0x58);FIELD(Damage_Object_ZT,Health,0x5c);FIELD(Damage_Object_ZT,Position,0x78);FIELD(Damage_Object_ZT,Movement,0xa8);FIELD(Damage_Object_ZT,Projectile,0xe8);FIELD(Damage_Object_ZT,Combat,0xf0);FIELD(Damage_Object_ZT,AbilityData,0x100);FIELD(Damage_Object_ZT,Container,0x110);FIELD(Damage_Object_ZT,Redirect,0x150);FIELD(Damage_Object_ZT,Stealth,0x170);FIELD(Damage_Object_ZT,DamageMark,0x200);FIELD(Damage_Object_ZT,Type,0x298);FIELD(Damage_Object_ZT,Parent,0x2b0);FIELD(Damage_Object_ZT,Registry,0x2b8);FIELD(Damage_Object_ZT,Hardpoints,0x2d0);FIELD(Damage_Object_ZT,LastDamageTick,0x304);FIELD(Damage_Object_ZT,LocomotorIndex,0x333);FIELD(Damage_Object_ZT,ProjectileIndex,0x33a);FIELD(Damage_Object_ZT,CombatIndex,0x33b);FIELD(Damage_Object_ZT,IonIndex,0x341);FIELD(Damage_Object_ZT,ShieldIndex,0x342);FIELD(Damage_Object_ZT,DamageBehaviorIndex,0x344);FIELD(Damage_Object_ZT,ContainerIndex,0x348);FIELD(Damage_Object_ZT,IndigenousIndex,0x352);FIELD(Damage_Object_ZT,DamageScaleIndex,0x35c);FIELD(Damage_Object_ZT,BurningIndex,0x35f);FIELD(Damage_Object_ZT,SpecialShieldIndex,0x36b);FIELD(Damage_Object_ZT,AccumulatorIndex,0x370);FIELD(Damage_Object_ZT,RedirectIndex,0x373);FIELD(Damage_Object_ZT,EvadeIndex,0x374);FIELD(Damage_Object_ZT,DamageIndex,0x37d);FIELD(Damage_Object_ZT,Flags,0x3a0);FIELD(Damage_Object_ZT,Flags1,0x3a1);FIELD(Damage_Object_ZT,Immune,0x3a7);FIELD(Damage_Object_ZT,LuckyAbility,0x5f0);
#pragma pack(push,1)
struct Damage_Type_ZT {
 std::uint8_t Pad0[0x47];
 std::uint8_t HurtsHull;
 std::uint8_t IonEffect;
 std::uint8_t Pad49[0x38];
 std::uint8_t Burns;
 std::uint8_t Pad82[0x1];
 std::uint8_t IgnoreCombat;
 std::uint8_t Pad84[0x18];
 std::uint8_t Distribute;
 std::uint8_t Weighted;
 std::uint8_t Pad9e[0x5];
 std::uint8_t Immune;
 std::uint8_t Pada4[0x4];
 std::uint8_t DiesWithHardpoints;
 std::uint8_t Pada9[0x28];
 std::uint8_t Ground;
 std::uint8_t Padd2[0x26];
 game_stl::String Name;
 std::uint8_t Pad118[0x2c0];
 game_stl::String HullTable;
 game_stl::String ShieldTable;
 std::uint8_t Pad418[0x20];
 std::int32_t HullFallback;
 std::int32_t ShieldFallback;
 std::uint8_t Pad440[0x88];
 float IonTime;
 std::uint8_t Pad4cc[0xe54];
 void* OwnerLowSound;
 std::uint8_t Pad1328[0x8];
 void* OwnerCriticalSound;
 std::uint8_t Pad1338[0x8];
 void* AttackerLowSound;
 std::uint8_t Pad1348[0x8];
 void* AttackerCriticalSound;
 std::uint8_t Pad1358[0x1058];
 float Special;
};
#pragma pack(pop)
FIELD(Damage_Type_ZT,HurtsHull,0x47);FIELD(Damage_Type_ZT,IonEffect,0x48);FIELD(Damage_Type_ZT,Burns,0x81);FIELD(Damage_Type_ZT,IgnoreCombat,0x83);FIELD(Damage_Type_ZT,Distribute,0x9c);FIELD(Damage_Type_ZT,Weighted,0x9d);FIELD(Damage_Type_ZT,Immune,0xa3);FIELD(Damage_Type_ZT,DiesWithHardpoints,0xa8);FIELD(Damage_Type_ZT,Ground,0xd1);FIELD(Damage_Type_ZT,Name,0xf8);FIELD(Damage_Type_ZT,HullTable,0x3d8);FIELD(Damage_Type_ZT,ShieldTable,0x3f8);FIELD(Damage_Type_ZT,HullFallback,0x438);FIELD(Damage_Type_ZT,ShieldFallback,0x43c);FIELD(Damage_Type_ZT,IonTime,0x4c8);FIELD(Damage_Type_ZT,OwnerLowSound,0x1320);FIELD(Damage_Type_ZT,OwnerCriticalSound,0x1330);FIELD(Damage_Type_ZT,AttackerLowSound,0x1340);FIELD(Damage_Type_ZT,AttackerCriticalSound,0x1350);FIELD(Damage_Type_ZT,Special,0x23b0);
#pragma pack(push,1)
struct Damage_Projectile_ZT {
 std::uint8_t Pad0[0x8];
 void* Target;
 std::int32_t Hardpoint;
 std::uint8_t Pad14[0x44];
 std::int32_t ShooterId;
 std::uint8_t Pad5c[0xc];
 std::int32_t DamageId;
};
#pragma pack(pop)
FIELD(Damage_Projectile_ZT,Target,0x8);FIELD(Damage_Projectile_ZT,Hardpoint,0x10);FIELD(Damage_Projectile_ZT,ShooterId,0x58);FIELD(Damage_Projectile_ZT,DamageId,0x68);
#pragma pack(push,1)
struct Damage_Movement_ZT {
 std::uint8_t Pad0[0x48];
 std::int32_t Kind;
 std::uint8_t Pad4c[0x1a4];
 void* Coordinator;
 std::uint8_t Pad1f8[0xbb];
 std::uint8_t Active;
};
#pragma pack(pop)
FIELD(Damage_Movement_ZT,Kind,0x48);FIELD(Damage_Movement_ZT,Coordinator,0x1f0);FIELD(Damage_Movement_ZT,Active,0x2b3);
#pragma pack(push,1)
struct Damage_Redirect_ZT {
 std::uint8_t Pad0[0x10];
 Damage_Object_ZT* Target;
};
#pragma pack(pop)
FIELD(Damage_Redirect_ZT,Target,0x10);
#pragma pack(push,1)
struct Damage_Mark_ZT {
 std::uint8_t Pad0[0x8];
 std::uint8_t State;
};
#pragma pack(pop)
FIELD(Damage_Mark_ZT,State,0x8);
#pragma pack(push,1)
struct Damage_Registry_ZT {
 std::uint8_t Pad0[0x20];
 void* First;
};
#pragma pack(pop)
FIELD(Damage_Registry_ZT,First,0x20);
#pragma pack(push,1)
struct Damage_Registry_Link_ZT {
 std::uint8_t Pad0[0x28];
 void* Second;
};
#pragma pack(pop)
FIELD(Damage_Registry_Link_ZT,Second,0x28);
#pragma pack(push,1)
struct Damage_Registry_Flag_ZT {
 std::uint8_t Pad0[0x20];
 std::uint8_t Protected;
};
#pragma pack(pop)
FIELD(Damage_Registry_Flag_ZT,Protected,0x20);
#pragma pack(push,1)
struct Damage_Combat_ZT {
 std::uint8_t Pad0[0xfc];
 float Shield;
};
#pragma pack(pop)
FIELD(Damage_Combat_ZT,Shield,0xfc);
#pragma pack(push,1)
struct Damage_Lucky_State_ZT {
 std::uint8_t Pad0[0x280];
 void* Target;
 std::int32_t Hardpoint;
 std::uint8_t Hit;
};
#pragma pack(pop)
FIELD(Damage_Lucky_State_ZT,Target,0x280);FIELD(Damage_Lucky_State_ZT,Hardpoint,0x288);FIELD(Damage_Lucky_State_ZT,Hit,0x28c);
#pragma pack(push,1)
struct Damage_Hardpoint_ZT {
 std::uint8_t Pad0[0x18];
 std::int32_t Index;
 std::uint8_t Pad1c[0x4];
 void* Type;
 float Health;
};
#pragma pack(pop)
FIELD(Damage_Hardpoint_ZT,Index,0x18);FIELD(Damage_Hardpoint_ZT,Type,0x20);FIELD(Damage_Hardpoint_ZT,Health,0x28);
#pragma pack(push,1)
struct Damage_Hardpoint_Type_ZT {
 game_stl::String Name;
 std::uint8_t Pad20[0x2d];
 std::uint8_t Vital;
 std::uint8_t Pad4e[0x52];
 game_stl::String TargetName;
};
#pragma pack(pop)
FIELD(Damage_Hardpoint_Type_ZT,Name,0x0);FIELD(Damage_Hardpoint_Type_ZT,Vital,0x4d);FIELD(Damage_Hardpoint_Type_ZT,TargetName,0xa0);
#pragma pack(push,1)
struct Damage_Mode_ZT {
 std::uint8_t Pad0[0x30];
 void* Session;
};
#pragma pack(pop)
FIELD(Damage_Mode_ZT,Session,0x30);
#pragma pack(push,1)
struct Damage_Player_ZT {
 std::uint8_t Pad0[0x28];
 game_stl::WString Name;
 std::uint8_t Pad48[0x20];
 void* Faction;
};
#pragma pack(pop)
FIELD(Damage_Player_ZT,Name,0x28);FIELD(Damage_Player_ZT,Faction,0x68);
#pragma pack(push,1)
struct Damage_Faction_ZT {
 std::uint8_t Pad0[0x20b8];
 float SpaceScale;
 std::uint8_t Pad20bc[0xdc];
 float LandScale;
};
#pragma pack(pop)
FIELD(Damage_Faction_ZT,SpaceScale,0x20b8);FIELD(Damage_Faction_ZT,LandScale,0x2198);

void* Damage_Interface_ZT(void* object,std::uint32_t key){
 // GameObjectClass slot 2, used throughout 1403a9e30: RCX object, EDX key.
 return Slot_ZT<void*(*)(void*,std::uint32_t)>(object,2)(object,key);
}
Damage_Type_ZT* Damage_Type_Of_ZT(void* p){return static_cast<Damage_Type_ZT*>(static_cast<Damage_Object_ZT*>(p)->Type);}
void Assign_Damage_Text_ZT(game_stl::String& text,const char* source){leaf::Assign_String_TA(&text,source,std::strlen(source));}
std::int32_t Damage_Mode_Kind_ZT(){void* mode=*engine::modes::Manager_Field<void*,0x38>();return mode?Slot_ZT<std::int32_t(*)(void*)>(mode,28)(mode):*engine::modes::Manager_Field<std::int32_t,0x1c>();}
void* Damage_Lookup_ZT(std::int32_t id){return collision::Find_Object_By_Id((*engine::modes::Manager_Field<Mode_ZT*,0x38>())->Registry,static_cast<std::uint32_t>(id));}
std::int32_t Damage_Group_ZT(std::uint32_t cause){
 game_stl::String text;
 // signature from call sites 1403aa9cd/aac7e: RCX table,RDX string out,R8D cause.
 void* table=foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Damage);Slot_ZT<void(*)(void*,void*,std::uint32_t)>(table,5)(table,&text,cause);
 auto result=leaf::crc32_bytes_Entry(text.c_str(),static_cast<std::uint32_t>(text.Size),0);game_stl::Tidy(&text);return static_cast<std::int32_t>(result);
}
}

namespace leaf {
void Take_Damage_ZT(void* self,std::uint32_t cause,float amount,void* source,const char* targetName,std::uint8_t* shieldHit,float* hullScale,std::uint8_t distributed,std::uint8_t raw,std::uint32_t variant,std::int32_t damageGroup,void* outputName,std::uint8_t explicitTarget,std::uint8_t* blocked){
 auto* object=static_cast<Damage_Object_ZT*>(self);auto type=[&](){return Damage_Type_Of_ZT(self);};
 // Follow the existing decisions without repeating any predicates or
 // resolving the shooter a second time. Only tracked ion launches log.
 auto route=[&](const char* step,float value){
  engine::application::Observe_Ion_Damage_Route(source,self,step,cause,value);
 };
 if(blocked)*blocked=0;
 if(type()->Special>0&&object->Movement&&static_cast<Damage_Movement_ZT*>(object->Movement)->Kind==0x16&&object->Type&&type()->Ground&&object->LocomotorIndex!=-1&&!static_cast<Damage_Movement_ZT*>(object->Movement)->Active){
  // First Get_Interface at 1403a9eda additionally preserves incoming XMM2
  // amount and R9 source. Slot 35 at 1403a9eea: RCX receiver, DL=1.
  void* locomotor=Slot_ZT<void*(*)(void*,std::uint32_t,float,void*)>(self,2)(self,1,amount,source);
  if(locomotor)Slot_ZT<void(*)(void*,std::uint8_t)>(locomotor,35)(locomotor,1);
 }
 if(object->Redirect){auto* target=static_cast<Damage_Redirect_ZT*>(object->Redirect)->Target;if(target&&!(target->Flags&0x42)){route("redirect",amount);Take_Damage_ZT(target,cause,amount,source,targetName,shieldHit,hullScale,distributed,raw,variant,0,nullptr,0,nullptr);return;}}
 const float initialFraction=Get_Speed_Fraction_RN(self);
 auto count=[](void* p){return collision::Interface_Member_Count(p);};
 auto child=[](void* p,std::int32_t i){return collision::Interface_Member_At(p,i);};
 bool shared=false;
 if(!distributed){
  if(type()->Distribute){if(object->Parent)if(void* container=Damage_Interface_ZT(object->Parent,0x16)){auto n=count(container);if(n>1){for(std::int32_t i=0;i<n;++i)if(void* unit=child(container,i))if(unit!=self&&!Damage_Type_Of_ZT(unit)->Distribute)Take_Damage_ZT(unit,cause,amount/static_cast<float>(n-1),source,targetName,shieldHit,hullScale,1,0,0xffffffff,0,nullptr,0,nullptr);shared=true;}}}
  else if(type()->Weighted&&object->Parent){if(void* container=Damage_Interface_ZT(object->Parent,0x16)){auto n=count(container);if(n>1){float total=Get_Modified_Speed_RJ(object->Type,self);float ratio=amount/total;route("weighted",amount);for(std::int32_t i=0;i<n;++i)if(void* unit=child(container,i)){float weight=Get_Modified_Speed_RJ(static_cast<Damage_Object_ZT*>(unit)->Type,unit);Take_Damage_ZT(unit,cause,weight*ratio,source,targetName,shieldHit,hullScale,1,0,0xffffffff,0,nullptr,0,nullptr);}return;}}}
 }
 if(shared){if(cause!=0){route("shared",amount);return;}}else if(cause!=0&&cause!=0xd&&object->DamageIndex!=-1){route("damage_index",amount);return;}
 if(type()->Immune||object->Immune){route("immune",amount);return;}
 auto* projectile=source?static_cast<Damage_Projectile_ZT*>(static_cast<Damage_Object_ZT*>(source)->Projectile):nullptr;
 if((object->Flags1&0x10)&&source&&(!projectile||projectile->Target==self))object->Flags1&=0xef;
 float damage=raw?amount:collision::Object_Behavior_Factor(self,7)*amount;
 bool timed=false;
 if(source){void* attacker=nullptr;if(projectile){if(projectile->ShooterId!=0x3fffff){attacker=Damage_Lookup_ZT(projectile->ShooterId);if(attacker){auto* a=static_cast<Damage_Object_ZT*>(attacker);if(a->Flags1&0x10)a->Flags1&=0xef;damage*=collision::Object_Behavior_Factor(attacker,8);timed=gameobject::Check_Type_Slots(static_cast<GameObjectClass*>(attacker),3)!=0;}}}
 else if(static_cast<Damage_Object_ZT*>(source)->Flags1&0x10){static_cast<Damage_Object_ZT*>(source)->Flags1&=0xef;damage*=collision::Object_Behavior_Factor(source,8);timed=gameobject::Check_Type_Slots(static_cast<GameObjectClass*>(source),3)!=0;}}
 auto tactical=[](){void* mode=*engine::modes::Manager_Field<void*,0x38>();return mode&&Slot_ZT<std::uint8_t(*)(void*)>(mode,30)(mode)==1;};
 // signature from call sites 1403aa2fc/aa407: RCX mode; other arguments volatile.
 if(object->Stealth&&tactical()&&::collision::Behavior_Has_Assigned_Object(object->Stealth))damage*=*engine::config::Game_Constants_Field<float,0x11844>();
 if(timed&&cause==1){const auto previous=object->LastDamageTick;const auto tick=*engine::simulation::Synchronizer_Field<std::int32_t,0x0>();std::int32_t elapsed=static_cast<std::int32_t>(static_cast<std::uint32_t>(tick)-static_cast<std::uint32_t>(previous));object->LastDamageTick=tick;if(previous==0)elapsed=999999;
  float seconds=static_cast<float>(elapsed)/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
  // rule 14 at 1403aa371: EDX tick consumed into object->LastDamageTick,
  // then XMM1 elapsed/rate computed; RCX curve, XMM0 result read.
  void* curve=engine::config::Game_Constants_Field<void,0x117f0>();
  const float factor=Slot_ZT<float(*)(void*,float)>(curve,2)(curve,seconds);
  if(projectile&&object->Player==0)
   engine::application::Observe_Ion_Damage_Timing(self,source,previous,tick,elapsed,seconds,factor,damage);
  damage*=factor;
 }
 if(object->DamageScaleIndex!=-1)damage*=*engine::config::Game_Constants_Field<float,0x11e30>();
 if(hullScale)*hullScale=1;
 if((cause>13||((0x2101u>>(cause&31))&1)==0)&&!gameobject::Damage_Enabled()){route("damage_disabled",damage);return;}
 if(object->Registry){void* first=static_cast<Damage_Registry_ZT*>(object->Registry)->First;if(first){void* second=static_cast<Damage_Registry_Link_ZT*>(first)->Second;if(second&&static_cast<Damage_Registry_Flag_ZT*>(second)->Protected){route("protected",damage);return;}}}
 if(object->Flags&0x20){route("flag20",damage);return;}
 if(tactical()){
  auto* mode=*engine::modes::Manager_Field<Damage_Mode_ZT*,0x38>();
  void* session=mode?mode->Session:nullptr;
  if(session && ::collision::Session_Has_Owner(session)){
   const auto kind=Damage_Mode_Kind_ZT();
   if((kind==1||kind==2)&&reimpl::original<std::uint8_t(*)(void*,std::int32_t)>(0x1403400c0)(session,object->Id)==1){
    auto* player=static_cast<Damage_Player_ZT*>(Find_Player_ZT(object->Player));
    auto* faction=player?static_cast<Damage_Faction_ZT*>(player->Faction):nullptr;
    if(faction)damage*=kind==2?faction->SpaceScale:faction->LandScale;
   }
  }
 }
 game_stl::String hardpointName;hardpointName.Pointer=nullptr;hardpointName.Size=0;hardpointName.Capacity=15;
 if(targetName)Assign_Damage_Text_ZT(hardpointName,targetName);
 if(!explicitTarget&&projectile){Damage_Hardpoint_ZT* point=nullptr;bool nearest=projectile->Target!=self||projectile->Hardpoint<0;
  if(!nearest){auto* points=object->Hardpoints;if(points&&projectile->Hardpoint<points->ActiveCount)point=static_cast<Damage_Hardpoint_ZT*>(points->Vector[projectile->Hardpoint]);}
  else if(source&&Damage_Mode_Kind_ZT()==1)point=static_cast<Damage_Hardpoint_ZT*>(Nearest_Hardpoint_CL(self,&static_cast<Damage_Object_ZT*>(source)->Position.X,0,0));
  if(point&&point->Type)Assign_Damage_Text_ZT(hardpointName,static_cast<Damage_Hardpoint_Type_ZT*>(point->Type)->TargetName.c_str());
 }
 if(shieldHit)*shieldHit=0;
 if(!(object->Health>0)||!(damage>0)){route("health_or_damage",damage);game_stl::Tidy(&hardpointName);return;}
 bool lucky=false;std::int32_t luckyPoint=-1;void* attacker=source;Damage_Type_ZT* projectileType=nullptr;
 if(source&&projectile&&projectile->ShooterId!=0x3fffff){void* shooter=Damage_Lookup_ZT(projectile->ShooterId);
  if(shooter){void* owner=static_cast<Damage_Object_ZT*>(shooter)->Parent;bool enabled=owner&&Is_Unit_Ability_Enabled_VU(owner,0x22,1)!=0;if(!enabled){enabled=Is_Unit_Ability_Enabled_VU(shooter,0x22,1)!=0;if(!owner)owner=shooter;}
   if(enabled){auto* ability=static_cast<Damage_Lucky_State_ZT*>(static_cast<Damage_Object_ZT*>(owner)->AbilityData);if(ability){auto* point=hardpointName.Size?static_cast<Damage_Hardpoint_ZT*>(leaf::Find_Item_By_Name_GJ(self,hardpointName.c_str())):nullptr;
    if(ability->Target&&(ability->Target==self||ability->Target==object->Parent)&&(ability->Hardpoint==-1||(point&&point->Index==ability->Hardpoint))){if(auto* current=static_cast<Damage_Lucky_State_ZT*>(static_cast<Damage_Object_ZT*>(owner)->AbilityData))current->Hit=1;
     Vec3_ZT zero{0,0,0};Perform_Ability_ZH(owner,0x22,0,&zero,-1,0x3fffff);
     auto findAbility=[&](){bool direct=engine::ability::Flag2a(engine::ability::Table_As<void>(),0x22)!=0;auto* o=static_cast<Damage_Object_ZT*>(owner);if(!direct&&o->ContainerIndex!=-1){if(!o->Container)return static_cast<void*>(nullptr);return Scan_Records_From_Index_Entry(Get_First_Node_Link(o->Container),0x22);}return o->LuckyAbility;};
     void* active=findAbility();
     if(active&&!raw){active=findAbility();damage*=::collision::Behavior_Factor(active,8);luckyPoint=ability->Hardpoint;lucky=true;}
    }
   }}
  }
 }
 if(projectile){attacker=collision::Find_Object_By_Id(object->Registry,static_cast<std::uint32_t>(projectile->ShooterId));projectileType=Damage_Type_Of_ZT(source);}
 if(!raw){
  const float scale=Object_Modifier_Scale_QT(self,attacker);
  static const bool trace=engine::development::Background()&&engine::development::Environment("EAW_FORK_WEAKEN_DAMAGE")=="1";
  if(trace&&attacker&&projectile&&object->Player==0)
   std::fprintf(stderr,"Fork weaken hit: frame=%d shooter=%u victim=%u base=%.6f scale=%.6f scaled=%.6f\n",
      Get_Registry_Value10(),unsigned(projectile->ShooterId),unsigned(object->Id),damage,scale,scale*damage);
  damage=scale*damage;
 }
 if(object->AbilityData){struct Filter_ZT {std::uint64_t VTable;std::uint8_t Filter[1];};static_assert(offsetof(Filter_ZT,Filter)==8);auto* filter=static_cast<Filter_ZT*>(object->AbilityData);if(reimpl::original<std::uint8_t(*)(void*,void*,void*,std::uint8_t)>(0x14037d160)(filter->Filter,source,attacker,explicitTarget)==1){damage=0;if(blocked)*blocked=1;}}
 float multiplier=1;float remaining=damage;
 const bool hasShield=object->ShieldIndex!=-1||object->SpecialShieldIndex!=-1||object->IonIndex!=-1;
 if(!raw){std::int32_t group=damageGroup;bool apply=false;
  if(projectile&&damage>0&&hasShield){if(!group)group=projectile->DamageId;apply=true;}
  else if(cause!=0&&!projectile&&damage>0&&hasShield){if(!group)group=Damage_Group_ZT(cause);apply=group!=0;}
  if(apply){multiplier=Find_Type_Pair_Multiplier_Override(self,reinterpret_cast<std::uintptr_t>(source),group,&type()->ShieldTable,type()->ShieldFallback);remaining=damage*multiplier;}
 }
 auto shield=[&](){return object->ShieldIndex==-1||!object->Combat?0.0f:static_cast<Damage_Combat_ZT*>(object->Combat)->Shield;};
 const float oldShield=shield(),oldHealth=object->Health;float hullDamage=remaining;
 if(cause!=0x16){
  if(object->SpecialShieldIndex!=-1&&remaining>0){void* behavior=Damage_Interface_ZT(self,0x39);if(behavior){float used=Apply_Shield_Damage_Effect_KM(behavior,self,cause,remaining,source,targetName);if(remaining<=used&&shieldHit)*shieldHit=1;remaining-=used;}}
  if(object->ShieldIndex!=-1&&remaining>0){void* behavior=Damage_Interface_ZT(self,0x10);float used=Apply_Shield_Damage_ZH(behavior,self,cause,remaining,source);if(remaining<=used&&shieldHit)*shieldHit=1;remaining-=used;}
  if(object->IonIndex!=-1&&remaining>0){void* behavior=Damage_Interface_ZT(self,0xf);float used=leaf::Absorb_Projectile_Energy_DH(behavior,self,cause,remaining,source);remaining-=used;
   if(used>0&&projectileType&&projectileType->IonEffect){if(object->Movement){Update_Scaled_Timer_Max(object->Movement,0,projectileType->IonTime);if(object->Movement)if(void* coordinator=static_cast<Damage_Movement_ZT*>(object->Movement)->Coordinator)Reset_State_If_Last_Item_Unready(coordinator);}Dispatch_Optional_Signal_UB(engine::signals::Get_Dispatcher(),static_cast<Animation_Object_ZT*>(self)->SignalMember,0x16,0);Set_Engine_Moving_Audio_BU(self,0);Set_Engine_Idle_Audio_XJ(self,0);}
  }
  hullDamage=multiplier>0?remaining/multiplier:damage;
 }
 if(!raw){bool apply=false;if(projectile&&hullDamage>0){if(!damageGroup)damageGroup=projectile->DamageId;apply=true;}
  else if(cause!=0&&cause!=0x13&&!projectile&&hullDamage>0){if(!damageGroup)damageGroup=Damage_Group_ZT(cause);apply=damageGroup!=0;}
  if(apply){float scale=Find_Type_Pair_Multiplier_Override(self,reinterpret_cast<std::uintptr_t>(source),damageGroup,&type()->HullTable,type()->HullFallback);hullDamage*=scale;if(hullScale)*hullScale=scale;}
 }
 if(projectileType&&!projectileType->HurtsHull)hullDamage=0;
 void* mark=object->DamageMark;if(!mark){reimpl::original<void(*)(void*)>(0x140390d90)(self);mark=object->DamageMark;}if(mark)static_cast<Damage_Mark_ZT*>(mark)->State=3;

 // Record which native branch ran. Keep only scalar evidence across a hardpoint's destruction.
 bool lastVital=false;
 int vitalIndex=-1;
 bool applyHull=true,observedHardpoint=false;float hardpointBefore=0,hardpointAfter=0;
 if(hardpointName.Size&&hullDamage>0){
  if(outputName&&outputName!=&hardpointName)Assign_String_TA(outputName,hardpointName.c_str(),hardpointName.Size);
  auto* point=static_cast<Damage_Hardpoint_ZT*>(leaf::Find_Item_By_Name_GJ(self,hardpointName.c_str()));
  if(!point&&lucky&&luckyPoint==-1&&object->Hardpoints&&object->Hardpoints->ActiveCount>0&&source){
   point=static_cast<Damage_Hardpoint_ZT*>(Nearest_Hardpoint_CL(self,&static_cast<Damage_Object_ZT*>(source)->Position.X,0,0));
   if(point&&point->Type){
    auto* pointType=static_cast<Damage_Hardpoint_Type_ZT*>(point->Type);
    Debug_Printf_RZ("GameObjectClass::Take_Damage -- Lucky shot was targeted at hull, but switched to hardpoint %s (%s)\012",pointType->Name.c_str(),pointType->TargetName.c_str());
    if(outputName)Assign_String_UA(outputName,&pointType->TargetName);
   }
  }
  if(point&&point->Type&&static_cast<Damage_Hardpoint_Type_ZT*>(point->Type)->Vital==1){applyHull=false;
   if(point->Health>0){vitalIndex=point->Index;hardpointBefore=point->Health;float health=Damage_Hard_Point_ZI(point,self,static_cast<std::int32_t>(cause),hullDamage);hardpointAfter=point->Health;observedHardpoint=true;
    if(!(health>0)&&type()->DiesWithHardpoints==1&&object->Hardpoints){
     auto* points=object->Hardpoints;const auto n=points->ActiveCount;bool any=false;void** data=points->Vector;
     for(std::int32_t i=0;i<n;++i){auto* p=static_cast<Damage_Hardpoint_ZT*>(data[i]);if(p&&p->Type&&static_cast<Damage_Hardpoint_Type_ZT*>(p->Type)->Vital==1&&p->Health>0){any=true;break;}}
     if(!any){object->Health=0;applyHull=true;lastVital=true;}
    }
   }
  }
 }
 if(type()->Burns&&cause==7&&!(object->Flags1&2)){
  object->Flags1|=2;
  auto attach=[&](const char* text,std::uint64_t size){game_stl::String name;game_stl::Construct_Empty(&name);Assign_String_TA(&name,text,size);void* behavior=Create_Named_Behavior_NL(&name);game_stl::Tidy(&name);Attach_Behavior_PU(self,behavior,0);};
  if(object->BurningIndex==-1){game_stl::String burning;burning.Size=7;burning.Capacity=15;std::memcpy(burning.Buffer,"BURNING",8);void* behavior=Create_Named_Behavior_NL(&burning);game_stl::Tidy(&burning);Attach_Behavior_PU(self,behavior,0);}
  if(object->IndigenousIndex==-1)attach("INDIGENOUS_UNIT",15);
  float maximum=Get_Modified_Speed_RJ(object->Type,self);Set_Object_Health_Clamped(self,maximum);
  if(object->Parent&&static_cast<Damage_Object_ZT*>(object->Parent)->ContainerIndex!=-1)if(void* container=Damage_Interface_ZT(object->Parent,0x16))reimpl::original<void(*)(void*,void*)>(0x1404058c0)(container,self);
  if(!type()->IgnoreCombat&&object->CombatIndex!=-1)if(void* combat=Damage_Interface_ZT(self,9)){
   // signature from call site 1403ab121: RCX combat, DL=1, R8 vtable scratch.
   Slot_ZT<void(*)(void*,std::uint8_t)>(combat,27)(combat,1);
  }
 }else if(applyHull){std::int32_t damageType=-1;if(projectile)damageType=leaf::Find_Int_Index(engine::config::Game_Constants_Field<void,0x0>(),projectile->DamageId);Damage_Object_ZI(self,static_cast<std::int32_t>(cause),hullDamage,source,attacker,damageType,static_cast<std::int32_t>(variant));}
 route("observed",damage);
 static const bool combatProbe=engine::development::Background()&&engine::development::Environment("EAW_FORK_COMBAT")=="1";
 if(combatProbe && source && (oldHealth>object->Health || hardpointBefore>hardpointAfter || oldShield>shield())){
  const auto* mode=*engine::modes::Manager_Field<Frame_ZT*,0x38>();
  const auto* src=static_cast<Damage_Object_ZT*>(source);
  if(mode)std::fprintf(stderr,"Combat impact: frame=%d attacker=%d owner=%d unit=%s hp=%.9g,%.9g shield=%.9g,%.9g hardpoint=%.9g,%.9g\n",
   mode->Value,int(src->Player),int(object->Player),type()->Name.c_str(),oldHealth,object->Health,oldShield,shield(),hardpointBefore,hardpointAfter);
 }
 // Keep the actual health write and its native projectile identity together.
 static const bool lureRestart=engine::development::Background()&&
  engine::development::Environment("EAW_FORK_ARENA_READER")=="1"&&
  engine::development::Environment("EAW_FORK_ABILITY_SUITE")=="1"&&
  engine::development::Environment("EAW_FORK_LURE_RESTART")=="1";
 if(lureRestart&&object->Player==0&&oldHealth!=object->Health&&!std::strcmp(type()->Name.c_str(),"A-WING")){
  const auto* mode=*engine::modes::Manager_Field<Frame_ZT*,0x38>();
  const auto* src=static_cast<Damage_Object_ZT*>(source);
  if(mode)std::fprintf(stderr,"Arena Lure hit: frame=%d id=%u source=%u owner=%d shooter=%u type=%s hp=%.9g,%.9g\n",
   mode->Value,unsigned(object->Id),src?unsigned(src->Id):0x3fffffu,src?int(src->Player):-1,
   projectile?unsigned(projectile->ShooterId):0x3fffffu,src&&src->Type?Damage_Type_Of_ZT(source)->Name.c_str():"none",
   oldHealth,object->Health);
 }
 if(engine::application::Tracking_Defend_Cruiser(self)){
  static const bool trace=[](){
   if(!engine::development::Background()||engine::development::Environment("EAW_FORK_ARENA_READER")!="1")return false;
   const auto profile=engine::development::Environment("EAW_FORK_ARENA_CONTROL");
   if(profile=="eaw")return engine::development::Environment("EAW_FORK_ARENA_IDLE")=="1";
   return profile=="inward"||profile=="close"||profile=="flank"||profile=="cross"||profile=="stagger"||profile=="turn"||profile=="station"||profile=="early-station"||profile=="station-east"||profile=="patrol-line";
  }();
  auto* mode=*engine::modes::Manager_Field<Frame_ZT*,0x38>();
  if(trace&&mode&&(observedHardpoint||oldHealth!=object->Health||oldShield!=shield())){
   const auto* src=static_cast<Damage_Object_ZT*>(source);
   std::fprintf(stderr,"Fork Defend impact: frame=%d id=%u source=%u owner=%d shooter=%u cause=%u vital=%d hp=%.9g,%.9g last=%u hull=%.9g,%.9g shield=%.9g,%.9g type=%s\n",
    mode->Value,unsigned(object->Id),src?unsigned(src->Id):0x3fffffu,src?int(src->Player):-1,
    projectile?unsigned(projectile->ShooterId):0x3fffffu,cause,vitalIndex,hardpointBefore,hardpointAfter,
    unsigned(lastVital),oldHealth,object->Health,oldShield,shield(),src&&src->Type?Damage_Type_Of_ZT(source)->Name.c_str():"none");
  }
 }
 engine::application::Observe_Space_Player_Damage(self,source,oldHealth,object->Health,oldShield,shield(),hardpointBefore,hardpointAfter,observedHardpoint);
 if(object->AccumulatorIndex!=-1){const float currentShield=shield();float applied=((oldShield+oldHealth)-object->Health)-currentShield;if(applied>0)Accumulate_Object_Time_RH(Damage_Interface_ZT(self,0x3e),applied,attacker);}
 if(attacker&&!(static_cast<Damage_Object_ZT*>(attacker)->Flags&0x40)){
  void* owner=object->DamageBehaviorIndex!=-1?self:object->Parent;
  if(owner&&static_cast<Damage_Object_ZT*>(owner)->DamageBehaviorIndex!=-1)Notify_Unit_Damaged_XA(Damage_Interface_ZT(owner,0x12),nullptr,attacker);
  owner=object->RedirectIndex!=-1?self:object->Parent;
  if(owner&&static_cast<Damage_Object_ZT*>(owner)->RedirectIndex!=-1)Redirect_Away_From_Attacker_ZH(Damage_Interface_ZT(owner,0x41),attacker);
  owner=object->EvadeIndex!=-1?self:object->Parent;
  if(owner&&static_cast<Damage_Object_ZT*>(owner)->EvadeIndex!=-1)Evade_Damage_Source_ZJ(Damage_Interface_ZT(owner,0x42),attacker);
 }
 float fraction=Get_Speed_Fraction_RN(self);
 if(fraction>0&&fraction<initialFraction){void* soundSource=source;
  if(source&&static_cast<Damage_Object_ZT*>(source)->ProjectileIndex!=-1){auto* shot=static_cast<Damage_Projectile_ZT*>(static_cast<Damage_Object_ZT*>(source)->Projectile);soundSource=shot&&shot->ShooterId!=0x3fffff?Damage_Lookup_ZT(shot->ShooterId):nullptr;}
  const float critical=*engine::config::Game_Constants_Field<float,0x11b3c>(),low=*engine::config::Game_Constants_Field<float,0x11b38>();auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>());void* sound=nullptr;
  if(!(initialFraction<=critical)&&!(critical<fraction)){if(object->Player==player)sound=type()->OwnerCriticalSound;else if(soundSource&&static_cast<Damage_Object_ZT*>(soundSource)->Player==player)sound=Damage_Type_Of_ZT(soundSource)->AttackerCriticalSound;}
  else if(!(initialFraction<=low)&&!(low<fraction)){if(object->Player==player)sound=type()->OwnerLowSound;else if(soundSource&&static_cast<Damage_Object_ZT*>(soundSource)->Player==player)sound=Damage_Type_Of_ZT(soundSource)->AttackerLowSound;}
  if(sound)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0,0,0);
 }
 if(object->Health<0){
  void* sourcePlayer=source?Find_Player_ZT(static_cast<Damage_Object_ZT*>(source)->Player):nullptr;void* attackerPlayer=attacker?Find_Player_ZT(static_cast<Damage_Object_ZT*>(attacker)->Player):nullptr;void* owner=Find_Player_ZT(object->Player);
  auto playerName=[](void* player)->const wchar_t*{return player?static_cast<Damage_Player_ZT*>(player)->Name.c_str():L"<none>";};
  Debug_Printf_RZ("!!! %s(ID: %d, Owner: %S) Health == %f after taking damage !!!\012",type()->Name.c_str(),object->Id,playerName(owner),static_cast<double>(object->Health));
  const auto sourceId=source?static_cast<Damage_Object_ZT*>(source)->Id:0x3fffff;const char* sourceType=source?Damage_Type_Of_ZT(source)->Name.c_str():"<none>";
  Debug_Printf_RZ("--- Function call was: Take_Damage(%d, %f, %s(ID: %d, Owner: %S), %s, 0x%08X, 0x%08X, %s)\012",cause,static_cast<double>(amount),sourceType,sourceId,playerName(sourcePlayer),targetName?targetName:"<none>",shieldHit,hullScale,distributed ? "true" : "false");
  Debug_Printf_RZ("--- Attacker Object was %s(ID: %d, Owner: %S)\012",attacker?Damage_Type_Of_ZT(attacker)->Name.c_str():"<none>",attacker?static_cast<Damage_Object_ZT*>(attacker)->Id:0x3fffff,playerName(attackerPlayer));
 }
 game_stl::Tidy(&hardpointName);
}
REIMPL_REPLACE(0x1403a9e30,leaf::Take_Damage_ZT);
}
