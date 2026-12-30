#include "game/simulation/type_index.hpp"
#include "game/application/development_session.hpp"
#include <memory_resource>
#include <vector>
#include "game/saves/damage_tick.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/leaf/leaf_aba/leaf_api_aba.hpp"
#include "game/leaf/leaf_af/leaf_api_af.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/core/folded_stubs.hpp"
#include "game/leaf/leaf_s/leaf_api_s.hpp"
#include "game/foundation/last_formation_order.hpp"
#include "game/gameobject/go_c/position_query.hpp"
#include "game/lua/script/binding_names.hpp"
#include "game/render/model_link.hpp"
#include "game/statics/model_slot_settings.hpp"
#include <cmath>
#include "game/statics/static_templates.hpp"
#include "game/collision/collision_common.hpp"
#include "game/foundation/movement_order_fallback.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/players/index_lookup.hpp"
#include "game/ui/targeting_lines.hpp"
#include "game/render/scene_root.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/players/default_registry.hpp"
#include "game/ability/callbacks.hpp"
#include "game/lua/script/callback_names.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/events/fleet_runtime.hpp"
#include "game/render/radar_database.hpp"
#include "game/render/terrain_decal_database.hpp"
#include "game/config/game_constants.hpp"
#include "game/simulation/random_state.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/gameobject/delayed_damage.hpp"
#include "game/render/renderable.hpp"
#include "game/visibility/fog_state.hpp"
#include "game/modes/manager.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/render/hardware_detection.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/profile/player_profile.hpp"
#include "game/render/graphics_profiles.hpp"
#include "game/localization/database.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_zy/leaf_api_zy.hpp"
#include "game/leaf/leaf_gl/leaf_api_gl.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_zh/leaf_api_zh.hpp"
#include "game/leaf/leaf_zj/leaf_api_zj.hpp"
#include "game/leaf/leaf_zl/leaf_api_zl.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/ability/slice_return.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_vc/leaf_api_vc.hpp"
#include "game/leaf/leaf_vh/leaf_api_vh.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
#include "game/leaf/leaf_zs/leaf_api_zs.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_zq/leaf_api_zq.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_xb/leaf_api_xb.hpp"
#include "game/leaf/leaf_xc/leaf_api_xc.hpp"
#include "game/leaf/leaf_yv/leaf_api_yv.hpp"
#include "game/leaf/leaf_yw/leaf_api_yw.hpp"
#include "game/leaf/leaf_zm/leaf_api_zm.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_ck/leaf_api_ck.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/leaf/leaf_ya/leaf_api_ya.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include <bit>
#include <cstring>
#include <intrin.h>
#include <cstddef>
#include <cstdint>
namespace {
// MoveActionClass: owner +a0, duration +cc, and begin-action flags.
struct MoveAction_ZY {
    std::uint8_t Pad00[0xa0];
    GameObjectClass* Object;
    std::uint8_t PadA8[0x24];
    float Duration;
    std::uint8_t PadD0[0x14];
    std::uint8_t ChangeState;
    std::uint8_t ResetState;
    std::uint8_t PadE6[2];
    std::uint8_t Stop;
};
static_assert(offsetof(MoveAction_ZY,Object)==0xa0);
static_assert(offsetof(MoveAction_ZY,Duration)==0xcc);
static_assert(offsetof(MoveAction_ZY,ChangeState)==0xe4);
static_assert(offsetof(MoveAction_ZY,ResetState)==0xe5);
static_assert(offsetof(MoveAction_ZY,Stop)==0xe8);
struct Runtime_ZY { void** Vtable; std::uint8_t Pad08[0x10]; void* Registry; };
static_assert(offsetof(Runtime_ZY,Registry)==0x18);
Runtime_ZY* Runtime_ZY_Get() { return *engine::modes::Manager_Field<Runtime_ZY*,0x38>(); }
struct AbilityData_ZY { std::uint8_t Pad00[0x2c4]; std::uint32_t ObjectId; };
static_assert(offsetof(AbilityData_ZY,ObjectId)==0x2c4);
struct AbilityObject_ZY { std::uint8_t Pad00[0x100]; AbilityData_ZY* Data; };
static_assert(offsetof(AbilityObject_ZY,Data)==0x100);
struct AudioRecord_ZY { std::uint8_t Pad00[0x1a0]; void* Event; };
static_assert(offsetof(AudioRecord_ZY,Event)==0x1a0);
struct TeamBehavior_ZY { void** Vtable; std::uint8_t Pad08[0x20]; void* Object; };
static_assert(offsetof(TeamBehavior_ZY,Object)==0x28);
}
namespace leaf {
bool MoveActionClass_Begin_ZY(void* self) {
    auto* action=static_cast<MoveAction_ZY*>(self);
    if(action->Object) {
        if(action->ResetState==1) gameobject::Reset_Locomotor_State(action->Object);
        if(action->Duration>0.0f) gameobject::Reset_Locomotor_29C_2A0(action->Object);
        Lock_Current_Orders_ZH(action->Object,0);
        if(action->ChangeState==1) {
            auto* runtime=Runtime_ZY_Get();
            // Signature from call site 1405ea884: rcx only, rax is a pointer, slot 69.
            void* system=reinterpret_cast<void*(*)(void*)>(runtime->Vtable[69])(runtime);
            if(system) Change_Locomotor_State_ZL(action->Object,system,1);
        }
        if(action->Stop==1) {
            // Signature from call site 1405ea8b9: rcx object, edx interface id; slot 2.
            auto table=*reinterpret_cast<void***>(action->Object);
            void* locomotor=reinterpret_cast<void*(*)(void*,std::uint32_t)>(table[2])(action->Object,1);
            if(locomotor) {
                // Signature from call site 1405ea8c7: rcx only; slot 64; rdx is vtable scratch.
                auto slots=*static_cast<void***>(locomotor);
                reinterpret_cast<void(*)(void*)>(slots[64])(locomotor);
            }
        }
    }
    return true;
}
REIMPL_REPLACE(0x1405ea820,leaf::MoveActionClass_Begin_ZY);
bool RadioactiveContaminateAbilityClass_Reset_ZY(void* self,void* object,void* context) {
    auto* owner=static_cast<AbilityObject_ZY*>(object);
    if(owner && owner->Data && owner->Data->ObjectId!=0x3fffff) {
        auto* data=owner->Data;
        void* found=collision::Find_Object_By_Id(Runtime_ZY_Get()->Registry,data->ObjectId);
        if(found) Queue_Object_Removal_ZJ(Runtime_ZY_Get()->Registry,found);
        data->ObjectId=0x3fffff;
    }
    // 14013b7d0 is the folded false stub; retain its call and the original arguments.
    (+[](void*, void*, void*) -> bool { return ::folded::Return_False(); })(self,object,context);
    auto* record=static_cast<AudioRecord_ZY*>(Scan_Records_From_Index_Entry(object,0x32));
    if(record && record->Event) Set_Object_Loop_Audio_BU(object,0,record->Event);
    return true;
}
REIMPL_REPLACE(0x1407127e0,leaf::RadioactiveContaminateAbilityClass_Reset_ZY);
void TeamLocomotorBehaviorClass_Stop_ZY(void* self,std::uint8_t flag) {
    auto* team=static_cast<TeamBehavior_ZY*>(self);
    auto* runtime=Runtime_ZY_Get();
    // Signature from call site 14062f824: rcx runtime, incoming dl flag untouched; rax pointer, slot 69.
    if(runtime && reinterpret_cast<void*(*)(void*,std::uint8_t)>(runtime->Vtable[69])(runtime,flag)) {
        runtime=Runtime_ZY_Get();
        // Signature from call site 14062f839: rcx only, other arguments volatile after the first call.
        void* system=reinterpret_cast<void*(*)(void*)>(runtime->Vtable[69])(runtime);
        Remove_Object_From_Coordinators_NM(system,team->Object);
    }
    Lock_Current_Orders_ZH(team->Object,1);
    // Signature from call site 14062f85c: rcx only, slot 64.
    reinterpret_cast<void(*)(void*)>(team->Vtable[64])(team);
    // Signature from call site 14062f86e: rcx and edx=22, slot 2, rax pointer.
    auto slots=*static_cast<void***>(team->Object);
    void* members=reinterpret_cast<void*(*)(void*,std::uint32_t)>(slots[2])(team->Object,0x16);
    if(!members) return;
    for(std::int32_t i=0;i<collision::Interface_Member_Count(members);++i) {
        void* member=collision::Interface_Member_At(members,i);
        if(!member) continue;
        // Signature from call site 14062f8aa: rcx member and edx=1, slot 2.
        auto table=*static_cast<void***>(member);
        void* locomotor=reinterpret_cast<void*(*)(void*,std::uint32_t)>(table[2])(member,1);
        if(locomotor) {
            // Signature from call site 14062f8bd: rcx locomotor and zero-extended edx flag, slot 82.
            auto vtable=*static_cast<void***>(locomotor);
            reinterpret_cast<void(*)(void*,std::uint32_t)>(vtable[82])(locomotor,flag);
        }
    }
}
REIMPL_REPLACE(0x14062f800,leaf::TeamLocomotorBehaviorClass_Stop_ZY);
}

namespace {
struct Position_ZY { float X,Y,Z; };
struct SummonData_ZY { std::uint8_t Pad00[0x39c]; std::uint32_t TargetId; std::int32_t Frames; Position_ZY Position; };
static_assert(offsetof(SummonData_ZY,TargetId)==0x39c);
static_assert(offsetof(SummonData_ZY,Frames)==0x3a0);
static_assert(offsetof(SummonData_ZY,Position)==0x3a4);
struct SummonObject_ZY { std::uint8_t Pad00[0x50]; std::uint32_t Id; std::uint8_t Pad54[4]; std::int32_t Owner; std::uint8_t Pad5c[0x1c]; Position_ZY Position; std::uint8_t Pad84[0x7c]; SummonData_ZY* Data; };
static_assert(offsetof(SummonObject_ZY,Id)==0x50);
static_assert(offsetof(SummonObject_ZY,Owner)==0x58);
static_assert(offsetof(SummonObject_ZY,Position)==0x78);
static_assert(offsetof(SummonObject_ZY,Data)==0x100);
struct SummonAbility_ZY { std::uint8_t Pad00[0x18]; std::string Name; std::uint8_t Pad38[0xf0]; void* Type; std::uint8_t Pad130[0x60]; float Delay; };
static_assert(offsetof(SummonAbility_ZY,Name)==0x18);
static_assert(offsetof(SummonAbility_ZY,Type)==0x128);
static_assert(offsetof(SummonAbility_ZY,Delay)==0x190);
struct NamedEntry_ZY { void** Entries; std::uint64_t Count; };
static_assert(offsetof(NamedEntry_ZY,Entries)==0);
static_assert(offsetof(NamedEntry_ZY,Count)==8);
struct NamedObject_ZY { std::uint8_t Pad00[0x10]; std::uint32_t Id; };
static_assert(offsetof(NamedObject_ZY,Id)==0x10);
// Movement order fields from 14071def5..14071df5c; copied by 1404f8200.
struct MovementOrder_ZY {
    Position_ZY Position;
    std::uint32_t Reserved0c;
    std::uint64_t Reserved10;
    std::uint32_t OffsetX,OffsetY,OffsetZ;
    std::uint32_t Kind;
    void* Target;
    std::uint64_t Reserved30,Reserved38,Reserved40;
    std::uint32_t Flags48,Mask4c,Reserved50,Weight54,Reserved58,Reserved5c,Flags60;
};
static_assert(offsetof(MovementOrder_ZY,Position)==0);
static_assert(offsetof(MovementOrder_ZY,Reserved0c)==0xc);
static_assert(offsetof(MovementOrder_ZY,Reserved10)==0x10);
static_assert(offsetof(MovementOrder_ZY,OffsetX)==0x18);
static_assert(offsetof(MovementOrder_ZY,OffsetY)==0x1c);
static_assert(offsetof(MovementOrder_ZY,OffsetZ)==0x20);
static_assert(offsetof(MovementOrder_ZY,Kind)==0x24);
static_assert(offsetof(MovementOrder_ZY,Target)==0x28);
static_assert(offsetof(MovementOrder_ZY,Reserved30)==0x30);
static_assert(offsetof(MovementOrder_ZY,Reserved38)==0x38);
static_assert(offsetof(MovementOrder_ZY,Reserved40)==0x40);
static_assert(offsetof(MovementOrder_ZY,Flags48)==0x48);
static_assert(offsetof(MovementOrder_ZY,Mask4c)==0x4c);
static_assert(offsetof(MovementOrder_ZY,Reserved50)==0x50);
static_assert(offsetof(MovementOrder_ZY,Weight54)==0x54);
static_assert(offsetof(MovementOrder_ZY,Reserved58)==0x58);
static_assert(offsetof(MovementOrder_ZY,Reserved5c)==0x5c);
static_assert(offsetof(MovementOrder_ZY,Flags60)==0x60);
MovementOrder_ZY Position_Order_ZY(Position_ZY position) {
    MovementOrder_ZY order;
    order.Position=position; order.Reserved0c=0; order.Reserved10=0;
    order.OffsetX=order.OffsetY=order.OffsetZ=0x5d5e0b6b;
    order.Kind=1; order.Target=nullptr; order.Reserved30=order.Reserved38=order.Reserved40=0;
    order.Flags48=0; order.Mask4c=0x3f; order.Reserved50=0; order.Weight54=0x5d5e0b6b;
    order.Reserved58=order.Reserved5c=0; order.Flags60=0x1000001;
    return order;
}
}
namespace leaf {
bool SummonAbilityClass_Activate_ZY(void* self,void* object,void* target) {
    if(!object || !target || !Check_Target_With_Script_Override(self,object,target,nullptr) ||
       Check_Target_Exclusion_With_Script_Override(self,object,target,nullptr)) return false;
    auto* source=static_cast<SummonObject_ZY*>(object);
    auto* destination=static_cast<SummonObject_ZY*>(target);
    auto* data=source->Data;
    if(!data || data->Frames>0 || data->TargetId!=0x3fffff) return false;
    Refresh_Object_Then_Forward(object);
    data->Position=destination->Position;
    Position_ZY angles;
    Direction_To_Euler_BV(&angles,&source->Position,&destination->Position);
    angles.X=angles.Y=0;
    Set_Object_Position_Pair(object,&angles.X);
    Queue_Object_Removal_ZJ(Runtime_ZY_Get()->Registry,target);
    auto* ability=static_cast<SummonAbility_ZY*>(self);
    float frames=static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*ability->Delay;
    data->Frames=_mm_cvtt_ss2si(_mm_set_ss(frames));
    if(data->Frames<=0) data->Frames=1;
    Position_ZY orientation{0,0,0};
    Create_Object_ZI(Runtime_ZY_Get()->Registry,ability->Type,source->Owner,&data->Position,&orientation,1,0);
    return true;
}
REIMPL_REPLACE(0x14071cde0,leaf::SummonAbilityClass_Activate_ZY);
void SummonAbilityClass_Target_Removed_ZY(void* self,void* object,void* target) {
    if(!object || !target) return;
    auto* source=static_cast<SummonObject_ZY*>(object);
    auto* destination=static_cast<SummonObject_ZY*>(target);
    auto* data=source->Data;
    if(!data) return;
    if(data->TargetId==destination->Id) {
        data->TargetId=0x3fffff;
        data=source->Data;
        if(!data) return;
    }
    auto* ability=static_cast<SummonAbility_ZY*>(self);
    auto* entry=static_cast<NamedEntry_ZY*>(Find_Crc_Keyed_Entry(data,ability->Name));
    if(!entry->Count) return;
    auto* first=static_cast<NamedObject_ZY*>(*entry->Entries);
    if(collision::Find_Object_By_Id(Runtime_ZY_Get()->Registry,first->Id)!=target) return;
    auto order=Position_Order_ZY(destination->Position);
    auto* runtime=Runtime_ZY_Get();
    // Signature from call site 14071df6e: rcx runtime, xmm1 target Y (defined at 14071df12), slot 69.
    void* system=reinterpret_cast<void*(*)(void*,float)>(runtime->Vtable[69])(runtime,destination->Position.Y);
    if(system) {
        void* coordinator=Create_Movement_Coordinator_UA(system);
        if(coordinator) {
            Remove_Object_From_Coordinators_NM(system,target);
            // Signature from call site 14071dfab: rcx coordinator, rdx target, r8d zero; slot 3.
            auto table=*static_cast<void***>(coordinator);
            reinterpret_cast<void(*)(void*,void*,std::uint32_t)>(table[3])(coordinator,target,0);
            Set_Movement_Destination_ZL(coordinator,&order);
        }
    }
    Remove_Named_Object_Effect(self,object,target,0);
}
REIMPL_REPLACE(0x14071de50,leaf::SummonAbilityClass_Target_Removed_ZY);
}

namespace {
struct FleetType_ZY { std::uint8_t Pad00[0x140]; game_stl::WString Name; };
static_assert(offsetof(FleetType_ZY,Name)==0x140);
// Hardware profile local at rsp+50 in 14025db90, through rsp+f0.
struct HardwareProfile_ZY {
    game_stl::String Name;
    std::uint8_t Pad20[8];
    game_stl::Vector<game_stl::String> Names;
    std::uint8_t Measurements[0x48];
    game_stl::Vector<std::uint32_t> Devices;
};
static_assert(offsetof(HardwareProfile_ZY,Name)==0);
static_assert(offsetof(HardwareProfile_ZY,Names)==0x28);
static_assert(offsetof(HardwareProfile_ZY,Measurements)==0x40);
static_assert(offsetof(HardwareProfile_ZY,Devices)==0x88);
static_assert(sizeof(HardwareProfile_ZY)==0xa0);
struct GraphicsDetail_ZY { std::uint8_t Pad00[0x24]; std::int32_t Width,Height; std::uint32_t Detail; };
static_assert(offsetof(GraphicsDetail_ZY,Width)==0x24);
static_assert(offsetof(GraphicsDetail_ZY,Height)==0x28);
static_assert(offsetof(GraphicsDetail_ZY,Detail)==0x2c);
struct HardwareSelection_ZY { std::uint8_t Pad00[0x20]; std::uint32_t Index; };
static_assert(offsetof(HardwareSelection_ZY,Index)==0x20);
}
namespace leaf {
void* Create_Galactic_Fleet_ZY(void*,std::int32_t owner) {
    auto* type=static_cast<FleetType_ZY*>(Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),foundation::Galactic_Fleet_Type_Name));
    if(!type) return nullptr;
    Position_ZY position{0,0,0},orientation{0,0,0};
    void* object=Create_Object_ZI(Runtime_ZY_Get()->Registry,type,owner,&position,&orientation,1,0);
    if(!object) return nullptr;
    // Signature from call site 14029e7d0: rcx object and edx interface id 4; slot 2.
    auto slots=*static_cast<void***>(object);
    void* fleet=reinterpret_cast<void*(*)(void*,std::uint32_t)>(slots[2])(object,4);
    if(!fleet) return object;
    auto* serial=&events::Fleet_Name_Sequence();
    const auto number=*serial;
    *serial=number+1;
    wchar_t text[32];
    Format_Wide_Counted_IY(text,32,L"%s %d",type->Name.c_str(),number);
    game_stl::WString name;
    name.Pointer=nullptr;name.Size=0;name.Capacity=7;
    Assign_Wide_Text_TC(&name,text,std::wcslen(text));
    game_stl::WString copy;
    copy.Pointer=nullptr;copy.Size=0;copy.Capacity=0;
    if(name.Size<8) {
        std::memcpy(copy.Buffer,name.c_str(),16);
        copy.Capacity=7;
    } else {
        auto capacity=name.Size|7;
        if(capacity>0x7ffffffffffffffeULL)capacity=0x7ffffffffffffffeULL;
        copy.Pointer=static_cast<wchar_t*>(Allocate_Count_Wchars_IY(&copy,capacity+1));
        std::memmove(copy.Pointer,name.c_str(),name.Size*2+2);
        copy.Capacity=capacity;
    }
    copy.Size=name.Size;
    Assign_Member_WString_And_Tidy_ST(fleet,object,&copy);
    if(name.Capacity>=8)game_stl::Deallocate_Bytes(name.Pointer,name.Capacity*2+2);
    return object;
}
REIMPL_REPLACE(0x14029e740,leaf::Create_Galactic_Fleet_ZY);
void Select_Automatic_Graphics_Detail_ZY(std::uint8_t changeDisplay) {
    auto* profile=(&player_profile::Global());
    Reset_Index_Block_1ac(profile);
    engine::graphics::Hardware_Profile hardware;
    if(Capture_Hardware_Profile_VC(&hardware) && reinterpret_cast<HardwareSelection_ZY*>(engine::graphics::Selected_Hardware_Profile())) {
        GraphicsDetail_ZY detail;
        if(static_cast<std::uint8_t>(Get_Graphics_Detail_VH((reinterpret_cast<HardwareSelection_ZY*>(engine::graphics::Selected_Hardware_Profile()))->Index,&detail))) {
            Set_Default_Hardware_Options_CU(&detail);
            auto width=engine::graphics::Detected_Desktop().Width;
            auto height=engine::graphics::Detected_Desktop().Height;
            const auto pixels=static_cast<std::int32_t>(static_cast<std::uint32_t>(height)*static_cast<std::uint32_t>(width));
            if(static_cast<double>(pixels)<static_cast<double>(detail.Width)*1.3*static_cast<double>(detail.Height)) {
                detail.Width=width;detail.Height=height;
            }
            *player_profile::Field<std::uint32_t>(&PlayerProfileClass::GraphicsDetail)=(reinterpret_cast<HardwareSelection_ZY*>(engine::graphics::Selected_Hardware_Profile()))->Index;
            *player_profile::Field<std::uint32_t>(&PlayerProfileClass::ScreenAA)=detail.Detail;
            *player_profile::Field<std::int32_t>(&PlayerProfileClass::ScreenWidth)=detail.Width;
            *player_profile::Field<std::int32_t>(&PlayerProfileClass::ScreenHeight)=detail.Height;
            profile->PlayerProfileClass::Save();
            std::int32_t oldWidth,oldHeight;
            Get_Render_Dimensions_LL(reinterpret_cast<std::uint32_t*>(&oldWidth),reinterpret_cast<std::uint32_t*>(&oldHeight),nullptr);
            if(changeDisplay && (oldWidth!=*player_profile::Field<std::int32_t>(&PlayerProfileClass::ScreenWidth) || oldHeight!=*player_profile::Field<std::int32_t>(&PlayerProfileClass::ScreenHeight)))
                Set_Display_Mode_Forward_ZS(*player_profile::Field<std::int32_t>(&PlayerProfileClass::ScreenWidth),*player_profile::Field<std::int32_t>(&PlayerProfileClass::ScreenHeight),-1);
            Apply_Graphics_Detail_WB();
            Format_Hardware_Settings_YF(&detail);
        }
    }

}
REIMPL_REPLACE(0x14025db90,leaf::Select_Automatic_Graphics_Detail_ZY);
}

namespace {
struct SpaceMode_ZY {
    void** Vtable; std::uint8_t Pad08[0x10]; void* Registry;
    std::uint8_t Pad20[0x1b0]; std::uint32_t SkyboxId,BackgroundId;
    std::uint8_t Pad1d8[0x150]; void* Settings;
};
static_assert(offsetof(SpaceMode_ZY,Registry)==0x18);
static_assert(offsetof(SpaceMode_ZY,SkyboxId)==0x1d0);
static_assert(offsetof(SpaceMode_ZY,BackgroundId)==0x1d4);
static_assert(offsetof(SpaceMode_ZY,Settings)==0x328);
struct PlayerRecord_ZY { std::uint8_t Pad00[0x48]; std::int32_t Owner; };
static_assert(offsetof(PlayerRecord_ZY,Owner)==0x48);
// 0x78-byte timed trigger: flags/timers followed by three dynamic vectors.
struct Trigger_ZY {
    std::uint8_t Enabled,Waiting; std::uint8_t Pad02[2]; std::int32_t NextFrame,Delay;
    std::uint8_t Pad0c[0x1c]; std::uint8_t Active; std::uint8_t Pad29[7];
    DynamicVectorClass<SummonObject_ZY*> Sources,Targets;
    DynamicVectorClass<std::uint32_t> Values;
};
static_assert(offsetof(Trigger_ZY,Enabled)==0);
static_assert(offsetof(Trigger_ZY,Waiting)==1);
static_assert(offsetof(Trigger_ZY,NextFrame)==4);
static_assert(offsetof(Trigger_ZY,Delay)==8);
static_assert(offsetof(Trigger_ZY,Active)==0x28);
static_assert(offsetof(Trigger_ZY,Sources)==0x30);
static_assert(offsetof(Trigger_ZY,Targets)==0x48);
static_assert(offsetof(Trigger_ZY,Values)==0x60);
static_assert(sizeof(Trigger_ZY)==0x78);
struct TriggerClock_ZY { std::uint8_t Pad00[0x10]; std::int32_t Frame; };
static_assert(offsetof(TriggerClock_ZY,Frame)==0x10);
struct TriggerOwner_ZY { std::uint8_t Enabled; std::uint8_t Pad01[7]; TriggerClock_ZY* Clock; std::uint8_t Pad10[0x10]; Trigger_ZY* Triggers; std::int32_t Count; };
static_assert(offsetof(TriggerOwner_ZY,Enabled)==0);
static_assert(offsetof(TriggerOwner_ZY,Clock)==8);
static_assert(offsetof(TriggerOwner_ZY,Triggers)==0x20);
static_assert(offsetof(TriggerOwner_ZY,Count)==0x28);
template<class T> void Erase_Trigger_Element_ZY(DynamicVectorClass<T>& vector,std::int32_t index) {
    if(index>=vector.ActiveCount) return;
    const auto count=vector.ActiveCount-index-1;
    if(count>0) {
        if(vector.IsAllocated) std::memmove(vector.Vector+index,vector.Vector+index+1,static_cast<std::size_t>(count)*sizeof(T));
        else for(std::int32_t i=0;i<count;++i)vector.Vector[index+i]=vector.Vector[index+i+1];
    }
    --vector.ActiveCount;
}
}
namespace leaf {
void SpaceModeClass_Create_Backgrounds_ZY(void* self) {
    auto* mode=static_cast<SpaceMode_ZY*>(self);
    if(!mode->Settings) return;
    // Signature from call site 1404d98ee: rcx self only, slot 60.
    reinterpret_cast<void(*)(void*)>(mode->Vtable[60])(mode);
    game_stl::String skybox,background;
    Copy_String_Construct(&skybox,statics::Model_Slot_Skybox_Name(mode->Settings,-1));
    Copy_String_Construct(&background,statics::Model_Slot_Background_Name(mode->Settings,-1));
    if(skybox.Size || background.Size) {
        Position_ZY position{0,0,0};
        void* selected=First_Element_With_Flag_108((&engine::factions::Primary()));
        auto* player=reinterpret_cast<PlayerRecord_ZY*>(leaf_c::Find_By_Key68(::players::Default_Field<leaf_c::KeyedArrayOwner>(),selected));
        const auto owner=player->Owner;
        if(skybox.Size) {
            void* type=Find_Name_Record_String_BX(foundation::Type_Directory_Field<void,0x0>(),reinterpret_cast<const std::string*>(&skybox));
            if(type) {
                Position_ZY orientation;
                orientation.Y=0;
                orientation.X=statics::Model_Slot_Skybox_Angle_X(mode->Settings,-1);
                orientation.Z=statics::Model_Slot_Skybox_Angle_Z(mode->Settings,-1);
                auto* object=static_cast<SummonObject_ZY*>(Create_Object_ZI(mode->Registry,type,owner,&position,&orientation,1,0));
                mode->SkyboxId=object->Id;
            } else {
                mode->SkyboxId=0xffffffff;
                game_stl::String empty;empty.Pointer=nullptr;empty.Size=0;empty.Capacity=15;
                Set_Slot_Name_TX(mode->Settings,&empty,-1);
            }
        }
        if(background.Size) {
            void* type=Find_Name_Record_String_BX(foundation::Type_Directory_Field<void,0x0>(),reinterpret_cast<const std::string*>(&background));
            if(type) {
                Position_ZY orientation;
                orientation.Y=0;
                orientation.X=statics::Model_Slot_Background_Angle_X(mode->Settings,-1);
                orientation.Z=statics::Model_Slot_Background_Angle_Z(mode->Settings,-1);
                auto* object=static_cast<SummonObject_ZY*>(Create_Object_ZI(mode->Registry,type,owner,&position,&orientation,1,0));
                mode->BackgroundId=object->Id;
            } else {
                mode->BackgroundId=0xffffffff;
                game_stl::String empty;empty.Pointer=nullptr;empty.Size=0;empty.Capacity=15;
                Set_Animation_Name_TY(mode->Settings,&empty,-1);
            }
        }
    }
    game_stl::Tidy(&background);
    if(skybox.Capacity>=16)game_stl::Deallocate_Bytes(skybox.Pointer,skybox.Capacity+1);
}
REIMPL_REPLACE(0x1404d98c0,leaf::SpaceModeClass_Create_Backgrounds_ZY);
void Remove_Object_From_Timed_Triggers_ZY(void* self,void* removed) {
    auto* owner=static_cast<TriggerOwner_ZY*>(self);
    if(!owner->Enabled) return;
    const auto count=owner->Count;
    auto* object=static_cast<SummonObject_ZY*>(removed);
    for(std::int32_t i=0;i<count;++i) {
        auto& trigger=owner->Triggers[i];
        if(!trigger.Enabled || !trigger.Active)continue;
        const auto members=trigger.Sources.ActiveCount;
        if(members==0) {trigger.Active=0;continue;}
        for(std::int32_t j=0;j<members;++j) {
            auto* source=trigger.Sources.Vector[j];auto* target=trigger.Targets.Vector[j];
            const auto sourceId=source?source->Id:0x3fffff;
            const auto targetId=target?target->Id:0x3fffff;
            if(object->Id!=sourceId && object->Id!=targetId)continue;
            if(target)Destroy_Object_ZI(target,1);
            Erase_Trigger_Element_ZY(trigger.Sources,j);
            Erase_Trigger_Element_ZY(trigger.Targets,j);
            Erase_Trigger_Element_ZY(trigger.Values,j);
            if(trigger.Sources.ActiveCount==0) {
                Position_ZY origin{0,0,0};
                auto* objects=static_cast<DynamicVectorClass<void*>*>(Filter_Objects_KX(Runtime_ZY_Get()->Registry,0x66,i,-1,&origin.X,0.0f,0x7fffffff,-1));
                if(objects)for(std::int32_t k=0;k<objects->ActiveCount;++k)if(objects->Vector[k])Destroy_Object_ZI(objects->Vector[k],1);
                trigger.NextFrame=static_cast<std::int32_t>(static_cast<std::uint32_t>(owner->Clock->Frame)+static_cast<std::uint32_t>(trigger.Delay));
                trigger.Waiting=0;trigger.Active=0;
            }
            break;
        }
    }
}
REIMPL_REPLACE(0x140492910,leaf::Remove_Object_From_Timed_Triggers_ZY);
}

namespace {
struct PlanWeight_ZY { void* Plan; float Cumulative; std::uint32_t Padding; };
static_assert(sizeof(PlanWeight_ZY)==16);
static_assert(offsetof(PlanWeight_ZY,Plan)==0);
static_assert(offsetof(PlanWeight_ZY,Cumulative)==8);
struct PlanNode_ZY { PlanNode_ZY* Next; void* Previous; void* Plan; std::int32_t Count; };
static_assert(offsetof(PlanNode_ZY,Next)==0);
static_assert(offsetof(PlanNode_ZY,Plan)==0x10);
static_assert(offsetof(PlanNode_ZY,Count)==0x18);
struct PlanServices_ZY { std::uint8_t Pad00[0x28]; void* Owner; std::uint8_t Pad30[0x28]; void* Scorer; };
static_assert(offsetof(PlanServices_ZY,Owner)==0x28);
static_assert(offsetof(PlanServices_ZY,Scorer)==0x58);
struct PlanChooser_ZY { std::uint8_t Pad00[0x28]; PlanServices_ZY* Services; std::uint8_t Pad30[0x20]; PlanNode_ZY* Plans; };
static_assert(offsetof(PlanChooser_ZY,Services)==0x28);
static_assert(offsetof(PlanChooser_ZY,Plans)==0x50);
struct PotentialPlan_ZY { std::uint8_t Pad00[0x10]; void** ReferenceVtable; std::uint8_t Pad18[0x38]; void* Plan; };
static_assert(offsetof(PotentialPlan_ZY,ReferenceVtable)==0x10);
static_assert(offsetof(PotentialPlan_ZY,Plan)==0x50);
struct PlanTarget_ZY { std::uint8_t Pad00[0x48]; std::uintptr_t* Key; std::uint8_t Pad50[0x18]; PotentialPlan_ZY* Selected; };
static_assert(offsetof(PlanTarget_ZY,Key)==0x48);
static_assert(offsetof(PlanTarget_ZY,Selected)==0x68);
void Release_Plan_ZY(PotentialPlan_ZY* plan) {
    // Signatures from 1406baf7c, 1406bb0b5/0cd: rcx is the +10 reference subobject; slot 1.
    reinterpret_cast<void(*)(void*)>(plan->ReferenceVtable[1])(&plan->ReferenceVtable);
}
void Retain_Plan_ZY(PotentialPlan_ZY* plan) {
    // Signatures from 1406bafb7 and 1406bb0c3: rcx +10 reference subobject; slot 0.
    reinterpret_cast<void(*)(void*)>(plan->ReferenceVtable[0])(&plan->ReferenceVtable);
}
}
namespace leaf {
std::uint32_t Choose_Potential_Plan_ZY(void* self,void* context) {
    auto* chooser=static_cast<PlanChooser_ZY*>(self);
    auto* target=static_cast<PlanTarget_ZY*>(context);
    // Private scratch only. No caller retains a weight, and modded lists
    // larger than the inline buffer grow through the default resource.
    alignas(PlanWeight_ZY) std::byte local[16*sizeof(PlanWeight_ZY)];
    std::pmr::monotonic_buffer_resource scratch(local,sizeof(local));
    std::pmr::vector<PlanWeight_ZY> weights(&scratch);
    weights.reserve(16);
    const auto key=*target->Key;
    for(auto* node=chooser->Plans->Next;node!=chooser->Plans;node=node->Next) {
        if(node->Count<=0 || !Vector_Contains_Pointer(node->Plan,key))continue;
        const float score=Ratio_Map64_Lookup_Or_One_GL(chooser->Services->Scorer,reinterpret_cast<std::uintptr_t>(node->Plan));
        const float weight=score+1.0f;
        // comiss zero,weight; jae skips ordered nonpositive values but accepts NaN.
        if(0.0f>=weight)continue;
        const float previous=weights.empty()?0.0f:weights.back().Cumulative;
        weights.push_back({node->Plan,previous+weight,0});
    }
    std::uint32_t result=0;
    if(weights.empty()) {
        if(target->Selected) {Release_Plan_ZY(target->Selected);target->Selected=nullptr;}
    } else {
        auto* storage=game_stl::Game_New(0x210);
        auto* selected=storage?static_cast<PotentialPlan_ZY*>(Construct_PotentialPlan_KT(storage)):nullptr;
        if(selected)Retain_Plan_ZY(selected);
        void* chosen=nullptr;
        const auto count=static_cast<std::int32_t>(weights.size());
        if(count!=0 && !(0.0f>=weights[count-1].Cumulative)) {
            const double sample=static_cast<double>(leaf_h::Random_Float_Between(0.0f,weights[count-1].Cumulative));
            std::uint32_t low=0,high=static_cast<std::uint32_t>(count-1),index=0;
            const auto last=high;
            for(;;) {
                const auto middle=(low+high)>>1;
                const double previous=middle==0?0.0:static_cast<double>(weights[middle-1].Cumulative);
                if(previous>=sample) {
                    if(middle==0)break;
                    high=middle-1;
                } else {
                    // jbe also selects this interval for unordered comparisons.
                    if(!(sample>static_cast<double>(weights[middle].Cumulative))) {index=middle;break;}
                    if(middle>=last) {index=last;break;}
                    low=middle+1;
                }
            }
            chosen=weights[index].Plan;
        }
        selected->Plan=chosen;
        result=static_cast<std::uint8_t>(Initialize_Plan_ZQ(selected,context,chooser->Services->Owner));
        if(result && target->Selected!=selected) {
            if(target->Selected)Release_Plan_ZY(target->Selected);
            target->Selected=selected;Retain_Plan_ZY(selected);
        }
        Release_Plan_ZY(selected);
    }
    return result;
}
REIMPL_REPLACE(0x1406bae50,leaf::Choose_Potential_Plan_ZY);
}

namespace {
struct Script_ZY { void** Vtable; std::uint8_t Pad08[0x11a]; std::uint8_t HasBaseDefinitions; };
static_assert(offsetof(Script_ZY,HasBaseDefinitions)==0x122);
struct Link28_ZY { std::uint8_t Pad00[0x28]; Link28_ZY* Next; };
static_assert(offsetof(Link28_ZY,Next)==0x28);
struct FreeStore_ZY { std::uint8_t Pad00[0x38]; Link28_ZY* Owner; std::uint8_t Pad40[0x40]; Script_ZY* Script; };
static_assert(offsetof(FreeStore_ZY,Owner)==0x38);
static_assert(offsetof(FreeStore_ZY,Script)==0x80);
struct LuaDouble_ZY { void** Vtable; std::int32_t References; std::uint8_t Pad0c[4]; double Value; };
static_assert(offsetof(LuaDouble_ZY,References)==8);
static_assert(offsetof(LuaDouble_ZY,Value)==0x10);
void Release_Script_ZY(Script_ZY* script) {
    // Signature from call sites 1404d3250/32f5/3319/33be: rcx only, slot 1.
    reinterpret_cast<void(*)(void*)>(script->Vtable[1])(script);
}
void Retain_Script_ZY(Script_ZY* script) {
    // Signature from call sites 1404d3265/330a: rcx only, slot 0.
    reinterpret_cast<void(*)(void*)>(script->Vtable[0])(script);
}
LuaDouble_ZY* Zero_Lua_Double_ZY() {
    auto* value=static_cast<LuaDouble_ZY*>(game_stl::Game_New(0x18));
    if(value) {
        value->References=0;
        engine::lua::Initialize_Number_Header(value); // RTTI LuaValue<double,4>.
        value->Value=0;
    }
    return value;
}
}
namespace leaf {
bool FreeStore_Load_Script_ZY(void* self,const char* filename,std::uint8_t create) {
    auto* store=static_cast<FreeStore_ZY*>(self);
    game_stl::String name;
    name.Pointer=nullptr;name.Size=0;name.Capacity=15;
    const auto length=std::strlen(filename);
    Assign_String_TA(&name,filename,length);
    if(create) {
        auto* script=static_cast<Script_ZY*>(Allocate_Named_Lua_Script_ZM(&name));
        if(store->Script!=script) {
            if(store->Script)Release_Script_ZY(store->Script);
            store->Script=script;
            if(script)Retain_Script_ZY(script);
        }
        if(name.Capacity>=16)game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
        Register_Script_Builtins_XB(store->Script);
        Register_Game_Lua_Commands_XC(store->Script);
    } else {
        void* temporary;
        auto** result=Acquire_Pooled_Lua_Script_ZM(&temporary,&name,0);
        auto* script=static_cast<Script_ZY*>(*result);
        if(store->Script!=script) {
            if(store->Script) {Release_Script_ZY(store->Script);script=static_cast<Script_ZY*>(*result);}
            store->Script=script;
            if(script)Retain_Script_ZY(script);
        }
        if(temporary)Release_Script_ZY(static_cast<Script_ZY*>(temporary));
        if(name.Capacity>=16)game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
        if(!store->Script)return false;
        Register_Script_Builtins_XB(store->Script);
        Register_Game_Lua_Commands_XC(store->Script);
        if(store->Script->HasBaseDefinitions) {
            Invoke_Named_Callback_YW(store->Script,&temporary,engine::lua::callback_names::Base_Definitions,nullptr,0);
            if(temporary)Release_Script_ZY(static_cast<Script_ZY*>(temporary));
        }
        Create_Script_Thread_YV(store->Script,engine::lua::callback_names::Main,nullptr,0);
    }
    Forward_Object58_Two_Pointers_Entry(store->Script,self,const_cast<char*>(engine::lua::binding_names::FreeStore));
    void* player=Get_Player_Result_QQ(store->Owner->Next->Next->Next,store->Script);
    Forward_Object58_Two_Pointers_Entry(store->Script,player,const_cast<char*>(engine::lua::binding_names::PlayerObject));
    Forward_Object58_Two_Pointers_Entry(store->Script,Zero_Lua_Double_ZY(),const_cast<char*>(engine::lua::binding_names::LastService));
    Forward_Object58_Two_Pointers_Entry(store->Script,Zero_Lua_Double_ZY(),const_cast<char*>(engine::lua::binding_names::LastUnitService));
    return true;
}
REIMPL_REPLACE(0x1404d31e0,leaf::FreeStore_Load_Script_ZY);
}

namespace {
struct MovingData_ZY { std::uint8_t Pad00[0x260]; std::uint8_t Moving; };
static_assert(offsetof(MovingData_ZY,Moving)==0x260);
struct MovingObject_ZY { std::uint8_t Pad00[0x38]; std::uint8_t Signal; std::uint8_t Pad39[0x6f]; MovingData_ZY* Data; };
static_assert(offsetof(MovingObject_ZY,Signal)==0x38);
static_assert(offsetof(MovingObject_ZY,Data)==0xa8);
struct MembershipNode_ZY { MembershipNode_ZY* Previous; MembershipNode_ZY* Next; std::uint64_t Unknown10; void* Reference; };
static_assert(offsetof(MembershipNode_ZY,Next)==8);
static_assert(offsetof(MembershipNode_ZY,Reference)==0x18);
struct MembershipList_ZY { void* Vtable; MembershipNode_ZY Sentinel; };
static_assert(offsetof(MembershipList_ZY,Sentinel)==8);
struct AttackObject_ZY { std::uint8_t Pad00[0x18]; std::uint8_t Reference; std::uint8_t Pad19[0x322]; std::int8_t Flag33b; std::uint8_t Pad33c[0xc]; std::int8_t Flag348; };
static_assert(offsetof(AttackObject_ZY,Reference)==0x18);
static_assert(offsetof(AttackObject_ZY,Flag33b)==0x33b);
static_assert(offsetof(AttackObject_ZY,Flag348)==0x348);
struct AttackOrder_ZY { void** Vtable; std::uint8_t Pad08[0x38]; std::uint8_t Empty; std::uint8_t Pad41[0xf]; float Weight; std::uint8_t Pad54[2]; std::uint8_t Filter; std::uint8_t Pad57; MembershipList_ZY* Objects; void* Selected; std::uint8_t Pad68[0x20]; std::uint32_t Flags; };
static_assert(offsetof(AttackOrder_ZY,Empty)==0x40);
static_assert(offsetof(AttackOrder_ZY,Weight)==0x50);
static_assert(offsetof(AttackOrder_ZY,Filter)==0x56);
static_assert(offsetof(AttackOrder_ZY,Objects)==0x58);
static_assert(offsetof(AttackOrder_ZY,Selected)==0x60);
static_assert(offsetof(AttackOrder_ZY,Flags)==0x88);
struct CoordinatorObjects_ZY { std::uint8_t Pad00[0x28]; void** First; void** Last; };
static_assert(offsetof(CoordinatorObjects_ZY,First)==0x28);
static_assert(offsetof(CoordinatorObjects_ZY,Last)==0x30);
}
namespace leaf {
void TeamLocomotorBehaviorClass_Finish_Stop_ZY(void* self) {
    auto* team=static_cast<TeamBehavior_ZY*>(self);
    // Signature from 1406303af: rcx object, edx=22; slot 2.
    auto table=*static_cast<void***>(team->Object);
    void* members=reinterpret_cast<void*(*)(void*,std::uint32_t)>(table[2])(team->Object,0x16);
    if(!members)return;
    for(std::int32_t i=0;i<collision::Interface_Member_Count(members);++i) {
        auto* member=static_cast<MovingObject_ZY*>(collision::Interface_Member_At(members,i));
        if(member->Data && member->Data->Moving)return;
    }
    Lock_Current_Orders_ZH(team->Object,0);
    // Signature from 140630422: rcx self only; slot 65.
    reinterpret_cast<void(*)(void*)>(team->Vtable[65])(team);
    auto* object=static_cast<MovingObject_ZY*>(team->Object);
    void* reference=object?&object->Signal:nullptr;
    Dispatch_Optional_Signal_UB(statics::Signal_Generator(),reference,0x19,0);
    auto* runtime=Runtime_ZY_Get();
    // Signature from 1406304bf: rcx runtime only; slot 69.
    void* system=reinterpret_cast<void*(*)(void*)>(runtime->Vtable[69])(runtime);
    if(!system)return;
    Remove_Object_From_Coordinators_NM(system,team->Object);
    void* coordinator=Create_Movement_Coordinator_UA(system);
    if(!coordinator)return;
    // Signature from 1406304fe: rcx coordinator, rdx object, r8d zero; slot 3.
    auto slots=*static_cast<void***>(coordinator);
    reinterpret_cast<void(*)(void*,void*,std::uint32_t)>(slots[3])(coordinator,team->Object,0);
    auto order=Position_Order_ZY(static_cast<SummonObject_ZY*>(team->Object)->Position);
    Set_Movement_Destination_ZL(coordinator,&order);
}
REIMPL_REPLACE(0x140630390,leaf::TeamLocomotorBehaviorClass_Finish_Stop_ZY);
void Issue_Attack_Order_To_Members_ZY(void* self,void* target,std::uint8_t refresh) {
    auto* order=static_cast<AttackOrder_ZY*>(self);
    auto* runtime=Runtime_ZY_Get();
    // Signature from 14073c16d: rcx runtime; incoming rdx target and r8 refresh are untouched parameters, slot 69.
    void* system=reinterpret_cast<void*(*)(void*,void*,std::uint8_t)>(runtime->Vtable[69])(runtime,target,refresh);
    void* coordinator=system?Create_Movement_Coordinator_UA(system):nullptr;
    if(refresh) {
        // Signature from 14073c193: rcx self only, slot 21; rdx is vtable scratch.
        reinterpret_cast<void(*)(void*)>(order->Vtable[21])(order);
    }
    if(!order->Selected || !order->Objects) {order->Empty=1;return;}
    auto* sentinel=&order->Objects->Sentinel;
    for(auto* node=sentinel->Next;node!=sentinel;node=node->Next) {
        auto* object=node->Reference?reinterpret_cast<AttackObject_ZY*>(static_cast<std::uint8_t*>(node->Reference)-offsetof(AttackObject_ZY,Reference)):nullptr;
        if(!object)continue;
        if(order->Filter && !(object->Flag348==-1 && object->Flag33b==-1) && Dispatch_Attack_WB(object,target,0,1,0,0xffffffff,0)!=1)continue;
        if(!coordinator || !Can_Move_Object_PU(system,object))continue;
        Attach_Intrusive_Membership_BP(order->Selected,&object->Reference,1);
        Remove_Object_From_Coordinators_NM(system,object);
        // Signature from 14073c270: rcx coordinator, rdx object, r8d zero; slot 3.
        auto slots=*static_cast<void***>(coordinator);
        reinterpret_cast<void(*)(void*,void*,std::uint32_t)>(slots[3])(coordinator,object,0);
    }
    if(!coordinator)return;
    auto* objects=static_cast<CoordinatorObjects_ZY*>(coordinator);
    if(static_cast<std::int32_t>(objects->Last-objects->First)==0) {Remove_Pointer_And_Delete_Entry(system,coordinator);return;}
    auto destination=Position_Order_ZY({0,0,0});
    destination.OffsetX=destination.OffsetY=destination.OffsetZ=0x5d5e0b6b;
    destination.Kind=3;destination.Target=target;destination.Flags48=order->Flags;
    if(order->Weight!=std::bit_cast<float>(0x5d5e0b6bu))destination.Weight54=std::bit_cast<std::uint32_t>(order->Weight);
    Set_Movement_Destination_ZL(coordinator,&destination);
}
REIMPL_REPLACE(0x14073c140,leaf::Issue_Attack_Order_To_Members_ZY);
}

namespace {
struct CoordinatedObject_ZY { void** Vtable; std::uint8_t Pad08[0x10]; std::uint8_t Reference; std::uint8_t Pad19[0x297]; CoordinatedObject_ZY* Parent; };
static_assert(offsetof(CoordinatedObject_ZY,Reference)==0x18);
static_assert(offsetof(CoordinatedObject_ZY,Parent)==0x2b0);
}
namespace leaf {
void Dispatch_Movement_Order_ZY(void* self,void* input,const float* destination,void* order,std::uint8_t stop,std::uint8_t skipState) {
    auto* runtime=Runtime_ZY_Get();
    // Signature from 1402a8268: rcx runtime, rdx input, r8 destination, r9 order (untouched entry arguments), slot 69.
    void* system=reinterpret_cast<void*(*)(void*,void*,const float*,void*)>(runtime->Vtable[69])(runtime,input,destination,order);
    if(!system) {Place_Formation_VV(self,input,destination,stop,skipState);return;}
    game_stl::Vector<void*> groups{nullptr,nullptr,nullptr};
    game_stl::Vector<CoordinatedObject_ZY*> objects{nullptr,nullptr,nullptr};
    auto* list=static_cast<MembershipList_ZY*>(input);
    auto* sentinel=&list->Sentinel;
    for(auto* node=sentinel->Next;node!=sentinel;node=node->Next) {
        auto* object=node->Reference?reinterpret_cast<CoordinatedObject_ZY*>(static_cast<std::uint8_t*>(node->Reference)-offsetof(CoordinatedObject_ZY,Reference)):nullptr;
        if(!object || (!reimpl::original<std::uint8_t(*)(void*,std::uint8_t)>(0x14039a320)(object,1) && GameObject_Can_Move_OT(object)))continue;
        Prepare_Movement_ZL(object);
        // Signature from 1402a835c: rcx object, edx=1; slot 2.
        void* locomotor=reinterpret_cast<void*(*)(void*,std::uint32_t)>(object->Vtable[2])(object,1);
        if(locomotor) {
            // Signature from 1402a836a: rcx locomotor only; slot 69 (rdx is vtable scratch).
            auto table=*static_cast<void***>(locomotor);
            if(reinterpret_cast<bool(*)(void*)>(table[69])(locomotor) && object->Parent)object=object->Parent;
        }
        if(!Can_Move_Object_PU(system,object))continue;
        void* group=Find_Group_For_Object_BX(system,object);
        if(group) {
            bool found=false;
            for(auto** item=groups.First;item!=groups.Last;++item)if(*item==group){found=true;break;}
            if(!found) {
                if(groups.Last==groups.End)Insert_Qword_SV(&groups,groups.Last,&group);
                else {*groups.Last=group;++groups.Last;}
            }
        } else {
            if(objects.Last==objects.End)Insert_Qword_Vector_TB(&objects,objects.Last,reinterpret_cast<const std::uint64_t*>(&object));
            else {*objects.Last=object;++objects.Last;}
        }
    }
    bool dispatchGroups=true;
    const auto count=static_cast<std::uint64_t>(objects.Last-objects.First);
    if(count) {
        void* coordinator=Create_Movement_Coordinator_UA(system);
        if(!coordinator)dispatchGroups=false;
        else {
            for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<count;++i) {
                Remove_Object_From_Coordinators_NM(system,objects.First[i]);
                // Signature from 1402a8489: rcx coordinator, rdx object, r8d zero; slot 3.
                auto table=*static_cast<void***>(coordinator);
                reinterpret_cast<void(*)(void*,void*,std::uint32_t)>(table[3])(coordinator,objects.First[i],0);
            }
            Set_Movement_Destination_ZL(coordinator,order);
        }
    }
    if(dispatchGroups) {
        const auto groupCount=static_cast<std::uint64_t>(groups.Last-groups.First);
        for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<groupCount;++i) {
            void* group=groups.First[i];auto slots=*static_cast<void***>(group);
            // Signature from 1402a84cb: rcx group and rdx order; slot 6, result ignored.
            reinterpret_cast<void(*)(void*,void*)>(slots[6])(group,order);
        }
    }
    if(groups.First)game_stl::Deallocate_Bytes(groups.First,static_cast<std::uint64_t>(reinterpret_cast<std::uintptr_t>(groups.End)-reinterpret_cast<std::uintptr_t>(groups.First))&~std::uint64_t{7});
    if(objects.First)game_stl::Deallocate_Bytes(objects.First,static_cast<std::uint64_t>(reinterpret_cast<std::uintptr_t>(objects.End)-reinterpret_cast<std::uintptr_t>(objects.First))&~std::uint64_t{7});
}
REIMPL_REPLACE(0x1402a8240,leaf::Dispatch_Movement_Order_ZY);
}

namespace {
struct PlacementEntry_ZY { game_stl::String TypeName,EffectName,DecalName; std::uint8_t Pad60[0xa8]; };
static_assert(offsetof(PlacementEntry_ZY,TypeName)==0);
static_assert(offsetof(PlacementEntry_ZY,EffectName)==0x20);
static_assert(offsetof(PlacementEntry_ZY,DecalName)==0x40);
static_assert(sizeof(PlacementEntry_ZY)==0x108);
struct Matrix_ZY { float Values[12]; };
struct TerrainEffect_ZY { std::uint8_t Pad00[0xba]; std::int8_t Enabled; };
static_assert(offsetof(TerrainEffect_ZY,Enabled)==0xba);
struct Frustum_ZY { std::uint8_t Pad00[0xf4]; std::uint8_t Planes; };
static_assert(offsetof(Frustum_ZY,Planes)==0xf4);
struct View_ZY { std::uint8_t Pad00[0x40]; Frustum_ZY* Frustum; };
static_assert(offsetof(View_ZY,Frustum)==0x40);
struct PlacementRuntime_ZY { std::uint8_t Pad00[0x20]; void* Ground; std::uint8_t Pad28[0x68]; View_ZY* View; };
static_assert(offsetof(PlacementRuntime_ZY,Ground)==0x20);
static_assert(offsetof(PlacementRuntime_ZY,View)==0x90);
struct OwnerIndex_ZY { std::uint8_t Pad00[0x4c]; std::int32_t Index; };
static_assert(offsetof(OwnerIndex_ZY,Index)==0x4c);
}
namespace leaf {
bool Place_Named_Terrain_Effect_ZY(void* self,const float* matrix,std::int32_t index) {
    auto* entries=static_cast<PlacementEntry_ZY*>(self);
    auto* entry=entries+index;
    Position_ZY position{matrix[3],matrix[7],matrix[11]};
    if(entry->EffectName.Size) {
        auto* effect=static_cast<TerrainEffect_ZY*>(Find_Name_Value_Sentinel18_Pointer_Entry(audio::Primary_Sound_Manager_Field<void,0x0>(),&entry->EffectName));
        if(effect && effect->Enabled>=0)Forward_To_1402d5440(audio::Primary_Sound_Manager_Field<void,0x0>(),effect,&position,nullptr,0.0f,0);
    }
    if(!*player_profile::Field<std::int32_t>(&PlayerProfileClass::GraphicsDetail))return false;
    auto* runtime=reinterpret_cast<PlacementRuntime_ZY*>(Runtime_ZY_Get());
    if(Classify_Point_Six_Planes_CK(&runtime->View->Frustum->Planes,&position.X)==1)return false;
    const auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>());
    if(static_cast<std::uint8_t>(GameModeClass_Grid_Point_OJ(Runtime_ZY_Get(),player,&position.X,0)) & engine::visibility::Fog_Of_War_Enabled())return false;
    Position_ZY orientation{0,0,0};
    auto* current=Runtime_ZY_Get();
    if(current) {
        // Signature from 1405edf92: rcx runtime only; slot 32 returns a pointer.
        void* view=reinterpret_cast<void*(*)(void*)>(current->Vtable[32])(current);
        if(view) {
            // Signature from 1405edfa3: rcx view only, slot 15; rdx is vtable scratch.
            auto table=*static_cast<void***>(view);
            void* camera=reinterpret_cast<void*(*)(void*)>(table[15])(view);
            engine::graphics::Scene_Root<std::uint64_t>(camera);
        }
    }
    void* type=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),entry->TypeName.c_str());
    if(type && reimpl::original<bool(*)(void*)>(0x1403751f0)(type)) {
        auto* owner=static_cast<OwnerIndex_ZY*>(::collision::Find_Flagged_Owner(::players::Primary_Field<void>()));
        Create_Object_ZI(reinterpret_cast<PlacementRuntime_ZY*>(Runtime_ZY_Get())->Ground,type,owner->Index,&position,&orientation,1,0);
    }
    game_stl::String name;name.Pointer=nullptr;name.Size=0;name.Capacity=15;
    const auto* text=entry->DecalName.c_str();
    Assign_String_TA(&name,text,std::strlen(text));
    Emit_Named_Terrain_Decal_YA(&engine::graphics::Terrain_Decal_Database(),&name,matrix);
    if(name.Capacity>=16)game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
    return true;
}
REIMPL_REPLACE(0x1405ede70,leaf::Place_Named_Terrain_Effect_ZY);
}

namespace {
struct GrenadeState_ZY { std::uint8_t Pad00[0x158]; game_stl::String Name; std::uint32_t TargetId; std::uint8_t Pending; };
static_assert(offsetof(GrenadeState_ZY,Name)==0x158);
static_assert(offsetof(GrenadeState_ZY,TargetId)==0x178);
static_assert(offsetof(GrenadeState_ZY,Pending)==0x17c);
struct GrenadeObject_ZY { void** Vtable; std::uint8_t Pad08[0x30]; std::uint8_t Signal; std::uint8_t Pad39[0xc7]; GrenadeState_ZY* State; };
static_assert(offsetof(GrenadeObject_ZY,Signal)==0x38);
static_assert(offsetof(GrenadeObject_ZY,State)==0x100);
struct GrenadeAbility_ZY { std::uint8_t Pad00[0x18]; game_stl::String Name; std::uint8_t Pad38[0x188]; std::int32_t Animation; float TriggerFrame; };
static_assert(offsetof(GrenadeAbility_ZY,Name)==0x18);
static_assert(offsetof(GrenadeAbility_ZY,Animation)==0x1c0);
static_assert(offsetof(GrenadeAbility_ZY,TriggerFrame)==0x1c4);
void* Grenade_Interface_ZY(GrenadeObject_ZY* object,std::uint32_t id) {
    // Signatures from 140700d98/e12/ed3/ef3/f79/f98: rcx object, edx interface id; slot 2.
    return reinterpret_cast<void*(*)(void*,std::uint32_t)>(object->Vtable[2])(object,id);
}
void Stop_Grenade_Interfaces_ZY(GrenadeObject_ZY* object) {
    for(const auto id:{9u,1u}) {
        void* interface=Grenade_Interface_ZY(object,id);
        if(interface) {
            // Signatures from 140700ee1/f01/f87/fa6: rcx interface only; slot 23.
            auto table=*static_cast<void***>(interface);
            reinterpret_cast<void(*)(void*)>(table[23])(interface);
        }
    }
}
void Clear_Grenade_Name_ZY(GrenadeState_ZY* state) {
    state->Name.Size=0;
    if(state->Name.Capacity>=16)state->Name.Pointer[0]=0;
    else state->Name.Buffer[0]=0;
}
}
namespace leaf {
void GrenadeAttackAbilityClass_Update_ZY(void* self,void* object) {
    auto* source=static_cast<GrenadeObject_ZY*>(object);
    if(!source || !source->State)return;
    auto* state=source->State;auto* ability=static_cast<GrenadeAbility_ZY*>(self);
    if(state->Name.Size!=ability->Name.Size || std::memcmp(state->Name.c_str(),ability->Name.c_str(),state->Name.Size))return;
    if(state->Pending) {
        void* locomotor=Grenade_Interface_ZY(source,1);
        if(!locomotor)return;
        auto table=*static_cast<void***>(locomotor);
        // Signatures from 140700db2/dc2/dd2: rcx locomotor only; slots 53/54/55 return al.
        bool busy=reinterpret_cast<bool(*)(void*)>(table[53])(locomotor);
        if(!busy) {table=*static_cast<void***>(locomotor);busy=reinterpret_cast<bool(*)(void*)>(table[54])(locomotor);}
        if(!busy) {table=*static_cast<void***>(locomotor);busy=reinterpret_cast<bool(*)(void*)>(table[55])(locomotor);}
        table=*static_cast<void***>(locomotor);
        // Signature from 140700dec: rcx locomotor and edx zero; slot 56.
        const bool blocked=reinterpret_cast<bool(*)(void*,std::uint32_t)>(table[56])(locomotor,0);
        if(blocked || busy)return;
        state->Pending=0;
        locomotor=Grenade_Interface_ZY(source,1);
        if(locomotor) {
            // Signature from 140700e20: rcx only; slot 24.
            auto slots=*static_cast<void***>(locomotor);reinterpret_cast<void(*)(void*)>(slots[24])(locomotor);
        }
        if(ability->Animation==-1) {
            void* target=collision::Find_Object_By_Id(Runtime_ZY_Get()->Registry,state->TargetId);
            if(target)reimpl::original<void(*)(void*,void*,void*)>(0x140700a70)(self,object,target);
        } else Change_Object_Animation_YF(object,ability->Animation,0xffff,0,0.1f,1.0f,0,0,0,0);
    }
    if(gameobject::Get_Unknown2A0_Int_Or_Minus_One(reinterpret_cast<GameObjectClass*>(object))==ability->Animation) {
        const auto frame=gameobject::Get_Unknown2A0_Float_Or_Minus_One(reinterpret_cast<GameObjectClass*>(object));
        if(frame>=ability->TriggerFrame && state->TargetId!=0x3fffff) {
            void* target=collision::Find_Object_By_Id(Runtime_ZY_Get()->Registry,state->TargetId);
            if(target)reimpl::original<void(*)(void*,void*,void*)>(0x140700a70)(self,object,target);
            state->TargetId=0x3fffff;
        }
        if(!Is_Animation_At_End_ST(object))return;
        Stop_Grenade_Interfaces_ZY(source);
        Lock_Current_Orders_ZH(object,0);
        Clear_Grenade_Name_ZY(state);
    } else {
        Clear_Grenade_Name_ZY(state);
        state->TargetId=0x3fffff;
        Stop_Grenade_Interfaces_ZY(source);
        Lock_Current_Orders_ZH(object,0);
    }
    Dispatch_Optional_Signal_UB(statics::Signal_Generator(),&source->Signal,0x29,0);
}
REIMPL_REPLACE(0x140700d00,leaf::GrenadeAttackAbilityClass_Update_ZY);
}

namespace {
struct ScreenSpawner_ZY {
    std::uint8_t Pad00[0xdc]; std::int32_t ScreenX,ScreenY;
    std::uint8_t PadE4[0x88c]; void* Type; std::int32_t Owner;
};
static_assert(offsetof(ScreenSpawner_ZY,ScreenX)==0xdc);
static_assert(offsetof(ScreenSpawner_ZY,ScreenY)==0xe0);
static_assert(offsetof(ScreenSpawner_ZY,Type)==0x970);
static_assert(offsetof(ScreenSpawner_ZY,Owner)==0x978);
struct PaddedPosition_ZY { Position_ZY Position; std::uint32_t Padding; };
}
namespace leaf {
void Spawn_Type_At_Screen_ZY(void* self) {
    auto* source=static_cast<ScreenSpawner_ZY*>(self);
    float screen[2]={static_cast<float>(source->ScreenX),static_cast<float>(source->ScreenY)};
    PaddedPosition_ZY output;
    const float* projected=Screen_To_Ground_TX(self,&output.Position.X,screen);
    Position_ZY position{projected[0],projected[1],projected[2]};
    const float sentinel=std::bit_cast<float>(0x5d5e0b6bu);
    if(position.X==sentinel && position.Y==sentinel && position.Z==sentinel)return;
    output.Position={0,0,0}; PaddedPosition_ZY angles;
    Direction_To_Euler_BV(&angles,&position,&output);
    auto* runtime=Runtime_ZY_Get();
    // Signature from call site 140038a33: rcx runtime, slot 30, al tested.
    if(!reinterpret_cast<bool(*)(void*)>(runtime->Vtable[30])(runtime))return;
    DynamicVectorClass<void*> members;
    engine::modes::Install_Vector_Table(&members,engine::modes::Vector_Kind::Object_Pointers);
    members.Vector=nullptr;members.ActiveCount=0;members.VectorMax=0;members.IsAllocated=-1;
    Create_Type_Members_ZI(Runtime_ZY_Get()->Registry,source->Type,&position,&angles,source->Owner,nullptr,&members,1,0,0);
    if(members.Vector) {
        if(members.IsAllocated) {
            auto heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
            (*reimpl::at<std::int32_t(*)(void*,std::uint32_t,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,members.Vector);
        } else reimpl::original<void(*)(void*,std::size_t)>(0x140769c94)(members.Vector,0);
        members.VectorMax=0;members.Vector=nullptr;members.ActiveCount=0;
    }
    engine::modes::Install_Vector_Table(&members,engine::modes::Vector_Kind::Object_Pointers);
}
REIMPL_REPLACE(0x140038970,leaf::Spawn_Type_At_Screen_ZY);
}

#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_uv/leaf_api_uv.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/foundation/random_hash.hpp"
namespace {
struct SliceType_ZY {
    std::uint8_t Pad00[0x14];std::uint8_t CanSlice;std::uint8_t Pad15[0xab];std::uint8_t Vigilant;
    std::uint8_t PadC1[0x37];game_stl::String Name;std::uint8_t Pad118[0x28];game_stl::WString DisplayName;
};
static_assert(offsetof(SliceType_ZY,CanSlice)==0x14);
static_assert(offsetof(SliceType_ZY,Vigilant)==0xc0);
static_assert(offsetof(SliceType_ZY,Name)==0xf8);
static_assert(offsetof(SliceType_ZY,DisplayName)==0x140);
struct SliceObject_ZY {std::uint8_t Pad00[0x58];std::int32_t Owner;std::uint8_t Pad5c[0x23c];SliceType_ZY* Type;};
static_assert(offsetof(SliceObject_ZY,Owner)==0x58);
static_assert(offsetof(SliceObject_ZY,Type)==0x298);
struct SlicePlayer_ZY {std::uint8_t Pad00[0x68];void* Faction;float Credits;};
static_assert(offsetof(SlicePlayer_ZY,Faction)==0x68);
static_assert(offsetof(SlicePlayer_ZY,Credits)==0x70);
struct SliceFaction_ZY {std::uint8_t Pad00[0x610];void* Success;std::uint8_t Pad618[8];void* Failure;std::uint8_t Pad628[0x48];void* Unlock;};
static_assert(offsetof(SliceFaction_ZY,Success)==0x610);
static_assert(offsetof(SliceFaction_ZY,Failure)==0x620);
static_assert(offsetof(SliceFaction_ZY,Unlock)==0x670);
struct SliceAction_ZY {SliceType_ZY* Type;float Cost;float Chance;};
static_assert(offsetof(SliceAction_ZY,Type)==0);
static_assert(offsetof(SliceAction_ZY,Cost)==8);
static_assert(offsetof(SliceAction_ZY,Chance)==0xc);
struct SliceOwnerResult_ZY {std::uint8_t Pad00[0xc];std::int32_t Owner;};
static_assert(offsetof(SliceOwnerResult_ZY,Owner)==0xc);
SlicePlayer_ZY* Slice_Player_ZY(std::int32_t owner) {
    return ::players::Native_Index_Lookup<SlicePlayer_ZY*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),owner);
}
using SliceNotification_ZY=void(*)(void*,void*,const char*,void*,void*);
void Slice_Notify_ZY(void* text,void* faction,void* context) {
    void* audio=leaf::Select_Field_By_Current(faction,0);
    // Signature from call sites 140619299/309/4dd: rcx text, rdx audio, r8 image, r9 callback, stack context.
    (engine::abilities::Callbacks().Notification)(text,audio,"i_button_temporary.tga",reinterpret_cast<void*>(&leaf::Focus_And_Select_Campaign_Object_ABA),context);
}
void Slice_Sound_ZY(void* event) {if(event)leaf::Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),event,0,0,0);}
}
namespace leaf {
bool Complete_Slice_Action_ZY(void* self,std::uint8_t advance,std::int32_t id,float effort,void* context) {
    auto* action=static_cast<SliceAction_ZY*>(self);
    auto* slicer=static_cast<SliceObject_ZY*>(collision::Find_Object_By_Id(Runtime_ZY_Get()->Registry,id));
    if(!slicer) {
        reimpl::original<void(*)(const char*,std::uintptr_t,std::uintptr_t,std::uintptr_t)>(0x1402149d0)("Error - Cannot complete slice action because the slicer no longer exists!",0,0,0);
        return false;
    }
    auto* type=action->Type;
    if(!type)return false;
    if(action->Cost>Slice_Player_ZY(slicer->Owner)->Credits)return false;
    auto* target=static_cast<SliceObject_ZY*>(context);
    if(target->Type->Vigilant && slicer->Type->CanSlice) {
        if(engine::abilities::Callbacks().Notification) {
            auto* player=Slice_Player_ZY(slicer->Owner);
            if(player==Current_Pointer(::players::Primary_Field<void>())) {
                void* audio=Select_Field_By_Current(player?player->Faction:nullptr,0);
                void* text=Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_SLICE_FAILURE_VIGILANCE");
                (engine::abilities::Callbacks().Notification)(text,audio,"i_button_temporary.tga",reinterpret_cast<void*>(&leaf::Focus_And_Select_Campaign_Object_ABA),context);
            }
            auto* result=static_cast<SliceOwnerResult_ZY*>(Get_Cached_Owner_Value_KR(context));
            player=Slice_Player_ZY(result->Owner);
            if(player && player==Current_Pointer(::players::Primary_Field<void>())) {
                void* audio=Select_Field_By_Current(player->Faction,0);
                void* text=Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_SLICE_PREVENTED_VIGILANCE");
                (engine::abilities::Callbacks().Notification)(text,audio,"i_button_temporary.tga",reinterpret_cast<void*>(&leaf::Focus_And_Select_Campaign_Object_ABA),context);
            }
        }
        Finish_Slice_Mission_ZI(slicer,context,0);
        return false;
    }
    const float sample=foundation::random_range(engine::simulation::Random_State_Field<std::uint32_t>(),0,std::bit_cast<float>(0x3f7fbe77u));
    const bool success=action->Chance>sample;
    if(success) {
        Player_Add_Credits_NF(Slice_Player_ZY(slicer->Owner),std::bit_cast<float>(std::bit_cast<std::uint32_t>(action->Cost)^0x80000000u),0);
        const auto owner=slicer->Owner;auto* player=Slice_Player_ZY(owner);
        if(player) {
            Add_Unique_Owner_Entry_BZ(player,type);
            if(owner==Current_Pointer_Field_4C(::players::Primary_Field<void>()) && player->Faction)
                Slice_Sound_ZY(static_cast<SliceFaction_ZY*>(player->Faction)->Unlock);
        }
        if(advance) {player=Slice_Player_ZY(owner);if(player)Advance_84_If_Below_88_Entry(player);}
        if(engine::abilities::Callbacks().Notification && Slice_Player_ZY(slicer->Owner)==Current_Pointer(::players::Primary_Field<void>())) {
            game_stl::WString text; text.Pointer=nullptr;text.Size=0;text.Capacity=7;
            auto* localized=static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_SLICE_SUCCESS"));
            Format_Wide_String_TZ(&text,L"%s %s",localized->c_str(),type->DisplayName.c_str());
            player=Slice_Player_ZY(slicer->Owner);
            Slice_Notify_ZY(&text,player?player->Faction:nullptr,context);
            game_stl::Tidy(&text);
        }
        Debug_Printf_RZ("Slice: Object Type %s has been unlocked.\012",type->Name.c_str());
        if(owner==Current_Pointer_Field_4C(::players::Primary_Field<void>())) {
            player=Slice_Player_ZY(slicer->Owner);
            Slice_Sound_ZY(static_cast<SliceFaction_ZY*>(player?player->Faction:nullptr)->Success);
        }
        player=Slice_Player_ZY(slicer->Owner);
        if(player==Current_Pointer(::players::Primary_Field<void>()))*engine::ui::Command_Bar_At<std::uint8_t,0x140b29088>()=0;
    } else {
        Handle_Slice_Failure_UV(self,slicer,&effort,reinterpret_cast<std::uintptr_t>(context));
        auto* player=Slice_Player_ZY(slicer->Owner);
        Slice_Sound_ZY(static_cast<SliceFaction_ZY*>(player?player->Faction:nullptr)->Failure);
    }
    Finish_Slice_Mission_ZI(slicer,context,effort);
    return success;
}
REIMPL_REPLACE(0x140619160,leaf::Complete_Slice_Action_ZY);
}

#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_oe/leaf_api_oe.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_zg/leaf_api_zg.hpp"
namespace {
struct EffectRuntime_ZY {void** Vtable;std::uint8_t Pad08[0x18];void* Registry;};
static_assert(offsetof(EffectRuntime_ZY,Registry)==0x20);
struct EffectPlayer_ZY {std::uint8_t Pad00[0x4c];std::int32_t Id;};
static_assert(offsetof(EffectPlayer_ZY,Id)==0x4c);
struct EffectObject_ZY {std::uint8_t Pad00[0x2a0];void* Renderable;};
static_assert(offsetof(EffectObject_ZY,Renderable)==0x2a0);
}
namespace leaf {
void Spawn_Map_Indicator_ZY(void*,const float* point,std::uint8_t removePrevious,std::uint8_t alternate,std::uint8_t special) {
    auto* runtime=*engine::modes::Manager_Field<EffectRuntime_ZY*,0x38>();
    if(!runtime)return;
    // Signature from call site 1400418dd: rcx runtime plus untouched input rdx/r8/r9.
    if(reinterpret_cast<std::uint8_t(*)(void*,const float*,std::uint8_t,std::uint8_t)>(runtime->Vtable[30])(runtime,point,removePrevious,alternate)!=1)return;
    auto* player=static_cast<EffectPlayer_ZY*>(::collision::Find_Flagged_Owner(::players::Primary_Field<void>()));
    PaddedPosition_ZY position;position.Position={point[0],point[1],point[2]};
    PaddedPosition_ZY orientation;orientation.Position={0,0,0};
    void* type=*engine::config::Game_Constants_Field<void*,0x1d8>();
    if(alternate==1)type=*engine::config::Game_Constants_Field<void*,0x1f8>();
    else if(special==1)type=*engine::config::Game_Constants_Field<void*,0x208>();
    else if(removePrevious==1) {
        runtime=*engine::modes::Manager_Field<EffectRuntime_ZY*,0x38>();
        void* old=Find_Closest_Filtered_Object_NT(runtime->Registry,&position.Position.X,type,-1,-1,-1,-1,nullptr,nullptr);
        if(old)Destroy_Object_ZI(old,removePrevious);
        type=*engine::config::Game_Constants_Field<void*,0x1e8>();
    }
    if(!type)return;
    runtime=*engine::modes::Manager_Field<EffectRuntime_ZY*,0x38>();
    auto* object=static_cast<EffectObject_ZY*>(Create_Object_ZI(runtime->Registry,type,player->Id,&position,&orientation,1,0));
    if(!object || !object->Renderable)return;
    if(!reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(object->Renderable)))return;
    runtime=*engine::modes::Manager_Field<EffectRuntime_ZY*,0x38>();
    void* renderable=object->Renderable;
    // Signature from call site 140041a2b: rcx runtime only, slot 28 returns eax.
    const auto mode=reinterpret_cast<std::int32_t(*)(void*)>(runtime->Vtable[28])(runtime);
    if(mode==1)Set_Renderable_Scale_PB(renderable,*engine::config::Game_Constants_Field<float,0x270>());
    else if(mode==2)Set_Renderable_Scale_PB(renderable,*engine::config::Game_Constants_Field<float,0x274>());
    const void* name=engine::config::Game_Constants_Field<void,0x250>();
    if(!alternate) {
        name=engine::config::Game_Constants_Field<void,0x210>();
        if(removePrevious) {
            void* old=Find_Highest_Priority_Crc_UB(engine::graphics::Radar_Field<void,0x0>(),name);
            if(old)Remove_Radar_Entry_OE(engine::graphics::Radar_Field<void,0x0>(),old);
            name=engine::config::Game_Constants_Field<void,0x230>();
        }
    }
    Spawn_Named_Panel_Model_ZG(engine::graphics::Radar_Field<void,0x0>(),name,&position.Position.X);
}
REIMPL_REPLACE(0x1400418b0,leaf::Spawn_Map_Indicator_ZY);
}

#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/leaf/leaf_yr/leaf_api_yr.hpp"
#include "game/leaf/leaf_yy/leaf_api_yy.hpp"
namespace {
struct CombineMode_ZY {void** Vtable;std::uint8_t Pad08[0x330];void* Terrain;};
static_assert(offsetof(CombineMode_ZY,Terrain)==0x338);
struct CombineRegistry_ZY {std::uint8_t Pad00[0x20];CombineMode_ZY* Mode;};
static_assert(offsetof(CombineRegistry_ZY,Mode)==0x20);
struct CombineObject_ZY {void** Vtable;std::uint8_t Pad08[0x290];SliceType_ZY* Type;void* Renderable;std::uint8_t Pad2a8[0xf9];std::uint8_t Flags;};
static_assert(offsetof(CombineObject_ZY,Type)==0x298);
static_assert(offsetof(CombineObject_ZY,Renderable)==0x2a0);
static_assert(offsetof(CombineObject_ZY,Flags)==0x3a1);
struct CombinedMesh_ZY {void** Vtable;std::uint8_t Pad08[0xc0];game_stl::String Name;};
static_assert(offsetof(CombinedMesh_ZY,Name)==0xc8);
using Height_Method_ZY=float(*)(void*,float,float);
struct HeightSampler_ZY {Height_Method_ZY* Vtable;void* Terrain;};
float Sample_Terrain_ZY(void* sampler,float x,float y) {
    return leaf::Terrain_Bilinear_Height_CE(static_cast<HeightSampler_ZY*>(sampler)->Terrain,x,y);
}
Height_Method_ZY height_table[]{Sample_Terrain_ZY};
static_assert(offsetof(HeightSampler_ZY,Vtable)==0);
static_assert(offsetof(HeightSampler_ZY,Terrain)==8);
}
namespace leaf {
void Combine_Objects_ZY(void* self,void* objects,void* geometry,void* type,std::int32_t owner,std::uint8_t mergeFlag,std::uint8_t retainAttachment) {
    auto* registry=static_cast<CombineRegistry_ZY*>(self);auto* mode=registry->Mode;
    // Signature from 14029f008: rcx mode, untouched rdx/r8/r9 input parameters, eax result.
    const auto kind=reinterpret_cast<std::int32_t(*)(void*,void*,void*,void*)>(mode->Vtable[28])(mode,objects,geometry,type);
    void* terrain=nullptr;HeightSampler_ZY sampler;
    void* height=nullptr;
    if(kind==1) {terrain=registry->Mode->Terrain;if(terrain){sampler.Vtable=height_table;sampler.Terrain=terrain;height=&sampler;}}
    auto* mesh=static_cast<CombinedMesh_ZY*>(Merge_Mesh_List_YR(objects,height,mergeFlag));
    if(!mesh)return;
    // Signature from call site 14029f060: rcx mesh only, slot 0 (reference acquisition).
    reinterpret_cast<void(*)(void*)>(mesh->Vtable[0])(mesh);
    PaddedPosition_ZY origin;origin.Position={0,0,0};
    auto* object=static_cast<CombineObject_ZY*>(Create_Object_ZI(self,type,owner,&origin,&origin,1,0));
    Disable_And_Remove_Model_RZ(object);object->Flags|=8;
    void* renderable=object->Renderable;game_stl::String name;
    Copy_String_Construct(&name,&object->Type->Name);
    const auto* suffix="_combined";
    if(name.Capacity-name.Size<9)Grow_String_Append_SW(&name,9,0,suffix,9);
    else {char* text=name.Capacity>=16?name.Pointer:name.Buffer;std::memcpy(text+name.Size,suffix,9);name.Size+=9;text[name.Size]=0;}
    Assign_String_TA(&mesh->Name,name.c_str(),std::strlen(name.c_str()));
    engine::graphics::Set_Model_Renderable(renderable,mesh);
    Mark_Attachment_For_Update_SA(object);Update_Unit_Shadow_VX(object);
    if(!retainAttachment) {
        // Signature from 14029f1b4: rcx object, edx 20, slot 2 returns pointer.
        void* attachment=reinterpret_cast<void*(*)(void*,std::uint32_t)>(object->Vtable[2])(object,20);
        if(attachment)Remove_Object_Attachment_TC(object,attachment);
    }
    if(terrain)Append_Geometry_Reference_YY(terrain,geometry);
    const auto* input=static_cast<game_stl::Vector<void*>*>(objects);
    Debug_Printf_RZ("GOM::Combine_Objects combined %d objects of type %s\012",input->size(),static_cast<SliceType_ZY*>(type)->Name.c_str());
    game_stl::Tidy(&name);
    // Signature from 14029f247: rcx mesh only, release slot 1.
    reinterpret_cast<void(*)(void*)>(mesh->Vtable[1])(mesh);
}
REIMPL_REPLACE(0x14029efe0,leaf::Combine_Objects_ZY);
}

#include "game/leaf/leaf_bg/leaf_api_bg.hpp"
#include "game/leaf/leaf_ci/leaf_api_ci.hpp"
#include "game/leaf/leaf_cl/leaf_api_cl.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
namespace {
struct SelectionObject_ZY {void** Vtable;std::uint8_t Pad08[0x20];void* OwnerObject;};
static_assert(offsetof(SelectionObject_ZY,OwnerObject)==0x28);
struct StoryRuntime_ZY {void** Vtable;std::uint8_t Pad08[0x98];std::uint8_t Story;};
static_assert(offsetof(StoryRuntime_ZY,Story)==0xa0);
}
namespace leaf {
void Submit_Selection_Move_ZY(void* self,void* input,std::uint8_t playSound) {
    const auto owner=Current_Pointer_Field_4C(::players::Primary_Field<void>());
    auto* list=static_cast<MembershipList_ZY*>(static_cast<void*>(leaf_c::Entry72_At(reinterpret_cast<leaf_c::Entry72Owner*>(Runtime_ZY_Get()->Registry),owner)));
    void* container=nullptr;void* selected=nullptr;
    for(auto* node=list->Sentinel.Next;node!=&list->Sentinel;node=node->Next) {
        auto* object=node->Reference?reinterpret_cast<SelectionObject_ZY*>(reinterpret_cast<std::uint8_t*>(node->Reference)-0x18):nullptr;
        // Signature from 14003bd9a: rcx object, edx interface 4, slot 2 returns pointer.
        auto* behavior=static_cast<SelectionObject_ZY*>(reinterpret_cast<void*(*)(void*,std::uint32_t)>(object->Vtable[2])(object,4));
        if(!behavior)continue;
        if(!container)container=object;
        if(!static_cast<std::uint8_t>(Containment_Can_Leave_CI(behavior)) && !reimpl::original<void*(*)(void*,void*)>(0x140432740)(behavior,behavior->OwnerObject)) {
            engine::ui::Clear_Targeting_HUD_Lines(self);return;
        }
        auto* vector=static_cast<game_stl::Vector<SelectionObject_ZY*>*>(input);
        const auto size=vector->size();const auto index=static_cast<std::uint32_t>(size)-1;
        selected=index<size?vector->First[index]:nullptr;
        auto* target=static_cast<SelectionObject_ZY*>(selected);
        // Signature from 14003bdfd: rcx selected object, edx interface 3, slot 2.
        void* iface=reinterpret_cast<void*(*)(void*,std::uint32_t)>(target->Vtable[2])(target,3);
        bool denied=Planet_Corruption_Allows_Target_CL(iface,target,container);
        if(!denied && Can_Affect_Contained_Object_PB(engine::ui::Command_Bar_At<void,0x140b27f60>(),container,target)) {
            void* carried=reimpl::original<void*(*)(void*,void*)>(0x140432c50)(behavior,behavior->OwnerObject);
            if(carried!=target && !static_cast<std::uint8_t>(Get_Object_Gate(container)))denied=true;
        }
        if(denied) {
            engine::ui::Clear_Targeting_HUD_Lines(self);
            auto* runtime=*engine::modes::Manager_Field<StoryRuntime_ZY*,0x38>();
            Story_Object_Interaction(&runtime->Story,target,container);return;
        }
    }
    void* storage=game_stl::Game_New(0x68);void* event=nullptr;
    if(storage)event=reimpl::original<void*(*)(void*)>(0x1403c41c0)(storage);
    Copy_Object_Ids_UP(event,input,container);
    Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
    auto* runtime=Runtime_ZY_Get();bool tactical=false;
    if(runtime) {
        // Signature from 14003bea5: rcx runtime only, slot 31 returns al.
        tactical=reinterpret_cast<std::uint8_t(*)(void*)>(runtime->Vtable[31])(runtime)==1;
    }
    if((!tactical || *engine::modes::Manager_Field<std::int32_t,0x2c>()<1) && playSound==1)Play_Selection_Move_ZQ(self,nullptr);
}
REIMPL_REPLACE(0x14003bd20,leaf::Submit_Selection_Move_ZY);
}

#include "game/leaf/leaf_bf/leaf_api_bf.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/leaf/leaf_yx/leaf_api_yx.hpp"
namespace {
struct SpawnEffectType_ZY;
struct EffectChoice_ZY {void* Key;SpawnEffectType_ZY* Type;};
static_assert(offsetof(EffectChoice_ZY,Type)==8);
struct SpawnEffectType_ZY {
    std::uint8_t Pad00[0x3b];std::uint8_t Space;std::uint8_t Pad3c[0x404];std::uint32_t DeathValue;
    std::uint8_t Pad444[0x89c];EffectChoice_ZY* DeathChoices;std::int32_t DeathCount;
    std::uint8_t Padcec[0x14];EffectChoice_ZY* DespawnChoices;std::int32_t DespawnCount;
    std::uint8_t Padd0c[0x5c4];void* DeathSound;std::uint8_t Pad12d8[8];void* DespawnSound;std::uint8_t Pad12e8[8];void* SpawnSound;
    std::uint8_t Pad12f8[0xf20];EffectChoice_ZY* SpawnChoices;std::int32_t SpawnCount;
};
static_assert(offsetof(SpawnEffectType_ZY,Space)==0x3b);
static_assert(offsetof(SpawnEffectType_ZY,DeathValue)==0x440);
static_assert(offsetof(SpawnEffectType_ZY,DeathChoices)==0xce0);
static_assert(offsetof(SpawnEffectType_ZY,DeathCount)==0xce8);
static_assert(offsetof(SpawnEffectType_ZY,DespawnChoices)==0xd00);
static_assert(offsetof(SpawnEffectType_ZY,DespawnCount)==0xd08);
static_assert(offsetof(SpawnEffectType_ZY,DeathSound)==0x12d0);
static_assert(offsetof(SpawnEffectType_ZY,DespawnSound)==0x12e0);
static_assert(offsetof(SpawnEffectType_ZY,SpawnSound)==0x12f0);
static_assert(offsetof(SpawnEffectType_ZY,SpawnChoices)==0x2218);
static_assert(offsetof(SpawnEffectType_ZY,SpawnCount)==0x2220);
struct EffectDeathData_ZY {std::uint8_t Pad00[0x58];std::uint32_t Source;std::uint8_t Pad5c[0xc];std::uint32_t Value;std::uint8_t Pad6c[0x20];std::uint32_t Frame;};
static_assert(offsetof(EffectDeathData_ZY,Source)==0x58);
static_assert(offsetof(EffectDeathData_ZY,Value)==0x68);
static_assert(offsetof(EffectDeathData_ZY,Frame)==0x8c);
struct EffectTimer_ZY {std::uint8_t Pad00[0x10];std::uint32_t Frame;};
static_assert(offsetof(EffectTimer_ZY,Frame)==0x10);
struct EffectManager_ZY {std::uint8_t Pad00[0x20];EffectTimer_ZY* Timer;};
static_assert(offsetof(EffectManager_ZY,Timer)==0x20);
struct EffectColor_ZY {std::uint8_t Pad00[0x38];Position_ZY Color;};
static_assert(offsetof(EffectColor_ZY,Color)==0x38);
struct SpawnEffectObject_ZY {
    std::uint8_t Pad00[0x50];std::uint32_t Id;std::uint8_t Pad54[4];std::int32_t Owner;std::uint8_t Pad5c[0x1c];
    Position_ZY Position;Position_ZY Orientation;std::uint8_t Pad90[0x58];EffectDeathData_ZY* Death;
    std::uint8_t Padf0[0xe0];EffectColor_ZY* Color;std::uint8_t Pad1d8[0xc0];SpawnEffectType_ZY* Type;void* Renderable;
    std::uint8_t Pad2a8[0x10];EffectManager_ZY* Manager;
};
static_assert(offsetof(SpawnEffectObject_ZY,Id)==0x50);
static_assert(offsetof(SpawnEffectObject_ZY,Owner)==0x58);
static_assert(offsetof(SpawnEffectObject_ZY,Position)==0x78);
static_assert(offsetof(SpawnEffectObject_ZY,Orientation)==0x84);
static_assert(offsetof(SpawnEffectObject_ZY,Death)==0xe8);
static_assert(offsetof(SpawnEffectObject_ZY,Color)==0x1d0);
static_assert(offsetof(SpawnEffectObject_ZY,Type)==0x298);
static_assert(offsetof(SpawnEffectObject_ZY,Renderable)==0x2a0);
static_assert(offsetof(SpawnEffectObject_ZY,Manager)==0x2b8);
struct EffectModelColor_ZY {std::uint8_t Pad00[0x204];Position_ZY Color;};
static_assert(offsetof(EffectModelColor_ZY,Color)==0x204);
struct EffectModel_ZY {void** Vtable;std::uint8_t Pad08[0xc8];EffectModelColor_ZY* Color;};
static_assert(offsetof(EffectModel_ZY,Color)==0xd0);
struct EffectTypeInfo_ZY {void* Name;EffectTypeInfo_ZY* Next;};
static_assert(offsetof(EffectTypeInfo_ZY,Next)==8);
struct EffectSound_ZY {std::uint8_t Pad00[0x29];std::uint8_t Attached,Global;};
static_assert(offsetof(EffectSound_ZY,Attached)==0x29);
static_assert(offsetof(EffectSound_ZY,Global)==0x2a);
struct SpawnRuntime_ZY {std::uint8_t Pad00[0x18];void* Ground;void* Space;};
static_assert(offsetof(SpawnRuntime_ZY,Ground)==0x18);
static_assert(offsetof(SpawnRuntime_ZY,Space)==0x20);
}
namespace leaf {
void Spawn_Object_Transition_Effects_ZY(void*,void* input,std::int32_t mode) {
    auto* source=static_cast<SpawnEffectObject_ZY*>(input);
    if(!source || !source->Type)return;
    auto* type=source->Type;SpawnEffectType_ZY* effect=nullptr;float offsetX=0,offsetY=0;
    if(mode==0 || mode==1) {
        const auto count=mode==0?type->DeathCount:type->SpawnCount;
        if(count>0) {
            const auto index=foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(),0,count-1);
            effect=(mode==0?type->DeathChoices:type->SpawnChoices)[index].Type;
        }
    } else if(mode==2) {
        if(type->DespawnCount!=0) {
            const auto index=foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(),0,type->DespawnCount-1);
            effect=type->DespawnChoices[index].Type;
        }
        float radians=foundation::Degrees_To_Radians(source->Orientation.Z);
        const bool tiny=(std::bit_cast<std::uint32_t>(radians)&0x7f800000u)<=0x1d000000u;
        const float sine=tiny?radians:foundation::Sine(radians);
        const float cosine=tiny?1.0f:foundation::Cosine(radians);
        float width;float length[2];Get_Type_Dimensions_YX(type,&width,length);
        offsetX=std::bit_cast<float>(std::bit_cast<std::uint32_t>(sine)^0x80000000u)*length[0]+cosine*width;
        offsetY=sine*width+cosine*length[0];
    } else return;
    if(effect) {
        Position_ZY position{offsetX+source->Position.X,offsetY+source->Position.Y,source->Position.Z+0.0f};
        Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(source),&position.X,0);
        auto* spawnPosition= ::gameobject::Position_With_Type_Offset<Position_ZY*, Position_ZY*>(source,&position);
        auto* runtime=*engine::modes::Manager_Field<SpawnRuntime_ZY*,0x38>();
        auto* spawned=static_cast<SpawnEffectObject_ZY*>(Create_Object_ZI(effect->Space?runtime->Space:runtime->Ground,effect,source->Owner,spawnPosition,&source->Orientation,1,0));
        if(spawned->Death) {
            spawned->Death->Source=source->Id;spawned->Death->Value=effect->DeathValue;
            spawned->Death->Frame=spawned->Manager->Timer->Frame;
        }
        void* renderable=spawned->Renderable;auto* color=source->Color;
        if(renderable && reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(renderable))) {
            auto* model=reinterpret_cast<EffectModel_ZY*>(tiny::Get_Qword_Field<0x48>(renderable));
            if(model) {
                // Signature from 14058d291: rcx model; rdx holds only the vtable scratch; slot 4 returns pointer.
                for(auto* info=reinterpret_cast<EffectTypeInfo_ZY*(*)(void*)>(model->Vtable[4])(model);info;info=info->Next) {
                    if(info==engine::graphics::Emitter_Type<EffectTypeInfo_ZY>()) {if(color)model->Color->Color=color->Color;break;}
                }
            }
        }
        Apply_Object_Camera_Shake(engine::camera::Motion_Field<void,0x0>(),source,effect,0);
        position={source->Position.X-offsetX,source->Position.Y-offsetY,source->Position.Z-0.0f};
        Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(source),&position.X,0);
    }
    void* event;
    if(mode==1)event=type->SpawnSound;
    else {Remove_Object_Sfx_UA(audio::Primary_Sound_Manager_Field<void,0x0>(),source);event=mode==0?type->DeathSound:type->DespawnSound;}
    if(!event)return;
    auto* sound=static_cast<EffectSound_ZY*>(event);
    if(sound->Attached==1) {
        if(mode==1)Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<void,0x0>(),event,source,0,0);
        else Forward_To_1402d5440(audio::Primary_Sound_Manager_Field<void,0x0>(),event,&source->Position,source,0,0);
    } else if(sound->Global==1)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),event,0,0,0);
}
REIMPL_REPLACE(0x14058cf90,leaf::Spawn_Object_Transition_Effects_ZY);
}

#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_qb/leaf_api_qb.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
namespace {
struct ConstructionState_ZY {std::uint8_t Pad00[8];void* Building;void* Other;std::uint8_t Pad18[8];std::int32_t Owner;std::uint32_t Progress;std::int32_t Cooldown;};
static_assert(offsetof(ConstructionState_ZY,Building)==8);
static_assert(offsetof(ConstructionState_ZY,Other)==0x10);
static_assert(offsetof(ConstructionState_ZY,Owner)==0x20);
static_assert(offsetof(ConstructionState_ZY,Progress)==0x24);
static_assert(offsetof(ConstructionState_ZY,Cooldown)==0x28);
struct ConstructionType_ZY {
    std::uint8_t Pad00[0xf8];game_stl::String Name;std::uint8_t Pad118[0x1338];void* BuildSound;
    std::uint8_t Pad1458[0x38];void* AlternateBuildSound;std::uint8_t Pad1498[0x11a0];void* Sound1;std::uint8_t Pad2640[8];void* Sound2;
};
static_assert(offsetof(ConstructionType_ZY,Name)==0xf8);
static_assert(offsetof(ConstructionType_ZY,BuildSound)==0x1450);
static_assert(offsetof(ConstructionType_ZY,AlternateBuildSound)==0x1490);
static_assert(offsetof(ConstructionType_ZY,Sound1)==0x2638);
static_assert(offsetof(ConstructionType_ZY,Sound2)==0x2648);
struct ConstructionObject_ZY {
    void** Vtable;std::uint8_t Pad08[0x30];std::uint8_t Signal;
    std::uint8_t Pad39[0x1f];std::int32_t Owner;std::uint8_t Pad5c[0x28];Position_ZY Orientation;
    std::uint8_t Pad90[0xc0];ConstructionState_ZY* Construction;std::uint8_t Pad158[0x140];ConstructionType_ZY* Type;
    std::uint8_t Pad2a0[0x18];void* Registry;std::uint8_t Pad2c0[0x9c];std::uint8_t Attachment;
};
static_assert(offsetof(ConstructionObject_ZY,Signal)==0x38);
static_assert(offsetof(ConstructionObject_ZY,Owner)==0x58);
static_assert(offsetof(ConstructionObject_ZY,Orientation)==0x84);
static_assert(offsetof(ConstructionObject_ZY,Construction)==0x150);
static_assert(offsetof(ConstructionObject_ZY,Type)==0x298);
static_assert(offsetof(ConstructionObject_ZY,Registry)==0x2b8);
static_assert(offsetof(ConstructionObject_ZY,Attachment)==0x35c);
struct ConstructionRuntime_ZY {std::uint8_t Pad00[0x10];std::int32_t Frame;};
static_assert(offsetof(ConstructionRuntime_ZY,Frame)==0x10);
struct ConstructionPlayer_ZY {std::uint8_t Pad00[0x28];game_stl::WString Name;std::uint8_t Pad48[4];std::int32_t Id;std::uint8_t Pad50[0x18];ConstructionType_ZY* Type;float Credits;};
static_assert(offsetof(ConstructionPlayer_ZY,Name)==0x28);
static_assert(offsetof(ConstructionPlayer_ZY,Id)==0x4c);
static_assert(offsetof(ConstructionPlayer_ZY,Type)==0x68);
static_assert(offsetof(ConstructionPlayer_ZY,Credits)==0x70);
struct ConstructionListener_ZY {std::uint8_t Pad00[0x18];std::uint8_t Reference;};
static_assert(offsetof(ConstructionListener_ZY,Reference)==0x18);
}
namespace leaf {
bool Start_Tactical_Construction_ZY(void* self,void* input,void* requestedType,std::int32_t owner,std::uint8_t charge,std::uint8_t playSound) {
    auto* source=static_cast<ConstructionObject_ZY*>(input);auto* type=static_cast<ConstructionType_ZY*>(requestedType);
    if(!source || !type || !source->Construction)return false;
    auto* state=source->Construction;if(state->Building || state->Other)return false;
    auto* runtime=*engine::modes::Manager_Field<ConstructionRuntime_ZY*,0x38>();
    if(state->Cooldown>(runtime?runtime->Frame:0))return false;
    auto* player=::players::Native_Index_Lookup<ConstructionPlayer_ZY*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),owner);
    if(!player || !Child_Id_Lookup_Then_Flag_Clear(source,player,0))return false;
    if(charge) {
        const auto cost=Scaled_Tactical_Cost_QB(type,player);
        if(static_cast<float>(cost)>player->Credits) {
            Debug_Printf_RZ("Player %S(%d) (w/ %d credits): Can't afford to build %s (%d credits)\012",player->Name.c_str(),player->Id,_mm_cvttss_si32(_mm_set_ss(player->Credits)),type->Name.c_str(),cost);
            return false;
        }
        Player_Add_Credits_NF(player,static_cast<float>(static_cast<std::int32_t>(0u-static_cast<std::uint32_t>(cost))),0);
    }
    PaddedPosition_ZY position;Object_Bone_Position_TD(self,&position,source);
    auto* building=static_cast<ConstructionObject_ZY*>(Create_Object_ZI(source->Registry,type,owner,&position,&source->Orientation,1,0));
    if(!building)return false;
    Set_Object_Health_Clamped(building,(0x1.47ae14p-7f));Notify_Behaviors_And_Players_RI(building);
    state=source->Construction;state->Building=building;state->Owner=owner;
    void* listener=self?&static_cast<ConstructionListener_ZY*>(self)->Reference:nullptr;
    Attach_Signal_If_Present_QP(statics::Signal_Generator(),&building->Signal,listener,0x28);
    ::leaf::Notify_Child_If_Flag_38_Entry(source,owner);
    Notify_Owner_Visibility_VR(source,Current_Pointer(::players::Primary_Field<void>()));
    if(building->Attachment!=0xff) {
        // Signature from 14042ddda: rcx building, edx interface 42, slot 2 returns pointer.
        void* attachment=reinterpret_cast<void*(*)(void*,std::uint32_t)>(building->Vtable[2])(building,42);
        if(attachment) {
            reimpl::original<void(*)(void*,void*,void*)>(0x1405d7500)(attachment,building,source);
            reimpl::original<void(*)(void*,void*,std::uint8_t)>(0x1405d75e0)(attachment,building,1);
        }
    }
    (+[](void* receiver, void* linked) -> void { ::gameobject::Set_Linked_Object(static_cast<GameObjectClass*>(receiver), static_cast<GameObjectClass*>(linked)); })(building,source);
    Change_Object_Animation_YF(source,0x74,0xffff,0,0,1,0,0,0,0);
    if(owner==Current_Pointer_Field_4C(::players::Primary_Field<void>()) && playSound) {
        void* sound=building->Type->AlternateBuildSound;if(!sound)sound=building->Type->BuildSound;
        if(sound)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0,0,0);
    }
    for(int index=0;index<2;++index) {
        player=::players::Native_Index_Lookup<ConstructionPlayer_ZY*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),building->Owner);
        auto* faction=player?player->Type:nullptr;void* sound=index==0?faction->Sound1:faction->Sound2;
        if(sound)Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,building,0,0);
    }
    Debug_Printf_RZ("%s: Tactical construction of '%s' is underway\012",source->Type->Name.c_str(),building->Type->Name.c_str());
    if(engine::development::Background() && !engine::development::Environment("EAW_FORK_SKIRMISH_SEED").empty())
        std::fprintf(stderr,"Fork construction frame=%d owner=%d source=%s building=%s position=%.2f,%.2f,%.2f\n",
            runtime?runtime->Frame:-1,owner,source->Type->Name.c_str(),building->Type->Name.c_str(),
            position.Position.X,position.Position.Y,position.Position.Z);
    state->Progress=0;state->Cooldown=0;return true;
}
REIMPL_REPLACE(0x14042dbd0,leaf::Start_Tactical_Construction_ZY);
}

#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_ts/leaf_api_ts.hpp"
#include "game/leaf/leaf_yp/leaf_api_yp.hpp"
#include "game/leaf/leaf_zr/leaf_api_zr.hpp"
namespace {
struct DetailNode_ZY {DetailNode_ZY* Left;DetailNode_ZY* Parent;DetailNode_ZY* Right;std::uint8_t Color,Nil;std::uint8_t Pad1a[6];std::uintptr_t Type;void* Object;std::uint32_t Count;std::uint32_t Padding;};
static_assert(offsetof(DetailNode_ZY,Left)==0);
static_assert(offsetof(DetailNode_ZY,Parent)==8);
static_assert(offsetof(DetailNode_ZY,Right)==0x10);
static_assert(offsetof(DetailNode_ZY,Color)==0x18);
static_assert(offsetof(DetailNode_ZY,Nil)==0x19);
static_assert(offsetof(DetailNode_ZY,Type)==0x20);
static_assert(offsetof(DetailNode_ZY,Object)==0x28);
static_assert(offsetof(DetailNode_ZY,Count)==0x30);
static_assert(sizeof(DetailNode_ZY)==0x38);
struct DetailTree_ZY {DetailNode_ZY* Head;std::uint64_t Size;};
struct DetailLocation_ZY {DetailNode_ZY* Parent;std::uint32_t Left;std::uint32_t Padding;};
static_assert(offsetof(DetailLocation_ZY,Parent)==0);
static_assert(offsetof(DetailLocation_ZY,Left)==8);
struct DetailEntry_ZY {void* Object;std::uint8_t Pad08[0x180];};
static_assert(sizeof(DetailEntry_ZY)==0x188);
struct DetailPanel_ZY {std::uint8_t Pad00[0x560];DynamicVectorClass<void*> Buttons;std::uint8_t Pad578[0x868];DetailEntry_ZY* Entries;};
static_assert(offsetof(DetailPanel_ZY,Buttons)==0x560);
static_assert(offsetof(DetailPanel_ZY,Entries)==0xde0);
struct DetailButton_ZY {void** Vtable;std::uint8_t Pad08[0xb4];std::uint32_t Flags;};
static_assert(offsetof(DetailButton_ZY,Flags)==0xbc);
DetailNode_ZY* Next_Detail_Node_ZY(DetailNode_ZY* node) {
    if(!node->Right->Nil){node=node->Right;while(!node->Left->Nil)node=node->Left;return node;}
    auto* parent=node->Parent;while(!parent->Nil && node==parent->Right){node=parent;parent=parent->Parent;}return parent;
}
void Tidy_Detail_Tree_ZY(DetailTree_ZY& tree) {
    auto* node=tree.Head->Parent;
    while(!node->Nil) {
        reimpl::original<void(*)(void*,void*,void*)>(0x14010cb00)(&tree,&tree,node->Right);
        auto* next=node->Left;game_stl::Game_Delete(node,0x38);node=next;
    }
    game_stl::Game_Delete(tree.Head,0x38);
}
}
namespace leaf {
std::uint32_t Populate_Ground_Detail_ZY(void* self,std::int32_t index,void* control) {
    auto* panel=static_cast<DetailPanel_ZY*>(self);void* object=panel->Entries[index].Object;
    auto* player=Slice_Player_ZY(static_cast<SliceObject_ZY*>(object)->Owner);
    DetailTree_ZY tree;tree.Size=0;tree.Head=static_cast<DetailNode_ZY*>(game_stl::Game_New(0x38));
    tree.Head->Left=tree.Head;tree.Head->Parent=tree.Head;tree.Head->Right=tree.Head;tree.Head->Color=1;tree.Head->Nil=1;
    const bool known=Has_Ground_Visibility_QL(object,-1);
    if(!known && !Has_Ground_Visibility_Or_Bit7_QL(object,-1)){Tidy_Detail_Tree_ZY(tree);return 0;}
    auto* members=static_cast<DynamicVectorClass<void*>*>(::statics::Field_Subobject_Or_Null<0xb8, 0xd8>(object));
    for(std::int32_t i=0;i<members->ActiveCount;++i) {
        void* member=members->Vector[i];if(!Child_Id_Lookup_Then_Flag_Clear(member,player,0))continue;
        auto key=reinterpret_cast<std::uintptr_t>(member?GameObject_Get_Effective_Type_OV(member):nullptr);
        auto* found=tree.Head;auto* cursor=tree.Head->Parent;
        while(!cursor->Nil) {if(cursor->Type<key)cursor=cursor->Right;else{found=cursor;cursor=cursor->Left;}}
        if(!found->Nil && found->Type<=key && found!=tree.Head){++found->Count;continue;}
        DetailLocation_ZY location;location.Parent=tree.Head->Parent;location.Left=0;
        cursor=tree.Head->Parent;found=tree.Head;
        while(!cursor->Nil) {
            location.Parent=cursor;location.Left=key<=cursor->Type;
            if(location.Left){found=cursor;cursor=cursor->Left;}else cursor=cursor->Right;
        }
        if(found->Nil || key<found->Type) {
            if(tree.Size==0x492492492492492ull)leaf::Throw_Vector_Too_Long_RZ();
            auto* added=static_cast<DetailNode_ZY*>(game_stl::Game_New(0x38));
            added->Type=key;added->Object=nullptr;added->Count=0;added->Padding=0;
            added->Left=tree.Head;added->Parent=tree.Head;added->Right=tree.Head;added->Color=0;added->Nil=0;
            found=static_cast<DetailNode_ZY*>(Insert_Tree_Node_QI(&tree,&location,added));
        }
        found->Object=member;found->Count=1; // copied record's last dword is unspecified padding.
    }
    if(!tree.Size){Tidy_Detail_Tree_ZY(tree);return 0;}
    std::uint32_t total=0;
    for(auto* node=tree.Head->Left;node!=tree.Head;node=Next_Detail_Node_ZY(node)) {
        auto* runtime=Runtime_ZY_Get();std::int32_t mode=*engine::modes::Manager_Field<std::int32_t,0x1c>();
        // Signature from 1402f27e0: rcx runtime only, slot 28 returns eax.
        if(runtime)mode=reinterpret_cast<std::int32_t(*)(void*)>(runtime->Vtable[28])(runtime);
        total+=static_cast<std::uint32_t>(Field_Pair_By_Index(reinterpret_cast<void*>(node->Type),mode))*node->Count;
    }
    Populate_Fleet_Detail_ZR(self,tree.Head->Left->Object,0,static_cast<std::int32_t>(total),control,0,0);
    void* prototype=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x1ea));
    std::int32_t offset=0;std::int32_t column=0;
    for(auto* node=tree.Head->Left;node!=tree.Head;node=Next_Detail_Node_ZY(node)) {
        const auto wideOffset=static_cast<std::intptr_t>(offset);
        auto* button=static_cast<DetailButton_ZY*>(Clone_Component_YP(prototype,0,nullptr,reinterpret_cast<void*>(wideOffset)));
        // Signatures from call sites 1402f28cf/db: rcx button, edx zero, slots 15/22; r8 only vtable scratch.
        reinterpret_cast<void(*)(void*,std::uint32_t)>(button->Vtable[15])(button,0);
        reinterpret_cast<void(*)(void*,std::uint32_t)>(button->Vtable[22])(button,0);
        const auto capacity=panel->Buttons.VectorMax;
        if(panel->Buttons.ActiveCount>=capacity)Resize_Pointer_Vector_BV(&panel->Buttons,static_cast<std::uint32_t>(capacity+((capacity/10<10)?10:capacity/10)),0,1);
        panel->Buttons.Vector[panel->Buttons.ActiveCount]=button;++panel->Buttons.ActiveCount;
        Configure_Object_Icon_TS(reinterpret_cast<std::uintptr_t>(self),button,node->Object,reinterpret_cast<void*>(node->Type),static_cast<std::int32_t>(node->Count),known,0,0);
        // Signature from 1402f2969: rcx button, edx flags, slot 44.
        reinterpret_cast<void(*)(void*,std::uint32_t)>(button->Vtable[44])(button,button->Flags);
        auto** table=button->Vtable;
        auto* dimensions=static_cast<float*>(statics::Field_Subobject_Or_Null<0x80, 0x2e0>(button));
        // Signature from 1402f2981: rcx button, xmm1 dimension, slot 8.
        reinterpret_cast<void(*)(void*,float)>(table[8])(button,*dimensions);
        Set_Pointer_Slot_RX(button,reinterpret_cast<void*>(wideOffset),1);
        PaddedPosition_ZY output;
        // Signature from 1402f299f: rcx button, rdx stack output, slot 85 returns pointer.
        auto* size=reinterpret_cast<float*(*)(void*,void*)>(button->Vtable[85])(button,&output);
        const auto width=_mm_cvttss_si32(_mm_set_ss(std::ceil(*size)));
        offset=static_cast<std::int32_t>(static_cast<std::uint32_t>(offset)+static_cast<std::uint32_t>(width));
        if(column==0) {const auto half=width/2;Set_Pointer_Slot_RX(button,reinterpret_cast<void*>(static_cast<std::intptr_t>(half)),1);offset+=half;++column;}
        else if(++column>=6) {Set_Pointer_Slot_RX(button,reinterpret_cast<void*>(1),0);column=0;offset=0;}
    }
    Tidy_Detail_Tree_ZY(tree);return 1;
}
REIMPL_REPLACE(0x1402f25a0,leaf::Populate_Ground_Detail_ZY);
}

#include "game/leaf/leaf_mp/leaf_api_mp.hpp"
#include "game/leaf/leaf_xk/leaf_api_xk.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/foundation/reference_fixups.hpp"
namespace {
struct LoadedAttachment_ZY {std::uint8_t Prefix[0x18];game_stl::String Name;};
static_assert(sizeof(LoadedAttachment_ZY)==0x38);
struct LoadedObject_ZY {
    std::uint8_t Padding0[0x50];
    std::uint32_t Id;
    std::uint32_t Generation;
    std::int32_t Owner;
    float Health;
    game_stl::Vector<LoadedAttachment_ZY> Attachments;
    Position_ZY Position;
    Position_ZY Orientation;
    Position_ZY PreviousOrientation;
    Position_ZY Velocity;
    std::uint8_t Paddinga8[0x1f0];
    void* Type;
    std::uint8_t Padding2a0[0x10];
    std::uint64_t Parent;
    std::uint8_t Padding2b8[0x10];
    std::uint32_t Category;
    std::uint8_t Padding2cc[0x1c];
    std::uint64_t Target;
    std::uint32_t TargetId;
    std::uint8_t Padding2f4[0xc];
    std::uint32_t Animation;
    std::int32_t LastDamageTick;
    std::uint8_t Padding308[0x18];
    std::uint32_t State;
    std::uint32_t TeamId;
    std::uint32_t Formation;
    std::uint32_t Order;
    std::uint8_t Selected;
    std::uint8_t Visible;
    std::uint8_t Padding332[0x6a];
    std::uint8_t Active;
    std::uint8_t Enabled;
    std::uint8_t Padding39e[0x1];
    std::uint8_t Hidden;
    std::uint8_t Flags0;
    std::uint8_t Flags1;
    std::uint8_t Flags2;
    std::uint8_t Flags3;
    std::uint8_t Flags4;
    std::uint8_t Padding3a5[0x1];
    std::uint8_t Flags6;
    std::uint8_t Flags7;
    std::uint32_t Status;
    std::uint8_t Pending;
    std::uint8_t Padding3ad[0x3];
    std::uint32_t Timer;
    std::uint8_t Paused;
    std::uint8_t Padding3b5[0x13];
    std::uint8_t Registered;
    std::uint8_t Padding3c9[0x2];
    std::uint8_t SpawnEnabled;
    std::uint8_t UpdateEnabled;
};
static_assert(offsetof(LoadedObject_ZY,Id)==0x50);
static_assert(offsetof(LoadedObject_ZY,Generation)==0x54);
static_assert(offsetof(LoadedObject_ZY,Owner)==0x58);
static_assert(offsetof(LoadedObject_ZY,Health)==0x5c);
static_assert(offsetof(LoadedObject_ZY,Attachments)==0x60);
static_assert(offsetof(LoadedObject_ZY,Position)==0x78);
static_assert(offsetof(LoadedObject_ZY,Orientation)==0x84);
static_assert(offsetof(LoadedObject_ZY,PreviousOrientation)==0x90);
static_assert(offsetof(LoadedObject_ZY,Velocity)==0x9c);
static_assert(offsetof(LoadedObject_ZY,Type)==0x298);
static_assert(offsetof(LoadedObject_ZY,Parent)==0x2b0);
static_assert(offsetof(LoadedObject_ZY,Category)==0x2c8);
static_assert(offsetof(LoadedObject_ZY,Target)==0x2e8);
static_assert(offsetof(LoadedObject_ZY,TargetId)==0x2f0);
static_assert(offsetof(LoadedObject_ZY,Animation)==0x300);
static_assert(offsetof(LoadedObject_ZY,LastDamageTick)==0x304);
static_assert(offsetof(LoadedObject_ZY,State)==0x320);
static_assert(offsetof(LoadedObject_ZY,TeamId)==0x324);
static_assert(offsetof(LoadedObject_ZY,Formation)==0x328);
static_assert(offsetof(LoadedObject_ZY,Order)==0x32c);
static_assert(offsetof(LoadedObject_ZY,Selected)==0x330);
static_assert(offsetof(LoadedObject_ZY,Visible)==0x331);
static_assert(offsetof(LoadedObject_ZY,Active)==0x39c);
static_assert(offsetof(LoadedObject_ZY,Enabled)==0x39d);
static_assert(offsetof(LoadedObject_ZY,Hidden)==0x39f);
static_assert(offsetof(LoadedObject_ZY,Flags0)==0x3a0);
static_assert(offsetof(LoadedObject_ZY,Flags1)==0x3a1);
static_assert(offsetof(LoadedObject_ZY,Flags2)==0x3a2);
static_assert(offsetof(LoadedObject_ZY,Flags3)==0x3a3);
static_assert(offsetof(LoadedObject_ZY,Flags4)==0x3a4);
static_assert(offsetof(LoadedObject_ZY,Flags6)==0x3a6);
static_assert(offsetof(LoadedObject_ZY,Flags7)==0x3a7);
static_assert(offsetof(LoadedObject_ZY,Status)==0x3a8);
static_assert(offsetof(LoadedObject_ZY,Pending)==0x3ac);
static_assert(offsetof(LoadedObject_ZY,Timer)==0x3b0);
static_assert(offsetof(LoadedObject_ZY,Paused)==0x3b4);
static_assert(offsetof(LoadedObject_ZY,Registered)==0x3c8);
static_assert(offsetof(LoadedObject_ZY,SpawnEnabled)==0x3cb);
static_assert(offsetof(LoadedObject_ZY,UpdateEnabled)==0x3cc);

struct SavedBehavior_ZY {std::uint32_t Hash,State,Flags;std::uint32_t Padding;std::uint64_t Identity;};
static_assert(sizeof(SavedBehavior_ZY)==0x18);
static_assert(offsetof(SavedBehavior_ZY,Identity)==0x10);
struct LoadedBehavior_ZY {void** Vtable;std::uint8_t Pad08[0x10];std::uint64_t Identity;std::uint8_t Pad20[0x10];std::uint32_t State;std::uint8_t Pad34[8];std::uint32_t Flags;};
static_assert(offsetof(LoadedBehavior_ZY,Identity)==0x18);
static_assert(offsetof(LoadedBehavior_ZY,State)==0x30);
static_assert(offsetof(LoadedBehavior_ZY,Flags)==0x3c);
std::uint8_t Read_Object_Chunk_ZY(void* reader,void* output,std::uint32_t bytes) {
    return static_cast<ChunkReaderClass*>(reader)->Read(output,bytes,nullptr);
}
}
namespace leaf {
std::uint32_t Load_Object_Core_ZY(void* self,void* reader,std::uint8_t compact,std::uint8_t updateTransform) {
    auto* object=static_cast<LoadedObject_ZY*>(self);
    engine::saves::Saved_Damage_Tick timing;
    for(auto* entry=object->Attachments.First;entry!=object->Attachments.Last;++entry)
        gameobject::Destroy_Delayed_Damage(entry);
    object->Attachments.Last=object->Attachments.First;
    std::int32_t count=0;std::uint8_t success=1;
    while(static_cast<ChunkReaderClass*>(reader)->Open_Micro_Chunk()) {
        const auto tag=static_cast<ChunkReaderClass*>(reader)->Cur_Micro_Chunk_Id();
        switch(tag) {
        case 0:Read_Object_Chunk_ZY(reader,&object->Id,sizeof(object->Id));break;
        case 3:Read_Object_Chunk_ZY(reader,&object->Health,sizeof(object->Health));break;
        case 4:Read_Object_Chunk_ZY(reader,&object->Position,sizeof(object->Position));break;
        case 7:Read_Object_Chunk_ZY(reader,&object->Hidden,sizeof(object->Hidden));break;
        case 8:Read_Object_Chunk_ZY(reader,&object->Flags0,sizeof(object->Flags0));break;
        case 11:Read_Object_Chunk_ZY(reader,&object->Active,sizeof(object->Active));break;
        case 12:Read_Object_Chunk_ZY(reader,&object->Category,sizeof(object->Category));break;
        case 15:Read_Object_Chunk_ZY(reader,&object->Generation,sizeof(object->Generation));break;
        case 18:Read_Object_Chunk_ZY(reader,&object->PreviousOrientation,sizeof(object->PreviousOrientation));break;
        case 20:Read_Object_Chunk_ZY(reader,&object->Pending,sizeof(object->Pending));break;
        case 21:Read_Object_Chunk_ZY(reader,&object->Velocity,sizeof(object->Velocity));break;
        case 23:Read_Object_Chunk_ZY(reader,&object->TargetId,sizeof(object->TargetId));break;
        case 30:Read_Object_Chunk_ZY(reader,&object->Flags7,sizeof(object->Flags7));break;
        case 32:Read_Object_Chunk_ZY(reader,&object->Paused,sizeof(object->Paused));break;
        case 33:Read_Object_Chunk_ZY(reader,&object->Status,sizeof(object->Status));break;
        case 34:Read_Object_Chunk_ZY(reader,&object->Selected,sizeof(object->Selected));break;
        case 38:Read_Object_Chunk_ZY(reader,&object->Flags1,sizeof(object->Flags1));break;
        case 39:Read_Object_Chunk_ZY(reader,&object->State,sizeof(object->State));break;
        case 40:Read_Object_Chunk_ZY(reader,&object->Registered,sizeof(object->Registered));break;
        case 41:Read_Object_Chunk_ZY(reader,&object->SpawnEnabled,sizeof(object->SpawnEnabled));break;
        case 42:Read_Object_Chunk_ZY(reader,&object->Enabled,sizeof(object->Enabled));break;
        case 43:Read_Object_Chunk_ZY(reader,&object->Animation,sizeof(object->Animation));break;
        case engine::saves::Damage_Tick_Record::Tag:
            if(!compact && !updateTransform) timing.Read(*static_cast<ChunkReaderClass*>(reader));
            break;
        case 44:Read_Object_Chunk_ZY(reader,&object->Flags6,sizeof(object->Flags6));break;
        case 45:Read_Object_Chunk_ZY(reader,&object->Flags2,sizeof(object->Flags2));break;
        case 50:Read_Object_Chunk_ZY(reader,&object->Visible,sizeof(object->Visible));break;
        case 51:Read_Object_Chunk_ZY(reader,&object->Timer,sizeof(object->Timer));break;
        case 52:Read_Object_Chunk_ZY(reader,&object->Flags4,sizeof(object->Flags4));break;
        case 53:Read_Object_Chunk_ZY(reader,&object->UpdateEnabled,sizeof(object->UpdateEnabled));break;
        case 54:Read_Object_Chunk_ZY(reader,&object->Formation,sizeof(object->Formation));break;
        case 55:Read_Object_Chunk_ZY(reader,&object->TeamId,sizeof(object->TeamId));break;
        case 57:Read_Object_Chunk_ZY(reader,&object->Flags3,sizeof(object->Flags3));break;
        case 59:Read_Object_Chunk_ZY(reader,&object->Order,sizeof(object->Order));break;

        case 9:Read_Object_Chunk_ZY(reader,&count,4);break;
        case 5:Read_Object_Chunk_ZY(reader,&object->Orientation,12);object->PreviousOrientation=object->Orientation;break;
        case 6:case 22: {
            auto* slot=tag==6?&object->Parent:&object->Target;
            success&=Read_Object_Chunk_ZY(reader,slot,(static_cast<std::uint32_t>(compact)^1u)*4+4);
            if(*slot)foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(slot),*slot,0,0);
            break;
        }
        case 2:
            success&=Read_Object_Chunk_ZY(reader,&object->Owner,4);
            if(!Slice_Player_ZY(object->Owner)) {
                Log_Warn_Message_Popup("An object was saved with a Player ID that no longer exists! Destroying this object.");
                static_cast<ChunkReaderClass*>(reader)->Close_Micro_Chunk();return 0;
            }break;
        case 1:
            if(success==1) {
                std::uint32_t hash[4];Read_Object_Chunk_ZY(reader,hash,4);
                void* type=Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0x0>(),hash[0]);
                if(!type)success=0;
                else {
                    if(object->Type!=type) {
                        if(object->Type) {
                            // Signature from 14039d31f: rcx old type; rdx is vtable scratch; release slot 1.
                            auto** table=*static_cast<void***>(object->Type);reinterpret_cast<void(*)(void*)>(table[1])(object->Type);
                        }
                        engine::simulation::Object_Type_Changed();
                        object->Type=type;
                        // Signature from 14039d32f: rcx new type only; reference acquisition slot 0.
                        auto** table=*static_cast<void***>(type);reinterpret_cast<void(*)(void*)>(table[0])(type);
                    }
                    Initialize_Game_Object_ZM(object,1,compact,1);
                }
            }break;
        case 10:case 13:case 31:case 35:
            if(success==1) {
                const auto stride=tag==10?4u:tag==13?8u:tag==31?12u:24u;
                const auto address=tag==10?0x140b2ce10ull:tag==13?0x140b2cfc0ull:tag==31?0x140b2d310ull:0x140b2d810ull;
                auto* records=reimpl::at<std::uint32_t>(address);
                Read_Object_Chunk_ZY(reader,records,static_cast<std::uint32_t>(count)*stride);
                for(std::int32_t i=0;i<count;++i) {
                    auto* record=records+static_cast<std::size_t>(i)*(stride/4);
                    auto* behavior=static_cast<LoadedBehavior_ZY*>(Create_Behavior_By_Hash_MP(record[0]));
                    if(!behavior)continue;
                    Attach_Behavior_PU(object,behavior,1);
                    if(tag!=10) {
                        behavior->State=record[1];
                        // Signatures from 14039d423/49f/51d: rcx behavior, rdx object; r8 is vtable scratch; slot 12.
                        reinterpret_cast<void(*)(void*,void*)>(behavior->Vtable[12])(behavior,object);
                    }
                    if(tag==31 || tag==35)behavior->Flags=record[2];
                    if(tag==35) {
                        std::uint64_t saved;std::memcpy(&saved,record+4,8);
                        foundation::register_saved_identity(saved,reinterpret_cast<std::uint64_t>(&behavior->Identity));
                    }
                }
            }break;
        default:break;
        }
        static_cast<ChunkReaderClass*>(reader)->Close_Micro_Chunk();
    }
    // Type initialization clears the whole qword at +0x300. Restore only
    // after that reset and after the serialized object ID is known.
    if(success && !compact && !updateTransform)object->LastDamageTick=timing.For_Object(object->Id);
    if(success && updateTransform)Update_Object_Transform_XK(object,1);
    return success;
}
REIMPL_REPLACE(0x14039ce40,leaf::Load_Object_Core_ZY);
}

#include "game/leaf/leaf_sc/leaf_api_sc.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_we/leaf_api_we.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_xl/leaf_api_xl.hpp"
#include "game/leaf/leaf_yl/leaf_api_yl.hpp"
namespace {
struct CompanyType_ZY {std::uint8_t Pad00[0x20];std::uint8_t Ground;std::uint8_t Pad21[0x11f];game_stl::WString Name;std::uint8_t Pad160[0x7d8];EffectChoice_ZY* Transports;std::int32_t TransportCount;std::uint8_t Pad944[0x14];EffectChoice_ZY* Members;std::int32_t MemberCount;};
static_assert(offsetof(CompanyType_ZY,Ground)==0x20);
static_assert(offsetof(CompanyType_ZY,Name)==0x140);
static_assert(offsetof(CompanyType_ZY,Transports)==0x938);
static_assert(offsetof(CompanyType_ZY,TransportCount)==0x940);
static_assert(offsetof(CompanyType_ZY,Members)==0x958);
static_assert(offsetof(CompanyType_ZY,MemberCount)==0x960);
struct CompanyObject_ZY {void** Vtable;std::uint8_t Pad08[0x70];Position_ZY Position;std::uint8_t Pad84[0x214];SliceType_ZY* Type;std::uint8_t Pad2a0[0x18];void* Registry;};
static_assert(offsetof(CompanyObject_ZY,Position)==0x78);
static_assert(offsetof(CompanyObject_ZY,Type)==0x298);
static_assert(offsetof(CompanyObject_ZY,Registry)==0x2b8);
struct CompanyFleet_ZY {std::uint8_t Pad00[0x28];void* Owner;};
static_assert(offsetof(CompanyFleet_ZY,Owner)==0x28);
void Copy_Company_WString_ZY(game_stl::WString* dest,const game_stl::WString& source) {
    dest->Pointer=nullptr;dest->Size=0;dest->Capacity=0;
    if(source.Size<8){std::memcpy(dest->Buffer,source.c_str(),16);dest->Capacity=7;}
    else {
        auto capacity=source.Size|7;if(capacity>0x7ffffffffffffffeull)capacity=0x7ffffffffffffffeull;
        dest->Pointer=static_cast<wchar_t*>(leaf::Allocate_Count_Wchars_IY(dest,capacity+1));
        std::memmove(dest->Pointer,source.c_str(),source.Size*2+2);dest->Capacity=capacity;
    }
    dest->Size=source.Size;
}
}
namespace leaf {
void* Create_Ground_Company_ZY(void*,void* input,void* planetInput,std::int32_t owner) {
    auto* type=static_cast<CompanyType_ZY*>(input);auto* planet=static_cast<CompanyObject_ZY*>(planetInput);
    bool existingGround=false;
    auto* surface=static_cast<DynamicVectorClass<void*>*>(::statics::Field_Subobject_Or_Null<0xb8, 0xc0>(planet));
    if(surface)for(std::int32_t i=0;i<surface->ActiveCount;++i) {
        void* object=surface->Vector[i];
        if(object && !static_cast<std::uint8_t>(Get_Object_Gate(object)) && Relate_Related_Owner_Pair_Entry(object,static_cast<std::uintptr_t>(owner),0)==1){existingGround=true;break;}
    }
    PaddedPosition_ZY orientation;orientation.Position={0,0,0};
    if(type->TransportCount<1 || !type->Transports[0].Type)return nullptr;
    PaddedPosition_ZY position;position.Position=planet->Position;
    void* transport=Create_Object_ZI(planet->Registry,type->Transports[0].Type,owner,&position,&orientation,1,0);
    auto gate=static_cast<std::uint8_t>(Get_Object_Gate(transport));
    // Signature from 140401065: rcx transport, edx interface 5, r8 only vtable scratch.
    void* behavior=reinterpret_cast<void*(*)(void*,std::uint32_t)>((*static_cast<void***>(transport))[2])(transport,5);
    game_stl::WString name,copy;Copy_Company_WString_ZY(&name,type->Name);Copy_Company_WString_ZY(&copy,name);
    Assign_Owner_Wide_Name_SO(behavior,transport,&copy);Set_Indirect_Pointer_SC(behavior,transport,type);
    bool addedGround=false;bool allowSurface=true;
    const auto count=type->MemberCount;
    for(std::int32_t i=0;i<count;++i) {
        auto* memberType=reinterpret_cast<CompanyType_ZY*>(type->Members[i].Type);
        void* member=Create_Object_ZI(planet->Registry,memberType,owner,&position,&orientation,1,0);
        Add_Transport_Member_AF(behavior,transport,member);
        if(!gate){gate=static_cast<std::uint8_t>(Get_Object_Gate(member));if(gate==1)addedGround=true;}
        if(memberType->Ground==1 && (gate==1 || !existingGround))allowSurface=false;
    }
    // Signature from 140401283: rcx planet, edx interface 3.
    void* planetBehavior=reinterpret_cast<void*(*)(void*,std::uint32_t)>(planet->Vtable[2])(planet,3);
    if(!static_cast<std::uint8_t>(Flag_B9_Or_Linked_2C8_Entry(planet->Type,planet))) {
        Debug_Printf_RZ("Planet %s: Can't link newly built ground company to planet surface - surface not accessible.\012",planet->Type->Name.c_str());allowSurface=false;
    }
    const auto slots=Count_Entries_Without_Flag2_Entry(planetBehavior,planet);
    if(slots<*engine::config::Game_Constants_Field<std::int32_t,0x10c8>()) {
        if(allowSurface) {
            Debug_Printf_RZ("Planet %s: Linking newly built ground company transport to planet surface.\012",planet->Type->Name.c_str());
            Attach_Unowned_Object_WI(behavior,transport,planet);game_stl::Tidy(&name);return transport;
        }
    } else Debug_Printf_RZ("Planet %s: Can't link newly built ground company transport to planet surface - slots full.\012",planet->Type->Name.c_str());
    Slice_Player_ZY(owner);
    Debug_Printf_RZ("Planet %s: Linking newly built ground company transport to orbit.\012",planet->Type->Name.c_str());
    void* fleetType=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),foundation::Galactic_Fleet_Type_Name);
    PaddedPosition_ZY fleetPosition;fleetPosition.Position=planet->Position;
    PaddedPosition_ZY fleetOrientation;fleetOrientation.Position={0,0,0};
    void* fleet=Create_Object_ZI(planet->Registry,fleetType,owner,&fleetPosition,&fleetOrientation,1,0);
    // Signature from 1404013b3: rcx fleet, edx interface 4; r8 vtable scratch.
    auto* fleetBehavior=static_cast<CompanyFleet_ZY*>(reinterpret_cast<void*(*)(void*,std::uint32_t)>((*static_cast<void***>(fleet))[2])(fleet,4));
    auto* serial=&events::Fleet_Name_Sequence();const auto number=*serial;*serial=number+1;
    auto* localized=static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_OBJECT_GALACTIC_FLEET"));
    wchar_t text[128];Format_Wide_Counted_IY(text,128,L"%s %d",localized->c_str(),number);
    game_stl::WString fleetName;fleetName.Pointer=nullptr;fleetName.Size=0;fleetName.Capacity=7;
    Assign_Wide_Text_TC(&fleetName,text,std::wcslen(text));Copy_Company_WString_ZY(&copy,fleetName);
    Assign_Member_WString_And_Tidy_ST(fleetBehavior,fleet,&copy);
    Attach_Team_Member_WE(fleetBehavior,fleetBehavior->Owner,transport);
    std::int32_t slot=0;
    if(addedGround)slot=reimpl::original<std::int32_t(*)(void*,void*,void*)>(0x140431c20)(fleetBehavior,fleet,planet);
    Attach_Fleet_To_Planet_XL(fleetBehavior,fleet,planet,slot,0);
    Set_Fleet_Tether_Target_YL(fleetBehavior,fleet,nullptr,0);
    game_stl::Tidy(&fleetName);game_stl::Tidy(&name);return transport;
}
REIMPL_REPLACE(0x140400f30,leaf::Create_Ground_Company_ZY);
}

#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include "game/render/model_hierarchy.hpp"
namespace {
struct ProductionEntry_ZY {CompanyType_ZY* Type;std::int32_t Created,Requested,Remaining;std::uint32_t Padding;};
static_assert(sizeof(ProductionEntry_ZY)==0x18);
static_assert(offsetof(ProductionEntry_ZY,Created)==8);
static_assert(offsetof(ProductionEntry_ZY,Requested)==0xc);
static_assert(offsetof(ProductionEntry_ZY,Remaining)==0x10);
struct ProductionState_ZY {std::uint8_t Pad00[8];game_stl::Vector<ProductionEntry_ZY> Entries;std::uint8_t Pad20[0x18];game_stl::Vector<std::int32_t> Bones;};
static_assert(offsetof(ProductionState_ZY,Entries)==8);
static_assert(offsetof(ProductionState_ZY,Bones)==0x38);
struct ProductionObject_ZY {std::uint8_t Pad00[0x38];std::uint8_t Signal;std::uint8_t Pad39[0x1f];std::int32_t Owner;
    std::uint8_t Pad5c[0x1c];Position_ZY Position,Orientation;std::uint8_t Pad90[0x88];ProductionState_ZY* Production;
    std::uint8_t Pad120[0x178];void* Type;void* Renderable;std::uint8_t Pad2a8[0xfa];std::uint8_t Flags;
    std::uint8_t Pad3a3[0x28];std::uint8_t SpawnEnabled;};
static_assert(offsetof(ProductionObject_ZY,Signal)==0x38);
static_assert(offsetof(ProductionObject_ZY,Owner)==0x58);
static_assert(offsetof(ProductionObject_ZY,Position)==0x78);
static_assert(offsetof(ProductionObject_ZY,Orientation)==0x84);
static_assert(offsetof(ProductionObject_ZY,Production)==0x118);
static_assert(offsetof(ProductionObject_ZY,Type)==0x298);
static_assert(offsetof(ProductionObject_ZY,Renderable)==0x2a0);
static_assert(offsetof(ProductionObject_ZY,Flags)==0x3a2);
static_assert(offsetof(ProductionObject_ZY,SpawnEnabled)==0x3cb);
struct ProductionOffsets_ZY {std::uint8_t Pad00[0xac0];float* Offsets;std::int32_t Count;};
static_assert(offsetof(ProductionOffsets_ZY,Offsets)==0xac0);
static_assert(offsetof(ProductionOffsets_ZY,Count)==0xac8);
struct ProductionMemberType_ZY {std::uint8_t Pad00[0x67];std::uint8_t TeamMember;};
static_assert(offsetof(ProductionMemberType_ZY,TeamMember)==0x67);
struct ProductionTeamType_ZY {std::uint8_t Pad00[0x1e44];std::int32_t Maximum;};
static_assert(offsetof(ProductionTeamType_ZY,Maximum)==0x1e44);
struct ProductionBounds_ZY {Position_ZY Origin,Extent;};
static_assert(offsetof(ProductionBounds_ZY,Extent)==0xc);
struct ProductionMatrix_ZY {float Values[3][4];};
static_assert(sizeof(ProductionMatrix_ZY)==0x30);
void Init_Production_Vector_ZY(DynamicVectorClass<void*>& vector) {
    engine::modes::Install_Vector_Table(&vector,engine::modes::Vector_Kind::Object_Pointers);vector.Vector=nullptr;vector.ActiveCount=0;vector.VectorMax=0;vector.IsAllocated=-1;
}
void Free_Production_Vector_ZY(DynamicVectorClass<void*>& vector) {
    engine::modes::Delete_Object_Pointers(&vector,0);
}
void Append_Production_Vector_ZY(DynamicVectorClass<void*>& vector,void* object) {
    const int capacity=vector.VectorMax;
    if(vector.ActiveCount>=capacity) {
        const int growth=capacity/10;
        leaf::Resize_Pointer_Vector_BV(&vector,capacity+(growth<10?10:growth),0,1);
    }
    vector.Vector[vector.ActiveCount++]=object;
}
void Record_Production_ZY(void* self,ProductionObject_ZY* object,ProductionEntry_ZY& entry,bool nullable) {
    object->Flags|=2;
    void* listener=self?&static_cast<ConstructionListener_ZY*>(self)->Reference:nullptr;
    void* signal=nullable && !object?nullptr:&object->Signal;
    leaf::Attach_Signal_If_Present_QP(statics::Signal_Generator(),signal,listener,0x28);
    ++entry.Created;if(entry.Remaining>0)--entry.Remaining;
}
}
namespace leaf {
void Update_Production_Spawns_ZY(void* self,void* input) {
    auto* source=static_cast<ProductionObject_ZY*>(input);
    if(*engine::modes::Manager_Field<std::uint8_t,0xb0>() || Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>()))return;
    auto* state=source->Production;if(!state || state->Entries.size()!=0)return;
    Collect_Production_Info_TY(self,state);
    auto* runtime=*engine::modes::Manager_Field<ConstructionRuntime_ZY*,0x38>();
    if(!Has_Available_Production_WL(self,state,runtime?runtime->Frame:0) || !source->SpawnEnabled)return;
    PaddedPosition_ZY position;position.Position=source->Position;
    PaddedPosition_ZY orientation;orientation.Position=source->Orientation;
    auto* bounds=static_cast<ProductionBounds_ZY*>(GameObject_Get_Bounds_PA(source));
    float radius=foundation::Vector_Length3(reinterpret_cast<const float*>(&bounds->Extent));
    if(state->Bones.size()!=0) {
        const auto index=foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(),0,static_cast<std::int32_t>(state->Bones.size())-1);
        const auto* bones=state->Bones.First;
        void* model=game::Get_Hierarchy_Model(source->Renderable);
        ProductionMatrix_ZY matrix;alHModel_Copy_Matrix_NF(model,bones[index],&matrix);
        position.Position={matrix.Values[0][3],matrix.Values[1][3],matrix.Values[2][3]};
        PaddedPosition_ZY direction;direction.Position={matrix.Values[0][0],matrix.Values[1][0],matrix.Values[2][0]};
        PaddedPosition_ZY zero;zero.Position={0,0,0};PaddedPosition_ZY angles;
        auto* result=static_cast<Position_ZY*>(Direction_To_Euler_BV(&angles,&zero,&direction));orientation.Position=*result;
        auto* offsets=static_cast<ProductionOffsets_ZY*>(source->Type);if(index<offsets->Count)radius=offsets->Offsets[index];
    }
    float radians=foundation::Degrees_To_Radians(orientation.Position.Z);
    const bool tiny=(std::bit_cast<std::uint32_t>(radians)&0x7f800000u)<=0x1d000000u;
    const float sine=tiny?radians:foundation::Sine(radians);
    const float cosine=tiny?1.0f:foundation::Cosine(radians);
    position.Position.X+=cosine*radius;position.Position.Y+=sine*radius;position.Position.Z+=radius*0.0f;
    auto* next=static_cast<CompanyObject_ZY*>(Find_Next_Mode_Object_PE(engine::modes::Manager_Field<void,0x0>()));
    for(std::uint32_t index=0;index<state->Entries.size();++index) {
        auto* entries=state->Entries.First;auto& entry=entries[index];auto* type=entry.Type;
        if(next && Flags_Mask_Test_Or_Call_810(next->Type,type))continue;
        const bool team=type->MemberCount>0 && reinterpret_cast<ProductionMemberType_ZY*>(type->Members[0].Type)->TeamMember;
        for(std::int32_t i=0;i<entry.Requested;++i) {
            if(!team) {
                DynamicVectorClass<void*> created;Init_Production_Vector_ZY(created);
                Create_Type_Members_ZI(Runtime_ZY_Get()->Registry,type,&position,&orientation,source->Owner,nullptr,&created,0,0,0);
                if(created.ActiveCount==1)Record_Production_ZY(self,static_cast<ProductionObject_ZY*>(created.Vector[0]),entry,true);
                Free_Production_Vector_ZY(created);
            } else {
                DynamicVectorClass<void*> members;Init_Production_Vector_ZY(members);
                auto count=reinterpret_cast<ProductionTeamType_ZY*>(type)->Maximum;if(type->MemberCount<count)count=type->MemberCount;
                for(std::int32_t member=0;member<count;++member) {
                    DynamicVectorClass<void*> created;Init_Production_Vector_ZY(created);
                    Create_Type_Members_ZI(Runtime_ZY_Get()->Registry,type->Members[member].Type,&position,&orientation,source->Owner,nullptr,&created,0,0,0);
                    if(created.ActiveCount==1) {
                        static_cast<ProductionObject_ZY*>(created.Vector[0])->Flags|=2;
                        Append_Production_Vector_ZY(members,created.Vector[0]);
                    }
                    Free_Production_Vector_ZY(created);
                }
                auto* object=static_cast<ProductionObject_ZY*>(Create_Team_ZI(Runtime_ZY_Get()->Registry,&members,type,0,nullptr,0));
                if(object)Record_Production_ZY(self,object,entry,false);
                Free_Production_Vector_ZY(members);
            }
        }
    }
}
REIMPL_REPLACE(0x140593960,leaf::Update_Production_Spawns_ZY);
}

#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_cj/leaf_api_cj.hpp"
#include "game/leaf/leaf_cr/leaf_api_cr.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_oi/leaf_api_oi.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_pz/leaf_api_pz.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_tu/leaf_api_tu.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_xa/leaf_api_xa.hpp"
#include "game/leaf/leaf_xn/leaf_api_xn.hpp"
#include "game/leaf/leaf_xl/leaf_api_xl.hpp"
#include "game/leaf/leaf_zk/leaf_api_zk.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_za/leaf_api_za.hpp"

namespace {
// MovementCoordinatorClass fields read by 1404192b0.
struct PathRecord_ZY {std::uint8_t Bytes[0x34];};
struct CoordinatorPath_ZY {game_stl::Vector<PathRecord_ZY> Records;game_stl::Vector<void*> Links;std::uint32_t Mode;std::uint8_t Tail[0x14];};
static_assert(sizeof(CoordinatorPath_ZY)==0x48);
static_assert(offsetof(CoordinatorPath_ZY,Mode)==0x30);
struct MovementCoordinator_ZY {
    std::uint8_t Pad00[0x10];game_stl::Vector<void*> Members;std::uint8_t Pad28[0x40];
    CoordinatorPath_ZY Path;std::uint8_t Padb0[0x48];game_stl::Vector<MovementOrder_ZY> Orders;
    std::uint8_t Pad110[0xc0];std::int32_t State;std::uint32_t Pad1d4;std::int32_t NextUpdate;
    std::uint8_t Pad1dc[0x34];Position_ZY Position;float Speed;void* Group;std::int32_t Mode;
};
static_assert(offsetof(MovementCoordinator_ZY,Members)==0x10);
static_assert(offsetof(MovementCoordinator_ZY,Path)==0x68);
static_assert(offsetof(MovementCoordinator_ZY,Orders)==0xf8);
static_assert(offsetof(MovementCoordinator_ZY,State)==0x1d0);
static_assert(offsetof(MovementCoordinator_ZY,NextUpdate)==0x1d8);
static_assert(offsetof(MovementCoordinator_ZY,Position)==0x210);
static_assert(offsetof(MovementCoordinator_ZY,Speed)==0x21c);
static_assert(offsetof(MovementCoordinator_ZY,Group)==0x220);
static_assert(offsetof(MovementCoordinator_ZY,Mode)==0x228);
struct CoordinatorCached_ZY {std::uint8_t Pad00[0xa8];float Speed;};
static_assert(offsetof(CoordinatorCached_ZY,Speed)==0xa8);
struct CoordinatorAction_ZY {std::uint8_t Pad00[0x48];std::uint32_t Kind;std::uint8_t Pad4c[0x178];std::int32_t Team,TeamIndex;std::uint8_t Pad1cc[0x24];MovementCoordinator_ZY* Coordinator;};
static_assert(offsetof(CoordinatorAction_ZY,Kind)==0x48);
static_assert(offsetof(CoordinatorAction_ZY,Team)==0x1c4);
static_assert(offsetof(CoordinatorAction_ZY,TeamIndex)==0x1c8);
static_assert(offsetof(CoordinatorAction_ZY,Coordinator)==0x1f0);
struct CoordinatorObject_ZY {void** Vtable;std::uint8_t Pad08[0x30];std::uint8_t Signal;std::uint8_t Pad39[0x1f];std::int32_t Owner;std::uint8_t Pad5c[0x1c];Position_ZY Position;std::uint8_t Pad84[0x24];CoordinatorAction_ZY* Action;std::uint8_t Padb0[0x60];void* Container;std::uint8_t Pad118[0x180];void* Type;std::uint8_t Pad2a0[0x97];std::uint8_t EffectiveType;std::uint8_t Pad338[0x10];std::uint8_t Attachment;};
static_assert(offsetof(CoordinatorObject_ZY,Signal)==0x38);
static_assert(offsetof(CoordinatorObject_ZY,Owner)==0x58);
static_assert(offsetof(CoordinatorObject_ZY,Position)==0x78);
static_assert(offsetof(CoordinatorObject_ZY,Action)==0xa8);
static_assert(offsetof(CoordinatorObject_ZY,Container)==0x110);
static_assert(offsetof(CoordinatorObject_ZY,Type)==0x298);
static_assert(offsetof(CoordinatorObject_ZY,EffectiveType)==0x337);
static_assert(offsetof(CoordinatorObject_ZY,Attachment)==0x348);
struct CoordinatorType_ZY {std::uint8_t Pad00[0xe9];std::uint8_t Follow;std::uint8_t Padea[0x15f2];std::int32_t Special;std::uint8_t Pad16e0[0xcd0];float PathValue;};
static_assert(offsetof(CoordinatorType_ZY,Follow)==0xe9);
static_assert(offsetof(CoordinatorType_ZY,Special)==0x16dc);
static_assert(offsetof(CoordinatorType_ZY,PathValue)==0x23b0);
struct ActionPath_ZY {std::uint8_t Pad00[0x18];CoordinatorPath_ZY Path;std::uint32_t Value;float Speed;std::uint8_t Pad68[5];std::uint8_t Facing;};
static_assert(offsetof(ActionPath_ZY,Path)==0x18);
static_assert(offsetof(ActionPath_ZY,Value)==0x60);
static_assert(offsetof(ActionPath_ZY,Speed)==0x64);
static_assert(offsetof(ActionPath_ZY,Facing)==0x6d);
ActionPath_ZY* Action_Path_ZY(void* action) {return static_cast<ActionPath_ZY*>(collision::Collision_Last_Ticket(action));}
template<class F> F Virtual_ZY(void* object,std::size_t slot) {return reinterpret_cast<F>((*static_cast<void***>(object))[slot]);}
std::int32_t Coordinator_Mode_ZY() {
    auto* runtime=Runtime_ZY_Get();
    // Signature from call sites 140419476/4a2/a39/ab6: rcx only; slot 28, eax read.
    return runtime?Virtual_ZY<std::int32_t(*)(void*)>(runtime,28)(runtime):*engine::modes::Manager_Field<std::int32_t,0x1c>();
}
void Set_Coordinator_Speed_ZY(MovementCoordinator_ZY* self,float speed) {self->Speed=speed;reinterpret_cast<CoordinatorCached_ZY*>(self)->Speed=speed;}
void* Coordinator_Interface_ZY(void* object,std::uint32_t id) {
    // Signature from 140419d72/cb4/ba3: rcx object, edx interface id; slot 2, rax read.
    return Virtual_ZY<void*(*)(void*,std::uint32_t)>(object,2)(object,id);
}
}
namespace leaf {
void Update_Movement_Coordinator_ZY(void* input) {
    auto* self=static_cast<MovementCoordinator_ZY*>(input);auto* members=&self->Members;
    const auto initial=static_cast<std::uint32_t>(members->size());
    if(!initial || *engine::simulation::Synchronizer_Field<std::int32_t,0x0>()<self->NextUpdate)return;
    Position_ZY center{0,0,0};
    self->NextUpdate=_mm_cvttss_si32(_mm_set_ss(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())+static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>())));
    auto* representative=static_cast<CoordinatorObject_ZY*>(Nearest_Eligible_To_Centroid_PZ(members,&center.X));
    if(!representative)return;
    if(initial==1 && representative->Action && representative->Action->Kind==0x26)return;
    CoordinatorType_ZY* type;
    if(representative->Container && Get_First_Node_Link(representative->Container))
        type=static_cast<CoordinatorType_ZY*>(static_cast<CoordinatorObject_ZY*>(Get_First_Node_Link(representative->Container))->Type);
    else type=static_cast<CoordinatorType_ZY*>(representative->EffectiveType==0xff?GameObject_Get_Effective_Type_OV(representative):representative->Type);
    bool special=false;
    if(type->Special) {
        auto* runtime=Runtime_ZY_Get();
        // Signature from call site 140419407: rcx runtime, slot 28; eax read.
        special=Virtual_ZY<std::int32_t(*)(void*)>(runtime,28)(runtime)==2;
    }
    auto* order=static_cast<MovementOrder_ZY*>(foundation::Last_Formation_Order(members));
    float threshold=Get_Object_Scale_WI(type,representative)/2.0f;
    if(Has_Mask_Bits_SD(order,2)) {
        if(Coordinator_Mode_ZY()==2){const float cap=*engine::config::Game_Constants_Field<float,0x11ec0>();threshold=cap<threshold?cap:threshold;}
        else if(Coordinator_Mode_ZY()==1){const float cap=*engine::config::Game_Constants_Field<float,0x11ec4>();threshold=cap<threshold?cap:threshold;}
    }
    const float thresholdSquared=threshold*threshold;bool copied=false;
    if(Has_Mask_Bits_SD(order,2) && order->Target && (!type->Special || type->Follow==1)) {
        auto* target=static_cast<CoordinatorObject_ZY*>(order->Target);auto* action=target->Action;
        if(!action || !Action_Path_ZY(action) || Action_Path_ZY(action)->Path.Mode==5 ||
           (action->Coordinator && (static_cast<MovementOrder_ZY*>(foundation::Last_Movement_Command(action->Coordinator))->Flags48&0x10))) {
            if(static_cast<std::uint32_t>(self->Orders.size())>1) {
                target=static_cast<CoordinatorObject_ZY*>(order->Target);--self->Orders.Last;self->State=0;
                bool retained=false;const auto count=static_cast<std::uint32_t>(self->Orders.size());
                for(std::uint32_t i=0;i<count;++i) {
                    auto* candidate=i<self->Orders.size()?self->Orders.First+i:static_cast<MovementOrder_ZY*>(foundation::Movement_Order_Fallback());
                    if(candidate->Target==target){retained=true;break;}
                }
                if(!retained) {
                    Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),target?&target->Signal:nullptr,self,0x10);
                    Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),target?&target->Signal:nullptr,self,0x1a);
                    Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),target?&target->Signal:nullptr,self,0x2e);
                }
            }
        } else {
            CoordinatorPath_ZY path;reimpl::original<void*(*)(void*,const void*)>(0x14054e4e0)(&path,&Action_Path_ZY(action)->Path);path.Mode=1;
            const float dx=center.X-target->Position.X,dy=center.Y-target->Position.Y,dz=center.Z-target->Position.Z;
            const bool equal=Path_Record_Sequences_Equal_CR(&path,&self->Path);
            float speed=Minimum_Selected_Speed_PC(members);Set_Coordinator_Speed_ZY(self,speed);
            if(dx*dx+dy*dy+dz*dz<thresholdSquared) {
                float targetSpeed=collision::Collision_Type_Speed(GameObject_Get_Effective_Type_OV(target),target);
                auto* coordinator=action->Coordinator;
                if(coordinator && static_cast<std::int32_t>(coordinator->Orders.size())!=0) {
                    auto* last=coordinator->Orders.size()?coordinator->Orders.Last-1:static_cast<MovementOrder_ZY*>(foundation::Last_Formation_Order_Fallback());
                    if(!(last->Flags48&0x10))targetSpeed=coordinator->Speed;
                }
                const float cap=targetSpeed*2.0f;speed=speed<cap?speed:cap;
                if(equal){Set_Coordinator_Speed_ZY(self,speed);reinterpret_cast<LocomotorSubObject*>(&path)->~LocomotorSubObject();return;}
                Assign_Path_Records_UB(&self->Path,&Action_Path_ZY(action)->Path);Set_Coordinator_Speed_ZY(self,speed);copied=true;
            }
            reinterpret_cast<LocomotorSubObject*>(&path)->~LocomotorSubObject();
        }
    }
    const auto count=static_cast<std::uint32_t>(self->Orders.size());if(!count)return;
    order=self->Orders.size()?self->Orders.Last-1:static_cast<MovementOrder_ZY*>(foundation::Last_Formation_Order_Fallback());
    const bool attack=order->Kind==3 && !Has_Mask_Bits_SD(order,2);
    if(!copied) {
        bool fallback=false;
        if(count>1) {
            auto* previous=count-2<self->Orders.size()?self->Orders.First+(count-2):static_cast<MovementOrder_ZY*>(foundation::Movement_Order_Fallback());
            if(Has_Mask_Bits_SD(previous,2) && previous->Target && !Is_Movement_Within_Range_TU(self))fallback=true;
        }
        if(!fallback && (!order->Target || !Check_Mode_Grid_Points_PC(Runtime_ZY_Get(),representative->Owner,order->Target,1))) {
            const float x=self->Position.X,y=self->Position.Y;std::uint8_t output[24];
            auto* point=Clamp_Position_To_Mode_PT(order,reinterpret_cast<float*>(output),representative);
            const float dx=x-point[0],dy=y-point[1];const bool outOfRange=dx*dx+dy*dy>thresholdSquared;
            const bool reach=Can_Formation_Reach_Target_XA(members);
            bool active=(self->State==3 || Has_Mask_Bits_SD(foundation::Movement_Order_At(members,0),1)) && !GameObjectClass_Has_Active_Orders_OI(representative);
            if(representative->Action)active=active || representative->Action->Kind-0x14u<2;
            auto* target=static_cast<CoordinatorObject_ZY*>(order->Target);bool attached=false,sameTeam=false;
            if(representative->Attachment==0xff && Coordinator_Mode_ZY()==2 && order->Kind==3 && target->Attachment!=0xff)
                attached=Group_Contains_Object_CA(self->Group,Find_Attached_Target_BQ(target,nullptr));
            if(order->Kind==3 && Coordinator_Mode_ZY()==2) {
                auto* own=representative->Action;auto* other=target->Action;
                sameTeam=other && own && own->Team!=-1 && own->Team==other->Team && own->TeamIndex==other->TeamIndex;
            }
            if(attached || sameTeam || (!outOfRange && (!attack || reach || !active))) {
                if(self->Mode!=1 || !attack || active || !reach || !Check_Formation_Path_XL(self))return;
                Trim_Path_To_Distance_CJ(&self->Path,0.0f);
                for(std::uint32_t i=0;i<initial;++i)if(i<members->size() && members->First[i]) {
                    void* iface=Coordinator_Interface_ZY(members->First[i],1);
                    // Signature from 140419cc5: rcx interface, slot55; al read.
                    if(iface && !Virtual_ZY<std::uint8_t(*)(void*)>(iface,55)(iface)) {
                        auto** table=*static_cast<void***>(iface);
                        // Signature from 140419cd5/ce0: rcx interface; eax value passed as edx to saved slot39.
                        auto value=reinterpret_cast<std::uint32_t(*)(void*)>(table[49])(iface);
                        reinterpret_cast<void(*)(void*,std::uint32_t)>(table[39])(iface,value);
                    }
                }
                return;
            }
            if(Is_Movement_Within_Range_TU(self)) {
                void* first=members->size()?members->First[0]:nullptr;void* iface=Coordinator_Interface_ZY(first,0x12);
                if(iface && reimpl::original<std::uint8_t(*)(void*)>(0x1404f5780)(iface))return;
                if(!Build_Coordinator_Path_ZK(members,representative,&center.X,2))return;
            } else fallback=true;
        } else fallback=true;
        if(fallback) {
            if(!(order->Flags48&4)) {
                if(special)reimpl::original<void(*)(void*)>(0x1404220d0)(members);else Pop_Movement_Order_ZL(members);
            }
            return;
        }
    }
    Place_Formation_XN(members,2,1);
    if(static_cast<std::int32_t>(self->Path.Records.size())==1){self->State=3;return;}
    for(std::uint32_t i=0;i<initial;++i) {
        if(i>=members->size())continue;auto* object=static_cast<CoordinatorObject_ZY*>(members->First[i]);if(!object)continue;
        if((GameObject_Can_Move_OT(object) || GameObjectClass_Is_Locomotor_State24_OI(object)) && static_cast<CoordinatorType_ZY*>(object->Type)->PathValue==0.0f)continue;
        void* iface=Coordinator_Interface_ZY(object,1);
        if(attack && static_cast<std::uint8_t>(Object_Targeting_Query_OT(object,order->Target,0)) &&
           !static_cast<std::uint8_t>(Query_Targeting_At_Object_OS(object,order->Target,nullptr))) {
            // Signature from call site 140419db2: rcx interface, edx zero; al read, slot56.
            if(!Virtual_ZY<std::uint8_t(*)(void*,std::uint32_t)>(iface,56)(iface,0))continue;
        }
        // Signatures from 140419dc8/ddc/dea: rcx interface; edx zero, rdx path, edx zero respectively; returns unused.
        Virtual_ZY<void(*)(void*,std::uint32_t)>(iface,43)(iface,0);
        Virtual_ZY<void(*)(void*,void*)>(iface,50)(iface,&self->Path);
        Virtual_ZY<void(*)(void*,std::uint32_t)>(iface,41)(iface,0);
        if(Can_Use_Path_Facing_RN(object))if(auto* path=Action_Path_ZY(object->Action))path->Facing=1;
        if(copied) {
            auto* own=object->Action;auto* other=static_cast<CoordinatorObject_ZY*>(order->Target)->Action;
            if(Action_Path_ZY(own) && other) {
                const auto value=Action_Path_ZY(other)->Value;const auto speed=Action_Path_ZY(other)->Speed;
                Action_Path_ZY(own)->Value=value;Action_Path_ZY(own)->Speed=speed;
            }
        }
    }
}
REIMPL_REPLACE(0x1404192b0,leaf::Update_Movement_Coordinator_ZY);
}

namespace {
// ReferenceListClass<GameObjectClass>, RTTI at 14085b948; cached indexed traversal.
struct TroopReferenceList_ZY {void* Vtable;MembershipNode_ZY Sentinel;void* Unknown28;std::int32_t Count,Growth,CacheIndex;std::uint32_t Padding;MembershipNode_ZY* Cached;};
static_assert(sizeof(TroopReferenceList_ZY)==0x48);
static_assert(offsetof(TroopReferenceList_ZY,Sentinel)==8);
static_assert(offsetof(TroopReferenceList_ZY,Unknown28)==0x28);
static_assert(offsetof(TroopReferenceList_ZY,Count)==0x30);
static_assert(offsetof(TroopReferenceList_ZY,Growth)==0x34);
static_assert(offsetof(TroopReferenceList_ZY,CacheIndex)==0x38);
static_assert(offsetof(TroopReferenceList_ZY,Cached)==0x40);
void Init_Troop_List_ZY(TroopReferenceList_ZY& list) {
    list.Vtable=reimpl::at<void>(0x14085b948);list.Sentinel.Previous=list.Sentinel.Next=&list.Sentinel;
    list.Sentinel.Unknown10=0;list.Sentinel.Reference=nullptr;list.Unknown28=nullptr;list.Count=0;list.Growth=1;list.CacheIndex=-999;list.Cached=nullptr;
}
void* Troop_Reference_ZY(TroopReferenceList_ZY& list,std::int32_t index) {
    if(index==list.CacheIndex+1){++list.CacheIndex;list.Cached=list.Cached->Next;}
    else if(index!=list.CacheIndex) {
        list.Cached=list.Sentinel.Next;list.CacheIndex=0;
        while(list.CacheIndex<index){list.Cached=list.Cached->Next;++list.CacheIndex;}
    }
    return list.Cached->Reference;
}
struct TroopObject_ZY {void** Vtable;std::uint8_t Pad08[0x10];std::uint8_t Reference;std::uint8_t Pad19[0x1f];std::uint8_t Signal;std::uint8_t Pad39[0x1f];std::int32_t Owner;std::uint8_t Pad5c[0x1c];Position_ZY Position;std::uint8_t Pad84[0x16c];void* State;std::uint8_t Pad1f8[0xa0];void* Type;std::uint8_t Pad2a0[0x102];std::uint8_t Flags;};
static_assert(offsetof(TroopObject_ZY,Reference)==0x18);
static_assert(offsetof(TroopObject_ZY,Signal)==0x38);
static_assert(offsetof(TroopObject_ZY,Owner)==0x58);
static_assert(offsetof(TroopObject_ZY,Position)==0x78);
static_assert(offsetof(TroopObject_ZY,State)==0x1f0);
static_assert(offsetof(TroopObject_ZY,Type)==0x298);
static_assert(offsetof(TroopObject_ZY,Flags)==0x3a2);
struct TroopAbility_ZY {std::uint8_t Pad00[0x98];void* Type;};
static_assert(offsetof(TroopAbility_ZY,Type)==0x98);
struct TroopType_ZY {std::uint8_t Pad00[0x960];std::int32_t Members;std::uint8_t Pad964[0x1c];std::int32_t AlternateMembers;};
static_assert(offsetof(TroopType_ZY,Members)==0x960);
static_assert(offsetof(TroopType_ZY,AlternateMembers)==0x980);
struct TroopState_ZY {std::uint8_t Pad00[8];std::int32_t Status;std::uint32_t Pad0c;DynamicVectorClass<void*> Input,Output;std::int32_t Count;};
static_assert(offsetof(TroopState_ZY,Status)==8);
static_assert(offsetof(TroopState_ZY,Input)==0x10);
static_assert(offsetof(TroopState_ZY,Output)==0x28);
static_assert(offsetof(TroopState_ZY,Count)==0x40);
TroopObject_ZY* Troop_Object_ZY(void* reference) {return reference?reinterpret_cast<TroopObject_ZY*>(static_cast<std::uint8_t*>(reference)-offsetof(TroopObject_ZY,Reference)):nullptr;}
void Add_Troop_Reference_ZY(TroopReferenceList_ZY& list,TroopObject_ZY* object) {
    if(leaf::Attach_Intrusive_Membership_BP(&list,object?&object->Reference:nullptr,1)) {
        // Signature from call sites 140590f83/fd3/591167/33a: rcx object only; reference acquire slot0, return unused.
        Virtual_ZY<void(*)(void*)>(object,0)(object);
    }
}
void Destroy_Troop_List_ZY(TroopReferenceList_ZY& list) {
    list.Vtable=reimpl::at<void>(0x14085b948);
    while(list.Sentinel.Next!=&list.Sentinel) {
        auto* object=Troop_Object_ZY(list.Sentinel.Next->Reference);if(!object)break;
        void* removed;auto* reference=leaf::Take_First_Membership(&list,&removed);object=Troop_Object_ZY(reference);
        // Signature from call sites 140591592/692/734/792/884/8e2: rcx object only; release slot1, return unused.
        if(object)Virtual_ZY<void(*)(void*)>(object,1)(object);
    }
    leaf::Set_Generic_Multi_Linked_List_Vtable_RW(&list);
}
void Init_Crt_Pointer_Vector_ZY(DynamicVectorClass<void*>& vector) {
    engine::modes::Install_Vector_Table(&vector,engine::modes::Vector_Kind::Object_Pointers);vector.Vector=nullptr;vector.ActiveCount=0;vector.VectorMax=0;vector.IsAllocated=0;
}
void Clear_Troop_Input_ZY(DynamicVectorClass<void*>& vector) {
    if(!vector.Vector)return;
    if(vector.IsAllocated) {
        void* heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
        (*reimpl::at<std::int32_t(*)(void*,std::uint32_t,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,vector.Vector);
    }else game_stl::Game_Delete(vector.Vector,0);
    vector.Vector=nullptr;vector.ActiveCount=0;vector.VectorMax=0;
}
void Append_Troop_Owner_ZY(DynamicVectorClass<void*>& vector,void* owner) {
    if(vector.ActiveCount>=vector.VectorMax) {
        const std::int32_t oldCapacity=vector.VectorMax;
        const std::int32_t capacity=oldCapacity+(oldCapacity/10<10?10:oldCapacity/10);
        if(capacity==0)Clear_Troop_Input_ZY(vector);
        else {
            auto* buffer=static_cast<void**>(reimpl::original<void*(*)(std::uint64_t)>(0x140769c9c)(static_cast<std::uint64_t>(static_cast<std::int64_t>(capacity))*8));
            if(vector.Vector) {
                const auto count=vector.ActiveCount<capacity?vector.ActiveCount:capacity;
                for(std::int32_t i=0;i<count;++i)buffer[i]=vector.Vector[i];
                game_stl::Game_Delete(vector.Vector,0);vector.ActiveCount=count;
            }else vector.ActiveCount=0;
            vector.Vector=buffer;vector.VectorMax=capacity;
        }
    }
    vector.Vector[vector.ActiveCount++]=owner;
}
}
namespace leaf {
std::uint8_t Activate_Troop_Groups_ZY(void* listener,void* input) {
    auto* object=static_cast<TroopObject_ZY*>(input);auto* state=static_cast<TroopState_ZY*>(object->State);if(!state)return 0;
    auto* ability=static_cast<TroopAbility_ZY*>(Scan_Records_From_Index_Entry(object,0x26));
    auto* type=ability?static_cast<TroopType_ZY*>(ability->Type):nullptr;
    if(!type || (!type->Members && !type->AlternateMembers)){state->Status=10;return 1;}
    auto requested=type->Members;if(requested<=0)requested=type->AlternateMembers;
    if(!requested){state->Status=10;return 1;}
    if(state->Input.ActiveCount<1){state->Status=state->Count<requested?4:7;return 1;}
    TroopReferenceList_ZY all;Init_Troop_List_ZY(all);
    if(::gameobject::Get_Unknown2A0_Int_Or_Minus_One(reinterpret_cast<GameObjectClass*>(object))!=0x5e) {state->Status=10;Destroy_Troop_List_ZY(all);return 1;}
    TroopReferenceList_ZY queued;Init_Troop_List_ZY(queued);
    DynamicVectorClass<void*> owners;Init_Crt_Pointer_Vector_ZY(owners);
    const auto initial=state->Input.ActiveCount;
    auto cleanup=[&](){if(owners.Vector)game_stl::Game_Delete(owners.Vector,0);Destroy_Troop_List_ZY(queued);Destroy_Troop_List_ZY(all);};
    for(std::int32_t i=0;i<initial;++i) {
        auto* member=static_cast<TroopObject_ZY*>(state->Input.Vector[i]);void* owner=Slice_Player_ZY(member->Owner);
        bool found=false;for(std::int32_t j=0;j<owners.ActiveCount;++j)if(owners.Vector[j]==owner){found=true;break;}
        if(!found)Append_Troop_Owner_ZY(owners,owner);
        auto* iface=Coordinator_Interface_ZY(member,0x1e);
        if(!Has_Positive_Count_SB(iface)){cleanup();return 0;}
        Add_Troop_Reference_ZY(queued,member);iface=Coordinator_Interface_ZY(member,1);
        // Signature from call sites 140590fa1/fb2: rcx interface only; slot66 al read, slot65 unused result.
        if(iface && Virtual_ZY<std::uint8_t(*)(void*)>(iface,66)(iface))Virtual_ZY<void(*)(void*)>(iface,65)(iface);
        Add_Troop_Reference_ZY(all,member);
    }
    const auto ownerCount=owners.ActiveCount;
    for(std::int32_t ownerIndex=0;ownerIndex<ownerCount;++ownerIndex) {
        TroopReferenceList_ZY filtered;Init_Troop_List_ZY(filtered);
        for(std::int32_t i=0;i<queued.Count;++i) {
            auto* member=Troop_Object_ZY(Troop_Reference_ZY(queued,i));
            auto owner=member?member->Owner:*reimpl::at<std::int32_t>(0x58);
            if(Slice_Player_ZY(owner)==owners.Vector[ownerIndex])Add_Troop_Reference_ZY(filtered,Troop_Object_ZY(Troop_Reference_ZY(queued,i)));
        }
        DynamicVectorClass<void*> created;Init_Crt_Pointer_Vector_ZY(created);
        auto* team=static_cast<TroopObject_ZY*>(Create_Team_From_List_ZL(Runtime_ZY_Get()->Registry,&filtered,type,0,&created));
        if(!team) {
            state->Status=10;Free_Production_Vector_ZY(created);Destroy_Troop_List_ZY(filtered);cleanup();return 1;
        }
        auto* first=Troop_Object_ZY(Troop_Reference_ZY(filtered,0));
        PaddedPosition_ZY center;center.Position=team->Position;PaddedPosition_ZY destination;
        Find_Free_Position_ZA(Runtime_ZY_Get()->Registry,&center.Position.X,&destination.Position.X,first?first->Type:*reimpl::at<void*>(0x298),*reimpl::at<float>(0x14085c070),0.0f,nullptr);
        auto order=Position_Order_ZY(destination.Position);order.Flags48=4;
        Add_Troop_Reference_ZY(all,team);
        Move_Object_List_ZL(Runtime_ZY_Get()->Registry,&all,&destination.Position.X,&order,0,0);
        Clear_Troop_Input_ZY(state->Input);
        // r15 at 1405913b1..3c8 is the incoming rcx listener's reference member, not the source object.
        void* reference=listener?&static_cast<TroopObject_ZY*>(listener)->Reference:nullptr;
        for(std::int32_t i=0;i<created.ActiveCount;++i) {
            auto* member=static_cast<TroopObject_ZY*>(created.Vector[i]);member->Flags|=2;
            if(state->Output.ActiveCount>=state->Output.VectorMax) {
                const std::int32_t capacity=state->Output.VectorMax;
                Resize_Pointer_Vector_BV(&state->Output,capacity+(capacity/10<10?10:capacity/10),0,1);
            }
            state->Output.Vector[state->Output.ActiveCount++]=member;
            Attach_Signal_If_Present_QP(statics::Signal_Generator(),&member->Signal,reference,0x28);
        }
        Free_Production_Vector_ZY(created);Destroy_Troop_List_ZY(filtered);
    }
    if(state->Output.ActiveCount<=0){state->Status=10;cleanup();return 1;}
    cleanup();state->Status=state->Count<requested?4:7;return 1;
}
REIMPL_REPLACE(0x140590bb0,leaf::Activate_Troop_Groups_ZY);
}
