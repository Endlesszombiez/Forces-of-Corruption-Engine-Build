#include "game/ai/task_force.hpp"
#include "game/datapack/dp_b/dynamic_transform_data_pack.hpp"
#include <new>
#include "game/ai/planet_callbacks.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"

#include "game/leaf/leaf_cx/leaf_api_cx.hpp"
#include "game/ai/perceptual_wrappers.hpp"
#include "game/leaf/leaf_ff/leaf_api_ff.hpp"
#include "game/saves/path_storage.hpp"
#include "game/foundation/string_case.hpp"
#include "game/leaf/leaf_gv/leaf_api_gv.hpp"
#include "game/leaf/leaf_lr/leaf_api_lr.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/ai/data_manager.hpp"
#include "game/lua/script/story_event_wrapper.hpp"
#include "game/lua/script/target_wrapper.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/modifier_reduction.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/visibility/grid.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/application/startup_settings.hpp"
#include "game/render/instance_parameters.hpp"
// Original names unknown except the RTTI class names noted below.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/ui/listbox_sort.hpp"
#include "game/leaf/leaf_xq/leaf_api_xq.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_kv/leaf_api_kv.hpp"
#include "game/leaf/leaf_mt/leaf_api_mt.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_vd/leaf_api_vd.hpp"
#include "game/leaf/leaf_vm/leaf_api_vm.hpp"
#include "game/leaf/leaf_vt/leaf_api_vt.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_xm/leaf_api_xm.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <algorithm>
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_uj/leaf_api_uj.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_um/leaf_api_um.hpp"
#include "game/leaf/leaf_si/leaf_api_si.hpp"
#include "game/leaf/leaf_sr/leaf_api_sr.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_ac/leaf_api_ac.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/ability/perceptual_evaluator.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_av/leaf_api_av.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_qr/leaf_api_qr.hpp"
#include "game/leaf/leaf_tw/leaf_api_tw.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_ki/leaf_api_ki.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"

// Unwritten stack values and padding are deliberately retained, per CODEX_READY.
#pragma warning(disable: 4700 4701)
namespace {
struct Record16_XQ { std::uint64_t Key; std::uint32_t Value; std::uint8_t Padding[4]; };
static_assert(sizeof(Record16_XQ)==16);
static_assert(offsetof(Record16_XQ, Value)==8);
struct Record_Source_XQ { std::uint8_t Pad[0x10]; std::uint64_t Key; std::uint8_t Pad18[8]; std::uint32_t Value; };
static_assert(offsetof(Record_Source_XQ, Key)==0x10);
static_assert(offsetof(Record_Source_XQ, Value)==0x20);
struct Global_Records_XQ { void* Vtable; Record16_XQ* Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(Global_Records_XQ, Data)==8);
static_assert(offsetof(Global_Records_XQ, Count)==0x10);
static_assert(offsetof(Global_Records_XQ, Capacity)==0x14);
struct Callback_Slot_XQ { void* Target; void* Callback; std::uint8_t Active; };
static_assert(sizeof(Callback_Slot_XQ)==24);
static_assert(offsetof(Callback_Slot_XQ, Callback)==8);
static_assert(offsetof(Callback_Slot_XQ, Active)==0x10);
struct Slot_Owner_XQ { std::uint8_t Pad[0x38]; game_stl::Vector<Callback_Slot_XQ> Slots; };
static_assert(offsetof(Slot_Owner_XQ, Slots)==0x38);
struct Curve_Key_XQ { std::uint8_t Value; std::uint8_t Padding[3]; float Time; };
static_assert(sizeof(Curve_Key_XQ)==8);
static_assert(offsetof(Curve_Key_XQ, Time)==4);
struct Curve_XQ { game_stl::Vector<Curve_Key_XQ> Keys; std::uint64_t Settings18, Settings20; std::uint32_t Settings28; std::uint8_t Samples[32]; };
static_assert(offsetof(Curve_XQ, Settings18)==0x18);
static_assert(offsetof(Curve_XQ, Settings20)==0x20);
static_assert(offsetof(Curve_XQ, Settings28)==0x28);
static_assert(offsetof(Curve_XQ, Samples)==0x2c);
struct List_XQ {
    std::uint8_t Pad[0x98]; std::int32_t Position, Visible;
    std::uint8_t PadA0[8]; void** Rows;
    std::uint8_t PadB0[0x10]; std::uint8_t ShowScrollbar;
    std::uint8_t PadC1[0x17]; void* Scrollbar; std::uint8_t Updating;
    std::uint8_t PadE1[0xb7]; std::int32_t Count;
};
static_assert(offsetof(List_XQ, Position)==0x98);
static_assert(offsetof(List_XQ, Visible)==0x9c);
static_assert(offsetof(List_XQ, Rows)==0xa8);
static_assert(offsetof(List_XQ, ShowScrollbar)==0xc0);
static_assert(offsetof(List_XQ, Scrollbar)==0xd8);
static_assert(offsetof(List_XQ, Updating)==0xe0);
static_assert(offsetof(List_XQ, Count)==0x198);
// Camera key frame: 0x54 bytes read by 0x140499c60 / 0x140499dd0.
struct Camera_Key_XQ {
    float Position[3], Rotation[3]; float Time, Minimum, Maximum;
    std::int32_t Frame, Mode, Target, Flags, Extra;
    float Blend, Unknown3c, Unknown40, Unknown44, Unknown48;
    std::int32_t Duration; std::uint8_t Enabled, Interpolate, Unknown52;
};
static_assert(sizeof(Camera_Key_XQ)==0x54);
static_assert(offsetof(Camera_Key_XQ, Time)==0x18);
static_assert(offsetof(Camera_Key_XQ, Frame)==0x24);
static_assert(offsetof(Camera_Key_XQ, Mode)==0x28);
static_assert(offsetof(Camera_Key_XQ, Target)==0x2c);
static_assert(offsetof(Camera_Key_XQ, Flags)==0x30);
static_assert(offsetof(Camera_Key_XQ, Extra)==0x34);
static_assert(offsetof(Camera_Key_XQ, Blend)==0x38);
static_assert(offsetof(Camera_Key_XQ, Unknown3c)==0x3c);
static_assert(offsetof(Camera_Key_XQ, Unknown40)==0x40);
static_assert(offsetof(Camera_Key_XQ, Unknown44)==0x44);
static_assert(offsetof(Camera_Key_XQ, Unknown48)==0x48);
static_assert(offsetof(Camera_Key_XQ, Duration)==0x4c);
static_assert(offsetof(Camera_Key_XQ, Enabled)==0x50);
static_assert(offsetof(Camera_Key_XQ, Interpolate)==0x51);
static_assert(offsetof(Camera_Key_XQ, Unknown52)==0x52);
struct Camera_XQ {
    std::uint8_t Pad[0x14c]; std::uint8_t ScaledValue[0x14]; void* Target;
    std::uint8_t Pad168[0x55]; std::uint8_t Active;
    std::uint8_t Pad1be[0x15a]; void* Sound;
};
static_assert(offsetof(Camera_XQ, ScaledValue)==0x14c);
static_assert(offsetof(Camera_XQ, Target)==0x160);
static_assert(offsetof(Camera_XQ, Active)==0x1bd);
static_assert(offsetof(Camera_XQ, Sound)==0x318);
struct Camera_Options_XQ { std::uint8_t Pad[0x50]; std::int32_t Target; };
static_assert(offsetof(Camera_Options_XQ, Target)==0x50);
struct Member_Callback_XQ { void* Code; std::uint32_t Adjustment; std::uint8_t Padding[4]; };
static_assert(sizeof(Member_Callback_XQ)==0x10);
static_assert(offsetof(Member_Callback_XQ, Adjustment)==8);
// AITargetLocationWrapper and LuaMemberFunctionWrapper<AITargetLocationWrapper>.
struct Lua_Wrapper_XQ {
    void* Vtable; std::uint8_t Pad08[0x18]; std::uint32_t Type; std::uint8_t Pad24[4];
    void* ReferenceVtable; std::uint64_t Member30, Member38, Member40; std::uint8_t Valid;
};
static_assert(offsetof(Lua_Wrapper_XQ, Type)==0x20);
static_assert(offsetof(Lua_Wrapper_XQ, ReferenceVtable)==0x28);
static_assert(offsetof(Lua_Wrapper_XQ, Member30)==0x30);
static_assert(offsetof(Lua_Wrapper_XQ, Member38)==0x38);
static_assert(offsetof(Lua_Wrapper_XQ, Member40)==0x40);
static_assert(offsetof(Lua_Wrapper_XQ, Valid)==0x48);
struct Lua_Callback_XQ { void* Vtable; std::uint8_t Pad08[0x20]; Member_Callback_XQ Callback; void* Owner; std::uint8_t Flag; };
static_assert(offsetof(Lua_Callback_XQ, Callback)==0x28);
static_assert(offsetof(Lua_Callback_XQ, Owner)==0x38);
static_assert(offsetof(Lua_Callback_XQ, Flag)==0x40);
}
namespace leaf {
void* Construct_Dynamic_Transform_XQ(void* self) {
    return ::new (self) DynamicTransformDataPackClass();
}
REIMPL_REPLACE(0x140564c20,leaf::Construct_Dynamic_Transform_XQ);

std::uint32_t Allocate_Callback_Slot_XQ(void* self,void* target,void* callback) {
    auto& slots=static_cast<Slot_Owner_XQ*>(self)->Slots;
    const auto count=static_cast<std::int32_t>(slots.Last-slots.First);
    for (std::int32_t i=0;i<count;++i) {
        if (!slots.First[i].Target) {
            slots.First[i].Target=target; slots.First[i].Callback=callback; slots.First[i].Active=0;
            return static_cast<std::uint32_t>(i);
        }
    }
    Callback_Slot_XQ value; value.Target=target; value.Callback=callback; value.Active=0;
    if (slots.Last==slots.End) Insert_Record24_SX(&slots,slots.Last,&value);
    else { std::memcpy(slots.Last,&value,sizeof value); ++slots.Last; }
    return static_cast<std::uint32_t>(count);
}
REIMPL_REPLACE(0x14053b810,leaf::Allocate_Callback_Slot_XQ);
void* Copy_And_Sample_Curve_XQ(void* self,void* output,void* source) {
    auto* curve=static_cast<Curve_XQ*>(self); auto* input=static_cast<Curve_XQ*>(source);
    curve->Settings18=input->Settings18; curve->Settings20=input->Settings20; curve->Settings28=input->Settings28;
    curve->Keys.Last=curve->Keys.First;
    Sample_Byte_Curve_KV(curve,curve->Samples,32);
    std::uint32_t i=0;
    if (input->Keys.Last-input->Keys.First!=0) do {
        Curve_Key_XQ key; key.Value=input->Keys.First[i].Value; key.Time=input->Keys.First[i].Time;
        if (curve->Keys.Last==curve->Keys.End) Insert_Qword_TE(curve,curve->Keys.Last,&key);
        else { std::memcpy(curve->Keys.Last,&key,sizeof key); ++curve->Keys.Last; }
        Sort_Ascending_Values_VT(curve->Keys.First,curve->Keys.Last,curve->Keys.Last-curve->Keys.First,0);
        Sample_Byte_Curve_KV(curve,curve->Samples,32);
        ++i;
    } while (static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(input->Keys.Last-input->Keys.First));
    reimpl::original<void* (*)(void*,void*)>(0x14016ee80)(output,curve);
    if (input->Keys.First) game_stl::Free_Storage(&input->Keys);
    return output;
}
REIMPL_REPLACE(0x14016f0d0,leaf::Copy_And_Sample_Curve_XQ);
void Update_List_Scrollbar_XQ(void* self,void* comparator,std::uint8_t update) {
    auto* list=static_cast<List_XQ*>(self);
    engine::ui::Listbox_Sort_Comparator()=reinterpret_cast<engine::ui::Listbox_Compare>(comparator);
    if (list->Count>0) {
        std::uint8_t unwritten;
        Sort_Element_Slots_VM(list->Rows,list->Rows+list->Count,list->Count,unwritten);
    }
    list->Position=0;
    if (update==1) Update_List_Row_Rendering_VD(self);
    if (!list->Scrollbar || !list->ShowScrollbar) return;
    // signature from call site 0x1401d1d06: rcx receiver, dl=1.
    using Enable=void (*)(void*,std::uint8_t);
    (*static_cast<Enable**>(list->Scrollbar))[10](list->Scrollbar,1);
    // signature from call sites 0x1401d1d21/26: rcx only; rdx is vtable scratch.
    using Toggle=void (*)(void*);
    (*static_cast<Toggle**>(list->Scrollbar))[list->Count>list->Visible?11:12](list->Scrollbar);
    float position=0;
    if (list->Position!=0 && list->Count!=0) {
        const auto maximum=list->Count-list->Visible;
        if (list->Position>=maximum) position=1;
        else { const float ratio=static_cast<float>(list->Position)/static_cast<float>(maximum); if (ratio>0) position=ratio<1?ratio:1; }
    }
    list->Updating=1; GUIGadgetVScrollbarClass_Set_Position_MT(list->Scrollbar,position); list->Updating=0;
}
REIMPL_REPLACE(0x1401d1c90,leaf::Update_List_Scrollbar_XQ);
bool Initialize_Attacker_Camera_XQ(void* self,void* target,void* options) {
    auto* camera=static_cast<Camera_XQ*>(self);
    Reset_Camera_Track_PU(self); camera->Target=target; Set_Attacker_Entry_Camera_XM(self);
    float scale=5;
    if (options) {
        Camera_Key_XQ rotation;
        std::memset(rotation.Position,0,0x24);
        rotation.Frame=150; rotation.Mode=2; rotation.Target=static_cast<Camera_Options_XQ*>(options)->Target;
        rotation.Flags=-1; rotation.Extra=0; rotation.Blend=0.5f; rotation.Unknown3c=0;
        rotation.Unknown40=0; rotation.Unknown44=0; rotation.Unknown48=0;
        rotation.Duration=300; rotation.Enabled=0; rotation.Interpolate=1; rotation.Unknown52=0;
        Insert_Rotation_Key(self,&rotation);
        Camera_Key_XQ key=rotation;
        key.Time=0; key.Minimum=-2000; key.Maximum=2000; key.Mode=2;
        Insert_Position_Key(self,&key);
        key=rotation; key.Time=0; key.Minimum=-2000; key.Maximum=2000;
        key.Frame=210; key.Mode=3; key.Unknown44=0.5f; key.Unknown48=0.5f; key.Duration=1000;
        Insert_Position_Key(self,&key); scale=15;
    }
    Set_Registry_Value_And_Scaled(camera->ScaledValue,scale); camera->Active=0;
    if (camera->Sound) { Update_Cinematic_Movement_Sounds(camera->Sound,0); camera->Sound=nullptr; }
    return true;
}
REIMPL_REPLACE(0x1404a5990,leaf::Initialize_Attacker_Camera_XQ);
void* Create_Target_Location_Wrapper_XQ(std::uint32_t type) {return engine::lua::New_Target_Wrapper(type);}
REIMPL_REPLACE(0x14060e240,leaf::Create_Target_Location_Wrapper_XQ);
}

namespace {
struct Effect_System_XQ { std::uint8_t Pad[0x68]; void* Effect; };
static_assert(offsetof(Effect_System_XQ, Effect)==0x68);
struct Effect_Owner_XQ { std::uint8_t Pad[0x30]; Effect_System_XQ* System; game_stl::Vector<std::uint64_t> Parameters; };
static_assert(offsetof(Effect_Owner_XQ, System)==0x30);
static_assert(offsetof(Effect_Owner_XQ, Parameters)==0x38);
struct Effect_Parameter_XQ { void* Vtable; void* Handle; std::uint32_t NameCrc; std::uint8_t Rest[0x14]; };
static_assert(offsetof(Effect_Parameter_XQ, Handle)==8);
static_assert(offsetof(Effect_Parameter_XQ, NameCrc)==0x10);
static_assert(sizeof(Effect_Parameter_XQ)==0x28);
struct Configuration_XQ { std::uint64_t Words[7]; };
static_assert(sizeof(Configuration_XQ)==0x38);
struct Config_Node_XQ { Config_Node_XQ* Left; Config_Node_XQ* Parent; Config_Node_XQ* Right; std::uint8_t Color, Nil; std::uint8_t Pad[6]; game_stl::String Name; Configuration_XQ Configuration; };
static_assert(offsetof(Config_Node_XQ, Parent)==8);
static_assert(offsetof(Config_Node_XQ, Right)==0x10);
static_assert(offsetof(Config_Node_XQ, Color)==0x18);
static_assert(offsetof(Config_Node_XQ, Nil)==0x19);
static_assert(offsetof(Config_Node_XQ, Name)==0x20);
static_assert(offsetof(Config_Node_XQ, Configuration)==0x40);
static_assert(sizeof(Config_Node_XQ)==0x78);
struct Config_Tree_XQ { Config_Node_XQ* Head; std::uint64_t Count; };
static_assert(offsetof(Config_Tree_XQ, Count)==8);
struct Config_Owner_XQ { std::uint8_t Pad[0x18]; Config_Tree_XQ Tree; };
static_assert(offsetof(Config_Owner_XQ, Tree)==0x18);
struct Config_Search_XQ { std::uint64_t Location[2]; Config_Node_XQ* Node; };
static_assert(offsetof(Config_Search_XQ, Node)==0x10);
struct Config_Value_XQ { game_stl::String Name; Configuration_XQ Configuration; };
static_assert(offsetof(Config_Value_XQ, Configuration)==0x20);
}
namespace leaf {
void* Construct_Story_Event_Wrapper_XQ(void* self) {
    return engine::lua::Construct_Story_Event_Value(self);
}
REIMPL_REPLACE(0x14073dc80,leaf::Construct_Story_Event_Wrapper_XQ);

// Native font ownership: game/text/font_manager.cpp and font_policy.cpp.
}

namespace {
// TaskForceClass: constructor 0x1405f8760; untouched +0xf0..0x107 retained.
struct Task_Force_XQ {
    void* Vtable; std::uint8_t Base[0x20]; void* ListenerVtable; std::uint64_t Listener;
    std::uint8_t Diagnostics[0x28];
    std::uint64_t Members60[9]; std::uint8_t Flag; std::uint8_t PadA9[3]; float Load;
    game_stl::List List; game_stl::Vector<std::uint64_t> Buckets; std::uint64_t Mask, BucketCount, MemberE8;
    std::uint8_t UntouchedF0[0x18]; std::uint64_t Members108[3];
};
static_assert(offsetof(Task_Force_XQ, ListenerVtable)==0x28);
static_assert(offsetof(Task_Force_XQ, Listener)==0x30);
static_assert(offsetof(Task_Force_XQ, Diagnostics)==0x38);
static_assert(offsetof(Task_Force_XQ, Members60)==0x60);
static_assert(offsetof(Task_Force_XQ, Flag)==0xa8);
static_assert(offsetof(Task_Force_XQ, Load)==0xac);
static_assert(offsetof(Task_Force_XQ, List)==0xb0);
static_assert(offsetof(Task_Force_XQ, Buckets)==0xc0);
static_assert(offsetof(Task_Force_XQ, Mask)==0xd8);
static_assert(offsetof(Task_Force_XQ, BucketCount)==0xe0);
static_assert(offsetof(Task_Force_XQ, MemberE8)==0xe8);
static_assert(offsetof(Task_Force_XQ, Members108)==0x108);
}
namespace leaf {
void* Construct_Task_Force_XQ(void* self) {
    auto* task=static_cast<Task_Force_XQ*>(self);
    Construct_Lua_User_WI(self,0,1);
    task->Listener=0;
    Construct_AIDiagnostics_Object21(task->Diagnostics);
    engine::ai::Install_Task_Force_Tables(task);
    task->Members60[0]=0;
    for (int i=1;i<9;++i) task->Members60[i]=0;
    task->Flag=0; task->Load=0; task->List.Head=nullptr; task->List.Size=0;
    auto* head=static_cast<game_stl::ListNode*>(reimpl::call<void*>(0x140769c58,std::size_t{0x20}));
    head->Next=head; head->Prev=head; task->List.Head=head;
    task->Buckets.First=nullptr; task->Buckets.Last=nullptr; task->Buckets.End=nullptr;
    task->Mask=7; task->BucketCount=8; task->Load=1;
    Assign_Qword_Storage_KO(&task->Buckets,16,reinterpret_cast<std::uint64_t>(head));
    task->MemberE8=0;
    for (auto& member:task->Members108) member=0;
    struct Binding { std::uintptr_t Code;const char* Name; };
    static constexpr Binding bindings[]={
        {0x1405fcfe0,"Get_Type_Of_Unit"}, // Get_Type_Of_Unit
        {0x140254a28,"Add_Force"}, // Add_Force
        {0x140254a4c,"Form_Units"}, // Form_Units
        {0x1405f9640,"Move_To"}, // Move_To
        {0x140254a34,"Produce_Force"}, // Produce_Force
        {0x1405fd970,"Get_Force_Count"}, // Get_Force_Count
        {0x1405f964c,"Set_As_Goal_System_Removable"}, // Set_As_Goal_System_Removable
        {0x1405fdb00,"Release_Forces"}, // Release_Forces
        {0x1405f9658,"Withdraw_Units"}, // Withdraw_Units
        {0x1405ff2d0,"Release_Unit"}, // Release_Unit
        {0x1405f9664,"Collect_All_Free_Units"}, // Collect_All_Free_Units
        {0x1405f9670,"Block_Goal_Proposal"}, // Block_Goal_Proposal
        {0x1405f967c,"Unblock_Goal_Proposal"}, // Unblock_Goal_Proposal
        {0x1405f9688,"Get_Stage"}, // Get_Stage
        {0x1405fa090,"Are_All_Units_On_Free_Store"}, // Are_All_Units_On_Free_Store
        {0x1405f9694,"Set_Plan_Result"}, // Set_Plan_Result
        {0x1405f9598,"Set_Targeting_Priorities"}, // Set_Targeting_Priorities
        {0x1405f95a4,"Set_Targeting_Stickiness_Time_Threshold"}, // Set_Targeting_Stickiness_Time_Threshold
        {0x1405f95b0,"Is_Valid"}, // Is_Valid
        {0x1405f95bc,"Add_Opportunity_Fire_Event_Subscription"}, // Add_Opportunity_Fire_Event_Subscription
        {0x1405f95c8,"Remove_Opportunity_Fire_Event_Subscription"}, // Remove_Opportunity_Fire_Event_Subscription
        {0x1405f95d4,"Clear_Opportunity_Fire_Event_Subscriptions"}, // Clear_Opportunity_Fire_Event_Subscriptions
        {0x1405f95e0,"Get_AI_Power_Vs_Unit"}, // Get_AI_Power_Vs_Unit
        {0x1405f95ec,"Activate_Ability"}, // Activate_Ability
        {0x1405f95f8,"Set_Single_Ability_Autofire"}, // Set_Single_Ability_Autofire
        {0x1405f9604,"Set_All_Abilities_Autofire"}, // Set_All_Abilities_Autofire
        {0x1405f9610,"Get_Unit_Table"}, // Get_Unit_Table
        {0x1405f961c,"Get_Self_Threat_Max"}, // Get_Self_Threat_Max
        {0x1405f9628,"Get_Self_Threat_Sum"}, // Get_Self_Threat_Sum
        {0x1405f9634,"Test_Target_Contrast"}, // Test_Target_Contrast
        {0x1405fc440,"Garrison"}, // Garrison
        {0x1405fbcb0,"Can_Garrison"}, // Can_Garrison
        {0x1405fd3e0,"Leave_Garrison"}, // Leave_Garrison
        {0x1405fca20,"Get_Goal_Type_Name"}, // Get_Goal_Type_Name
    };
    for(const auto& binding:bindings)engine::ai::Bind_Task_Force_Member(task,binding.Name,binding.Code);
    return self;
}
REIMPL_REPLACE(0x1405f8760,leaf::Construct_Task_Force_XQ);
}

namespace {
// VisiblePerceptualEvaluatorClass<PlanetPerceptualEvaluatorClass>, RTTI.
struct Planet_Evaluator_XQ {
    void* Vtable; std::uint8_t Pad08[0x10]; void* ListenerVtable;
    std::uint8_t Pad20[0x68]; Member_Callback_XQ Callback;
    std::uint32_t Index, Reserved; void* Head; std::uint64_t Count;
};
static_assert(offsetof(Planet_Evaluator_XQ, ListenerVtable)==0x18);
static_assert(offsetof(Planet_Evaluator_XQ, Callback)==0x88);
static_assert(offsetof(Planet_Evaluator_XQ, Index)==0x98);
static_assert(offsetof(Planet_Evaluator_XQ, Reserved)==0x9c);
static_assert(offsetof(Planet_Evaluator_XQ, Head)==0xa0);
static_assert(offsetof(Planet_Evaluator_XQ, Count)==0xa8);
static_assert(sizeof(Planet_Evaluator_XQ)==0xb0);
struct Evaluator_Tree_Node_XQ { void* Left; void* Parent; void* Right; std::uint16_t Flags; std::uint8_t Pad[0x66]; };
static_assert(offsetof(Evaluator_Tree_Node_XQ, Parent)==8);
static_assert(offsetof(Evaluator_Tree_Node_XQ, Right)==0x10);
static_assert(offsetof(Evaluator_Tree_Node_XQ, Flags)==0x18);
static_assert(sizeof(Evaluator_Tree_Node_XQ)==0x80);
struct Link28_XQ { std::uint8_t Pad[0x28]; Link28_XQ* Next; };
static_assert(offsetof(Link28_XQ, Next)==0x28);
struct Planet_Type_XQ { std::uint8_t Pad[0xf8]; game_stl::String Name; };
static_assert(offsetof(Planet_Type_XQ, Name)==0xf8);
struct Planet_XQ { std::uint8_t Pad[0x298]; Planet_Type_XQ* Type; };
static_assert(offsetof(Planet_XQ, Type)==0x298);
struct Evaluator_Owner_XQ { std::uint8_t Pad[0x98]; Planet_XQ* Planet; Link28_XQ* Context; void* First; void* Second; void* Last; };
static_assert(offsetof(Evaluator_Owner_XQ, Planet)==0x98);
static_assert(offsetof(Evaluator_Owner_XQ, Context)==0xa0);
static_assert(offsetof(Evaluator_Owner_XQ, First)==0xa8);
static_assert(offsetof(Evaluator_Owner_XQ, Second)==0xb0);
static_assert(offsetof(Evaluator_Owner_XQ, Last)==0xb8);
struct Count10_XQ { std::uint8_t Pad[0x10]; std::uint64_t Count; };
static_assert(offsetof(Count10_XQ, Count)==0x10);
struct Player_Kind_XQ { std::uint8_t Pad[0x478]; std::uint32_t Kind; };
static_assert(offsetof(Player_Kind_XQ, Kind)==0x478);
struct Cached_Owner_XQ { std::uint32_t Unknown; std::uint32_t Index; };
static_assert(offsetof(Cached_Owner_XQ, Index)==4);
}
namespace leaf {
bool Initialize_Planet_Evaluators_XQ(void* self) {
    auto* owner=static_cast<Evaluator_Owner_XQ*>(self);
    engine::ai::Initialize_Game_Object_Evaluator(self);
    struct Binding { std::uintptr_t Key, Code; std::uint32_t Kind, Mask, Index; };
    static constexpr Binding bindings[]={
        {0x140a43c88,0x14065f000,0,0x400,0x0},
        {0x140a43c8c,0x14065ea30,2,0x0,0x0},
        {0x140a43c90,0x14065c1a0,2,0x0,0x0},
        {0x140a43c98,0x14065e840,0,0x200,0xf},
        {0x140a43c94,0x14065bd10,2,0x0,0xf},
        {0x140a43cbc,0x14065cb60,0,0x8,0xf},
        {0x140a43cb8,0x14065c8e0,0,0x8,0xf},
        {0x140a43cc0,0x14065d240,0,0x8,0xf},
        {0x140a43cc4,0x14065aec0,2,0x0,0xf},
        {0x140a43cc8,0x14065b450,2,0x0,0xf},
        {0x140a43d10,0x14065d6e0,0,0x8,0xf},
        {0x140a43c9c,0x14065c160,2,0x0,0xf},
        {0x140a43ca0,0x14065c120,2,0x0,0xf},
        {0x140a43ca4,0x14065c040,2,0x0,0xf},
        {0x140a43ca8,0x14065bf70,2,0x0,0xf},
        {0x140a43ccc,0x14065f200,2,0x0,0xffffffff},
        {0x140a43cd0,0x14065ae20,0,0x8,0xf},
        {0x140a43d60,0x14065b920,2,0x0,0x0},
        {0x140a43d68,0x14065ba10,2,0x0,0x0},
        {0x140a43d70,0x14065b800,2,0x0,0x0},
        {0x140a43d74,0x14065d740,2,0x0,0x0},
        {0x140a43d78,0x14065e800,0,0x80,0xd},
        {0x140a43da4,0x14065bbd0,1,0x0,0x0},
        {0x140a43da8,0x14065bb30,1,0x0,0x0},
        {0x140a43db0,0x14065f350,1,0x0,0x0},
        {0x140a43db8,0x14065f3b0,0,0x200,0xd},
        {0x140a43dc8,0x14065cd80,0,0x8,0x11},
        {0x140a43dcc,0x14065b000,1,0x0,0x11},
        {0x140a43dc4,0x14065e980,0,0x1,0x0},
        {0x140a43dd4,0x14065d830,1,0x0,0x5},
        {0x140a43dd8,0x14065e090,0,0x1,0x0},
        {0x140a43dfc,0x14065c820,1,0x0,0x0},
        {0x140a43e00,0x14065c420,1,0x0,0x0},
        {0x140a43cb4,0x14065e540,1,0x0,0x0},
        {0x140a43cb0,0x14065e490,1,0x0,0x0},
        {0x140a43cac,0x14065e3e0,1,0x0,0x0},
        {0x140a43e74,0x14065f1b0,0,0x1,0x0},
        {0x140a43e78,0x14065f160,0,0x1,0x0},
        {0x140a43e7c,0x14065f0c0,0,0x1,0x0},
        {0x140a43e88,0x14065eab0,1,0x0,0x0},
        {0x140a43e8c,0x14065c220,1,0x0,0x0},
        {0x140a43e90,0x14065e4f0,1,0x0,0x0},
        {0x140a43e94,0x14065e440,1,0x0,0x0},
        {0x140a43e9c,0x14065e900,0,0x200,0x0},
        {0x140a43ea0,0x14065e5a0,0,0x200,0x0},
        {0x140a43ec0,0x14065eb10,1,0x0,0x0},
        {0x140a43ec8,0x14065bc70,1,0x0,0x0},
        {0x140a43ed8,0x14065e320,1,0x0,0x0},
        {0x140a43edc,0x14065e9f0,1,0x0,0x0},
        {0x140a43f68,0x14065c4e0,1,0x0,0xffffffff},
        {0x140a43ef8,0x14065ebd0,1,0x0,0x2},
        {0x140a43f98,0x14065e010,1,0x0,0x3},
        {0x140a43f9c,0x14065e050,1,0x0,0x2},
        {0x140a43fa0,0x14065df70,1,0x0,0x4},
        {0x140a43fa4,0x14065c280,1,0x0,0x5},
        {0x140a43fa8,0x14065e5e0,1,0x0,0x6},
        {0x140a43fac,0x14065b7d0,1,0x0,0xffffffff},
        {0x140a43fc0,0x14065f110,1,0x0,0x0},
        {0x140a43fc4,0x14065e290,1,0x0,0x0},
    };
    for (const auto& binding:bindings) {
        const auto token = engine::ai::Perception_Token_Slot(binding.Key);
        if (token == -1) continue; // Not defined by this title.
        void* evaluator=engine::ai::New_Planet_Callback_Evaluator(binding.Kind,binding.Code,static_cast<std::int32_t>(binding.Index),self,binding.Mask);
        Insert_Evaluator_Record_QR(self,static_cast<std::uint32_t>(token),evaluator);
    }
    owner->First=Create_Planet_Friendly_Force_Evaluator_CX(owner->Context);
    // signature from call site 0x140660e4b: rcx=receiver, rdx=planet,
    // r8=receiver, all three defined after the previous direct call.
    using SetPlanet=void (*)(void*,void*,void*);
    if (owner->Planet) (*static_cast<SetPlanet**>(owner->First))[9](owner->First,owner->Planet,owner->First);
    Insert_Evaluator_Record_QR(self,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c78>(),owner->First);
    owner->Second=Create_Planet_Enemy_Force_Evaluator_CX(owner->Context);
    // signature from call site 0x140660e8b: same defined rcx,rdx,r8.
    if (owner->Planet) (*static_cast<SetPlanet**>(owner->Second))[9](owner->Second,owner->Planet,owner->Second);
    Insert_Evaluator_Record_QR(self,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c7c>(),owner->Second);
    if (!owner->Planet) {
        Insert_Evaluator_Record_QR(self,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43e48>(),Allocate_E8_Object_And_Init());
    } else {
        void* context=owner->Context->Next->Next->Next;
        if (static_cast<Count10_XQ*>(Guarded_Indexed_Record_QE(context))->Count) {
            void* value=Find_Context_Name_Map_KZ(&owner->Planet->Type->Name,context);
            void* name=Guarded_Indexed_Record_QE(context);
            Insert_Evaluator_Record_QR(self,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43e48>(),Create_Hint_Evaluator_TW(name,value));
        }
    }
    void* last;
    if (owner->Planet) {
        auto* cached=static_cast<Cached_Owner_XQ*>(Get_Cached_Owner_Value_KR(owner->Planet));
        auto* player=static_cast<Player_Kind_XQ*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),cached->Index));
        last=leaf::Create_Root_Lookup_By_Index_CX(static_cast<std::int32_t>(player->Kind));
    } else last=engine::ai::New_Root_Lookup_Evaluator();
    owner->Last=last;
    return Insert_Evaluator_Record_QR(self,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43e0c>(),last);
}
REIMPL_REPLACE(0x14065f7b0,leaf::Initialize_Planet_Evaluators_XQ);
}

namespace {
struct Visibility_Mode_XQ { void* Vtable; std::uint8_t Pad08[0xc]; float Scale; std::uint8_t Pad18[0x178]; std::int32_t Count; std::uint8_t Pad194[4]; void** Renderers; };
static_assert(offsetof(Visibility_Mode_XQ, Scale)==0x14);
static_assert(offsetof(Visibility_Mode_XQ, Count)==0x190);
static_assert(offsetof(Visibility_Mode_XQ, Renderers)==0x198);
struct Radius_Type_XQ { std::uint8_t Pad[0x1d6c]; float Radius, Scale; };
static_assert(offsetof(Radius_Type_XQ, Radius)==0x1d6c);
static_assert(offsetof(Radius_Type_XQ, Scale)==0x1d70);
struct Radius_Object_XQ { std::uint8_t Pad[0x58]; std::uint32_t Owner; std::uint8_t Pad5c[0x1c]; float Position[3]; std::uint8_t Pad84[0x214]; Radius_Type_XQ* Type; void* Model; };
static_assert(offsetof(Radius_Object_XQ, Owner)==0x58);
static_assert(offsetof(Radius_Object_XQ, Position)==0x78);
static_assert(offsetof(Radius_Object_XQ, Type)==0x298);
static_assert(offsetof(Radius_Object_XQ, Model)==0x2a0);
struct Radius_Query_XQ { float Position[3]; float Width, Height; std::uint8_t Tail[4]; };
static_assert(offsetof(Radius_Query_XQ, Width)==0xc);
static_assert(offsetof(Radius_Query_XQ, Height)==0x10);
static_assert(sizeof(Radius_Query_XQ)==0x18);
struct Float_Tree_XQ { std::uint8_t Data[0x20]; };
struct Float_Settings_XQ { Float_Tree_XQ Trees[11]; };
static_assert(sizeof(Float_Settings_XQ)==0x160);
struct Player_Modifiers_XQ { std::uint8_t Pad[0x1f8]; Float_Tree_XQ Modifiers; };
static_assert(offsetof(Player_Modifiers_XQ, Modifiers)==0x1f8);
struct Mode_Record_XQ { std::uint8_t Pad[0x18]; void* Value; };
static_assert(offsetof(Mode_Record_XQ, Value)==0x18);
struct Local_Player_XQ { std::uint32_t Unknown, Space, Land; };
static_assert(offsetof(Local_Player_XQ, Space)==4);
static_assert(offsetof(Local_Player_XQ, Land)==8);
}
namespace leaf {
void Update_Object_Visibility_Radius_XQ(void* self,std::int32_t player,void* object,std::uintptr_t arg,std::uint8_t force) {
    if (!object) return;
    // signature from call site 0x14035d1e5: entry rcx,edx,r8,r9 all
    // still defined; later slot 72 calls define only rcx.
    using InitialEligible=bool (*)(void*,std::int32_t,void*,std::uintptr_t);
    if (!(*static_cast<InitialEligible**>(self))[72](self,player,object,arg)) return;
    using Eligible=bool (*)(void*); using Mode=std::int32_t (*)(void*);
    auto getMode=[self] { return (*static_cast<Mode**>(self))[28](self); };
    auto* mode=static_cast<Visibility_Mode_XQ*>(self); auto* target=static_cast<Radius_Object_XQ*>(object);
    float position[3]; float radius=10,scaled=10,scale=1;
    if (!force && Relate_Flag_Owner_Pair_Entry(object,static_cast<std::uintptr_t>(static_cast<std::int64_t>(player)),0)!=1) {
        if (target->Model) {
            Radius_Query_XQ query;
            // signature from call site 0x14035d253: rcx model, rdx output.
            using Bounds=void (*)(void*,Radius_Query_XQ*);
            (*static_cast<Bounds**>(target->Model))[11](target->Model,&query);
            for (int i=0;i<3;++i) position[i]=query.Position[i]+target->Position[i];
            radius=query.Width>query.Height?query.Width:query.Height; scaled=radius;
        }
    } else {
        float base=0;
        if (getMode()==1) base=Scale_By_Lookup_Or_One(target->Type,reinterpret_cast<std::uint64_t>(target));
        else if (getMode()==2) base=target->Type->Radius;
        // signature from call site 0x14035d2fc: rcx mode, edx owner; rax pointer.
        using Player=void* (*)(void*,std::uint32_t);
        void* owner=(*static_cast<Player**>(self))[68](self,target->Owner);
        if (owner) {
            base=base*(engine::modifiers::Sum_Extremes(&static_cast<Player_Modifiers_XQ*>(owner)->Modifiers)+1);
        }
        engine::modifiers::SettingsOwner settings;
        if (Merge_Object_Parameters_MC(target,&settings.Value)) {
            base=base*(engine::modifiers::Sum_Maxima(&settings.Value.Trees[7])+1);
        }
        if (!(10>base)) radius=base;
        std::memcpy(position,target->Position,sizeof position);
        scaled=radius*target->Type->Scale;
    }
    // signature from call site 0x14035d3e7: rcx only.
    if (!(*static_cast<Eligible**>(self))[72](self)) return;
    auto* record=static_cast<Mode_Record_XQ*>(leaf_c::Item_After_Match(engine::modes::Manager_Field<leaf_c::PointerArrayOwner,0x0>(),self));
    if (record) {
        Local_Player_XQ* local=nullptr;
        if (getMode()==1) local=static_cast<Local_Player_XQ*>(Get_Head_If_Count_Entry(record->Value));
        else if (getMode()==2) local=static_cast<Local_Player_XQ*>(Get_Item_470_If_Count_Positive_Entry(record->Value));
        if (local && ((player==static_cast<std::int32_t>(local->Land) && getMode()==1) || (player==static_cast<std::int32_t>(local->Space) && getMode()==2))) scale=mode->Scale;
    }
    if (mode->Renderers && player>=0 && player<mode->Count && mode->Renderers[player]) {
        engine::visibility::Call_Ordered_Float_Pair(mode->Renderers[player],position,scale*radius,scale*scaled,arg);
    }
}
REIMPL_REPLACE(0x14035d1b0,leaf::Update_Object_Visibility_Radius_XQ);
}

namespace {
struct Script_Line_XQ { game_stl::String Text; std::int32_t Indent; std::uint8_t Padding[4]; };
static_assert(sizeof(Script_Line_XQ)==0x28);
static_assert(offsetof(Script_Line_XQ, Indent)==0x20);
struct Script_Plan_XQ { std::uint8_t Pad[0xf0]; void* Script; };
static_assert(offsetof(Script_Plan_XQ, Script)==0xf0);
struct Script_Source_XQ { void* Vtable; Script_Plan_XQ* Plan; game_stl::Vector<Script_Line_XQ> Lines; };
static_assert(offsetof(Script_Source_XQ, Plan)==8);
static_assert(offsetof(Script_Source_XQ, Lines)==0x10);
}
namespace leaf {
void Load_Lua_Source_Lines_XQ(void* self) {
    auto* source=static_cast<Script_Source_XQ*>(self); auto& lines=source->Lines;
    reimpl::original<void (*)(void*,void*,void*)>(0x14032f9f0)(lines.First,lines.Last,&lines);
    lines.Last=lines.First;
    game_stl::String suffix; suffix.Size=4; suffix.Capacity=15;
    const std::uint64_t suffixBytes=0x61756c2e; std::memcpy(suffix.Buffer,&suffixBytes,8);
    const void* name=reimpl::original<const void* (*)(void*)>(0x1405f6fa0)(source->Plan->Script);
    game_stl::String path;
    Prepend_And_Move_Text_TZ(&path,name,&suffix); game_stl::Tidy(&suffix);
    const char* pathText=path.c_str();
    auto* manager=engine::ai::Get_Data_Manager();
    auto* resolved=static_cast<game_stl::String*>(Find_List_Text_TX(manager,pathText,1));
    {
        FileClass file;
        if (file.FileClass::Open_Name(resolved->c_str(),0,false,false)) {
            Script_Line_XQ blank;
            std::memset(blank.Text.Buffer,0,8); blank.Text.Size=0; blank.Text.Capacity=15; blank.Indent=0;
            if (lines.Last==lines.End) Insert_Moved_Named_Int_SR(&lines,lines.Last,&blank);
            else {
                std::memcpy(&lines.Last->Text,&blank.Text,sizeof blank.Text); lines.Last->Indent=blank.Indent;
                game_stl::Construct_Empty(&blank.Text); ++lines.Last;
            }
            game_stl::Tidy(&blank.Text);
            game_stl::String text; game_stl::Construct_Empty(&text);
            while (file.FileClass::Read_Line(*reinterpret_cast<std::string*>(&text))) {
                std::int32_t indent=0;
                const char* scan=text.c_str();
                while (*scan==' ' || *scan=='\t') { indent+=*scan==' '?1:2; ++scan; }
                auto* trimmed=static_cast<game_stl::String*>(Trim_Text_TLS_UT(text.c_str()));
                if (&text!=trimmed) Assign_String_TA(&text,trimmed->c_str(),trimmed->Size);
                Script_Line_XQ line; Copy_String_Construct(&line.Text,&text); line.Indent=indent;
                if (lines.Last==lines.End) Insert_Name_Int_SI(&lines,lines.Last,&line);
                else { Copy_String_Construct(&lines.Last->Text,&line.Text); lines.Last->Indent=line.Indent; ++lines.Last; }
                game_stl::Tidy(&line.Text);
            }
            file.FileClass::Close(); game_stl::Tidy(&text);
        }
    }
    game_stl::Tidy(&path);
}
REIMPL_REPLACE(0x1405fb880,leaf::Load_Lua_Source_Lines_XQ);
}

namespace {
// Environment record, stride 0x198, fields written at 0x140273942..a8c.
struct Environment_XQ {
    game_stl::String Names[3]; float Scale[3], Offset[3], Ambient[3], Lights[3][3];
    std::uint8_t RemainingA8[0xf0];
};
static_assert(offsetof(Environment_XQ, Scale)==0x60);
static_assert(offsetof(Environment_XQ, Offset)==0x6c);
static_assert(offsetof(Environment_XQ, Ambient)==0x78);
static_assert(offsetof(Environment_XQ, Lights)==0x84);
static_assert(sizeof(Environment_XQ)==0x198);
#pragma pack(push,4)
struct Environment_Array_XQ { void* Vtable; Environment_XQ* Data; std::int32_t Count; std::uint32_t Capacity; std::int32_t Current; };
static_assert(offsetof(Environment_Array_XQ, Data)==8);
static_assert(offsetof(Environment_Array_XQ, Count)==0x10);
static_assert(offsetof(Environment_Array_XQ, Capacity)==0x14);
static_assert(offsetof(Environment_Array_XQ, Current)==0x18);
#pragma pack(pop)
struct Environment_Owner_XQ { std::uint8_t Pad[0x88]; Environment_Array_XQ Array; std::uint32_t State; };
static_assert(offsetof(Environment_Owner_XQ, Array)==0x88);
static_assert(offsetof(Environment_Owner_XQ, State)==0xa4);
}
namespace leaf {
std::uint32_t Load_Environment_Lighting_XQ(void* self,void* reader) {
    auto* owner=static_cast<Environment_Owner_XQ*>(self); auto* stream=static_cast<ChunkReaderClass*>(reader);
    // rsp+0xa0 .. next local: 0x1a0 bytes; constructor writes through +0x197.
    struct Environment_Frame_XQ { Environment_XQ Value; std::uint8_t Tail[8]; } local;
    Construct_Environment_QJ(&local.Value); Reset_Environment_Array_UM(&owner->Array);
    std::uint8_t success=1; std::int32_t current=0;
    float colors[5][3]; float ambient[3],pitch[3],yaw[3];
    while (stream->Open_Chunk()) {
        const auto kind=stream->Cur_Chunk_Id();
        if (kind==0) {
            while (stream->Open_Micro_Chunk()) {
                const auto id=stream->Cur_Micro_Chunk_Id();
                if (id<5) {
                    success&=static_cast<std::uint8_t>(stream->Read(&colors[id][0],4,nullptr));
                    success&=static_cast<std::uint8_t>(stream->Read(&colors[id][1],4,nullptr));
                    success&=static_cast<std::uint8_t>(stream->Read(&colors[id][2],4,nullptr));
                }
                stream->Close_Micro_Chunk();
            }
            auto& array=owner->Array;
            const auto capacity=static_cast<std::int32_t>(array.Capacity<<1)>>1;
            if (array.Count>=capacity) Resize_Environment_Vector_UJ(&array,static_cast<std::uint32_t>(capacity+std::max(capacity/10,10)),0,1);
            const auto index=array.Count++; Assign_Configuration_Record_UB(array.Data+index,&local.Value);
            current=array.Count-1;
            auto getRecord=[&]() { return array.Data+(current<0?array.Current:current); };
            std::memcpy(getRecord()->Lights[0],colors[0],12);
            std::memcpy(getRecord()->Lights[1],colors[1],12);
            std::memcpy(getRecord()->Lights[2],colors[2],12);
            std::memcpy(getRecord()->Scale,colors[3],12);
            std::memcpy(getRecord()->Offset,colors[4],12);
        } else if (kind==1) {
            // Jump table 0x140273ae0 maps IDs 5..13 to ambient, yaw, pitch.
            while (stream->Open_Micro_Chunk()) {
                const auto id=stream->Cur_Micro_Chunk_Id();
                if (id>=5 && id<=7) stream->Read(&ambient[id-5],4,nullptr);
                else if (id>=8 && id<=10) stream->Read(&yaw[id-8],4,nullptr);
                else if (id>=11 && id<=13) stream->Read(&pitch[id-11],4,nullptr);
                stream->Close_Micro_Chunk();
            }
            auto& array=owner->Array;
            auto getRecord=[&]() { return array.Data+(current<0?array.Current:current); };
            getRecord()->Ambient[0]=ambient[0]; getRecord()->Ambient[1]=ambient[1]; getRecord()->Ambient[2]=ambient[2];
            Set_Light_Direction_Angles_BW(self,0,yaw[0],pitch[0],current);
            Set_Light_Direction_Angles_BW(self,1,yaw[1],pitch[1],current);
            Set_Light_Direction_Angles_BW(self,2,yaw[2],pitch[2],current);
        } else if (kind==2 || kind==4) {
            if (kind==4) success&=static_cast<std::uint8_t>(Load_Scene_Environments_US(self,reader));
            success&=Read_Flagged_Block_GV(self,reader);
        } else if (kind==8) {
            while (stream->Open_Micro_Chunk()) {
                const auto id=stream->Cur_Micro_Chunk_Id();
                if (id==0x25) stream->Read(&owner->Array.Current,4,nullptr);
                else if (id==0x2a) stream->Read(&owner->State,4,nullptr);
                stream->Close_Micro_Chunk();
            }
        }
        stream->Close_Chunk();
    }
    Delete_Five_String_Records_LR(&local.Value,0);
    return success;
}
REIMPL_REPLACE(0x1402734c0,leaf::Load_Environment_Lighting_XQ);
}

#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_ud/leaf_api_ud.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/core/debug.hpp"
#include <Windows.h>
namespace {
// Save metadata record: stores 0x1400543de..45a, stride at 0x1400543cb.
struct Save_Record_XQ {
    std::int32_t Index; std::uint8_t Padding[4];
    game_stl::WString Display; game_stl::String Basename; SYSTEMTIME Date;
    std::int32_t Metadata[5]; std::uint8_t Flag; std::uint8_t Tail[3];
};
static_assert(sizeof(Save_Record_XQ)==0x70);
static_assert(offsetof(Save_Record_XQ,Index)==0);
static_assert(offsetof(Save_Record_XQ,Display)==8);
static_assert(offsetof(Save_Record_XQ,Basename)==0x28);
static_assert(offsetof(Save_Record_XQ,Date)==0x48);
static_assert(offsetof(Save_Record_XQ,Metadata)==0x58);
static_assert(offsetof(Save_Record_XQ,Flag)==0x6c);
struct Save_Vector_XQ { void* Vtable; Save_Record_XQ* Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(Save_Vector_XQ,Data)==8);
static_assert(offsetof(Save_Vector_XQ,Count)==0x10);
static_assert(offsetof(Save_Vector_XQ,Capacity)==0x14);
}
namespace leaf {
void Enumerate_Save_Metadata_XQ(void* self) {
    auto* records=static_cast<Save_Vector_XQ*>(self);
    if (records->Data) {
        if ((records->Capacity&0x80000000)==0) Destroy_Record70_Vector(records->Data,3);
        else {
            auto heap=(*reimpl::at<HANDLE (*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
            (*reimpl::at<BOOL (*)(HANDLE,DWORD,LPVOID)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,records->Data);
        }
        records->Capacity&=0x80000000; records->Data=nullptr; records->Count=0;
    }
    game_stl::String temporary;
    Build_User_Data_Path_UA(&temporary,engine::saves::Recordings_Name);
    leaf_ff::Assign_Recordings_Directory_Entry(temporary.c_str());
    game_stl::Tidy(&temporary);
    auto* directory=engine::saves::Path_Text(engine::saves::Path_Kind::Directory);
    Build_User_Data_Path_UA(&temporary,engine::saves::Path_Text(engine::saves::Path_Kind::Component)->c_str());
    Move_Assign_String_KX_Entry(directory,&temporary); game_stl::Tidy(&temporary);
    Create_User_Data_Directory_UU();
    game_stl::String extension; std::memset(extension.Buffer,0,8); extension.Size=0; extension.Capacity=15;
    const char* extensionText=*engine::application::Startup_Field<const char* >(&engine::application::Startup().Save_Extension);
    Assign_String_TA(&extension,extensionText,std::strlen(extensionText));
    game_stl::String pattern; const std::uint64_t patternBytes=0x2e73255c;
    std::memcpy(pattern.Buffer,&patternBytes,8); pattern.Size=4; pattern.Capacity=15;
    Prepend_And_Move_Text_TZ(&temporary,directory,&pattern);
    game_stl::String format;
    Concatenate_Moved_Strings_SV(&format,reinterpret_cast<std::uintptr_t>(self)&0xff,&temporary,&extension);
    char search[280];
    Format_Narrow_Unbounded_Flagged_IY(search,format.c_str(),engine::saves::Enumeration_Wildcard);
    game_stl::Tidy(&format); game_stl::Tidy(&temporary); game_stl::Tidy(&pattern); game_stl::Tidy(&extension);
    WIN32_FIND_DATAA found;
    HANDLE handle=(*reimpl::at<HANDLE (*)(LPCSTR,LPWIN32_FIND_DATAA)>(reimpl::Import::KERNEL32_FindFirstFileA))(search,&found);
    if (handle==INVALID_HANDLE_VALUE) return;
    std::int32_t index=0;
    do {
        const char* filename=found.cFileName;
        if (found.dwFileAttributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT)) continue;
        // A named save can contain the extension itself. Only the final
        // suffix belongs to the file format, even for case variants.
        const auto filenameLength=std::strlen(filename);
        const auto suffixLength=std::strlen(extensionText)+1;
        if (filenameLength<=suffixLength || filename[filenameLength-suffixLength]!='.' ||
            _stricmp(filename+filenameLength-suffixLength+1,extensionText)!=0) continue;
        const auto oldLength=directory->Size;
        if (oldLength==0x7fffffffffffffff) leaf::Throw_Vector_Too_Long_RW();
        const auto length=oldLength+1;
        game_stl::String fullPath; std::memset(fullPath.Buffer,0,8); fullPath.Size=0; fullPath.Capacity=0;
        std::uint64_t capacity=15;
        if (length>15) {
            capacity=length|15;
            if (capacity>=0x8000000000000000) capacity=0x7fffffffffffffff;
            else capacity=std::max(capacity,std::uint64_t{22});
            fullPath.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(capacity+1));
        }
        fullPath.Size=length; fullPath.Capacity=capacity;
        char* destination=capacity>=16?fullPath.Pointer:fullPath.Buffer;
        std::memmove(destination,directory->c_str(),oldLength); destination[oldLength]='\\'; destination[length]=0;
        if (fullPath.Capacity-fullPath.Size<filenameLength) Grow_String_Append_SW(&fullPath,filenameLength,0,filename,filenameLength);
        else {
            std::memmove(destination+fullPath.Size,filename,filenameLength);
            fullPath.Size+=filenameLength; destination[fullPath.Size]=0;
        }
        {
            FileClass file(*reinterpret_cast<const std::string*>(&fullPath));
            game_stl::WString display; std::memset(display.Buffer,0,8); display.Size=0; display.Capacity=7;
            game_stl::String basename; std::memset(basename.Buffer,0,8); basename.Size=0; basename.Capacity=15;
            std::int32_t metadata[5]; metadata[4]=0; std::uint8_t flag=0;
            Assign_String_TA(&basename,filename,filenameLength-suffixLength);
            if (file.FileClass::Open(0,false)) {
                Skip_Optional_Map_Header_CW(self,&file);
                ChunkReaderClass stream(&file);
                while (stream.Open_Chunk()) {
                    if (stream.Cur_Chunk_Id()==1000) {
                        while (stream.Open_Micro_Chunk()) {
                            // Jump table 0x1400545c4, decoded from all seven RVAs.
                            switch (stream.Cur_Micro_Chunk_Id()) {
                            case 0: stream.Read_WString(reinterpret_cast<std::wstring*>(&display),nullptr); break;
                            case 1: stream.Read(&metadata[1],4,nullptr); break;
                            case 2: stream.Read(&metadata[0],4,nullptr); break;
                            case 3: stream.Read(&metadata[2],4,nullptr); break;
                            case 4: stream.Read(&metadata[3],4,nullptr); break;
                            case 5: stream.Read(&flag,1,nullptr); break;
                            case 6: stream.Read(&metadata[4],4,nullptr); break;
                            }
                            stream.Close_Micro_Chunk();
                        }
                    }
                    stream.Close_Chunk();
                }
                const auto rawTime=file.FileClass::Get_Date_Time();
                FILETIME time; std::memcpy(&time,&rawTime,sizeof time); FILETIME localTime; SYSTEMTIME date;
                (*reimpl::at<BOOL (*)(const FILETIME*,LPFILETIME)>(reimpl::Import::KERNEL32_FileTimeToLocalFileTime))(&time,&localTime);
                (*reimpl::at<BOOL (*)(const FILETIME*,LPSYSTEMTIME)>(reimpl::Import::KERNEL32_FileTimeToSystemTime))(&localTime,&date);
                file.FileClass::Close();
                if (display.Size) {
                    Debug_Printf("Found save game %d - %ls\012",index,display.c_str());
                    const auto available=static_cast<std::int32_t>(records->Capacity<<1)>>1;
                    if (records->Count>=available) Resize_Name_Record_Vector_UD(self,available+std::max(available/10,10),0,1);
                    auto* record=records->Data+records->Count++;
                    record->Index=index;
                    if (&record->Display!=&display) Assign_Wide_Text_TC(&record->Display,display.c_str(),display.Size);
                    if (&record->Basename!=&basename) Assign_String_TA(&record->Basename,basename.c_str(),basename.Size);
                    std::memcpy(&record->Date,&date,sizeof date);
                    std::memcpy(record->Metadata,metadata,sizeof metadata); record->Flag=flag;
                }
            }
            game_stl::Tidy(&basename); game_stl::Tidy(&display);
        }
        game_stl::Tidy(&fullPath); ++index;
    } while ((*reimpl::at<BOOL (*)(HANDLE,LPWIN32_FIND_DATAA)>(reimpl::Import::KERNEL32_FindNextFileA))(handle,&found));
    (*reimpl::at<BOOL (*)(HANDLE)>(reimpl::Import::KERNEL32_FindClose))(handle);
}
REIMPL_REPLACE(0x140053c10,leaf::Enumerate_Save_Metadata_XQ);
}
