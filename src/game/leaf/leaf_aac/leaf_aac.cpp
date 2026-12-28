#include "game/application/space_restore_trace.hpp"
#include "game/gameobject/registry_resources.hpp"
#include "game/modes/land_pathfinder.hpp"
#include "game/modes/collision_grid.hpp"
#include "game/application/tactical_controls.hpp"
#include "game/leaf/leaf_eg/leaf_api_eg.hpp"
#include "game/core/folded_stubs.hpp"
#include "game/collision/collision_common.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/leaf/leaf_aw/ability_slot_gate.hpp"
#include "game/leaf/leaf_am/ability_type_match.hpp"
#include "game/gameobject/animation_state.hpp"
#include "game/lua/script/wrapped_object_value.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/ui/named_category_count.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/foundation/modifier_functors.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/players/index_lookup.hpp"
#include "game/ui/targeting_lines.hpp"
#include "game/render/scene_root.hpp"
#include "game/foundation/movement_classes.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/render/radar_database.hpp"
#include "game/render/terrain_decal_database.hpp"
#include "game/config/game_constants.hpp"
#include "game/ai/data_manager.hpp"
#include "game/ui/modal_state.hpp"
#include "game/simulation/random_state.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/render/renderable.hpp"
#include "game/visibility/fog_state.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/foundation/completion_callbacks.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/events/queue.hpp"
#include "game/net/connection_metrics.hpp"
#include "game/events/ev_d/frame_info_event.hpp"
#include <new>
#include "game/simulation/frame_synchronizer.hpp"
#include "game/events/ev_c/performance_metrics_event.hpp"
#include <new>
#include "game/application/startup_settings.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/profile/player_profile.hpp"
#include "game/render/terrain_water.hpp"
#include "game/render/renderable_mesh_type.hpp"
#include "game/render/model_access.hpp"
#include "game/net/primary_network.hpp"
#include "game/net/connection_manager.hpp"
#include "game/players/registry_access.hpp"
#include "game/net/float_quantizer.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_aac/leaf_api_aac.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/leaf/leaf_xb/leaf_api_xb.hpp"
#include "game/leaf/leaf_xc/leaf_api_xc.hpp"
#include "game/leaf/leaf_xn/leaf_api_xn.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
#include "game/leaf/leaf_yq/leaf_api_yq.hpp"
#include "game/leaf/leaf_ze/leaf_api_ze.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/leaf/leaf_zm/leaf_api_zm.hpp"
#include "game/leaf/leaf_zn/leaf_api_zn.hpp"
#include "game/leaf/leaf_zr/leaf_api_zr.hpp"
#include "game/leaf/leaf_zt/leaf_api_zt.hpp"
#include "game/leaf/leaf_zu/leaf_api_zu.hpp"
#include "game/leaf/leaf_zv/leaf_api_zv.hpp"
#include "game/leaf/leaf_zw/leaf_api_zw.hpp"
#include "game/leaf/leaf_zy/leaf_api_zy.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/statics/singletons.hpp"
#include <cstddef>
#include <cstdint>
#include <cmath>

namespace {
// Original names unknown; layouts follow the named offsets in the assigned assembly.
struct Signal_AAC { std::uint8_t Bytes[0x10]; };
struct Object_AAC {
    void** Vtable;
    std::uint8_t Pad08[0x10]; Signal_AAC Reference;
    std::uint8_t Pad28[0x10]; Signal_AAC Signals;
    std::uint8_t Pad48[8]; std::uint32_t Id; std::uint32_t Pad54; std::int32_t Player;
    std::uint8_t Pad5C[0x1c]; float Position[3]; float Rotation[3];
    std::uint8_t Pad90[0x18]; void* Locomotor;
    std::uint8_t PadB0[0x18]; void* Contents;
    std::uint8_t PadD0[0x30]; void* Data;
    std::uint8_t Pad108[8]; void* Team;
    std::uint8_t Pad118[0x1b8];
    std::uint8_t Pad2D0[0xd0]; std::uint8_t Flags3A0; std::uint8_t Pad3A1;
    std::uint8_t Flags3A2;
};
static_assert(offsetof(Object_AAC,Reference)==0x18);
static_assert(offsetof(Object_AAC,Signals)==0x38);
static_assert(offsetof(Object_AAC,Id)==0x50);
static_assert(offsetof(Object_AAC,Player)==0x58);
static_assert(offsetof(Object_AAC,Position)==0x78);
static_assert(offsetof(Object_AAC,Rotation)==0x84);
static_assert(offsetof(Object_AAC,Locomotor)==0xa8);
static_assert(offsetof(Object_AAC,Contents)==0xc8);
static_assert(offsetof(Object_AAC,Data)==0x100);
static_assert(offsetof(Object_AAC,Team)==0x110);
static_assert(offsetof(Object_AAC,Flags3A0)==0x3a0);
static_assert(offsetof(Object_AAC,Flags3A2)==0x3a2);
struct Behavior_AAC { std::uint8_t Pad[0x28]; Object_AAC* Owner; };
static_assert(offsetof(Behavior_AAC,Owner)==0x28);
struct Registry_Mode_AAC { std::uint8_t Pad[0x18]; void* Registry; };
static_assert(offsetof(Registry_Mode_AAC,Registry)==0x18);
void* Registry_AAC() {return (*engine::modes::Manager_Field<Registry_Mode_AAC*,0x38>())->Registry;}
template<class F> F Slot_AAC(void* object,std::size_t index) {return reinterpret_cast<F>((*static_cast<void***>(object))[index]);}
// RefCountClass slots 0/1: only RCX is defined at these call sites (signature from call site).
void Release_AAC(void* p) {Slot_AAC<void(*)(void*)>(p,1)(p);}
void Add_Ref_AAC(void* p) {Slot_AAC<void(*)(void*)>(p,0)(p);}
struct Contents_AAC {std::uint8_t Pad[8]; std::uint8_t Vector[8]; void** Items; std::int32_t Count;};
static_assert(offsetof(Contents_AAC,Vector)==8);
static_assert(offsetof(Contents_AAC,Items)==0x10);
static_assert(offsetof(Contents_AAC,Count)==0x18);
struct Locomotor_AAC {std::uint8_t Pad[0x48];std::int32_t State;};
static_assert(offsetof(Locomotor_AAC,State)==0x48);
struct Path_AAC {std::uint8_t Pad[0x60];std::uint32_t Priority;std::uint8_t Pad64[9];std::uint8_t Active;};
static_assert(offsetof(Path_AAC,Priority)==0x60);
static_assert(offsetof(Path_AAC,Active)==0x6d);
void* Query_AAC(void* obj,std::uint32_t id) {
    // GameObjectClass slot 2. signature from call site: RCX receiver, EDX interface id.
    return Slot_AAC<void*(*)(void*,std::uint32_t)>(obj,2)(obj,id);
}
void* Widget_AAC(std::uint32_t id) {return engine::ui::Named_Binding(static_cast<std::int32_t>(id));}
void Show_AAC(void* p,std::uint8_t flag) {
    // signature from call site 0x1403ce9a9: RCX widget, DL visibility; R8 is vtable scratch.
    Slot_AAC<void(*)(void*,std::uint8_t)>(p,15)(p,flag);
}
void Clear_Widget_AAC(void* p) {
    std::uint64_t empty=0;
    // signature from call site 0x1403ce9c4: RCX, RDX output, R8D zero; R9 is vtable scratch.
    Slot_AAC<void(*)(void*,std::uint64_t*,std::uint32_t)>(p,21)(p,&empty,0);
}
struct Panel_AAC {
    std::uint8_t Pad0[0x2030];void* Selection;
    std::uint8_t Pad2038[8];std::uint16_t Flags2040;
    std::uint8_t Pad2042[0xda];std::int32_t Mode;
    std::uint8_t Pad2120[0x80];void* Hover;
    std::uint8_t Pad21A8[0x4f1];std::uint8_t Locked;
    std::uint8_t Pad269A[0x39a];std::uint8_t Modal;
    std::uint8_t Pad2A35[3];void* Script;
    std::uint8_t Pad2A40[0xa4];std::uint8_t Flag2AE4;std::uint8_t Flag2AE5;
    std::uint8_t Pad2AE6[10];std::uint8_t Flag2AF0;
    std::uint8_t Pad2AF1[3];std::uint32_t Target;
};
static_assert(offsetof(Panel_AAC,Selection)==0x2030);
static_assert(offsetof(Panel_AAC,Flags2040)==0x2040);
static_assert(offsetof(Panel_AAC,Mode)==0x211c);
static_assert(offsetof(Panel_AAC,Hover)==0x21a0);
static_assert(offsetof(Panel_AAC,Locked)==0x2699);
static_assert(offsetof(Panel_AAC,Modal)==0x2a34);
static_assert(offsetof(Panel_AAC,Script)==0x2a38);
static_assert(offsetof(Panel_AAC,Flag2AE4)==0x2ae4);
static_assert(offsetof(Panel_AAC,Flag2AE5)==0x2ae5);
static_assert(offsetof(Panel_AAC,Flag2AF0)==0x2af0);
static_assert(offsetof(Panel_AAC,Target)==0x2af4);
}
namespace leaf {
void GalacticTaskForceClass_Update_AAC(void* self,float fraction) {
    Remove_Priority_Goal_Objects_ZE(self,fraction);
    struct TaskForce {std::uint8_t Pad[0x78];void** First;void** Last;std::uint8_t Pad88[0x98];void* Pending;};
    static_assert(offsetof(TaskForce,First)==0x78);static_assert(offsetof(TaskForce,Last)==0x80);static_assert(offsetof(TaskForce,Pending)==0x120);
    auto* force=static_cast<TaskForce*>(self);
    if (((reinterpret_cast<std::uintptr_t>(force->Last)-reinterpret_cast<std::uintptr_t>(force->First))&~std::uintptr_t{7})==0 && force->Pending) {
        // signature from call site 0x1406d0350: RCX only, Release slot 1.
        Release_AAC(force->Pending);force->Pending=nullptr;
    }
}
REIMPL_REPLACE(0x1406d0320,leaf::GalacticTaskForceClass_Update_AAC);
void Update_Mode_And_Camera_AAC(void* self,float delta) {
    Update_Modal_Effects_XN(engine::ui::Modal_State(),delta);
    // signature from call site 0x1404b2c23: RCX only, AL predicate, slot 9.
    if (Slot_AAC<bool(*)(void*)>(self,9)(self) && !*engine::config::Game_Constants_Field<std::uint8_t,0x11e6c>()) delta=0.0f;
    Update_Mode_Components_YF(self,delta);
    if(tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>())) {
        struct Mode {std::uint8_t Pad[0x90];void* Camera;};static_assert(offsetof(Mode,Camera)==0x90);
        Sample_And_Apply_Camera_ZN(engine::camera::Motion_Field<void,0x0>(),static_cast<Mode*>(self)->Camera);
    }
}
REIMPL_REPLACE(0x1404b2c00,leaf::Update_Mode_And_Camera_AAC);
void Submit_Selection_Event_AAC(void* self) {
    struct Selection {std::uint8_t Pad[0x40];std::uint8_t Objects[0x10];std::uint32_t Count;std::uint8_t Pad54[0x24];void* Current;std::uint8_t Pad80[0x20];void* Previous;std::uint8_t PadA8[0x10];game_stl::Vector<void*> Pending;std::uint8_t PadD0[0x14];std::uint8_t Dirty;};
    static_assert(offsetof(Selection,Objects)==0x40);static_assert(offsetof(Selection,Count)==0x50);static_assert(offsetof(Selection,Current)==0x78);static_assert(offsetof(Selection,Previous)==0xa0);static_assert(offsetof(Selection,Pending)==0xb8);static_assert(offsetof(Selection,Dirty)==0xe4);
    auto* s=static_cast<Selection*>(self);
    if(s->Current && s->Current!=s->Previous && static_cast<std::uint32_t>(s->Pending.Last-s->Pending.First)>=2) Submit_Selection_Move_ZY(self,&s->Pending,0);
    engine::ui::Clear_Targeting_HUD_Lines(self);
    s->Count=0;
    void* event=reimpl::original<void*(*)(std::uint64_t)>(0x140769c58)(0x248);
    if(event) event=Construct_Select_Event_TA(event);
    Collect_Unique_Object_Ids(event,s->Objects);
    Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
    s->Dirty=0;
}
REIMPL_REPLACE(0x14003e1a0,leaf::Submit_Selection_Event_AAC);
void* Return_Movement_Flag_AAC(void* self) {
    struct Force {std::uint8_t Pad[0x50];std::uint8_t Move;std::uint8_t Result;};static_assert(offsetof(Force,Move)==0x50);static_assert(offsetof(Force,Result)==0x51);
    auto* f=static_cast<Force*>(self);
    if(f->Move) Move_Group_To_Least_Threat_ZV(self);
    auto* value=static_cast<luascript::LuaBool*>(game_stl::Game_New(0x18));
    if(!value) return nullptr;
    value->RefCount=0;engine::lua::Initialize_Bool_Header(value);std::memcpy(&value->Value,&f->Result,1);
    auto* table=luascript::Alloc_Lua_Table();
    // RefCountClass AddRef/Release, RCX only at 0x1406b04fa/50f/52c.
    luascript::Push(table,value);
    return table;
}
REIMPL_REPLACE(0x1406b04a0,leaf::Return_Movement_Flag_AAC);
bool Remove_Object_And_Clear_Target_AAC(void* self,void* object,void* target) {
    if(!Named_List_Contains_Object_UB(self,object,target)) return false;
    Remove_Object_Effect_And_Resources_ZW(self,object,target);
    (+[](void*, void*, void*) -> bool { return ::folded::Return_False(); })(self,object,target);
    void* desc=Scan_Records_From_Index_Entry(object,0x3a);
    struct Descriptor {std::uint8_t Pad[0x1a0];void* Sound;};static_assert(offsetof(Descriptor,Sound)==0x1a0);
    if(desc && static_cast<Descriptor*>(desc)->Sound) {
        Set_Object_Loop_Audio_BU(object,0,static_cast<Descriptor*>(desc)->Sound);
        if(target) Set_Object_Loop_Audio_BU(target,0,static_cast<Descriptor*>(desc)->Sound);
    }
    struct Data {std::uint8_t Pad[0x370];std::uint32_t State;std::uint32_t Target;};static_assert(offsetof(Data,State)==0x370);static_assert(offsetof(Data,Target)==0x374);
    auto* data=static_cast<Data*>(static_cast<Object_AAC*>(object)->Data);
    if(!data) return false;
    data->State=0;
    void* found=::collision::Find_Object_By_Id(Registry_AAC(),data->Target);
    if(found) Destroy_Object_ZI(found,1);
    data->Target=0x3fffff;return true;
}
REIMPL_REPLACE(0x140717c70,leaf::Remove_Object_And_Clear_Target_AAC);
void Close_Campaign_Modal_AAC(void* self) {
    void* a=Widget_AAC(0x2b2);void* b=Widget_AAC(0x2b3);
    if(a) {Show_AAC(a,1);Clear_Widget_AAC(a);} if(b) Show_AAC(b,1);
    auto* panel=static_cast<Panel_AAC*>(self);
    if(panel->Mode!=1 || !panel->Modal) return;
    panel->Modal=0;a=Widget_AAC(0);b=Widget_AAC(0x5a);
    if(a) Show_AAC(a,0);if(b) Show_AAC(b,0);
    Clear_Widget_AAC(Widget_AAC(0x2ca));
    // signature from call site 0x1403cea6c: RCX only, smart-pointer Release slot 1.
    if(panel->Script) {Release_AAC(panel->Script);panel->Script=nullptr;}
    panel->Flag2AE4=0;Position_Campaign_Icons_TE(self);Update_Fleet_Panel_ZU(self);
}
REIMPL_REPLACE(0x1403ce970,leaf::Close_Campaign_Modal_AAC);
void Reload_Type_Script_AAC(void* self,std::uint8_t discard) {
    struct Type {std::uint8_t Pad[0x5d];std::uint8_t Enabled;std::uint8_t Pad5E[0x1a7a];game_stl::String Name;void* Script;};
    static_assert(offsetof(Type,Enabled)==0x5d);static_assert(offsetof(Type,Name)==0x1ad8);static_assert(offsetof(Type,Script)==0x1af8);
    auto* type=static_cast<Type*>(self);
    if(type->Script) {Shutdown_Script_YQ(type->Script);if(type->Script) {Release_AAC(type->Script);type->Script=nullptr;}}
    if(!type->Enabled || !type->Name.Size) return;
    void* temporary;
    void** result=Acquire_Pooled_Lua_Script_ZM(&temporary,&type->Name,discard);
    void* value=*result;
    if(type->Script!=value) {
        // signature from call site 0x1403750c4: RCX receiver and R8 alias receiver (RDX vtable scratch).
        if(type->Script) {Slot_AAC<void(*)(void*,std::uintptr_t,void*)>(type->Script,1)(type->Script,0,type->Script);value=*result;}
        type->Script=value;if(value) Add_Ref_AAC(value);
    }
    if(temporary) Release_AAC(temporary);
    if(type->Script) {Register_Script_Builtins_XB(type->Script);Register_Game_Lua_Commands_XC(type->Script);}
}
REIMPL_REPLACE(0x140375040,leaf::Reload_Type_Script_AAC);
void Damage_Team_And_Owner_AAC(void* self,std::uint32_t cause,float amount,void* source) {
    auto* behavior=static_cast<Behavior_AAC*>(self);
    void* team=Query_AAC(behavior->Owner,5);
    for(std::int32_t i=0;i<reimpl::original<std::int32_t(*)(void*,void*)>(0x1404f3ba0)(team,behavior->Owner);++i) {
        void* member=reimpl::original<void*(*)(void*,void*,std::uint32_t)>(0x1404f3b80)(team,behavior->Owner,static_cast<std::uint32_t>(i));
        // signature from call site 0x1406cc1cd: RCX source, RDX vtable scratch, RAX object result.
        void* object=source?Slot_AAC<void*(*)(void*)>(source,46)(source):nullptr;
        Take_Damage_ZT(member,cause,amount,object,nullptr,nullptr,nullptr,0,0,0xffffffff,0,nullptr,0,nullptr);
    }
    // signature from call site 0x1406cc253: RCX source, RAX object result.
    void* object=source?Slot_AAC<void*(*)(void*)>(source,46)(source):nullptr;
    Take_Damage_ZT(behavior->Owner,cause,amount,object,nullptr,nullptr,nullptr,0,0,0xffffffff,0,nullptr,0,nullptr);
}
REIMPL_REPLACE(0x1406cc150,leaf::Damage_Team_And_Owner_AAC);
std::uint32_t TeamLocomotorBehaviorClass_Stop_AAC(void* self,void* object,std::uint32_t frame) {
    static_cast<BehaviorClass*>(self)->BehaviorClass::Update(static_cast<GameObjectClass*>(object),static_cast<std::int32_t>(frame));
    // signature from call site 0x140630224: RCX only, AL predicate, slot 66.
    if(Slot_AAC<bool(*)(void*)>(self,66)(self)) {TeamLocomotorBehaviorClass_Finish_Stop_ZY(self);return 0x650000;}
    auto* behavior=static_cast<Behavior_AAC*>(self);void* team=Query_AAC(behavior->Owner,0x16);
    void* loco=behavior->Owner->Locomotor;if(!team || !loco) return 0x80650001;
    auto* path=static_cast<Path_AAC*>(collision::Collision_Last_Ticket(loco));
    if(path && !path->Active) path->Active=1;
    auto* leader=static_cast<Object_AAC*>(Get_First_Node_Link(behavior->Owner->Team));
    if(void* otherLoco=leader->Locomotor) {
        auto* otherPath=static_cast<Path_AAC*>(collision::Collision_Last_Ticket(otherLoco));
        tiny::Set_Dword_Field<0x48>(loco,static_cast<Locomotor_AAC*>(otherLoco)->State);
        if(path && otherPath && path->Priority<otherPath->Priority) Advance_Progress_SG(path);
        for(std::int32_t i=0;i<collision::Interface_Member_Count(team);++i) {
            auto* member=static_cast<Object_AAC*>(collision::Interface_Member_At(team,i));
            if(member->Locomotor && collision::Collision_Last_Ticket(member->Locomotor)) return 0x650000;
        }
        if(path) static_cast<::LocomotorDataPackClass*>(loco)->Clear_Queued_Elements(behavior->Owner,0);
    }
    return 0x650000;
}
REIMPL_REPLACE(0x140630210,leaf::TeamLocomotorBehaviorClass_Stop_AAC);
void Reset_Tactical_Panel_AAC(void* self) {
    Refresh_Tactical_Viewport_ZN(self,1);
    float upper[2]={0,0},lower[2]={0,0};Credits_Screen_Bounds_RP(self,upper,lower);
    *engine::graphics::Radar_Field<float,0x74>()=lower[0];*engine::graphics::Radar_Field<float,0x78>()=lower[1];
    *engine::graphics::Radar_Field<float,0x7c>()=upper[0];*engine::graphics::Radar_Field<float,0x80>()=upper[1];
    Update_Radar_Bounds_QK(engine::graphics::Radar_Field<void,0x0>(),lower,upper);
    auto* panel=static_cast<Panel_AAC*>(self);if(panel->Locked) return;
    if(void* widget=Widget_AAC(0x204)) Show_AAC(widget,1);
    struct Widget {std::uint8_t Pad[0xac];std::uint32_t First;std::uint8_t PadB0[4];std::uint32_t Second;std::uint8_t PadB8[8];std::uint8_t Flags;};
    static_assert(offsetof(Widget,First)==0xac);static_assert(offsetof(Widget,Second)==0xb4);static_assert(offsetof(Widget,Flags)==0xc0);
    if(auto* widget=static_cast<Widget*>(Widget_AAC(0xe8))) {widget->Flags&=0xef;widget->Second=0;widget->First=0;}
    auto last=Owned_Named_Category_Count(0x109);
    if(last>=0) for(std::int64_t n=0;n<static_cast<std::int64_t>(last)+1;++n) {
        if(void* w=Widget_AAC(0x109+static_cast<std::uint32_t>(n))) {
            Set_Pointer_Slot_RX(w,nullptr,0);
            // signature from call site 0x1402f9118: RCX widget, EDX/R8D zero, R9 vtable scratch.
            Slot_AAC<void(*)(void*,std::uint32_t,std::uint32_t)>(w,20)(w,0,0);
        }
        if(void* w=Widget_AAC(0x139+static_cast<std::uint32_t>(n))) Show_AAC(w,1);
    }
    panel->Hover=nullptr;panel->Selection=nullptr;panel->Flag2AF0=0;panel->Target=0x3fffff;panel->Flags2040=0;panel->Flag2AE5=0;
    if(void* w=Widget_AAC(0x218)) {
        float scale[3]={1,1,1},position[3]={0,0,0};
        // signature from call site 0x1402f91c9: RCX widget, RDX position, R8 scale, R9 vtable scratch.
        Slot_AAC<void(*)(void*,const float*,const float*)>(w,25)(w,position,scale);
    }
    Hide_Panel_Widgets_TB(self);
}
REIMPL_REPLACE(0x1402f8ff0,leaf::Reset_Tactical_Panel_AAC);
void Attach_Movement_Hop_AAC(void* self,void* value,void* first,void* second,std::uint32_t flags) {
    Set_Ref_Field_28(self,value);
    struct Hop {std::uint8_t Pad[0x30];Signal_AAC Listener;std::uint8_t Pad40[8];void* First;void* Second;std::uint32_t Flags;};
    static_assert(offsetof(Hop,Listener)==0x30);static_assert(offsetof(Hop,First)==0x48);static_assert(offsetof(Hop,Second)==0x50);static_assert(offsetof(Hop,Flags)==0x58);
    auto* hop=static_cast<Hop*>(self);
    if(hop->First!=first) {if(hop->First) Release_AAC(hop->First);hop->First=first;if(first) Add_Ref_AAC(first);}
    if(hop->Second!=second) {if(hop->Second) Release_AAC(hop->Second);hop->Second=second;if(second) Add_Ref_AAC(second);}
    hop->Flags=flags;
    for(std::int32_t key:{9,10,11,17,16,27}) {
        auto* object=::engine::lua::Wrapped_Object_Value<Object_AAC*>(first);
        Attach_Signal_If_Present_QP(statics::Signal_Generator(),object?&object->Signals:nullptr,&hop->Listener,key);
    }
    Resolve_Movement_Hop_ZR(self);
}
REIMPL_REPLACE(0x1406af230,leaf::Attach_Movement_Hop_AAC);
}

#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_nz/leaf_api_nz.hpp"
#include "game/leaf/leaf_pj/leaf_api_pj.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/leaf/leaf_yv/leaf_api_yv.hpp"
#include "game/leaf/leaf_yw/leaf_api_yw.hpp"
#include "game/leaf/leaf_zl/leaf_api_zl.hpp"
namespace {
struct Reference_Node_AAC {Reference_Node_AAC* Next;Reference_Node_AAC* Previous;void* Membership;Object_AAC* Entry;void* Extra;};
static_assert(offsetof(Reference_Node_AAC,Entry)==0x18);
struct Reference_List_AAC {void* Vtable;Reference_Node_AAC Head;std::int32_t Count;std::int32_t Enabled;std::int32_t Tag;std::uint32_t Pad3c;void* Extra;};
static_assert(offsetof(Reference_List_AAC,Head)==8);static_assert(offsetof(Reference_List_AAC,Count)==0x30);static_assert(offsetof(Reference_List_AAC,Enabled)==0x34);static_assert(offsetof(Reference_List_AAC,Tag)==0x38);static_assert(offsetof(Reference_List_AAC,Extra)==0x40);static_assert(sizeof(Reference_List_AAC)==0x48);
void Construct_Reference_List_AAC(Reference_List_AAC& list) {
    gameobject::Construct_Registry_Reference_List(&list);
}
void Tidy_Reference_List_AAC(Reference_List_AAC& list) {
    gameobject::Install_Registry_Reference_List_Table(&list);
    while(list.Head.Previous!=&list.Head && list.Head.Previous->Entry && reinterpret_cast<std::uintptr_t>(list.Head.Previous->Entry)!=0x18) {
        void* output;
        auto* entry=static_cast<std::uint8_t*>(leaf::Take_First_Membership(&list,&output));
        if(entry && reinterpret_cast<std::uintptr_t>(entry)!=0x18) Release_AAC(entry-0x18);
    }
    leaf::Set_Generic_Multi_Linked_List_Vtable_RW(&list);
}
#pragma pack(push,4)
struct Move_Order_AAC {
    float Position[3];std::uint32_t Zero0C;std::uint32_t Zero10;std::uint32_t Zero14;
    std::uint32_t Invalid18;std::uint32_t Invalid1C;std::uint32_t Invalid20;std::uint32_t Kind;
    std::uint64_t Zero28;std::uint64_t Zero30;std::uint64_t Zero38;std::uint32_t Zero40;
    float Radius;std::uint32_t Flags;std::uint64_t Mask;std::uint64_t Invalid54;std::uint32_t Zero5C;
    std::uint32_t Mode;std::uint32_t Tail;
};
#pragma pack(pop)
static_assert(offsetof(Move_Order_AAC,Position)==0);static_assert(offsetof(Move_Order_AAC,Kind)==0x24);static_assert(offsetof(Move_Order_AAC,Radius)==0x44);static_assert(offsetof(Move_Order_AAC,Flags)==0x48);static_assert(offsetof(Move_Order_AAC,Mask)==0x4c);static_assert(offsetof(Move_Order_AAC,Invalid54)==0x54);static_assert(offsetof(Move_Order_AAC,Mode)==0x60);static_assert(sizeof(Move_Order_AAC)==0x68);
Move_Order_AAC Make_Move_Order_AAC(const float* point,std::uint32_t flags,float radius=0.0f) {
    Move_Order_AAC order;order.Position[0]=point[0];order.Position[1]=point[1];order.Position[2]=point[2];
    order.Zero0C=0;order.Zero10=0;order.Zero14=0;order.Invalid18=0x5d5e0b6b;order.Invalid1C=0x5d5e0b6b;order.Invalid20=0x5d5e0b6b;order.Kind=1;
    order.Zero28=0;order.Zero30=0;order.Zero38=0;order.Zero40=0;order.Radius=radius;order.Flags=flags;order.Mask=0x3f;order.Invalid54=0x5d5e0b6b;order.Zero5C=0;order.Mode=0x1000001;
    return order;
}
void Submit_Move_Order_AAC(void* list,const float* point,Move_Order_AAC& order,std::uint8_t stop) {
    if(order.Flags&8) leaf::Dispatch_Movement_Order_ZY(Registry_AAC(),list,point,&order,stop,0);
    else leaf::Move_Object_List_ZL(Registry_AAC(),list,point,&order,stop,0);
}
struct Move_Event_AAC {std::uint8_t Pad[0x24];std::int32_t Player;std::uint8_t Pad28[0x20];float Point[3];float Radius;std::uint32_t Flags;std::uint32_t Ids[127];std::int32_t Count;};
static_assert(offsetof(Move_Event_AAC,Player)==0x24);static_assert(offsetof(Move_Event_AAC,Point)==0x48);static_assert(offsetof(Move_Event_AAC,Radius)==0x54);static_assert(offsetof(Move_Event_AAC,Flags)==0x58);static_assert(offsetof(Move_Event_AAC,Ids)==0x5c);static_assert(offsetof(Move_Event_AAC,Count)==0x258);
float Quantize_AAC(float value,std::int32_t index) {return net::Quantize_Range(net::Event_Quantizers().data(),value,index);}
void Add_Object_To_References_AAC(Reference_List_AAC& list,Object_AAC* object) {
    if(leaf::Attach_Intrusive_Membership_BP(&list,object?&object->Reference:nullptr,1)==1) Add_Ref_AAC(object);
}
struct Game_Mode_AAC {std::uint8_t Pad[0xa0];std::uint8_t Movement[1];};static_assert(offsetof(Game_Mode_AAC,Movement)==0xa0);
}
namespace leaf {
void Execute_Garrison_Event_AAC(void* self) {
    struct Event {std::uint8_t Pad[0x48];float Point[3];std::uint32_t Flags;std::uint32_t ObjectId;std::uint32_t TargetId;std::uint32_t Value;};
    static_assert(offsetof(Event,Point)==0x48);static_assert(offsetof(Event,Flags)==0x54);static_assert(offsetof(Event,ObjectId)==0x58);static_assert(offsetof(Event,TargetId)==0x5c);static_assert(offsetof(Event,Value)==0x60);
    auto* event=static_cast<Event*>(self);
    event->Point[0]=Quantize_AAC(event->Point[0],1);event->Point[1]=Quantize_AAC(event->Point[1],2);event->Point[2]=Quantize_AAC(event->Point[2],3);
    auto* object=static_cast<Object_AAC*>(::collision::Find_Object_By_Id(Registry_AAC(),event->ObjectId));
    auto* target=static_cast<Object_AAC*>(::collision::Find_Object_By_Id(Registry_AAC(),event->TargetId));
    if(!object || !target) return;
    Reference_List_AAC list;Construct_Reference_List_AAC(list);Add_Object_To_References_AAC(list,object);
    auto order=Make_Move_Order_AAC(event->Point,event->Flags);Submit_Move_Order_AAC(&list,event->Point,order,1);
    Notify_Capture_Behavior_RN(Query_AAC(object,0x51),object,static_cast<std::int32_t>(target->Id));
    struct Capture {std::uint8_t Pad[0x30];std::uint32_t Value;};static_assert(offsetof(Capture,Value)==0x30);
    struct Capturable {std::uint8_t Pad[0x210];Capture* CaptureState;};static_assert(offsetof(Capturable,CaptureState)==0x210);
    static_cast<Capturable*>(static_cast<void*>(object))->CaptureState->Value=event->Value;
    Tidy_Reference_List_AAC(list);
}
REIMPL_REPLACE(0x1403ad620,leaf::Execute_Garrison_Event_AAC);
void Execute_Move_Event_AAC(void* self) {
    auto* event=static_cast<Move_Event_AAC*>(self);
    event->Point[0]=Quantize_AAC(event->Point[0],1);event->Point[1]=Quantize_AAC(event->Point[1],2);event->Point[2]=Quantize_AAC(event->Point[2],3);event->Radius=Quantize_AAC(event->Radius,6);
    auto order=Make_Move_Order_AAC(event->Point,event->Flags,event->Radius);
    // The original writes the seven terminal bytes separately: 01 00 00 00 00 00 01.
    order.Zero5C=1;order.Mode=0x1000001;
    auto* mode=*engine::modes::Manager_Field<Game_Mode_AAC*,0x38>();
    if(!event->Count) {
        void* list=reimpl::original<void*(*)(void*,std::int32_t)>(0x1402ad080)(Registry_AAC(),event->Player);
        if(!list) return;
        Submit_Move_Order_AAC(list,event->Point,order,1);
        Post_Unit_Moved_Events_NZ(mode->Movement,list,event->Point);return;
    }
    Reference_List_AAC list;Construct_Reference_List_AAC(list);
    for(std::int32_t i=0;i<event->Count;++i) {
        auto* object=static_cast<Object_AAC*>(::collision::Find_Object_By_Id(Registry_AAC(),event->Ids[i]));
        if(object) Add_Object_To_References_AAC(list,object);
    }
    if(list.Count) {Submit_Move_Order_AAC(&list,event->Point,order,1);Post_Unit_Moved_Events_NZ((*engine::modes::Manager_Field<Game_Mode_AAC*,0x38>())->Movement,&list,event->Point);}
    Tidy_Reference_List_AAC(list);
}
REIMPL_REPLACE(0x1403ae090,leaf::Execute_Move_Event_AAC);
bool Move_Squad_To_Point_AAC(void* self,const float* point) {
    struct Team {std::uint8_t Pad[0x110];Contents_AAC* Members;std::uint8_t Pad118[0x230];std::int8_t Index;};static_assert(offsetof(Team,Members)==0x110);static_assert(offsetof(Team,Index)==0x348);
    struct Member {std::uint8_t Pad[0x2b0];Team* TeamObject;};static_assert(offsetof(Member,TeamObject)==0x2b0);
    auto* object=static_cast<Object_AAC*>(self);auto* team=static_cast<Member*>(self)->TeamObject;
    bool grouped=team && team->Index!=-1;
    if(grouped && Get_First_Node_Link(team->Members)!=self) return false;
    auto order=Make_Move_Order_AAC(point,1);
    Reference_List_AAC list;Construct_Reference_List_AAC(list);
    if(grouped) {auto* members=team->Members;const auto count=members->Count;for(std::int64_t i=0;i<count;++i) Add_Object_To_References_AAC(list,static_cast<Object_AAC*>(members->Items[i]));}
    else Add_Object_To_References_AAC(list,object);
    Move_Object_List_ZL(Registry_AAC(),&list,point,&order,0,0);Tidy_Reference_List_AAC(list);return true;
}
REIMPL_REPLACE(0x1406218f0,leaf::Move_Squad_To_Point_AAC);
std::int32_t Execute_Matching_Abilities_AAC(void* self,std::int32_t id,void* target,void* context,std::uint8_t* enabled,std::uint8_t all) {
    struct Type {std::uint8_t Pad[0x1a98];void** First;void** Last;};static_assert(offsetof(Type,First)==0x1a98);static_assert(offsetof(Type,Last)==0x1aa0);
    struct Holder {std::uint8_t Pad[0x10];void* Owner;Type* TypeObject;std::uint8_t Disabled;};static_assert(offsetof(Holder,Owner)==0x10);static_assert(offsetof(Holder,TypeObject)==0x18);static_assert(offsetof(Holder,Disabled)==0x20);
    auto* holder=static_cast<Holder*>(self);if(!holder->Owner || !holder->TypeObject) return 0;auto* type=holder->TypeObject;std::int32_t count=0;
    for(void** it=type->First;it!=type->Last;++it) {
        void* ability=*it;
        if(!ability || ! ::leaf::Ability_Type_Matches(ability,holder->Owner,id) || !::Query_Object_Slot2_Or_True(ability,holder->Owner) || !static_cast<std::uint8_t>(Check_Mode_Filter_PN(self,ability,nullptr)) || static_cast<std::uint32_t>(Query_Event_State_UB(self,ability))!=1) continue;
        // signature from call site 0x14037b652: RCX ability, RDX owner, R8 target; AL predicate.
        if(!Slot_AAC<bool(*)(void*,void*,void*)>(ability,5)(ability,holder->Owner,target) || !Is_Faction_Compatible_PJ(holder->Owner,ability) || !holder->Owner || !holder->TypeObject || holder->Disabled==1) continue;
        std::uint8_t active=0;auto result=static_cast<std::uint8_t>(Execute_Special_Ability_NY(ability,holder->Owner,target,context,&active));
        if(active==1) {
            // signature from call site 0x14037b6bb: RCX ability, RDX vtable scratch; XMM0 float result.
            float delay=Slot_AAC<float(*)(void*)>(ability,12)(ability);
            Schedule_Hero_Respawn_ZI(holder->Owner,nullptr,delay,1);
            reimpl::original<void(*)(void*)>(0x14048cf20)(holder->Owner);
        }
        if(enabled) *enabled=active;
        if(result==1) {if(all!=1) return 1;++count;}
    }
    return count;
}
REIMPL_REPLACE(0x14037b580,leaf::Execute_Matching_Abilities_AAC);
bool Load_Behavior_Script_AAC(void* self,const void* name,std::uint8_t fresh,std::uint8_t discard) {
    struct Behavior {std::uint8_t Pad[0x610];void* Script;};static_assert(offsetof(Behavior,Script)==0x610);
    auto* behavior=static_cast<Behavior*>(self);
    if(discard && behavior->Script) {Shutdown_Script_YQ(behavior->Script);if(behavior->Script) {Release_AAC(behavior->Script);behavior->Script=nullptr;}}
    if(fresh) {
        void* value=Allocate_Named_Lua_Script_ZM(name);
        if(behavior->Script!=value) {if(behavior->Script) Release_AAC(behavior->Script);behavior->Script=value;if(value) Add_Ref_AAC(value);}
        Register_Script_Builtins_XB(behavior->Script);Register_Game_Lua_Commands_XC(behavior->Script);return true;
    }
    void* temporary;void** result=Acquire_Pooled_Lua_Script_ZM(&temporary,name,discard);void* value=*result;
    if(behavior->Script!=value) {
        // signature from call site 0x14052e5cb: RCX and R8 alias old script, RDX vtable scratch.
        if(behavior->Script) {Slot_AAC<void(*)(void*,std::uintptr_t,void*)>(behavior->Script,1)(behavior->Script,0,behavior->Script);value=*result;}
        behavior->Script=value;if(value) Add_Ref_AAC(value);
    }
    if(temporary) Release_AAC(temporary);if(!behavior->Script) return false;
    Register_Script_Builtins_XB(behavior->Script);Register_Game_Lua_Commands_XC(behavior->Script);
    struct Script {std::uint8_t Pad[0x88];game_stl::String Name;std::uint8_t PadA8[0x7a];std::uint8_t BaseDefinitions;};static_assert(offsetof(Script,Name)==0x88);static_assert(offsetof(Script,BaseDefinitions)==0x122);
    if(static_cast<Script*>(behavior->Script)->BaseDefinitions) {Invoke_Named_Callback_YW(behavior->Script,&temporary,"Base_Definitions",nullptr,0);if(temporary) Release_AAC(temporary);}
    Create_Script_Thread_YV(behavior->Script,"main",nullptr,0);
    auto* filename=&static_cast<Script*>(behavior->Script)->Name;
    if(filename->Size) {
        void* manager=engine::ai::Get_Data_Manager();
        Cache_File_Timestamp_QQ(manager,&static_cast<Script*>(behavior->Script)->Name);
    }
    return true;
}
REIMPL_REPLACE(0x14052e4f0,leaf::Load_Behavior_Script_AAC);
}
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_ck/leaf_api_ck.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_o/leaf_api_o.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/leaf/leaf_ya/leaf_api_ya.hpp"
#include "game/core/debug.hpp"
namespace {
struct Object_Type_Link_AAC {std::uint8_t Pad[0x298];void* Type;void* Model;};
static_assert(offsetof(Object_Type_Link_AAC,Type)==0x298);static_assert(offsetof(Object_Type_Link_AAC,Model)==0x2a0);
struct Type_Animation_AAC {std::uint8_t Pad[0x30];std::uint8_t Mode;};static_assert(offsetof(Type_Animation_AAC,Mode)==0x30);
std::int32_t Object_Ability_Kind_AAC(void* object) {return ::gameobject::Get_Unknown2A0_Int_Or_Minus_One(static_cast<GameObjectClass*>(object));}
std::int32_t Object_State_AAC(void* object) {return  ::gameobject::Object_Animation_State(object);}
void Reset_Ability_Animation_AAC(void* object,float duration) {
    auto* type=static_cast<Type_Animation_AAC*>(static_cast<Object_Type_Link_AAC*>(object)->Type);
    auto group=leaf::Get_Dominant_Relation_WC(object);
    leaf::Change_Object_Animation_YF(object,group,0,type->Mode,duration,1.0f,0,0,0,0);
}
struct Sweep_State_AAC {std::uint8_t Pad[0x212];std::uint8_t Enabled;std::uint8_t Finished;float Step;float Angle;};
static_assert(offsetof(Sweep_State_AAC,Enabled)==0x212);static_assert(offsetof(Sweep_State_AAC,Finished)==0x213);static_assert(offsetof(Sweep_State_AAC,Step)==0x214);static_assert(offsetof(Sweep_State_AAC,Angle)==0x218);
}
namespace leaf {
bool Advance_Travel_State_AAC(void* self,void* data,std::uint32_t* result) {
    struct State {std::uint8_t Pad[0x14];float Direction[3];std::uint8_t Pad20[0xc];float Origin[3];std::uint8_t Pad38[0x24];std::int32_t Frame;std::uint8_t Pad60[0x200];std::uint8_t Restore;};
    static_assert(offsetof(State,Direction)==0x14);static_assert(offsetof(State,Origin)==0x2c);static_assert(offsetof(State,Frame)==0x5c);static_assert(offsetof(State,Restore)==0x260);
    auto* state=static_cast<State*>(data);auto* behavior=static_cast<Behavior_AAC*>(self);*result=0x650000;
    const auto frame=static_cast<std::int32_t>(static_cast<std::uint32_t>(state->Frame)+1);state->Frame=frame;
    if(frame<25) {
        if(!*events::Scheduled_Field<std::uint8_t,0xbe>()) {Set_Flag_Pair(static_cast<Object_Type_Link_AAC*>(static_cast<void*>(behavior->Owner))->Model,1);behavior->Owner->Flags3A2|=1;}
        if(void* ability=Query_AAC(behavior->Owner,0x18)) if(!Has_Positive_Count_SB(ability)) {
            // signature from call site 0x140626a73: RCX receiver; RDX vtable scratch, void slot 24.
            Slot_AAC<void(*)(void*)>(ability,24)(ability);
        }
    } else if(frame<150) {
        if(frame==45) {
            struct Player {std::uint8_t Pad[0x68];void* Faction;};static_assert(offsetof(Player,Faction)==0x68);
            struct Faction {std::uint8_t Pad[0x6b0];void* Sound;};static_assert(offsetof(Faction,Sound)==0x6b0);
            auto* player=::players::Native_Index_Lookup<Player*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),behavior->Owner->Player);
            void* sound=static_cast<Faction*>(player->Faction)->Sound;if(sound) Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,behavior->Owner,0.0f,0);
        } else if(frame==120) {
            if(void* ability=Query_AAC(behavior->Owner,0x18)) {
                // signature from call site 0x140626b16: RCX receiver only (RDX vtable scratch), slot 23.
                Slot_AAC<void(*)(void*)>(ability,23)(ability);
            }
        }
        float x=state->Direction[0],y=state->Direction[1],z=state->Direction[2];float length=std::sqrt((x*x+y*y)+z*z);
        if(length>0.0f) {float inverse=1.0f/length;x*=inverse;y*=inverse;z*=inverse;}
        float distance=reimpl::original<float(*)(void*,std::int32_t)>(0x14049d400)(engine::camera::Motion_Field<void,0x0>(),frame);
        float point[3]={behavior->Owner->Position[0]+x*distance,behavior->Owner->Position[1]+y*distance,behavior->Owner->Position[2]+z*distance};
        Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(behavior->Owner),point,0);
        auto* model=static_cast<Object_Type_Link_AAC*>(static_cast<void*>(behavior->Owner))->Model;
        if(::leaf::Target48_Flag30_Or_True_J_Entry(model)) {
            x=point[0]-state->Origin[0];y=point[1]-state->Origin[1];z=point[2]-state->Origin[2];
            if(std::sqrt((x*x+y*y)+z*z)<7000.0f) {Set_Flag_Pair(static_cast<Object_Type_Link_AAC*>(static_cast<void*>(behavior->Owner))->Model,0);behavior->Owner->Flags3A2&=0xfe;}
        }
    } else if(state->Restore==1) Restore_Locomotion_From_State_ZW(self,data);
    return true;
}
REIMPL_REPLACE(0x1406269f0,leaf::Advance_Travel_State_AAC);
bool Remove_Attached_Ability_AAC(void* self,void* source,void* target) {
    // signature from call site 0x1406f80eb: entry RCX/RDX/R8 are forwarded; AL predicate.
    if(!Slot_AAC<bool(*)(void*,void*,void*)>(self,5)(self,source,target)) return false;
    Remove_Named_Object_Effect(self,source,target,0);
    struct Data {std::uint8_t Pad[0x220];void* Attached;std::uint8_t Active;std::uint8_t Pending;std::uint8_t Pad22A[2];std::uint32_t Animation;};
    static_assert(offsetof(Data,Attached)==0x220);static_assert(offsetof(Data,Active)==0x228);static_assert(offsetof(Data,Pending)==0x229);static_assert(offsetof(Data,Animation)==0x22c);
    auto* data=static_cast<Data*>(static_cast<Object_AAC*>(source)->Data);
    if(data) {data->Pending=0;if(data->Attached==target) {Take_Damage_ZT(data->Attached,1,1000000.0f,source,nullptr,nullptr,nullptr,0,0,0xffffffff,0,nullptr,0,nullptr);data->Attached=nullptr;data->Active=0;data->Animation=0;}}
    Count_Selected_Behaviors_PU(source,0,1);
    if(void* ability=Query_AAC(source,11)) reimpl::original<std::uint32_t(*)(void*,std::uint8_t)>(0x1406319d0)(ability,1);
    Dispatch_Attack_WB(source,nullptr,0,0,0,0xffffffff,0);
    // The original dereferences data even on the null-data path.
    if(data->Animation) Reset_Ability_Animation_AAC(source,2.0f);
    return true;
}
REIMPL_REPLACE(0x1406f80d0,leaf::Remove_Attached_Ability_AAC);
void ArcSweepAbilityClass_Update_AAC(void* self,void* object) {
    if(!object) return;
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    // signature from call site 0x1406ef01f: RCX mode only, EAX mode kind; RDX still entry object.
    std::int32_t kind=mode?Slot_AAC<std::int32_t(*)(void*,void*)>(mode,28)(mode,object):*engine::modes::Manager_Field<std::int32_t,0x1c>();
    if(kind!=1) return;
    auto* owner=static_cast<Object_AAC*>(object);auto* state=static_cast<Sweep_State_AAC*>(owner->Data);
    if(!state || !state->Enabled) return;
    struct Ability {std::uint8_t Pad[0x184];float BaseDamage;float DamageScale;std::uint32_t Cause;std::int32_t Kind;std::uint8_t Pad194[8];float Arc;float Minimum;float Maximum;std::uint8_t Pad1A8[4];std::int32_t Delay;};
    static_assert(offsetof(Ability,BaseDamage)==0x184);static_assert(offsetof(Ability,DamageScale)==0x188);static_assert(offsetof(Ability,Cause)==0x18c);static_assert(offsetof(Ability,Kind)==0x190);static_assert(offsetof(Ability,Arc)==0x19c);static_assert(offsetof(Ability,Minimum)==0x1a0);static_assert(offsetof(Ability,Maximum)==0x1a4);static_assert(offsetof(Ability,Delay)==0x1ac);
    auto* ability=static_cast<Ability*>(self);
    if(Object_Ability_Kind_AAC(object)!=ability->Kind) {Count_Selected_Behaviors_PU(object,0,1);state->Enabled=0;state->Finished=0;return;}
    if(Object_State_AAC(object)==2) {Reset_Ability_Animation_AAC(object,0.0f);Count_Selected_Behaviors_PU(object,0,1);state->Enabled=0;state->Finished=0;return;}
    if(state->Finished) return;
    const float elapsed=::gameobject::Get_Unknown2A0_Float_Or_Minus_One(static_cast<GameObjectClass*>(object));
    if(elapsed<static_cast<float>(ability->Delay)) return; // COMISS/JB: unordered also exits.
    if(std::isnan(elapsed)) return;
    float position[3]={owner->Position[0],owner->Position[1],owner->Position[2]};
    struct Candidates {std::uint8_t Pad[8];Object_AAC** Items;std::int32_t Count;};static_assert(offsetof(Candidates,Items)==8);static_assert(offsetof(Candidates,Count)==0x10);
    auto* candidates=static_cast<Candidates*>(Filter_Objects_KX(Registry_AAC(),2,-1,owner->Player,position,ability->Maximum*1.5f,0x7fffffff,-1));
    const float start=state->Angle;const float finish=start+state->Step;
    for(std::int32_t i=0;i<candidates->Count;++i) {
        auto* target=candidates->Items[i];if(!target) continue;
        // signature from call site 0x1406ef28d: RCX ability, RDX source, R8 candidate; AL predicate.
        if(!Slot_AAC<bool(*)(void*,void*,void*)>(self,5)(self,object,target)) continue;
        float low=start,high=finish;if(start==0.0f && finish==0.0f) {low=-(ability->Arc/2.0f);high=-low;}
        low=-low;high=-high;if(low>high) {float swap=low;low=high;high=swap;}
        float dy=owner->Position[1]-target->Position[1],dx=owner->Position[0]-target->Position[0];
        float range=std::sqrt(dy*dy+dx*dx)-GameObject_Get_Bounds_Radius_OV(target);
        if(ability->Minimum>range || range>ability->Maximum) continue;
        auto normalize=[](float angle) {return reimpl::original<float(*)(float,float,float)>(0x14019f920)(angle,-180.0f,180.0f);};
        float facing=normalize(owner->Rotation[2]);float direction[3];Direction_To_Euler_BV(direction,owner->Position,target->Position);direction[0]=0;direction[1]=0;
        float angle=normalize(normalize(direction[2])-facing);if(low>angle || angle>high) continue;
        auto* type=static_cast<Object_Type_Link_AAC*>(static_cast<void*>(target))->Type;
        struct NamedType {std::uint8_t Pad[0xf8];game_stl::String Name;};static_assert(offsetof(NamedType,Name)==0xf8);
        Debug_Printf("-- Applying damage to target %s (0x%08X)\012",static_cast<NamedType*>(type)->Name.c_str(),target);
        float speed=Get_Modified_Speed_RJ(type,target);float damage=(Modified_Player_Value_RH(type,target)+speed)*ability->DamageScale+ability->BaseDamage;
        struct Health {std::uint8_t Pad[0x5c];float Value;};static_assert(offsetof(Health,Value)==0x5c);
        if(damage>Read_Float_FC_Or_Zero(target)+static_cast<Health*>(static_cast<void*>(target))->Value) {float point[3];Direction_To_Euler_BV(point,owner->Position,target->Position);point[0]=0;point[1]=0;Set_Object_Position_Pair(target,point);}
        Take_Damage_ZT(target,ability->Cause,damage,object,nullptr,nullptr,nullptr,0,0,0xffffffff,0,nullptr,0,nullptr);
    }
    if(-(ability->Arc/2.0f)>=finish || finish>=ability->Arc/2.0f) {state->Finished=1;state->Step=0.0f;state->Angle=0.0f;}else state->Angle=finish;
}
REIMPL_REPLACE(0x1406eeff0,leaf::ArcSweepAbilityClass_Update_AAC);
}
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_tp/leaf_api_tp.hpp"
#include "game/leaf/leaf_sr/leaf_api_sr.hpp"
#include "game/leaf/leaf_zs/leaf_api_zs.hpp"
#include <cstring>
namespace leaf {
void Publish_Frame_Checksum_AAC(void* self) {
    struct FrameRecord {std::uint32_t Frame,Checksum,Player;};static_assert(sizeof(FrameRecord)==12);
    struct Snapshot {std::uint8_t Bytes[0xa0];};
    struct Network {std::uint32_t Frame;std::uint8_t Pad04[8];std::uint32_t Interval;std::uint8_t Pad10[4];std::uint8_t Busy;std::uint8_t Pad15[0x1f];std::uint8_t Enabled;std::uint8_t Pad35[0xb];std::uint32_t Value;std::uint8_t Pad44[0x10];FrameRecord Records[256];std::uint8_t PadC54[0x2c];std::uint32_t Maximum;std::uint8_t PadC84[0xc];Snapshot Snapshots[256];std::uint8_t PadAC90[0x410];std::uint32_t Checksum;std::uint32_t ChecksumFrame;std::uint32_t NoScoring;std::uint32_t NoScoringFrame;};
    static_assert(offsetof(Network,Frame)==0);static_assert(offsetof(Network,Interval)==0xc);static_assert(offsetof(Network,Busy)==0x14);static_assert(offsetof(Network,Enabled)==0x34);static_assert(offsetof(Network,Value)==0x40);static_assert(offsetof(Network,Records)==0x54);static_assert(offsetof(Network,Maximum)==0xc80);static_assert(offsetof(Network,Snapshots)==0xc90);static_assert(offsetof(Network,Checksum)==0xb0a0);static_assert(offsetof(Network,ChecksumFrame)==0xb0a4);static_assert(offsetof(Network,NoScoring)==0xb0a8);static_assert(offsetof(Network,NoScoringFrame)==0xb0ac);
    auto* network=static_cast<Network*>(self);network->Busy=0;
    auto replay=[] {return leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>());};
    bool isReplay=replay();
    struct Mode {std::uint8_t Pad[0x98];std::uint8_t Running;};static_assert(offsetof(Mode,Running)==0x98);
    auto* mode=*engine::modes::Manager_Field<Mode*,0x38>();
    if(!((*events::Scheduled_Field<std::uint8_t,0x168>() && (*events::Scheduled_Field<std::uint8_t,0xbd>()||*events::Scheduled_Field<std::uint8_t,0xbe>()))||isReplay)||!mode||!mode->Running||*engine::modes::Manager_Field<std::uint8_t,0x1e4>()) return;
    std::uint32_t maximum=0,noScoring=0;auto checksum=Calculate_Frame_CRC_TP(self,&noScoring);
    if(*events::Scheduled_Field<std::uint8_t,0x168>() && *events::Scheduled_Field<std::uint8_t,0xbe>()) checksum=noScoring;
    network->ChecksumFrame=network->Frame;network->NoScoringFrame=network->Frame;network->Checksum=checksum;network->NoScoring=noScoring;
    auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>());
    auto value=events::Event_Count(events::Outgoing_Field<void>(),player);
    const auto index=static_cast<std::uint8_t>(network->Frame);
    network->Records[index].Frame=network->Frame;network->Records[index].Player=value;network->Records[index].Checksum=checksum;
    if(!replay()) return;
    if((!network->Enabled || static_cast<std::int32_t>(network->Interval)>0)&&!network->Busy&&(!network->Enabled || static_cast<std::int32_t>(network->Interval)>0)&&network->Frame%network->Interval==0) {
        void* event=game_stl::Game_New(0x38);if(event) event=new(event)FrameInfoEventClass();
        if(event) {const auto n=static_cast<std::uint8_t>(network->Frame);Set_Triple_RZ(event,network->Frame,network->Records[n].Player,network->Records[n].Checksum);Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);}
    }
    if((!network->Enabled || static_cast<std::int32_t>(network->Interval)>0)&&!network->Busy&&(!network->Enabled || static_cast<std::int32_t>(network->Interval)>0)&&network->Frame%(network->Interval<<4)==0) {
        const auto count=net::Primary_Connection_Count();
        struct Item {std::uint32_t Kind;};static_assert(offsetof(Item,Kind)==0);
        for(std::int32_t i=0;i<count;++i) {
            auto* item=net::Manager_At<Item>(net::Primary_Connections(),i);
            if(item && !net::Connection_Timed_Out(item) && item->Kind==4 && static_cast<std::int32_t>(maximum)<=static_cast<std::int32_t>(net::Connection_Round_Trip(item))) maximum=static_cast<std::uint32_t>(net::Connection_Round_Trip(item));
        }
        if(maximum) {network->Maximum=maximum;void* event=game_stl::Game_New(0x30);if(event) event=new(event)PerformanceMetricsEventClass();if(event) {Set_Integer_Pair_SB(event,maximum,network->Value);Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);}}
    }
    Update_Network_Timing_SR(self);
    if(*engine::application::Startup_Field<std::uint8_t >(&engine::application::Startup().Deep_Sync)) Save_Player_State_ZS(Registry_AAC(),&network->Snapshots[index]);
}
REIMPL_REPLACE(0x14027cb70,leaf::Publish_Frame_Checksum_AAC);
bool Emit_Terrain_Impact_AAC(void* self,const float* matrix) {
    float position[3]={matrix[3],matrix[7],matrix[11]},rotation[3]={0,0,0};
    void* mode=*engine::modes::Manager_Field<void*,0x38>();void* terrain=nullptr;
    struct Mode {std::uint8_t Pad[0x90];void* Scene;};static_assert(offsetof(Mode,Scene)==0x90);
    struct Scene {std::uint8_t Pad[0x40];void* View;};static_assert(offsetof(Scene,View)==0x40);
    struct View {std::uint8_t Pad[0xf4];std::uint8_t Planes[0x60];};static_assert(offsetof(View,Planes)==0xf4);
    if(mode) {
        auto* scene=static_cast<Scene*>(static_cast<Mode*>(mode)->Scene);
        if(Classify_Point_Six_Planes_CK(static_cast<View*>(scene->View)->Planes,position)==1) return false;
        auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>());
        if(static_cast<std::uint8_t>(GameModeClass_Grid_Point_OJ(*engine::modes::Manager_Field<void*,0x38>(),player,position,0))&engine::visibility::Fog_Of_War_Enabled()) return false;
    }
    if(mode) {
        // signature from call site 0x1405edb73: RCX mode only, RAX interface; slot 32.
        void* surface=Slot_AAC<void*(*)(void*)>(mode,32)(mode);
        if(surface) {
            // signature from call site 0x1405edb84: RCX surface only, RAX renderer; slot 15.
            void* renderer=Slot_AAC<void*(*)(void*)>(surface,15)(surface);
            terrain=engine::graphics::Scene_Root<void*>(renderer);
        }
    }
    std::int32_t index=0;float scale=1.0f;
    if(terrain) {
        struct Cell {std::uint8_t Pad[2];std::uint8_t Material;};static_assert(offsetof(Cell,Material)==2);
        auto* cell=static_cast<Cell*>(Heightmap_Cell_At_Position_CB(terrain,position));
        float height=Terrain_Bilinear_Height_CE(terrain,position[0],position[1]);float water=Query_Terrain_Height_KU(terrain,position);
        struct Material {std::uint8_t Pad[0x84];std::int32_t Effect;std::uint8_t Tail[0x28];};static_assert(offsetof(Material,Effect)==0x84);static_assert(sizeof(Material)==0xb0);
        struct Terrain {std::uint8_t Pad[0xc8];Material* Materials;std::uint8_t PadD0[0x134];std::int32_t Water;};static_assert(offsetof(Terrain,Materials)==0xc8);static_assert(offsetof(Terrain,Water)==0x204);
        auto* t=static_cast<Terrain*>(terrain);
        if(t->Water && water-0.5f>height) {index=static_cast<std::int32_t>(Get_Indexed_Table_Value_SB(terrain));position[2]=water+0.1f;scale=engine::graphics::Terrain_Water_Alpha(terrain,water-height);}
        else index=t->Materials[cell->Material].Effect;
    }
    struct Effect {game_stl::String ObjectType;game_stl::String Sound;game_stl::String Decal;std::uint8_t Pad60[0xa8];};static_assert(offsetof(Effect,Sound)==0x20);static_assert(offsetof(Effect,Decal)==0x40);static_assert(sizeof(Effect)==0x108);
    auto* effect=static_cast<Effect*>(self)+index;
    if(effect->Sound.Size) {
        void* sound=Find_Name_Value_Sentinel18_Pointer_Entry(audio::Primary_Sound_Manager_Field<void,0x0>(),&effect->Sound);
        struct Sound {std::uint8_t Pad[0xba];std::int8_t State;};static_assert(offsetof(Sound,State)==0xba);
        if(sound && static_cast<Sound*>(sound)->State>-1) Forward_To_1402d5440(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,position,nullptr,0.0f,0);
    }
    if(!*player_profile::Field<std::int32_t>(&PlayerProfileClass::GraphicsDetail)) return false;
    void* type=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),effect->ObjectType.c_str());
    if(type) {
        auto* player=::collision::Find_Flagged_Owner(::players::Primary_Field<void>());
        if(player && reimpl::original<bool(*)(void*)>(0x1403751f0)(type)) {
            struct Player {std::uint8_t Pad[0x4c];std::int32_t Id;};static_assert(offsetof(Player,Id)==0x4c);
            struct ModeObjects {std::uint8_t Pad[0x20];void* Objects;};static_assert(offsetof(ModeObjects,Objects)==0x20);
            auto* objects=(*engine::modes::Manager_Field<ModeObjects*,0x38>())->Objects;
            auto* object=reimpl::original<Object_Type_Link_AAC*(*)(void*,void*,std::int32_t,const float*,const float*,std::uint8_t,std::uint8_t)>(0x14029f810)(objects,type,static_cast<Player*>(player)->Id,position,rotation,1,0);
            if(scale!=1.0f && object->Model) {
                void* model=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(object->Model));
                if(model) {
                    struct TypeInfo {void* Unknown;TypeInfo* Parent;};static_assert(offsetof(TypeInfo,Parent)==8);
                    // signature from call site 0x1405edd64: RCX model, RDX vtable scratch; RAX type info, slot 4.
                    auto* info=Slot_AAC<TypeInfo*(*)(void*)>(model,4)(model);
                    while(info && info!=engine::graphics::Emitter_Type<TypeInfo>()) info=info->Parent;
                    if(info) {struct Model {std::uint8_t Pad[0xd0];void* Render;};static_assert(offsetof(Model,Render)==0xd0);float values[4]={scale,scale,scale,scale};Set_Particle_Transition_YV(static_cast<Model*>(model)->Render,4,values,0.0f);}
                }
            }
        }
    }
    game_stl::String name;game_stl::Construct_Empty(&name);
    leaf::Assign_String_TA(&name,effect->Decal.c_str(),std::strlen(effect->Decal.c_str()));
    Emit_Named_Terrain_Decal_YA(&engine::graphics::Terrain_Decal_Database(),&name,matrix);game_stl::Tidy(&name);return true;
}
REIMPL_REPLACE(0x1405edab0,leaf::Emit_Terrain_Impact_AAC);
}
#include "game/leaf/leaf_ch/leaf_api_ch.hpp"
#include "game/leaf/leaf_cq/leaf_api_cq.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_ss/leaf_api_ss.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_zx/leaf_api_zx.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/foundation/random_hash.hpp"
namespace {
struct Construction_Type_AAC {std::uint8_t Pad[0xf8];game_stl::String Name;std::uint8_t Pad118[0x788];std::uint32_t Level;std::uint8_t Pad8A4[0x1774];Construction_Type_AAC* Additional;};
static_assert(offsetof(Construction_Type_AAC,Name)==0xf8);static_assert(offsetof(Construction_Type_AAC,Level)==0x8a0);static_assert(offsetof(Construction_Type_AAC,Additional)==0x2018);
struct Planet_State_AAC {std::uint8_t Pad[0x74];std::int32_t Owner;std::uint8_t Pad78[0xb8];std::uint32_t GroundCount;std::uint8_t Pad134[4];std::uint32_t SpaceState;std::int32_t SpaceOwner;void* SpaceType;std::uint32_t SpaceLevel;};
static_assert(offsetof(Planet_State_AAC,Owner)==0x74);static_assert(offsetof(Planet_State_AAC,GroundCount)==0x130);static_assert(offsetof(Planet_State_AAC,SpaceState)==0x138);static_assert(offsetof(Planet_State_AAC,SpaceOwner)==0x13c);static_assert(offsetof(Planet_State_AAC,SpaceType)==0x140);static_assert(offsetof(Planet_State_AAC,SpaceLevel)==0x148);
struct Construction_Object_AAC {std::uint8_t Pad[0xb8];Planet_State_AAC* Planet;std::uint8_t PadC0[0x1d8];Construction_Type_AAC* Type;};
static_assert(offsetof(Construction_Object_AAC,Planet)==0xb8);static_assert(offsetof(Construction_Object_AAC,Type)==0x298);
}
namespace leaf {
Construction_Result_AAC Construct_Galactic_Type_AAC(void* self,void* input,void* planet,std::int32_t player) {
    auto* type=static_cast<Construction_Type_AAC*>(input);auto* object=static_cast<Construction_Object_AAC*>(planet);
    auto is=[&](std::int32_t bit) {return leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(type),bit,-1);};
    if(!Flag_B9_Or_Linked_2C8_Entry(object->Type,planet)) {if(is(0x5b)) return {};if(is(0x5f)) return {};}
    bool starbase_applied=false;
    void* result=nullptr;auto* state=object->Planet;
    auto print=[&](const char* format) {Debug_Printf(format,type->Name.c_str(),object->Type->Name.c_str());};
    if(!is(0x5b)) {
        if(is(0x5c)) {
            print("* * * Orbital starbase '%s' constructed at %s .\n");void* mode=Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0);
            Post_Constructed_Type_UQ(static_cast<Game_Mode_AAC*>(mode)->Movement,planet,type);
            state->SpaceLevel=type->Level;state->SpaceState=0;state->SpaceOwner=player;state->SpaceType=type;
            if(type->Level<=1) Process_Pending_Objects_BU(state,planet);
            starbase_applied=true;
        } else {
            if(is(0x5f)) {
                if(state->Owner==-1) state->Owner=player;print("* * * Special ground structure '%s' constructed at %s.\n");
                if(state->GroundCount<=5) result=Create_Ground_Structure_EG(state,type,planet);
            } else if(is(0x60)) {
                print("* * * Special orbital structure '%s' constructed at %s.\n");if(state->SpaceLevel<=5) result=reimpl::original<void*(*)(void*,void*,void*)>(0x1404b6e60)(state,type,planet);
            } else if(is(0x5d)) {print("* * * Planetary ground company '%s' constructed at %s.\n");result=Create_Ground_Company_ZY(self,type,planet,player);}
            else if(is(0x5e)) {print("* * * Orbiting squadron '%s' constructed at %s.\n");float position[3];std::memcpy(position,static_cast<Object_AAC*>(planet)->Position,sizeof position);result=Create_Galactic_Fleet_ZW(self,type,player,position,planet);}
            else if(is(0x61)) {print("* * * Starship fleet of 1 '%s' constructed at %s.\n");result=Create_Named_Galactic_Fleet_ZX(self,type,planet,player);}
            else print("* * * Unknown type '%s' constructed at %s.\n");
            if(result) {void* mode=Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0);Post_Constructed_Type_UQ(static_cast<Game_Mode_AAC*>(mode)->Movement,planet,type);}
        }
    }
    if(type->Additional) Create_Constructed_Object_AAC(self,type->Additional,planet,player);
    return {result,starbase_applied};
}
void* Create_Constructed_Object_AAC(void* self,void* input,void* planet,std::int32_t player) {
    return Construct_Galactic_Type_AAC(self,input,planet,player).Object;
}
REIMPL_REPLACE(0x140400b40,leaf::Create_Constructed_Object_AAC);
void Damage_And_Emit_Surface_Effect_AAC(void*,void* object,void* source,float damage) {
    const char* hardpoint=nullptr;
    void* selected=Select_Random_Active_Child_CQ(object);
    struct Selected {std::uint8_t Pad[0x20];void* Data;};static_assert(offsetof(Selected,Data)==0x20);
    struct Named {std::uint8_t Pad[0xa0];game_stl::String Name;};static_assert(offsetof(Named,Name)==0xa0);
    if(selected) if(void* data=static_cast<Selected*>(selected)->Data) {auto* name=&static_cast<Named*>(data)->Name;if(name->Size) hardpoint=name->c_str();}
    struct EffectEntry {game_stl::String Name;void* Type;};static_assert(offsetof(EffectEntry,Type)==0x20); // not used as an array
    struct Weighted {std::uint64_t Weight;void* Value;};static_assert(sizeof(Weighted)==0x10);static_assert(offsetof(Weighted,Value)==8);
    struct Type {std::uint8_t Pad[0xca0];Weighted* Dry;std::int32_t DryCount;std::uint8_t PadCAC[0x14];Weighted* Wet;std::int32_t WetCount;std::uint8_t PadCCC[0x704];void* Sound;};
    static_assert(offsetof(Type,Dry)==0xca0);static_assert(offsetof(Type,DryCount)==0xca8);static_assert(offsetof(Type,Wet)==0xcc0);static_assert(offsetof(Type,WetCount)==0xcc8);static_assert(offsetof(Type,Sound)==0x13d0);
    auto* links=static_cast<Object_Type_Link_AAC*>(object);auto* type=static_cast<Type*>(links->Type);
    if(type->Sound) Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<void,0x0>(),type->Sound,object,0.0f,0);
    std::uint8_t shieldHit=0;Take_Damage_ZT(object,10,damage,source,hardpoint,&shieldHit,nullptr,0,0,0xffffffff,0,nullptr,0,nullptr);
    void* hierarchy=game::Get_Hierarchy_Model(links->Model);
    // signature from call site 0x140436a47: RCX hierarchy, RDX vtable scratch, RAX matrix pointer; slot 12.
    const float* transform=Slot_AAC<const float*(*)(void*)>(hierarchy,12)(hierarchy);
    float original[12],inverse[12];std::memcpy(original,transform,sizeof original);Invert_Affine_Matrix_RC(original,inverse);std::memcpy(original,inverse,sizeof original);
    float position[3]={0,0,0},direction[3],angles[3]={0,0,0};
    struct Model {std::uint8_t Pad[0xa8];std::int32_t Mesh;};static_assert(offsetof(Model,Mesh)==0xa8);
    struct TypeInfo {void* Unknown;TypeInfo* Parent;};static_assert(offsetof(TypeInfo,Parent)==8);
    auto mesh=[&](std::int32_t index)->void* {
        void* child=Pair16_Value_At(hierarchy,index);if(!child) return nullptr;
        // signature from call sites 0x140436b0b/c18/c99: RCX mesh; RAX type info, slot 4.
        auto* info=Slot_AAC<TypeInfo*(*)(void*)>(child,4)(child);
        while(info && info!=engine::graphics::Mesh_Type<TypeInfo>()) info=info->Parent;
        return info?child:nullptr;
    };
    const auto selectedMesh=static_cast<Model*>(links->Model)->Mesh;
    if(selectedMesh!=-1) {
        Sample_Mesh_World_Position_SS(mesh(selectedMesh),position,direction,1);
        float origin[3]={0,0,0};Direction_To_Euler_BV(angles,origin,direction);angles[0]+=0.0f;angles[1]+=90.0f;angles[2]+=0.0f;
    } else {
        std::memcpy(angles,static_cast<Object_AAC*>(object)->Rotation,sizeof angles);
        const auto last=engine::graphics::Hierarchy_Count_As<std::int32_t>(hierarchy);if(last<0) return;
        struct Mesh {std::uint8_t Pad[0x30];std::int8_t Flags;};static_assert(offsetof(Mesh,Flags)==0x30);
        std::int32_t count=0;
        for(std::int32_t i=0;i<=last;++i) if(void* child=mesh(i)) if(static_cast<Mesh*>(child)->Flags<0) ++count;
        if(!count) return;
        const auto chosen=static_cast<std::int32_t>(std::floor(reimpl::original<float(*)(void*,float,float)>(0x1401ffbb0)(engine::simulation::Random_State_Field<void>(),0.0f,static_cast<float>(count))));
        std::int32_t n=0;
        for(std::int32_t i=0;i<=last;++i) if(void* child=mesh(i)) if(static_cast<Mesh*>(child)->Flags<0) {
            if(n==chosen) {Transform_Random_Point_SL(child,position,direction,1);float length=std::sqrt((direction[1]*direction[1]+direction[0]*direction[0])+direction[2]*direction[2]);if(length>0) {float scale=1.0f/length;direction[0]*=scale;direction[1]*=scale;direction[2]*=scale;}position[1]+=direction[1]*0.1f;position[0]+=direction[0]*0.1f;position[2]+=direction[2]*0.1f;break;}++n;
        }
    }
    type=static_cast<Type*>(links->Type);const auto count=shieldHit?type->WetCount:type->DryCount;if(count<=0) return;
    const auto index=reimpl::original<std::int32_t(*)(void*,std::int32_t,std::int32_t)>(0x1401ffb40)(engine::simulation::Random_State_Field<void>(),0,count-1);
    type=static_cast<Type*>(links->Type);void* effect=(shieldHit?type->Wet:type->Dry)[index].Value;if(!effect) return;
    void* spawned=reimpl::original<void*(*)(void*,void*,std::int32_t,const float*,const float*,std::uint8_t,std::uint8_t)>(0x14029f810)(Registry_AAC(),effect,static_cast<Object_AAC*>(object)->Player,position,angles,1,0);
    struct EffectType {std::uint8_t Pad[0xb7];std::uint8_t Attach;};static_assert(offsetof(EffectType,Attach)==0xb7);
    if(!shieldHit || !static_cast<EffectType*>(effect)->Attach) return;
    float local[12],combined[12];Euler_Degrees_Matrix_CH(angles,local);local[3]=position[0];local[7]=position[1];local[11]=position[2];
    for(std::size_t row=0;row<3;++row) {
        const float* a=original+row*4;
        combined[row*4]=(a[1]*local[4]+a[0]*local[0])+a[2]*local[8];
        combined[row*4+1]=(a[1]*local[5]+a[0]*local[1])+a[2]*local[9];
        combined[row*4+2]=(a[1]*local[6]+a[0]*local[2])+a[2]*local[10];
        combined[row*4+3]=((position[0]*a[0]+position[1]*a[1])+position[2]*a[2])+a[3];
    }
    auto* spawnedLinks=static_cast<Object_Type_Link_AAC*>(spawned);void* spawnedModel=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(spawnedLinks->Model));
    Set_Parent_Transform_RO(spawnedModel,combined);float translation[3]={0,0,0};Attach_To_Parent_XN(spawned,object,0,translation);
}
REIMPL_REPLACE(0x140436920,leaf::Damage_And_Emit_Surface_Effect_AAC);
}
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_cl/leaf_api_cl.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_o/leaf_api_o.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_rr/leaf_api_rr.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/leaf/leaf_vz/leaf_api_vz.hpp"
#include "game/leaf/leaf_ws/leaf_api_ws.hpp"
namespace {
// Firing behavior's state and object fields, recovered from 0x14054d090.
struct Firing_State_AAC {
    std::uint8_t Pad[8];void* Target;void* Hardpoint;std::uint8_t Pad18[0xc];std::uint32_t Delay;std::int32_t Remaining;std::uint32_t LastFrame;float Point[3];std::uint8_t PointSet,DelayOverride;std::uint8_t Pad3E[0x52];std::int32_t* Bones;std::uint8_t Pad98[8];std::int8_t BoneCount;std::uint8_t PadA1[7];std::int32_t* Meshes;std::uint8_t PadB0[8];std::int8_t MeshCount;std::uint8_t PadB9[0xf];std::int32_t* Countdown;std::int32_t CountdownCount;std::uint8_t PadD4[4];std::int32_t* SecondaryMeshes;std::uint8_t PadE0[8];std::int8_t SecondaryCount;std::uint8_t PadE9[7];std::int32_t NextBone;
};
#define AAC_OFF(T,F,O) static_assert(offsetof(T,F)==O)
AAC_OFF(Firing_State_AAC,Target,8);AAC_OFF(Firing_State_AAC,Hardpoint,0x10);AAC_OFF(Firing_State_AAC,Delay,0x24);AAC_OFF(Firing_State_AAC,Remaining,0x28);AAC_OFF(Firing_State_AAC,LastFrame,0x2c);AAC_OFF(Firing_State_AAC,Point,0x30);AAC_OFF(Firing_State_AAC,PointSet,0x3c);AAC_OFF(Firing_State_AAC,DelayOverride,0x3d);AAC_OFF(Firing_State_AAC,Bones,0x90);AAC_OFF(Firing_State_AAC,BoneCount,0xa0);AAC_OFF(Firing_State_AAC,Meshes,0xa8);AAC_OFF(Firing_State_AAC,MeshCount,0xb8);AAC_OFF(Firing_State_AAC,Countdown,0xc8);AAC_OFF(Firing_State_AAC,CountdownCount,0xd0);AAC_OFF(Firing_State_AAC,SecondaryMeshes,0xd8);AAC_OFF(Firing_State_AAC,SecondaryCount,0xe8);AAC_OFF(Firing_State_AAC,NextBone,0xf0);
struct Firing_Object_AAC {std::uint8_t Pad[0xf0];Firing_State_AAC* Firing;std::uint8_t PadF8[0x118];void* Animation;std::uint8_t Pad218[0x80];void* Type;void* Model;std::uint8_t Pad2A8[8];Firing_Object_AAC* Parent;std::uint8_t Pad2B8[0x6c];std::int32_t Weapon;std::uint8_t Pad328[0x15];std::int8_t Flag33D;std::uint8_t Pad33E[5];std::int8_t Flag343;std::uint8_t Pad344[4];std::int8_t Flag348;std::uint8_t Pad349[0x20];std::int8_t Flag369;std::uint8_t Pad36A[0x3d];std::uint8_t Flag3A7;};
AAC_OFF(Firing_Object_AAC,Firing,0xf0);AAC_OFF(Firing_Object_AAC,Animation,0x210);AAC_OFF(Firing_Object_AAC,Type,0x298);AAC_OFF(Firing_Object_AAC,Model,0x2a0);AAC_OFF(Firing_Object_AAC,Parent,0x2b0);AAC_OFF(Firing_Object_AAC,Weapon,0x324);AAC_OFF(Firing_Object_AAC,Flag33D,0x33d);AAC_OFF(Firing_Object_AAC,Flag343,0x343);AAC_OFF(Firing_Object_AAC,Flag348,0x348);AAC_OFF(Firing_Object_AAC,Flag369,0x369);AAC_OFF(Firing_Object_AAC,Flag3A7,0x3a7);
struct Firing_Type_AAC {std::uint8_t Pad[0x5c];std::uint8_t AnimationMode;std::uint8_t Pad5D[0x493];std::int32_t Delay;std::uint8_t Pad4F4[0x754];std::int32_t WeaponCount;std::uint8_t PadC4C[0x5f4];void* Sound;};
AAC_OFF(Firing_Type_AAC,AnimationMode,0x5c);AAC_OFF(Firing_Type_AAC,Delay,0x4f0);AAC_OFF(Firing_Type_AAC,WeaponCount,0xc48);AAC_OFF(Firing_Type_AAC,Sound,0x1240);
struct Projectile_Record_AAC {void* Owner;std::uint8_t Pad08[0x10];std::int32_t Bone;std::uint8_t Pad1C[4];void* Target;float Point[3];std::int32_t Hardpoint;std::uint8_t Pad34[0x10];float Scale;std::uint8_t Pad4C[4];};
AAC_OFF(Projectile_Record_AAC,Bone,0x18);AAC_OFF(Projectile_Record_AAC,Target,0x20);AAC_OFF(Projectile_Record_AAC,Point,0x28);AAC_OFF(Projectile_Record_AAC,Hardpoint,0x34);AAC_OFF(Projectile_Record_AAC,Scale,0x48);static_assert(sizeof(Projectile_Record_AAC)==0x50);
void* Active_Firing_Target_AAC(Firing_Object_AAC* owner) {
    if(!owner || !owner->Firing) return nullptr;
    if(owner->Firing->Target) return owner->Firing->Target;
    auto* parent=owner->Parent;if(!parent || parent->Flag348==-1) return nullptr;
    void* locomotor=Query_AAC(parent,1);if(!locomotor) return nullptr;
    // signature from call sites 0x14054d2bd/36a/4b7: RCX locomotor; RDX vtable scratch; AL predicate, slot 70.
    if(!Slot_AAC<bool(*)(void*)>(locomotor,70)(locomotor) || !parent->Firing) return nullptr;
    return parent->Firing->Target;
}
}
namespace leaf {
std::uint32_t Update_Firing_Behavior_AAC(void* self,void* object,std::uint32_t frame) {
    auto* behavior=static_cast<Behavior_AAC*>(self);auto* o=static_cast<Firing_Object_AAC*>(object);auto* type=static_cast<Firing_Type_AAC*>(o->Type);
    static_cast<::BehaviorClass*>(self)->BehaviorClass::Update(static_cast<::GameObjectClass*>(object), static_cast<std::int32_t>(frame));
    auto* s=o->Firing;const std::uint32_t delta=frame-s->LastFrame;s->LastFrame=frame;
    const auto observed=[&](const char* decision) {
        namespace trace=engine::application::space_trace;
        if(trace::hardpoints)
            std::fprintf(stderr,"Fork ion firing: frame=%u actor=%u target=%u decision=%s delta=%u delay=%u remaining=%d bone=%d count=%d owner=%d\n",
                frame,trace::Id(object),trace::Id(s->Target),decision,delta,s->Delay,s->Remaining,s->NextBone,
                int(s->BoneCount),behavior->Owner?int(behavior->Owner->Player):-1);
        return 0x650000u;
    };
    struct Mesh {std::uint8_t Pad[0x30];std::uint8_t Flags;};AAC_OFF(Mesh,Flags,0x30);
    for(std::int32_t i=0;i<s->CountdownCount;++i) if(s->Countdown[i]>0) {
        s->Countdown[i]=static_cast<std::int32_t>(static_cast<std::uint32_t>(s->Countdown[i])-delta);
        if(s->Countdown[i]<=0) {s->Countdown[i]=0;auto n=static_cast<std::int8_t>(i);void* hierarchy=game::Get_Hierarchy_Model(o->Model);static_cast<Mesh*>(Pair16_Value_At(hierarchy,s->Meshes[n]))->Flags|=1;if(i<s->SecondaryCount) static_cast<Mesh*>(Pair16_Value_At(hierarchy,s->SecondaryMeshes[n]))->Flags|=1;}
    }
    if(!s->DelayOverride && s->Delay) {if(delta>s->Delay) s->Delay=0;else {s->Delay-=delta;if(s->Delay) return observed("delay");}}
    auto* delayType=type;
    if(Front_Entry_Is_Type_3C(type)) if(void* sub=Entry_Value_At_Or_Null(o->Type,o->Weapon)) delayType=static_cast<Firing_Type_AAC*>(sub);
    const auto oldRemaining=s->Remaining;const auto delay=delayType->Delay;
    if(oldRemaining!=delay) Update_Production_Time_RR(self,object,s);
    if(!Can_Start_Build_VZ(self,object)) return observed("start");
    if(s->Target && !Relate_Related_Owner_Pair_Entry(s->Target,behavior->Owner->Player,0) && static_cast<Firing_Object_AAC*>(s->Target)->Flag343==-1) {
        if(void* other=Query_AAC(behavior->Owner,9)) {
            // signature from call site 0x14054d267: RCX interface, DL=1, R8 vtable scratch; slot 27.
            Slot_AAC<void(*)(void*,std::uint8_t)>(other,27)(other,1);return observed("relation");
        }
    }
    auto owner=[&](){return reinterpret_cast<Firing_Object_AAC*>(behavior->Owner);};
    if(!Active_Firing_Target_AAC(owner()) && !s->PointSet) return observed("target");
    if(static_cast<Firing_Type_AAC*>(o->Type)->WeaponCount<1) return observed("weapon");
    void* fallback=Entry_Value_At_Or_Null(o->Type,o->Weapon);
    struct Hardpoint {std::uint8_t Pad[0x18];std::int32_t Index;};AAC_OFF(Hardpoint,Index,0x18);
    auto hp=s->Hardpoint?static_cast<Hardpoint*>(s->Hardpoint)->Index:-1;
    void* target=Find_Ability_Target_Value_VX(behavior->Owner,Active_Firing_Target_AAC(owner()),hp);if(!target) target=fallback;if(!target) return observed("fallback");
    const auto kind=static_cast<std::uint32_t>(Object_Ability_Kind_AAC(behavior->Owner));
    if(gameobject::Model_Flag_108(behavior->Owner) && !owner()->Flag3A7) {
        auto secondary=reimpl::original<std::int32_t(*)(void*)>(0x140395b10)(behavior->Owner);
        if((kind-5<=1 || kind==0x43) && static_cast<std::uint32_t>(secondary-5)>1 && secondary!=-1) return observed("secondary");
        if(reimpl::original<bool(*)(std::uint32_t)>(0x14027b590)(kind)) return observed("ability");
    }
    struct Animation {std::uint8_t Pad[8];std::int32_t Group;};AAC_OFF(Animation,Group,8);
    if(owner()->Flag33D==-1 && !owner()->Flag3A7 && (!owner()->Animation || static_cast<Animation*>(owner()->Animation)->Group!=7) && Object_Animation_Frame_Count_ML(behavior->Owner,6) && !(kind&0xffffffbd) && kind!=0x40) return observed("animation");
    if(kind==0x43 && Active_Firing_Target_AAC(owner())) {
        float rotation[3];std::memcpy(rotation,behavior->Owner->Rotation,sizeof rotation);auto* combat=static_cast<Object_AAC*>(Get_Combat_Target_OZ(self));float direction[3],difference[3];Direction_To_Euler_BV(direction,behavior->Owner->Position,combat->Position);Subtract_Euler_Once_CE(direction,difference,rotation);
        if(std::fabs(difference[2])>*engine::config::Game_Constants_Field<float,0x1534>()) return observed("heading");
    }
    if(!Check_Target_Budget_SZ(self,object,target,1) || s->BoneCount<=0) return observed("budget");
    auto bone=s->NextBone;s->NextBone=(bone+1>=s->BoneCount)?0:bone+1;
    if(static_cast<Firing_Type_AAC*>(owner()->Type)->WeaponCount>1 && s->BoneCount>1) bone=owner()->Weapon;
    std::int32_t boneId=-1;if(bone<s->BoneCount && bone>=0) boneId=s->Bones[static_cast<std::int8_t>(bone)];
    Projectile_Record_AAC projectile;Construct_Object_Scale_Record_WS(&projectile,object);projectile.Bone=boneId;void* combat=nullptr;
    if(s->PointSet==1) std::memcpy(projectile.Point,s->Point,sizeof s->Point);
    else {combat=Get_Combat_Target_OZ(self);projectile.Target=combat;if(s->Hardpoint) projectile.Hardpoint=static_cast<Hardpoint*>(s->Hardpoint)->Index;}
    // Eleven tree settings occupy [rbp-20,rbp+1c0); modifiers begin at +100.
    struct Settings {std::uint8_t Trees[0x100];std::uint8_t Modifiers[0xe0];};static_assert(sizeof(Settings)==0x1e0);AAC_OFF(Settings,Modifiers,0x100);
    Settings settings;Construct_Eleven_Tree_Settings_LA(&settings);
    if(static_cast<std::uint8_t>(Merge_Object_Parameters_MC(object,&settings))) {void* plus=engine::modifiers::Float_Plus_Table();void* greater=engine::modifiers::Float_Greater_Table();projectile.Scale*=Reduce_Float_Modifiers_OV(settings.Modifiers,&plus,&greater)+1.0f;}
    void* spawned=Spawn_Projectile_ZU(&projectile);
    observed(spawned?"spawn":"rejected");
    if(spawned) {
        if(bone<s->MeshCount) {auto n=static_cast<std::int8_t>(bone);void* hierarchy=game::Get_Hierarchy_Model(o->Model);static_cast<Mesh*>(Pair16_Value_At(hierarchy,s->Meshes[n]))->Flags&=0xfe;if(bone<s->SecondaryCount) static_cast<Mesh*>(Pair16_Value_At(hierarchy,s->SecondaryMeshes[n]))->Flags&=0xfe;s->Countdown[n]=4;}
        if(!static_cast<Firing_Type_AAC*>(o->Type)->AnimationMode) {
            float duration=gameobject::Firing_Animation_Blend();auto animation=Object_Ability_Kind_AAC(object);auto state=Object_State_AAC(object);
            if(!gameobject::Model_Flag_108(object) && (animation==6 || (gameobject::Animation_Is_Listed(&animation) && state==2))) duration=0.1f;
            Change_Object_Animation_YF(object,5,0xffff,0,duration,1.0f,0,0,0,0);
        } else Set_Object_Animation_CL(object,5,0xffff,3.0f);
        Notify_Object_Target_Event_ZU(object,combat,spawned);
        engine::application::Observe_Space_Player_Projectile(object,combat,spawned);
        Check_Target_Budget_SZ(self,object,target,0);
        if(!*audio::Audio_Constants_Field<std::uint8_t,0x1d8>()) {
            void* sound=type->Sound;
            if(static_cast<Firing_Type_AAC*>(owner()->Type)->WeaponCount>1) if(void* sub=Entry_Value_At_Or_Null(o->Type,owner()->Weapon)) if(static_cast<Firing_Type_AAC*>(sub)->Sound) sound=static_cast<Firing_Type_AAC*>(sub)->Sound;
            if(sound) Forward_To_1402d5440(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,static_cast<Object_AAC*>(spawned)->Position,object,0.0f,0);
        }
        if(oldRemaining==delay) Update_Production_Time_RR(self,object,s);
        if(o->Flag369!=-1) {s->PointSet=0;s->DelayOverride=0;s->Point[0]=0;s->Point[1]=0;s->Point[2]=0;}
    }
    Destroy_Eleven_Trees_QQ(&settings);return 0x650000;
}
REIMPL_REPLACE(0x14054d090,leaf::Update_Firing_Behavior_AAC);
}
#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_fy/leaf_api_fy.hpp"
#include "game/leaf/leaf_jg/leaf_api_jg.hpp"
#include "game/leaf/leaf_nn/leaf_api_nn.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_zf/leaf_api_zf.hpp"
namespace {
struct Owned_Script_Record_AAC {game_stl::Vector<void*> References;void* Context;};static_assert(sizeof(Owned_Script_Record_AAC)==0x20);AAC_OFF(Owned_Script_Record_AAC,Context,0x18);
struct Saved_Script_AAC {std::uint8_t Pad[0x28];std::uint64_t Identity;std::uint8_t Pad30[0x10];void* RecordsMap;std::uint8_t Flag;std::uint8_t Pad49[7];game_stl::Vector<void*> Contexts;game_stl::Vector<Owned_Script_Record_AAC> Records;void* Script;game_stl::Vector<void*> References;std::uint8_t IntegerMap[0x40];std::uint8_t StateMap[0x40];game_stl::Vector<void*> ExtraReferences;};
AAC_OFF(Saved_Script_AAC,Identity,0x28);AAC_OFF(Saved_Script_AAC,RecordsMap,0x40);AAC_OFF(Saved_Script_AAC,Flag,0x48);AAC_OFF(Saved_Script_AAC,Contexts,0x50);AAC_OFF(Saved_Script_AAC,Records,0x68);AAC_OFF(Saved_Script_AAC,Script,0x80);AAC_OFF(Saved_Script_AAC,References,0x88);AAC_OFF(Saved_Script_AAC,IntegerMap,0xa0);AAC_OFF(Saved_Script_AAC,StateMap,0xe0);AAC_OFF(Saved_Script_AAC,ExtraReferences,0x120);
struct Script_State_Node_AAC {std::uint8_t Pad[0x18];std::uint64_t Reference;void* Type;std::uint32_t Flags;std::uint8_t Pad2C[4];std::uint64_t Other;};AAC_OFF(Script_State_Node_AAC,Reference,0x18);AAC_OFF(Script_State_Node_AAC,Type,0x20);AAC_OFF(Script_State_Node_AAC,Flags,0x28);AAC_OFF(Script_State_Node_AAC,Other,0x30);
void Queue_Script_Fixup_AAC(void* destination,std::uint64_t saved) {foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(destination),saved,0,0);}
}
namespace leaf {
std::uint32_t Load_Saved_Script_State_AAC(void* self,void* input) {
    auto* s=static_cast<Saved_Script_AAC*>(self);auto* reader=static_cast<ChunkReaderClass*>(input);std::uint8_t success=1;std::int32_t count=0;game_stl::String filename;game_stl::Construct_Empty(&filename);game_stl::Vector<std::uint32_t> removed{};
    reimpl::original<void(*)(void*)>(0x1404d6960)(s->RecordsMap);
    foundation::enqueue_completion_callback(reinterpret_cast<void*>(reimpl::original<void(*)(void*)>(0x1404d0c90)),self);
    std::uint64_t contextIndex=0,recordIndex=0;
    auto fixVector=[&](game_stl::Vector<void*>* vector,bool notify) {
        std::uint8_t ok=static_cast<std::uint8_t>(Read_Micro_Qwords_Tag3(reader,vector));
        if(ok && vector->size()) for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<vector->size();++i) {
            auto* slot=&vector->First[i];auto saved=reinterpret_cast<std::uint64_t>(*slot);
            if(notify) Add_Unique_Reference_Notification_BV(reinterpret_cast<std::uint64_t>(slot),0x40,saved,0,0);else Queue_Script_Fixup_AAC(slot,saved);
        }
        success&=ok;
    };
    while(reader->Open_Chunk()) {
        // Jump table 0x1404d4628 decoded as 25 image-relative dwords; all holes use default.
        switch(reader->Cur_Chunk_Id()) {
        case 0:
            while(reader->Open_Micro_Chunk()) {
                auto id=reader->Cur_Micro_Chunk_Id();
                if(id==2) reader->Read(&count,4,nullptr);
                else if(id==10) reader->Read(&s->Flag,1,nullptr);
                else if(id==9 || id==12) {std::uint64_t saved=0;success&=static_cast<std::uint8_t>(reader->Read(&saved,8,nullptr));foundation::register_saved_identity(saved,reinterpret_cast<std::uint64_t>(id==9?self:&s->Identity));}
                reader->Close_Micro_Chunk();
            }
            {
                const auto desired=static_cast<std::uint64_t>(static_cast<std::int64_t>(count));
                if(desired<s->Records.size()) {auto* end=s->Records.First+desired;for(auto* p=end;p!=s->Records.Last;++p) reimpl::original<void(*)(void*)>(0x1404d68c0)(p);s->Records.Last=end;}
                else if(desired>s->Records.size()) {if(desired>s->Records.capacity()) Grow_Owned_Vector_Records_SQ(&s->Records,desired);else {while(s->Records.size()<desired) {auto* p=s->Records.Last++;p->References.First=nullptr;p->References.Last=nullptr;p->References.End=nullptr;p->Context=nullptr;}}}
                if(desired<s->Contexts.size()) s->Contexts.Last=s->Contexts.First+desired;
                else if(desired>s->Contexts.size()) {if(desired>s->Contexts.capacity()) Grow_Qwords_Zero_TA(&s->Contexts,desired);else {std::memset(s->Contexts.Last,0,static_cast<std::size_t>(desired-s->Contexts.size())*8);s->Contexts.Last=s->Contexts.First+desired;}}
            }
            break;
        case 3:
            while(reader->Open_Micro_Chunk()) {auto id=reader->Cur_Micro_Chunk_Id();if(id==5 || id==6) {void** slot=id==5?&s->Contexts.First[contextIndex]:&s->Records.First[contextIndex].Context;success&=static_cast<std::uint8_t>(reader->Read(slot,8,nullptr));if(*slot) Queue_Script_Fixup_AAC(slot,reinterpret_cast<std::uint64_t>(*slot));}reader->Close_Micro_Chunk();}
            ++contextIndex;break;
        case 8:fixVector(&s->Records.First[recordIndex].References,true);++recordIndex;break;
        case 0xd:success&=static_cast<std::uint8_t>(reader->Read_String(reinterpret_cast<std::string*>(&filename),nullptr));break;
        case 0xe:FreeStore_Load_Script_ZY(self,filename.c_str(),1);success&=static_cast<std::uint8_t>(Load_Script_ZF(s->Script,reader));break;
        case 0xf:fixVector(&s->References,false);break;
        case 0x10:
            if(!input || reinterpret_cast<std::uintptr_t>(self)==~std::uintptr_t{0}-0x9f) success=0;
            else {
                Clear_Identity_Map_Node18(s->IntegerMap);std::uint8_t ok=1;
                while(reader->Open_Chunk()) {
                    struct Pair {std::uint32_t Key,Value;};Pair pair{};
                    while(reader->Open_Micro_Chunk()) {auto id=reader->Cur_Micro_Chunk_Id();if(id==1) reader->Read(&pair.Key,4,nullptr);else if(id==2) reader->Read(&pair.Value,4,nullptr);reader->Close_Micro_Chunk();}
                    if(ok) {struct Node {std::uint8_t Pad[0x14];std::uint32_t Value;};AAC_OFF(Node,Value,0x14);struct Result {Node* Entry;std::uint8_t Tail[0x10];};Result result;auto* out=static_cast<Result*>(Insert_Integer_Value_QL(s->IntegerMap,&result,&pair.Key));out->Entry->Value=pair.Value;}
                    ok&=static_cast<std::uint8_t>(reader->Close_Chunk());
                }
                success&=ok;
            }
            break;
        case 0x11:
            removed.Last=removed.First;
            {std::uint8_t ok=1;
            while(reader->Open_Micro_Chunk()) {if(reader->Cur_Micro_Chunk_Id()==3) {std::uint32_t index;ok&=static_cast<std::uint8_t>(reader->Read(&index,4,nullptr));if(ok) {if(removed.Last==removed.End) Insert_Dword_Reallocate_TA(&removed,removed.Last,&index);else *removed.Last++=index;}}reader->Close_Micro_Chunk();}
            success&=ok;}break;
        case 0x12:
            {std::uint32_t key=0x3fffff;
            while(reader->Open_Micro_Chunk()) {
                auto id=reader->Cur_Micro_Chunk_Id();
                if(id==0x13) reader->Read(&key,4,nullptr);
                else if(id>=0x14 && id<=0x17) {
                    struct Result {Script_State_Node_AAC* Entry;std::uint8_t Tail[8];};Result result;auto* node=static_cast<Result*>(Insert_Integer_State_NN(s->StateMap,&result,&key))->Entry;
                    if(id==0x14 || id==0x17) {auto* slot=id==0x14?&node->Reference:&node->Other;success&=static_cast<std::uint8_t>(reader->Read(slot,8,nullptr));if(*slot) Queue_Script_Fixup_AAC(slot,*slot);}
                    else if(id==0x15) {std::int32_t type=-1;success&=static_cast<std::uint8_t>(reader->Read(&type,4,nullptr));node->Type=type?Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0x0>(),static_cast<std::uint32_t>(type)):nullptr;}
                    else reader->Read(&node->Flags,4,nullptr);
                } else success=0;
                reader->Close_Micro_Chunk();
            }}break;
        case 0x18:fixVector(&s->ExtraReferences,false);break;
        default:break;
        }
        reader->Close_Chunk();
    }
    if(static_cast<std::int32_t>(removed.size())>0) for(auto* p=removed.First;p!=removed.Last;++p) if(static_cast<std::int32_t>(*p)<static_cast<std::int32_t>(s->References.size())) s->References.First[static_cast<std::int32_t>(*p)]=reinterpret_cast<void*>(~std::uintptr_t{0});
    if(removed.First) game_stl::Free_Storage(&removed);game_stl::Tidy(&filename);return success;
}
REIMPL_REPLACE(0x1404d3d10,leaf::Load_Saved_Script_State_AAC);
}
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
#include "game/leaf/leaf_jr/leaf_api_jr.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_nr/leaf_api_nr.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_pv/leaf_api_pv.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_s/leaf_api_s.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_sr/leaf_api_sr.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_ti/leaf_api_ti.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_ux/leaf_api_ux.hpp"
#include "game/leaf/leaf_wm/leaf_api_wm.hpp"
#include "game/leaf/leaf_yo/leaf_api_yo.hpp"
#include "game/leaf/leaf_zj/leaf_api_zj.hpp"
#include "game/leaf/leaf_zs/leaf_api_zs.hpp"
namespace {
struct Formation_AAC {game_stl::Vector<void*> Objects;std::uint8_t Pad18[0xd0];game_stl::Vector<Move_Order_AAC> Orders;std::uint8_t Pad100[0xcc];std::uint32_t StartFrame;std::uint8_t Pad1D0[0x48];std::uint32_t MovementKind;std::uint8_t Pad21C[0x5c];};
AAC_OFF(Formation_AAC,Objects,0);AAC_OFF(Formation_AAC,Orders,0xe8);AAC_OFF(Formation_AAC,StartFrame,0x1cc);AAC_OFF(Formation_AAC,MovementKind,0x218);static_assert(sizeof(Formation_AAC)==0x278);
struct Formation_Type_AAC {std::uint8_t Pad[0x3d0];std::int32_t Stagger;std::uint8_t Pad3D4[0x130];float Radius;std::uint8_t Pad508[0x1180];std::int32_t Layer;std::uint8_t Pad168C[0xc];std::int32_t Clearance;std::int32_t Class;std::int32_t Group;std::int32_t Mode;};
AAC_OFF(Formation_Type_AAC,Stagger,0x3d0);AAC_OFF(Formation_Type_AAC,Radius,0x504);AAC_OFF(Formation_Type_AAC,Layer,0x1688);AAC_OFF(Formation_Type_AAC,Clearance,0x1698);AAC_OFF(Formation_Type_AAC,Class,0x169c);AAC_OFF(Formation_Type_AAC,Group,0x16a0);AAC_OFF(Formation_Type_AAC,Mode,0x16a4);
struct Spatial_Query_AAC {std::uint8_t Pad[0x20];std::uint32_t State;float Point[3];std::uint8_t Pad30[0x2e];std::uint16_t Flags;std::uint8_t Pad60[0x50];};
AAC_OFF(Spatial_Query_AAC,State,0x20);AAC_OFF(Spatial_Query_AAC,Point,0x24);AAC_OFF(Spatial_Query_AAC,Flags,0x5e);static_assert(sizeof(Spatial_Query_AAC)==0xb0);
struct Clearance_Query_AAC {float Start[3];float End[3];void* Object;std::int32_t Layer,Clearance;std::uint64_t Zero28;float Scale;float Weight;std::uint32_t Zero38;std::uint8_t Enabled;std::uint16_t Zero3D;std::uint8_t Mode;std::uint16_t Zero40;};
// Packed flag bytes at +3d require byte storage rather than naturally aligned word.
#pragma pack(push,1)
struct Clearance_Input_AAC {float Start[3];float End[3];void* Object;std::int32_t Layer,Clearance;std::uint64_t Zero28;float Scale,Weight;std::uint32_t Zero38;std::uint8_t Enabled;std::uint16_t Zero3D;std::uint8_t Mode;std::uint16_t Zero40;};
#pragma pack(pop)
AAC_OFF(Clearance_Input_AAC,Object,0x18);AAC_OFF(Clearance_Input_AAC,Layer,0x20);AAC_OFF(Clearance_Input_AAC,Clearance,0x24);AAC_OFF(Clearance_Input_AAC,Zero28,0x28);AAC_OFF(Clearance_Input_AAC,Scale,0x30);AAC_OFF(Clearance_Input_AAC,Weight,0x34);AAC_OFF(Clearance_Input_AAC,Zero38,0x38);AAC_OFF(Clearance_Input_AAC,Enabled,0x3c);AAC_OFF(Clearance_Input_AAC,Zero3D,0x3d);AAC_OFF(Clearance_Input_AAC,Mode,0x3f);AAC_OFF(Clearance_Input_AAC,Zero40,0x40);
void Append_Formation_Object_AAC(game_stl::Vector<void*>& v,void* object) {if(v.Last==v.End) leaf::Insert_Qword_Vector_TB(&v,v.Last,reinterpret_cast<const std::uint64_t*>(&object));else *v.Last++=object;}
void Append_Formation_Team_AAC(game_stl::Vector<void*>& v,void* object) {if(v.Last==v.End) leaf::Insert_Qword_SV(&v,v.Last,&object);else *v.Last++=object;}
void Register_Cleanup_AAC(std::uintptr_t address) {auto* list=&foundation::Singleton_Registry();void* entry=reimpl::at<void>(address);if(list->Last==list->End) foundation::Append_Singleton_Holder(entry);else *list->Last++=entry;}
float Distance_AAC(const float* a,const float* b) {float x=a[0]-b[0],y=a[1]-b[1],z=a[2]-b[2];return std::sqrt((x*x+y*y)+z*z);}
// Locomotor interface slots 70/71/72: signature from call sites 0x14043cae7, cb59, cb2e (RCX only; vtable register is scratch).
bool Locomotor_Active_AAC(void* p) {return Slot_AAC<bool(*)(void*)>(p,70)(p);}
std::uint32_t Locomotor_Kind_AAC(void* p) {return Slot_AAC<std::uint32_t(*)(void*)>(p,71)(p);}
std::uint8_t Locomotor_Spatial_AAC(void* p) {return Slot_AAC<std::uint8_t(*)(void*)>(p,72)(p);}
}
namespace leaf {
std::uint32_t Group_Movement_Formations_AAC(void* self,void* input,void* output,void* excluded,std::uint8_t stagger) {
    auto* order=static_cast<Move_Order_AAC*>(input);auto* formations=static_cast<game_stl::Vector<Formation_AAC>*>(output);
    bool special=order->Kind==3 && order->Zero28 && !Has_Mask_Bits_SD(order,2);
    game_stl::Vector<game_stl::Vector<void*>> groups{};Cluster_Collision_Objects_TI(self,&groups);std::uint32_t staggerOffset=0;
    auto tidyGroups=[&](){if(groups.First) {for(auto* p=groups.First;p!=groups.Last;++p) reimpl::original<void(*)(void*)>(0x140369d70)(p);game_stl::Free_Storage(&groups);}};
    const auto groupCount=groups.size();
    for(std::uint32_t groupIndex=0;static_cast<std::uint64_t>(groupIndex)<groupCount;++groupIndex) {
        game_stl::Vector<void*> remaining{};auto& source=groups.First[groupIndex];
        if(source.First!=source.Last) {auto size=source.size();if(size>0x1fffffffffffffffULL) Throw_Bad_Array_New_Length_Entry();remaining.First=static_cast<void**>(game_stl::Allocate_Bytes(size*8));remaining.End=remaining.First+size;remaining.Last=remaining.First;std::memmove(remaining.First,source.First,size*8);remaining.Last=remaining.End;}
        auto early=[&](std::uint32_t result){if(remaining.First) game_stl::Free_Storage(&remaining);tidyGroups();return result;};
        while(remaining.size()) {
            void* first=reimpl::original<void*(*)(void*)>(0x1404f7060)(&remaining);if(!first) return early(1);
            auto* firstLinks=static_cast<Object_Type_Link_AAC*>(first);auto* firstType=static_cast<Formation_Type_AAC*>(firstLinks->Type);if(!firstType) return early(1);
            auto clearance=firstType->Clearance;auto layer=firstType->Layer;void* locomotor=Query_AAC(first,1);if(!locomotor) return early(1);
            float speed=collision::Collision_Type_Speed(firstType,first);if(speed==0.0f) return early(1);
            float radius=Object_Target_Radius_WM(first,order);float minimum=radius<firstType->Radius?radius:firstType->Radius;if(Has_Mask_Bits_SD(order,2)) minimum=0.0f;
            float firstPosition[3];std::memcpy(firstPosition,static_cast<Object_AAC*>(first)->Position,sizeof firstPosition);
            auto* found=remaining.First;while(found!=remaining.Last && *found!=first) ++found;std::memmove(found,found+1,static_cast<std::size_t>(remaining.Last-(found+1))*8);--remaining.Last;
            float desired[3];Clamp_Position_To_Mode_PT(order,desired,first);float resolved[3]={0,0,0};
            if(!Has_Mask_Bits_SD(order,0x20)) {
                if(Locomotor_Spatial_AAC(locomotor)) {
                    Spatial_Query_AAC query;Construct_Spatial_State_KL(&query,first);query.State=1;std::memcpy(query.Point,desired,sizeof desired);query.Flags=1;
                    bool ok=Find_Ring_Position_NR(engine::modes::Land_Position_Finder(),&query,resolved);Destroy_Path_Storage_UP(&query);if(!ok) return early(0);
                } else if(!static_cast<std::uint8_t>(Find_Nearby_Region_Point_UX(&engine::modes::Collision_Grid(),desired,firstPosition,clearance,layer,30,resolved))) return early(0);
            }
            Formation_AAC formation;Construct_Path_Owner_KY(&formation);Append_Formation_Object_AAC(formation.Objects,first);formation.MovementKind=Locomotor_Kind_AAC(locomotor);
            if((resolved[0]!=desired[0] || resolved[1]!=desired[1] || resolved[2]!=desired[2]) && order->Kind==1 && !Has_Mask_Bits_SD(order,0x20)) {
                auto adjusted=Make_Move_Order_AAC(resolved,order->Flags);if(formation.Orders.Last==formation.Orders.End) Insert_Record104_SW(&formation.Orders,formation.Orders.Last,&adjusted);else {Copy_Record_64_JR(formation.Orders.Last,&adjusted);++formation.Orders.Last;}
            } else if(formation.Orders.Last==formation.Orders.End) Insert_Record104_SW(&formation.Orders,formation.Orders.Last,order);else {Copy_Record_64_JR(formation.Orders.Last,order);++formation.Orders.Last;}
            bool bypass=false,nearTarget=false;
            if(special) {
                if(static_cast<std::uint8_t>(Object_Targeting_Query_OT(first,reinterpret_cast<void*>(order->Zero28),0)) || Is_Below_Global_Threshold_RX(firstLinks->Type)) bypass=true;
                auto targetRadius=Object_Target_Radius_WM(first,order);float distance=Distance_AAC(static_cast<Object_AAC*>(first)->Position,static_cast<Object_AAC*>(reinterpret_cast<void*>(order->Zero28))->Position);
                if(!bypass) {auto extent=collision::Collision_Object_Radius(first);if(extent+(targetRadius+*engine::config::Game_Constants_Field<float,0x1548>())>distance) bypass=true;else nearTarget=targetRadius* *engine::config::Game_Constants_Field<float,0x1544>()>distance;}
            }
            if(firstType->Stagger && stagger) {auto frame=*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()+staggerOffset;auto random=reimpl::original<std::int32_t(*)(void*,std::int32_t,std::int32_t)>(0x1401ffb40)(engine::simulation::Random_State_Field<void>(),0,firstType->Stagger);formation.StartFrame=frame+static_cast<std::uint32_t>(random)-2u* *engine::simulation::Synchronizer_Field<std::uint32_t,0x20>();staggerOffset+=static_cast<std::uint32_t>(firstType->Stagger);}
            if(firstType->Mode && !bypass && !GameObject_Has_Active_Locomotion_PF(first)) {
                const auto firstMode=firstType->Mode,firstGroup=firstType->Group;game_stl::Vector<void*> teams{},accepted{};void* firstTeam=nullptr;
                if(auto* parent=static_cast<Firing_Object_AAC*>(first)->Parent) {firstTeam=Query_AAC(parent,0x16);if(firstTeam) Append_Formation_Team_AAC(teams,firstTeam);}
                bool restart=true;
                while(restart) {
                    restart=false;
                    for(auto* candidateSlot=remaining.First;candidateSlot!=remaining.Last;++candidateSlot) {
                        void* candidate=*candidateSlot;if(!candidate) continue;auto* candidateLinks=static_cast<Object_Type_Link_AAC*>(candidate);auto* candidateType=static_cast<Formation_Type_AAC*>(candidateLinks->Type);if(!candidateType) continue;
                        float candidatePosition[3];std::memcpy(candidatePosition,static_cast<Object_AAC*>(candidate)->Position,sizeof candidatePosition);
                        bool sameTeam=false;for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<teams.size();++i) if(Owner_List_Contains_Pointer(teams.First[i],candidate)) {sameTeam=true;break;}
                        void* movement_instance=foundation::Get_Movement_Class_Manager();auto** manager=&movement_instance;
                        const auto combinedLayer=leaf::Movement_Mask_Intersection_JR(*manager,layer,candidateType->Layer);const auto candidateClearance=candidateType->Clearance;const auto combinedClearance=clearance>candidateClearance?clearance:candidateClearance;
                        void* candidateLoco=Query_AAC(candidate,1);if(!candidateLoco) continue;bool active=Locomotor_Active_AAC(candidateLoco);void* candidateTeam=nullptr;
                        if(!sameTeam) {
                            if(firstTeam && *engine::config::Game_Constants_Field<std::uint8_t,0x149d>()) continue;
                            if(special && nearTarget && firstType!=candidateType) continue;
                            auto spatial=Locomotor_Spatial_AAC(candidateLoco);auto firstSpatial=Locomotor_Spatial_AAC(locomotor);if(spatial!=firstSpatial) continue;
                            auto kind=Locomotor_Kind_AAC(candidateLoco);auto firstKind=Locomotor_Kind_AAC(locomotor);if(kind!=firstKind || !candidateType->Mode) continue;
                            if(candidateType->Mode==2 && firstMode!=2) continue;if(candidateType->Mode==1 && (firstMode!=1 || candidateType->Group!=firstGroup)) continue;
                            using ClearFn=bool(*)(void*,const float*,const float*,std::int32_t,std::int32_t);
                            if(!reimpl::original<ClearFn>(0x14050ee10)(&engine::modes::Collision_Grid(),firstPosition,candidatePosition,candidateType->Layer,candidateClearance) || combinedLayer==-1 || !reimpl::original<ClearFn>(0x14050ee10)(&engine::modes::Collision_Grid(),firstPosition,resolved,combinedLayer,combinedClearance)) continue;
                            if(auto* parent=static_cast<Firing_Object_AAC*>(candidate)->Parent) candidateTeam=Query_AAC(parent,0x16);if(candidateTeam && !firstTeam) continue;
                            auto candidateSpeed=collision::Collision_Type_Speed(candidateType,candidate);if(candidateSpeed==0.0f) continue;
                            if(order->Flags&0x80) {float ratio=candidateSpeed/speed;if(speed>candidateSpeed) ratio=speed/candidateSpeed;if(ratio>*engine::config::Game_Constants_Field<float,0x1508>()) continue;}
                            auto candidateRadius=Object_Target_Radius_WM(candidate,order);auto candidateMin=candidateRadius<candidateType->Radius?candidateRadius:candidateType->Radius;if(Has_Mask_Bits_SD(order,2)) candidateMin=0;
                            if(candidateMin>radius || minimum>candidateRadius) continue;
                            if(special) {if(Is_Below_Global_Threshold_RX(candidateLinks->Type) || static_cast<std::uint8_t>(Object_Targeting_Query_OT(candidate,reinterpret_cast<void*>(order->Zero28),0))) continue;auto targetRadius=Object_Target_Radius_WM(candidate,order);auto distance=Distance_AAC(static_cast<Object_AAC*>(candidate)->Position,static_cast<Object_AAC*>(reinterpret_cast<void*>(order->Zero28))->Position);auto extent=collision::Collision_Object_Radius(candidate);if(extent+(targetRadius+*engine::config::Game_Constants_Field<float,0x1548>())>distance) continue;}
                            float closest=(0x1.fffffep+127f);const auto count=static_cast<std::uint32_t>(formation.Objects.size());
                            for(std::uint32_t i=0;i<count;++i) {auto* member=reimpl::original<Object_AAC*(*)(void*,std::uint32_t)>(0x14041b480)(&formation.Objects,i);if(member) {auto distance=Distance_AAC(member->Position,static_cast<Object_AAC*>(candidate)->Position);closest=distance<closest?distance:closest;}}
                            float limit=*engine::config::Game_Constants_Offset<float>(candidateType->Class==5 && !active?0x14a4:0x14a0);if(closest>limit) continue;
                            std::uint32_t result=0;void* pathfinder=reimpl::original<void*(*)()>(0x1403b7cb0)();bool clear=reimpl::original<bool(*)(void*,const float*,const float*,std::int32_t,std::uint32_t*)>(0x1405a4c10)(pathfinder,candidatePosition,firstPosition,candidateType->Layer,&result);
                            if(!clear) {
                                Clearance_Input_AAC query;std::memcpy(query.Start,candidatePosition,12);std::memcpy(query.End,firstPosition,12);query.Object=candidate;query.Layer=candidateType->Layer;query.Clearance=candidateClearance;query.Zero28=0;query.Scale=1;query.Weight=1.5f;query.Zero38=0;query.Enabled=1;query.Zero3D=0;query.Mode=1;query.Zero40=0;
                                struct PathResult {std::uint8_t Storage[0x90];};PathResult path;Init_Default_Record(&path);pathfinder=reimpl::original<void*(*)()>(0x1403b7cb0)();
                                if(static_cast<std::uint8_t>(Refine_Path_Clearance_YO(pathfinder,&query,&path))) {
                                    constexpr float maxDetour=1.4f; // 0x14080351c
                                    const float length=Compute_Path_Length_BU(&path);
                                    if(!(length>closest*maxDetour)) clear=true;
                                }
                                reinterpret_cast<LocomotorSubObject*>(&path)->~LocomotorSubObject();
                            }
                            if(!clear) continue;
                            if(candidateTeam) Append_Formation_Team_AAC(teams,candidateTeam);
                        }
                        Append_Formation_Object_AAC(formation.Objects,candidate);Append_Formation_Object_AAC(accepted,candidate);layer=combinedLayer;clearance=combinedClearance;std::memmove(candidateSlot,candidateSlot+1,static_cast<std::size_t>(remaining.Last-(candidateSlot+1))*8);--remaining.Last;restart=true;break;
                    }
                }
                Calculate_Formation_Extents_ZS(&formation);if(formations->Last==formations->End) Insert_Composite_State_SR(formations,formations->Last,&formation);else {Copy_Composite_State_PV(formations->Last,&formation);++formations->Last;}
                if(teams.First) game_stl::Free_Storage(&teams);if(accepted.First) game_stl::Free_Storage(&accepted);
            } else {Calculate_Formation_Extents_ZS(&formation);if(formations->Last==formations->End) Insert_Composite_State_SR(formations,formations->Last,&formation);else {Copy_Composite_State_PV(formations->Last,&formation);++formations->Last;}}
            Destroy_Formation_QK(&formation);
        }
        if(remaining.First) game_stl::Free_Storage(&remaining);
    }
    if(!(order->Flags&0x20)) {if(order->Kind==3) Arrange_Formation_Groups_ZJ(order,output,excluded);else Place_Land_Formations_ZX(order,output,excluded);}
    tidyGroups();return 1;
}
REIMPL_REPLACE(0x14043c1b0,leaf::Group_Movement_Formations_AAC);
}
AAC_OFF(Projectile_Record_AAC,Owner,0);
AAC_OFF(Clearance_Input_AAC,Start,0);
AAC_OFF(Clearance_Input_AAC,End,0xc);
#undef AAC_OFF
