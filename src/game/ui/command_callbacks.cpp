#include "command_callbacks.hpp"
#include "targeting_hud.hpp"
#include "game/leaf/leaf_to/leaf_api_to.hpp"
#include "game/leaf/leaf_tq/leaf_api_tq.hpp"
#include "game/leaf/leaf_vf/leaf_api_vf.hpp"
#include "game/leaf/leaf_acy/leaf_api_acy.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_vi/leaf_api_vi.hpp"
#include "game/leaf/leaf_xv/leaf_api_xv.hpp"
#include "game/leaf/leaf_xw/leaf_api_xw.hpp"
#include "game/leaf/leaf_abr/leaf_api_abr.hpp"
#include "game/leaf/leaf_yt/leaf_api_yt.hpp"
#include "game/leaf/leaf_lx/leaf_api_lx.hpp"
#include "game/leaf/leaf_zb/leaf_api_zb.hpp"
#include "game/leaf/leaf_ys/leaf_api_ys.hpp"
#include "game/leaf/leaf_ym/leaf_api_ym.hpp"
#include "game/leaf/leaf_pz/leaf_api_pz.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_qd/leaf_api_qd.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_uv/leaf_api_uv.hpp"
#include "game/leaf/leaf_xl/leaf_api_xl.hpp"
#include "game/leaf/leaf_vd/leaf_api_vd.hpp"
#include "game/leaf/leaf_abc/leaf_api_abc.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_tv/leaf_api_tv.hpp"
#include "game/leaf/leaf_tp/leaf_api_tp.hpp"
namespace engine::ui {
namespace {
void Select_Object(void* object,std::uint8_t notify){leaf::Select_Object_With_Modifiers_CW(Targeting_HUD(),object,notify);}
bool Select_Type(void* type,std::uint8_t notify){return leaf::Select_All_Of_Type_TV(Targeting_HUD(),type,notify);}
bool Select_Category(void* type,std::uint8_t notify){return leaf::Select_Matching_Category_TP(Targeting_HUD(),type,notify);}
void* Selection_Header(){return HUD_Field<void,0xb8>();}
}
const std::array<std::uintptr_t,31>& Command_Callbacks() noexcept {
 static const std::array<std::uintptr_t,31> callbacks={
  reinterpret_cast<std::uintptr_t>(&leaf::Command_Phase_Update_Callback),
  reinterpret_cast<std::uintptr_t>(&leaf::Command_Global_Pair_Callback),
  reinterpret_cast<std::uintptr_t>(&leaf::Begin_Object_Selection_TO),
  reinterpret_cast<std::uintptr_t>(&leaf::Post_Selection_Event_TQ),
  reinterpret_cast<std::uintptr_t>(&leaf::Show_Invade_Planet_Dialog_VF),
  reinterpret_cast<std::uintptr_t>(&leaf::Submit_Selection_Event_ACY),
  reinterpret_cast<std::uintptr_t>(&leaf::Pick_Global_Object_ST),
  reinterpret_cast<std::uintptr_t>(&leaf::Toggle_Game_Options_VI),
  reinterpret_cast<std::uintptr_t>(&Select_Object),
  reinterpret_cast<std::uintptr_t>(&leaf::Issue_Global_Escort_Order_XV),
  reinterpret_cast<std::uintptr_t>(&leaf::Post_Attack_Selection_XW),
  reinterpret_cast<std::uintptr_t>(&leaf::Issue_Global_Map_Move_ABR),
  reinterpret_cast<std::uintptr_t>(&leaf::Update_Buy_Dialog_YT),
  reinterpret_cast<std::uintptr_t>(&Select_Type),
  reinterpret_cast<std::uintptr_t>(&Select_Category),
  reinterpret_cast<std::uintptr_t>(&leaf::Command_Selection_Span_Callback),
  reinterpret_cast<std::uintptr_t>(&leaf::Command_Store_Dword_Callback),
  reinterpret_cast<std::uintptr_t>(&leaf::Query_Mode_When_Summary_Inactive_LX),
  reinterpret_cast<std::uintptr_t>(&leaf::Select_Global_Preview_Scenario_ZB),
  reinterpret_cast<std::uintptr_t>(&leaf::Issue_Global_Cursor_Target_YS),
  reinterpret_cast<std::uintptr_t>(&leaf::Clear_Global_Selection_YM),
  reinterpret_cast<std::uintptr_t>(&leaf::Set_Global_Mode_Request_PZ),
  reinterpret_cast<std::uintptr_t>(&leaf::Set_Scenario_Transition_UQ),
  reinterpret_cast<std::uintptr_t>(&leaf::Reset_Mode_Selection_QD),
  reinterpret_cast<std::uintptr_t>(&leaf::Set_Global_Sky_Selection_UR),
  reinterpret_cast<std::uintptr_t>(&leaf::Append_Cycle_Log_UV),
  reinterpret_cast<std::uintptr_t>(&leaf::Show_Planet_Information_XL),
  reinterpret_cast<std::uintptr_t>(&leaf::Initialize_Retreat_Dialog_VD),
  reinterpret_cast<std::uintptr_t>(&leaf::Dispatch_Global_Mouse_Command_ABC),
  reinterpret_cast<std::uintptr_t>(&Selection_Header),
  reinterpret_cast<std::uintptr_t>(&leaf::Command_Global_Flags_Callback)
 };return callbacks;
}
}
