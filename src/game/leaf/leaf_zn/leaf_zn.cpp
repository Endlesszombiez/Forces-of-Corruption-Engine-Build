#include "game/ai/scoring_stat.hpp"
#include "game/application/battle_scoring_trace.hpp"
#include "game/ui/battle_summary.hpp"
#include "game/ui/dialog_activity.hpp"
#include "game/application/development_session.hpp"
#include <cstdio>
#include "game/lua/script/string_value.hpp"
#include "game/production/request_identity.hpp"
#include "game/ai/task_force.hpp"
#include "game/production/pending_records.hpp"
#include "game/foundation/last_formation_order.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_w/leaf_api_w.hpp"

#include "game/gameobject/go_a/go_a.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_k/scaled_field_3a0.hpp"
#include "game/foundation/angle_wrap.hpp"
#include "game/leaf/leaf_ex/minimap_refresh.hpp"
#include "game/leaf/leaf_ba/minimap_refresh.hpp"
#include "game/leaf/leaf_v/leaf_api_v.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ability/ability_runtime.hpp"
#include "game/render/radar_database.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/leaf/leaf_fb/leaf_api_fb.hpp"
#include "game/simulation/auto_resolve.hpp"
#include "game/story/event_mutators.hpp"
#include "game/camera/tactical_runtime.hpp"
#include "game/events/ev_b/production_event.hpp"
#include "game/production/construction_record.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/completion_callbacks.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/ui/dialog_query.hpp"
#include "game/render/player_palette.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/profile/player_profile.hpp"
#include "game/render/window_activity.hpp"
#include "game/render/window_platform.hpp"
#include "game/render/window_state.hpp"
#include "game/render/frame_lifecycle.hpp"
#include "game/render/device_state.hpp"
#include "game/localization/database.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_zn/leaf_api_zn.hpp"
#include "game/render/vulkan_display.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_zg/leaf_api_zg.hpp"
#include "game/leaf/leaf_ze/leaf_api_ze.hpp"
#include "game/leaf/leaf_xq/leaf_api_xq.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_in/leaf_api_in.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_zf/leaf_api_zf.hpp"
#include "game/leaf/leaf_nv/leaf_api_nv.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/statics/msvc_stl.hpp"
#include <Windows.h>
#include <cstddef>
#include <cstring>

namespace {
// Original names unknown except the RTTI diagnostics node. Layouts follow the
// field accesses in the assigned routines.
struct Objective_State_ZN { unsigned char Padding[0xc8]; std::uint32_t Selection; };
static_assert(offsetof(Objective_State_ZN, Selection) == 0xc8);
struct Diagnostics_Node_ZN {
    void* Vtable; void* Task_Force; void* First; void* Last; void* End;
};
static_assert(offsetof(Diagnostics_Node_ZN, Task_Force) == 8);
static_assert(offsetof(Diagnostics_Node_ZN, First) == 0x10);
static_assert(offsetof(Diagnostics_Node_ZN, Last) == 0x18);
static_assert(offsetof(Diagnostics_Node_ZN, End) == 0x20);
static_assert(sizeof(Diagnostics_Node_ZN) == 0x28);
struct String_Pair_Record_ZN {
    game_stl::String Name; game_stl::String Value;
    std::uint64_t Data; std::uint64_t Flags;
};
static_assert(offsetof(String_Pair_Record_ZN, Name) == 0);
static_assert(offsetof(String_Pair_Record_ZN, Value) == 0x20);
static_assert(offsetof(String_Pair_Record_ZN, Data) == 0x40);
static_assert(offsetof(String_Pair_Record_ZN, Flags) == 0x48);
static_assert(sizeof(String_Pair_Record_ZN) == 0x50);
// SummonAbilityClass: name and the three validated float properties.
struct Summon_Ability_ZN {
    unsigned char Padding0[0x18]; game_stl::String Name;
    unsigned char Padding38[0x140]; float Activation_Min_Range;
    float Activation_Max_Range; unsigned char Padding180[0x10];
    float Creation_Delay_In_Seconds;
};
static_assert(offsetof(Summon_Ability_ZN, Name) == 0x18);
static_assert(offsetof(Summon_Ability_ZN, Activation_Min_Range) == 0x178);
static_assert(offsetof(Summon_Ability_ZN, Activation_Max_Range) == 0x17c);
static_assert(offsetof(Summon_Ability_ZN, Creation_Delay_In_Seconds) == 0x190);
struct Dialog_Event_ZN { std::int32_t Type; std::uint32_t Padding; game_stl::String Control; };
static_assert(offsetof(Dialog_Event_ZN, Type) == 0);
static_assert(offsetof(Dialog_Event_ZN, Control) == 8);
struct Faction_Sounds_ZN { unsigned char Padding[0x2280]; void* Cancel_Sound; };
static_assert(offsetof(Faction_Sounds_ZN, Cancel_Sound) == 0x2280);
struct Player_Sounds_ZN { unsigned char Padding[0x68]; Faction_Sounds_ZN* Faction; };
static_assert(offsetof(Player_Sounds_ZN, Faction) == 0x68);
struct Camera_View_ZN {
    unsigned char Padding[0x30]; float Near; float Far;
    unsigned char Padding38[4]; float Distance; float Angle;
};
static_assert(offsetof(Camera_View_ZN, Near) == 0x30);
static_assert(offsetof(Camera_View_ZN, Far) == 0x34);
static_assert(offsetof(Camera_View_ZN, Distance) == 0x3c);
static_assert(offsetof(Camera_View_ZN, Angle) == 0x40);
struct Camera_ZN { unsigned char Padding[0x40]; Camera_View_ZN* View; };
static_assert(offsetof(Camera_ZN, View) == 0x40);
struct Animation_ZN { unsigned char Padding[0x154]; std::int32_t Frame; };
static_assert(offsetof(Animation_ZN, Frame) == 0x154);
struct Camera_Manager_ZN { unsigned char Padding[0x228]; float Angle; float Distance; };
static_assert(offsetof(Camera_Manager_ZN, Angle) == 0x228);
static_assert(offsetof(Camera_Manager_ZN, Distance) == 0x22c);
struct Window_Rectangles_ZN { HWND Window; unsigned char Padding[8]; RECT Outer; RECT Client; };
static_assert(offsetof(Window_Rectangles_ZN, Window) == 0);
static_assert(offsetof(Window_Rectangles_ZN, Outer) == 0x10);
static_assert(offsetof(Window_Rectangles_ZN, Client) == 0x20);
}
namespace leaf {
void Clear_Objective_Selection_ZN(void* self) {
    static_cast<Objective_State_ZN*>(self)->Selection = 0;
    Rebuild_Objective_Panel_ZG(engine::ui::Command_Bar_At<void,0x140b27f60>(), 0);
}
REIMPL_REPLACE(0x14032aa50, leaf::Clear_Objective_Selection_ZN);
void Remove_Terrain_Object_Thunk_ZN(void* self, void* object) {
    Remove_Object_From_Terrain_Grid_ZE(self, object);
}
REIMPL_REPLACE(0x1406292f0, leaf::Remove_Terrain_Object_Thunk_ZN);
void* Create_Task_Force_Diagnostics_ZN(void* self){return engine::ai::New_Task_Force_Diagnostic(self);}
REIMPL_REPLACE(0x1405fb820, leaf::Create_Task_Force_Diagnostics_ZN);
void* Copy_String_Pair_Records_ZN(const void* first, const void* last, void* output) {
    auto* source = static_cast<const String_Pair_Record_ZN*>(first);
    auto* end = static_cast<const String_Pair_Record_ZN*>(last);
    auto* destination = static_cast<String_Pair_Record_ZN*>(output);
    while (source != end) {
        if (&destination->Name != &source->Name)
            Assign_String_TA(&destination->Name, source->Name.c_str(), source->Name.Size);
        if (&destination->Value != &source->Value)
            Assign_String_TA(&destination->Value, source->Value.c_str(), source->Value.Size);
        destination->Data = source->Data;
        destination->Flags = source->Flags;
        ++source; ++destination;
    }
    return destination;
}
REIMPL_REPLACE(0x140366a90, leaf::Copy_String_Pair_Records_ZN);
std::uintptr_t Validate_Summon_Ability_ZN(void* self) {
    auto* ability = static_cast<Summon_Ability_ZN*>(self);
    auto result = Validate_Special_Ability_NT(self);
    auto validate = [&](float& property, const char* format) {
        if (0.0f > property) {
            engine::abilities::Warn(format,ability->Name.c_str());
            property = 0.0f;
            result = 0; // CODEX_INDIRECT rule 8: popup residual rax is not a value.
        }
    };
    validate(ability->Activation_Min_Range, "Error: (%s) Activation_Min_Range cannot be less than zero.");
    validate(ability->Activation_Max_Range, "Error: (%s) Activation_Max_Range cannot be less than zero.");
    validate(ability->Creation_Delay_In_Seconds, "Error: (%s) Creation_Delay_In_Seconds cannot be less than zero.");
    return result;
}
REIMPL_REPLACE(0x14071d1e0, leaf::Validate_Summon_Ability_ZN);
// Display-mode entry moved to render/display_mode_legacy.cpp.

void Handle_Reinforcement_Dialog_ZN(void* event) {
    auto* player = static_cast<Player_Sounds_ZN*>(Current_Pointer(::players::Primary_Field<void>()));
    auto* input = static_cast<Dialog_Event_ZN*>(event);
    if (input->Type == 0 || (input->Type == 1 && input->Control.Size == 17 &&
        std::memcmp(input->Control.c_str(), "IDC_CANCEL_BUTTON", 17) == 0)) {
        if (player->Faction->Cancel_Sound)
            Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(), player->Faction->Cancel_Sound, 0.0f, 0, 0);
        if (*reimpl::at<std::uint8_t>(0x140a62150)) {
            Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(), *reimpl::at<std::int32_t>(0x140a11bc0), 1);
            *reimpl::at<std::uint8_t>(0x140a62150) = 0;
            *reimpl::at<std::int32_t>(0x140a11bc0) = -1;
        }
    } else if (input->Type == 10 || (input->Type == 1 && input->Control.Size == 20 &&
        std::memcmp(input->Control.c_str(), "IDC_REINFORCE_BUTTON", 20) == 0)) {
        Update_Invading_Forces_Preview_ZE();
    }
}
REIMPL_REPLACE(0x1400dc0e0, leaf::Handle_Reinforcement_Dialog_ZN);
void Sample_And_Apply_Camera_ZN(void* self, void* camera) {
    if (!camera) return;
    auto* animation = static_cast<Animation_ZN*>(self);
    auto* target = static_cast<Camera_ZN*>(camera);
    std::uint32_t first; std::uint32_t second;
    // Three RIP-relative 16-byte constants form an identity 3x4 matrix.
    float matrix[12] = {1,0,0,0, 0,1,0,0, 0,0,1,0};
    Read_Sub_Words_48_4c_Entry(camera, &first, &second);
    // Original passes &first at rsp+0x88 (its first saved home local), not &second.
    // Both are adjacent floats consumed by Sample_Camera_ZF.
    float fov[2]; std::memcpy(&fov[0], &first, 4); std::memcpy(&fov[1], &second, 4);
    Sample_Camera_ZF(self, animation->Frame, matrix, fov);
    Copy_Block48_LS_Entry(camera, reinterpret_cast<const std::uint32_t*>(matrix));
    Set_Sub_Floats_LS_Entry(camera, fov[0], fov[1]);
    const auto near_plane = engine::camera::Tactical_Settings(engine::camera::Tactical_Kind::Unlocked)->NearClip;
    const auto far_plane = engine::camera::Tactical_Settings(engine::camera::Tactical_Kind::Unlocked)->FarClip;
    auto* view = target->View;
    if (view) {
        view->Near = near_plane; view->Far = far_plane;
        Dispatch_Box_Layout_By_Mode(view); Update_Camera_Frusta_QP(view);
    }
    auto* manager = *engine::modes::Manager_Field<Camera_Manager_ZN*,0x38>();
    if (manager) {
        const auto angle = engine::camera::Tactical_Settings(engine::camera::Tactical_Kind::Unlocked)->FadeBegin;
        const auto distance = engine::camera::Tactical_Settings(engine::camera::Tactical_Kind::Unlocked)->FadeEnd;
        if (target->View) {
            target->View->Angle = angle;
            if (target->View) { target->View->Distance = distance; Update_Camera_Frusta_QP(target->View); }
        }
        manager->Angle = angle; manager->Distance = distance;
    }
}
REIMPL_REPLACE(0x1402cdeb0, leaf::Sample_And_Apply_Camera_ZN);
std::int32_t Resize_Display_ZN(std::int32_t width, std::int32_t height) {
    if(!engine::graphics::frames::Before_Display_Change())return static_cast<std::int32_t>(0x8876086c);
    std::int32_t result = 0;
    if (*engine::graphics::Current_Window_Field<Window_Rectangles_ZN*>()) {
        (*reimpl::at<decltype(&GetWindowRect)>(reimpl::Import::USER32_GetWindowRect))(*engine::graphics::Window_Main_Field<HWND,0x0>(), engine::graphics::Window_Main_Field<RECT,0x10>());
        (*reimpl::at<decltype(&GetClientRect)>(reimpl::Import::USER32_GetClientRect))(*engine::graphics::Window_Main_Field<HWND,0x0>(), engine::graphics::Window_Main_Field<RECT,0x20>());
        auto* window = *engine::graphics::Current_Window_Field<Window_Rectangles_ZN*>();
        (*reimpl::at<decltype(&GetWindowRect)>(reimpl::Import::USER32_GetWindowRect))(window->Window, &window->Outer);
        window = *engine::graphics::Current_Window_Field<Window_Rectangles_ZN*>();
        (*reimpl::at<decltype(&GetClientRect)>(reimpl::Import::USER32_GetClientRect))(window->Window, &window->Client);
        engine::graphics::Enter_Display_Timer();
        const auto* rectangle = engine::graphics::Window_Main_Field<RECT,0x20>();
        *engine::graphics::Presentation_Field<std::int32_t,0x0>() = width == -1 ? rectangle->right - rectangle->left : width;
        *engine::graphics::Presentation_Field<std::int32_t,0x4>() = height == -1 ? rectangle->bottom - rectangle->top : height;
        if (*engine::graphics::Device_Field<void*>()) {
            result = Reset_D3D_Device_ZG();
            if (result < 0) {
                if (result != static_cast<std::int32_t>(0x8876017c)) result = static_cast<std::int32_t>(0x8200000c);
                Display_D3D_Error_NV(result, 1);
            }
        }
        engine::graphics::Leave_Display_Timer();
    }
    return result;
}
REIMPL_REPLACE(0x140177620, leaf::Resize_Display_ZN);
}

#include "game/chunk/chunk_reader.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_kn/leaf_api_kn.hpp"
#include "game/leaf/leaf_wm/leaf_api_wm.hpp"
#include "game/leaf/leaf_yv/leaf_api_yv.hpp"
#include "game/leaf/leaf_zb/leaf_api_zb.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_zc/leaf_api_zc.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_um/leaf_api_um.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include <intrin.h>
namespace {
struct Execution_State_ZN { unsigned char Padding[0x38]; void* Script; void* Tasks; unsigned char Padding48[8]; std::uint32_t State; };
static_assert(offsetof(Execution_State_ZN,Script)==0x38);
static_assert(offsetof(Execution_State_ZN,Tasks)==0x40);
static_assert(offsetof(Execution_State_ZN,State)==0x50);
struct Build_Task_Interfaces_ZN { unsigned char Padding[0x30]; void* Reference_Vtable; unsigned char Padding38[8]; unsigned char Membership[0x10]; };
static_assert(offsetof(Build_Task_Interfaces_ZN,Reference_Vtable)==0x30);
static_assert(offsetof(Build_Task_Interfaces_ZN,Membership)==0x40);
struct Object_Type_ZN {
 unsigned char Padding0[0x10]; std::uint8_t Special;
 unsigned char Padding11[0x1c]; std::uint8_t Unselectable;
 unsigned char Padding2e[0x39]; std::uint8_t Dummy;
 unsigned char Padding68[0x8f0]; struct Variant* Variants; std::int32_t Variant_Count;
};
struct Variant { void* Key; Object_Type_ZN* Type; };
static_assert(sizeof(Variant)==0x10);
static_assert(offsetof(Object_Type_ZN,Special)==0x10);
static_assert(offsetof(Object_Type_ZN,Unselectable)==0x2d);
static_assert(offsetof(Object_Type_ZN,Dummy)==0x67);
static_assert(offsetof(Object_Type_ZN,Variants)==0x958);
static_assert(offsetof(Object_Type_ZN,Variant_Count)==0x960);
struct Object_Extra_ZN { unsigned char Padding[0xf8]; void* Pending; };
static_assert(offsetof(Object_Extra_ZN,Pending)==0xf8);
struct Selectable_Object_ZN {
 unsigned char Padding0[0x58]; std::int32_t Player;
 unsigned char Padding5c[0x23c]; Object_Type_ZN* Type;
 unsigned char Padding2a0[0x10]; Object_Extra_ZN* Extra;
 unsigned char Padding2b8[0x7b]; std::uint8_t Behavior333;
 unsigned char Padding334[3]; std::uint8_t Behavior337;
 unsigned char Padding338[0xd]; std::uint8_t Behavior345;
 unsigned char Padding346[2]; std::uint8_t Behavior348;
 unsigned char Padding349[9]; std::uint8_t Behavior352;
 unsigned char Padding353[0x16]; std::uint8_t Behavior369;
};
static_assert(offsetof(Selectable_Object_ZN,Player)==0x58);
static_assert(offsetof(Selectable_Object_ZN,Type)==0x298);
static_assert(offsetof(Selectable_Object_ZN,Extra)==0x2b0);
static_assert(offsetof(Selectable_Object_ZN,Behavior333)==0x333);
static_assert(offsetof(Selectable_Object_ZN,Behavior337)==0x337);
static_assert(offsetof(Selectable_Object_ZN,Behavior345)==0x345);
static_assert(offsetof(Selectable_Object_ZN,Behavior348)==0x348);
static_assert(offsetof(Selectable_Object_ZN,Behavior352)==0x352);
static_assert(offsetof(Selectable_Object_ZN,Behavior369)==0x369);
struct Link28_ZN { unsigned char Padding[0x28]; Link28_ZN* Next; };
static_assert(offsetof(Link28_ZN,Next)==0x28);
struct Tracking_Context_ZN { unsigned char Padding[0x38]; Link28_ZN* Context; };
static_assert(offsetof(Tracking_Context_ZN,Context)==0x38);
struct Player_Id_ZN { unsigned char Padding[0x4c]; std::int32_t Id; };
static_assert(offsetof(Player_Id_ZN,Id)==0x4c);
struct Mode_Tracking_ZN { unsigned char Padding[0x38]; void* Grid; };
static_assert(offsetof(Mode_Tracking_ZN,Grid)==0x38);
struct Story_Event_ZN { unsigned char Padding[0x50]; game_stl::String Reward_Parameters[1]; };
static_assert(offsetof(Story_Event_ZN,Reward_Parameters)==0x50);
struct Story_Wrapper_ZN { unsigned char Padding[0x38]; Story_Event_ZN* Event; };
static_assert(offsetof(Story_Wrapper_ZN,Event)==0x38);
}
namespace leaf {
std::uint32_t Load_Execution_State_ZN(void* self, void* input) {
 auto* state=static_cast<Execution_State_ZN*>(self);
 auto* reader=static_cast<ChunkReaderClass*>(input);
 foundation::enqueue_completion_callback(reinterpret_cast<void*>(reimpl::original<void(*)(void*)>(0x140524c10)),self);
 if(state->Script) {
  Shutdown_Owned_Script_YV(state->Script);
  if(state->Script) {
   // Signature from call site 14052631a: rcx only; smart pointer Release slot 1.
   using Fn=void(*)(void*); (*static_cast<Fn**>(state->Script))[1](state->Script);
   state->Script=nullptr;
  }
 }
 if(state->Tasks) {
  // Signature from call site 140526332: rcx receiver, edx=1, slot 1.
  using Fn=void(*)(void*,std::uint32_t); (*static_cast<Fn**>(state->Tasks))[1](state->Tasks,1);
  state->Tasks=nullptr;
 }
 Initialize_Execution_Stores_ZB(self);
 std::uint8_t status=1;
 while(reader->Open_Chunk()) {
  switch(reader->Cur_Chunk_Id()) {
  case 0x40001: {
   // Signature from call site 140526428: rcx script, rdx reader, r8 only holds vtable.
   using Fn=std::uint8_t(*)(void*,void*);
   status &= (*static_cast<Fn**>(state->Script))[26](state->Script,input); break;
  }
  case 0x40002: {
   void* storage=game_stl::Game_New(0xe8);
   auto* task=static_cast<Build_Task_Interfaces_ZN*>(storage?Construct_AI_Build_Task_KN(storage):nullptr);
   status &= static_cast<std::uint8_t>(Load_Build_State_WM(task,input));
   if(Prepend_Intrusive_Membership_BS(state->Tasks,task?task->Membership:nullptr,1)) {
    // Signature from call site 14052641a: rcx task+0x30; RefCountClass AddRef slot 0.
    using Fn=void(*)(void*); (*reinterpret_cast<Fn**>(&task->Reference_Vtable))[0](&task->Reference_Vtable);
   }
   break;
  }
  case 0x40003:
   while(reader->Open_Micro_Chunk()) {
    if(reader->Cur_Micro_Chunk_Id()==0) reader->Read(&state->State,4,nullptr);
    else status=0;
    reader->Close_Micro_Chunk();
   }
   break;
  default: status=0; break;
  }
  reader->Close_Chunk();
 }
 return status;
}
REIMPL_REPLACE(0x1405262d0,leaf::Load_Execution_State_ZN);
bool Track_Selectable_Object_ZN(void* self,void* object) {
 // The existing RP header omits rdx; 1404d29a0 reads it at its first instruction.
 reimpl::original<void(*)(void*,void*)>(0x1404d29a0)(self,object);
 Track_Eligible_Object_TY(self,object);
 auto* item=static_cast<Selectable_Object_ZN*>(object);
 auto bit=[](void* type,std::int32_t mask,std::int32_t table) {
  return leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(type),mask,table);
 };
 if(!item || item->Type->Dummy || item->Behavior337!=0xff) return false;
 if(item->Behavior369==0xff) {
  if(bit(item->Type,0x5f,-1) || (item->Behavior345==0xff && item->Behavior348==0xff) ||
     item->Behavior333==0xff || item->Type->Special) return false;
 }
 if(item->Behavior352!=0xff) return false;
 if(item->Behavior348!=0xff) {
  auto* type=static_cast<Object_Type_ZN*>(GameObject_Get_Effective_Type_OV(object));
  if(!type || bit(type,0x20,1)) return false;
  for(std::int32_t i=0;i<type->Variant_Count;++i)
   if(bit(type->Variants[i].Type,0x20,-1)) return false;
 }
 if(bit(item->Type,0x5b,-1)) return false;
 auto* context=static_cast<Tracking_Context_ZN*>(self);
 auto* player=reinterpret_cast<Player_Id_ZN*>(context->Context->Next->Next->Next);
 if(item->Player!=player->Id || item->Type->Unselectable || (item->Extra && item->Extra->Pending)) return false;
 auto* mode=*engine::modes::Manager_Field<Mode_Tracking_ZN*,0x38>();
 if(mode && mode->Grid && reimpl::original<bool(*)(void*,void*)>(0x1404944e0)(mode->Grid,object)) return false;
 return Add_Object_To_Instantiated_Group_ZC(self,object);
}
REIMPL_REPLACE(0x140690a10,leaf::Track_Selectable_Object_ZN);
std::uintptr_t Set_Reward_Parameter_ZN(void* self,void* script,void* parameters) {
    return engine::story::Set_Reward_Parameter(self,script,parameters);
}

REIMPL_REPLACE(0x14073eca0,leaf::Set_Reward_Parameter_ZN);
}

#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include <xmmintrin.h>
namespace {
struct Vec3_ZN { float X,Y,Z; };
static_assert(sizeof(Vec3_ZN)==12);
struct Viewport_ZN {
 unsigned char Padding0[0x608]; std::uint8_t Initialized;
 unsigned char Padding609[0x9b7]; void* Camera;
 unsigned char Paddingfc8[8]; void* Far_Camera;
 unsigned char Paddingfd8[8]; void* Overlay_Camera;
 unsigned char Paddingfe8[0x10]; float Width; float Height; float Scale_X; float Scale_Y;
 float Pixels_X; float Pixels_Y; unsigned char Padding1010[0xc]; Vec3_ZN Origin; Vec3_ZN Scale;
 unsigned char Padding1034[0xa8]; Vec3_ZN Top_Left; Vec3_ZN Top_Right; Vec3_ZN Bottom_Left; Vec3_ZN Bottom_Right;
 unsigned char Padding110c[0x1010]; std::int32_t Mode;
 unsigned char Padding2120[0x579]; std::uint8_t Disabled;
 unsigned char Padding269a[0x2d2]; std::uint32_t Revision;
};
static_assert(offsetof(Viewport_ZN,Initialized)==0x608);
static_assert(offsetof(Viewport_ZN,Camera)==0xfc0);
static_assert(offsetof(Viewport_ZN,Far_Camera)==0xfd0);
static_assert(offsetof(Viewport_ZN,Overlay_Camera)==0xfe0);
static_assert(offsetof(Viewport_ZN,Width)==0xff8);
static_assert(offsetof(Viewport_ZN,Height)==0xffc);
static_assert(offsetof(Viewport_ZN,Scale_X)==0x1000);
static_assert(offsetof(Viewport_ZN,Scale_Y)==0x1004);
static_assert(offsetof(Viewport_ZN,Pixels_X)==0x1008);
static_assert(offsetof(Viewport_ZN,Pixels_Y)==0x100c);
static_assert(offsetof(Viewport_ZN,Origin)==0x101c);
static_assert(offsetof(Viewport_ZN,Scale)==0x1028);
static_assert(offsetof(Viewport_ZN,Top_Left)==0x10dc);
static_assert(offsetof(Viewport_ZN,Top_Right)==0x10e8);
static_assert(offsetof(Viewport_ZN,Bottom_Left)==0x10f4);
static_assert(offsetof(Viewport_ZN,Bottom_Right)==0x1100);
static_assert(offsetof(Viewport_ZN,Mode)==0x211c);
static_assert(offsetof(Viewport_ZN,Disabled)==0x2699);
static_assert(offsetof(Viewport_ZN,Revision)==0x296c);
// cvttss2si preserves the original INT_MIN result for NaN/out-of-range inputs.
std::int32_t Truncate_Float_ZN(float x) { return _mm_cvtt_ss2si(_mm_set_ss(x)); }
}
namespace leaf {
void Refresh_Tactical_Viewport_ZN(void* self,std::uint8_t force) {
 auto* ui=static_cast<Viewport_ZN*>(self);
 if(ui->Disabled || (!ui->Initialized && !force)) return;
 ui->Width=1024.0f; ui->Height=768.0f;
 const float pixels_x=static_cast<float>(Read_First_Of_Zeroed_Pair());
 const float pixels_y=static_cast<float>(Read_Second_Of_Zeroed_Pair());
 ui->Scale={1,1,1}; ui->Origin={0,0,0};
 const float aspect=pixels_x/pixels_y;
 // Constants verified at 14084e0ac (1024) and 14085d698 (768).
 if(1024.0f/768.0f>aspect) { ui->Height=(pixels_y*ui->Width)/pixels_x; ui->Scale.Y=ui->Height/768.0f; }
 else if(aspect>1024.0f/768.0f) { ui->Width=(pixels_x*ui->Height)/pixels_y; ui->Scale.X=ui->Width/1024.0f; }
 // Zoom only the command-bar cameras. The same projection supplies corner
 // rays, radar bounds, widget picking and the pixel-to-layout conversion.
 const float scale=engine::graphics::Interface_Scale();
 if(scale!=1.f) {
  ui->Width/=scale;
  ui->Height/=scale;
 }
 const float half_x=ui->Width/2.0f, half_y=ui->Height/2.0f;

 Set_Camera_Orthographic_FB(ui->Camera,-half_x,half_x,-half_y,half_y,0.1f,40.0f);
 Set_Camera_Orthographic_FB(ui->Far_Camera,-half_x,half_x,-half_y,half_y,0.01f,500.0f);
 Set_Camera_Orthographic_FB(ui->Overlay_Camera,-half_x,half_x,-half_y,half_y,0.01f,40.0f);
 ui->Scale_X=ui->Width/pixels_x; ui->Scale_Y=ui->Height/pixels_y;
 ui->Pixels_X=pixels_x; ui->Pixels_Y=pixels_y;
 // rsp+0x40 is a 16-byte direction local, up to the xmm12 save at +0x50.
 float direction[4];
 Camera_Pixel_Ray_RY(ui->Camera,Truncate_Float_ZN(pixels_x),0,&ui->Top_Right.X,direction);
 Camera_Pixel_Ray_RY(ui->Camera,0,0,&ui->Top_Left.X,direction);
 Camera_Pixel_Ray_RY(ui->Camera,0,Truncate_Float_ZN(ui->Pixels_Y),&ui->Bottom_Left.X,direction);
 Camera_Pixel_Ray_RY(ui->Camera,Truncate_Float_ZN(ui->Pixels_X),Truncate_Float_ZN(ui->Pixels_Y),&ui->Bottom_Right.X,direction);
 ++ui->Revision;
 if(ui->Mode==0 || ui->Disabled) return;
 // Original zeroes only the first eight bytes of each home local.
 float minimum[4], maximum[4]; minimum[0]=0; minimum[1]=0; maximum[0]=0; maximum[1]=0;
 Credits_Screen_Bounds_RP(self,minimum,maximum);
 if(ui->Mode==2 || ui->Mode==3) {
  auto* destination=ui->Mode==2?engine::graphics::Radar_Database().SpaceBounds:engine::graphics::Radar_Database().LandBounds;
  destination[0]=maximum[0]; destination[1]=maximum[1];
  destination[2]=minimum[0]; destination[3]=minimum[1];
  Update_Radar_Bounds_QK(engine::graphics::Radar_Field<void,0x0>(),maximum,minimum);
 }
 Update_Component_Color_ML(self);
 leaf_ex::Dispatch_By_Mode_Count(engine::graphics::Radar_Field<void,0x0>());
 leaf::Forward_Inner_Then_Tail_BA_Entry(engine::graphics::Radar_Field<void*,0x0>(),0,0,0);
 Position_Ten_Components_QJ(self); Rebuild_Objective_Panel_ZG(self,0);
 Set_Tactical_Component_Positions_PT(self); Clear_Text_Button_Entries_VV(self,1);
 leaf::Clear_Entries_Delete_V_Entry(self);
 if(ui->Mode!=1) Destroy_UI_Records_VU(self);
 Position_Campaign_Icons_TE(self);
}
REIMPL_REPLACE(0x140304770,leaf::Refresh_Tactical_Viewport_ZN);
}

#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include <cmath>
namespace {
struct Flight_Type_ZN { unsigned char Padding[0x1b68]; float Clearance; };
static_assert(offsetof(Flight_Type_ZN,Clearance)==0x1b68);
struct Flight_Component_ZN { unsigned char Padding[0x1f0]; void* Steps; };
static_assert(offsetof(Flight_Component_ZN,Steps)==0x1f0);
struct Flight_Object_ZN {
 unsigned char Padding0[0x50]; std::uint32_t Id;
 unsigned char Padding54[0x54]; Flight_Component_ZN* Component;
 unsigned char Paddingb0[0x1e8]; Flight_Type_ZN* Type;
};
static_assert(offsetof(Flight_Object_ZN,Id)==0x50);
static_assert(offsetof(Flight_Object_ZN,Component)==0xa8);
static_assert(offsetof(Flight_Object_ZN,Type)==0x298);
struct Flight_Behavior_ZN { unsigned char Padding[0x28]; Flight_Object_ZN* Object; };
static_assert(offsetof(Flight_Behavior_ZN,Object)==0x28);
struct Flight_Mode_ZN { void* Vtable; unsigned char Padding8[0x330]; void* Terrain; };
static_assert(offsetof(Flight_Mode_ZN,Terrain)==0x338);
struct Mode_Bounds_ZN { Vec3_ZN Center; Vec3_ZN Extent; unsigned char Padding[0x18]; };
static_assert(offsetof(Mode_Bounds_ZN,Center)==0);
static_assert(offsetof(Mode_Bounds_ZN,Extent)==0xc);
static_assert(sizeof(Mode_Bounds_ZN)==0x30);
float Min_Float_ZN(float a,float b) { return a<b?a:b; }
float Max_Float_ZN(float a,float b) { return a>b?a:b; }
float Wrap_Angle_ZN(float value) { return ::Wrap_Degrees_180(value); }
float Original_Sin_ZN(float x) { std::uint32_t bits; std::memcpy(&bits,&x,4); return (bits&0x7f800000)>0x1d000000?foundation::Sine(x):x; }
float Original_Cos_ZN(float x) { std::uint32_t bits; std::memcpy(&bits,&x,4); return (bits&0x7f800000)>0x1d000000?foundation::Cosine(x):1.0f; }
}
namespace leaf {
bool Predict_Flight_Height_ZN(void* self,std::int32_t step,float* position,float* angles,float distance,std::uint8_t follow_path) {
 auto* behavior=static_cast<Flight_Behavior_ZN*>(self);
 auto* object=behavior->Object;
 if(!object->Component) return false;
 float current_height=0.0f, maximum_angle=30.0f;
 if(object->Component->Steps) {
  void* key=static_cast<void*>(foundation::Last_Movement_Command(object->Component->Steps));
  // rsp+40..50 reserves sixteen bytes for the clamped position.
  float clamped[4]; Clamp_Position_To_Mode_PT(key,clamped,object);
  current_height=clamped[2];
  float euler[4]; Direction_To_Euler_BV(euler,position,clamped);
  const float pitch=Wrap_Angle_ZN(euler[1]);
  if(pitch>0.0f) maximum_angle=Min_Float_ZN(pitch,30.0f);
 }
 auto* mode=*engine::modes::Manager_Field<Flight_Mode_ZN*,0x38>();
 // Signature from call site 14063b9f1: rcx mode; slot 71 returns a pointer.
 using History_Fn=void*(*)(void*);
 void* history=(*reinterpret_cast<History_Fn**>(mode))[71](mode);
 if(!history) return false;
 const float floor=::tiny::Get_Float_Field<0x200>(mode->Terrain);
 float predicted[4]={position[0],position[1],position[2]};
 float direction[2];
 reimpl::original<void(*)(void*,float*)>(0x14041c000)(angles,direction);
 for(std::uint32_t i=0;i<60;++i) {
  float point[3]={0,0,0};
  bool extrapolate=true;
  if(follow_path) {
   const auto index=static_cast<std::int32_t>(static_cast<std::uint32_t>(step)+i);
   if(reimpl::original<bool(*)(void*,std::uint32_t,std::int32_t,float*)>(0x140538830)(history,behavior->Object->Id,index,point)) {
    if(point[0]==predicted[0] && point[1]==predicted[1] && point[2]==predicted[2]) {
     follow_path=0; extrapolate=false;
    } else {
     predicted[0]=point[0]; predicted[1]=point[1]; predicted[2]=point[2];
     Get_Path_Direction_LA(history,behavior->Object->Id,index,direction);
     extrapolate=false;
    }
   }
  }
  if(extrapolate) {
   predicted[0]=predicted[0]+direction[0]*distance;
   predicted[1]=predicted[1]+direction[1]*distance;
   predicted[2]=predicted[2]+0.0f;
   point[0]=predicted[0]; point[1]=predicted[1]; point[2]=predicted[2];
  }
  // Signature from call site 14063bbb1: rcx mode, rdx rsp+50 output; slot 63.
  using Bounds_Fn=Mode_Bounds_ZN*(*)(void*,Mode_Bounds_ZN*);
  Mode_Bounds_ZN bounds;
  auto* area=(*reinterpret_cast<Bounds_Fn**>(mode))[63](mode,&bounds);
  if(!(std::fabs(point[0]-area->Center.X)>area->Extent.X) &&
     !(std::fabs(point[1]-area->Center.Y)>area->Extent.Y)) {
   float height=Terrain_Bilinear_Height_CE(mode->Terrain,point[0],point[1]);
   height=Max_Float_ZN(height+behavior->Object->Type->Clearance,floor);
   if(height>current_height) {
    float remaining=1.0f-static_cast<float>(static_cast<std::uint64_t>(i))/60.0f;
    height=(height-current_height)*remaining+current_height;
   }
   current_height=Max_Float_ZN(current_height,height);
  }
 }
 float height=Query_Path_Height_ZF(self,position,predicted,current_height)-position[2];
 float limited=-100.0f;
 if(!(-100.0f>height)) {
  limited=Min_Float_ZN(100.0f,height);
  if(limited>0.0f) maximum_angle=Max_Float_ZN(30.0f,maximum_angle);
 }
 float pitch=Wrap_Angle_ZN(angles[1]);
 float weight=limited/(2.0f*100.0f)+0.5f;
 weight=0.0f>weight?0.0f:Min_Float_ZN(1.0f,weight);
 float target=(-maximum_angle-maximum_angle)*weight+maximum_angle;
 const float delta=::leaf::Scaled_Field_3A0_By_Mode(behavior->Object->Type);
 if(target>pitch) pitch=Min_Float_ZN(target,delta+pitch);
 else if(pitch>target) pitch=Max_Float_ZN(target,pitch-delta);
 float radians=((3.1415927410125732f*2.0f)/360.0f)*pitch;
 float sine=Original_Sin_ZN(radians);
 radians=((3.1415927410125732f*2.0f)/360.0f)*pitch;
 float cosine=Original_Cos_ZN(radians);
 position[2]=((-distance*sine)/cosine)+position[2];
 angles[1]=pitch;
 const float terrain=Terrain_Bilinear_Height_CE(mode->Terrain,position[0],position[1]);
 position[2]=Max_Float_ZN(Max_Float_ZN(position[2],terrain),floor);
 return true;
}
REIMPL_REPLACE(0x14063b920,leaf::Predict_Flight_Height_ZN);
}

#include "game/statics/singletons.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_cp/leaf_api_cp.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_uk/leaf_api_uk.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
namespace {
struct Build_Type_ZN { unsigned char Padding[0xec]; std::uint32_t Id; };
static_assert(offsetof(Build_Type_ZN,Id)==0xec);
struct Build_Force_ZN { unsigned char Padding[0xf0]; void* Plan; };
static_assert(offsetof(Build_Force_ZN,Plan)==0xf0);
struct Build_Target_ZN { unsigned char Padding[0xf8]; void* Pending; };
static_assert(offsetof(Build_Target_ZN,Pending)==0xf8);
// AIBuildTaskClass primary object, signal receiver is its member at +0x40.
struct Build_Task_ZN {
 unsigned char Padding0[8]; std::uint32_t Kind; std::uint32_t State;
 unsigned char Padding10[0x18]; std::uint8_t Changed;
 unsigned char Padding29[0x17]; void* Signal_Vtable;
 unsigned char Padding48[0x20]; void* Object;
 unsigned char Padding70[8]; std::uint32_t Id;
 std::uint8_t Ready; unsigned char Padding7d[3]; Build_Target_ZN* Target;
 Build_Type_ZN* Type;
 unsigned char Padding90[0x10]; Build_Force_ZN* Force;
 std::uint8_t Disabled; unsigned char Paddinga9[0x2f]; std::uint8_t Keep_Type;
};
static_assert(offsetof(Build_Task_ZN,Kind)==8);
static_assert(offsetof(Build_Task_ZN,State)==0xc);
static_assert(offsetof(Build_Task_ZN,Changed)==0x28);
static_assert(offsetof(Build_Task_ZN,Signal_Vtable)==0x40);
static_assert(offsetof(Build_Task_ZN,Object)==0x68);
static_assert(offsetof(Build_Task_ZN,Id)==0x78);
static_assert(offsetof(Build_Task_ZN,Target)==0x80);
static_assert(offsetof(Build_Task_ZN,Ready)==0x7c);
static_assert(offsetof(Build_Task_ZN,Type)==0x88);
static_assert(offsetof(Build_Task_ZN,Force)==0xa0);
static_assert(offsetof(Build_Task_ZN,Disabled)==0xa8);
static_assert(offsetof(Build_Task_ZN,Keep_Type)==0xd8);
struct Build_Signal_Data_ZN {
 void* Vtable; Build_Type_ZN* Type; unsigned char Padding10[0x10];
 std::uint32_t Player; std::uint32_t Id; unsigned char Padding28[8]; void* Target;
};
static_assert(offsetof(Build_Signal_Data_ZN,Type)==8);
static_assert(offsetof(Build_Signal_Data_ZN,Player)==0x20);
static_assert(offsetof(Build_Signal_Data_ZN,Id)==0x24);
static_assert(offsetof(Build_Signal_Data_ZN,Target)==0x30);
struct Build_Mode_ZN { unsigned char Padding[0x18]; void* Registry; };
static_assert(offsetof(Build_Mode_ZN,Registry)==0x18);
struct Build_Id_Data_ZN { unsigned char Padding[8]; std::uint32_t Id; };
static_assert(offsetof(Build_Id_Data_ZN,Id)==8);
struct Build_Command_ZN { unsigned char Padding[0xf0]; void* Model; };
static_assert(offsetof(Build_Command_ZN,Model)==0xf0);
struct Build_Player_ZN { unsigned char Padding[0x4c]; std::uint32_t Id; };
static_assert(offsetof(Build_Player_ZN,Id)==0x4c);
struct Link50_ZN { unsigned char Padding[0x50]; void* Next; };
static_assert(offsetof(Link50_ZN,Next)==0x50);
struct Link38_ZN { unsigned char Padding[0x38]; void* Next; };
static_assert(offsetof(Link38_ZN,Next)==0x38);
struct Type_Link_ZN { const void* Identity; Type_Link_ZN* Parent; };
static_assert(offsetof(Type_Link_ZN,Parent)==8);
bool Is_Signal_Type_ZN(void* data,std::uintptr_t type,void* sender,std::uint32_t signal,void* pass_r9,bool first) {
 if(!data) return false;
 // Signatures from call sites 140649c1b/140649c4c: slot 0 returns the
 // type chain. First call preserves the three still-defined entry arguments.
 using First=Type_Link_ZN*(*)(void*,void*,std::uint32_t,void*);
 using Later=Type_Link_ZN*(*)(void*);
 auto* info=first?(*static_cast<First**>(data))[0](data,sender,signal,pass_r9):(*static_cast<Later**>(data))[0](data);
 for(;info;info=info->Parent) if(engine::lua::Type_Matches(info,type)) return true;
 return false;
}
void Disconnect_Build_Signal_ZN(void* sender,void* listener,std::uint32_t signal) {
 leaf::Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),sender,listener,signal);
}
}
namespace leaf {
void Handle_Build_Task_Signal_ZN(void* self,void* sender,std::uint32_t signal,void* data) {
 auto* task=reinterpret_cast<Build_Task_ZN*>(static_cast<unsigned char*>(self)-0x40);
 if(task->Disabled) return;
 Build_Signal_Data_ZN* build=nullptr;
 if(Is_Signal_Type_ZN(data,0x140a28920,sender,signal,data,true)) build=static_cast<Build_Signal_Data_ZN*>(data);
 // The first dispatch has clobbered volatile argument registers on non-null data.
 void* other=Is_Signal_Type_ZN(data,0x140a2bf70,nullptr,0,nullptr,false)?data:nullptr;
 auto matches=[&]() {
  if(task->Type->Id!=build->Type->Id) return false;
  auto* player=static_cast<Build_Player_ZN*>(reimpl::original<void*(*)(void*)>(0x1405f7020)(task->Force->Plan));
  return build->Player==player->Id && task->Id==build->Id;
 };
 auto unregister=[&](std::uint32_t event) { Disconnect_Build_Signal_ZN(sender,self,event); };
 // Byte map at 14064a1c8 and RVA table 14064a1a0 decoded from image.
 switch(signal) {
 case 2:
  if(!matches()) break;
  unregister(2); task->Changed=1; task->State=5;
  if(!reimpl::original<bool(*)(void*)>(0x140289050)(reimpl::original<void*(*)(void*)>(0x1405f7020)(task->Force->Plan))) {
   float cost=static_cast<float>(Get_Type_Cost_VS(task->Type,nullptr));
   auto* plan=static_cast<Build_Signal_Data_ZN*>(task->Force->Plan);
   // The player-cost object is reached through the plan's +0x88 field.
   struct Cost_Plan { unsigned char Padding[0x88]; void* Cost; };
   static_assert(offsetof(Cost_Plan,Cost)==0x88);
   reimpl::original<void(*)(void*,float)>(0x1406939c0)(reinterpret_cast<Cost_Plan*>(plan)->Cost,cost);
  }
  break;
 case 3:
  if(!matches()) break;
  unregister(2); unregister(4); unregister(3); task->Changed=1; task->State=7;
  break;
 case 4:
  if(!matches()) break;
  unregister(2); unregister(4); unregister(3);
  Resolve_Target_State_UK(task,build->Target);
  break;
 case 6:
  Disconnect_Build_Signal_ZN(task->Object?static_cast<unsigned char*>(task->Object)+0x38:nullptr,self,6);
  break;
 case 5:
  if(task->Kind==4) { task->State=6; task->Changed=1; }
  else if(task->Kind==14) { task->State=3; task->Changed=1; }
  else if(task->Kind==19) {
   auto* command=static_cast<Build_Command_ZN*>(static_cast<void*>(task->Force));
   if(command) {
    // Signature from call site 140649f3d: rcx command, slot 4 returns type info.
    using Fn=Type_Link_ZN*(*)(void*);
    bool compatible=false;
    for(auto* info=(*reinterpret_cast<Fn**>(command))[4](command);info;info=info->Parent)
     if(engine::lua::Type_Matches(info,0x140a44a40)) {compatible=true;break;}
    if(compatible && !reinterpret_cast<void*>(::tiny::Get_Qword_Field<0x120>(command))) {
     auto* mode=*engine::modes::Manager_Field<Build_Mode_ZN*,0x38>();
     auto* object=collision::Find_Object_By_Id(mode->Registry,static_cast<Build_Id_Data_ZN*>(other)->Id);
     void* script=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(command->Model));
     Retain_First_Target_And_Register_CP(command,Wrap_Game_Object_RP(object,script,1));
    }
   }
   task->State=20; task->Changed=1;
  }
  Disconnect_Build_Signal_ZN(task->Object?static_cast<unsigned char*>(task->Object)+0x38:nullptr,self,5);
  break;
 case 7:
  if(task->Target) {
   if(task->Target->Pending) ::leaf::Detach_Intrusive_Membership_BP(task->Target->Pending,self);
   task->Changed=1; task->State=15;
  }
  unregister(7);
  break;
 case 16: {
  void* object=sender?static_cast<unsigned char*>(sender)-0x38:nullptr;
  if(object!=task->Object) break;
  Disconnect_Build_Signal_ZN(object?static_cast<unsigned char*>(object)+0x38:nullptr,self,16);
  if(!task->Keep_Type) Remove_Type_From_Command_ZG(task->Force,GameObject_Get_Effective_Type_OV(task->Object));
  task->Object=nullptr; Cancel_Build_Task_UQ(task);
  break;
 }
 case 27: {
  void* object=sender?static_cast<unsigned char*>(sender)-0x38:nullptr;
  void* interface=object?static_cast<unsigned char*>(object)+0x38:nullptr;
  Disconnect_Build_Signal_ZN(interface,self,16); Disconnect_Build_Signal_ZN(interface,self,27);
  if(!task->Keep_Type) {
   auto* target=static_cast<Link28_ZN*>(Get_Target_Child_Value_UB(task->Force->Plan));
   auto* node=static_cast<Link50_ZN*>(static_cast<void*>(target->Next));
   auto* action=static_cast<Link38_ZN*>(node->Next);
   void* receiver=action->Next;
   // Signature from call site 14064a143: rcx receiver, rdx task object; slot 19.
   using Fn=void(*)(void*,void*); (*static_cast<Fn**>(receiver))[19](receiver,task->Object);
   Remove_Type_From_Command_ZG(task->Force,GameObject_Get_Effective_Type_OV(task->Object));
  }
  task->Object=nullptr; Cancel_Build_Task_UQ(task); break;
 }
 case 34:
  if(build && task->Id==build->Id) Cancel_Build_Task_UQ(task);
  break;
 default: break;
 }
 if(other&&engine::development::Background()&&engine::development::Environment("EAW_FORK_FRONTIER_RESTORE")=="1"){
  std::fprintf(stderr,"Fork AI fleet result handled: signal=%u kind=%u state=%u object=%u\n",signal,task->Kind,task->State,static_cast<Build_Id_Data_ZN*>(other)->Id);std::fflush(stderr);
 }
}
REIMPL_REPLACE(0x140649be0,leaf::Handle_Build_Task_Signal_ZN);
}

#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_bf/leaf_api_bf.hpp"
#include "game/leaf/leaf_xn/leaf_api_xn.hpp"
namespace {
struct Camera_Input_ZN {
 unsigned char Padding0[0x317]; std::uint8_t Toggle;
 unsigned char Padding318[0x30]; std::uint8_t Captured; std::uint8_t Spectator;
 std::uint8_t Selecting; unsigned char Padding34b[9]; std::int32_t View;
 unsigned char Padding358[0x24]; std::int32_t State;
 unsigned char Padding380[0x10]; float Cursor_X; float Cursor_Y; float Start_X; float Start_Y;
};
static_assert(offsetof(Camera_Input_ZN,Toggle)==0x317);
static_assert(offsetof(Camera_Input_ZN,Captured)==0x348);
static_assert(offsetof(Camera_Input_ZN,Spectator)==0x349);
static_assert(offsetof(Camera_Input_ZN,Selecting)==0x34a);
static_assert(offsetof(Camera_Input_ZN,View)==0x354);
static_assert(offsetof(Camera_Input_ZN,State)==0x37c);
static_assert(offsetof(Camera_Input_ZN,Cursor_X)==0x390);
static_assert(offsetof(Camera_Input_ZN,Cursor_Y)==0x394);
static_assert(offsetof(Camera_Input_ZN,Start_X)==0x398);
static_assert(offsetof(Camera_Input_ZN,Start_Y)==0x39c);
struct Camera_Input_Mode_ZN {
 void* Vtable; unsigned char Padding8[0x10]; void* Registry;
 unsigned char Padding20[0x80]; unsigned char Story[8];
 unsigned char Paddinga8[0x150]; std::int32_t Spectator_Id;
};
static_assert(offsetof(Camera_Input_Mode_ZN,Registry)==0x18);
static_assert(offsetof(Camera_Input_Mode_ZN,Story)==0xa0);
static_assert(offsetof(Camera_Input_Mode_ZN,Spectator_Id)==0x1f8);
struct Linked_Entry_ZN { unsigned char Padding[0x30]; std::int32_t Count; };
static_assert(offsetof(Linked_Entry_ZN,Count)==0x30);
struct Object_Id_ZN { unsigned char Padding[0x50]; std::int32_t Id; };
static_assert(offsetof(Object_Id_ZN,Id)==0x50);
}
namespace leaf {
bool Handle_Camera_Key_ZN(void* self,std::int32_t key) {
 auto* input=static_cast<Camera_Input_ZN*>(self);
 if(engine::ui::Has_Dialogs(engine::ui::Primary_GUI_Field<void,0>())) return false;
 if(input->Captured) return true;
 if(!input->Selecting && input->State) input->State=0;
 auto mode=[]() {return *engine::modes::Manager_Field<Camera_Input_Mode_ZN*,0x38>();};
 auto* current=mode(); if(!current) return false;
 // Signature from call site 1402cbd5c: rcx mode, slot 30, al predicate.
 using Active=bool(*)(void*);
 if(!(*reinterpret_cast<Active**>(current))[30](current)) {
  // Group flybys also start in galactic mode on key-up. Consume Escape
  // before the HUD can open options over a still-suspended command bar.
  if(key==VK_ESCAPE && input->Selecting && input->State==3 &&
     (*reinterpret_cast<Active**>(current))[31](current)) {
   Reset_State_Block(self);
   return true;
  }
  return false;
 }
 if(input->State==4) {
  if(key!=0x1b || !mode()) return false;
  Story_Handle_Esc_ZF(mode()->Story); return true;
 }
 switch(Find_Key_Binding_BZ(player_profile::Field<void>(&PlayerProfileClass::KeySettings),key)) {
 case 0x4d: {
  auto* selected_mode=mode();
  if(!input->Spectator) {
   const auto id=Current_Pointer_Field_4C(::players::Primary_Field<void>());
   auto* entry=reimpl::original<Linked_Entry_ZN*(*)(void*,std::int32_t)>(0x1402ad080)(mode()->Registry,id);
   if(!entry || entry->Count<=0) return false;
   auto* object=static_cast<Object_Id_ZN*>(Get_Cached_Linked_Object(entry,0));
   selected_mode->Spectator_Id=object->Id; input->Spectator=1;
  } else { selected_mode->Spectator_Id=-1; input->Spectator=0; }
  return true;
 }
 case 0x4e:
  if(input->State==3) {input->Toggle=1;return true;}
  return input->State==4;
 case 0x4f:
  if(input->State==2) {
   if(!*engine::config::Game_Constants_Field<std::uint8_t,0x15d2>()) return true;
   input->View=static_cast<std::int32_t>(static_cast<std::uint32_t>(input->View)+1);
   if(input->View>7) input->View=0;
   input->Selecting=0;
   if(Initialize_Selected_Camera_XN(self,mode(),input->View)) {input->State=2;input->Selecting=1;}
   return true;
  }
  if(!*engine::config::Game_Constants_Field<std::uint8_t,0x15d2>()) return true;
  current=mode(); if(!current) return true;
  // Signature from call sites 1402cbed2/1402cbee3: rcx mode, slot 28, eax mode kind.
  using Kind=std::int32_t(*)(void*);
  if((*reinterpret_cast<Kind**>(current))[28](current)!=2 && (*reinterpret_cast<Kind**>(current))[28](current)!=1) return true;
  if(!Initialize_Selected_Camera_XN(self,current,0)) return true;
  input->View=0; input->State=2; input->Selecting=1;
  {
   auto y=Read_Second_Of_Zeroed_Pair(); auto half_y=y/2;
   auto x=Read_First_Of_Zeroed_Pair(); auto half_x=x/2;
   (*reimpl::at<decltype(&SetCursorPos)>(reimpl::Import::USER32_SetCursorPos))(half_x,half_y);
   CURSORINFO cursor; cursor.cbSize=0x18;
   std::int32_t cursor_x=0,cursor_y=0;
   if((*reimpl::at<decltype(&GetCursorInfo)>(reimpl::Import::USER32_GetCursorInfo))(&cursor)) {cursor_x=cursor.ptScreenPos.x;cursor_y=cursor.ptScreenPos.y;}
   input->Cursor_X=static_cast<float>(cursor_x); input->Cursor_Y=static_cast<float>(cursor_y);
   input->Start_X=input->Cursor_X; input->Start_Y=input->Cursor_Y;
  }
  return true;
 default:
  if(input->State==1) return true;
  if(input->State==2 && input->View!=0) {
   if(key!=0x11) Reset_State_Block(self);
   return true;
  }
  if(input->State==0) return false;
  if(key!=0x1b) return false;
  Reset_State_Block(self); return true;
 }
}
REIMPL_REPLACE(0x1402cbd00,leaf::Handle_Camera_Key_ZN);
}

#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_hd/leaf_api_hd.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_tj/leaf_api_tj.hpp"
#include "game/leaf/leaf_vy/leaf_api_vy.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/leaf/leaf_wh/leaf_api_wh.hpp"
#include "game/leaf/leaf_yo/leaf_api_yo.hpp"
#include "game/leaf/leaf_yt/leaf_api_yt.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
namespace {
struct Production_Record_ZN {
 unsigned char Padding0[0x20]; void* Type; void* Object;
 unsigned char Padding30[8]; Build_Task_ZN* Task; float Cost;
 unsigned char Padding44[0x10]; std::uint32_t Category;
};
static_assert(offsetof(Production_Record_ZN,Type)==0x20);
static_assert(offsetof(Production_Record_ZN,Object)==0x28);
static_assert(offsetof(Production_Record_ZN,Task)==0x38);
static_assert(offsetof(Production_Record_ZN,Cost)==0x40);
static_assert(offsetof(Production_Record_ZN,Category)==0x54);
struct Production_Node_ZN { Production_Node_ZN* Previous; Production_Node_ZN* Next; void* Owner; Production_Record_ZN* Value; };
static_assert(offsetof(Production_Node_ZN,Next)==8);
static_assert(offsetof(Production_Node_ZN,Value)==0x18);
struct Production_List_ZN { unsigned char Padding0[8]; Production_Node_ZN Sentinel; unsigned char Padding28[8]; std::int32_t Count; };
static_assert(offsetof(Production_List_ZN,Sentinel)==8);
static_assert(offsetof(Production_List_ZN,Count)==0x30);
struct Production_Key_ZN { void* Type; void* Plan; std::uint64_t Value; };
static_assert(sizeof(Production_Key_ZN)==0x18);
struct Production_Queue_ZN {
 unsigned char Padding0[0x10]; Production_List_ZN* Queue; Build_Task_ZN* Active;
 std::uint32_t Active_Id; unsigned char Padding24[4]; void* Object; std::uint32_t Last_Frame;
 unsigned char Padding34[4]; game_stl::Vector<Production_Key_ZN> Keys;
 float Cost; std::uint32_t Category;
};
static_assert(offsetof(Production_Queue_ZN,Queue)==0x10);
static_assert(offsetof(Production_Queue_ZN,Active)==0x18);
static_assert(offsetof(Production_Queue_ZN,Active_Id)==0x20);
static_assert(offsetof(Production_Queue_ZN,Object)==0x28);
static_assert(offsetof(Production_Queue_ZN,Last_Frame)==0x30);
static_assert(offsetof(Production_Queue_ZN,Keys)==0x38);
static_assert(offsetof(Production_Queue_ZN,Cost)==0x50);
static_assert(offsetof(Production_Queue_ZN,Category)==0x54);
struct Frame_Mode_ZN { unsigned char Padding[0x10]; std::uint32_t Frame; };
static_assert(offsetof(Frame_Mode_ZN,Frame)==0x10);
struct Player_Index_ZN { unsigned char Padding[4]; std::uint32_t Id; };
static_assert(offsetof(Player_Index_ZN,Id)==4);
struct Player_Kind_ZN { unsigned char Padding[0x4c]; std::uint32_t Id; };
static_assert(offsetof(Player_Kind_ZN,Id)==0x4c);
struct Production_Plan_ZN { unsigned char Padding[0x68]; void* Key; std::uint32_t Frame; unsigned char Padding74[8]; float Remaining; };
static_assert(offsetof(Production_Plan_ZN,Key)==0x68);
static_assert(offsetof(Production_Plan_ZN,Frame)==0x70);
static_assert(offsetof(Production_Plan_ZN,Remaining)==0x7c);
struct Production_Force_Plan_ZN { unsigned char Padding[0x88]; Production_Plan_ZN* Plan; };
static_assert(offsetof(Production_Force_Plan_ZN,Plan)==0x88);
struct Production_Type_Id_ZN { unsigned char Padding[0xf0]; std::int32_t Id; };
static_assert(offsetof(Production_Type_Id_ZN,Id)==0xf0);
float Task_Cost_ZN(Build_Task_ZN* task) { return reimpl::original<float(*)(void*)>(0x1406490d0)(task); }
void Add_Production_Signal_ZN(void* sender,void* listener,std::uint32_t event) {
 leaf::Attach_Signal_If_Present_QP(statics::Signal_Generator(),sender,listener,static_cast<std::int32_t>(event));
}
}
namespace leaf {
void Update_Production_Queue_ZN(void* self,void* object) {
 auto* state=static_cast<Production_Queue_ZN*>(self);
 if(!state->Object) {
  state->Object=object;
  Add_Production_Signal_ZN(object?static_cast<unsigned char*>(object)+0x38:nullptr,self,3);
  object=state->Object; Add_Production_Signal_ZN(object?static_cast<unsigned char*>(object)+0x38:nullptr,self,4);
  object=state->Object; Add_Production_Signal_ZN(object?static_cast<unsigned char*>(object)+0x38:nullptr,self,14);
 }
 if(!state->Queue) return;
 Refund_Active_Task_YO(self);
 if(leaf::Entry_Absent_Or_Sub_Flag_Set_W(Get_Cached_Owner_Value_KR(state->Object))) return;
 auto* mode=*engine::modes::Manager_Field<Frame_Mode_ZN*,0x38>();
 auto frame=mode?mode->Frame:0;
 if(!(static_cast<float>(static_cast<std::int32_t>(frame-state->Last_Frame))>static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()))) return;
 state->Last_Frame=mode?mode->Frame:0;
 // Signature from call site 14053ce8d: rcx owner, edx=6, slot 2 returns interface.
 using Component=std::uintptr_t(*)(void*,std::uint32_t);
 auto interface=(*static_cast<Component**>(state->Object))[2](state->Object,6);
 state->Cost=Sum_Production_Intervals_CA(interface,state->Object,static_cast<std::int32_t>(state->Category));
 auto* queue=state->Queue; auto* sentinel=&queue->Sentinel; auto* node=sentinel->Next;
 auto* pending=static_cast<game_stl::Vector<Production_Record_ZN*>*>(engine::production::Pending_Records());
 auto affordable=[&](Build_Task_ZN* task,bool budget) {
  return Can_Produce_Type_WC(Get_Force_Plan_Player_SB(task),task->Type,state->Object,static_cast<std::uint8_t>(budget),1,nullptr,nullptr);
 };
 auto retire=[&](Production_Node_ZN*& current) {
  auto* record=current->Value;
  Reset_Record_Sentinel_SA(record);
  Production_Record_ZN* saved=current->Value;
  if(pending->Last!=pending->End) { *pending->Last=saved; ++pending->Last; }
  else Insert_Qword_Vector_TB(pending,pending->Last,reinterpret_cast<const std::uint64_t*>(&saved));
  if(current->Value) { void* value=current->Value;current=current->Next;Detach_Intrusive_Membership_BP(queue,value); }
 };
 while(node!=sentinel) {
  auto* record=node->Value;auto* task=record->Task;
  if(static_cast<double>(record->Cost)>=0.0) {
   if(Check_Plan_Relationship_TJ(record,state->Object) && !reimpl::original<bool(*)(void*)>(0x140695780)(node->Value)) {
    float cost=Task_Cost_ZN(task);
    if(state->Cost>cost) {retire(node);continue;}
   } else {retire(node);continue;}
  }
  if(Flag62_Zero_Or_Global_Byte(Get_Force_Plan_Player_SB(task))) {
   if(affordable(task,false)) {
    float cost=Task_Cost_ZN(task);
    state->Cost+=Max_Float_ZN(Slot2_Child_Or_Scaled_890(task->Type,state->Object),cost);
    node=node->Next;continue;
   }
  } else {
   float cost=Task_Cost_ZN(task);
   if(static_cast<double>(cost)!=0.0) {node=node->Next;continue;}
   if(affordable(task,true)) {
    state->Cost+=Slot2_Child_Or_Scaled_890(task->Type,state->Object);
    node=node->Next;continue;
   }
  }
  record=node->Value;
  if(!(0.0>static_cast<double>(record->Cost))) {retire(node);continue;}
  Remove_Type_From_Command_ZG(task->Force,task->Type);
  node=node->Next; Cancel_Build_Task_UQ(task);
 }
 for(std::uint32_t i=0;i<static_cast<std::uint64_t>(pending->Last-pending->First);++i) {
  auto* record=pending->First[i];
  if(record->Object!=state->Object || record->Category!=state->Category) continue;
  Set_Member_Registry_Scale_RZ(record);
  Prepend_Intrusive_Membership_BS(state->Queue,pending->First[i],1);
  auto* task=pending->First[i]->Task;
  if(Flag62_Zero_Or_Global_Byte(Get_Force_Plan_Player_SB(task))) {
   auto* saved=pending->First; float cost=Task_Cost_ZN(saved[i]->Task);
   state->Cost+=Max_Float_ZN(Slot2_Child_Or_Scaled_890(saved[i]->Type,state->Object),cost);
  } else if(static_cast<double>(Task_Cost_ZN(task))==0.0) state->Cost+=Slot2_Child_Or_Scaled_890(pending->First[i]->Type,state->Object);
  auto* remove=pending->First+i;
  std::memmove(remove,remove+1,static_cast<std::size_t>(pending->Last-(remove+1))*sizeof(*remove)); --pending->Last;
  break;
 }
 for(std::uint32_t i=0;i<static_cast<std::uint64_t>(pending->Last-pending->First);++i) {
  auto* record=pending->First[i];
  // +0x7c belongs to the task's flag, stored as the first byte of Padding7c.
  if(record->Task->Ready && record->Category==state->Category) {
   auto* player=static_cast<Player_Kind_ZN*>(Get_Force_Plan_Player_SB(record->Task));
   auto* owner=static_cast<Player_Index_ZN*>(Get_Cached_Owner_Value_KR(state->Object));
   if(owner->Id==player->Id) Consider_Production_Candidate_WH(pending->First[i],state->Object,0,0);
  }
 }
 if(state->Active_Id!=0xffffffff || !state->Queue->Count) return;
 queue=state->Queue;sentinel=&queue->Sentinel;node=sentinel->Next;
 Production_Node_ZN* chosen=node;bool found=false;
 float best=(0x1.bc16d6p+59f); // verified FLT_MAX
 for(;node!=sentinel;node=node->Next) {
  auto* task=node->Value->Task;
  if(!Flag62_Zero_Or_Global_Byte(Get_Force_Plan_Player_SB(task)) && static_cast<double>(Task_Cost_ZN(task))>0.0) continue;
  if(!affordable(task,false)) continue;
  auto* plan=static_cast<Production_Force_Plan_ZN*>(task->Force->Plan)->Plan;
  float remaining=plan->Remaining-static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>()-static_cast<std::int32_t>(plan->Frame))/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
  remaining-=Slot2_Child_Or_Scaled_890(task->Type,state->Object);
  if(best>remaining) {best=remaining;chosen=node;found=true;}
 }
 if(!found) return;
 auto* task=chosen->Value->Task;
 if(state->Active!=task) {
  if(state->Active) {
   // Signature from call site 14053d38a: rcx task+30, RefCount Release slot 1.
   using Fn=void(*)(void*);void* ref=static_cast<unsigned char*>(static_cast<void*>(state->Active))+0x30;(*static_cast<Fn**>(ref))[1](ref);
  }
  state->Active=task;
  if(task) {
   // Signature from call site 14053d39e: rcx task+30, RefCount AddRef slot 0.
   using Fn=void(*)(void*);void* ref=static_cast<unsigned char*>(static_cast<void*>(task))+0x30;(*static_cast<Fn**>(ref))[0](ref);
  }
 }
 state->Active_Id=engine::production::Next_Queue_Request_ID()++;
 task=state->Active;
 if(task) {
  auto count=static_cast<std::int32_t>(state->Keys.Last-state->Keys.First);
  for(std::int32_t i=0;i<count;++i) {
   auto* key=state->Keys.First+i;
   if(key->Type && key->Type==task->Type) {
    auto* plan=static_cast<Production_Force_Plan_ZN*>(task->Force->Plan)->Plan;
    if(key->Plan==plan->Key) {key->Type=nullptr;key->Plan=nullptr;break;}
   }
  }
 }
 Set_Goal_Target_VY(state->Active,state->Object,state->Active_Id);
 // Original event storage rsp+40..a0 is 0x60 bytes; constructor sets the base.
 ProductionEventClass event;
 auto* type=static_cast<Production_Type_Id_ZN*>(static_cast<void*>(state->Active->Type));
 auto* owner=static_cast<Object_Id_ZN*>(state->Object);
 Store_Record_0x48_To_0x5c(&event,type->Id,owner->Id,static_cast<std::int32_t>(state->Active_Id),0,-1,-1);
 event.PlayerID=static_cast<Player_Kind_ZN*>(Get_Force_Plan_Player_SB(state->Active))->Id;
 Process_Tactical_Production_YT(&event);
}
REIMPL_REPLACE(0x14053cd60,leaf::Update_Production_Queue_ZN);
}

#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_sk/leaf_api_sk.hpp"
#include "game/leaf/leaf_zb/leaf_api_zb.hpp"
#include "game/leaf/leaf_xo/leaf_api_xo.hpp"
#include "game/leaf/leaf_ra/leaf_api_ra.hpp"
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
#include "game/leaf/leaf_ul/leaf_api_ul.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_lz/leaf_api_lz.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
namespace {
struct Summary_Faction_ZN {
 unsigned char Padding0[0x10b]; std::uint8_t Show_Bounty;
 unsigned char Padding10c[0x2d44]; game_stl::String Win_Image;
 game_stl::String Lose_Image; game_stl::String Space_Win_Image; game_stl::String Space_Lose_Image;
};
static_assert(offsetof(Summary_Faction_ZN,Show_Bounty)==0x10b);
static_assert(offsetof(Summary_Faction_ZN,Win_Image)==0x2e50);
static_assert(offsetof(Summary_Faction_ZN,Lose_Image)==0x2e70);
static_assert(offsetof(Summary_Faction_ZN,Space_Win_Image)==0x2e90);
static_assert(offsetof(Summary_Faction_ZN,Space_Lose_Image)==0x2eb0);
struct Summary_Player_ZN {
 unsigned char Padding0[0x4c]; std::int32_t Id;
 unsigned char Padding50[0x18]; Summary_Faction_ZN* Faction;
 unsigned char Padding70[0x3e4]; std::int32_t Bounty;
};
static_assert(offsetof(Summary_Player_ZN,Id)==0x4c);
static_assert(offsetof(Summary_Player_ZN,Faction)==0x68);
static_assert(offsetof(Summary_Player_ZN,Bounty)==0x454);
struct Summary_Type_ZN {
 unsigned char Padding0[0x13]; std::uint8_t Hero;
 unsigned char Padding14[0xe4]; char Name[0x48]; game_stl::WString Display_Name;
 unsigned char Padding160[0x718]; std::int32_t Cost;
};
static_assert(offsetof(Summary_Type_ZN,Hero)==0x13);
static_assert(offsetof(Summary_Type_ZN,Name)==0xf8);
static_assert(offsetof(Summary_Type_ZN,Display_Name)==0x140);
static_assert(offsetof(Summary_Type_ZN,Cost)==0x878);
struct Killed_Type_ZN { Summary_Type_ZN* Type; std::int32_t Player; std::uint32_t Padding; };
static_assert(sizeof(Killed_Type_ZN)==0x10);
struct Killed_Vector_ZN { Killed_Type_ZN* First; Killed_Type_ZN* Last; };
static_assert(offsetof(Killed_Vector_ZN,First)==0);
static_assert(offsetof(Killed_Vector_ZN,Last)==8);
struct Type_Count_ZN { Summary_Type_ZN* Type; std::int32_t Count; std::uint32_t Padding; };
static_assert(offsetof(Type_Count_ZN,Type)==0);
static_assert(offsetof(Type_Count_ZN,Count)==8);
static_assert(sizeof(Type_Count_ZN)==0x10);
struct Summary_Tree_Node_ZN {
 Summary_Tree_Node_ZN* Left; Summary_Tree_Node_ZN* Parent; Summary_Tree_Node_ZN* Right;
 std::uint8_t Color; std::uint8_t Sentinel; unsigned char Padding1a[6];
 Summary_Type_ZN* Type; std::uint32_t Count; unsigned char Padding2c[4];
};
static_assert(sizeof(Summary_Tree_Node_ZN)==0x30);
static_assert(offsetof(Summary_Tree_Node_ZN,Left)==0);
static_assert(offsetof(Summary_Tree_Node_ZN,Parent)==8);
static_assert(offsetof(Summary_Tree_Node_ZN,Right)==0x10);
static_assert(offsetof(Summary_Tree_Node_ZN,Color)==0x18);
static_assert(offsetof(Summary_Tree_Node_ZN,Sentinel)==0x19);
static_assert(offsetof(Summary_Tree_Node_ZN,Type)==0x20);
static_assert(offsetof(Summary_Tree_Node_ZN,Count)==0x28);
struct Summary_Tree_ZN {
 Summary_Tree_Node_ZN* Head; std::uint64_t Size;
 Summary_Tree_ZN();
 ~Summary_Tree_ZN() {reimpl::original<void(*)(void*)>(0x14008c770)(this);}
};
static_assert(offsetof(Summary_Tree_ZN,Head)==0);
static_assert(offsetof(Summary_Tree_ZN,Size)==8);
struct Summary_Insert_Result_ZN { Summary_Tree_Node_ZN* Node; std::uint8_t Inserted; unsigned char Padding[7]; };
static_assert(offsetof(Summary_Insert_Result_ZN,Node)==0);
static_assert(offsetof(Summary_Insert_Result_ZN,Inserted)==8);
struct Object_Array_ZN { unsigned char Padding0[8]; void** Data; std::int32_t Count; };
static_assert(offsetof(Object_Array_ZN,Data)==8);
static_assert(offsetof(Object_Array_ZN,Count)==0x10);
struct Unit_Array_ZN { unsigned char Padding[0x10]; void** Data; std::int32_t Count; };
static_assert(offsetof(Unit_Array_ZN,Data)==0x10);
static_assert(offsetof(Unit_Array_ZN,Count)==0x18);
struct Summary_Unit_ZN {
 void* Vtable; unsigned char Padding8[0x48]; std::uint32_t Id; unsigned char Padding54[4]; std::int32_t Owner;
 unsigned char Padding5c[0x2c]; unsigned char Position[0x10];
 unsigned char Padding98[0x200]; void* Type;
 unsigned char Padding2a0[0x100]; std::uint8_t Flags;
};
static_assert(offsetof(Summary_Unit_ZN,Id)==0x50);
static_assert(offsetof(Summary_Unit_ZN,Owner)==0x58);
static_assert(offsetof(Summary_Unit_ZN,Type)==0x298);
static_assert(offsetof(Summary_Unit_ZN,Flags)==0x3a0);
struct Summary_Group_ZN { unsigned char Padding[0x58]; std::int32_t Owner; unsigned char Padding5c[0x64]; Unit_Array_ZN* Units; };
static_assert(offsetof(Summary_Group_ZN,Owner)==0x58);
static_assert(offsetof(Summary_Group_ZN,Units)==0xc0);
struct Summary_Mode_ZN { unsigned char Padding[0x18]; void* Registry; };
static_assert(offsetof(Summary_Mode_ZN,Registry)==0x18);
// Game-owned strings: automatic cleanup mirrors the original string unwind
// states, without using the DLL's std::string allocator.
struct Summary_String_ZN {
 game_stl::String Text;
 Summary_String_ZN() { Text.Pointer=nullptr;game_stl::Construct_Empty(&Text); }
 explicit Summary_String_ZN(const char* va):Summary_String_ZN() {const char* text=va;leaf::Assign_String_TA(&Text,text,std::strlen(text));}
 ~Summary_String_ZN() {game_stl::Tidy(&Text);}
 const std::string* native() const {return reinterpret_cast<const std::string*>(&Text);}
 Summary_String_ZN(const Summary_String_ZN&)=delete;
};
struct Summary_WString_ZN {
 game_stl::WString Text;
 Summary_WString_ZN() {Text.Pointer=nullptr;Text.Size=0;Text.Capacity=7;}
 explicit Summary_WString_ZN(const wchar_t* text):Summary_WString_ZN() {leaf::Assign_Wide_Text_TC(&Text,text,std::wcslen(text));}
 ~Summary_WString_ZN() {game_stl::Tidy(&Text);}
 void assign(const game_stl::WString* source) {if(&Text!=source)leaf::Assign_Wide_Text_TC(&Text,source->c_str(),source->Size);}
 const std::wstring* native() const {return reinterpret_cast<const std::wstring*>(&Text);}
 Summary_WString_ZN(const Summary_WString_ZN&)=delete;
};
void* Summary_Dialog_ZN() {return engine::ui::Primary_GUI_Field<void,0>();}
std::int32_t Summary_Dialog_Id_ZN() {return engine::ui::Battle_End().Dialog;}
void Summary_Text_ZN(const char* control,const game_stl::WString& text) {
 Summary_WString_ZN copy(text.c_str()); Summary_String_ZN key(control);
 const auto* color=static_cast<float*>(engine::graphics::Palette_Color(1));
 leaf::Set_Gadget_Text_Color_By_Name_BS(Summary_Dialog_ZN(),Summary_Dialog_Id_ZN(),key.native(),copy.native(),color);
}
void Summary_Visible_ZN(const char* control,std::uint8_t visible) {
 Summary_String_ZN key(control);leaf::Set_Gadget_Visible_NY(Summary_Dialog_ZN(),Summary_Dialog_Id_ZN(),key.native(),visible);
}
void Summary_Action_ZN(const char* control,std::uintptr_t function) {
 Summary_String_ZN key(control);
 // The named-control helpers have (dialog,id,key) signatures; their slot
 // dispatch occurs in those already-recovered routines.
 reimpl::original<std::uintptr_t(*)(void*,std::int32_t,const std::string*)>(function)(Summary_Dialog_ZN(),Summary_Dialog_Id_ZN(),key.native());
}
void Summary_Action_ZN(const char* control,engine::ui::Named_Custom_Image_Action action) {
 Summary_String_ZN key(control);
 action(Summary_Dialog_ZN(),Summary_Dialog_Id_ZN(),key.native());
}
void Summary_Image_ZN(const Summary_String_ZN& key,const game_stl::String& image,bool byte_color) {
 float color[4];
 if(byte_color) engine::graphics::Color_Constructor<void*(*)(void*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(color,255,255,255,255);
 else engine::graphics::Color_Set<void*(*)(void*,float,float,float,float)>(color,1,1,1,1);
 leaf::Set_Gadget_Image_By_Name_BS(Summary_Dialog_ZN(),Summary_Dialog_Id_ZN(),key.native(),reinterpret_cast<const std::string*>(&image),color,2,1);

}
void Summary_Image_ZN(const char* control,const game_stl::String& image) {Summary_String_ZN key(control);Summary_Image_ZN(key,image,false);}
void Summary_Scroll_ZN(const char* control,std::uint32_t count,std::int32_t& offset,std::int32_t& limit) {
 if(count<=12) {Summary_Action_ZN(control,0x1401c29e0);Summary_Visible_ZN(control,0);return;}
 Summary_Action_ZN(control,0x1401c2a40);Summary_Visible_ZN(control,1);
 float ratio=static_cast<float>(offset)/static_cast<float>(static_cast<std::int32_t>(count-12));
 limit=count-12;
 {Summary_String_ZN key(control);engine::ui::Set_Named_Slider_Mode(Summary_Dialog_ZN(),Summary_Dialog_Id_ZN(),key.native(),1);}
 {Summary_String_ZN key(control);engine::ui::Set_Named_Slider_Steps(Summary_Dialog_ZN(),Summary_Dialog_Id_ZN(),key.native(),static_cast<float>(limit));}
 {Summary_String_ZN key(control);engine::ui::Set_Named_Slider_Progress(Summary_Dialog_ZN(),Summary_Dialog_Id_ZN(),key.native(),ratio);}
}
Summary_Tree_ZN::Summary_Tree_ZN() {
 Size=0;Head=static_cast<Summary_Tree_Node_ZN*>(game_stl::Game_New(0x30));
 Head->Left=Head;Head->Parent=Head;Head->Right=Head;Head->Color=1;Head->Sentinel=1;
}
void Summarize_Type_ZN(Summary_Tree_ZN* tree,Summary_Type_ZN* type) {
 Type_Count_ZN value;value.Type=type;value.Count=1;
 Summary_Insert_Result_ZN result;
 leaf::Insert_Wide_Name_SK(tree,&result,&value);
 if(!result.Inserted) ++result.Node->Count;
}
}
namespace leaf {
std::uint32_t Populate_Battle_Summary_ZN(std::int32_t battle_kind,std::int32_t player_id,void* planet) {
 auto* player=static_cast<Summary_Player_ZN*>(Current_Pointer(::players::Primary_Field<void>()));
 if(engine::ui::Battle_End().Results) {
  void* network=*engine::simulation::Auto_Resolve_Field<void*,0x0>();
  // Signature from call site 140089037: rcx receiver, rdx vtable scratch; slot 10, eax id.
  using Fn=std::int32_t(*)(void*);player_id=(*static_cast<Fn**>(network))[10](network);
 }
 auto* opponent=static_cast<Summary_Player_ZN*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),player_id));
 const auto local_id=player->Id;
 Summary_WString_ZN text;
 if(planet) text.assign(&static_cast<Summary_Type_ZN*>(planet)->Display_Name);
 else Assign_Wide_Text_TC(&text.Text,L"",0);
 Summary_Text_ZN("IDC_BATTLE_END_PLANET_STATIC",text.Text);
 Summary_String_ZN victory_image;
 const bool won=Flag_Table_Is_Clear(opponent,local_id);
 Summary_Player_ZN* other=opponent;
 if(won) {
  other=static_cast<Summary_Player_ZN*>(First_Player_With_Flag_OS(player));
  text.assign(static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_WIN_BATTLE")));
  Summary_Text_ZN("IDC_TITLE_STATIC",text.Text);
  auto* image=battle_kind==1?&player->Faction->Space_Win_Image:&player->Faction->Win_Image;
  Assign_String_TA(&victory_image.Text,image->c_str(),image->Size);
 } else {
  text.assign(static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_LOST_BATTLE")));
  Summary_Text_ZN("IDC_TITLE_STATIC",text.Text);
  auto* image=battle_kind==1?&player->Faction->Space_Lose_Image:&player->Faction->Lose_Image;
  Assign_String_TA(&victory_image.Text,image->c_str(),image->Size);
  // Statistics retain the opposing player on the loss path.
 }
 Queue_Player_Transition_UT(engine::modes::Manager_Field<void,0x0>(),opponent,won?other:player);
 if(planet) {
  auto* mode=*engine::modes::Manager_Field<Summary_Mode_ZN*,0x38>();
  auto* objects=reimpl::original<Object_Array_ZN*(*)(void*,void*,std::uint32_t)>(0x1402a87d0)(mode->Registry,planet,0);
  if(objects && objects->Count && objects->Data[0]) Int32_2F4_Of_Sub_B8_Or_Minus1(objects->Data[0]);
 }
 if(player->Bounty>0 || player->Faction->Show_Bounty) {
  text.assign(static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_SUMMARY_BOUNTY_COLLECTED")));
  wchar_t buffer[0xac];Format_Wide_Counted_IY(buffer,0x80,text.Text.c_str(),player->Bounty);
  Assign_Wide_Text_TC(&text.Text,buffer,std::wcslen(buffer));Summary_Text_ZN("IDC_STATIC_BOUNTY",text.Text);Summary_Visible_ZN("IDC_STATIC_BOUNTY",1);
 } else Summary_Visible_ZN("IDC_STATIC_BOUNTY",0);
 Summary_Image_ZN("IDC_BATTLE_VICTORY_IMAGE",victory_image.Text);
 {Summary_String_ZN arrow("i_tree_arrow_right.tga");Summary_Image_ZN("IDC_RIGHT_ARROW1",arrow.Text);}Summary_Action_ZN("IDC_RIGHT_ARROW1",&engine::ui::Clear_Named_Custom_Image_Border_Color);
 {Summary_String_ZN arrow("i_tree_arrow_right.tga");Summary_Image_ZN("IDC_RIGHT_ARROW2",arrow.Text);}Summary_Action_ZN("IDC_RIGHT_ARROW2",&engine::ui::Clear_Named_Custom_Image_Border_Color);
 float hours=(static_cast<float>(static_cast<std::uint64_t>(*engine::modes::Manager_Field<std::uint32_t,0x1ec>()))/1000.0f)/(60.0f*60.0f);
 hours=Max_Float_ZN(0.0f,hours);if(engine::ui::Battle_End().Results) hours=0.0f;
 auto h=Truncate_Float_ZN(std::floor(hours));
 float minutes=(hours-static_cast<float>(h))*60.0f;
 auto m=Truncate_Float_ZN(std::floor(minutes));
 auto seconds=Truncate_Float_ZN(std::floor((minutes-static_cast<float>(m))*60.0f));
 Summary_WString_ZN duration;
 Format_Wide_String_TZ(&duration.Text,L" %02d:%02d:%02d",h,m,seconds);
 text.assign(static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_BATTLE_TIME")));
 {
  const auto left=text.Text.Size,right=duration.Text.Size;
  if(right>0x7ffffffffffffffeull-left) leaf::Throw_Vector_Too_Long_RW();
  game_stl::WString joined;joined.Pointer=nullptr;joined.Size=left+right;joined.Capacity=7;
  wchar_t* destination=joined.Buffer;
  if(joined.Size>7) {
   joined.Capacity=joined.Size|7;
   if(joined.Capacity>=0x7fffffffffffffff) joined.Capacity=0x7ffffffffffffffe;
   else if(joined.Capacity<10) joined.Capacity=10;
   destination=static_cast<wchar_t*>(leaf::Allocate_Count_Wchars_IY(&joined,joined.Capacity+1));joined.Pointer=destination;
  }
  std::memmove(destination,text.Text.c_str(),left*2);std::memmove(destination+left,duration.Text.c_str(),right*2);destination[joined.Size]=0;
  game_stl::Tidy(&text.Text);std::memcpy(&text.Text,&joined,0x20);
 }
 Summary_Text_ZN("IDC_TIME_STATIC",text.Text);
 float own_cost=0,enemy_cost=0;
 auto* killed=static_cast<Killed_Vector_ZN*>(Get_Tactical_Killed_List_XO(statics::Quit_Handler_Singleton()));
 Summary_Tree_ZN own_heroes,enemy_heroes;
 reimpl::original<void(*)(void*)>(0x14008cac0)(&engine::ui::Battle_Summary_Lists().Trees[0]);
 reimpl::original<void(*)(void*)>(0x14008cac0)(&engine::ui::Battle_Summary_Lists().Trees[1]);
 for(std::uint32_t i=0;i<static_cast<std::uint64_t>(killed->Last-killed->First);++i) {
  const auto id=player->Id;auto* type=killed->First[i].Type;auto owner=killed->First[i].Player;auto cost=type->Cost;
  const bool relevant=owner==id || reimpl::original<bool(*)(void*,std::int32_t)>(0x1402824d0)(player,owner);
  if(engine::development::Trace_Battle_Scoring())
   std::fprintf(stderr,"Fork scoring filter: local=%d owner=%d relevant=%d cost=%d hero=%d type=%s\n",id,owner,int(relevant),cost,int(type->Hero),engine::development::Scoring_Type_Name(type));
  if(!relevant) continue;
  if(cost<1) {Debug_Printf("Skipping '%s' in BattleEndDialog; cost is %d\012",type->Name,cost);continue;}
  float value=Get_Type_Scaled_Value_MC(type);if(owner==id)own_cost+=value;else enemy_cost+=value;
  auto* tree=type->Hero?(owner==id?&own_heroes:&enemy_heroes):reinterpret_cast<Summary_Tree_ZN*>(&engine::ui::Battle_Summary_Lists().Trees[owner==id?0:1]);
  Summarize_Type_ZN(tree,type);
 }
 auto statistic=[&](Summary_Player_ZN* whom,const char* control) {
  Summary_String_ZN key(control);
  engine::ai::Scoring_Stat stat(statics::Quit_Handler_Singleton(),whom,key.Text,engine::ui::Battle_End().Results==nullptr);
  const auto loss=stat.Loss();
  if(engine::development::Trace_Battle_Scoring()) {
   if(loss) std::fprintf(stderr,"Fork scoring loss: control=%s type=number valid=1 value=%.17g\n",control,*stat.Number());
   else std::fprintf(stderr,"Fork scoring loss: control=%s type=%s valid=0 value=-\n",control,stat.Type());
  }
  return loss;
 };
 // Preserve the original player-id order. A missing opponent has no score.
 std::optional<std::int32_t> yours,theirs;
 if(!other || player->Id<other->Id) {yours=statistic(player,"IDC_YOUR_LOSS_VAL_STATIC");theirs=statistic(other,"IDC_ENEMY_LOSS_VAL_STATIC");}
 else {theirs=statistic(other,"IDC_ENEMY_LOSS_VAL_STATIC");yours=statistic(player,"IDC_YOUR_LOSS_VAL_STATIC");}
 float cost_scale=reimpl::original<float(*)(void*)>(0x14028aaf0)(engine::modes::Manager_Field<void,0x0>());
 enemy_cost*=cost_scale;own_cost*=cost_scale;
 Summary_WString_ZN unused;
 auto show_loss=[&](const char* id,std::optional<std::int32_t> value) {
  if(value) Format_Wide_String_TZ(&text.Text,L"%d",*value);
  else Assign_Wide_Text_TC(&text.Text,L"",0);
  Summary_Text_ZN(id,text.Text);
 };
 show_loss("IDC_YOUR_LOSS_VAL_STATIC",yours);
 show_loss("IDC_ENEMY_LOSS_VAL_STATIC",theirs);
 engine::ui::Battle_Summary_Lists().Offset[0]=0;engine::ui::Battle_Summary_Lists().Offset[1]=0;
 Summary_Scroll_ZN("IDC_YOUR_SCROLLBAR",static_cast<std::uint32_t>(engine::ui::Battle_Summary_Lists().Trees[0].Size),engine::ui::Battle_Summary_Lists().Offset[0],engine::ui::Battle_Summary_Lists().Limit[0]);
 Summary_Scroll_ZN("IDC_ENEMY_SCROLLBAR",static_cast<std::uint32_t>(engine::ui::Battle_Summary_Lists().Trees[1].Size),engine::ui::Battle_Summary_Lists().Offset[1],engine::ui::Battle_Summary_Lists().Limit[1]);
 auto heroes=[&](Summary_Tree_ZN& tree,const char* format) {
  auto* node=tree.Head->Left;
  for(std::uint32_t i=0;i<5;++i) {
   Summary_String_ZN key;Format_String_UA(&key.Text,format,i);
   if(node==tree.Head) {
    engine::ui::Clear_Named_Custom_Image_Tint(Summary_Dialog_ZN(),Summary_Dialog_Id_ZN(),key.native());
    Invoke_Named_Control_Slot12_RD(Summary_Dialog_ZN(),Summary_Dialog_Id_ZN(),key.native());
    Set_Gadget_Visible_NY(Summary_Dialog_ZN(),Summary_Dialog_Id_ZN(),key.native(),0);
    Summary_WString_ZN label;Construct_Wide_Text_TZ(&label.Text,L"");
    engine::ui::Set_Named_Custom_Image_Caption(Summary_Dialog_ZN(),Summary_Dialog_Id_ZN(),key.native(),&label.Text);
   } else {
    float color[4];engine::graphics::Color_Constructor<void*(*)(void*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(color,255,255,255,255);
    Summary_String_ZN image;reimpl::original<void*(*)(void*,void*)>(0x14008ca80)(node->Type,&image.Text);
    Set_Gadget_Image_By_Name_BS(Summary_Dialog_ZN(),Summary_Dialog_Id_ZN(),key.native(),image.native(),color,2,1);
    game_stl::Tidy(&image.Text); // image's destructor sees an empty string.

    engine::ui::Clear_Named_Custom_Image_Border_Color(Summary_Dialog_ZN(),Summary_Dialog_Id_ZN(),key.native());
    Named_Control_Slot11_RA(Summary_Dialog_ZN(),Summary_Dialog_Id_ZN(),key.native());
    Set_Gadget_Visible_NY(Summary_Dialog_ZN(),Summary_Dialog_Id_ZN(),key.native(),1);
    auto count=node->Count;Summary_WString_ZN label;Construct_Wide_Text_TZ(&label.Text,L"");
    if(static_cast<std::int32_t>(count)>1)Format_Wide_String_TZ(&label.Text,L"x%d",count);
    engine::ui::Set_Named_Custom_Image_Caption(Summary_Dialog_ZN(),Summary_Dialog_Id_ZN(),key.native(),&label.Text);
    Summary_Tree_Node_ZN* previous;reimpl::original<void*(*)(void*,void*,std::uint32_t)>(0x14008c7d0)(&node,&previous,0);
   }
  }
 };
 heroes(own_heroes,"IDC_YOUR_HERO%d");heroes(enemy_heroes,"IDC_ENEMY_HERO%d");
 Refresh_Battle_Units_UL();
 if(engine::development::Trace_Battle_Scoring()) {
  const auto& lists=engine::ui::Battle_Summary_Lists();
  std::fprintf(stderr,"Fork scoring summary: local=%d won=%d own=%llu enemy=%llu\n",local_id,int(won),lists.Trees[0].Size,lists.Trees[1].Size);
 }
 float total=enemy_cost+own_cost,percentage=0;
 if(total>0.0f)percentage=(enemy_cost*100.0f)/total;
 percentage=reimpl::original<float(*)(float,float,float)>(0x14008c530)(percentage,0,100);
 Format_Wide_String_TZ(&text.Text,L"%d%%",Truncate_Float_ZN(std::floor(percentage+0.5f)));
 {auto* data=reimpl::original<const wchar_t*(*)(void*)>(0x14008cab0)(&text.Text);Summary_WString_ZN copy;Construct_Wide_Text_TZ(&copy.Text,data);Summary_String_ZN key;Construct_C_String_TY(&key.Text,"IDC_EFFICIENCY_STATIC");auto* color=static_cast<float*>(engine::graphics::Palette_Color(1));Set_Gadget_Text_Color_By_Name_BS(Summary_Dialog_ZN(),Summary_Dialog_Id_ZN(),key.native(),copy.native(),color);}
 Format_Wide_String_TZ(&text.Text,L"%d%%",Truncate_Float_ZN(std::floor((100.0f-percentage)+0.5f)));
 {auto* data=reimpl::original<const wchar_t*(*)(void*)>(0x14008cab0)(&text.Text);Summary_WString_ZN copy;Construct_Wide_Text_TZ(&copy.Text,data);Summary_String_ZN key;Construct_C_String_TY(&key.Text,"IDC_EFFICIENCY_STATIC2");auto* color=static_cast<float*>(engine::graphics::Palette_Color(1));Set_Gadget_Text_Color_By_Name_BS(Summary_Dialog_ZN(),Summary_Dialog_Id_ZN(),key.native(),copy.native(),color);}
 engine::ui::Battle_Summary_Lists().Invaders.Last=engine::ui::Battle_Summary_Lists().Invaders.First;
 engine::ui::Battle_Summary_Lists().Target=nullptr;engine::ui::Battle_Summary_Lists().Invade=0;
 if(Flag_Table_Is_Clear(opponent,local_id) && planet && battle_kind==2 && Get_Active_Mode_LZ(engine::modes::Manager_Field<void,0x0>())==0) {
  auto* mode=*engine::modes::Manager_Field<Summary_Mode_ZN*,0x38>();
  auto* objects=reimpl::original<Object_Array_ZN*(*)(void*,void*,std::uint32_t)>(0x1402a87d0)(mode->Registry,planet,0);
  if(objects && objects->Count)engine::ui::Battle_Summary_Lists().Target=objects->Data[0];
  auto* list=static_cast<Object_Array_ZN*>(::statics::Field_Subobject_Or_Null<0xb8, 0xc0>(engine::ui::Battle_Summary_Lists().Target));
  if(list && list->Count) for(std::int32_t i=0;i<list->Count;++i) {
   auto* group=static_cast<Summary_Group_ZN*>(list->Data[i]);
   if(!group || group->Owner!=player_id || !group->Units)continue;
   for(std::int32_t j=0;j<group->Units->Count;++j) {
    auto* unit=static_cast<Summary_Unit_ZN*>(group->Units->Data[j]);if(!unit)continue;
    // Signature from call site 14008b5b8: rcx unit, edx=5; slot 2, pointer result.
    using Fn=void*(*)(void*,std::uint32_t);
    if(!(*reinterpret_cast<Fn**>(unit))[2](unit,5))continue;
    if(!static_cast<Object_Array_ZN*>(static_cast<void*>(::gameobject::Get_Transport_Objects(reinterpret_cast<GameObjectClass*>(unit)))))continue;
    if(!static_cast<Object_Array_ZN*>(static_cast<void*>(::gameobject::Get_Transport_Objects(reinterpret_cast<GameObjectClass*>(unit))))->Count || (unit->Flags&0x40))continue;
    auto id=unit->Id;Append_Dword_UA(&engine::ui::Battle_Summary_Lists().Invaders,&id);
   }
  }
  auto* unit=static_cast<Summary_Unit_ZN*>(engine::ui::Battle_Summary_Lists().Target);
  if(!(Flag_B9_Or_Linked_2C8_Entry(unit->Type,unit)&0xff) || (unit && unit->Owner==local_id))engine::ui::Battle_Summary_Lists().Target=nullptr;
 }
 const char* caption;
 if(!reimpl::original<bool(*)(void*)>(0x14028b060)(engine::modes::Manager_Field<void,0x0>()) && !reimpl::original<bool(*)(void*)>(0x14028af80)(engine::modes::Manager_Field<void,0x0>()))caption="TEXT_BUTTON_RETURN_TO_GALACTIC";
 else caption="TEXT_BUTTON_CONTINUE";
 {
  Summary_String_ZN key;Construct_C_String_TY(&key.Text,"IDC_CONTINUE_BUTTON");
  auto* label=Find_Localized_Text_UP(localization::Master_As<void>(),caption);Set_Gadget_Text_NY(Summary_Dialog_ZN(),Summary_Dialog_Id_ZN(),key.native(),label);
 }
 return static_cast<std::uint32_t>(won);
}
REIMPL_REPLACE(0x140088fe0,leaf::Populate_Battle_Summary_ZN);
}
