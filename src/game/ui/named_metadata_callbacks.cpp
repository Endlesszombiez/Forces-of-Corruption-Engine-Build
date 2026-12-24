#include "named_metadata.hpp"
#include "command_bar_runtime.hpp"
#include "core/hook.hpp"
#include "game/modes/manager.hpp"
#include "game/render/galactic_camera.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_aac/leaf_api_aac.hpp"
#include "game/leaf/leaf_aak/leaf_api_aak.hpp"
#include "game/leaf/leaf_aal/leaf_api_aal.hpp"
#include "game/leaf/leaf_aao/leaf_api_aao.hpp"
#include "game/leaf/leaf_abb/leaf_api_abb.hpp"
#include "game/leaf/leaf_abo/leaf_api_abo.hpp"
#include "game/leaf/leaf_abq/leaf_api_abq.hpp"
#include "game/leaf/leaf_abr/leaf_api_abr.hpp"
#include "game/leaf/leaf_bf/leaf_api_bf.hpp"
#include "game/leaf/leaf_er/leaf_api_er.hpp"
#include "game/leaf/leaf_lv/leaf_api_lv.hpp"
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_op/leaf_api_op.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_pq/leaf_api_pq.hpp"
#include "game/leaf/leaf_qx/leaf_api_qx.hpp"
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
#include "game/leaf/leaf_sn/leaf_api_sn.hpp"
#include "game/leaf/leaf_sr/leaf_api_sr.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_tt/leaf_api_tt.hpp"
#include "game/leaf/leaf_vi/leaf_api_vi.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/leaf/leaf_wj/leaf_api_wj.hpp"
#include "game/leaf/leaf_ww/leaf_api_ww.hpp"
#include "game/leaf/leaf_xl/leaf_api_xl.hpp"
#include "game/leaf/leaf_ya/leaf_api_ya.hpp"
#include "game/leaf/leaf_yb/leaf_api_yb.hpp"
#include "game/leaf/leaf_yd/leaf_api_yd.hpp"
#include "game/leaf/leaf_yz/leaf_api_yz.hpp"
extern "C" void* Owned_Named_Method_1402e41d0() noexcept;
extern "C" void* Owned_Named_Method_1403de970() noexcept;
namespace engine::ui {
namespace {
void* B(){return Command_Bar();}
template<class T>T& F(std::size_t offset){return *reinterpret_cast<T*>(static_cast<unsigned char*>(B())+offset);}
std::int32_t Root(void* widget){return static_cast<std::int32_t>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(widget),0));}
}
void Named_Callback_140346560(void* widget){(void)widget;leaf::Cancel_Production_YD(B(),widget);}
void Named_Callback_140346840(void* widget){(void)widget;leaf::Invoke_Command_Bar_Options_LV(B());}
std::uintptr_t Named_Callback_1403469a0(void* widget){(void)widget;return leaf::Activate_Dial_YD(B());}
std::uintptr_t Named_Callback_1403469b0(void* widget){(void)widget;return leaf::Close_Dial_YB(B());}
void Named_Callback_1403469c0(void* widget){(void)widget;++F<std::uint32_t>(0x21b0);}
void Named_Callback_1403469d0(void* widget){(void)widget;auto& value=F<std::uint32_t>(0x21b0);--value;if(value&0x80000000u)value=0;}
void Named_Callback_1403469e0(void* widget){(void)widget;if(!F<void*>(0x2150))return;if(engine::graphics::Galactic_Camera<engine::graphics::Galactic_Camera_State>()->Mode&0xfffffffdu)leaf::Select_Campaign_Object_AAL(B());else leaf::Refresh_Campaign_Selection_AAO(B());}
bool Named_Callback_1403469f0(void* widget){(void)widget;return leaf::Select_Previous_Planet_By_Owner_ABQ(B());}
bool Named_Callback_140346a00(void* widget){(void)widget;return leaf::Select_Next_Planet_By_Owner_ABO(B());}
void Named_Callback_140346ad0(void* widget){(void)widget;leaf::Update_Recruitment_Notification_ABR(B());}
void Named_Callback_140346cf0(void* widget){(void)widget;*reinterpret_cast<std::uint8_t*>(static_cast<unsigned char*>(widget)+0xc0)&=0xef;*reinterpret_cast<std::uint32_t*>(static_cast<unsigned char*>(widget)+0xb4)=0;*reinterpret_cast<std::uint32_t*>(static_cast<unsigned char*>(widget)+0xac)=0;leaf::Dispatch_Story_Dialog_OY(nullptr,0);}
void Named_Callback_140346d10(void* widget){(void)widget;leaf::Update_Campaign_Camera_Point_AAK(B());}
std::uintptr_t Named_Callback_140346db0(void* widget){(void)widget;return leaf::Activate_Planet_Widget_QX(B());}
std::uintptr_t Named_Callback_140346dc0(void* widget){(void)widget;return leaf::Show_Component_536_ML();}
void Named_Callback_140346dd0(void* widget){(void)widget;if(auto fn=F<void(*)(void*)>(0x2840))fn(*engine::modes::Manager_Field<void*,0x38>());}
void Named_Callback_1403470f0(void* widget){(void)widget;leaf::Open_Component_Dialog_WB(B());}
void Named_Callback_140347340(void* widget){(void)widget;leaf::Create_UI_Event_SR(B(),widget);}
void Named_Callback_140347350(void* widget){(void)widget;leaf::Select_Production_Group_TT(B(),widget);}
void Named_Callback_140347570(void* widget){(void)widget;leaf::Select_Parent_Planet_ABB(B(),widget);}
void Named_Callback_1403475f0(void* widget){(void)widget;leaf::Toggle_Interface_Timer(B());}
std::uint32_t Named_Callback_140347660(void* widget){(void)widget;return leaf::Update_Event_Mask_B_RI(B(),widget);}
void Named_Callback_140347670(void* widget){(void)widget;if(F<void*>(0x28e0))leaf::Clear_Selected_Detail_WA(B());else if(F<void*>(0x2930))leaf::Clear_Detail_UI_VU(B());}
void Named_Callback_140347700(void* widget){(void)widget;if(F<void*>(0x2908))leaf::Clear_Record_UI_VU(B());}
void Named_Callback_140347760(void* widget){(void)widget;if(F<std::uint8_t>(0x2b08))leaf::Reset_UI_Resource_State_TC(B());}
void Named_Callback_140347780(void* widget){(void)widget;if(widget&&F<std::uint8_t>(0x2b08))leaf::Post_UI_Ability_Event_TT(B(),widget);}
void Named_Callback_1403477a0(void* widget){(void)widget;if(auto fn=F<void(*)(void*)>(0x2880))fn(widget);}
void Named_Callback_1403477b0(void* widget){(void)widget;leaf::Apply_Pending_Pause_UI_ABQ(B());}
std::uintptr_t Named_Callback_1403477c0(void* widget){(void)widget;return leaf::Enter_Paused_GUI_PQ(B());}
void Named_Callback_1403477d0(void* widget){(void)widget;reinterpret_cast<void(*)(void*)>(Owned_Named_Method_1402e41d0())(B());}
void Named_Callback_1403477e0(void* widget){(void)widget;leaf::Reset_Mode_Button_Color_PG(B());}
void Named_Callback_140347810(void* widget){(void)widget;if(F<std::int32_t>(0x211c)==1)leaf::Select_Parent_Planet_ABB(B(),widget);else leaf::Dispatch_Selected_Object_RI(B(),widget,1);}
void Named_Callback_140347830(void* widget){(void)widget;if(F<std::int32_t>(0x211c)!=1)leaf::Dispatch_Selected_Object_RI(B(),widget,0);}
void Named_Callback_140347950(void* widget){(void)widget;leaf::Add_Ability_Target_YZ(B(),widget);}
bool Named_Callback_140347960(void* widget){(void)widget;return leaf::Post_Autofire_Event_WW(B(),widget);}
void Named_Callback_140347990(void* widget){(void)widget;leaf::Close_Corruption_Dialog_VV(B());}
void Named_Callback_1403479a0(void* widget){(void)widget;leaf::Submit_Special_Ability_SN(B());}
std::uintptr_t Named_Callback_1403479b0(void* widget){(void)widget;return leaf::Reset_GUI_Component_OP(B());}
void Named_Callback_1403479c0(void* widget){(void)widget;leaf::Show_Planet_Corruption_Choices_VI(B(),widget);}
void Named_Callback_1403479d0(void* widget){(void)widget;leaf::Open_Planet_Ground_Panel_XL(B());}
void Named_Callback_1403479e0(void* widget){(void)widget;leaf::Close_Campaign_Modal_AAC(B());}
std::uint32_t Named_Callback_140347ab0(void* widget){(void)widget;return leaf::Update_Event_Mask_A_RI(B(),widget);}
void Named_Callback_140347ae0(void* widget){(void)widget;if(auto* selection=F<void*>(0x2150))if(auto fn=F<void(*)(void*)>(0x2898))fn(selection);}
std::uint64_t Named_Callback_140346980(void* widget){(void)widget;return leaf::Forward_Element_Object_Call(B(),Root(widget));}
void Named_Callback_1403477f0(void* widget){(void)widget;reinterpret_cast<void(*)(void*,std::int32_t)>(Owned_Named_Method_1403de970())(B(),Root(widget));}
void Named_Callback_140347970(void* widget){(void)widget;leaf::Choose_Corruption_Option_WJ(B(),Root(widget));}
std::uintptr_t Named_Callback_140347930(void* widget,std::uintptr_t,std::uintptr_t,std::uintptr_t pass_r9){return leaf::Toggle_Shadow_Blob_YA(B(),widget,0,pass_r9);}
}
