#include <vector>
#include "game/application/development_session.hpp"
#include "game/application/battle_scoring_trace.hpp"
#include "game/application/tactical_controls.hpp"
#include "game/gameobject/behavior_data.hpp"
#include "game/leaf/leaf_gb/leaf_api_gb.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/foundation/formation_member_count.hpp"
#include "game/leaf/leaf_s/leaf_api_s.hpp"
#include "game/players/control_source_query.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/gameobject/batch_operation.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/ai/contrast_settings.hpp"
#include "game/ai/plan_manager.hpp"
#include "game/ai/goal_manager.hpp"
#include "game/foundation/bitfield_enums.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/lua/script/named_pool.hpp"
#include "game/lua/script/target_recovery.hpp"
#include "game/lua/script/callback_names.hpp"
#include "game/camera/motion_runtime.hpp"
#include <algorithm>
#include "game/events/fleet_runtime.hpp"
#include "game/audio/speech_database.hpp"
#include "game/config/game_constants.hpp"
#include "game/simulation/random_state.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/foundation/tokenization.hpp"
#include "game/foundation/string_case.hpp"
#include "game/localization/database.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_zw/leaf_api_zw.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_zm/leaf_api_zm.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_wq/leaf_api_wq.hpp"
#include "game/leaf/leaf_zq/leaf_api_zq.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include <cstddef>
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/collision/collision_common.hpp"
#include "game/core/debug.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/leaf/leaf_zh/leaf_api_zh.hpp"
#include "game/leaf/leaf_zl/leaf_api_zl.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/leaf/leaf_o/leaf_api_o.hpp"
#include <bit>
#include <cmath>
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_vy/leaf_api_vy.hpp"
#include "game/leaf/leaf_v/leaf_api_v.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_yd/leaf_api_yd.hpp"
#include "game/leaf/leaf_yb/leaf_api_yb.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
#include "game/leaf/leaf_rs/leaf_api_rs.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include <cwchar>
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_we/leaf_api_we.hpp"
#include "game/leaf/leaf_xl/leaf_api_xl.hpp"
#include "game/leaf/leaf_yl/leaf_api_yl.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_wj/leaf_api_wj.hpp"
#include "game/leaf/leaf_zj/leaf_api_zj.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_xn/leaf_api_xn.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include <cstring>
#include "game/leaf/leaf_nc/leaf_api_nc.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_xb/leaf_api_xb.hpp"
#include "game/leaf/leaf_xc/leaf_api_xc.hpp"
#include "game/leaf/leaf_yq/leaf_api_yq.hpp"
#include "game/leaf/leaf_yw/leaf_api_yw.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_cm/leaf_api_cm.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_ns/leaf_api_ns.hpp"
#include "game/leaf/leaf_bf/leaf_api_bf.hpp"
#include "game/leaf/leaf_xv/leaf_api_xv.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_fy/leaf_api_fy.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"

namespace {
// HardPointClass: byte written at 0x140387d10, consumed by 0x140384d00.
struct Hardpoint_ZW { std::uint8_t Padding[0x6e]; std::uint8_t Disabled; };
static_assert(offsetof(Hardpoint_ZW, Disabled) == 0x6e);
// Selection controller, original class name unknown. Both position triples
// use the 0x5d5e0b6b sentinel; its current group is at +0xe8.
struct Selection_ZW {
    std::uint8_t Padding[0xe8]; void* Group;
    std::uint8_t PaddingF0[0x24]; float First[3]; float Second[3];
};
static_assert(offsetof(Selection_ZW, Group) == 0xe8);
static_assert(offsetof(Selection_ZW, First) == 0x114);
static_assert(offsetof(Selection_ZW, Second) == 0x120);
bool Sentinel_ZW(const float* position) {
    return position[0] == 1.0e18f && position[1] == 1.0e18f && position[2] == 1.0e18f;
}
// Command-mode owner: fields from 0x1400370d0. The packed reset at +0xe6
// spans four individual mode bytes, and is intentionally kept as a dword.
#pragma pack(push, 1)
struct Command_ZW {
    void* Primary; void* Secondary; std::uint8_t Padding10[0xd6];
    std::uint32_t ModeBytes; std::uint8_t PaddingEA[3]; std::uint8_t Pending;
    std::uint16_t Flags; std::uint32_t State; std::uint8_t PaddingF4[8];
    std::uint8_t Enabled; std::uint8_t PaddingFD[0x13]; std::uint16_t SelectionFlags;
    std::uint8_t Padding112[2]; std::uint32_t SelectionState;
    std::uint8_t Padding118[0x778]; void* Object;
};
#pragma pack(pop)
static_assert(offsetof(Command_ZW, Primary) == 0);
static_assert(offsetof(Command_ZW, Secondary) == 8);
static_assert(offsetof(Command_ZW, ModeBytes) == 0xe6);
static_assert(offsetof(Command_ZW, Pending) == 0xed);
static_assert(offsetof(Command_ZW, Flags) == 0xee);
static_assert(offsetof(Command_ZW, State) == 0xf0);
static_assert(offsetof(Command_ZW, Enabled) == 0xfc);
static_assert(offsetof(Command_ZW, SelectionFlags) == 0x110);
static_assert(offsetof(Command_ZW, SelectionState) == 0x114);
static_assert(offsetof(Command_ZW, Object) == 0x890);
}
namespace leaf {
void Set_Hardpoint_Disabled_ZW(void* self, std::uint8_t disabled) {
    static_cast<Hardpoint_ZW*>(self)->Disabled = disabled;
    Update_Hardpoint_Effects_ZM(self, disabled ^ 1, 0);
}
REIMPL_REPLACE(0x140387d10, leaf::Set_Hardpoint_Disabled_ZW);

void Preview_Selection_Placement_ZW(void* self, std::uint64_t key, const float* screen) {
    Update_Selection_Position_UT(self, screen, 0, reinterpret_cast<void*>(key));
    auto* selection = static_cast<Selection_ZW*>(self);
    if (Sentinel_ZW(selection->Second) || Sentinel_ZW(selection->First)) return;
    void* group = Get_Key_Vector_UB(self, key);
    if (group != selection->Group) { Finish_Pending_Group_CA(self); return; }
    void* manager = *engine::modes::Manager_Field<void*,0x38>();
    // Signature from call site 0x1403bebea: RCX is defined; EAX is compared.
    const auto mode = (*static_cast<std::int32_t(***)(void*)>(manager))[28](manager);
    if (mode == 1) Apply_Formation_ZQ(self, group, 0, 0, 1, 1, 1);
    else Place_Objects_On_Grid_WQ(self, group, 0, 0, 1, 1, 1);
}
REIMPL_REPLACE(0x1403beb30, leaf::Preview_Selection_Placement_ZW);

// Finish_Pending_Group_CA returns void. The callers 0x140030fc0 and
// 0x1402f6c30 ignore RAX, so the final tail call is void (rule 7).
void Commit_Selection_Placement_ZW(void* self, std::uint64_t key, const float* screen) {
    Update_Selection_Position_UT(self, screen, 0, reinterpret_cast<void*>(key));
    auto* selection = static_cast<Selection_ZW*>(self);
    if (!Sentinel_ZW(selection->Second) && !Sentinel_ZW(selection->First)) {
        void* group = Get_Key_Vector_UB(self, key);
        bool placed = false;
        if (group == selection->Group) {
            void* manager = *engine::modes::Manager_Field<void*,0x38>();
            // Signature from call site 0x1403becdc: RDX only holds the
            // vtable; RCX is the sole argument and EAX supplies the mode.
            const auto mode = (*static_cast<std::int32_t(***)(void*)>(manager))[28](manager);
            placed = mode == 1 ? Apply_Formation_ZQ(self, group, 0, 1, 1, 1, 1) != 0
                               : Place_Objects_On_Grid_WQ(self, group, 0, 1, 1, 1, 1) != 0;
        }
        if (!placed) Finish_Pending_Group_CA(self);
        Clear_Setup_Attachments_PN(self);
        for (auto& value : selection->Second) value = 1.0e18f;
        for (auto& value : selection->First) value = 1.0e18f;
    }
    Finish_Pending_Group_CA(self);
}
REIMPL_REPLACE(0x1403bec30, leaf::Commit_Selection_Placement_ZW);

void Reset_Command_Mode_ZW(void* self) {
    auto* command = static_cast<Command_ZW*>(self);
    command->ModeBytes = 0; command->State = 0; command->SelectionFlags = 0;
    command->SelectionState = 0; command->Enabled = 0; command->Flags = 0;
    Clear_Command_Mode_Flags_PG(self);
    void* manager = *engine::modes::Manager_Field<void*,0x38>();
    if (manager) {
        // Signatures from call sites 0x140037120 / 0x140037134: only RCX
        // defined, AL tested / RAX passed to the byte-reset helper.
        if ((*static_cast<std::uint8_t(***)(void*)>(manager))[30](manager) == 1) {
            manager = *engine::modes::Manager_Field<void*,0x38>();
            void* controller = (*static_cast<void*(***)(void*)>(manager))[61](manager);
            tiny::Store_Byte_Field<0x10c,0>(controller);
        }
    }
    command->Pending = 0; command->SelectionFlags = 0; command->SelectionState = 0;
    if (command->Object) { Destroy_Object_ZI(command->Object, 1); command->Object = nullptr; }
    Flush_Resource_References_PB(self);
    command->Flags = 0; command->State = 0;
    // Scalar deleting destructor slots, RCX object and EDX=1 at
    // 0x140037195 / 0x1400371ab, pointer return discarded.
    if (command->Primary) {
        (*static_cast<void*(***)(void*, std::uint32_t)>(command->Primary))[0](command->Primary, 1);
        command->Primary = nullptr;
    }
    if (command->Secondary) {
        (*static_cast<void*(***)(void*, std::uint32_t)>(command->Secondary))[0](command->Secondary, 1);
        command->Secondary = nullptr;
    }
}
REIMPL_REPLACE(0x1400370d0, leaf::Reset_Command_Mode_ZW);
}

namespace {
#define ZW_FIELD(T,F,O) static_assert(offsetof(T,F)==O)
// ReferenceListClass node: member points at GameObjectClass's +0x18 base.
struct Reference_Node_ZW { Reference_Node_ZW* Previous; Reference_Node_ZW* Next; void* Unused; void* Member; };
ZW_FIELD(Reference_Node_ZW,Next,8); ZW_FIELD(Reference_Node_ZW,Member,0x18);
GameObjectClass* Reference_Object_ZW(Reference_Node_ZW* node) {
    return node->Member ? reinterpret_cast<GameObjectClass*>(static_cast<std::uint8_t*>(node->Member)-0x18) : nullptr;
}
// Retreat coordinators: list cache is updated by index, not merely traversed.
struct Retreat_ZW { std::uint8_t Pad[0x18]; std::int32_t State,Player; };
ZW_FIELD(Retreat_ZW,State,0x18); ZW_FIELD(Retreat_ZW,Player,0x1c);
struct Cached_List_ZW {
    std::uint8_t Pad[0x10]; Reference_Node_ZW* First; std::uint8_t Pad18[0x18];
    std::int32_t Count; std::uint32_t Unused; std::int32_t Index; std::uint32_t Unused3c; Reference_Node_ZW* Current;
};
ZW_FIELD(Cached_List_ZW,First,0x10); ZW_FIELD(Cached_List_ZW,Count,0x30);
ZW_FIELD(Cached_List_ZW,Index,0x38); ZW_FIELD(Cached_List_ZW,Current,0x40);
Reference_Node_ZW* Cached_Node_ZW(Cached_List_ZW* list, std::int32_t index) {
    if(index == list->Index+1) { ++list->Index; list->Current=list->Current->Next; }
    else if(index != list->Index) {
        list->Current=list->First; list->Index=0;
        while(list->Index < index) { list->Current=list->Current->Next; ++list->Index; }
    }
    return list->Current;
}
struct Type_Name_ZW { std::uint8_t Pad[0xf8]; game_stl::String Name; };
ZW_FIELD(Type_Name_ZW,Name,0xf8);
const char* Object_Name_ZW(GameObjectClass* object) { return static_cast<Type_Name_ZW*>(object->Type)->Name.c_str(); }
struct Mode_Objects_ZW { std::uint8_t Pad[0x18]; void* Registry; };
ZW_FIELD(Mode_Objects_ZW,Registry,0x18);
void* Registry_ZW() { return reinterpret_cast<Mode_Objects_ZW*>(game::Active_Game_Mode())->Registry; }
// GameObjectClass interface indices, named from call-site interface IDs.
struct Object_Indices_ZW {
    std::uint8_t Pad0[0x336];
    std::int8_t Fleet;
    std::int8_t Transport;
    std::uint8_t Pad338[0x9];
    std::int8_t Budget;
    std::int8_t Combat;
    std::uint8_t Pad343[0x5];
    std::int8_t Team;
    std::uint8_t Pad349[0x2];
    std::int8_t Resume;
    std::uint8_t Pad34c[0x11];
    std::int8_t Persist;
    std::uint8_t Pad35e[0x11];
    std::int8_t Capture;
    std::uint8_t Pad370[0x7];
    std::int8_t Shield;
    std::uint8_t Pad378[0x9];
    std::int8_t Garrison;
    std::int8_t Container;
    std::uint8_t Pad383[0x5];
    std::int8_t Alternate;
};
ZW_FIELD(Object_Indices_ZW,Fleet,0x336);
ZW_FIELD(Object_Indices_ZW,Transport,0x337);
ZW_FIELD(Object_Indices_ZW,Budget,0x341);
ZW_FIELD(Object_Indices_ZW,Combat,0x342);
ZW_FIELD(Object_Indices_ZW,Team,0x348);
ZW_FIELD(Object_Indices_ZW,Resume,0x34b);
ZW_FIELD(Object_Indices_ZW,Persist,0x35d);
ZW_FIELD(Object_Indices_ZW,Capture,0x36f);
ZW_FIELD(Object_Indices_ZW,Shield,0x377);
ZW_FIELD(Object_Indices_ZW,Garrison,0x381);
ZW_FIELD(Object_Indices_ZW,Container,0x382);
ZW_FIELD(Object_Indices_ZW,Alternate,0x388);
void* Object_Interface_ZW(GameObjectClass* object,std::int32_t kind) {
    // GameObjectClass IRootClass slot 2, implementation 0x14038eec0;
    // signature also fixed at call sites 0x1405492b4 / 0x14062b384.
    return (*reinterpret_cast<void*(***)(void*,std::int32_t)>(object))[2](object,kind);
}
// DestinationClass, 0x68 bytes, from the complete stack records in
// 0x1403b0161..0x1403b01c8 and 0x14062b414..0x14062b48d.
struct Position_ZW { float X,Y,Z; };
struct Order_ZW {
    Position_ZW Position,Facing,Offset; std::int32_t Kind; void* Target; void* Auxiliary;
    std::uint32_t Value; Position_ZW Direction; std::uint32_t Flags,Mask,Unknown50;
    float Weight; std::uint32_t Unknown58; std::uint8_t Options[8]; std::uint32_t Padding;
};
ZW_FIELD(Order_ZW,Position,0); ZW_FIELD(Order_ZW,Facing,0xc); ZW_FIELD(Order_ZW,Offset,0x18);
ZW_FIELD(Order_ZW,Kind,0x24); ZW_FIELD(Order_ZW,Target,0x28); ZW_FIELD(Order_ZW,Auxiliary,0x30);
ZW_FIELD(Order_ZW,Value,0x38); ZW_FIELD(Order_ZW,Direction,0x3c); ZW_FIELD(Order_ZW,Flags,0x48);
ZW_FIELD(Order_ZW,Mask,0x4c); ZW_FIELD(Order_ZW,Unknown50,0x50); ZW_FIELD(Order_ZW,Weight,0x54);
ZW_FIELD(Order_ZW,Unknown58,0x58); ZW_FIELD(Order_ZW,Options,0x5c); static_assert(sizeof(Order_ZW)==0x68);
Order_ZW Default_Order_ZW() {
    Order_ZW order;
    const float sentinel=std::bit_cast<float>(0x5d5e0b6bu);
    order.Position={0,0,0}; order.Facing={0,0,0}; order.Offset={sentinel,sentinel,sentinel};
    order.Kind=1; order.Target=nullptr; order.Auxiliary=nullptr; order.Value=0;
    order.Direction={0,0,0}; order.Flags=0; order.Mask=0x3f; order.Unknown50=0;
    order.Weight=sentinel; order.Unknown58=0;
    for(auto& option:order.Options) option=0;
    order.Options[4]=1; order.Options[7]=1;
    return order;
}
void Add_Moving_Object_ZW(void* coordinator,GameObjectClass* object) {
    // MovementCoordinatorClass slot 3, declared by game_interfaces.hpp;
    // 0x1403b0102 and 0x14062b359 set RCX, RDX and R8D=0.
    reinterpret_cast<game::MovementCoordinatorClass*>(coordinator)->VTable->Add_Object(
        reinterpret_cast<game::MovementCoordinatorClass*>(coordinator),object,false);
}
struct Movement_Event_ZW { std::uint8_t Pad[0x24]; std::int32_t Group; std::uint8_t Pad28[0x20]; std::uint32_t Target,Part; };
ZW_FIELD(Movement_Event_ZW,Group,0x24); ZW_FIELD(Movement_Event_ZW,Target,0x48); ZW_FIELD(Movement_Event_ZW,Part,0x4c);
struct Embedded_List_ZW { std::uint8_t Pad[8]; Reference_Node_ZW Head; };
ZW_FIELD(Embedded_List_ZW,Head,8);
struct Coordinator_Items_ZW { std::uint8_t Pad[0x28]; game_stl::Vector<void*> Objects; };
ZW_FIELD(Coordinator_Items_ZW,Objects,0x28);
struct Shield_Type_ZW { std::uint8_t Pad[0xdd8]; float Rate; };
ZW_FIELD(Shield_Type_ZW,Rate,0xdd8);
struct Shield_Data_ZW { std::uint8_t Pad[0xf8]; float Energy,Amount; std::uint8_t Pad100[0x31]; std::uint8_t Disabled; };
ZW_FIELD(Shield_Data_ZW,Energy,0xf8); ZW_FIELD(Shield_Data_ZW,Amount,0xfc); ZW_FIELD(Shield_Data_ZW,Disabled,0x131);
}
namespace leaf {
void Cleanup_Space_Retreat_ZW(void* raw) {
    auto* self=static_cast<Retreat_ZW*>(raw);
    if(self->Player==-1 || self->State!=3) return;
    auto* list=static_cast<Cached_List_ZW*>(Record72_At_Index_Entry(Registry_ZW(),self->Player));
    for(std::int32_t i=0;i<list->Count;++i) {
        auto* object=Reference_Object_ZW(Cached_Node_ZW(list,i)); if(!object) continue;
        if(::collision::Session_Contains_Object(self,object))
            Debug_Printf("SpaceRetreatCoordinatorClass: Post-retreat - preserving RETREATED player object %s\012",Object_Name_ZW(object));
        else if(reinterpret_cast<Object_Indices_ZW*>(object)->Fleet!=-1)
            Debug_Printf("SpaceRetreatCoordinatorClass: Post-retreat - preserving non-retreated FLEET player object %s\012",Object_Name_ZW(object));
        else {
            auto* parent=object->Unknown2B0;
            while(parent && !parent->FlagshipData) parent=parent->Unknown2B0;
            if(parent && ::collision::Session_Contains_Object(self,parent))
                Debug_Printf("SpaceRetreatCoordinatorClass: Post-retreat - preserving object contained within a RETREATED FLAGSHIP %s\012",Object_Name_ZW(object));
            else {
                Debug_Printf("SpaceRetreatCoordinatorClass: Post-retreat - destroying remaining player object %s\012",Object_Name_ZW(object));
                Destroy_Object_ZI(object,0);
            }
        }
    }
}
REIMPL_REPLACE(0x1405335f0,leaf::Cleanup_Space_Retreat_ZW);

void Apply_Shield_Regeneration_ZW(void* self,void* raw) {
    auto* object=static_cast<GameObjectClass*>(raw); if(!object || !object->Type) return;
    auto* data=reinterpret_cast<Shield_Data_ZW*>(object->TacticalCombatantData);
    if(!data || data->Disabled==1) return;
    if(reinterpret_cast<Object_Indices_ZW*>(object)->Shield!=-1) {
        void* behavior=Object_Interface_ZW(object,0x45);
        if(behavior && tiny::Dword_Field_Equals<0x3c,0>(behavior)) return;
    }
    const float previous=data->Amount;
    const float rate=static_cast<Shield_Type_ZW*>(object->Type)->Rate;
    const float factor=collision::Object_Behavior_Factor(object,2);
    float addition=rate*factor;
    const auto eligible=gameobject::Count_Eligible_Hard_Points_Of_Kind(object,1);
    const auto total=gameobject::Count_Hard_Points_Of_Kind(object,1);
    if(total>0) addition*=static_cast<float>(eligible)/static_cast<float>(total);
    const float requested=addition+previous;
    const float maximum=Modified_Player_Value_RH(object->Type,object);
    // MINSS chooses its second operand for unordered comparisons.
    float amount=0.0f>requested ? 0.0f : (maximum<requested ? maximum:requested);
    if(Ratio_108_Below_Limit(data)) {
        const float cap=*engine::config::Game_Constants_Field<float,0x1183c>();
        amount=cap<amount ? cap:amount;
    }
    const float difference=amount-previous;
    const bool watch=engine::application::Tracking_Defend_Cruiser(object);
    const float energy=watch?data->Energy:0.f;
    auto trace=[&](){
        if(watch)engine::application::Observe_Defend_Refresh(object,self,rate,factor,eligible,total,
                                                           maximum,amount,previous,data->Amount,energy);
    };
    if(!(difference>0.0f) || reinterpret_cast<Object_Indices_ZW*>(object)->Budget==-1) {
        Set_Shield_Amount_ZH(self,object,amount);
        if(difference<0.0f)
            engine::application::Observe_Ion_Shield_Refresh(object,rate,factor,addition,previous,data->Amount);
        trace();
        return;
    }
    void* behavior=Object_Interface_ZW(object,0xf);
    if(behavior && leaf::Consume_Shield_Regeneration_Energy_GB(reinterpret_cast<std::uintptr_t>(behavior),object,difference)) {
        Set_Shield_Amount_ZH(self,object,amount);
        Debug_Printf("%s Shield Pool = %.2f (%+.2f)\012",Object_Name_ZW(object),static_cast<double>(amount),static_cast<double>(difference));
    }
    trace();
}
REIMPL_REPLACE(0x140549250,leaf::Apply_Shield_Regeneration_ZW);

void Move_Group_To_Target_ZW(void* raw) {
    auto* event=static_cast<Movement_Event_ZW*>(raw);
    auto* list=reinterpret_cast<Embedded_List_ZW*>(leaf_c::Entry72_At(static_cast<leaf_c::Entry72Owner*>(Registry_ZW()),event->Group));
    void* system=game::Active_Game_Mode()->Get_Movement_Coordinator_System();
    void* coordinator=system ? Create_Movement_Coordinator_UA(system):nullptr;
    for(auto* node=list->Head.Next;node!=&list->Head;node=node->Next) {
        auto* object=Reference_Object_ZW(node); Prepare_Movement_ZL(object);
        if(coordinator && Can_Move_Object_PU(system,object)) {
            Remove_Object_From_Coordinators_NM(system,object); Add_Moving_Object_ZW(coordinator,object);
        }
    }
    if(coordinator) {
        auto* target=static_cast<GameObjectClass*>(collision::Find_Object_By_Id(Registry_ZW(),event->Target));
        void* part=nullptr;
        if(target && event->Part) part=Find_Listed_Entry_By_Id(target,static_cast<std::int32_t>(event->Part));
        Order_ZW order=Default_Order_ZW(); order.Kind=3; order.Value=2;
        // Original unconditionally dereferences target here, including null.
        order.Target=target->Unknown2B0 ? target->Unknown2B0:target; order.Auxiliary=part;
        Set_Movement_Destination_ZL(coordinator,&order);
    }
}
REIMPL_REPLACE(0x1403b0040,leaf::Move_Group_To_Target_ZW);

bool Attack_With_Movement_Group_ZW(void*,void* raw,void* raw_target) {
    auto* object=static_cast<GameObjectClass*>(raw); auto* target=static_cast<GameObjectClass*>(raw_target);
    void* system=game::Active_Game_Mode()->Get_Movement_Coordinator_System();
    void* coordinator=system && target && !(target->Flags3A0&2) ? Create_Movement_Coordinator_UA(system):nullptr;
    if(object->Unknown2B0 && reinterpret_cast<Object_Indices_ZW*>(object->Unknown2B0)->Team!=-1) return false;
    if(reimpl::original<bool(*)(void*)>(0x14039b000)(object)) return false;
    if(Find_Attached_Target_BQ(object,nullptr)==target) return false;
    const bool attacked=Dispatch_Attack_WB(object,target,0,1,0,0xffffffff,0);
    if(!coordinator) return true;
    if(attacked==true) {
        if(Can_Move_Object_PU(system,object)) { Remove_Object_From_Coordinators_NM(system,object); Add_Moving_Object_ZW(coordinator,object); }
        if(reinterpret_cast<Object_Indices_ZW*>(object)->Team!=-1) {
            void* team=Object_Interface_ZW(object,0x16);
            const auto count=collision::Interface_Member_Count(team);
            for(std::int32_t i=0;i<count;++i) {
                void* child=collision::Interface_Member_At(team,i);
                if(child && Can_Move_Object_PU(system,child) && !GameObject_Has_Active_Locomotion_PF(child)) {
                    Remove_Object_From_Coordinators_NM(system,child); Add_Moving_Object_ZW(coordinator,static_cast<GameObjectClass*>(child));
                }
            }
        }
    }
    auto& items=static_cast<Coordinator_Items_ZW*>(coordinator)->Objects;
    if(static_cast<std::int32_t>(items.Last-items.First)==0) { Remove_Pointer_And_Delete_Entry(system,coordinator); return false; }
    Order_ZW order=Default_Order_ZW(); order.Kind=3;
    order.Target=target && target->Unknown2B0 ? target->Unknown2B0:target;
    Set_Movement_Destination_ZL(coordinator,&order); return true;
}
REIMPL_REPLACE(0x14062b270,leaf::Attack_With_Movement_Group_ZW);
}

namespace {
struct Land_Retreat_Registry_ZW { std::uint8_t Pad[0x2f0]; Reference_Node_ZW Head; };
ZW_FIELD(Land_Retreat_Registry_ZW,Head,0x2f0);
struct Retreat_Type_ZW { std::uint8_t Pad[0x1e20]; float Escape; };
ZW_FIELD(Retreat_Type_ZW,Escape,0x1e20);
// SpawnIndigenousUnits type fields at 0xc00, 0xc08, 0xc20, 0x1b68, 0x2134.
struct Spawn_Entry_ZW { void* Unknown; void* Type; };
ZW_FIELD(Spawn_Entry_ZW,Type,8); static_assert(sizeof(Spawn_Entry_ZW)==0x10);
struct Spawn_Type_ZW {
    std::uint8_t Pad[0xc00]; Spawn_Entry_ZW* Types; std::int32_t Count;
    std::uint8_t PadC0c[0x14]; float Radius; std::uint8_t PadC24[0xf44]; float Height;
    std::uint8_t Pad1b6c[0x5c8]; std::uint32_t Setting;
};
ZW_FIELD(Spawn_Type_ZW,Types,0xc00); ZW_FIELD(Spawn_Type_ZW,Count,0xc08);
ZW_FIELD(Spawn_Type_ZW,Radius,0xc20); ZW_FIELD(Spawn_Type_ZW,Height,0x1b68); ZW_FIELD(Spawn_Type_ZW,Setting,0x2134);
struct Spawn_Data_ZW { std::uint8_t Pad[0x28]; Position_ZW Origin; std::uint32_t Setting; };
ZW_FIELD(Spawn_Data_ZW,Origin,0x28); ZW_FIELD(Spawn_Data_ZW,Setting,0x34);
}
namespace leaf {
void Cleanup_Land_Retreat_ZW(void* raw) {
    auto* self=static_cast<Retreat_ZW*>(raw); if(self->Player==-1 || self->State!=3) return;
    void* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),self->Player); if(!player) return;
    auto* registry=static_cast<Land_Retreat_Registry_ZW*>(Registry_ZW()); bool escaped=false;
    for(auto* node=registry->Head.Next;node!=&registry->Head;node=node->Next) {
        auto* object=Reference_Object_ZW(node);
        if(object && !(0.0f>=static_cast<Retreat_Type_ZW*>(object->Type)->Escape) && Child_Id_Lookup_Then_Flag_Clear(object,player,0)) { escaped=true; break; }
    }
    auto* list=static_cast<Cached_List_ZW*>(Record72_At_Index_Entry(Registry_ZW(),self->Player));
    for(std::int32_t i=0;i<list->Count;++i) {
        auto* object=Reference_Object_ZW(Cached_Node_ZW(list,i)); if(!object) continue;
        bool destroy=true;
        if(escaped && ::collision::Session_Contains_Object(self,object)) {
            Debug_Printf("LandRetreatCoordinatorClass: Post-retreat - preserving RETREATED player object %s\012",Object_Name_ZW(object)); destroy=false;
        }
        if(reinterpret_cast<Object_Indices_ZW*>(object)->Transport!=-1)
            Debug_Printf("LandRetreatCoordinatorClass: Post-retreat - preserving TRANSPORT player object %s\012",Object_Name_ZW(object));
        else if(destroy) {
            Debug_Printf("LandRetreatCoordinatorClass: Post-retreat - destroying remaining player object %s (parent mode id: %d)\012",Object_Name_ZW(object),object->Unknown54);
            Destroy_Object_ZI(object,0);
        }
    }
}
REIMPL_REPLACE(0x140535900,leaf::Cleanup_Land_Retreat_ZW);

void* Spawn_Near_Object_ZW(void* self,void* raw,std::uint8_t override_position,const float* origin) {
    auto* object=static_cast<GameObjectClass*>(raw);
    auto* random=engine::simulation::Random_State_Field<std::uint32_t>();
    const float y=foundation::random_range(random,0.0f,1.0f);
    Position_ZW facing{foundation::random_range(random,0.0f,1.0f),y,0.0f};
    Position_ZW position{0.0f,0.0f,0.0f};
    auto* type=static_cast<Spawn_Type_ZW*>(object->Type); if(type->Count<=0) return nullptr;
    const auto index=static_cast<std::int32_t>(foundation::random_range(random,0.0f,static_cast<float>(type->Count)-1.0f));
    // Re-read Type after the random call, as in 0x140531c27.
    void* spawn_type=static_cast<Spawn_Type_ZW*>(object->Type)->Types[index].Type; if(!spawn_type) return nullptr;
    auto* spawned=static_cast<GameObjectClass*>(Create_Object_ZI(Registry_ZW(),spawn_type,object->OwnerIndex,&position,&facing,0,0));
    if(!spawned) return nullptr;
    spawned->Flags3A2|=0x10;
    constexpr std::int32_t max_blocked_placements=10; // 0x140a436a0
    std::int32_t failures=0;
    for(;;) {
        float radius=static_cast<Spawn_Type_ZW*>(object->Type)->Radius;
        Position_ZW center;
        if(override_position) { center={origin[0],origin[1],origin[2]}; radius=50.0f; }
        else center={object->PositionX,object->PositionY,object->PositionZ};
        const float dy=foundation::random_range(random,-1.0f,1.0f);
        const float dx=foundation::random_range(random,-1.0f,1.0f);
        position={center.X+dx*radius,dy*radius+center.Y,radius*0.0f+center.Z};
        const float height=static_cast<Spawn_Type_ZW*>(spawned->Type)->Height;
        if(height>0.0f) position.Z+=height;
        const auto result=Find_Nearby_Position_UU(self,spawned,&position.X);
        if(result==-1 || result==2) break;
        if(result==0) {
            auto* data=static_cast<Spawn_Data_ZW*>(gameobject::Create_Spawn_Indigenous_Units_Data(spawned));
            if(data) {
                data->Origin={object->PositionX,object->PositionY,object->PositionZ};
                data->Setting=static_cast<Spawn_Type_ZW*>(object->Type)->Setting;
            }
            return spawned;
        }
        if(result==1) ++failures;
        if(failures>=max_blocked_placements) break;
    }
    Destroy_Object_ZI(spawned,1); return nullptr;
}
REIMPL_REPLACE(0x140531b60,leaf::Spawn_Near_Object_ZW);
}

namespace {
// CombatBonusAbilityClass fields from 0x1406f42d0. Each value is handed
// by address to the timed-modifier helper, along with the key at +0x19c.
struct Combat_Bonus_ZW {
    void** VTable; std::uint8_t Pad[0x170];
    float Health,Armor,Energy,Shields,Damage,Accuracy,Range,Speed,Recharge;
    std::int32_t Key;
};
ZW_FIELD(Combat_Bonus_ZW,VTable,0); ZW_FIELD(Combat_Bonus_ZW,Health,0x178);
ZW_FIELD(Combat_Bonus_ZW,Armor,0x17c); ZW_FIELD(Combat_Bonus_ZW,Energy,0x180);
ZW_FIELD(Combat_Bonus_ZW,Shields,0x184); ZW_FIELD(Combat_Bonus_ZW,Damage,0x188);
ZW_FIELD(Combat_Bonus_ZW,Accuracy,0x18c); ZW_FIELD(Combat_Bonus_ZW,Range,0x190);
ZW_FIELD(Combat_Bonus_ZW,Speed,0x194); ZW_FIELD(Combat_Bonus_ZW,Recharge,0x198); ZW_FIELD(Combat_Bonus_ZW,Key,0x19c);
struct Modifier_ZW { std::uint8_t Storage[0x20]; };
struct Modifier_Banks_ZW {
    Modifier_ZW Accuracy,Armor,Health,Shields,Energy,Damage,UnknownC0,UnknownE0,Speed,Range,Recharge;
};
ZW_FIELD(Modifier_Banks_ZW,Accuracy,0); ZW_FIELD(Modifier_Banks_ZW,Armor,0x20);
ZW_FIELD(Modifier_Banks_ZW,Health,0x40); ZW_FIELD(Modifier_Banks_ZW,Shields,0x60);
ZW_FIELD(Modifier_Banks_ZW,Energy,0x80); ZW_FIELD(Modifier_Banks_ZW,Damage,0xa0);
ZW_FIELD(Modifier_Banks_ZW,Speed,0x100); ZW_FIELD(Modifier_Banks_ZW,Range,0x120); ZW_FIELD(Modifier_Banks_ZW,Recharge,0x140);
struct Combat_Data_ZW { std::uint8_t Pad[0x138]; Modifier_Banks_ZW* Modifiers; };
ZW_FIELD(Combat_Data_ZW,Modifiers,0x138);
struct Effect_Type_ZW { std::uint8_t Pad[0x120]; game_stl::String Name; };
ZW_FIELD(Effect_Type_ZW,Name,0x120);
std::uint8_t Add_Combat_Modifier_ZW(void* self,GameObjectClass* source,Modifier_ZW* bank,const float* amount,const std::int32_t* key) {
    game_stl::String name;
    leaf::Copy_String_Construct(&name,&static_cast<Effect_Type_ZW*>(source->Type)->Name);
    // The original frame reserves 0x50 bytes for the key output.
    alignas(8) std::uint8_t object_key[0x50];
    void* initialized=leaf::Init_Object_Key_From_Name(self,object_key,source,0);
    const bool result=leaf::Insert_Timed_Modifier_TY(bank,amount,key,initialized,name.c_str(),-1.0f);
    leaf::Clear_Object_Key_Record(object_key); game_stl::Tidy(&name); return static_cast<std::uint8_t>(result);
}
}
namespace leaf {
std::uint8_t Apply_Combat_Bonuses_ZW(void* raw,void* raw_source,void* raw_target) {
    auto* self=static_cast<Combat_Bonus_ZW*>(raw); auto* source=static_cast<GameObjectClass*>(raw_source);
    auto* target=static_cast<GameObjectClass*>(raw_target);
    // CombatBonusAbilityClass slot 5: signature from call site
    // 0x1406f42f1, RCX=self and unchanged RDX/R8 parameters; AL tested.
    using Enabled=std::uint8_t(*)(void*,void*,void*);
    if(!(*reinterpret_cast<Enabled**>(self))[5](self,source,target)) return 0;
    auto* data=reinterpret_cast<Combat_Data_ZW*>(target->TacticalCombatantData);
    if(!data || !data->Modifiers) return 0;
    auto* banks=data->Modifiers; std::uint8_t result=0;
    if(self->Health!=0.0f) {
        const float before=Get_Modified_Speed_RJ(target->Type,target);
        result=Add_Combat_Modifier_ZW(self,source,&banks->Health,&self->Health,&self->Key);
        const float after=Get_Modified_Speed_RJ(target->Type,target);
        Set_Object_Health_Clamped(target,(after-before)+std::bit_cast<float>(target->Unknown5C));
        if(before>0.0f) Scale_Items_Field_28_By(target,after/before);
    }
    if(self->Armor!=0.0f) result|=Add_Combat_Modifier_ZW(self,source,&banks->Armor,&self->Armor,&self->Key);
    if(self->Energy!=0.0f && reinterpret_cast<Object_Indices_ZW*>(target)->Budget!=-1) {
        const float before=Get_Modified_Other_Speed_RJ(target->Type,target);
        result|=Add_Combat_Modifier_ZW(self,source,&banks->Energy,&self->Energy,&self->Key);
        const float after=Get_Modified_Other_Speed_RJ(target->Type,target);
        const float delta=after-before;
        const float current=reimpl::original<float(*)(void*)>(0x1403963c0)(target);
        Set_Or_Query_Object_F8_MC(target,current+delta);
    }
    if(self->Shields!=0.0f && reinterpret_cast<Object_Indices_ZW*>(target)->Combat!=-1) {
        const float before=Modified_Player_Value_RH(target->Type,target);
        result|=Add_Combat_Modifier_ZW(self,source,&banks->Shields,&self->Shields,&self->Key);
        const float after=Modified_Player_Value_RH(target->Type,target);
        const float delta=after-before;
        const float current=Read_Float_FC_Or_Zero(target); Set_Object_Shield_ZH(target,current+delta);
    }
    if(self->Damage!=0.0f) result|=Add_Combat_Modifier_ZW(self,source,&banks->Damage,&self->Damage,&self->Key);
    if(self->Range!=0.0f) result|=Add_Combat_Modifier_ZW(self,source,&banks->Range,&self->Range,&self->Key);
    if(self->Accuracy!=0.0f) result|=Add_Combat_Modifier_ZW(self,source,&banks->Accuracy,&self->Accuracy,&self->Key);
    // The final two modifiers replace AL rather than accumulating it.
    if(self->Speed!=0.0f) result=Add_Combat_Modifier_ZW(self,source,&banks->Speed,&self->Speed,&self->Key);
    if(self->Recharge!=0.0f) result=Add_Combat_Modifier_ZW(self,source,&banks->Recharge,&self->Recharge,&self->Key);
    Apply_Named_Object_Effect(self,source,target,0,0); Apply_Effect_To_Two_Objects_CG(self,source,nullptr);
    return result;
}
REIMPL_REPLACE(0x1406f42d0,leaf::Apply_Combat_Bonuses_ZW);
}

namespace {
struct Locomotor_Behavior_ZW { void** VTable; std::uint8_t Pad[0x20]; GameObjectClass* Owner; };
ZW_FIELD(Locomotor_Behavior_ZW,VTable,0); ZW_FIELD(Locomotor_Behavior_ZW,Owner,0x28);
struct Locomotor_State_ZW {
    std::uint8_t Pad[0x2c]; Position_ZW Restore; std::uint8_t Pad38[0x10]; std::uint32_t State;
    std::uint8_t Pad4c[0x3c]; Position_ZW Destination; std::uint8_t Pad94[0x21e]; std::uint8_t Flag;
};
ZW_FIELD(Locomotor_State_ZW,Restore,0x2c); ZW_FIELD(Locomotor_State_ZW,State,0x48);
ZW_FIELD(Locomotor_State_ZW,Destination,0x88); ZW_FIELD(Locomotor_State_ZW,Flag,0x2b2);
struct Locomotor_Resume_ZW { std::uint8_t Pad[0x56]; std::uint8_t Resumed; };
ZW_FIELD(Locomotor_Resume_ZW,Resumed,0x56);
Position_ZW Facing_ZW(GameObjectClass* object) {
    Position_ZW facing;
    facing.X=std::bit_cast<float>(object->Unknown84);
    const auto pair=std::bit_cast<std::uint64_t>(object->Unknown88);
    facing.Y=std::bit_cast<float>(static_cast<std::uint32_t>(pair));
    facing.Z=std::bit_cast<float>(static_cast<std::uint32_t>(pair>>32));
    return facing;
}
bool Restore_Locomotor_ZW(Locomotor_Behavior_ZW* self,Locomotor_State_ZW* state,bool clear_model) {
    const Position_ZW facing=Facing_ZW(self->Owner); Position_ZW position=state->Restore;
    state->Destination=position;
    leaf::Set_Position_Refresh(self->Owner,&position.X,0); state->Flag=0;
    tiny::Set_Dword_Field<0x48>(state,0);
    leaf::Set_Object_Position_Pair(self->Owner,&facing.X);
    if(clear_model) { leaf::Set_Flag_Pair(self->Owner->Unknown2A0,0); self->Owner->Flags3A2&=0xfe; }
    if(leaf::GameObject_Has_Active_Locomotion_PF(self->Owner)) leaf::Lock_Current_Orders_ZH(self->Owner,0);
    // Signature from call sites 0x1405c9938 / 0x140624e8b: slot 65,
    // only RCX defined; then slot 39 has RCX and EDX=0, results unused.
    using Reset=void(*)(void*); (*reinterpret_cast<Reset**>(self))[65](self);
    using Clear=void(*)(void*,std::uint32_t); (*reinterpret_cast<Clear**>(self))[39](self,0);
    *engine::camera::Motion_Field<float,0x1ac>()=std::bit_cast<float>(0x7f7fffffu);
    *engine::camera::Motion_Field<std::uint32_t,0x1b0>()=0;
    void* signal=self->Owner ? static_cast<SignalGeneratorClass*>(self->Owner):nullptr;
    leaf::Dispatch_Optional_Signal_UB(statics::Signal_Generator(),signal,0x19,0);
    void* system=game::Active_Game_Mode()->Get_Movement_Coordinator_System(); if(!system) return false;
    leaf::Remove_Object_From_Coordinators_NM(system,self->Owner);
    void* coordinator=leaf::Create_Movement_Coordinator_UA(system); if(!coordinator) return false;
    Add_Moving_Object_ZW(coordinator,self->Owner);
    Order_ZW order=Default_Order_ZW(); order.Position={self->Owner->PositionX,self->Owner->PositionY,self->Owner->PositionZ};
    leaf::Set_Movement_Destination_ZL(coordinator,&order); return true;
}
}
namespace leaf {
void Restore_Fighter_Locomotion_ZW(void* raw) {
    auto* self=static_cast<Locomotor_Behavior_ZW*>(raw); if(!self->Owner || !self->Owner->LocomotorData) return;
    auto* state=reinterpret_cast<Locomotor_State_ZW*>(self->Owner->LocomotorData);
    // Signature from call site 0x1405c983a, slot 66; RCX self, AL tested.
    using Ready=bool(*)(void*); if(!(*reinterpret_cast<Ready**>(self))[66](self)) return;
    if(state->State-4u>1u && state->State!=0x2c) return;
    Restore_Locomotor_ZW(self,state,true);
}
REIMPL_REPLACE(0x1405c9800,leaf::Restore_Fighter_Locomotion_ZW);
void Restore_Locomotion_From_State_ZW(void* raw,void* raw_state) {
    auto* self=static_cast<Locomotor_Behavior_ZW*>(raw);
    if(Restore_Locomotor_ZW(self,static_cast<Locomotor_State_ZW*>(raw_state),false) && reinterpret_cast<Object_Indices_ZW*>(self->Owner)->Resume!=-1) {
        auto* behavior=static_cast<Locomotor_Resume_ZW*>(Object_Interface_ZW(self->Owner,0x19));
        if(behavior) behavior->Resumed=1;
    }
}
REIMPL_REPLACE(0x140624dc0,leaf::Restore_Locomotion_From_State_ZW);
}

namespace {
// SpaceRetreatCoordinatorClass fields read by 0x140533ac0.
struct Retreat_Tick_ZW {
    std::uint8_t Pad[0x1c]; std::int32_t Player; std::uint8_t Pad20[0x18];
    GameObjectClass** Items; std::int32_t Count; std::uint8_t Pad44[0x1c];
    std::int32_t Moving,Hidden,Timer,Sound;
};
ZW_FIELD(Retreat_Tick_ZW,Player,0x1c); ZW_FIELD(Retreat_Tick_ZW,Items,0x38);
ZW_FIELD(Retreat_Tick_ZW,Count,0x40); ZW_FIELD(Retreat_Tick_ZW,Moving,0x60);
ZW_FIELD(Retreat_Tick_ZW,Hidden,0x64); ZW_FIELD(Retreat_Tick_ZW,Timer,0x68); ZW_FIELD(Retreat_Tick_ZW,Sound,0x6c);
struct Retreat_Tick_Type_ZW { std::uint8_t Pad[0x6c0]; void* DefaultEffect; std::uint8_t Pad6c8[0xba8]; void* Effect; std::uint8_t Pad1278[0xe44]; float Speed; std::int32_t Delay; };
ZW_FIELD(Retreat_Tick_Type_ZW,DefaultEffect,0x6c0); ZW_FIELD(Retreat_Tick_Type_ZW,Effect,0x1270);
ZW_FIELD(Retreat_Tick_Type_ZW,Speed,0x20bc); ZW_FIELD(Retreat_Tick_Type_ZW,Delay,0x20c0);
struct Retreat_Player_ZW { std::uint8_t Pad[0x68]; Retreat_Tick_Type_ZW* Type; };
ZW_FIELD(Retreat_Player_ZW,Type,0x68);
struct Cleanup_Registry_ZW { std::uint8_t Pad[0x40]; Reference_Node_ZW Head; };
ZW_FIELD(Cleanup_Registry_ZW,Head,0x40);
struct Child_Data_ZW { std::uint8_t Pad[8]; void* VTable; GameObjectClass** Items; std::int32_t Count; };
ZW_FIELD(Child_Data_ZW,Items,0x10); ZW_FIELD(Child_Data_ZW,Count,0x18);
struct Mode_Cleanup_ZW { std::uint8_t Pad[0xa0]; std::uint8_t Membership[1]; };
ZW_FIELD(Mode_Cleanup_ZW,Membership,0xa0);
void Remove_Dead_Object_ZW(GameObjectClass* object) {
    if(gameobject::Has_Type_Flags_13_14(object)==true) leaf::Hero_Defeated_ZI(object,nullptr);
    auto* mode=reinterpret_cast<Mode_Cleanup_ZW*>(game::Active_Game_Mode());
    if(mode) reimpl::original<void(*)(void*,void*)>(0x140327070)(mode->Membership,object);
    leaf::Destroy_Object_ZI(object,1);
}
}
namespace leaf {
// A retreat update receives elapsed frames, not an object count. A short
// final batch must never visit the spare capacity of the coordinator vector.
void Advance_Retreat_Visibility_ZW(void* raw,std::int32_t step) {
    auto* self=static_cast<Retreat_Tick_ZW*>(raw);
    if(!self->Items || step<=0 || self->Count<=0) return;
    const auto first=(std::clamp)(self->Hidden,0,self->Count);
    const auto end=first+(std::min)(step,self->Count-first);
    for(auto i=first;i<end && i<self->Count;++i) {
        auto* object=self->Items[i];
        if(!object || (object->Flags3A0&2) || !object->Unknown2A0) continue;
        const bool enabled=Is_Unit_Ability_Enabled_VU(object,9,1);
        Set_Visibility_State_VS(object->Unknown2A0,enabled ? 1:0,1);
        Set_Particle_Transition_ZQ(object->Unknown2A0,0,1.0f,0.2f);
    }
    self->Hidden=(std::min)(end,self->Count);
}

void Advance_Retreat_Sound_ZW(void* raw) {
    auto* self=static_cast<Retreat_Tick_ZW*>(raw);
    if(self->Moving!=self->Sound || self->Sound<0 || self->Sound>=self->Count || !self->Items) return;
    auto* object=self->Items[self->Sound++];
    if(!object || !object->Type || (object->Flags3A0&0xc2)) return;
    void* effect=static_cast<Retreat_Tick_Type_ZW*>(object->Type)->Effect;
    if(!effect) {
        auto* player=static_cast<Retreat_Player_ZW*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),object->OwnerIndex));
        if(player && player->Type) effect=player->Type->DefaultEffect;
    }
    if(effect) Forward_To_1402d5440(audio::Primary_Sound_Manager_Field<void,0x0>(),effect,&object->PositionX,nullptr,0.0f,0);
}

bool Update_Space_Retreat_ZW(void* raw,std::int32_t step) {
    auto* self=static_cast<Retreat_Tick_ZW*>(raw); const auto count=self->Count;
    if(!tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>())) return true;
    auto phase=*engine::camera::Motion_Field<std::int32_t,0x154>(); if(phase>=90) return true;
    if(count<=0 || !self->Items) return false;
    const Position_ZW direction={*engine::camera::Motion_Field<float,0x198>(),*engine::camera::Motion_Field<float,0x19c>(),*engine::camera::Motion_Field<float,0x1a0>()};
    if(phase>=20) {
        Advance_Retreat_Visibility_ZW(self,step);
        phase=*engine::camera::Motion_Field<std::int32_t,0x154>();
    }
    if(phase<30) {
        for(std::int32_t i=0;i<self->Count;++i) if(auto* object=self->Items[i]; object && !(object->Flags3A0&2)) {
            Position_ZW position={direction.X*8.125f+object->PositionX,direction.Y*8.125f+object->PositionY,direction.Z*8.125f+object->PositionZ}; // 0x140875c1c
            Set_Position_Refresh(object,&position.X,0);
        }
        return false;
    }
    Advance_Retreat_Sound_ZW(self);
    const auto last=self->Moving<self->Count-1 ? self->Moving:self->Count-1;
    for(std::int32_t i=0;i<self->Count;++i) if(auto* object=self->Items[i]; object && !(object->Flags3A0&2)) {
        auto* player=static_cast<Retreat_Player_ZW*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),self->Player));
        const float speed=i<=last ? player->Type->Speed:8.125f;
        Position_ZW position={direction.X*speed+object->PositionX,direction.Y*speed+object->PositionY,direction.Z*speed+object->PositionZ};
        Set_Position_Refresh(object,&position.X,0);
    }
    self->Timer-=step;
    if(self->Timer<=0) {
        self->Moving=self->Moving+1<self->Count-1 ? self->Moving+1:self->Count-1;
        self->Timer=static_cast<Retreat_Player_ZW*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),self->Player))->Type->Delay;
    }
    return false;
}
REIMPL_REPLACE(0x140533ac0,leaf::Update_Space_Retreat_ZW);
void Cleanup_Destroyed_Objects_ZW(void* raw) {
    auto* self=static_cast<Cleanup_Registry_ZW*>(raw);
    for(auto* node=self->Head.Next;node!=&self->Head;node=node->Next) {
        auto* object=Reference_Object_ZW(node); if(!object || (object->Flags3A0&2)) continue;
        Child_Data_ZW* children=nullptr;
        if(reinterpret_cast<Object_Indices_ZW*>(object)->Fleet!=-1) children=reinterpret_cast<Child_Data_ZW*>(object->FleetData);
        else if(reinterpret_cast<Object_Indices_ZW*>(object)->Transport!=-1) children=reinterpret_cast<Child_Data_ZW*>(object->TransportData);
        if(gameobject::Has_Type_Flags_13_14(object)) continue;
        if(children) {
            bool live=false;
            for(std::int32_t i=0;children->Items&&i<children->Count;++i) {
                auto* member=children->Items[i];
                if(member && !(member->Flags3A0&6)) {live=true;break;}
            }
            if(engine::development::Trace_Battle_Scoring() && object->TransportData &&
               object->OwnerIndex==leaf::Current_Pointer_Field_4C(::players::Primary_Field<void>())) {
                int remaining=0;
                for(int i=0;children->Items && i<children->Count;++i) {
                    const auto* child=children->Items[i];
                    if(child && !(child->Flags3A0&6)) ++remaining;
                }
                std::fprintf(stderr,"Fork company cleanup: id=%d members=%d live=%d flagged=%d notify=%d\n",
                             object->Unknown50,children->Count,remaining,int(bool(object->Flags3A0&4)),int(!live || (object->Flags3A0&4)));
            }
            if(live && !(object->Flags3A0&4)) continue;
        } else if(!(object->Flags3A0&4)) continue;
        Dispatch_Optional_Signal_UB(statics::Signal_Generator(),static_cast<SignalGeneratorClass*>(object),0x25,0);
    }
    for(auto* node=self->Head.Next;node!=&self->Head;node=node->Next) {
        auto* object=Reference_Object_ZW(node); if(!object) continue;
        if((object->Flags3A0&6)==4) {
            if(reinterpret_cast<Object_Indices_ZW*>(object)->Fleet==-1 && reinterpret_cast<Object_Indices_ZW*>(object)->Transport==-1) Remove_Dead_Object_ZW(object);
        } else if(object->Flags3A1&0x20) Destroy_Object_ZI(object,1);
    }
    for(auto* node=self->Head.Next;node!=&self->Head;node=node->Next) {
        auto* object=Reference_Object_ZW(node); if(object && (object->Flags3A0&6)==4) Remove_Dead_Object_ZW(object);
    }
    for(auto* node=self->Head.Next;node!=&self->Head;node=node->Next) {
        auto* object=Reference_Object_ZW(node); if(object && object->Unknown3A6 && !(object->Flags3A0&2)) Destroy_Object_ZI(object,1);
    }
}
REIMPL_REPLACE(0x1402b5360,leaf::Cleanup_Destroyed_Objects_ZW);
}

namespace {
// GarrisonBehaviorClass owner and its GarrisonDataPackClass state.
struct Garrison_Behavior_ZW { std::uint8_t Pad[0x18]; std::uint8_t Listener[0x10]; GameObjectClass* Owner; };
ZW_FIELD(Garrison_Behavior_ZW,Listener,0x18); ZW_FIELD(Garrison_Behavior_ZW,Owner,0x28);
struct Garrison_State_ZW { std::uint8_t Pad[8]; std::int32_t State; std::uint32_t Target; Position_ZW Position; float Timer; };
ZW_FIELD(Garrison_State_ZW,State,8); ZW_FIELD(Garrison_State_ZW,Target,0xc); ZW_FIELD(Garrison_State_ZW,Position,0x10); ZW_FIELD(Garrison_State_ZW,Timer,0x1c);
struct Garrison_Type_ZW { std::uint8_t Pad[0x236c]; float Range; std::uint8_t Pad2370[0x3c]; std::int32_t Capacity; };
ZW_FIELD(Garrison_Type_ZW,Range,0x236c); ZW_FIELD(Garrison_Type_ZW,Capacity,0x23ac);
struct Bounds_ZW { std::uint8_t Pad[0xc]; Position_ZW Extent; };
ZW_FIELD(Bounds_ZW,Extent,0xc);
struct Locomotion_Kind_ZW { std::uint8_t Pad[0x48]; std::uint32_t Kind; };
ZW_FIELD(Locomotion_Kind_ZW,Kind,0x48);
void* Garrison_Interface_ZW(GameObjectClass* object) {
    auto* indices=reinterpret_cast<Object_Indices_ZW*>(object);
    const auto kind=indices->Container!=-1 ? 0x50:indices->Garrison!=-1 ? 0x4f:indices->Alternate!=-1 ? 0x56:-1;
    return kind!=-1 ? Object_Interface_ZW(object,kind):nullptr;
}
float Garrison_Radius_ZW(GameObjectClass* object) {
    auto* bounds=static_cast<Bounds_ZW*>(leaf::GameObject_Get_Bounds_PA(object));
    return foundation::Vector_Length3(&bounds->Extent.X);
}
}
namespace leaf {
void Approach_Garrison_ZW(void* raw) {
    auto* self=static_cast<Garrison_Behavior_ZW*>(raw);
    auto* state=reinterpret_cast<Garrison_State_ZW*>(self->Owner->GarrisonData); if(!state) return;
    auto* target=static_cast<GameObjectClass*>(collision::Find_Object_By_Id(Registry_ZW(),state->Target)); if(!target) return;
    if(static_cast<std::int32_t>(Remaining_Capacity_BW(target))<static_cast<Garrison_Type_ZW*>(self->Owner->Type)->Capacity) {
        Disconnect_Garrison_Target_PB(self); return;
    }
    Refresh_Object_Then_Forward(target);
    Remove_Managed_Game_Object_NS(self->Owner->Mode,self->Owner);
    auto* mode=game::Active_Game_Mode();
    const auto kind=mode ? static_cast<std::int32_t>(mode->Get_Sub_Mode_Type()):*engine::modes::Manager_Field<std::int32_t,0x1c>();
    if(kind!=1) return;
    const Position_ZW origin={self->Owner->PositionX,self->Owner->PositionY,self->Owner->PositionZ};
    float destination[4]; Get_Offset_Bone_Position_CM(self,destination,target);
    float x=destination[0]-self->Owner->PositionX,y=destination[1]-self->Owner->PositionY,z=0.0f;
    const float radius=Garrison_Radius_ZW(self->Owner);
    const float distance=std::sqrt((x*x+y*y)+0.0f*z)-radius;
    if(static_cast<Garrison_Type_ZW*>(target->Type)->Range>=distance) {
        reimpl::original<void(*)(void*)>(0x140444440)(self); return;
    }
    const float length=std::sqrt((x*x+y*y)+0.0f*z);
    if(length>0.0f) {const float inverse=1.0f/length;x*=inverse;y=inverse*y;z=inverse*z;}
    void* system=game::Active_Game_Mode()->Get_Movement_Coordinator_System(); if(!system) return;
    void* coordinator=Create_Movement_Coordinator_UA(system); if(!coordinator || !Can_Move_Object_PU(system,self->Owner)) return;
    Remove_Object_From_Coordinators_NM(system,self->Owner); Add_Moving_Object_ZW(coordinator,self->Owner);
    auto order=Default_Order_ZW(); order.Position={origin.X+x*distance,origin.Y+y*distance,z*distance+origin.Z};order.Flags=0x20;
    Set_Movement_Destination_ZL(coordinator,&order);
}
REIMPL_REPLACE(0x140443700,leaf::Approach_Garrison_ZW);
std::uint32_t Update_Garrison_State_ZW(void* raw,void* object,std::uint32_t frame) {
    if(!object) return 0x80650001;
    auto* self=static_cast<Garrison_Behavior_ZW*>(raw);
    reinterpret_cast<::BehaviorClass*>(self)->BehaviorClass::Update(static_cast<::GameObjectClass*>(object), static_cast<std::int32_t>(frame));
    auto* state=reinterpret_cast<Garrison_State_ZW*>(self->Owner->GarrisonData); if(!state) return 0x650000;
    if(state->State==5) {
        Advance_Damped_Value(&state->Timer,*engine::simulation::Synchronizer_Field<float,0x24>());
        if(!(0.1f>=state->Timer)) return 0x650000; // COMISS unordered follows JB.
        state->State=7;
        auto* current=reinterpret_cast<Garrison_State_ZW*>(self->Owner->GarrisonData);
        if(current) if(auto* target=static_cast<GameObjectClass*>(collision::Find_Object_By_Id(Registry_ZW(),current->Target)))
            if(void* behavior=Garrison_Interface_ZW(target)) Transfer_Contained_Object_XV(behavior,self->Owner);
        state->Timer=1.0f;
    } else if(state->State==3) {
        auto* target=static_cast<GameObjectClass*>(collision::Find_Object_By_Id(Registry_ZW(),state->Target));
        if(target && target->LocomotorData) {
            const auto kind=reinterpret_cast<Locomotion_Kind_ZW*>(target->LocomotorData)->Kind;
            if(kind>0x25 || !((0x2002404081ull>>kind)&1)) return 0x650000;
        }
        if(!target) target=self->Owner->Unknown2B0;
        if(target) if(void* behavior=Garrison_Interface_ZW(target)) Eject_Garrison_Object_ZL(behavior,object);
    } else if(state->State==4) Advance_Damped_Value(&state->Timer,*engine::simulation::Synchronizer_Field<float,0x24>());
    else {
        state->Timer=1.0f; if(static_cast<std::uint32_t>(state->State)-1u>1u) return 0x650000;
        auto* target=static_cast<GameObjectClass*>(collision::Find_Object_By_Id(Registry_ZW(),state->Target));if(!target) return 0x650000;
        if(static_cast<std::int32_t>(Remaining_Capacity_BW(target))<static_cast<Garrison_Type_ZW*>(static_cast<GameObjectClass*>(object)->Type)->Capacity) {
            Disconnect_Garrison_Target_PB(self);return 0x650000;
        }
        float position[4];Get_Offset_Bone_Position_CM(self,position,target);
        const float radius=Garrison_Radius_ZW(self->Owner);
        const float x=position[0]-self->Owner->PositionX,y=position[1]-self->Owner->PositionY,z=position[2]-self->Owner->PositionZ;
        const float distance=std::sqrt((x*x+y*y)+z*z)-radius;
        if(!(static_cast<Garrison_Type_ZW*>(target->Type)->Range>=distance)) return 0x650000;
        state->Position={self->Owner->PositionX,self->Owner->PositionY,self->Owner->PositionZ};
        reimpl::original<void(*)(void*)>(0x140444440)(self);
        Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),self->Owner ? static_cast<SignalGeneratorClass*>(self->Owner):nullptr,self->Listener,10);
    }
    return 0x650000;
}
REIMPL_REPLACE(0x140443ff0,leaf::Update_Garrison_State_ZW);
}

namespace {
struct Persisted_Data_ZW { std::uint8_t Pad[0x10]; GameObjectClass* Object; };
ZW_FIELD(Persisted_Data_ZW,Object,0x10);
}
namespace leaf {
void Create_Persisted_Tactical_Object_ZW(void* self,void* raw) {
    auto* object=static_cast<GameObjectClass*>(raw); if(!object) return;
    auto* mode=game::Active_Game_Mode();if(!mode || !mode->Is_Tactical()) return;
    void* selected=leaf_c::Item_After_Match(engine::modes::Manager_Field<leaf_c::PointerArrayOwner,0x0>(),mode);
    if(!selected || Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())==true) return;
    // Signature from call site 0x14042d927: RCX selected mode, AL tested;
    // RDX is the vtable scratch. Mode slot 31.
    if(!(*reinterpret_cast<bool(***)(void*)>(selected))[31](selected)) return;
    auto* key=static_cast<std::uint32_t*>(Next_Mode_Record_PA(engine::modes::Manager_Field<void,0x0>()));
    if(!key || *key==0x3fffff) return;
    void* registry=static_cast<Mode_Objects_ZW*>(selected)->Registry; if(!registry) return;
    auto* planet=static_cast<GameObjectClass*>(collision::Find_Object_By_Id(registry,*key));
    if(!planet || !leaf_c::Bit_Test_Table(static_cast<leaf_c::BitTableOwner*>(planet->Type),3,-1)) return;
    // Interface 3 is the planetary interface at +0x335.
    struct Planet_Index { std::uint8_t Pad[0x335]; std::int8_t Index; };
    static_assert(offsetof(Planet_Index,Index)==0x335);
    if(reinterpret_cast<Planet_Index*>(planet)->Index==-1 || !planet->PlanetaryData) return;
    std::int32_t owner=-1;
    void* type=reimpl::original<void*(*)(const void*,const float*,std::int32_t*)>(0x1404b7c00)(planet->PlanetaryData,&object->PositionX,&owner);
    if(!type || owner==-1) return;
    Debug_Printf("Tactical object %s: Creating a persisted tactical built object '%s' at the same location\012",Object_Name_ZW(object),static_cast<Type_Name_ZW*>(type)->Name.c_str());
    float position[4];void* result=Object_Bone_Position_TD(self,position,object);
    auto* created=static_cast<GameObjectClass*>(Create_Object_ZI(object->Mode,type,owner,result,&object->Unknown84,1,0));if(!created) return;
    Notify_Behaviors_And_Players_RI(created);
    reinterpret_cast<Persisted_Data_ZW*>(object->TacticalBuildObjectsData)->Object=created;
    if(reinterpret_cast<Object_Indices_ZW*>(created)->Persist!=-1) if(void* behavior=Object_Interface_ZW(created,0x2b))
        reimpl::original<void(*)(void*,void*,void*)>(0x140524b30)(behavior,created,object);
    gameobject::Set_Linked_Object(created,object);
    if(reinterpret_cast<Object_Indices_ZW*>(object)->Capture!=-1) if(void* behavior=Object_Interface_ZW(object,0x3d)) Set_Capture_Owner_ZI(behavior,-1,-1);
}
REIMPL_REPLACE(0x14042d8b0,leaf::Create_Persisted_Tactical_Object_ZW);
}

namespace {
struct Lua_Type_ZW { void* Name; Lua_Type_ZW* Parent; };
ZW_FIELD(Lua_Type_ZW,Parent,8);
struct Lua_List_ZW { std::uint8_t Pad[0x10]; game_stl::Vector<void*> Items; };
ZW_FIELD(Lua_List_ZW,Items,0x10);
struct Lua_String_ZW { std::uint8_t Pad[0x10]; game_stl::String Text; };
ZW_FIELD(Lua_String_ZW,Text,0x10);
struct Lua_Number_ZW { std::uint8_t Pad[0x10]; std::uint64_t Bits; };
ZW_FIELD(Lua_Number_ZW,Bits,0x10);
struct Lua_Bool_ZW { void* VTable; std::uint32_t References; std::uint32_t Padding; std::uint8_t Value; std::uint8_t Tail[7]; };
ZW_FIELD(Lua_Bool_ZW,References,8); ZW_FIELD(Lua_Bool_ZW,Value,0x10); static_assert(sizeof(Lua_Bool_ZW)==0x18);
// LuaValue AddRef/Release slots 0/1. Signatures from call sites throughout
// 0x1405f2b80 (e.g. 0x1405f2cfb and 0x1405f2d41): only RCX defined.
void Lua_AddRef_ZW(void* value) { (*reinterpret_cast<void(***)(void*)>(value))[0](value); }
void Lua_Release_ZW(void* value) { if(value) (*reinterpret_cast<void(***)(void*)>(value))[1](value); }
void* Lua_Checked_ZW(void* value,std::uintptr_t type_address) {
    if(!value) return nullptr;
    Lua_AddRef_ZW(value);
    // Signature from call site 0x1405f2d03, slot 4: RCX and pointer RAX.
    auto* type=(*reinterpret_cast<Lua_Type_ZW*(***)(void*)>(value))[4](value);
    void* result=nullptr;
    while(type) {
        if(engine::lua::Type_Matches(type,type_address)) {result=value;Lua_AddRef_ZW(value);break;}
        type=type->Parent;
    }
    Lua_Release_ZW(value);return result;
}
void Tidy_String_ZW(game_stl::String* text) {
    if(text->Capacity>=16) game_stl::Deallocate_Bytes(text->Pointer,text->Capacity+1);
}
}
namespace {
template<class F> bool With_Plan_Script_ZW(const void* name,std::uint8_t force,F&& operation){
 struct Context{void* Script=nullptr;void* Flag=nullptr;void* Callback=nullptr;bool Finished=false;} context;
 return engine::lua::With_Cleanup(&context,+[](void* p)noexcept{
  auto& c=*static_cast<Context*>(p);Lua_Release_ZW(c.Callback);Lua_Release_ZW(c.Flag);
  if(c.Script){if(!c.Finished)engine::lua::Abandon_Named_Script(static_cast<luascript::LuaVar*>(c.Script));Lua_Release_ZW(c.Script);}
 },[&]{
  leaf::Acquire_Pooled_Lua_Script_ZM(&context.Script,name,force);if(!context.Script)return false;
  auto* state=*reinterpret_cast<lua50::lua_State**>(static_cast<char*>(context.Script)+0x58);
  engine::lua::With_Target_Recovery(state,[&]{
   leaf::Register_Script_Builtins_XB(context.Script);leaf::Register_Game_Lua_Commands_XC(context.Script);
   auto* flag=static_cast<Lua_Bool_ZW*>(game_stl::Game_New(0x18));flag->References=0;flag->Value=1;engine::lua::Initialize_Bool_Header(flag);Lua_AddRef_ZW(flag);context.Flag=flag;
   leaf::Forward_Object58_Two_Pointers_Entry(context.Script,flag,const_cast<char*>("PlanDefinitionLoad"));
   leaf::Invoke_Named_Callback_YW(context.Script,&context.Callback,engine::lua::callback_names::Base_Definitions,nullptr,0);
  });
  const bool result=operation(context.Script);
  leaf::Shutdown_Script_YQ(context.Script);context.Finished=true;return result;
 });
}
}
namespace leaf {
void Load_Contrast_Definitions_ZW(std::uint64_t* minimum,std::uint64_t* maximum,void* output) {
 if(!minimum||!maximum||!output)return;
 game_stl::String name{};name.Capacity=15;name.Size=12;std::memcpy(name.Buffer,"PGAICommands",13);
 With_Plan_Script_ZW(&name,0,[&](void* script){double low=0,high=0;if(!engine::ai::Read_Contrast_Settings(output,script,&low,&high))return false;*minimum=std::bit_cast<std::uint64_t>(low);*maximum=std::bit_cast<std::uint64_t>(high);return true;});
}
REIMPL_REPLACE(0x1405f2b80,leaf::Load_Contrast_Definitions_ZW);
}

namespace {
struct Effect_Record_ZW { std::uint8_t Prefix[0x10]; leaf_h::RecordKey Key; };
static_assert(sizeof(Effect_Record_ZW)==0x30); ZW_FIELD(Effect_Record_ZW,Key,0x10);
struct Effect_Node_ZW { Effect_Node_ZW* Left; Effect_Node_ZW* Parent; Effect_Node_ZW* Right; std::uint8_t Color,Nil; std::uint8_t Pad[6]; std::int32_t Key; };
ZW_FIELD(Effect_Node_ZW,Left,0); ZW_FIELD(Effect_Node_ZW,Parent,8); ZW_FIELD(Effect_Node_ZW,Right,0x10); ZW_FIELD(Effect_Node_ZW,Nil,0x19); ZW_FIELD(Effect_Node_ZW,Key,0x20);
struct Effect_Map_ZW { Effect_Node_ZW* Head; std::uint64_t Size; };
struct Effect_Owner_ZW { std::uint8_t Pad[0x20]; Effect_Map_ZW Effects; };
ZW_FIELD(Effect_Owner_ZW,Effects,0x20);
struct Effect_Combat_ZW { std::uint8_t Pad[0x138]; Effect_Owner_ZW* Owner; };
ZW_FIELD(Effect_Combat_ZW,Owner,0x138);
struct Effect_Resources_ZW { void* First; void* Callback; void* Second; void* Padding; };
ZW_FIELD(Effect_Resources_ZW,First,0); ZW_FIELD(Effect_Resources_ZW,Callback,8); ZW_FIELD(Effect_Resources_ZW,Second,0x10);
struct Effect_Object_Data_ZW { std::uint8_t Pad[0x360]; Effect_Resources_ZW* Resources; void* Extra; };
ZW_FIELD(Effect_Object_Data_ZW,Resources,0x360); ZW_FIELD(Effect_Object_Data_ZW,Extra,0x368);
Effect_Node_ZW* Next_Effect_Node_ZW(Effect_Node_ZW* node) {
    if(!node->Right->Nil) {node=node->Right;while(!node->Left->Nil) node=node->Left;}
    else {auto* parent=node->Parent;while(!parent->Nil && node==parent->Right) {node=parent;parent=parent->Parent;}node=parent;}
    return node;
}
}
namespace leaf {
void Remove_Object_Effect_And_Resources_ZW(void* self,void* raw,void* target) {
    auto* object=static_cast<GameObjectClass*>(raw);
    Remove_Named_Object_Effect(self,object,target,0);
    Position_ZW zero={0,0,0};Perform_Ability_ZH(object,0x3a,0,&zero,-1,0x3fffff);
    if(object) {
        auto* owner=reinterpret_cast<Effect_Combat_ZW*>(object->TacticalCombatantData)->Owner;
        if(owner) {
            leaf_h::RecordKey storage;auto* key=static_cast<leaf_h::RecordKey*>(Init_Object_Key_From_Name(self,&storage,object,0));
            for(auto* node=owner->Effects.Head->Left;node!=owner->Effects.Head;node=Next_Effect_Node_ZW(node)) {
                auto* values=static_cast<game_stl::Vector<Effect_Record_ZW>*>(Tree_Vector_Value_TA(&owner->Effects,&node->Key));
                auto* entry=values->First;
                while(entry!=values->Last) {
                    if(leaf_h::Record_Key_Equal(&entry->Key,key)) {
                        for(auto* from=entry+1;from!=values->Last;++from) std::memcpy(from-1,from,sizeof(*from));
                        Clear_Object_Key_Record(&(values->Last-1)->Key);--values->Last;
                    } else ++entry;
                }
            }
            Clear_Object_Key_Record(&storage);
        }
    }
    auto* data=reinterpret_cast<Effect_Object_Data_ZW*>(object->SpecialAbilityData);
    auto* mode=game::Active_Game_Mode();
    // Signature from call site 0x140718172, mode slot 32: only RCX,
    // pointer RAX tested. Releases at 0x1407181c5 etc use slot 1.
    if(data && mode && (*reinterpret_cast<void*(***)(void*)>(mode))[32](mode)) {
        auto* resource=data->Resources;
        if(resource) {
            if(resource->First) reimpl::original<void(*)(void*)>(0x14037f9d0)(resource->First);
            if(resource->Second && resource->Callback) {
                // Signature from call site 0x1407181b3, slot 6: RCX callback,
                // RDX second resource; result ignored.
                (*reinterpret_cast<void(***)(void*,void*)>(resource->Callback))[6](resource->Callback,resource->Second);
            }
            if(resource->Second) {Lua_Release_ZW(resource->Second);resource->Second=nullptr;}
            resource->Callback=nullptr;
            if(resource->First) {Lua_Release_ZW(resource->First);resource->First=nullptr;}
            void* first=nullptr;
            if(resource->Second) {Lua_Release_ZW(resource->Second);first=resource->First;}
            Lua_Release_ZW(first);game_stl::Game_Delete(resource,0x20);data->Resources=nullptr;
        }
        if(data->Extra) {reimpl::original<void(*)(void*)>(0x1407dcd00)(data->Extra);data->Extra=nullptr;}
    }
    // Original forms this member address unconditionally, including null.
    Dispatch_Optional_Signal_UB(statics::Signal_Generator(),static_cast<SignalGeneratorClass*>(object),0x29,0);
}
REIMPL_REPLACE(0x140717f70,leaf::Remove_Object_Effect_And_Resources_ZW);
}

namespace {
struct Deployment_Item_ZW { void* Name;void* Type; };
static_assert(sizeof(Deployment_Item_ZW)==0x10);
struct Deployment_Type_ZW {
    std::uint8_t Pad[0x950]; DynamicVectorClass<Deployment_Item_ZW> Ground;
    std::uint8_t Pad968[8]; DynamicVectorClass<Deployment_Item_ZW> Space;
};
ZW_FIELD(Deployment_Type_ZW,Ground,0x950); ZW_FIELD(Deployment_Type_ZW,Space,0x970);
struct Deployment_Record_ZW { std::uint8_t Pad[0x98]; Deployment_Type_ZW* Type; std::uint8_t PadA0[0x70]; game_stl::Vector<game_stl::String> Bones; };
ZW_FIELD(Deployment_Record_ZW,Type,0x98); ZW_FIELD(Deployment_Record_ZW,Bones,0x110);
struct Deployment_State_ZW { std::uint8_t Pad[8]; std::int32_t State; std::uint32_t Unused; DynamicVectorClass<GameObjectClass*> Created; DynamicVectorClass<GameObjectClass*> Pending; std::int32_t Deployed; std::uint32_t Padding44; DynamicVectorClass<GameObjectClass*> Coordinators; };
ZW_FIELD(Deployment_State_ZW,State,8); ZW_FIELD(Deployment_State_ZW,Created,0x10); ZW_FIELD(Deployment_State_ZW,Pending,0x28); ZW_FIELD(Deployment_State_ZW,Deployed,0x40); ZW_FIELD(Deployment_State_ZW,Coordinators,0x48);
void Append_Deployment_ZW(DynamicVectorClass<GameObjectClass*>* list,GameObjectClass* object) {
    if(list->ActiveCount>=list->VectorMax) {
        auto growth=list->VectorMax/10;if(growth<10) growth=10;
        leaf::Resize_Pointer_Vector_BV(list,static_cast<std::uint32_t>(list->VectorMax+growth),0,1);
    }
    list->Vector[list->ActiveCount++]=object;
}
struct Matrix_ZW { float Values[3][4]; };
static_assert(sizeof(Matrix_ZW)==0x30);
struct Listener_Only_ZW { std::uint8_t Pad[0x18]; std::uint8_t Listener[1]; };
ZW_FIELD(Listener_Only_ZW,Listener,0x18);
}
namespace leaf {
bool Deploy_Objects_At_Bones_ZW(void* self,void* raw) {
    auto* object=static_cast<GameObjectClass*>(raw);
    auto* state=reinterpret_cast<Deployment_State_ZW*>(object->DeployTroopersData);if(!state) return false;
    auto* record=static_cast<Deployment_Record_ZW*>(Scan_Records_From_Index_Entry(object,0x26));
    if(!record || !record->Type || (!record->Type->Ground.ActiveCount && !record->Type->Space.ActiveCount)) {state->State=10;return true;}
    const auto bone_count=static_cast<std::int32_t>(record->Bones.Last-record->Bones.First);
    Change_Object_Animation_YF(object,0x5e,0xffff,0,0.0f,1.0f,0,0,0,0);
    if(!object->Unknown2A0) {state->State=10;return true;}
    void* model=game::Get_Hierarchy_Model(object->Unknown2A0);if(!model) {state->State=10;return true;}
    Position_ZW facing;std::memcpy(&facing,&object->Unknown84,sizeof(facing));
    const auto owner=object->OwnerIndex;const auto ground_count=record->Type->Ground.ActiveCount;
    auto remaining=ground_count>0 ? ground_count:record->Type->Space.ActiveCount;
    if(!remaining) {state->State=10;return true;}
    remaining-=state->Deployed;foundation::free_dynamic_vector_storage(&state->Created);
    for(std::int32_t i=0;i<bone_count;++i) {
        const auto bone=Find_Owner_String_Index_RW(model,record->Bones.First[i].c_str());if(bone<0) continue;
        Matrix_ZW matrix;alHModel_Copy_Matrix_NF(model,bone,&matrix);
        Position_ZW position={matrix.Values[0][3],matrix.Values[1][3],matrix.Values[2][3]};
        auto& types=ground_count>0 ? record->Type->Ground:record->Type->Space;
        auto* created=static_cast<GameObjectClass*>(Create_Object_ZI(Registry_ZW(),types.Vector[i].Type,owner,&position,&facing,1,0));
        void* behavior=Object_Interface_ZW(created,1);
        // Signature from call site 0x140590a25, slot 64: only RCX defined;
        // RDX holds the vtable scratch, no return used.
        if(behavior) (*reinterpret_cast<void(***)(void*)>(behavior))[64](behavior);
        Append_Deployment_ZW(&state->Created,created);++state->Deployed;
        Attach_Signal_If_Present_QP(statics::Signal_Generator(),static_cast<SignalGeneratorClass*>(created),self ? static_cast<Listener_Only_ZW*>(self)->Listener:nullptr,0x28);
        if(!Change_Object_Animation_YF(created,0x5f,0xffff,1,0.0f,1.0f,0,0,0,0)) Change_Object_Animation_YF(created,0,0xffff,1,0.0f,1.0f,0,0,0,0);
        Position_ZW translation={0,0,0};Attach_To_Parent_XN(created,object,static_cast<std::uint32_t>(bone),&translation.X);created->Flags3A2|=2;
        if(--remaining==0) break;
    }
    state->State=5;return true;
}
REIMPL_REPLACE(0x140590730,leaf::Deploy_Objects_At_Bones_ZW);
}

namespace {
struct Pursuit_Type_ZW { std::uint8_t Pad[0x6a]; std::uint8_t Moving; std::uint8_t Pad6b[0x319]; float Acceleration; };
ZW_FIELD(Pursuit_Type_ZW,Moving,0x6a); ZW_FIELD(Pursuit_Type_ZW,Acceleration,0x384);
struct Pursuit_Locomotor_ZW { std::uint8_t Pad[0x1f0]; void* Formation; };
ZW_FIELD(Pursuit_Locomotor_ZW,Formation,0x1f0);
struct Pursuit_AI_ZW { std::uint8_t Pad[0x24]; std::uint8_t Pursuing; std::uint8_t Pad25[3]; Position_ZW Position; std::int32_t Refresh; };
ZW_FIELD(Pursuit_AI_ZW,Pursuing,0x24); ZW_FIELD(Pursuit_AI_ZW,Position,0x28); ZW_FIELD(Pursuit_AI_ZW,Refresh,0x34);
struct Pursuit_Ticket_ZW { std::uint8_t Pad[0x18]; game_stl::Vector<std::uint8_t> Path; };
ZW_FIELD(Pursuit_Ticket_ZW,Path,0x18);
struct Mode_Frame_ZW { std::uint8_t Pad[0x10]; std::int32_t Frame; };
ZW_FIELD(Mode_Frame_ZW,Frame,0x10);
std::int32_t Current_Frame_ZW() {auto* mode=reinterpret_cast<Mode_Frame_ZW*>(game::Active_Game_Mode());return mode ? mode->Frame:0;}
Pursuit_Type_ZW* Pursuit_Type_Of_ZW(GameObjectClass* object) {return static_cast<Pursuit_Type_ZW*>(leaf::GameObject_Get_Effective_Type_OV(object));}
}
namespace leaf {
void Update_Pursuit_Formation_ZW(void* raw) {
    auto* self=static_cast<Garrison_Behavior_ZW*>(raw);
    auto* locomotor=reinterpret_cast<Pursuit_Locomotor_ZW*>(self->Owner->LocomotorData);
    auto* ai=reinterpret_cast<Pursuit_AI_ZW*>(self->Owner->AIData);
    if(!locomotor || !locomotor->Formation) return;
    std::int32_t attachment=-1;
    auto* target=static_cast<GameObjectClass*>(Find_Queued_Target_CF(locomotor->Formation,&attachment,-1));if(!target) return;
    if(reinterpret_cast<Object_Indices_ZW*>(self->Owner)->Team!=-1 && reinterpret_cast<Object_Indices_ZW*>(target)->Team!=-1) return;
    if(Current_Frame_ZW()<ai->Refresh && !Pursuit_Type_Of_ZW(self->Owner)->Moving) return;
    if(Current_Frame_ZW()>=ai->Refresh) {ai->Pursuing=0;ai->Refresh=Current_Frame_ZW()+150;}
    else if(Pursuit_Type_Of_ZW(self->Owner)->Moving) {
        float stopping=collision::Collision_Type_Speed(Pursuit_Type_Of_ZW(self->Owner),self->Owner);
        if(Pursuit_Type_Of_ZW(self->Owner)->Acceleration>0.0f) stopping=(stopping*stopping)/(Pursuit_Type_Of_ZW(self->Owner)->Acceleration*2.0f);
        if(self->Owner->LocomotorData) {
            auto* ticket=static_cast<Pursuit_Ticket_ZW*>(collision::Collision_Last_Ticket(self->Owner->LocomotorData));
            bool refresh=!ticket;
            if(ticket) {
                auto* position=static_cast<Position_ZW*>(Get_Entry_Clamped(&ticket->Path,static_cast<std::uint32_t>((ticket->Path.Last-ticket->Path.First)/0x34-1)));
                const float y=self->Owner->PositionY-position->Y,x=self->Owner->PositionX-position->X;
                refresh=stopping*stopping>=y*y+x*x;
            }
            if(refresh) {ai->Pursuing=0;ai->Refresh=Current_Frame_ZW()+150;}
        }
    }
    if(!ai->Pursuing) Pick_Low_Threat_Target_WJ(self,target,attachment);
    auto* object=self->Owner;
    if(reinterpret_cast<Object_Indices_ZW*>(object)->Team!=-1) object=reimpl::original<GameObjectClass*(*)(void*)>(0x140405870)(Object_Interface_ZW(object,0x16));
    const float speed=Get_Object_Scale_WI(Pursuit_Type_Of_ZW(object),object);
    const float y=ai->Position.Y-self->Owner->PositionY,x=ai->Position.X-self->Owner->PositionX;
    const bool within=speed*speed>y*y+x*x;
    const bool moving=Pursuit_Type_Of_ZW(self->Owner)->Moving!=0;
    if(!moving && within && ai->Pursuing) {
        if(!locomotor->Formation) return;
        ai->Pursuing=0;
        if(static_cast<std::uint64_t>(foundation::Formation_Member_Count(locomotor->Formation))>1) Remove_Object_From_Formation_ZH(locomotor->Formation,self->Owner);
        auto order=Default_Order_ZW();order.Kind=3;order.Target=target;
        if(attachment!=-1) order.Auxiliary=leaf_c::Vector_Element_Or_Null(reinterpret_cast<leaf_c::DynamicVectorOwner*>(target),attachment);
        Queue_Formation_Command_ZJ(locomotor->Formation,&order);return;
    }
    if(!Pursuit_Type_Of_ZW(self->Owner)->Moving && within) return;
    if(ai->Pursuing) return;
    locomotor=reinterpret_cast<Pursuit_Locomotor_ZW*>(self->Owner->LocomotorData);if(!locomotor || !locomotor->Formation) return;
    ai->Pursuing=1;
    if(static_cast<std::uint64_t>(foundation::Formation_Member_Count(locomotor->Formation))>1) Remove_Object_From_Formation_ZH(locomotor->Formation,self->Owner);
    auto order=Default_Order_ZW();order.Position=ai->Position;order.Flags=4;Queue_Formation_Command_ZJ(locomotor->Formation,&order);
}
REIMPL_REPLACE(0x1404f6470,leaf::Update_Pursuit_Formation_ZW);
}

namespace {
struct Fleet_Definition_ZW { std::uint8_t Pad[0x140]; game_stl::WString Name; std::uint8_t Pad160[0x810]; DynamicVectorClass<Deployment_Item_ZW> Children; };
ZW_FIELD(Fleet_Definition_ZW,Name,0x140); ZW_FIELD(Fleet_Definition_ZW,Children,0x970);
game_stl::WString Copy_Fleet_Name_ZW(const game_stl::WString& source) {
    game_stl::WString result;result.Size=source.Size;
    if(source.Size<8) {std::memcpy(result.Buffer,source.c_str(),16);result.Capacity=7;}
    else {
        auto capacity=source.Size|7ull;if(capacity>0x7ffffffffffffffeull) capacity=0x7ffffffffffffffeull;
        result.Pointer=static_cast<wchar_t*>(leaf::Allocate_Count_Wchars_IY(&result,capacity+1));
        std::memcpy(result.Pointer,source.c_str(),source.Size*2+2);result.Capacity=capacity;
    }
    return result;
}
}
namespace leaf {
void* Create_Galactic_Fleet_ZW(void* raw,void* raw_type,std::int32_t owner,void* position,void* planet) {
    auto* self=static_cast<Garrison_Behavior_ZW*>(raw);auto* type=static_cast<Fleet_Definition_ZW*>(raw_type);
    void* fleet_type=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),foundation::Galactic_Fleet_Type_Name);if(!fleet_type) return nullptr;
    Position_ZW facing={0,0,0};
    auto* fleet=static_cast<GameObjectClass*>(Create_Object_ZI(self->Owner->Mode,fleet_type,owner,position,&facing,1,0));
    void* fleet_behavior=Object_Interface_ZW(fleet,4); // GameObjectClass slot 2; 0x1404006fe.
    const auto number=(*reinterpret_cast<std::int32_t*>(&events::Fleet_Name_Sequence()))++;
    auto* localized=static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_OBJECT_GALACTIC_FLEET"));
    wchar_t buffer[128];Format_Wide_Counted_IY(buffer,128,L"%s %d",localized->c_str(),number);
    game_stl::WString name;name.Buffer[0]=0;name.Size=0;name.Capacity=7;
    Assign_Wide_Text_TC(&name,buffer,std::wcslen(buffer));
    auto copy=Copy_Fleet_Name_ZW(name);Assign_Member_WString_And_Tidy_ST(fleet_behavior,fleet,&copy);
    Attach_Fleet_To_Planet_XL(fleet_behavior,fleet,planet,0,0);Set_Fleet_Tether_Target_YL(fleet_behavior,fleet,nullptr,0);game_stl::Tidy(&name);
    void* squadron_type=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),foundation::Galactic_Squadron_Type_Name);
    auto* squadron=static_cast<GameObjectClass*>(Create_Object_ZI(self->Owner->Mode,squadron_type,owner,position,&facing,1,0));
    void* squadron_behavior=Object_Interface_ZW(squadron,4); // same slot/signature at 0x1404008fd.
    auto temporary=Copy_Fleet_Name_ZW(type->Name);auto assigned=Copy_Fleet_Name_ZW(temporary);
    Assign_Member_WString_And_Tidy_ST(squadron_behavior,squadron,&assigned);Set_Secondary_Record_Link_SB(squadron_behavior,squadron,type);
    const auto children=type->Children.ActiveCount;
    for(std::int32_t i=0;i<children;++i) {
        void* child=Create_Object_ZI(self->Owner->Mode,type->Children.Vector[i].Type,owner,position,&facing,1,0);
        Attach_Team_Member_WE(squadron_behavior,static_cast<Garrison_Behavior_ZW*>(squadron_behavior)->Owner,child);
    }
    Attach_Team_Member_WE(fleet_behavior,static_cast<Garrison_Behavior_ZW*>(fleet_behavior)->Owner,squadron);
    game_stl::Tidy(&temporary);return fleet;
}
REIMPL_REPLACE(0x140400650,leaf::Create_Galactic_Fleet_ZW);
}

namespace {
struct Production_Item_ZW { void* VTable;void* Type;float Scale;std::uint8_t Registry[0x18];std::uint32_t Producer; };
ZW_FIELD(Production_Item_ZW,Type,8); ZW_FIELD(Production_Item_ZW,Scale,0x10); ZW_FIELD(Production_Item_ZW,Registry,0x14); ZW_FIELD(Production_Item_ZW,Producer,0x2c);
struct Production_ZW { game_stl::Vector<Production_Item_ZW*> Queues[2];std::int32_t Player; };
ZW_FIELD(Production_ZW,Queues,0); ZW_FIELD(Production_ZW,Player,0x30);
struct Production_Player_ZW { std::uint8_t Pad[0x62];std::uint8_t Human;std::uint8_t Pad63[5];void* Type;float Credits;std::uint8_t Pad74[0x10];std::int32_t Technology; };
ZW_FIELD(Production_Player_ZW,Human,0x62); ZW_FIELD(Production_Player_ZW,Type,0x68); ZW_FIELD(Production_Player_ZW,Credits,0x70); ZW_FIELD(Production_Player_ZW,Technology,0x84);
struct Production_Type_ZW { std::uint8_t Pad[0xc5];std::uint8_t Technology;std::uint8_t PadC6[2];std::uint8_t Replace;std::uint8_t PadC9[0x997];void* ReplacedType;std::uint8_t PadA68[0x9f8];void* AlternateSound;std::uint8_t Pad1468[0x38];void* Sound;std::uint8_t Pad14a8[0xf0];void* Speech; };
ZW_FIELD(Production_Type_ZW,Technology,0xc5); ZW_FIELD(Production_Type_ZW,Replace,0xc8); ZW_FIELD(Production_Type_ZW,ReplacedType,0xa60); ZW_FIELD(Production_Type_ZW,AlternateSound,0x1460); ZW_FIELD(Production_Type_ZW,Sound,0x14a0); ZW_FIELD(Production_Type_ZW,Speech,0x1598);
struct Production_Transfer_ZW { std::uint8_t Pad[0x30];std::uint8_t Preserve; };
ZW_FIELD(Production_Transfer_ZW,Preserve,0x30);
struct Persistent_Mode_ZW { std::uint8_t Pad[0xb8];void* Persistence; };
ZW_FIELD(Persistent_Mode_ZW,Persistence,0xb8);
void* Persistent_System_ZW() {auto* mode=static_cast<Persistent_Mode_ZW*>(leaf::Find_Next_Mode_Object_PE(engine::modes::Manager_Field<void,0x0>()));return mode ? mode->Persistence:nullptr;}
std::int32_t Player_Count_ZW() {auto* list=::players::Primary_Field<game_stl::Vector<void*>>();return static_cast<std::int32_t>(list->Last-list->First);}
}
namespace leaf {
void Update_Production_Queues_ZW(void* raw) {
    auto* self=static_cast<Production_ZW*>(raw);
    auto* player=static_cast<Production_Player_ZW*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),self->Player));if(!player) return;
    for(std::int32_t queue=0;queue<2;++queue) {
        auto& items=self->Queues[queue];
        for(auto i=static_cast<std::int32_t>(items.Last-items.First)-1;i>=0;--i) {
            auto* item=items.First[i];void* producer=item->Producer==0x3fffff ? nullptr:collision::Find_Object_By_Id(Registry_ZW(),item->Producer);
            if(!Can_Build_Type_VX(self,item->Type,producer,1)) Remove_Production_Item_YB(self,queue+2,i,player->Human==0);
        }
        if(items.First==items.Last) continue;
        auto* item=*items.First;
        if(( ::players::Control_Source_Present<bool, void*>(player)==true && !player->Human) || Flag62_Zero_Or_Global_Byte(player)!=1)
            reimpl::original<void(*)(void*)>(0x140499070)(item);
        else {
            const float price=reimpl::original<float(*)(void*)>(0x140498ec0)(item);
            if(player->Credits>=price) {Player_Add_Credits_NF(player,-price,0);reimpl::original<void(*)(void*)>(0x140499070)(item);}
            else Update_Registry_From_Scale_SA(item);
        }
        if(!reimpl::original<bool(*)(void*)>(0x140498f70)(item)) continue;
        auto* type=static_cast<Production_Type_ZW*>(item->Type);
        Add_Reference_Count_QJ(player,reinterpret_cast<std::uint64_t>(type),1);
        Dispatch_Optional_Signal_UB(statics::Signal_Generator(),player,0x22,reinterpret_cast<std::uintptr_t>(item));
        if(self->Player==Current_Pointer_Field_4C(::players::Primary_Field<void>())) {
            if(type->Speech) Queue_Speech_Event_BQ(audio::Speech_Field<void,0x0>(),type->Speech);
            else if(void* sound=type->Sound ? type->Sound:type->AlternateSound) Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0.0f,0,0);
        }
        if(!leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(type),0x65,-1)) Append_Player_Value_TZ(player,reinterpret_cast<std::uint64_t>(type));
        else {
            auto* producer=static_cast<GameObjectClass*>(collision::Find_Object_By_Id(Registry_ZW(),(*items.First)->Producer));
            if(producer) {
                auto* created=static_cast<GameObjectClass*>(Create_Object_ZI(Registry_ZW(),type,self->Player,&producer->PositionX,&producer->Unknown84,1,0));
                if(created) {
                    auto* transfer=reimpl::original<Production_Transfer_ZW*(*)(void*)>(0x140390740)(producer);transfer->Preserve=0;
                    Attach_And_Detach_Object_RS(transfer,producer,created,0);
                    if(void* persistence=Persistent_System_ZW()) Add_Persistent_Object_ST(persistence,created);
                }
            }
        }
        if(type->Replace==1 && type->ReplacedType) {
            auto* list=static_cast<DynamicVectorClass<GameObjectClass*>*>(Collect_Objects_Of_Type_BQ(Registry_ZW(),type->ReplacedType,nullptr));
            if(list) for(std::int32_t i=0;i<list->ActiveCount;++i) if(auto* object=list->Vector[i]) {
                if(Child_Id_Lookup_Then_Flag_Clear(object,player,0)==true) {
                    if(void* persistence=Persistent_System_ZW()) Remove_Persistent_Tracking_TD(persistence,object);
                    Destroy_Object_ZI(object,1);
                }
            }
        }
        if(type->Technology==1) {
            const auto technology=player->Technology;
            for(std::int32_t i=0;i<Player_Count_ZW();++i) {
                auto* other=static_cast<Production_Player_ZW*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i));
                if(other && Flag_Table_Is_Clear_For_Entry(other,player) && other->Type==player->Type) Set_Technology_Level_YD(other,technology+1,0,0);
            }
        }
        // Signature from call site 0x1404985f4: item slot 1, RCX and EDX=1,
        // result ignored (deleting destructor).
        (*reinterpret_cast<void*(***)(void*,std::uint32_t)>(item))[1](item,1);
        std::memmove(items.First,items.First+1,static_cast<std::size_t>(items.Last-items.First-1)*8);--items.Last;
        if(items.First!=items.Last) Set_Registry_Value_And_Scaled((*items.First)->Registry,(*items.First)->Scale);
    }
}
REIMPL_REPLACE(0x140498170,leaf::Update_Production_Queues_ZW);
}

namespace {
struct Aura_Type_ZW { std::uint8_t Pad[0x1d];std::uint8_t Eligible;std::uint8_t Pad1e[0xea];std::uint8_t Neutral;std::uint8_t Pad109[0x1e8f];float Radius,Modifier;std::uint8_t Pad1fa0[8];void* Effect; };
ZW_FIELD(Aura_Type_ZW,Eligible,0x1d); ZW_FIELD(Aura_Type_ZW,Neutral,0x108); ZW_FIELD(Aura_Type_ZW,Radius,0x1f98); ZW_FIELD(Aura_Type_ZW,Modifier,0x1f9c); ZW_FIELD(Aura_Type_ZW,Effect,0x1fa8);
struct Aura_Player_ZW { std::uint8_t Pad[0x4c];std::int32_t Index;std::uint8_t Pad50[0x18];Aura_Type_ZW* Type; };
ZW_FIELD(Aura_Player_ZW,Index,0x4c); ZW_FIELD(Aura_Player_ZW,Type,0x68);
struct Aura_Owner_ZW { std::uint8_t Pad[0xa0];Effect_Map_ZW Effects; };
ZW_FIELD(Aura_Owner_ZW,Effects,0xa0);
struct Aura_Combat_ZW { std::uint8_t Pad[0x138];Aura_Owner_ZW* Owner;std::uint8_t Pad140[0x5c];std::uint32_t Effect; };
ZW_FIELD(Aura_Combat_ZW,Owner,0x138); ZW_FIELD(Aura_Combat_ZW,Effect,0x19c);
struct Aura_State_ZW { std::uint8_t Pad[0x30];DynamicVectorClass<GameObjectClass*> Objects; };
ZW_FIELD(Aura_State_ZW,Objects,0x30);
struct Aura_Entry_ZW { float Modifier;std::int32_t Expiration;std::uint32_t Hash,Padding;leaf_h::RecordKey Key; };
ZW_FIELD(Aura_Entry_ZW,Modifier,0); ZW_FIELD(Aura_Entry_ZW,Expiration,4); ZW_FIELD(Aura_Entry_ZW,Hash,8); ZW_FIELD(Aura_Entry_ZW,Key,0x10);static_assert(sizeof(Aura_Entry_ZW)==0x30);
struct Effect_Id_ZW { std::uint8_t Pad[0x50];std::uint32_t ID; };
ZW_FIELD(Effect_Id_ZW,ID,0x50);
}
namespace leaf {
void Update_Special_Weapon_Aura_ZW(void* raw) {
    auto* self=static_cast<Garrison_Behavior_ZW*>(raw);const auto owner=self->Owner->OwnerIndex;
    auto* state=reinterpret_cast<Aura_State_ZW*>(self->Owner->SpecialWeaponData);
    const float modifier=std::bit_cast<float>(std::bit_cast<std::uint32_t>(static_cast<Aura_Type_ZW*>(self->Owner->Type)->Modifier)^0x80000000u);
    if(modifier==0.0f) return;
    for(std::int32_t i=0;i<Player_Count_ZW();++i) {
        auto* player=static_cast<Aura_Player_ZW*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i));if(!player) continue;
        bool add=false;
        if((!player->Type || !player->Type->Neutral) && player->Index!=owner && leaf_f::Get_Flag_Is_One(reinterpret_cast<leaf_f::FlagTableOwner*>(player),owner)==true) add=true;
        else if((player->Type && player->Type->Neutral) || leaf_f::Get_Flag_Is_One(reinterpret_cast<leaf_f::FlagTableOwner*>(player),owner)) continue;
        Position_ZW position={self->Owner->PositionX,self->Owner->PositionY,self->Owner->PositionZ};
        void* result=Query_Radius_Objects_VY(Registry_ZW(),-1,player->Index,&position.X,static_cast<Aura_Type_ZW*>(self->Owner->Type)->Radius,0x7fffffff,0);
        DynamicVectorClass<GameObjectClass*> objects;Copy_Pointer_Vector_BS(&objects,result);
        const auto count=objects.ActiveCount;
        for(std::int32_t j=0;j<count;++j) {
            auto* object=objects.Vector[j];if(!object || !static_cast<Aura_Type_ZW*>(object->Type)->Eligible) continue;
            if(add ? (object->Flags3A1&0x40)!=0:(object->Flags3A1&0x40)==0) continue;
            auto* combat=reinterpret_cast<Aura_Combat_ZW*>(object->TacticalCombatantData);if(!combat) continue;
            leaf_h::RecordKey key;leaf_h::Key_Init_From_Source(&key,reinterpret_cast<const leaf_h::RecordSource*>(self->Owner),reinterpret_cast<std::uint64_t>(self),0);
            if(add) {
                auto* entries=static_cast<game_stl::Vector<Aura_Entry_ZW>*>(Tree_Vector_Value_TA(&combat->Owner->Effects,reimpl::at<const std::int32_t>(0x1408ad4a4)));
                if(static_cast<std::uint64_t>(entries->End-entries->First)<16) Rebuild_Key_Vector_KQ(entries,16);
                Aura_Entry_ZW entry;entry.Modifier=modifier;entry.Expiration=-1; // 0x140891814 is -1.0, so original duration path stores -1.
                Copy_Object_Key_Record_Entry(&entry.Key,&key);entry.Hash=crc32_bytes_Entry("",0,0);
                if(entries->Last!=entries->End) {
                    entries->Last->Modifier=entry.Modifier;entries->Last->Expiration=entry.Expiration;entries->Last->Hash=entry.Hash;
                    Copy_Object_Key_Record_Entry(&entries->Last->Key,&entry.Key);++entries->Last;
                } else Insert_Key_Triple_TE(entries,entries->Last,&entry);
                Clear_Object_Key_Record(&entry.Key);Clear_Object_Key_Record(&key);
                void* effect=static_cast<Aura_Type_ZW*>(self->Owner->Type)->Effect;
                if(effect) {
                    std::int32_t bone=-1;
                    auto* names=engine::config::Game_Constants_Field<DynamicVectorClass<game_stl::String>,0x119d8>();
                    for(std::int32_t k=0;k<names->ActiveCount;++k) {
                        bone=Find_Owner_String_Index_RW(game::Get_Hierarchy_Model(object->Unknown2A0),names->Vector[k].c_str());if(bone>=0) break;
                    }
                    auto* created=static_cast<Effect_Id_ZW*>(Query_Object_And_Fill(object,effect,bone));if(created) combat->Effect=created->ID;
                }
                Append_Deployment_ZW(&state->Objects,object);object->Flags3A1|=0x40;
                Attach_Signal_If_Present_QP(statics::Signal_Generator(),static_cast<SignalGeneratorClass*>(object),self->Listener,0x28);
            } else {
                const auto removed=static_cast<std::uint8_t>(Erase_Matching_Key_Records_TX(&combat->Owner->Effects,&key));Clear_Object_Key_Record(&key);
                if(!removed) continue;
                object->Flags3A1&=0xbf;
                if(combat->Effect!=0x3fffff) {if(void* effect=collision::Find_Object_By_Id(Registry_ZW(),combat->Effect)) Destroy_Object_ZI(effect,1);combat->Effect=0x3fffff;}
                // Signature from call site 0x14061c4a6, slot 16: RCX self,
                // RDX owner and R8 affected object; no return read.
                (*reinterpret_cast<void(***)(void*,void*,void*)>(self))[16](self,self->Owner,object);
                Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),static_cast<SignalGeneratorClass*>(object),self->Listener,0x28);
            }
        }
        foundation::free_dynamic_vector_storage(&objects);
    }
}
REIMPL_REPLACE(0x14061bec0,leaf::Update_Special_Weapon_Aura_ZW);
}

namespace {
struct Startup_Player_ZW { std::uint8_t Pad[0x28];game_stl::WString Name;std::int32_t Slot,Index;std::uint32_t Unknown50;std::int32_t Team;std::uint8_t Pad58[0x10];game_stl::String* Faction;float Credits;std::uint8_t Pad74[0x234];DynamicVectorClass<void*> Companies; };
ZW_FIELD(Startup_Player_ZW,Name,0x28); ZW_FIELD(Startup_Player_ZW,Slot,0x48); ZW_FIELD(Startup_Player_ZW,Team,0x54); ZW_FIELD(Startup_Player_ZW,Faction,0x68); ZW_FIELD(Startup_Player_ZW,Credits,0x70); ZW_FIELD(Startup_Player_ZW,Companies,0x2a8);
struct Startup_Registry_ZW { std::uint8_t Pad[0x40];Reference_Node_ZW Head;std::uint8_t Pad60[0x3f0];DynamicVectorClass<GameObjectClass*> Markers; };
ZW_FIELD(Startup_Registry_ZW,Head,0x40); ZW_FIELD(Startup_Registry_ZW,Markers,0x450);
struct Startup_Map_ZW { std::uint8_t Pad[0x288];Position_ZW* Orientations; };
ZW_FIELD(Startup_Map_ZW,Orientations,0x288);
struct Startup_Mode_ZW { std::uint8_t Pad[0x20];Startup_Map_ZW* Map;std::uint8_t Pad28[0x98];GameObjectClass* Selected; };
ZW_FIELD(Startup_Mode_ZW,Map,0x20); ZW_FIELD(Startup_Mode_ZW,Selected,0xc0);
struct Startup_Index_ZW { std::uint8_t Pad[0x343];std::int8_t Marker; };
ZW_FIELD(Startup_Index_ZW,Marker,0x343);
}
namespace leaf {
void Create_Starting_Skirmish_Forces_ZW(void* raw,std::int32_t player_id,std::uint8_t team_markers) {
    auto* self=static_cast<Startup_Mode_ZW*>(raw);
    auto* player=static_cast<Startup_Player_ZW*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),player_id));
    gameobject::Batch_Operation_Flag()=1;
    if(player) {
        Debug_Printf("Creating_Starting_Forces_For_Skirmish(%d) : %S\012",player_id,player->Name.c_str());
        auto* registry=static_cast<Startup_Registry_ZW*>(Registry_ZW());registry->Markers.ActiveCount=0;
        for(auto* node=registry->Head.Next;node!=&registry->Head;node=node->Next) {
            auto* object=Reference_Object_ZW(node);
            if(object->OwnerIndex!=-1 && reinterpret_cast<Startup_Index_ZW*>(object)->Marker!=-1) {
                Append_Deployment_ZW(&registry->Markers,object);if(registry->Markers.ActiveCount>=0x7fffffff) break;
            }
        }
        const auto& all = registry->Markers;
        std::vector<GameObjectClass*> markers;
        char marker_name[1024];
        if(team_markers) {
            if(player->Team!=-1) {
                const auto index=reimpl::original<std::int32_t(*)(void*,std::int32_t)>(0x140294cc0)(::players::Primary_Field<void>(),player_id);
                Debug_Printf("PlayerID %d (%ls) is index %d within his team\012",player_id,player->Name.c_str(),index);
                Format_Narrow_Unbounded_Flagged_IY(marker_name,"TEAM_%02d_SPAWN_POINT_MARKER",player->Team);
                std::int32_t found=0;
                for(std::int32_t i=0;i<all.ActiveCount;++i) if(auto* object=all.Vector[i]) {
                    if(foundation::Compare_Case_Insensitive(Object_Name_ZW(object),marker_name)==0) {
                        if(found==index) {
                            markers.push_back(object);
                            break;
                        }
                        ++found;
                    }
                }
            }
        } else {
            const auto index=reimpl::original<std::int32_t(*)(void*,std::int32_t)>(0x140294c60)(::players::Primary_Field<void>(),player_id);
            Debug_Printf("PlayerID %d is index %d within his faction (%s)\012",player_id,index,player->Faction->c_str());
            Format_Narrow_Unbounded_Flagged_IY(marker_name,"PLAYER_%d_SPAWN_POINT_MARKER",index);
            const auto count=all.ActiveCount;
            for(std::int32_t i=0;i<count;++i) {
                auto* object=all.Vector[i];
                if (foundation::Compare_Case_Insensitive(Object_Name_ZW(object), marker_name) == 0) {
                    auto* other=static_cast<Startup_Player_ZW*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),object->OwnerIndex));
                    if((other ? other->Faction:nullptr)==player->Faction) markers.push_back(object);
                }
            }
        }
        if(!markers.empty()) {
            if(player_id==Current_Pointer_Field_4C(::players::Primary_Field<void>()) && !self->Selected) self->Selected=markers[0];
            std::memcpy(&self->Map->Orientations[player->Slot],&markers[0]->Unknown84,12);
            std::size_t marker=0;
            for(std::int32_t i=0;i<player->Companies.ActiveCount;++i) if(void* type=player->Companies.Vector[i]) {
                auto* current=static_cast<Startup_Player_ZW*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),player_id));if(!current) continue;
                auto* location=markers[marker];bool placed=false;
                if(location) {
                    Position_ZW position={location->PositionX,location->PositionY,location->PositionZ},orientation;
                    std::memcpy(&orientation,&location->Unknown84,12);
                    placed=Create_Type_Members_ZI(self,type,&position,&orientation,player_id,nullptr,nullptr,0,0,1);
                }
                if(placed) {if(++marker>=markers.size()) marker=0;}
                else Debug_Printf("Player %d has insufficient credits (has %g needs %d) to place starting company %s!\012",player_id,static_cast<double>(current->Credits),Int32_9F8_Or_9FC_Entry(type),static_cast<Type_Name_ZW*>(type)->Name.c_str());
            }
        }
    }
    gameobject::Batch_Operation_Flag()=0;
}
REIMPL_REPLACE(0x1402a4fc0,leaf::Create_Starting_Skirmish_Forces_ZW);
}

#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_za/leaf_api_za.hpp"
#include "game/behaviors/simple_i/team_behavior.hpp"
namespace {
// ReferenceListClass<GameObjectClass>, vtable RTTI 0x14085b948;
// constructor stores at 0x14058fc00..0x14058fc55.
struct Deployment_List_ZW {
    void* VTable; Reference_Node_ZW Head; std::uint64_t Unused28;
    std::int32_t Count; std::int32_t Increment; std::int32_t Index;
    std::uint32_t Padding3c; Reference_Node_ZW* Current;
};
ZW_FIELD(Deployment_List_ZW,Head,8); ZW_FIELD(Deployment_List_ZW,Unused28,0x28);
ZW_FIELD(Deployment_List_ZW,Count,0x30); ZW_FIELD(Deployment_List_ZW,Increment,0x34);
ZW_FIELD(Deployment_List_ZW,Index,0x38); ZW_FIELD(Deployment_List_ZW,Current,0x40);
static_assert(sizeof(Deployment_List_ZW)==0x48);
void Initialize_Deployment_List_ZW(Deployment_List_ZW* list) {
    reimpl::use_original_vtable(list,0x14085b948);
    list->Head.Previous=&list->Head;list->Head.Next=&list->Head;
    list->Head.Unused=nullptr;list->Head.Member=nullptr;list->Unused28=0;
    list->Count=0;list->Increment=1;list->Index=-999;list->Current=nullptr;
}
void Release_Deployment_List_ZW(Deployment_List_ZW* list) {
    reimpl::use_original_vtable(list,0x14085b948);
    while(list->Head.Next!=&list->Head) {
        if(!Reference_Object_ZW(list->Head.Next)) break;
        void* ignored;
        if(void* member=leaf::Take_First_Membership(list,&ignored)) {
            auto* object=static_cast<std::uint8_t*>(member)-0x18;
            // Signature from call sites 0x1405904e1/0x140590602:
            // ReferenceList release slot 1 has only RCX defined.
            Lua_Release_ZW(object);
        }
    }
    leaf::Set_Generic_Multi_Linked_List_Vtable_RW(list);
}
void Add_Deployment_Reference_ZW(Deployment_List_ZW* list,GameObjectClass* object) {
    auto* member=object ? reinterpret_cast<std::uint8_t*>(object)+0x18 : nullptr;
    if(leaf::Attach_Intrusive_Membership_BP(list,member,1)) {
        // Signature from call sites 0x14058ff65/0x14059013a/0x1405902db:
        // GameObject reference slot 0 has only RCX defined.
        Lua_AddRef_ZW(object);
    }
}
}
namespace leaf {
bool Regroup_Deployment_ZW(void* behavior,void* animated_object) {
    auto* self=static_cast<Garrison_Behavior_ZW*>(behavior);
    auto* state=reinterpret_cast<Deployment_State_ZW*>(self->Owner->DeployTroopersData);
    if(!state) return false;
    auto* record=static_cast<Deployment_Record_ZW*>(Scan_Records_From_Index_Entry(self->Owner,0x26));
    if(!record || !record->Type) {state->State=10;return true;}
    auto* deployment_type=record->Type;
    Deployment_List_ZW all;Initialize_Deployment_List_ZW(&all);
    foundation::free_dynamic_vector_storage(&state->Created);
    DynamicVectorClass<GameObjectClass*> owners={};std::uint8_t selected=0;
    while(state->Pending.ActiveCount!=0) {
        auto* object=state->Pending.Vector[0];
        // The original deliberately leaves a null first entry in place.
        if(!object) continue;
        Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),static_cast<SignalGeneratorClass*>(object),self->Listener,0x28);
        selected|=static_cast<std::uint8_t>(reimpl::original<bool(*)(void*)>(0x14039b090)(object));
        ::leaf::Notify_Child_If_Flag_38_Entry(object,object->OwnerIndex);
        auto* team=Object_Interface_ZW(object,0x16);
        if(team) while(collision::Interface_Member_Count(team)!=0) {
            auto* child=static_cast<GameObjectClass*>(collision::Interface_Member_At(team,0));
            auto* player=static_cast<GameObjectClass*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),child->OwnerIndex));
            bool found=false;
            if(owners.Vector) for(std::int32_t i=0;i<owners.ActiveCount;++i) if(owners.Vector[i]==player) {found=true;break;}
            if(!found) Append_Deployment_ZW(&owners,player);
            static_cast<TeamBehaviorClass*>(team)->TeamBehaviorClass::Remove_Team_Member(child);
            Append_Deployment_ZW(&state->Created,child);Add_Deployment_Reference_ZW(&all,child);
            selected|=static_cast<std::uint8_t>(reimpl::original<bool(*)(void*)>(0x14039b090)(child));
            ::leaf::Notify_Child_If_Flag_38_Entry(child,child->OwnerIndex);
            Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),static_cast<SignalGeneratorClass*>(child),self->Listener,0x28);
        }
        Remove_First_Vector_Pointer_BV(&state->Pending,&object);
    }
    bool failed=false;
    if(state->Created.ActiveCount>0 && owners.ActiveCount>0) for(std::int32_t owner=0;owner<owners.ActiveCount;++owner) {
        Deployment_List_ZW members;Initialize_Deployment_List_ZW(&members);
        for(std::int32_t i=0;i<state->Created.ActiveCount;++i) {
            auto* object=state->Created.Vector[i];
            if(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),object->OwnerIndex)==owners.Vector[owner]) Add_Deployment_Reference_ZW(&members,object);
        }
        DynamicVectorClass<GameObjectClass*> output={};reimpl::use_original_vtable(&output,0x140800488);
        void* team=Create_Team_From_List_ZL(Registry_ZW(),&members,deployment_type,0,&output);
        if(!team || output.ActiveCount<1) {
            state->State=10;foundation::free_dynamic_vector_storage(&output);
            Release_Deployment_List_ZW(&members);failed=true;break;
        }
        Position_ZW sum={0,0,0};
        for(std::int32_t i=0;i<output.ActiveCount;++i) {
            auto* object=output.Vector[i];Append_Deployment_ZW(&state->Coordinators,object);
            Attach_Signal_If_Present_QP(statics::Signal_Generator(),object ? static_cast<SignalGeneratorClass*>(object) : nullptr,self->Listener,0x28);
            object->Flags3A2|=2;Add_Deployment_Reference_ZW(&all,object);
            sum.X+=object->PositionX;sum.Y+=object->PositionY;sum.Z+=object->PositionZ;
            if(selected) reimpl::original<void(*)(void*,std::int32_t)>(0x1403a6b30)(object,object->OwnerIndex);
        }
        const float inverse=1.0f/static_cast<float>(output.ActiveCount);
        Position_ZW center={sum.X*inverse,sum.Y*inverse,sum.Z*inverse},point;
        // 0x14059009c RIP target 0x14085c070 = 2500.0f.
        Find_Free_Position_ZA(Registry_ZW(),&center.X,&point.X,state->Created.Vector[0]->Type,2500.0f,0.0f,nullptr);
        auto order=Default_Order_ZW();order.Position=point;order.Flags=4;
        Move_Object_List_ZL(Registry_ZW(),&all,&point.X,&order,0,0);
        foundation::free_dynamic_vector_storage(&output);Release_Deployment_List_ZW(&members);
    }
    if(!failed) {
        foundation::free_dynamic_vector_storage(&state->Created);foundation::free_dynamic_vector_storage(&state->Pending);
        state->Deployed=0;Change_Object_Animation_YF(animated_object,0x62,0xffff,0,0.0f,1.0f,0,0,0,0);state->State=8;
    }
    foundation::free_dynamic_vector_storage(&owners);Release_Deployment_List_ZW(&all);return true;
}
REIMPL_REPLACE(0x14058fb80,leaf::Regroup_Deployment_ZW);
}

#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_th/leaf_api_th.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
namespace {
// PlanDefinitionClass, constructor 0x14066ec20; fields consumed at
// 0x1404e77ac..0x1404e7ce2. Original member names inferred from script keys.
struct Plan_Definition_ZW {
    std::uint8_t Pad[0x10];game_stl::Vector<void*> Categories;
    game_stl::Vector<void*> TaskForces;game_stl::String Name;
    std::uint8_t Pad60[0x48];std::uint8_t Magic;std::uint8_t Stealing;
    std::uint8_t IgnoreTarget;std::uint8_t PaddingAB;float AdditionalCost;
    float MinimumCost;std::uint8_t TaskFlag;std::uint8_t PaddingB5[3];
    game_stl::Vector<std::uint64_t> RequiredCategories;
    std::uint8_t AllowFree;std::uint8_t AllowEngaged;std::uint8_t PaddingD2[2];float FailureAdjust;
};
ZW_FIELD(Plan_Definition_ZW,Categories,0x10);ZW_FIELD(Plan_Definition_ZW,TaskForces,0x28);
ZW_FIELD(Plan_Definition_ZW,Name,0x40);ZW_FIELD(Plan_Definition_ZW,Magic,0xa8);
ZW_FIELD(Plan_Definition_ZW,Stealing,0xa9);ZW_FIELD(Plan_Definition_ZW,IgnoreTarget,0xaa);
ZW_FIELD(Plan_Definition_ZW,AdditionalCost,0xac);ZW_FIELD(Plan_Definition_ZW,MinimumCost,0xb0);
ZW_FIELD(Plan_Definition_ZW,TaskFlag,0xb4);ZW_FIELD(Plan_Definition_ZW,RequiredCategories,0xb8);
ZW_FIELD(Plan_Definition_ZW,AllowFree,0xd0);ZW_FIELD(Plan_Definition_ZW,AllowEngaged,0xd1);
ZW_FIELD(Plan_Definition_ZW,FailureAdjust,0xd4);
struct Plan_Script_ZW {std::uint8_t Pad[0x68];game_stl::String Name;};
ZW_FIELD(Plan_Script_ZW,Name,0x68);
struct Plan_Manager_ZW {void* VTable;std::uint8_t Definitions[0x48];};
ZW_FIELD(Plan_Manager_ZW,Definitions,8);
struct Plan_Task_ZW {std::uint8_t Pad[0x48];std::uint8_t Flag;};
ZW_FIELD(Plan_Task_ZW,Flag,0x48);
struct Plan_Map_Record_ZW {game_stl::String Name;void* Definition;};
ZW_FIELD(Plan_Map_Record_ZW,Definition,0x20);static_assert(sizeof(Plan_Map_Record_ZW)==0x28);
bool Plan_Lua_Type_ZW(void* value,std::uintptr_t address) {
    // Signature from call sites 0x1404e794f/0x1404e7b04, Lua slot 4:
    // RCX is the receiver and the full RAX result is a type-chain pointer.
    auto* type=(*reinterpret_cast<Lua_Type_ZW*(***)(void*)>(value))[4](value);
    for(;type;type=type->Parent) if(engine::lua::Type_Matches(type,address)) return true;
    return false;
}
std::int32_t Plan_Count_ZW(const game_stl::Vector<void*>& vector) {
    return static_cast<std::int32_t>((reinterpret_cast<std::intptr_t>(vector.Last)-reinterpret_cast<std::intptr_t>(vector.First))>>3);
}
}
namespace leaf {
bool Load_Directory_Plan_ZW(void* manager,const void* name,std::uint8_t force,bool space) {
 if(!manager||!name||!engine::ai::Goal_Registry_Slot())return false;
 return With_Plan_Script_ZW(name,force,[&](void* script){
  struct References{void* Values[11]{};} refs;
  return engine::lua::With_Cleanup(&refs,+[](void* p)noexcept{auto& r=*static_cast<References*>(p);for(int i=10;i>=0;--i)Lua_Release_ZW(r.Values[i]);},[&]{
   auto* state=*reinterpret_cast<lua50::lua_State**>(static_cast<char*>(script)+0x58);
   engine::lua::With_Target_Recovery(state,[&]{
    const char* keys[]={"Category","TaskForce","IgnoreTarget","MagicPlan","MagicPlanStealing","AdditionalCost","MinimumCost","RequiredCategories","AllowFreeStoreUnits","AllowEngagedUnits","PerFailureContrastAdjust"};
    const std::uintptr_t types[]={0x140a157d0,0x140a15790,0x140a157b0,0x140a157b0,0x140a157b0,0x140a157c0,0x140a157c0,0x140a15790,0x140a157b0,0x140a157b0,0x140a157c0};
    for(unsigned i=0;i<11;++i)refs.Values[i]=Lua_Checked_ZW(Forward_Object58_Flag_Entry(script,const_cast<char*>(keys[i]),0),types[i]);
   });
   if(!refs.Values[0]||!refs.Values[1])return false;
   auto* tasks=static_cast<Lua_List_ZW*>(refs.Values[1]);
   auto* plan=reinterpret_cast<Plan_Definition_ZW*>(Tree_Find_Value_Or_Zero(manager,&static_cast<Plan_Script_ZW*>(script)->Name));
   if(plan&&!force)return false;
   struct Unpublished{void* Plan=nullptr;} pending;
   return engine::lua::With_Cleanup(&pending,+[](void* p)noexcept{engine::ai::Release_Plan_Record(nullptr,static_cast<Unpublished*>(p)->Plan);},[&]{
    if(!plan){void* raw=game_stl::Game_New(0xe0);try{plan=static_cast<Plan_Definition_ZW*>(Construct_Plan_Definition_LB(raw));}catch(...){game_stl::Game_Delete(raw,0xe0);throw;}pending.Plan=plan;engine::ai::Assign_Plan_Name(plan,&static_cast<Plan_Script_ZW*>(script)->Name);}
    double low=0,high=0;if(!engine::ai::Read_Contrast_Settings(static_cast<char*>(static_cast<void*>(plan))+0x60,script,&low,&high))return false;
    *reinterpret_cast<float*>(static_cast<char*>(static_cast<void*>(plan))+0xa0)=static_cast<float>(low);*reinterpret_cast<float*>(static_cast<char*>(static_cast<void*>(plan))+0xa4)=static_cast<float>(high);
    plan->RequiredCategories.Last=plan->RequiredCategories.First;
    if(refs.Values[2])plan->IgnoreTarget=static_cast<Lua_Bool_ZW*>(refs.Values[2])->Value;
    if(refs.Values[3])plan->Magic=static_cast<Lua_Bool_ZW*>(refs.Values[3])->Value;
    if(refs.Values[4])plan->Stealing=static_cast<Lua_Bool_ZW*>(refs.Values[4])->Value;
    if(refs.Values[5])plan->AdditionalCost=static_cast<float>(std::bit_cast<double>(static_cast<Lua_Number_ZW*>(refs.Values[5])->Bits));
    if(refs.Values[6])plan->MinimumCost=static_cast<float>(std::bit_cast<double>(static_cast<Lua_Number_ZW*>(refs.Values[6])->Bits));
    if(refs.Values[8])plan->AllowFree=static_cast<Lua_Bool_ZW*>(refs.Values[8])->Value;
    if(refs.Values[9])plan->AllowEngaged=static_cast<Lua_Bool_ZW*>(refs.Values[9])->Value;
    if(refs.Values[10])plan->FailureAdjust=static_cast<float>(std::bit_cast<double>(static_cast<Lua_Number_ZW*>(refs.Values[10])->Bits));
    // A force reload retains recovered incremental mutation, including category appends.
    auto* text=static_cast<Lua_String_ZW*>(refs.Values[0]);game_stl::String buffer{};buffer.Capacity=15;
    engine::lua::With_Cleanup(&buffer,engine::lua::Tidy_String,[&]{
     Assign_String_TA(&buffer,text->Text.c_str(),text->Text.Size);char* token=foundation::Tokenize(const_cast<char*>(buffer.c_str()),"|");
     while(token){engine::ai::Append_Plan_Goal(plan,Trim_Text_TLS_UT(token));token=foundation::Tokenize(nullptr,"|");}
    });
    if(!Plan_Count_ZW(plan->Categories))return false;
    Clear_Task_Force_Definitions_NS(plan);std::uint32_t sum=0;
    for(std::int32_t i=0;i<Plan_Count_ZW(tasks->Items);++i){
     void* item=tasks->Items.First[i];if(!item||!Plan_Lua_Type_ZW(item,0x140a15790))continue;
     auto* input=static_cast<Lua_List_ZW*>(item);if(!input->Items.size()||!input->Items.First[0]||!Plan_Lua_Type_ZW(input->Items.First[0],0x140a157d0))return false;
     void* raw=game_stl::Game_New(0xc0);void* task=nullptr;try{task=Construct_Task_Force_Definition_XV(raw,item);}catch(...){game_stl::Game_Delete(raw,0xc0);throw;}
     Lua_AddRef_ZW(task);
     engine::lua::With_Reference(task,[&]{
      if(plan->TaskForces.Last==plan->TaskForces.End)Insert_Reference_SV(&plan->TaskForces,plan->TaskForces.Last,&task);
      else{Lua_AddRef_ZW(task);*plan->TaskForces.Last++=task;}
      sum+=static_cast<std::uint32_t>(engine::ai::Sum_Task_Sizes(task));plan->TaskFlag=static_cast<Plan_Task_ZW*>(task)->Flag;
     });
    }
    if(!Plan_Count_ZW(plan->TaskForces))return false;
    for(std::int32_t i=0;i<Plan_Count_ZW(plan->TaskForces);++i)engine::ai::Normalize_Task_Sizes(plan->TaskForces.First[i],static_cast<std::int32_t>(sum));
    if(auto* required=static_cast<Lua_List_ZW*>(refs.Values[7])){
     void* registry=foundation::Object_Bitfield_Slot(foundation::Object_Bitfield::Category);if(!registry)return false;
     for(std::int32_t i=0;i<Plan_Count_ZW(required->Items);++i){void* item=required->Items.First[i];if(!item||!Plan_Lua_Type_ZW(item,0x140a157d0))continue;std::uint64_t value=0;
      // Each entry is required. Within an entry the marshaller accepts
      // any selected category bit. Preserve exact names and never publish
      // a partial requirement when a constituent is unknown.
      const auto& expression=static_cast<Lua_String_ZW*>(item)->Text;
      if(!foundation::Lookup_UInt64_Enum(registry,&expression,&value)){
       if(!space||!std::strchr(expression.c_str(),'|')||!foundation::Parse_UInt64_Mask(registry,&expression,&value)||!value)continue;
       if(engine::development::Background()&&engine::development::Environment("EAW_FORK_SCOUT_ROUNDTRIP")=="1")
        std::fprintf(stderr,"Fork plan category mask: plan=%.96s index=%d mask=%llu\n",plan->Name.c_str(),i,value);
      }
      auto& v=plan->RequiredCategories;
      if(v.Last==v.End)Insert_Qword_Vector_TB(&v,v.Last,&value);
      else *v.Last++=value;
     }
    }
    if(pending.Plan){if(!engine::ai::Insert_Proposal_Value(manager,&plan->Name,plan))return false;pending.Plan=nullptr;}
    return true;
   });
  });
 });
}
bool Load_Plan_Definition_ZW(void* manager,const void* name,std::uint8_t force) {
 return Load_Directory_Plan_ZW(manager,name,force,false);
}
REIMPL_REPLACE(0x1404e7170,leaf::Load_Plan_Definition_ZW);
}
