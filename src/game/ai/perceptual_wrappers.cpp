#include "game/leaf/leaf_xa/leaf_api_xa.hpp"
#include "game/leaf/leaf_mk/leaf_api_mk.hpp"
#include "game/leaf/leaf_abs/leaf_api_abs.hpp"
#include "game/leaf/leaf_wq/leaf_api_wq.hpp"
#include "game/leaf/leaf_ym/leaf_api_ym.hpp"
#include "game/ai/land_evaluators.hpp"
#include "game/leaf/leaf_ya/leaf_api_ya.hpp"
#include "game/leaf/leaf_rl/leaf_api_rl.hpp"
#include "game/leaf/leaf_uj/leaf_api_uj.hpp"
#include "game/leaf/leaf_tn/leaf_api_tn.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_to/leaf_api_to.hpp"
#include "galactic_evaluators.hpp"
#include "game/leaf/leaf_yc/leaf_api_yc.hpp"
#include "game/leaf/leaf_xu/leaf_api_xu.hpp"
#include "game/leaf/leaf_qu/leaf_api_qu.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_rg/leaf_api_rg.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "hint_fallback.hpp"
#include "hint_sets.hpp"
#include "game/leaf/leaf_lf/leaf_api_lf.hpp"
#include "game/leaf/leaf_rf/leaf_api_rf.hpp"
#include "game/leaf/leaf_rm/leaf_api_rm.hpp"
#include "game/leaf/leaf_uv/leaf_api_uv.hpp"
#include "force_evaluator.hpp"
#include "planet_callbacks.hpp"
#include "game/leaf/leaf_wt/leaf_api_wt.hpp"
#include "game/leaf/leaf_wr/leaf_api_wr.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/leaf/leaf_wm/leaf_api_wm.hpp"
#include "game/leaf/leaf_wp/leaf_api_wp.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include "game/leaf/leaf_zp/leaf_api_zp.hpp"
#include "game/leaf/leaf_wg/leaf_api_wg.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "planet_evaluator.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "perceptual_wrappers.hpp"
#include "literal_cache.hpp"
#include "literal_index.hpp"
#include "game/simulation/work_profile.hpp"
#include "perception_runtime.hpp"
#include "game/lua/script/lua_script.hpp"
#include <bit>
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_wm/leaf_api_wm.hpp"
#include "game/leaf/leaf_wo/leaf_api_wo.hpp"
#include "game/leaf/leaf_wt/leaf_api_wt.hpp"
#include "game/leaf/leaf_wr/leaf_api_wr.hpp"
#include "game/leaf/leaf_pp/leaf_api_pp.hpp"
#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_wn/leaf_api_wn.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include "game/leaf/leaf_ws/leaf_api_ws.hpp"
#include "game/leaf/leaf_wu/leaf_api_wu.hpp"
#include "game/leaf/leaf_ul/leaf_api_ul.hpp"
#include "game/leaf/leaf_nd/leaf_api_nd.hpp"
#include "game/leaf/leaf_un/leaf_api_un.hpp"
#include "game/leaf/leaf_wn/leaf_api_wn.hpp"
#include "game/leaf/leaf_wo/leaf_api_wo.hpp"
#include "game/leaf/leaf_wv/leaf_api_wv.hpp"
#include "game/leaf/leaf_wj/leaf_api_wj.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_dr/leaf_dr.hpp"
#include "game/foundation/hash_map_layout.hpp"
#include "game/leaf/leaf_iu/leaf_api_iu.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_wd/leaf_api_wd.hpp"
#include "game/leaf/leaf_wh/leaf_api_wh.hpp"
#include "game/leaf/leaf_om/leaf_api_om.hpp"
#include "game/leaf/leaf_uk/leaf_api_uk.hpp"
#include "game/leaf/leaf_pd/leaf_api_pd.hpp"
#include "game/leaf/leaf_me/leaf_api_me.hpp"
#include "game/leaf/leaf_on/leaf_api_on.hpp"
#include "game/leaf/leaf_qz/leaf_api_qz.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_un/leaf_api_un.hpp"
#include "game/leaf/leaf_uo/leaf_api_uo.hpp"
#include "game/leaf/leaf_vh/leaf_api_vh.hpp"
#include "game/leaf/leaf_xw/leaf_api_xw.hpp"
#include "game/leaf/leaf_rq/leaf_api_rq.hpp"
#include "game/leaf/leaf_av/leaf_api_av.hpp"
#include "game/leaf/leaf_xs/leaf_api_xs.hpp"
#include "game/leaf/leaf_vb/leaf_api_vb.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_uw/leaf_api_uw.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_re/leaf_api_re.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/leaf/leaf_ns/leaf_api_ns.hpp"
#include "game/leaf/leaf_pp/leaf_api_pp.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_sc/leaf_api_sc.hpp"
#include "game/leaf/leaf_ul/leaf_api_ul.hpp"
#include "game/leaf/leaf_wk/leaf_api_wk.hpp"
#include "game/leaf/leaf_wv/leaf_api_wv.hpp"
#include "game/leaf/leaf_pd/leaf_api_pd.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_tl/leaf_api_tl.hpp"
#include "game/leaf/leaf_um/leaf_api_um.hpp"
#include "game/leaf/leaf_ln/leaf_api_ln.hpp"
#include "game/leaf/leaf_sn/leaf_api_sn.hpp"
#include "game/leaf/leaf_yo/leaf_api_yo.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
#include "game/leaf/leaf_ue/leaf_api_ue.hpp"
#include "game/leaf/leaf_rt/leaf_api_rt.hpp"
#include "game/leaf/leaf_ee/leaf_api_ee.hpp"
#include "game/leaf/leaf_qy/leaf_api_qy.hpp"
#include "game/leaf/leaf_rf/leaf_api_rf.hpp"
#include "game/leaf/leaf_xv/leaf_api_xv.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_qu/leaf_api_qu.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/statics/singletons.hpp"
#include <cstdlib>
#include "game/leaf/leaf_ru/leaf_api_ru.hpp"
#include "game/leaf/leaf_qg/leaf_api_qg.hpp"
#include "game/leaf/leaf_hq/leaf_api_hq.hpp"
#include "game/leaf/leaf_ih/leaf_api_ih.hpp"
#include "game/leaf/leaf_hy/leaf_api_hy.hpp"
#include "game/leaf/leaf_io/leaf_api_io.hpp"
#include "game/leaf/leaf_ip/leaf_api_ip.hpp"
#include "game/leaf/leaf_iv/leaf_api_iv.hpp"
#include "game/leaf/leaf_sm/leaf_api_sm.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_ye/leaf_api_ye.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/ability/perceptual_evaluator.hpp"
#include "game/signals/generator.hpp"
#include "game/leaf/leaf_mi/leaf_api_mi.hpp"
#include "game/leaf/leaf_lx/leaf_api_lx.hpp"
#include "game/leaf/leaf_zd/leaf_api_zd.hpp"
#include "game/leaf/leaf_nq/leaf_api_nq.hpp"
#include "game/leaf/leaf_qt/leaf_api_qt.hpp"
#include "game/leaf/leaf_xo/leaf_api_xo.hpp"
#include "game/leaf/leaf_qx/leaf_api_qx.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_uv/leaf_api_uv.hpp"
#include "game/leaf/leaf_wf/leaf_api_wf.hpp"
#include "game/statics/msvc_stl.hpp"
#include "core/hook.hpp"
#include <memory>
#include <exception>
#include "game/statics/static_templates.hpp"
#include <stdexcept>
#include "game/leaf/leaf_uo/leaf_api_uo.hpp"
#include "game/leaf/leaf_ug/leaf_api_ug.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
namespace leaf {bool Evaluate_Type_Hero_Flag(void*,void*,double*);bool Evaluate_Type_Planet_Income(void*,void*,double*);}
#include "game/foundation/identity_map.hpp"
#include "game/leaf/leaf_wp/leaf_api_wp.hpp"
#include "game/leaf/leaf_ww/leaf_api_ww.hpp"
#include "game/leaf/leaf_zg/leaf_api_zg.hpp"
#include "game/leaf/leaf_ya/leaf_api_ya.hpp"
#include "game/leaf/leaf_yk/leaf_api_yk.hpp"
#include "game/leaf/leaf_qr/leaf_api_qr.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
namespace engine::ai {
namespace {
using Delete=void*(*)(void*,std::uint32_t);
struct Table{
 Delete Destroy;std::uintptr_t(*Evaluate)(void*,void*,void*);void*(*Null2)(void*);bool(*Leaf)(void*);void(*Unused)(void*);
 std::uint32_t(*Save)(void*,void*,std::uint8_t);void*(*Script)(void*);std::uint32_t(*Load)(void*,void*);void(*Visible)(void*);
};
struct Diagnostics_Table{Delete Destroy;void*(*Make_Node)(void*);};
void* Null(void*){return nullptr;}bool False(void*){return false;}bool True(void*){return true;}void Noop(void*){}
std::uintptr_t Evaluate_Function(void* p,void* input,void* output){return leaf::FunctionPerceptualEvaluatorClass_Evaluate_LX(p,input,static_cast<double*>(output));}
void* Delete_Base_Secondary(void* p,std::uint32_t flags){return Delete_Base_Evaluator(static_cast<unsigned char*>(p)-0x18,flags);}
void* Delete_Function_Secondary(void* p,std::uint32_t flags){return Delete_Function_Evaluator(static_cast<unsigned char*>(p)-0x18,flags);}
void* Delete_Script_Secondary(void* p,std::uint32_t flags){return Delete_Script_Evaluator(static_cast<unsigned char*>(p)-0x18,flags);}
std::uintptr_t Evaluate_Script(void* p,void* in,void* out){return leaf::Evaluate_Script_ZD(p,in,static_cast<double*>(out));}
void* Script_Owner(void* p){return *reinterpret_cast<void**>(static_cast<unsigned char*>(p)+0x88);}
const Table base{Delete_Base_Evaluator,leaf::PerceptualEvaluatorClass_Evaluate_MI,Null,False,Noop,leaf::PerceptualEvaluatorClass_Save_NQ,Null,leaf::Load_Perceptual_Evaluator_QT,leaf::Register_Visible_Evaluator_XO};
const Table function{Delete_Function_Evaluator,Evaluate_Function,Null,True,Noop,leaf::PerceptualEvaluatorClass_Save_NQ,Null,leaf::Load_Perceptual_Evaluator_QT,leaf::Register_Visible_Evaluator_XO};
const Table script{Delete_Script_Evaluator,Evaluate_Script,Null,True,Noop,leaf::PerceptualEvaluatorClass_Save_NQ,Script_Owner,leaf::Load_Perceptual_Evaluator_QT,leaf::Register_Visible_Evaluator_XO};
const Diagnostics_Table script_diagnostics{Delete_Script_Secondary,leaf::Create_Evaluator_Diagnostics_QX};
const Diagnostics_Table base_diagnostics{Delete_Base_Secondary,leaf::Create_Evaluator_Diagnostics_QX},function_diagnostics{Delete_Function_Secondary,leaf::Create_Evaluator_Diagnostics_QX};
// SpaceGamePerceptualEvaluatorClass: distinct original tables8c0c98/8c0ce8.
// Slot2 is an integer class-kind query; slot8 retains the bool initializer ABI.
struct Space_Game_Table {
 Delete Destroy;std::uintptr_t(*Evaluate)(void*,void*,void*);std::uint32_t(*Kind)(void*);bool(*Leaf)(void*);void(*Unused)(void*);
 std::uint32_t(*Save)(void*,void*,std::uint8_t);void*(*Script)(void*);std::uint32_t(*Load)(void*,void*);bool(*Visible)(void*);
};
static_assert(sizeof(Space_Game_Table)==0x48&&offsetof(Space_Game_Table,Kind)==0x10&&offsetof(Space_Game_Table,Visible)==0x40);
std::uint32_t Space_Game_Kind(void*){return 8;}
const Space_Game_Table space_game{Delete_Base_Evaluator,leaf::PerceptualEvaluatorClass_Evaluate_MI,Space_Game_Kind,False,Noop,leaf::PerceptualEvaluatorClass_Save_NQ,Null,leaf::Load_Perceptual_Evaluator_QT,leaf::Register_Visible_Evaluators_YE};
std::uint32_t Land_Game_Kind(void*){return 13;}
const Space_Game_Table land_game=[] {
    auto table=space_game;
    table.Kind=Land_Game_Kind;
    return table;
}();
const Diagnostics_Table space_game_diagnostics{Delete_Base_Secondary,leaf::Create_Evaluator_Diagnostics_QX};
std::uint32_t Galactic_Game_Kind(void*){return 1;}
const Space_Game_Table galactic_game{Delete_Base_Evaluator,leaf::PerceptualEvaluatorClass_Evaluate_MI,Galactic_Game_Kind,False,Noop,leaf::PerceptualEvaluatorClass_Save_NQ,Null,leaf::Load_Perceptual_Evaluator_QT,leaf::Register_Galactic_Evaluators_YC};
struct Game_Force_Table {
 Delete Destroy;std::uintptr_t(*Evaluate)(void*,void*,void*);void*(*Null2)(void*);bool(*Leaf)(void*);void(*Unused)(void*);
 std::uint8_t(*Save)(void*,void*,std::uint8_t);void*(*Script)(void*);bool(*Load)(void*,void*);bool(*Initialize)(void*);
 std::int32_t(*First)(void*);std::int32_t(*Second)(void*);
};
std::int32_t Game_Force_First(void* p){return *reinterpret_cast<std::int32_t*>(static_cast<unsigned char*>(p)+0x88);}
std::int32_t Game_Force_Second(void* p){return *reinterpret_cast<std::int32_t*>(static_cast<unsigned char*>(p)+0x8c);}
const Game_Force_Table game_force{Delete_Function_Evaluator,leaf::PerceptualEvaluatorClass_Evaluate_MI,Null,False,Noop,leaf::Save_Evaluator_Values_QU,Null,leaf::GameForcePerceptualEvaluatorClass_Load_QY,leaf::Register_Game_Force_Evaluators_XU,Game_Force_First,Game_Force_Second};
static_assert(sizeof(Game_Force_Table)==0x58);



// PlayerPerceptualEvaluatorClass; the RTTI pointer after slot12 is not a slot.
struct Player_Table {
 Delete Destroy;std::uintptr_t(*Evaluate)(void*,void*,void*);void*(*Null2)(void*);bool(*Leaf)(void*);void(*Unused)(void*);
 std::uint8_t(*Save)(void*,void*,std::uint8_t);void*(*Script)(void*);std::uint32_t(*Load)(void*,void*);void(*Visible)(void*);
 int(*Abstract)();bool(*Value)(void*,void*,double*);void(*Unused11)(void*);std::uintptr_t(*Target)(void*,void*);
};
struct Player_Listener_Table {Delete Destroy;std::uintptr_t(*Notify)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t);bool(*Enabled)(void*);};
struct Player_Evaluator {std::uint8_t Base[0x88];const Player_Listener_Table* Listener;MultiLinkedListNode* Links;void* Target;void* Owner;};
static_assert(sizeof(Player_Table)==0x68&&offsetof(Player_Table,Target)==0x60);
static_assert(sizeof(Player_Listener_Table)==0x18&&sizeof(Player_Evaluator)==0xa8&&offsetof(Player_Evaluator,Links)==0x90&&offsetof(Player_Evaluator,Target)==0x98&&offsetof(Player_Evaluator,Owner)==0xa0);
const Player_Table player_table{Delete_Player_Evaluator,leaf::PerceptualEvaluatorClass_Evaluate_MI,Null,False,Noop,leaf::TacticalObjectPerceptualEvaluatorClass_Save_QY,Null,leaf::PlayerPerceptualEvaluatorClass_Load_RF,leaf::Initialize_Player_Evaluators_XV,_purecall,leaf_ee::SpacePlayerPerceptualEvaluatorClass_Get_Value_If_Source_Matches,Noop,leaf::Set_Signal_Target_QU};
const Diagnostics_Table player_diagnostics{leaf::PlayerEvaluator_Delete_Adjusted_SG,leaf::Create_Evaluator_Diagnostics_QX};
const Player_Listener_Table player_listener{leaf::Delete_Player_Evaluator_Subobject_RV,leaf::Clear_Perceptual_Player_RX,True};
struct Galactic_Player_Table {
 Delete Destroy;std::uintptr_t(*Evaluate)(void*,void*,void*);std::uint32_t(*Kind)(void*);bool(*Leaf)(void*);void(*Unused)(void*);
 std::uint8_t(*Save)(void*,void*,std::uint8_t);void*(*Script)(void*);std::uint32_t(*Load)(void*,void*);void(*Initialize)(void*);
 bool(*Required)(void*,void*,double*);bool(*Resource)(void*,void*,double*);void(*Unused11)(void*);void(*Target)(void*,void*,std::uintptr_t,std::uintptr_t);
};
static_assert(sizeof(Galactic_Player_Table)==0x68&&offsetof(Galactic_Player_Table,Target)==0x60);
std::uint32_t Galactic_Player_Kind(void*){return 2;}
std::uint32_t Load_Galactic_Player(void* p,void* reader){return leaf::Load_Evaluator_Fields_RL(p,static_cast<ChunkReaderClass*>(reader));}
void* Delete_Galactic_Player_Secondary(void* p,std::uint32_t flags){return Delete_Galactic_Player_Evaluator(static_cast<unsigned char*>(p)-0x18,flags);}
void* Delete_Galactic_Player_Listener(void* p,std::uint32_t flags){return Delete_Galactic_Player_Evaluator(static_cast<unsigned char*>(p)-0x88,flags);}
const Galactic_Player_Table galactic_player_table{Delete_Galactic_Player_Evaluator,leaf::PerceptualEvaluatorClass_Evaluate_MI,Galactic_Player_Kind,False,Noop,leaf::GalacticPlayerPerceptualEvaluatorClass_Save_RF,Null,Load_Galactic_Player,leaf::Initialize_Galactic_Player_Evaluators_YA,leaf::Evaluate_Required_Unit_Types_UJ,leaf::Evaluate_Available_Player_Resource_TN,Noop,leaf::Retarget_And_Rebind_Signals_TO};
const Diagnostics_Table galactic_player_diagnostics{Delete_Galactic_Player_Secondary,leaf::Create_Evaluator_Diagnostics_QX};
const Player_Listener_Table galactic_player_listener{Delete_Galactic_Player_Listener,leaf::Record_Player_Event_Time_SO,True};

// TacticalPlayerPerceptualEvaluatorClass keeps distinct16/2/3-slot identities.
struct Tactical_Player_Table {
 Delete Destroy;std::uintptr_t(*Evaluate)(void*,void*,void*);void*(*Null2)(void*);bool(*Leaf)(void*);void(*Unused)(void*);
 std::uint8_t(*Save)(void*,void*,std::uint8_t);void*(*Script)(void*);std::uint32_t(*Load)(void*,void*);bool(*Visible)(void*);
 bool(*Required)(void*,void*,double*);bool(*Value)(void*,void*,double*);void(*Unused11)(void*);std::uintptr_t(*Target)(void*,void*);
 bool(*Category)(void*,void*,double*,std::uint8_t);std::uintptr_t(*PlayerVisible)(void*,void*,double*);bool(*Unused15)(void*);
};
static_assert(sizeof(Tactical_Player_Table)==0x80&&offsetof(Tactical_Player_Table,Visible)==0x40&&offsetof(Tactical_Player_Table,Category)==0x68&&offsetof(Tactical_Player_Table,PlayerVisible)==0x70);
void* Delete_Tactical_Player_Secondary(void* p,std::uint32_t flags){return Delete_Player_Evaluator(static_cast<unsigned char*>(p)-0x18,flags);}
void* Delete_Tactical_Player_Listener(void* p,std::uint32_t flags){return Delete_Player_Evaluator(static_cast<unsigned char*>(p)-0x88,flags);}
const Tactical_Player_Table tactical_player_table{Delete_Player_Evaluator,leaf::PerceptualEvaluatorClass_Evaluate_MI,Null,False,Noop,leaf::TacticalObjectPerceptualEvaluatorClass_Save_QY,Null,leaf::PlayerPerceptualEvaluatorClass_Load_RF,leaf::Initialize_Tactical_Player_Evaluators_YF,leaf::Evaluate_Required_Objects_UE,leaf_ee::SpacePlayerPerceptualEvaluatorClass_Get_Value_If_Source_Matches,Noop,leaf::Set_Signal_Target_QU,leaf::Query_Category_Weight_RT,leaf::Evaluate_Player_Visible_RV,False};
const Diagnostics_Table tactical_player_diagnostics{Delete_Tactical_Player_Secondary,leaf::Create_Evaluator_Diagnostics_QX};
const Player_Listener_Table tactical_player_listener{Delete_Tactical_Player_Listener,leaf::Clear_Perceptual_Player_RX,True};
// Space/LandPlayer slot2 returns a class kind;slot15 evaluates a value.
struct Derived_Player_Table {
 Delete Destroy;std::uintptr_t(*Evaluate)(void*,void*,void*);std::uint32_t(*Kind)(void*);bool(*Leaf)(void*);void(*Unused)(void*);
 std::uint8_t(*Save)(void*,void*,std::uint8_t);void*(*Script)(void*);std::uint32_t(*Load)(void*,void*);bool(*Visible)(void*);
 bool(*Required)(void*,void*,double*);bool(*Value)(void*,void*,double*);void(*Unused11)(void*);std::uintptr_t(*Target)(void*,void*);
 bool(*Category)(void*,void*,double*,std::uint8_t);std::uintptr_t(*PlayerVisible)(void*,void*,double*);bool(*Count)(void*,void*,double*);
};
static_assert(sizeof(Derived_Player_Table)==0x80&&offsetof(Derived_Player_Table,Kind)==0x10&&offsetof(Derived_Player_Table,Count)==0x78);
std::uint32_t Space_Player_Kind(void*){return 7;}
std::uint32_t Land_Player_Kind(void*){return 9;}
const Derived_Player_Table space_player_table{Delete_Player_Evaluator,leaf::PerceptualEvaluatorClass_Evaluate_MI,Space_Player_Kind,False,Noop,leaf::TacticalObjectPerceptualEvaluatorClass_Save_QY,Null,leaf::PlayerPerceptualEvaluatorClass_Load_RF,leaf::Initialize_Tactical_Player_Evaluators_YF,leaf::Evaluate_Required_Objects_UE,leaf_ee::SpacePlayerPerceptualEvaluatorClass_Get_Value_If_Source_Matches,Noop,leaf::Set_Signal_Target_QU,leaf::Query_Category_Weight_RT,leaf::Evaluate_Player_Visible_RV,leaf::SpacePlayerPerceptualEvaluatorClass_Evaluate};
const Derived_Player_Table land_player_table{Delete_Player_Evaluator,leaf::PerceptualEvaluatorClass_Evaluate_MI,Land_Player_Kind,False,Noop,leaf::TacticalObjectPerceptualEvaluatorClass_Save_QY,Null,leaf::PlayerPerceptualEvaluatorClass_Load_RF,leaf::Register_Land_Visibility_Evaluators_YO,leaf::Evaluate_Required_Objects_UE,leaf_ee::SpacePlayerPerceptualEvaluatorClass_Get_Value_If_Source_Matches,Noop,leaf::Set_Signal_Target_QU,leaf::Accumulate_Category_Type_Values_SN,leaf::Evaluate_Player_Visible_RV,leaf::LandPlayerPerceptualEvaluatorClass_Count_RF};
const Diagnostics_Table space_player_diagnostics{Delete_Tactical_Player_Secondary,leaf::Create_Evaluator_Diagnostics_QX};
const Diagnostics_Table land_player_diagnostics{Delete_Tactical_Player_Secondary,leaf::Create_Evaluator_Diagnostics_QX};
const Player_Listener_Table space_player_listener{Delete_Tactical_Player_Listener,leaf::Clear_Perceptual_Player_RX,True};
const Player_Listener_Table land_player_listener{Delete_Tactical_Player_Listener,leaf::Clear_Perceptual_Player_RX,True};
void* Delete_Unlinked_Player_Listener(void* p,std::uint32_t flags){static_cast<MultiLinkedListMember*>(p)->Unlink_All();if(flags&1)game_stl::Game_Delete(p,0x10);return p;}
std::uintptr_t Ignore_Player_Signal(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t){return 0;}
const Player_Listener_Table unlinked_player_listener{Delete_Unlinked_Player_Listener,Ignore_Player_Signal,True};

// GameObject primary has 11 callable slots; following qword is RTTI metadata.
struct Game_Object_Table {
 Delete Destroy;std::uintptr_t(*Evaluate)(void*,void*,void*);void*(*Null2)(void*);bool(*Leaf)(void*);void(*Unused)(void*);
 std::uint8_t(*Save)(void*,void*,std::uint8_t);void*(*Script)(void*);std::uint32_t(*Load)(void*,void*);void(*Visible)(void*);
 void(*Target)(void*,void*);void(*Unused10)(void*);
};
struct Game_Object_Evaluator {std::uint8_t Base[0x88];const Player_Listener_Table* Listener;MultiLinkedListNode* Links;void* Target;void* Owner;};
static_assert(sizeof(Game_Object_Table)==0x58&&offsetof(Game_Object_Table,Target)==0x48);
static_assert(sizeof(Game_Object_Evaluator)==0xa8&&offsetof(Game_Object_Evaluator,Links)==0x90&&offsetof(Game_Object_Evaluator,Target)==0x98&&offsetof(Game_Object_Evaluator,Owner)==0xa0);
void Initialize_Game_Object(void* p){leaf::Register_Visible_Evaluator_XO(p);leaf::Insert_Object_Evaluator_UU(p);}
// Notification returns no value in the original ABI. Keep the native listener's
// shared integer callback shape, and preserve virtual slot9 override dispatch.
std::uintptr_t Clear_Game_Object(void* p,std::uintptr_t,std::uintptr_t,std::uintptr_t){auto* object=static_cast<unsigned char*>(p)-0x88;(*reinterpret_cast<void(***)(void*,void*)>(object))[9](object,nullptr);return 0;}
void* Delete_Game_Object_Secondary(void* p,std::uint32_t flags){return Delete_Game_Object_Evaluator(static_cast<unsigned char*>(p)-0x18,flags);}
void* Delete_Game_Object_Listener(void* p,std::uint32_t flags){return Delete_Game_Object_Evaluator(static_cast<unsigned char*>(p)-0x88,flags);}
const Game_Object_Table game_object_table{Delete_Game_Object_Evaluator,leaf::PerceptualEvaluatorClass_Evaluate_MI,Null,False,Noop,leaf::TacticalObjectPerceptualEvaluatorClass_Save_QY,Null,leaf::ObjectPerceptualEvaluator_Load_RE,Initialize_Game_Object,leaf::Set_Evaluator_Object_UW,Noop};
const Diagnostics_Table game_object_diagnostics{Delete_Game_Object_Secondary,leaf::Create_Evaluator_Diagnostics_QX};
const Player_Listener_Table game_object_listener{Delete_Game_Object_Listener,Clear_Game_Object,True};

// TacticalObject keeps its own 11/2/3-slot identities and bool initializer ABI.
struct Tactical_Object_Table {
 Delete Destroy;std::uintptr_t(*Evaluate)(void*,void*,void*);void*(*Null2)(void*);bool(*Leaf)(void*);void(*Unused)(void*);
 std::uint8_t(*Save)(void*,void*,std::uint8_t);void*(*Script)(void*);std::uint32_t(*Load)(void*,void*);bool(*Visible)(void*);
 void(*Target)(void*,void*);void(*Unused10)(void*);
};
static_assert(sizeof(Tactical_Object_Table)==0x58&&offsetof(Tactical_Object_Table,Visible)==0x40&&offsetof(Tactical_Object_Table,Target)==0x48);
void* Delete_Tactical_Object_Secondary(void* p,std::uint32_t flags){return Delete_Tactical_Object_Evaluator(static_cast<unsigned char*>(p)-0x18,flags);}
void* Delete_Tactical_Object_Listener(void* p,std::uint32_t flags){return Delete_Tactical_Object_Evaluator(static_cast<unsigned char*>(p)-0x88,flags);}
const Tactical_Object_Table tactical_object_table{Delete_Tactical_Object_Evaluator,leaf::PerceptualEvaluatorClass_Evaluate_MI,Null,False,Noop,leaf::TacticalObjectPerceptualEvaluatorClass_Save_QY,Null,leaf::ObjectPerceptualEvaluator_Load_RE,leaf::Initialize_Tactical_Evaluators_XS,leaf::Set_Linked_Evaluator_Object_VB,Noop};
const Diagnostics_Table tactical_object_diagnostics{Delete_Tactical_Object_Secondary,leaf::Create_Evaluator_Diagnostics_QX};
const Player_Listener_Table tactical_object_listener{Delete_Tactical_Object_Listener,leaf::Handle_Value_Signal_SL,True};

// TacticalUnit appends a typed value callback to the TacticalObject prefix.
struct Tactical_Unit_Table {
 Delete Destroy;std::uintptr_t(*Evaluate)(void*,void*,void*);std::uint32_t(*Kind)(void*);bool(*Leaf)(void*);void(*Unused)(void*);
 std::uint8_t(*Save)(void*,void*,std::uint8_t);void*(*Script)(void*);std::uint32_t(*Load)(void*,void*);bool(*Visible)(void*);
 void(*Target)(void*,void*);void(*Unused10)(void*);bool(*Value)(void*,void*,double*);
};
static_assert(sizeof(Tactical_Unit_Table)==0x60&&offsetof(Tactical_Unit_Table,Value)==0x58);
std::uint32_t Abstract_Unit_Kind(void*){return 0;}
// Slot 2 is serialized by AIPerceptionSystemClass_Save_NO. The concrete
// ship factory in Create_Evaluator_By_Kind_PB consumes kind 5 on reload.
std::uint32_t Space_Ship_Kind(void*){return 5;}
const Tactical_Unit_Table tactical_unit_table{Delete_Tactical_Object_Evaluator,leaf::PerceptualEvaluatorClass_Evaluate_MI,Abstract_Unit_Kind,False,Noop,leaf::TacticalObjectPerceptualEvaluatorClass_Save_QY,Null,leaf::ObjectPerceptualEvaluator_Load_RE,leaf::Register_Tactical_Unit_Evaluators_XW,leaf::Set_Linked_Evaluator_Object_VB,Noop,leaf::Evaluate_Remaining_Type_Value_RQ};
std::uint32_t Land_Unit_Kind(void*){return 11;}
const Tactical_Unit_Table land_unit_table=[] {
    auto table=tactical_unit_table;
    table.Kind=Land_Unit_Kind;
    table.Visible=leaf::Register_Land_Unit_Evaluators_YC;
    return table;
}();
const Diagnostics_Table tactical_unit_diagnostics{Delete_Tactical_Object_Secondary,leaf::Create_Evaluator_Diagnostics_QX};
const Player_Listener_Table tactical_unit_listener{Delete_Tactical_Object_Listener,leaf::Handle_Value_Signal_SL,True};

struct Space_Ship_Evaluator {std::uint8_t Base[0xb8];game_stl::Vector<void*> Categories[13];};
static_assert(sizeof(Space_Ship_Evaluator)==0x1f0&&offsetof(Space_Ship_Evaluator,Categories)==0xb8);
void* Delete_Space_Ship_Secondary(void* p,std::uint32_t flags){return Delete_Space_Ship_Evaluator(static_cast<unsigned char*>(p)-0x18,flags);}
void* Delete_Space_Ship_Listener(void* p,std::uint32_t flags){return Delete_Space_Ship_Evaluator(static_cast<unsigned char*>(p)-0x88,flags);}
const Tactical_Unit_Table space_ship_table{leaf::SpaceShipPerceptualEvaluatorClass_Deleting_Destroy,leaf::PerceptualEvaluatorClass_Evaluate_MI,Space_Ship_Kind,False,Noop,leaf::TacticalObjectPerceptualEvaluatorClass_Save_QY,Null,leaf::ObjectPerceptualEvaluator_Load_RE,leaf::Initialize_Space_Ship_Evaluators_YA,leaf::Refresh_Evaluator_Categories_VH,Noop,leaf::Evaluate_Remaining_Type_Value_RQ};
const Diagnostics_Table space_ship_diagnostics{Delete_Space_Ship_Secondary,leaf::Create_Evaluator_Diagnostics_QX};
const Player_Listener_Table space_ship_listener{Delete_Space_Ship_Listener,leaf::Handle_Value_Signal_SL,True};

struct Location_Evaluator {
 std::uint8_t Base[0x88];const void* Listener;MultiLinkedListNode* Links;void* Context98;void* ContextA0;void* Target;
 foundation::HashMapLayout<std::uint32_t,std::uint32_t> Map;void* Source;std::uint32_t Coordinates[3];std::uint8_t Unwritten104[4];
};
struct Location_Table {
 Delete Destroy;std::uintptr_t(*Evaluate)(void*,void*,void*);std::uint32_t(*Kind)(void*);bool(*Leaf)(void*);void(*Unused)(void*);
 std::uint8_t(*Save)(void*,void*,std::uint8_t);void*(*Script)(void*);std::uint32_t(*Load)(void*,void*);bool(*Initialize)(void*);
 void(*Scale)(void*,std::uintptr_t,double*);bool(*Threat)(void*,void*,double*);std::uint8_t(*Entry)(void*,void*,double*);bool(*Proximity)(void*,void*,double*);
 void(*Source)(void*,const void*);void(*Unused14)(void*);bool(*Area)(void*,void*,double*,std::uint8_t);std::uint8_t(*Grid)(void*,void*,double*,std::uint8_t);bool(*Count)(void*,void*,double*,std::uint8_t);
};
struct Location_Listener_Table {Delete Destroy;void(*Notify)(void*);bool(*Enabled)(void*);};
static_assert(sizeof(Location_Evaluator)==0x108&&offsetof(Location_Evaluator,Links)==0x90&&offsetof(Location_Evaluator,Map)==0xb0&&offsetof(Location_Evaluator,Source)==0xf0&&offsetof(Location_Evaluator,Coordinates)==0xf8&&sizeof(Location_Table)==0x90&&sizeof(Location_Listener_Table)==24);
std::uint32_t Tactical_Location_Kind(void*){return 0;}std::uint32_t Space_Location_Kind(void*){return 4;}
void* Delete_Location_Secondary(void* p,std::uint32_t flags){return Delete_Location_Evaluator(static_cast<unsigned char*>(p)-0x18,flags);}
void* Delete_Location_Listener(void* p,std::uint32_t flags){return Delete_Location_Evaluator(static_cast<unsigned char*>(p)-0x88,flags);}
const Location_Table tactical_location_table{Delete_Location_Evaluator,leaf::PerceptualEvaluatorClass_Evaluate_MI,Tactical_Location_Kind,False,Noop,leaf::LocationPerceptualEvaluator_Save_RE,Null,leaf::LocationPerceptualEvaluator_Load_RE,leaf::Initialize_Tactical_Location_Evaluators_YA,leaf_dr::SpaceLocationPerceptualEvaluatorClass_Scale_Result,leaf::Evaluate_Area_Threat_WJ,leaf::SpaceLocationPerceptualEvaluatorClass_Evaluate_ND,leaf::Evaluate_Entry_Position_Proximity_UN,leaf_dr::SpaceLocationPerceptualEvaluatorClass_Set_Source,Noop,leaf::Evaluate_Area_Threat_WO,leaf::Evaluate_Grid_Area_WN,leaf::Count_Area_Matches_WV};
const Diagnostics_Table tactical_location_diagnostics{Delete_Location_Secondary,leaf::Create_Evaluator_Diagnostics_QX};
const Location_Listener_Table tactical_location_listener{Delete_Location_Listener,leaf_dr::SpaceLocationPerceptualEvaluatorClass_Unregister_Owner_Secondary,True};
const Location_Table space_location_table{Delete_Location_Evaluator,leaf::PerceptualEvaluatorClass_Evaluate_MI,Space_Location_Kind,False,Noop,leaf::LocationPerceptualEvaluator_Save_RE,Null,leaf::LocationPerceptualEvaluator_Load_RE,leaf::Initialize_Tactical_Location_Evaluators_YA,leaf_dr::SpaceLocationPerceptualEvaluatorClass_Scale_Result,leaf::Evaluate_Area_Threat_WJ,leaf::SpaceLocationPerceptualEvaluatorClass_Evaluate_ND,leaf::Evaluate_Entry_Position_Proximity_UN,leaf_dr::SpaceLocationPerceptualEvaluatorClass_Set_Source,Noop,leaf::Evaluate_Area_Threat_WO,leaf::Evaluate_Grid_Area_WN,leaf::Count_Area_Matches_WV};
const Location_Table land_location_table=[] {
    auto table=tactical_location_table;
    table.Kind=[](void*) -> std::uint32_t {return 10;};
    table.Initialize=leaf::Initialize_Visible_Locations_YM;
    table.Threat=leaf::Evaluate_Resolved_Area_WQ;
    table.Source=[](void* p,const void* source){leaf::Set_Land_Location_Source_ABS(p,const_cast<void*>(source));};
    table.Unused14=[](void* p){leaf::LandLocationPerceptualEvaluatorClass_Refresh_MK(p);};
    table.Area=leaf::Evaluate_Source_Area_WV;
    table.Grid=leaf::Evaluate_Target_Grid_WW;
    table.Count=leaf::Count_Land_Area_Matches_XA;
    return table;
}();
const Diagnostics_Table space_location_diagnostics{Delete_Location_Secondary,leaf::Create_Evaluator_Diagnostics_QX};
const Location_Listener_Table space_location_listener{Delete_Location_Listener,leaf_dr::SpaceLocationPerceptualEvaluatorClass_Unregister_Owner_Secondary,True};

struct Root_Lookup {std::uint8_t Base[0x88];std::int32_t Id;std::uint8_t Unwritten8c[4];game_stl::String Name;};
struct Root_Lookup_Table {Delete Destroy;std::uintptr_t(*Evaluate)(void*,void*,void*);void*(*Null2)(void*);bool(*Leaf)(void*);void(*Unused)(void*);std::uint8_t(*Save)(void*,void*,std::uint8_t);void*(*Script)(void*);std::uint32_t(*Load)(void*,void*);void(*Visible)(void*);};
static_assert(sizeof(Root_Lookup)==0xb0&&offsetof(Root_Lookup,Id)==0x88&&offsetof(Root_Lookup,Name)==0x90&&sizeof(Root_Lookup_Table)==72);
void* Delete_Root_Lookup_Secondary(void* p,std::uint32_t flags){return Delete_Root_Lookup_Evaluator(static_cast<unsigned char*>(p)-0x18,flags);}
void* Make_Root_Lookup_Node(void*);
const Root_Lookup_Table root_lookup_table{Delete_Root_Lookup_Evaluator,leaf::RootLookupPerceptualEvaluatorClass_Evaluate_ME,Null,False,Noop,leaf::RootLookupPerceptualEvaluatorClass_Save_ON,Null,leaf::RootLookupPerceptualEvaluatorClass_Load_QZ,leaf::Register_Visible_Evaluator_XO};
const Diagnostics_Table root_lookup_diagnostics{Delete_Root_Lookup_Secondary,Make_Root_Lookup_Node};
struct Destruction{
 void* Self;bool DeleteStorage;std::uint64_t Size;Destruction* Previous;
 static thread_local Destruction* Active;
 Destruction(void* p,bool remove,std::uint64_t bytes):Self(p),DeleteStorage(remove),Size(bytes),Previous(Active){Active=this;}
 ~Destruction(){Active=Previous;if(DeleteStorage)game_stl::Game_Delete(Self,Size);}
};
thread_local Destruction* Destruction::Active=nullptr;
void Finish_Base(void*,bool);void Finish_Function(void*,bool);void Finish_Type(void*,bool);void Finish_Cached(void*,bool);
struct Cache_Node {Cache_Node* Left;Cache_Node* Parent;Cache_Node* Right;std::uint8_t Color,Nil,Padding[6];std::uint32_t Key,Pad24;std::uint8_t Bindings[0x58];};
struct Cached {std::uint8_t Base[0x88];void* Callback;std::int32_t Adjustment;std::uint32_t Unwritten94;std::int32_t Age;std::uint32_t State;Cache_Node* Head;std::uint64_t Count;};
static_assert(sizeof(Cache_Node)==0x80&&offsetof(Cache_Node,Bindings)==0x28);
static_assert(sizeof(Cached)==0xb0&&offsetof(Cached,Head)==0xa0);
using Cached_Callback=bool(*)(void*,void*,const double*,std::uint32_t);
bool Callback_Visible(void* p,void* in,const double* out,std::uint32_t){return leaf::Get_Object_Output_SD(p,in,reinterpret_cast<void**>(const_cast<double*>(out)));}
bool Callback_Index(void* p,void* in,const double* out,std::uint32_t){return leaf::Evaluate_Object_Type_Index_UO(p,in,const_cast<double*>(out));}
bool Callback_Name(void* p,void* in,const double* out,std::uint32_t){return leaf::Check_Script_Type_Name_UG(p,in,const_cast<double*>(out));}
bool Callback_Flag(void* p,void* in,const double* out,std::uint32_t){return leaf::Evaluate_Type_Hero_Flag(p,in,const_cast<double*>(out));}
bool Callback_Income(void* p,void* in,const double* out,std::uint32_t){return leaf::Evaluate_Type_Planet_Income(p,in,const_cast<double*>(out));}
bool Callback_Game_Count(void* p,void* in,const double* out,std::uint32_t){return leaf::Game_Mode_Count_HQ(p,in,const_cast<double*>(out));}
bool Callback_Game_Probe(void* p,void* in,const double* out,std::uint32_t){return leaf::Game_Mode_Probe_IH(p,in,const_cast<double*>(out));}
bool Callback_Game_Frame(void* p,void* in,const double* out,std::uint32_t){return leaf::Evaluate_Frame_Time_SM(p,in,const_cast<double*>(out));}
bool Callback_Game_Tactical(void* p,void* in,const double* out,std::uint32_t){return leaf::Evaluate_Active_Tactical_Mode_NM(p,in,const_cast<double*>(out));}
bool Callback_Game_Flags(void* p,void* in,const double* out,std::uint32_t){return leaf::Game_Mode_Flags_HY(p,in,const_cast<double*>(out));}
bool Callback_Game_Elapsed(void* p,void* in,const double* out,std::uint32_t){return leaf::Game_Elapsed_Time_IV(p,in,const_cast<double*>(out));}
bool Callback_Game_Global(void* p,void* in,const double* out,std::uint32_t){return leaf::Game_Global_Count_IO(p,in,const_cast<double*>(out));}
bool Callback_Game_Mode(void* p,void* in,const double* out,std::uint32_t){return leaf::Game_Global_Mode_IP(p,in,const_cast<double*>(out));}
bool Callback_Game_Tutorial(void* p,void* in,const double* out,std::uint32_t){return leaf::Game_Tutorial_Flag_IV(p,in,const_cast<double*>(out));}
bool Callback_Tactical_Category(void* p,void* in,const double* out,std::uint32_t){return leaf::Lua_Category_Weight_RU(p,in,const_cast<double*>(out));}
bool Callback_Tactical_Fraction(void* p,void* in,const double* out,std::uint32_t){return leaf::Evaluate_Unit_AI_Fraction_QG(p,in,const_cast<double*>(out));}
bool Callback_Player_Property(void* p,void* in,const double* out,std::uint32_t){return leaf::Player_Property_As_Double_IO(p,in,const_cast<double*>(out));}
bool Callback_Player_Goal(void* p,void* in,const double* out,std::uint32_t){return leaf::Evaluate_Player_Goal_Weight_QG(p,in,const_cast<double*>(out));}
bool Callback_Player_Faction(void* p,void* in,const double* out,std::uint32_t){return leaf::Evaluate_Faction_Name_UO(p,in,const_cast<double*>(out));}
bool Callback_Player_Flag(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Composite_Flag_UM(p,in,const_cast<double*>(out)))!=0;}
bool Callback_Player_Required(void* p,void* in,const double* out,std::uint32_t age){return static_cast<std::uint8_t>(leaf::Evaluate_Player_Slot9_RW(p,in,const_cast<double*>(out),age))!=0;}
bool Callback_Player_Controller(void* p,void* in,const double* out,std::uint32_t){return leaf::Query_Controller_Player_PD(p,in,const_cast<double*>(out));}
bool Callback_Player_Value(void* p,void* in,const double* out,std::uint32_t age){return static_cast<std::uint8_t>(leaf::Invoke_Create_Thread_RY(p,in,const_cast<double*>(out),age))!=0;}
bool Callback_Player_Key_Count(void* p,void* in,const double* out,std::uint32_t){return leaf::Query_Target_Key_Count_TL(p,in,const_cast<double*>(out));}
bool Callback_Tactical_Player_Ratio(void* p,void* in,const double* out,std::uint32_t){return leaf::Evaluate_Configured_Player_Ratio_WF(p,in,const_cast<double*>(out));}
bool Callback_Tactical_Player_Player_Ratio(void* p,void* in,const double* out,std::uint32_t){return leaf::Evaluate_Player_Ratio_WW(p,in,const_cast<double*>(out))!=0;}
bool Callback_Tactical_Player_Visible_Dispatch(void* p,void* in,const double* out,std::uint32_t key){return static_cast<std::uint8_t>(leaf::TacticalPlayer_Visible_Dispatch_SB(p,reinterpret_cast<std::uintptr_t>(in),reinterpret_cast<std::uintptr_t>(out),key))!=0;}
bool Callback_Tactical_Player_Defender(void* p,void* in,const double* out,std::uint32_t){return leaf::Evaluate_Defender_PP(p,in,const_cast<double*>(out));}
bool Callback_Tactical_Player_Enabled_Ratio(void* p,void* in,const double* out,std::uint32_t){return leaf::Evaluate_Enabled_Ratio_WV(p,in,const_cast<double*>(out))!=0;}
bool Callback_Tactical_Player_Visible(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Player_Visible_RV(p,in,const_cast<double*>(out)))!=0;}
bool Callback_Tactical_Player_Disabled_Ratio(void* p,void* in,const double* out,std::uint32_t){return leaf::Evaluate_Disabled_State_Ratio_WK(p,in,const_cast<double*>(out))!=0;}
bool Callback_Tactical_Player_Category(void* p,void* in,const double* out,std::uint32_t){return leaf::Evaluate_Tactical_Player_RW(p,in,const_cast<double*>(out));}
bool Callback_Tactical_Player_Retreat(void* p,void* in,const double* out,std::uint32_t){return leaf::PlayerEvaluator_Can_Retreat_NS(p,in,const_cast<double*>(out));}
bool Callback_Tactical_Player_Count_Dispatch(void* p,void* in,const double* out,std::uint32_t key){return static_cast<std::uint8_t>(leaf::Evaluate_Tactical_Player_Slot_SC(p,reinterpret_cast<std::uintptr_t>(in),reinterpret_cast<std::uintptr_t>(out),key))!=0;}
bool Callback_Tactical_Player_Subject(void* p,void* in,const double* out,std::uint32_t){return leaf::Player_Subject_Matches_Target_HY(p,in,const_cast<double*>(out));}
bool Callback_Tactical_Player_Owned_Count(void* p,void* in,const double* out,std::uint32_t){return leaf::Count_Owned_Matching_Objects_WP(p,in,const_cast<double*>(out));}
bool Callback_Tactical_Player_Production(void* p,void* in,const double* out,std::uint32_t){return leaf::Evaluate_Production_Count_UL(p,in,const_cast<double*>(out));}
bool Callback_Tactical_Player_Sum(void* p,void* in,const double* out,std::uint32_t){return leaf::TacticalPlayerPerceptualEvaluatorClass_Sum_RF(p,in,const_cast<double*>(out));}
bool Callback_Tactical_Player_Population(void* p,void* in,const double* out,std::uint32_t){return leaf::Evaluate_Remaining_Population_PP(p,in,const_cast<double*>(out));}
bool Callback_Tactical_Object_Allied(void* p,void* in,const double* out,std::uint32_t){return leaf::Evaluate_Allied_Nearest_Object_UO(p,in,const_cast<double*>(out));}
bool Callback_Tactical_Object_Enemy(void* p,void* in,const double* out,std::uint32_t){return leaf::Evaluate_Nearest_Enemy_UN(p,in,const_cast<double*>(out));}
bool Callback_Tactical_Object_Membership(void* p,void* in,const double* out,std::uint32_t){return leaf::Tactical_Object_Membership_IH(p,in,const_cast<double*>(out));}
bool Callback_Tactical_Object_Capacity(void* p,void* in,const double* out,std::uint32_t){return leaf::Tactical_Object_Capacity_IH(p,in,const_cast<double*>(out));}
bool Callback_Tactical_Object_Type_Count(void* p,void* in,const double* out,std::uint32_t){return leaf::Tactical_Object_Type_Count_HQ(p,in,const_cast<double*>(out));}
bool Callback_Tactical_Unit_Child_Ratio(void* p,void* in,const double* out,std::uint32_t){return leaf::Tactical_Unit_Child_Ratio_HY(p,in,const_cast<double*>(out));}
bool Callback_Tactical_Unit_Virtual11(void* p,void* in,const double* out,std::uint32_t key){return static_cast<std::uint8_t>(leaf::Create_Evaluator_Diagnostics_RZ(p,reinterpret_cast<std::uintptr_t>(in),reinterpret_cast<std::uintptr_t>(out),key))!=0;}
bool Callback_Tactical_Unit_Speed(void* p,void* in,const double* out,std::uint32_t){return leaf::Tactical_Unit_Speed_HY(p,in,const_cast<double*>(out));}
bool Callback_Tactical_Unit_Clamped(void* p,void* in,const double* out,std::uint32_t){return leaf::Tactical_Unit_Clamped_IU(p,in,const_cast<double*>(out));}
bool Callback_Tactical_Unit_Guarded_Ratio(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Guarded_Ratio_WD(p,in,const_cast<double*>(out)))!=0;}
bool Callback_Tactical_Unit_Faction_Ratio(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Faction_Ratio_WP(p,in,const_cast<double*>(out)))!=0;}
bool Callback_Tactical_Unit_Owner_Ratio(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Owner_Ratio_WH(p,in,const_cast<double*>(out)))!=0;}
bool Callback_Tactical_Unit_Timer(void* p,void* in,const double* out,std::uint32_t){return leaf::Evaluate_Object_Timer_OM(p,in,const_cast<double*>(out));}
bool Callback_Tactical_Unit_Flag(void* p,void* in,const double* out,std::uint32_t){return leaf::Tactical_Unit_Flag_HY(p,in,const_cast<double*>(out));}
bool Callback_Tactical_Unit_Transport(void* p,void* in,const double* out,std::uint32_t){return leaf::Transport_Matches_Type_List_UK(p,in,const_cast<double*>(out));}
bool Callback_Tactical_Unit_Radius(void* p,void* in,const double* out,std::uint32_t){return leaf::Count_Objects_In_Radius_PD(p,in,const_cast<double*>(out));}
bool Callback_Tactical_Unit_Related_Names(void* p,void* in,const double* out,std::uint32_t){return leaf::Evaluate_Related_Type_Names_UO(p,in,const_cast<double*>(out));}
bool Callback_Tactical_Location_Visible(void* p,void* in,const double* out,std::uint32_t){return leaf::Evaluate_Tactical_Location_RW(p,in,const_cast<double*>(out));}
bool Callback_Tactical_Location_Hidden(void* p,void* in,const double* out,std::uint32_t key){return static_cast<std::uint8_t>(leaf::Evaluate_Location_Without_Flag_SF(p,reinterpret_cast<std::uintptr_t>(in),reinterpret_cast<std::uintptr_t>(out),key))!=0;}
bool Callback_Tactical_Location_Active_Ability(void* p,void* in,const double* out,std::uint32_t){return leaf::Evaluate_Active_Ability_Ratio_WM(p,in,const_cast<double*>(out));}
bool Callback_Tactical_Location_Inactive_Ability(void* p,void* in,const double* out,std::uint32_t){return leaf::Evaluate_Inactive_Ability_WO(p,in,const_cast<double*>(out));}
bool Callback_Tactical_Location_Active_Player_Ability(void* p,void* in,const double* out,std::uint32_t){return leaf::Evaluate_Active_Player_Ability_Ratio_WT(p,in,const_cast<double*>(out));}
bool Callback_Tactical_Location_Inactive_Player_Ability(void* p,void* in,const double* out,std::uint32_t){return leaf::Evaluate_Inactive_Ability_Ratio_WR(p,in,const_cast<double*>(out));}
bool Callback_Tactical_Location_Threat(void* p,void* in,const double* out,std::uint32_t){return leaf::Evaluate_Threat_PP(p,in,const_cast<double*>(out));}
bool Callback_Tactical_Location_Virtual12(void* p,void* in,const double* out,std::uint32_t key){return static_cast<std::uint8_t>(leaf::Evaluate_Location_SA(p,in,const_cast<double*>(out),key))!=0;}
bool Callback_Tactical_Location_Default_Area(void* p,void* in,const double* out,std::uint32_t key){return static_cast<std::uint8_t>(leaf::TacticalLocation_Evaluate_Default_SG(p,reinterpret_cast<std::uintptr_t>(in),reinterpret_cast<std::uintptr_t>(out),key))!=0;}
bool Callback_Tactical_Location_Visible_Area(void* p,void* in,const double* out,std::uint32_t){return leaf::Evaluate_Visible_Location_RX(p,in,const_cast<double*>(out));}
bool Callback_Tactical_Location_Default_Request(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Default_Request_Ratio_WN(p,in,const_cast<double*>(out)))!=0;}
bool Callback_Tactical_Location_Alternate_Request(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Alternate_Request_Ratio_WL(p,in,const_cast<double*>(out)))!=0;}
bool Callback_Tactical_Location_Default_Context(void* p,void* in,const double* out,std::uint32_t){return leaf::Evaluate_Default_Context_Ratio_WS(p,in,const_cast<double*>(out))!=0;}
bool Callback_Tactical_Location_Alternate_Context(void* p,void* in,const double* out,std::uint32_t){return leaf::Evaluate_Alternate_Context_Ratio_WU(p,in,const_cast<double*>(out))!=0;}
bool Callback_Tactical_Location_Enabled(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Location_Enabled_RY(p,in,const_cast<double*>(out)))!=0;}
bool Callback_Tactical_Location_Disabled(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>(leaf::Evaluate_Location_Hidden_RV(p,in,const_cast<double*>(out)))!=0;}
bool Callback_Tactical_Location_Allied_Distance(void* p,void* in,const double* out,std::uint32_t){return leaf::Find_Nearest_Allied_Distance_UM(p,in,const_cast<double*>(out));}
bool Callback_Tactical_Location_Neutral_Distance(void* p,void* in,const double* out,std::uint32_t){return leaf::Find_Nearest_Neutral_Distance_UL(p,in,const_cast<double*>(out));}
bool Callback_Ship_Category_Average(void* p,void* in,const double* out,std::uint32_t){return leaf::Average_Category_Values_PD(p,in,const_cast<double*>(out));}
bool Callback_Ship_Subobject_Flag(void* p,void* in,const double* out,std::uint32_t){return leaf::Ship_Subobject_Flag_HY(p,in,const_cast<double*>(out));}
bool Callback_Galactic_Average(void* p,void* in,const double* out,std::uint32_t){return leaf::Average_Valid_Targets_RN(p,in,const_cast<double*>(out));}
bool Callback_Galactic_Count(void* p,void* in,const double* out,std::uint32_t){return leaf::Count_Valid_Targets_RG(p,in,const_cast<double*>(out));}
bool Callback_Game_Force_Contained(void* p,void* in,const double* out,std::uint32_t){return leaf::Evaluate_Default_Contained_Objects_WK(p,in,const_cast<double*>(out));}
bool Callback_Game_Force_Maximum(void* p,void* in,const double* out,std::uint32_t){return leaf::Evaluate_Default_Maximum_WH(p,in,const_cast<double*>(out));}
bool Callback_Game_Force_Default(void* p,void* in,const double* out,std::uint32_t){return leaf::Evaluate_Contained_Default_WI(p,in,const_cast<double*>(out));}
bool Callback_Game_Force_Other(void* p,void* in,const double* out,std::uint32_t){return leaf::Evaluate_Default_Maximum_WU(p,in,const_cast<double*>(out));}
template<std::uintptr_t Id>
bool Land_Source_Probe(void* p,void* in,const double* out,std::uint32_t) {
    using Probe=bool(*)(void*,std::uintptr_t,double*);
    return reimpl::original<Probe>(Id)(p,reinterpret_cast<std::uintptr_t>(in),const_cast<double*>(out));
}
template<std::uintptr_t Id>
bool Land_Context_Probe(void* p,void* in,const double* out,std::uint32_t) {
    using Probe=bool(*)(void*,void*,double*);
    return reimpl::original<Probe>(Id)(p,in,const_cast<double*>(out));
}
Cached_Callback Native_Callback(std::uintptr_t id){switch(id){
case 0x1406d7170:return Land_Source_Probe<0x1406d7170>;
case 0x1406d71b0:return Land_Source_Probe<0x1406d71b0>;
case 0x1406d7200:return Land_Context_Probe<0x1406d7200>;
case 0x1406d71f0:return Land_Context_Probe<0x1406d71f0>;
case 0x1406d72c0:return Land_Context_Probe<0x1406d72c0>;
case 0x1406d5750:return Land_Context_Probe<0x1406d5750>;
case 0x1406d5740:return Land_Context_Probe<0x1406d5740>;
case 0x1406d5860:return Land_Context_Probe<0x1406d5860>;
case 0x14066e220:return Callback_Galactic_Average;case 0x14066e2c0:return Callback_Galactic_Count;case 0x1406e3680:return Callback_Game_Force_Contained;case 0x1406e39e0:return Callback_Game_Force_Maximum;case 0x1406e3a00:return Callback_Game_Force_Default;case 0x1406e39f0:return Callback_Game_Force_Other;case 0x1406d28b0:return Callback_Ship_Category_Average;case 0x1406d2860:return Callback_Ship_Subobject_Flag;case 0x14072de30:return Callback_Tactical_Location_Visible;case 0x14072d5d0:return Callback_Tactical_Location_Hidden;case 0x14072de10:return Callback_Tactical_Location_Active_Ability;case 0x14072d5b0:return Callback_Tactical_Location_Inactive_Ability;case 0x14072de20:return Callback_Tactical_Location_Active_Player_Ability;case 0x14072d5c0:return Callback_Tactical_Location_Inactive_Player_Ability;case 0x14072cf10:return Callback_Tactical_Location_Threat;case 0x14072c664:return Callback_Tactical_Location_Virtual12;case 0x14072d600:return Callback_Tactical_Location_Default_Area;case 0x14072de60:return Callback_Tactical_Location_Visible_Area;case 0x14072d5e0:return Callback_Tactical_Location_Default_Request;case 0x14072de40:return Callback_Tactical_Location_Alternate_Request;case 0x14072d5f0:return Callback_Tactical_Location_Default_Context;case 0x14072de50:return Callback_Tactical_Location_Alternate_Context;case 0x14072de70:return Callback_Tactical_Location_Enabled;case 0x14072d610:return Callback_Tactical_Location_Disabled;case 0x14072d5a0:return Callback_Tactical_Location_Allied_Distance;case 0x14072d590:return Callback_Tactical_Location_Neutral_Distance;case 0x140733920:return Callback_Tactical_Unit_Child_Ratio;case 0x14072c65c:return Callback_Tactical_Unit_Virtual11;case 0x1407337f0:return Callback_Tactical_Unit_Speed;case 0x140732cc0:return Callback_Tactical_Unit_Clamped;case 0x140732d00:return Callback_Tactical_Unit_Guarded_Ratio;case 0x1407331a0:return Callback_Tactical_Unit_Faction_Ratio;case 0x140732f40:return Callback_Tactical_Unit_Owner_Ratio;case 0x140733730:return Callback_Tactical_Unit_Timer;case 0x140733830:return Callback_Tactical_Unit_Flag;case 0x140733500:return Callback_Tactical_Unit_Transport;case 0x140733870:return Callback_Tactical_Unit_Radius;case 0x140732900:return Callback_Tactical_Unit_Related_Names;case 0x140731380:return Callback_Tactical_Object_Allied;case 0x140731370:return Callback_Tactical_Object_Enemy;case 0x140731400:return Callback_Tactical_Object_Membership;case 0x140731390:return Callback_Tactical_Object_Capacity;case 0x140730dc0:return Callback_Tactical_Object_Type_Count;case 0x140735290:return Callback_Tactical_Player_Ratio;case 0x1407354c0:return Callback_Tactical_Player_Player_Ratio;case 0x1407347bc:return Callback_Tactical_Player_Visible_Dispatch;case 0x140735e10:return Callback_Tactical_Player_Defender;case 0x1407357c0:return Callback_Tactical_Player_Enabled_Ratio;case 0x1406d4350:return Land_Source_Probe<0x1406d4350>;case 0x1406d43d0:return Land_Source_Probe<0x1406d43d0>;case 0x1406d4450:return Callback_Tactical_Player_Visible;case 0x140735020:return Callback_Tactical_Player_Disabled_Ratio;case 0x140735030:return Callback_Tactical_Player_Category;case 0x140734fc0:return Callback_Tactical_Player_Retreat;case 0x1407347c4:return Callback_Tactical_Player_Count_Dispatch;case 0x140735ea0:return Callback_Tactical_Player_Subject;case 0x140735ef0:return Callback_Tactical_Player_Owned_Count;case 0x1407364d0:return Callback_Tactical_Player_Production;case 0x140736320:return Callback_Tactical_Player_Sum;case 0x140736700:return Callback_Tactical_Player_Population;case 0x1406e09a0:return Callback_Player_Property;case 0x1406e0560:return Callback_Player_Goal;case 0x1406e0700:return Callback_Player_Faction;case 0x1406e08e0:return Callback_Player_Flag;case 0x1406dfbb8:return Callback_Player_Required;case 0x1406e0620:return Callback_Player_Controller;case 0x140254a14:return Callback_Player_Value;case 0x1406e0490:return Callback_Player_Key_Count;case 0x140737ee0:return Callback_Tactical_Category;case 0x140737f80:return Callback_Tactical_Fraction;case 0x1406e2140:return Callback_Game_Count;case 0x1406e2090:return Callback_Game_Probe;case 0x1406e1f20:return Callback_Game_Frame;case 0x1406e1ff0:return Callback_Game_Tactical;case 0x1406e1fb0:return Callback_Game_Flags;case 0x1406e2110:return Callback_Game_Elapsed;case 0x1406e1f00:return Callback_Game_Global;case 0x1406e2060:return Callback_Game_Mode;case 0x1406e20e0:return Callback_Game_Tutorial;case 0x14064dc50:return Callback_Visible;case 0x14064ff50:return Callback_Index;case 0x14064fd60:return Callback_Name;case 0x14064fd20:return Callback_Flag;case 0x1406511c0:return Callback_Income;default:throw std::invalid_argument("Unknown native type evaluator callback");}}
void Destroy_Cache_Nodes(Cache_Node* node,std::exception_ptr& failure){
 while(node&&!node->Nil){Destroy_Cache_Nodes(node->Right,failure);auto* left=node->Left;
  auto* map=reinterpret_cast<foundation::IdentityMap*>(node->Bindings+8);
  if(map->sentinel)for(auto* n=map->sentinel->next;n!=map->sentinel;n=n->next){auto* value=reinterpret_cast<void*>(n->value);if(value)try{if((*static_cast<std::int32_t(***)(void*)>(value))[5](value)==2)leaf::Queue_Sole_Reference_UQ(&n->value,0,0,0);}catch(...){if(!failure)failure=std::current_exception();}}
  if(map->sentinel)for(auto* n=map->sentinel->next;n!=map->sentinel;n=n->next){void* value=reinterpret_cast<void*>(n->value);n->value=0;if(value)try{(*static_cast<void(***)(void*)>(value))[1](value);}catch(...){if(!failure)failure=std::current_exception();}}
  foundation::Destroy_Identity_Map(map);
  game_stl::Game_Delete(node,0x80);node=left;
 }
}
void Destroy_Cache(void* p){
 Literal_Index::Retire(p);
 auto* c=static_cast<Cached*>(p);auto* head=c->Head;c->Head=nullptr;c->Count=0;std::exception_ptr failure;
 if(head){Destroy_Cache_Nodes(head->Parent,failure);game_stl::Game_Delete(head,0x80);}if(failure)std::rethrow_exception(failure);
}
void Finish(void* p,bool remove,std::uint64_t bytes,engine::signals::Owner_Destruction completion){
 for(auto* d=Destruction::Active;d;d=d->Previous)if(d->Self==p){d->DeleteStorage|=remove;return;}
 if(engine::signals::Defer_Owner_Destruction(p,completion,remove))return;
 Destruction scope(p,remove,bytes);std::exception_ptr failure;
 if(bytes==0xb0)try{Destroy_Cache(p);}catch(...){failure=std::current_exception();}
 try{game::Destroy_Perceptual_Evaluator_Contents(p);}catch(...){if(!failure)failure=std::current_exception();}
 if(failure)std::rethrow_exception(failure);
}
void Finish_Player_Common(void* p,bool remove,std::uint64_t bytes,engine::signals::Owner_Destruction completion){
 for(auto* d=Destruction::Active;d;d=d->Previous)if(d->Self==p){d->DeleteStorage|=remove;return;}
 if(engine::signals::Defer_Owner_Destruction(p,completion,remove))return;
 Destruction scope(p,remove,bytes);std::exception_ptr failure;
 auto protect=[&](auto action){try{action();}catch(...){if(!failure)failure=std::current_exception();}};
 Install_Player_Evaluator_Tables(p);auto* object=static_cast<Player_Evaluator*>(p);
 if(object->Target){protect([&]{leaf::Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),object->Target,&object->Listener,0);});object->Target=nullptr;}
 object->Listener=&unlinked_player_listener;
 protect([&]{reinterpret_cast<MultiLinkedListMember*>(&object->Listener)->Unlink_All();});
 protect([&]{game::Destroy_Perceptual_Evaluator_Contents(p);});
 if(failure)std::rethrow_exception(failure);
}
void Finish_Player(void* p,bool remove){Finish_Player_Common(p,remove,0xa8,Finish_Player);}
void Finish_Galactic_Player(void* p,bool remove){Finish_Player_Common(p,remove,0xb8,Finish_Galactic_Player);}
void Tidy_Game_Object(void* p){
 Install_Game_Object_Evaluator_Tables(p);auto* object=static_cast<Game_Object_Evaluator*>(p);std::exception_ptr failure;
 auto protect=[&](auto action){try{action();}catch(...){if(!failure)failure=std::current_exception();}};
 if(object->Target){
  protect([&]{leaf::Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),static_cast<unsigned char*>(object->Target)+0x38,&object->Listener,0);});
  protect([&]{leaf::Erase_Int_Key_KT(p,*Perception_Token_Field<std::int32_t,0x140a43c74>());});
  object->Target=nullptr;
 }
 object->Listener=&unlinked_player_listener;
 protect([&]{reinterpret_cast<MultiLinkedListMember*>(&object->Listener)->Unlink_All();});
 protect([&]{game::Destroy_Perceptual_Evaluator_Contents(p);});
 if(failure)std::rethrow_exception(failure);
}
// Share the base evaluator destruction scope, including virtual delete
// requests sent back by signal0 listeners while the base table is installed.
void Finish_Planet_Object(void* p,bool remove){
 for(auto* d=Destruction::Active;d;d=d->Previous)if(d->Self==p){d->DeleteStorage|=remove;return;}
 if(engine::signals::Defer_Owner_Destruction(p,Finish_Planet_Object,remove))return;
 Destruction scope(p,remove,0xe8);Install_Planet_Evaluator_Tables(p);std::exception_ptr failure;
 try{foundation::free_dynamic_vector_storage(static_cast<unsigned char*>(p)+0xc0);}catch(...){failure=std::current_exception();}
 try{Tidy_Game_Object(p);}catch(...){if(!failure)failure=std::current_exception();}
 if(failure)std::rethrow_exception(failure);
}
void Finish_Planet_Force(void* p,bool remove){
 for(auto* d=Destruction::Active;d;d=d->Previous)if(d->Self==p){d->DeleteStorage|=remove;return;}
 if(engine::signals::Defer_Owner_Destruction(p,Finish_Planet_Force,remove))return;
 Destruction scope(p,remove,0xc0);std::exception_ptr failure;
 try{foundation::free_dynamic_vector_storage(static_cast<unsigned char*>(p)+0xa8);}catch(...){failure=std::current_exception();}
 try{Tidy_Game_Object(p);}catch(...){if(!failure)failure=std::current_exception();}
 if(failure)std::rethrow_exception(failure);
}
struct Native_Hint_Evaluator {std::uint8_t Base[0x88];game_stl::String Name;Hint_Values Values;};
static_assert(sizeof(Native_Hint_Evaluator)==0xe8&&offsetof(Native_Hint_Evaluator,Values)==0xa8);
void Finish_Hint_Evaluator(void* p,bool remove){
 for(auto* d=Destruction::Active;d;d=d->Previous)if(d->Self==p){d->DeleteStorage|=remove;return;}
 if(engine::signals::Defer_Owner_Destruction(p,Finish_Hint_Evaluator,remove))return;
 Destruction scope(p,remove,0xe8);auto* h=static_cast<Native_Hint_Evaluator*>(p);std::exception_ptr failure;
 auto protect=[&](auto action){try{action();}catch(...){if(!failure)failure=std::current_exception();}};
 protect([&]{Destroy_Hint_Values_Map(&h->Values);});protect([&]{game_stl::Tidy(&h->Name);});protect([&]{game::Destroy_Perceptual_Evaluator_Contents(p);});
 if(failure)std::rethrow_exception(failure);
}
void Finish_Game_Object(void* p,bool remove){
 for(auto* d=Destruction::Active;d;d=d->Previous)if(d->Self==p){d->DeleteStorage|=remove;return;}
 if(engine::signals::Defer_Owner_Destruction(p,Finish_Game_Object,remove))return;
 Destruction scope(p,remove,0xa8);Tidy_Game_Object(p);
}
void Finish_Tactical_Object(void* p,bool remove){
 for(auto* d=Destruction::Active;d;d=d->Previous)if(d->Self==p){d->DeleteStorage|=remove;return;}
 if(engine::signals::Defer_Owner_Destruction(p,Finish_Tactical_Object,remove))return;
 Destruction scope(p,remove,0xb8);Tidy_Game_Object(p);
}
void Finish_Space_Ship(void* p,bool remove){
 for(auto* d=Destruction::Active;d;d=d->Previous)if(d->Self==p){d->DeleteStorage|=remove;return;}
 if(engine::signals::Defer_Owner_Destruction(p,Finish_Space_Ship,remove))return;
 Destruction scope(p,remove,0x1f0);std::exception_ptr failure;
 auto protect=[&](auto action){try{action();}catch(...){if(!failure)failure=std::current_exception();}};
 auto* object=static_cast<Space_Ship_Evaluator*>(p);
 for(std::size_t i=13;i!=0;--i)if(object->Categories[i-1].First)protect([&]{game_stl::Free_Storage(&object->Categories[i-1]);});
 protect([&]{Tidy_Game_Object(p);});
 if(failure)std::rethrow_exception(failure);
}
void Destroy_Location_Map(Location_Evaluator* p){
 auto& map=p->Map;
 if(map.BucketsBegin){const auto bytes=(reinterpret_cast<std::uintptr_t>(map.BucketsEnd)-reinterpret_cast<std::uintptr_t>(map.BucketsBegin))&~std::uintptr_t{7};game_stl::Deallocate_Bytes(map.BucketsBegin,bytes);}
 map.BucketsBegin=map.BucketsEnd=map.BucketsCapacity=nullptr;
 auto* head=map.Head;map.Head=nullptr;map.Size=0;
 if(head){head->Prev->Next=nullptr;auto* node=head->Next;while(node){auto* next=node->Next;game_stl::Game_Delete(node,0x18);node=next;}game_stl::Game_Delete(head,0x18);}
}
void Tidy_Location(void* p){
 auto* object=static_cast<Location_Evaluator*>(p);std::exception_ptr failure;
 auto protect=[&](auto action){try{action();}catch(...){if(!failure)failure=std::current_exception();}};
 protect([&]{Destroy_Location_Map(object);});
 protect([&]{leaf_dr::SpaceLocationPerceptualEvaluatorClass_Unregister_Owner_Secondary(static_cast<unsigned char*>(p)+0x88);});object->Target=nullptr;
 object->Listener=&unlinked_player_listener;
 protect([&]{reinterpret_cast<MultiLinkedListMember*>(&object->Listener)->Unlink_All();});
 protect([&]{game::Destroy_Perceptual_Evaluator_Contents(p);});
 if(failure)std::rethrow_exception(failure);
}
void Finish_Location(void* p,bool remove){
 for(auto* d=Destruction::Active;d;d=d->Previous)if(d->Self==p){d->DeleteStorage|=remove;return;}
 if(engine::signals::Defer_Owner_Destruction(p,Finish_Location,remove))return;
 Destruction scope(p,remove,0x108);Tidy_Location(p);
}

void Finish_Root_Lookup(void* p,bool remove){
 for(auto* d=Destruction::Active;d;d=d->Previous)if(d->Self==p){d->DeleteStorage|=remove;return;}
 if(engine::signals::Defer_Owner_Destruction(p,Finish_Root_Lookup,remove))return;
 Destruction scope(p,remove,0xb0);game_stl::Tidy(&static_cast<Root_Lookup*>(p)->Name);
 game::Destroy_Perceptual_Evaluator_Contents(p);
}
void Finish_Base(void* p,bool remove){Finish(p,remove,0x88,Finish_Base);}
void Finish_Function(void* p,bool remove){Finish(p,remove,0x90,Finish_Function);}
void Finish_Type(void* p,bool remove){Finish(p,remove,0x90,Finish_Type);}
void Finish_Cached(void* p,bool remove){Finish(p,remove,0xb0,Finish_Cached);}
std::uint32_t Save_Cached(void*,void*,std::uint8_t);
std::uint32_t Load_Cached(void*,void*);
struct Fogged_Planet_Callback {
 Cached Visible;const Player_Listener_Table* Listener;MultiLinkedListNode* Links;
 std::uint8_t Revealed,UnwrittenC1[7];double LastFrame;std::uint32_t Mask,UnwrittenD4;void* Owner;
};
static_assert(sizeof(Fogged_Planet_Callback)==0xe0&&offsetof(Fogged_Planet_Callback,Listener)==0xb0&&offsetof(Fogged_Planet_Callback,LastFrame)==0xc8&&offsetof(Fogged_Planet_Callback,Owner)==0xd8);
void Finish_Fogged_Planet_Callback(void* p,bool remove){
 for(auto* d=Destruction::Active;d;d=d->Previous)if(d->Self==p){d->DeleteStorage|=remove;return;}
 if(engine::signals::Defer_Owner_Destruction(p,Finish_Fogged_Planet_Callback,remove))return;
 Destruction scope(p,remove,0xe0);auto* object=static_cast<Fogged_Planet_Callback*>(p);std::exception_ptr failure;
 auto protect=[&](auto action){try{action();}catch(...){if(!failure)failure=std::current_exception();}};
 object->Listener=&unlinked_player_listener;
 protect([&]{reinterpret_cast<MultiLinkedListMember*>(&object->Listener)->Unlink_All();});
 protect([&]{Destroy_Cache(p);});protect([&]{game::Destroy_Perceptual_Evaluator_Contents(p);});
 if(failure)std::rethrow_exception(failure);
}
void* Delete_Planet_Callback_Secondary(void* p,std::uint32_t flags){return Delete_Cached_Evaluator(static_cast<unsigned char*>(p)-0x18,flags);}
void* Delete_Fogged_Planet_Secondary(void* p,std::uint32_t flags){return Delete_Fogged_Planet_Callback(static_cast<unsigned char*>(p)-0x18,flags);}
void* Delete_Fogged_Planet_Listener(void* p,std::uint32_t flags){return Delete_Fogged_Planet_Callback(static_cast<unsigned char*>(p)-0xb0,flags);}
std::uintptr_t Planet_Callback_Notify(void* p,std::uintptr_t sender,std::uintptr_t signal,std::uintptr_t data){leaf::Handle_Evaluation_Event_WG(p,sender,signal,reinterpret_cast<void*>(data));return 0;}
struct Planet_Visible_Callback_Table {
 Delete Destroy;bool(*Evaluate)(void*,void*,void**);void*(*Null2)(void*);bool(*Leaf)(void*);void(*Unused)(void*);
 std::uint32_t(*Save)(void*,void*,std::uint8_t);void*(*Script)(void*);std::uint32_t(*Load)(void*,void*);void(*Initialize)(void*);
};
struct Planet_Fogged_Callback_Table {
 Delete Destroy;bool(*Evaluate)(void*,void*,double*);void*(*Null2)(void*);bool(*Leaf)(void*);void(*Unused)(void*);
 std::uint8_t(*Save)(void*,void*,std::uint8_t);void*(*Script)(void*);std::uint32_t(*Load)(void*,void*);void(*Initialize)(void*);
 bool(*Visible)(void*);bool(*Cached)(void*,void*,double*,std::uint32_t);std::int64_t(*Frame)(const void*);
};
static_assert(sizeof(Planet_Visible_Callback_Table)==0x48&&sizeof(Planet_Fogged_Callback_Table)==0x60);
void* Make_Hint_Node(void*);
std::uintptr_t Evaluate_Hint(void* p,void* input,void* output){return leaf::HintPerceptualEvaluatorClass_Evaluate(p,input,static_cast<std::uint64_t*>(output));}
std::uint32_t Save_Hint(void* p,void* output,std::uint8_t mode){return leaf::HintPerceptualEvaluatorClass_Save_RF(p,output,mode);}
void* Delete_Hint_Secondary(void* p,std::uint32_t flags){return Delete_Hint_Evaluator(static_cast<unsigned char*>(p)-0x18,flags);}
const Table hint_evaluator{Delete_Hint_Evaluator,Evaluate_Hint,Null,False,Noop,Save_Hint,Null,leaf::HintPerceptualEvaluatorClass_Load_RM,leaf::Register_Visible_Evaluator_XO};
const Diagnostics_Table hint_diagnostics{Delete_Hint_Secondary,Make_Hint_Node};
void* Make_Planet_Callback_Node(void*);
void* Make_Force_Callback_Node(void*);
const Planet_Visible_Callback_Table planet_visible_callback{Delete_Cached_Evaluator,leaf::Evaluate_With_Recent_Cache_WT,Null,False,Noop,Save_Cached,Null,Load_Cached,leaf::Register_Visible_Evaluator_XO};
void* Make_Galactic_Player_Callback_Node(void*);
const auto galactic_player_callback=[] {
 struct Galactic_Callback_Table {Delete Destroy;bool(*Evaluate)(void*,void*,double*);void*(*Null2)(void*);bool(*Leaf)(void*);void(*Unused)(void*);std::uint32_t(*Save)(void*,void*,std::uint8_t);void*(*Script)(void*);std::uint32_t(*Load)(void*,void*);void(*Initialize)(void*);};
 return Galactic_Callback_Table{Delete_Cached_Evaluator,leaf::Find_Cached_Evaluation_WP,Null,False,Noop,Save_Cached,Null,Load_Cached,leaf::Register_Visible_Evaluator_XO};
}();
const Diagnostics_Table galactic_player_callback_diagnostics{Delete_Planet_Callback_Secondary,Make_Galactic_Player_Callback_Node};
const Planet_Fogged_Callback_Table planet_fogged_callback{Delete_Fogged_Planet_Callback,leaf::Evaluate_With_Elapsed_Time_WP,Null,False,Noop,leaf::Save_Visible_Evaluator_ZP,Null,leaf::Load_Binding_Evaluator_WM,leaf::Register_Visible_Evaluator_XO,leaf::Fogged_Planet_Unit_Is_Visible_OD,leaf::Evaluate_Recent_Or_Cache_WR,leaf::Truncate_Double_Value_SE};
const Diagnostics_Table planet_visible_callback_diagnostics{Delete_Planet_Callback_Secondary,Make_Planet_Callback_Node},planet_fogged_callback_diagnostics{Delete_Fogged_Planet_Secondary,Make_Planet_Callback_Node};
const Diagnostics_Table force_visible_callback_diagnostics{Delete_Planet_Callback_Secondary,Make_Force_Callback_Node},force_fogged_callback_diagnostics{Delete_Fogged_Planet_Secondary,Make_Force_Callback_Node};
const Player_Listener_Table planet_callback_listener{Delete_Fogged_Planet_Listener,Planet_Callback_Notify,True};
void* Delete_Type_Secondary(void* p,std::uint32_t flags){return Delete_Type_Evaluator(static_cast<unsigned char*>(p)-0x18,flags);}
void* Delete_Cached_Secondary(void* p,std::uint32_t flags){return Delete_Cached_Evaluator(static_cast<unsigned char*>(p)-0x18,flags);}
void Init_Type(void* p){leaf::Initialize_Type_Evaluators_YA(p);}void Init_Planet(void* p){leaf::Register_Planet_Type_Evaluator_YK(p);}
std::uintptr_t Evaluate_Cached(void* p,void* in,void* out){return leaf::Find_Cached_Evaluation_WP(p,in,static_cast<double*>(out));}
std::uint32_t Save_Cached(void* p,void* out,std::uint8_t mode){return leaf::Save_Evaluator_Map_ZG(p,out,mode);}
std::uint32_t Load_Cached(void* p,void* in){return leaf::Load_Evaluator_Fields_WW(p,in);}
void* Make_Cached_Diagnostics(void*,Cached_Evaluator_Kind);
void* Make_Visible_Node(void* p){return Make_Cached_Diagnostics(p,Cached_Evaluator_Kind::Visible);}
void* Make_Type_Node(void* p){return Make_Cached_Diagnostics(p,Cached_Evaluator_Kind::Type);}
void* Make_Planet_Node(void* p){return Make_Cached_Diagnostics(p,Cached_Evaluator_Kind::Planet);}
void* Make_Galactic_Game_Node(void* p){return Make_Cached_Diagnostics(p,Cached_Evaluator_Kind::GalacticGame);}
void* Make_Game_Force_Node(void* p){return Make_Cached_Diagnostics(p,Cached_Evaluator_Kind::GameForce);}
void* Make_Game_Node(void* p){return Make_Cached_Diagnostics(p,Cached_Evaluator_Kind::Game);}
void* Make_Tactical_Game_Node(void* p){return Make_Cached_Diagnostics(p,Cached_Evaluator_Kind::TacticalGame);}
void* Make_Tactical_Player_Node(void* p){return Make_Cached_Diagnostics(p,Cached_Evaluator_Kind::TacticalPlayer);}
void* Make_Tactical_Object_Node(void* p){return Make_Cached_Diagnostics(p,Cached_Evaluator_Kind::TacticalObject);}
void* Make_Tactical_Unit_Node(void* p){return Make_Cached_Diagnostics(p,Cached_Evaluator_Kind::TacticalUnit);}
void* Make_Tactical_Location_Node(void* p){return Make_Cached_Diagnostics(p,Cached_Evaluator_Kind::TacticalLocation);}
void* Make_Ship_Node(void* p){return Make_Cached_Diagnostics(p,Cached_Evaluator_Kind::Ship);}
void* Make_Player_Node(void* p){return Make_Cached_Diagnostics(p,Cached_Evaluator_Kind::Player);}
const Table type{Delete_Type_Evaluator,leaf::PerceptualEvaluatorClass_Evaluate_MI,Null,True,Noop,leaf::PerceptualEvaluatorClass_Save_NQ,Null,leaf::Load_Perceptual_Evaluator_QT,Init_Type};
const Table planet{Delete_Type_Evaluator,leaf::PerceptualEvaluatorClass_Evaluate_MI,Null,True,Noop,leaf::PerceptualEvaluatorClass_Save_NQ,Null,leaf::Load_Perceptual_Evaluator_QT,Init_Planet};
const Diagnostics_Table type_diagnostics{Delete_Type_Secondary,leaf::Create_Evaluator_Diagnostics_QX};
const Table cached{Delete_Cached_Evaluator,Evaluate_Cached,Null,False,Noop,Save_Cached,Null,Load_Cached,leaf::Register_Visible_Evaluator_XO};
const Table game_cached{Delete_Cached_Evaluator,Evaluate_Cached,Null,False,Noop,Save_Cached,Null,Load_Cached,leaf::Register_Visible_Evaluator_XO};
const Diagnostics_Table galactic_game_cached_diagnostics{Delete_Cached_Secondary,Make_Galactic_Game_Node},game_force_cached_diagnostics{Delete_Cached_Secondary,Make_Game_Force_Node};
const Diagnostics_Table game_diagnostics{Delete_Cached_Secondary,Make_Game_Node};
const Table tactical_player_cached{Delete_Cached_Evaluator,Evaluate_Cached,Null,False,Noop,Save_Cached,Null,Load_Cached,leaf::Register_Visible_Evaluator_XO};
const Diagnostics_Table cached_tactical_player_diagnostics{Delete_Cached_Secondary,Make_Tactical_Player_Node};
const Table tactical_object_cached{Delete_Cached_Evaluator,Evaluate_Cached,Null,False,Noop,Save_Cached,Null,Load_Cached,leaf::Register_Visible_Evaluator_XO};
const Table tactical_unit_cached{Delete_Cached_Evaluator,Evaluate_Cached,Null,False,Noop,Save_Cached,Null,Load_Cached,leaf::Register_Visible_Evaluator_XO};
const Table tactical_location_cached{Delete_Cached_Evaluator,Evaluate_Cached,Null,False,Noop,Save_Cached,Null,Load_Cached,leaf::Register_Visible_Evaluator_XO};
const Table ship_cached{Delete_Cached_Evaluator,Evaluate_Cached,Null,False,Noop,Save_Cached,Null,Load_Cached,leaf::Register_Visible_Evaluator_XO};
const Diagnostics_Table cached_tactical_object_diagnostics{Delete_Cached_Secondary,Make_Tactical_Object_Node};
const Diagnostics_Table cached_tactical_unit_diagnostics{Delete_Cached_Secondary,Make_Tactical_Unit_Node};
const Diagnostics_Table cached_tactical_location_diagnostics{Delete_Cached_Secondary,Make_Tactical_Location_Node};
const Diagnostics_Table cached_ship_diagnostics{Delete_Cached_Secondary,Make_Ship_Node};
const Table player_cached{Delete_Cached_Evaluator,Evaluate_Cached,Null,False,Noop,Save_Cached,Null,Load_Cached,leaf::Register_Visible_Evaluator_XO};
const Diagnostics_Table cached_player_diagnostics{Delete_Cached_Secondary,Make_Player_Node};
const Table tactical_game_cached{Delete_Cached_Evaluator,Evaluate_Cached,Null,False,Noop,Save_Cached,Null,Load_Cached,leaf::Register_Visible_Evaluator_XO};
const Diagnostics_Table tactical_game_diagnostics{Delete_Cached_Secondary,Make_Tactical_Game_Node};
const Diagnostics_Table visible_diagnostics{Delete_Cached_Secondary,Make_Visible_Node},cached_type_diagnostics{Delete_Cached_Secondary,Make_Type_Node},cached_planet_diagnostics{Delete_Cached_Secondary,Make_Planet_Node};
struct Node{const void* Table;game_stl::String Text;void* Evaluator;};
static_assert(sizeof(Node)==0x30&&offsetof(Node,Text)==8&&offsetof(Node,Evaluator)==0x28);
void* Descriptor(void*){return Diagnostics_Node_Descriptor();}
void Not_Leaf(void*){leaf::Report_Not_Leaf_Evaluator_UV();}
void* Copy_Name(void* p,void* out){return leaf::Copy_String_Construct(out,&static_cast<Node*>(p)->Text);}
struct Node_Table{void*(*Descriptor)(void*);Delete Destroy;void(*Text)(void*);void(*Children)(void*);void*(*Name)(void*,void*);};
const Node_Table node_table{Descriptor,Delete_Evaluator_Diagnostics_Node,Not_Leaf,leaf::Print_Binding_Diagnostics_WF,Copy_Name};
void Dump_Visible(void* p){statics::Dump_Perception_Bindings<0x14064cc50>(static_cast<std::uint8_t*>(p));}
void Dump_Type(void* p){statics::Dump_Perception_Bindings<0x14064f560>(static_cast<std::uint8_t*>(p));}
void Dump_Force_Callback(void* p){statics::Dump_Perception_Bindings<0x1406d8710>(static_cast<std::uint8_t*>(p));}
void Dump_Planet_Callback(void* p){statics::Dump_Perception_Bindings<0x14065a030>(static_cast<std::uint8_t*>(p));}
void Dump_Planet(void* p){statics::Dump_Perception_Bindings<0x1406509f0>(static_cast<std::uint8_t*>(p));}
void Dump_Galactic_Game(void* p){statics::Dump_Perception_Bindings<0x14066da80>(static_cast<std::uint8_t*>(p));}
void Dump_Game_Force(void* p){statics::Dump_Perception_Bindings<0x1406e2e90>(static_cast<std::uint8_t*>(p));}
void Dump_Game(void* p){statics::Dump_Perception_Bindings<0x1406e17b0>(static_cast<std::uint8_t*>(p));}
void Dump_Tactical_Player(void* p){statics::Dump_Perception_Bindings<0x140734870>(static_cast<std::uint8_t*>(p));}
void Dump_Tactical_Object(void* p){statics::Dump_Perception_Bindings<0x140730670>(static_cast<std::uint8_t*>(p));}
void Dump_Tactical_Unit(void* p){statics::Dump_Perception_Bindings<0x1407321b0>(static_cast<std::uint8_t*>(p));}
void Dump_Tactical_Location(void* p){statics::Dump_Perception_Bindings<0x14072cd40>(static_cast<std::uint8_t*>(p));}
void Dump_Ship(void* p){statics::Dump_Perception_Bindings<0x1406d25c0>(static_cast<std::uint8_t*>(p));}
void Dump_Player(void* p){statics::Dump_Perception_Bindings<0x1406dfd40>(static_cast<std::uint8_t*>(p));}
void Dump_Tactical_Game(void* p){statics::Dump_Perception_Bindings<0x140737790>(static_cast<std::uint8_t*>(p));}
const Node_Table visible_node{Descriptor,Delete_Evaluator_Diagnostics_Node,Dump_Visible,leaf::Print_Binding_Diagnostics_WF,Copy_Name},type_node{Descriptor,Delete_Evaluator_Diagnostics_Node,Dump_Type,leaf::Print_Binding_Diagnostics_WF,Copy_Name},planet_node{Descriptor,Delete_Evaluator_Diagnostics_Node,Dump_Planet,leaf::Print_Binding_Diagnostics_WF,Copy_Name};
const Node_Table galactic_game_node{Descriptor,Delete_Evaluator_Diagnostics_Node,Dump_Galactic_Game,leaf::Print_Binding_Diagnostics_WF,Copy_Name},game_force_node{Descriptor,Delete_Evaluator_Diagnostics_Node,Dump_Game_Force,leaf::Print_Binding_Diagnostics_WF,Copy_Name};
const Node_Table game_node{Descriptor,Delete_Evaluator_Diagnostics_Node,Dump_Game,leaf::Print_Binding_Diagnostics_WF,Copy_Name};
const Node_Table tactical_player_node{Descriptor,Delete_Evaluator_Diagnostics_Node,Dump_Tactical_Player,leaf::Print_Binding_Diagnostics_WF,Copy_Name};
const Node_Table tactical_object_node{Descriptor,Delete_Evaluator_Diagnostics_Node,Dump_Tactical_Object,leaf::Print_Binding_Diagnostics_WF,Copy_Name};
const Node_Table tactical_unit_node{Descriptor,Delete_Evaluator_Diagnostics_Node,Dump_Tactical_Unit,leaf::Print_Binding_Diagnostics_WF,Copy_Name};
const Node_Table tactical_location_node{Descriptor,Delete_Evaluator_Diagnostics_Node,Dump_Tactical_Location,leaf::Print_Binding_Diagnostics_WF,Copy_Name};
const Node_Table ship_node{Descriptor,Delete_Evaluator_Diagnostics_Node,Dump_Ship,leaf::Print_Binding_Diagnostics_WF,Copy_Name};
const Node_Table player_node{Descriptor,Delete_Evaluator_Diagnostics_Node,Dump_Player,leaf::Print_Binding_Diagnostics_WF,Copy_Name};
const Node_Table tactical_game_node{Descriptor,Delete_Evaluator_Diagnostics_Node,Dump_Tactical_Game,leaf::Print_Binding_Diagnostics_WF,Copy_Name};
const Node_Table root_lookup_node{Descriptor,Delete_Evaluator_Diagnostics_Node,leaf::Print_Connection_Target_UZ,Noop,Copy_Name};
void* Make_Root_Lookup_Node(void* p){auto* n=static_cast<Node*>(game_stl::Game_New(sizeof(Node)));game_stl::Construct_Empty(&n->Text);n->Evaluator=static_cast<unsigned char*>(p)-0x18;n->Table=&root_lookup_node;return n;}
const Node_Table planet_callback_node{Descriptor,Delete_Evaluator_Diagnostics_Node,Dump_Planet_Callback,leaf::Print_Binding_Diagnostics_WF,Copy_Name};
void Dump_Galactic_Player_Callback(void* p){statics::Dump_Perception_Bindings<0x140666080>(static_cast<std::uint8_t*>(p));}
const Node_Table galactic_player_callback_node{Descriptor,Delete_Evaluator_Diagnostics_Node,Dump_Galactic_Player_Callback,leaf::Print_Binding_Diagnostics_WF,Copy_Name};
void* Make_Galactic_Player_Callback_Node(void* p){auto* n=static_cast<Node*>(game_stl::Game_New(sizeof(Node)));game_stl::Construct_Empty(&n->Text);n->Evaluator=static_cast<unsigned char*>(p)-0x18;n->Table=&galactic_player_callback_node;return n;}
const Node_Table force_callback_node{Descriptor,Delete_Evaluator_Diagnostics_Node,Dump_Force_Callback,leaf::Print_Binding_Diagnostics_WF,Copy_Name};
void* Make_Force_Callback_Node(void* p){auto* n=static_cast<Node*>(game_stl::Game_New(sizeof(Node)));game_stl::Construct_Empty(&n->Text);n->Evaluator=static_cast<unsigned char*>(p)-0x18;n->Table=&force_callback_node;return n;}
void* Make_Planet_Callback_Node(void* p){auto* n=static_cast<Node*>(game_stl::Game_New(sizeof(Node)));game_stl::Construct_Empty(&n->Text);n->Evaluator=static_cast<unsigned char*>(p)-0x18;n->Table=&planet_callback_node;return n;}
const Node_Table hint_node{Descriptor,Delete_Evaluator_Diagnostics_Node,leaf::Print_Object_Statistics_UV,leaf::Print_Binding_Diagnostics_WF,Copy_Name};
void* Make_Hint_Node(void* p){auto* n=static_cast<Node*>(game_stl::Game_New(sizeof(Node)));game_stl::Construct_Empty(&n->Text);n->Evaluator=static_cast<unsigned char*>(p)-0x18;n->Table=&hint_node;return n;}
void* Make_Cached_Diagnostics(void* p,Cached_Evaluator_Kind kind){auto* n=static_cast<Node*>(game_stl::Game_New(sizeof(Node)));game_stl::Construct_Empty(&n->Text);n->Evaluator=static_cast<unsigned char*>(p)-0x18;n->Table=kind==Cached_Evaluator_Kind::GalacticGame?&galactic_game_node:kind==Cached_Evaluator_Kind::GameForce?&game_force_node:kind==Cached_Evaluator_Kind::Visible?&visible_node:kind==Cached_Evaluator_Kind::Type?&type_node:kind==Cached_Evaluator_Kind::Game?&game_node:kind==Cached_Evaluator_Kind::TacticalGame?&tactical_game_node:kind==Cached_Evaluator_Kind::Player?&player_node:kind==Cached_Evaluator_Kind::TacticalPlayer?&tactical_player_node:kind==Cached_Evaluator_Kind::Ship?&ship_node:kind==Cached_Evaluator_Kind::TacticalLocation?&tactical_location_node:kind==Cached_Evaluator_Kind::TacticalUnit?&tactical_unit_node:kind==Cached_Evaluator_Kind::TacticalObject?&tactical_object_node:&planet_node;return n;}
}
void Install_Galactic_Player_Evaluator_Tables(void* p) noexcept{*static_cast<const Galactic_Player_Table**>(p)=&galactic_player_table;*reinterpret_cast<const Diagnostics_Table**>(static_cast<unsigned char*>(p)+0x18)=&galactic_player_diagnostics;static_cast<Player_Evaluator*>(p)->Listener=&galactic_player_listener;}
void* Delete_Galactic_Player_Evaluator(void* p,std::uint32_t flags){Finish_Galactic_Player(p,(flags&1)!=0);return p;}
void Install_Galactic_Game_Evaluator_Tables(void* p) noexcept{*static_cast<const Space_Game_Table**>(p)=&galactic_game;*reinterpret_cast<const Diagnostics_Table**>(static_cast<unsigned char*>(p)+0x18)=&base_diagnostics;}
void Install_Game_Force_Evaluator_Tables(void* p) noexcept{*static_cast<const Game_Force_Table**>(p)=&game_force;*reinterpret_cast<const Diagnostics_Table**>(static_cast<unsigned char*>(p)+0x18)=&function_diagnostics;}
void Install_Land_Game_Tables(void* p) noexcept {
    Install_Space_Game_Evaluator_Tables(p);
    *static_cast<const Space_Game_Table**>(p)=&land_game;
}
void Install_Land_Unit_Tables(void* p) noexcept {
    Install_Tactical_Unit_Evaluator_Tables(p);
    *static_cast<const Tactical_Unit_Table**>(p)=&land_unit_table;
}
void Install_Space_Game_Evaluator_Tables(void* p) noexcept{*static_cast<const Space_Game_Table**>(p)=&space_game;*reinterpret_cast<const Diagnostics_Table**>(static_cast<unsigned char*>(p)+0x18)=&space_game_diagnostics;}
void Install_Derived_Player_Evaluator_Tables(void* p,bool land) noexcept{*static_cast<const Derived_Player_Table**>(p)=land?&land_player_table:&space_player_table;*reinterpret_cast<const Diagnostics_Table**>(static_cast<unsigned char*>(p)+0x18)=land?&land_player_diagnostics:&space_player_diagnostics;static_cast<Player_Evaluator*>(p)->Listener=land?&land_player_listener:&space_player_listener;}
void Install_Tactical_Player_Evaluator_Tables(void* p) noexcept{*static_cast<const Tactical_Player_Table**>(p)=&tactical_player_table;*reinterpret_cast<const Diagnostics_Table**>(static_cast<unsigned char*>(p)+0x18)=&tactical_player_diagnostics;static_cast<Player_Evaluator*>(p)->Listener=&tactical_player_listener;}
void Install_Player_Evaluator_Tables(void* p) noexcept{*static_cast<const Player_Table**>(p)=&player_table;*reinterpret_cast<const Diagnostics_Table**>(static_cast<unsigned char*>(p)+0x18)=&player_diagnostics;static_cast<Player_Evaluator*>(p)->Listener=&player_listener;}
void* Delete_Player_Evaluator(void* p,std::uint32_t flags){Finish_Player(p,(flags&1)!=0);return p;}
void Install_Game_Object_Evaluator_Tables(void* p) noexcept{*static_cast<const Game_Object_Table**>(p)=&game_object_table;*reinterpret_cast<const Diagnostics_Table**>(static_cast<unsigned char*>(p)+0x18)=&game_object_diagnostics;static_cast<Game_Object_Evaluator*>(p)->Listener=&game_object_listener;}
void* Delete_Planet_Evaluator(void* p,unsigned flags){Finish_Planet_Object(p,(flags&1)!=0);return p;}
void* Delete_Game_Object_Evaluator(void* p,std::uint32_t flags){Finish_Game_Object(p,(flags&1)!=0);return p;}
// Complete-object cleanup does not defer or free a derived caller's allocation.
void Destroy_Game_Object_Evaluator_Contents(void* p){Tidy_Game_Object(p);}
void Install_Tactical_Object_Evaluator_Tables(void* p) noexcept{*static_cast<const Tactical_Object_Table**>(p)=&tactical_object_table;*reinterpret_cast<const Diagnostics_Table**>(static_cast<unsigned char*>(p)+0x18)=&tactical_object_diagnostics;static_cast<Game_Object_Evaluator*>(p)->Listener=&tactical_object_listener;}
void* Delete_Tactical_Object_Evaluator(void* p,std::uint32_t flags){Finish_Tactical_Object(p,(flags&1)!=0);return p;}
void Install_Land_Location_Tables(void* p) noexcept {
    Install_Location_Evaluator_Tables(p,false);
    *static_cast<const Location_Table**>(p)=&land_location_table;
}
void Install_Location_Evaluator_Tables(void* p,bool space) noexcept{
 *static_cast<const Location_Table**>(p)=space?&space_location_table:&tactical_location_table;
 *reinterpret_cast<const Diagnostics_Table**>(static_cast<unsigned char*>(p)+0x18)=space?&space_location_diagnostics:&tactical_location_diagnostics;
 static_cast<Location_Evaluator*>(p)->Listener=space?&space_location_listener:&tactical_location_listener;
}
void* Construct_Tactical_Location_Evaluator(void* p){
 game::Construct_Perceptual_Evaluator(p);Install_Location_Evaluator_Tables(p,false);auto* object=static_cast<Location_Evaluator*>(p);
 object->Links=nullptr;object->Context98=nullptr;object->ContextA0=nullptr;object->Target=nullptr;
 object->Map.Head=nullptr;object->Map.BucketsBegin=object->Map.BucketsEnd=object->Map.BucketsCapacity=nullptr;
 try{object->Map.Construct();}catch(...){auto failure=std::current_exception();try{Tidy_Location(p);}catch(...){}std::rethrow_exception(failure);}
 object->Source=nullptr;object->Coordinates[0]=object->Coordinates[1]=object->Coordinates[2]=0x5d5e0b6b;return p;
}
void* Delete_Location_Evaluator(void* p,std::uint32_t flags){Finish_Location(p,(flags&1)!=0);return p;}
void Destroy_Location_Evaluator_Contents(void* p){Finish_Location(p,false);}
void* New_Space_Location_Evaluator(){
 void* p=game_stl::Game_New(0x108);
 try{Construct_Tactical_Location_Evaluator(p);}catch(...){game_stl::Game_Delete(p,0x108);throw;}
 Install_Location_Evaluator_Tables(p,true);
 try{space_location_table.Initialize(p);}catch(...){auto failure=std::current_exception();try{Delete_Location_Evaluator(p,1);}catch(...){}std::rethrow_exception(failure);}
 return p;
}

void* New_Root_Lookup_Evaluator(){auto* p=static_cast<Root_Lookup*>(game_stl::Game_New(0xb0));
 try{game::Construct_Perceptual_Evaluator(p);}catch(...){game_stl::Game_Delete(p,0xb0);throw;}
 *reinterpret_cast<const Root_Lookup_Table**>(p)=&root_lookup_table;*reinterpret_cast<const Diagnostics_Table**>(p->Base+0x18)=&root_lookup_diagnostics;
 p->Id=-1;p->Name.Pointer=nullptr;game_stl::Construct_Empty(&p->Name);return p;
}
void* Delete_Root_Lookup_Evaluator(void* p,std::uint32_t flags){Finish_Root_Lookup(p,(flags&1)!=0);return p;}
void Set_Root_Lookup_Id(void* p,std::uint32_t value) noexcept{std::memcpy(&static_cast<Root_Lookup*>(p)->Id,&value,sizeof value);}
void Initialize_Game_Object_Evaluator(void* p){Initialize_Game_Object(p);}
void* Delete_Space_Ship_Evaluator(void* p,std::uint32_t flags){Finish_Space_Ship(p,(flags&1)!=0);return p;}
void Install_Space_Ship_Evaluator_Tables(void* p) noexcept{*static_cast<const Tactical_Unit_Table**>(p)=&space_ship_table;*reinterpret_cast<const Diagnostics_Table**>(static_cast<unsigned char*>(p)+0x18)=&space_ship_diagnostics;static_cast<Game_Object_Evaluator*>(p)->Listener=&space_ship_listener;}
void Install_Tactical_Unit_Evaluator_Tables(void* p) noexcept{*static_cast<const Tactical_Unit_Table**>(p)=&tactical_unit_table;*reinterpret_cast<const Diagnostics_Table**>(static_cast<unsigned char*>(p)+0x18)=&tactical_unit_diagnostics;static_cast<Game_Object_Evaluator*>(p)->Listener=&tactical_unit_listener;}
void* Construct_Tactical_Unit_Evaluator(void* p,void* owner,std::uint64_t third,std::uint64_t fourth){
 // The original 7320d0 -> 730580 chain reads only self and borrowed owner.
 static_cast<void>(third);static_cast<void>(fourth);
 leaf::Construct_TacticalObjectPerceptualEvaluator(p,owner);
 Install_Tactical_Unit_Evaluator_Tables(p);return p;
}
void Install_Base_Evaluator_Tables(void* p) noexcept{*static_cast<const Table**>(p)=&base;*reinterpret_cast<const Diagnostics_Table**>(static_cast<unsigned char*>(p)+0x18)=&base_diagnostics;}
void* Delete_Base_Evaluator(void* p,std::uint32_t flags){Finish_Base(p,(flags&1)!=0);return p;}
void* Delete_Function_Evaluator(void* p,std::uint32_t flags){Finish_Function(p,(flags&1)!=0);return p;}
void* New_Function_Evaluator(void* owner){
 if(!owner)return nullptr;void* p=game_stl::Game_New(0x90);
 try{game::Construct_Perceptual_Evaluator(p);}catch(...){game_stl::Game_Delete(p,0x90);throw;}
 *static_cast<const Table**>(p)=&function;*reinterpret_cast<const Diagnostics_Table**>(static_cast<unsigned char*>(p)+0x18)=&function_diagnostics;
 *reinterpret_cast<void**>(static_cast<unsigned char*>(p)+0x88)=owner;return p;
}
void* Delete_Script_Evaluator(void* p,std::uint32_t flags){Finish_Function(p,(flags&1)!=0);return p;}
void* New_Script_Evaluator(void* owner){if(!owner)return nullptr;void* p=game_stl::Game_New(0x90);try{game::Construct_Perceptual_Evaluator(p);}catch(...){game_stl::Game_Delete(p,0x90);throw;}
 *static_cast<const Table**>(p)=&script;*reinterpret_cast<const Diagnostics_Table**>(static_cast<unsigned char*>(p)+0x18)=&script_diagnostics;*reinterpret_cast<void**>(static_cast<unsigned char*>(p)+0x88)=owner;return p;
}
void Install_Type_Evaluator_Tables(void* p,bool is_planet) noexcept{*static_cast<const Table**>(p)=is_planet?&planet:&type;*reinterpret_cast<const Diagnostics_Table**>(static_cast<unsigned char*>(p)+0x18)=&type_diagnostics;}
void* Construct_Type_Evaluator(void* p){game::Construct_Perceptual_Evaluator(p);Install_Type_Evaluator_Tables(p);*reinterpret_cast<void**>(static_cast<unsigned char*>(p)+0x88)=nullptr;return p;}
void* New_Type_Evaluator(void* owner,bool is_planet){if(!owner)return nullptr;void* p=game_stl::Game_New(0x90);try{Construct_Type_Evaluator(p);}catch(...){game_stl::Game_Delete(p,0x90);throw;}
 Install_Type_Evaluator_Tables(p,is_planet);*reinterpret_cast<void**>(static_cast<unsigned char*>(p)+0x88)=owner;
 try{if(is_planet)leaf::Register_Planet_Type_Evaluator_YK(p);else leaf::Initialize_Type_Evaluators_YA(p);}catch(...){Delete_Type_Evaluator(p,1);throw;}return p;
}
void* Delete_Type_Evaluator(void* p,std::uint32_t flags){Finish_Type(p,(flags&1)!=0);return p;}
void* Delete_Fogged_Planet_Callback(void* p,std::uint32_t flags){Finish_Fogged_Planet_Callback(p,(flags&1)!=0);return p;}
void* Delete_Hint_Evaluator(void* p,std::uint32_t flags){Finish_Hint_Evaluator(p,(flags&1)!=0);return p;}
void* Construct_Hint_Evaluator(void* p){
 game::Construct_Perceptual_Evaluator(p);auto* h=static_cast<Native_Hint_Evaluator*>(p);
 *reinterpret_cast<const Table**>(p)=&hint_evaluator;*reinterpret_cast<const Diagnostics_Table**>(h->Base+0x18)=&hint_diagnostics;
 game_stl::Construct_Empty(&h->Name);h->Values={};
 try{h->Values.Construct();}catch(...){Finish_Hint_Evaluator(p,false);throw;}return p;
}
void* Delete_Planet_Force_Evaluator(void* p,std::uint32_t flags){Finish_Planet_Force(p,(flags&1)!=0);return p;}
void* New_Planet_Callback_Evaluator(std::uint32_t kind,std::uintptr_t callback,std::int32_t age,void* owner,std::uint32_t mask,bool force){
 if(kind>2)throw std::invalid_argument("Unknown planet callback evaluator kind");
 const auto native_callback=Resolve_Planet_Callback(callback);const bool fog=kind==0;const auto bytes=fog?0xe0:0xb0;
 auto* p=static_cast<Cached*>(game_stl::Game_New(bytes));
 try{game::Construct_Perceptual_Evaluator(p);}catch(...){game_stl::Game_Delete(p,bytes);throw;}
 *reinterpret_cast<const void**>(p)=fog?static_cast<const void*>(&planet_fogged_callback):static_cast<const void*>(&planet_visible_callback);
 *reinterpret_cast<const Diagnostics_Table**>(p->Base+0x18)=force?(fog?&force_fogged_callback_diagnostics:&force_visible_callback_diagnostics):(fog?&planet_fogged_callback_diagnostics:&planet_visible_callback_diagnostics);
 p->Head=nullptr;p->Count=0;p->Age=age;p->State=0;p->Adjustment=0;p->Callback=reinterpret_cast<void*>(native_callback);
 auto* f=reinterpret_cast<Fogged_Planet_Callback*>(p);
 if(fog){f->Listener=&planet_callback_listener;f->Links=nullptr;f->Revealed=0;f->LastFrame=0;f->Mask=mask;f->Owner=owner;}
 try{auto* h=static_cast<Cache_Node*>(game_stl::Game_New(0x80));h->Left=h->Parent=h->Right=h;h->Color=h->Nil=1;p->Head=h;
  if(fog)leaf::Attach_Signal_If_Present_QP(statics::Signal_Generator(),owner,&f->Listener,14);
 }catch(...){if(fog)Delete_Fogged_Planet_Callback(p,1);else Delete_Cached_Evaluator(p,1);throw;}
 return p;
}
void* New_Galactic_Player_Callback(std::uintptr_t callback,std::int32_t age){
 const auto native=Resolve_Galactic_Player_Callback(callback);
 auto* p=static_cast<Cached*>(game_stl::Game_New(0xb0));
 try{game::Construct_Perceptual_Evaluator(p);}catch(...){game_stl::Game_Delete(p,0xb0);throw;}
 *reinterpret_cast<const void**>(p)=&galactic_player_callback;
 *reinterpret_cast<const Diagnostics_Table**>(p->Base+0x18)=&galactic_player_callback_diagnostics;
 p->Head=nullptr;p->Count=0;p->Age=age;p->State=0;p->Adjustment=0;p->Callback=reinterpret_cast<void*>(native);
 try{auto* h=static_cast<Cache_Node*>(game_stl::Game_New(0x80));h->Left=h->Parent=h->Right=h;h->Color=h->Nil=1;p->Head=h;}catch(...){Delete_Cached_Evaluator(p,1);throw;}
 return p;
}
void* Delete_Cached_Evaluator(void* p,std::uint32_t flags){Finish_Cached(p,(flags&1)!=0);return p;}
// Probe only the exact, native, pure MI -> MI -> WP IsType chain.
// Resolve live maps on every invocation. Do not retain borrowed objects.
// The optional index retains only a copied double and opaque keys.
// Missing entries still populate the original serializable cache via WF.
bool Try_Literal_Type(const Perception_Context* context, const std::int32_t* path,
                      std::int32_t parameter, std::span<const double> args, double& value) {
    using perception_detail::Match;
    if (path[0]!=Perception_Token_Slot(0x140a43c58) ||
        path[1]!=Perception_Token_Slot(0x140a43c74) ||
        path[2]!=Perception_Token_Slot(0x140a43dd0) ||
        parameter!=Perception_Token_Slot(0x140a43c68)) return false;
    void* owner=const_cast<Perception_Context*>(context);
    for (unsigned i=0;i<3;++i) {
        if (i) {
            // PerceptualEvaluatorClass_Evaluate_MI reads the map at +0x40.
            if ((*static_cast<const Table**>(owner))->Evaluate!=leaf::PerceptualEvaluatorClass_Evaluate_MI)
                return false;
            owner=static_cast<unsigned char*>(owner)+0x40;
        }
        owner=reinterpret_cast<void*>(Lookup_Perception_Local(owner,path[i]));
        if (!owner) return false;
    }
    if (*static_cast<const Table**>(owner)!=&cached) return false;
    const auto& evaluator=*static_cast<Cached*>(owner);
    if (evaluator.Age!=-1 || evaluator.Callback!=reinterpret_cast<void*>(Callback_Name)) return false;

    // A nonempty path is private to its immutable program node.
    const auto program=reinterpret_cast<std::uintptr_t>(path);
    const auto id=reinterpret_cast<std::uintptr_t>(owner);
    auto* index=Literal_Index::Current();
    if (index && index->Find(program,id,value)) {
        simulation::Work_Profile::Hit(simulation::Work_Profile::Indexed);
        return true;
    }
    // Literal nodes push stable addresses of uppercased game strings.
    // TO binds operands in reverse and folds repeated keys into a table.
    const auto literal=[&](std::size_t i) -> const game_stl::String& {
        return *std::bit_cast<const game_stl::String*>(args[args.size()-1-i]);
    };
    const auto equal=[&](luascript::LuaVar* stored, std::size_t index) {
        if (!stored || stored->Get_Var_Type()!=luascript::LUAVAR_STRING) return Match::Fallback;
        const auto& a=static_cast<luascript::LuaString*>(stored)->Value;
        const auto& b=literal(index);
        return a.Size==b.Size && !std::memcmp(a.c_str(),b.c_str(),a.Size) ? Match::Exact : Match::Different;
    };
    const auto sum=static_cast<std::uint32_t>(parameter)+
        static_cast<std::uint32_t>(args.size()==1 ? literal(0).Size : args.size());
    const auto* hit=perception_detail::Find_Literal(evaluator.Head,sum,[&](const Cache_Node& record) {
        const auto& map=*reinterpret_cast<const Perception_Evaluator_Map*>(record.Bindings+8);
        if (map.Size!=1 || map.Head->Next->Key!=parameter) return Match::Different;
        auto* entry=reinterpret_cast<luascript::LuaVar*>(map.Head->Next->Value);
        if (args.size()==1) return equal(entry,0);
        if (!entry || entry->Get_Var_Type()!=luascript::LUAVAR_TABLE) return Match::Fallback;
        const auto& items=static_cast<luascript::LuaTable*>(entry)->Value;
        if (items.size()!=args.size()) return Match::Different;
        for (std::size_t i=0;i<args.size();++i) {
            const auto result=equal(items.First[i],i);
            if (result!=Match::Exact) return result;
        }
        return Match::Exact;
    });
    if (!hit) return false;
    // WP treats frame zero as invalid even for permanent entries.
    std::uint32_t frame;
    std::memcpy(&frame,hit->Bindings+0x50,sizeof frame);
    if (!frame) return false;
    std::memcpy(&value,hit->Bindings+0x48,sizeof value);
    if (index) index->Remember(program,id,value);
    return true;
}
void* New_Cached_Evaluator(Cached_Evaluator_Kind kind,std::uintptr_t callback,std::int32_t age){auto* p=static_cast<Cached*>(game_stl::Game_New(0xb0));
 Literal_Index::Retire(p);
 try{game::Construct_Perceptual_Evaluator(p);}catch(...){game_stl::Game_Delete(p,0xb0);throw;}
 *reinterpret_cast<const Table**>(p)=kind==Cached_Evaluator_Kind::Game?&game_cached:kind==Cached_Evaluator_Kind::TacticalGame?&tactical_game_cached:kind==Cached_Evaluator_Kind::Player?&player_cached:kind==Cached_Evaluator_Kind::TacticalPlayer?&tactical_player_cached:kind==Cached_Evaluator_Kind::Ship?&ship_cached:kind==Cached_Evaluator_Kind::TacticalLocation?&tactical_location_cached:kind==Cached_Evaluator_Kind::TacticalUnit?&tactical_unit_cached:kind==Cached_Evaluator_Kind::TacticalObject?&tactical_object_cached:&cached;*reinterpret_cast<const Diagnostics_Table**>(p->Base+0x18)=kind==Cached_Evaluator_Kind::Visible?&visible_diagnostics:kind==Cached_Evaluator_Kind::Type?&cached_type_diagnostics:kind==Cached_Evaluator_Kind::Game?&game_diagnostics:kind==Cached_Evaluator_Kind::TacticalGame?&tactical_game_diagnostics:kind==Cached_Evaluator_Kind::Player?&cached_player_diagnostics:kind==Cached_Evaluator_Kind::TacticalPlayer?&cached_tactical_player_diagnostics:kind==Cached_Evaluator_Kind::Ship?&cached_ship_diagnostics:kind==Cached_Evaluator_Kind::TacticalLocation?&cached_tactical_location_diagnostics:kind==Cached_Evaluator_Kind::TacticalUnit?&cached_tactical_unit_diagnostics:kind==Cached_Evaluator_Kind::TacticalObject?&cached_tactical_object_diagnostics:&cached_planet_diagnostics;
 if(kind==Cached_Evaluator_Kind::GalacticGame)*reinterpret_cast<const Diagnostics_Table**>(p->Base+0x18)=&galactic_game_cached_diagnostics;
 if(kind==Cached_Evaluator_Kind::GameForce)*reinterpret_cast<const Diagnostics_Table**>(p->Base+0x18)=&game_force_cached_diagnostics;
 p->Head=nullptr;p->Count=0;p->Age=age;p->State=0;p->Adjustment=0;
 if(kind==Cached_Evaluator_Kind::TacticalGame)p->Unwritten94=0;
 try{p->Callback=reinterpret_cast<void*>(Native_Callback(callback));auto* h=static_cast<Cache_Node*>(game_stl::Game_New(0x80));h->Left=h->Parent=h->Right=h;h->Color=h->Nil=1;p->Head=h;}catch(...){Delete_Cached_Evaluator(p,1);throw;}return p;
}
bool Publish_New_Child_Evaluator(void* parent,std::uint32_t token,void* child){if(!child)return false;auto release=[](void* p){(*static_cast<Delete**>(p))[0](p,1);};std::unique_ptr<void,decltype(release)> pending(child,release);if(!leaf::Insert_Evaluator_Record_QR(parent,token,child))return false;pending.release();return true;}
void Tidy_Evaluator_Diagnostics_Node(void* p){game_stl::Tidy(&static_cast<Node*>(p)->Text);Delete_Diagnostics_Node(p,0,0x30);}
void* Delete_Evaluator_Diagnostics_Node(void* p,std::uint32_t flags){Tidy_Evaluator_Diagnostics_Node(p);return Delete_Diagnostics_Node(p,flags,0x30);}
void Install_Evaluator_Diagnostics_Node_Table(void* p) noexcept{*static_cast<const Node_Table**>(p)=&node_table;}
bool Publish_New_Evaluator(std::uint32_t token,void* wrapper){
 if(!wrapper)return false;auto release=[](void* p){(*static_cast<Delete**>(p))[0](p,1);};std::unique_ptr<void,decltype(release)> pending(wrapper,release);
 if(!leaf::Insert_Global_Perception_Value_QQ(token,wrapper))return false;pending.release();return true;
}
}
REIMPL_REPLACE(0x14064cb90,engine::ai::Delete_Base_Evaluator);
REIMPL_REPLACE(0x14064f320,engine::ai::Delete_Function_Evaluator);
REIMPL_REPLACE(0x14064cac0,engine::ai::Delete_Evaluator_Diagnostics_Node);
REIMPL_REPLACE(0x14064caa8,engine::ai::Delete_Base_Secondary);
REIMPL_REPLACE(0x14064f308,engine::ai::Delete_Function_Secondary);
REIMPL_REPLACE(0x14064f510,engine::ai::Delete_Type_Evaluator);
REIMPL_REPLACE(0x1406509a0,engine::ai::Delete_Type_Evaluator);
REIMPL_REPLACE(0x14064cb00,engine::ai::Delete_Cached_Evaluator);
REIMPL_REPLACE(0x14064f480,engine::ai::Delete_Cached_Evaluator);
REIMPL_REPLACE(0x140650910,engine::ai::Delete_Cached_Evaluator);
REIMPL_REPLACE(0x14064f468,engine::ai::Delete_Type_Secondary);
REIMPL_REPLACE(0x140650900,engine::ai::Delete_Type_Secondary);
REIMPL_REPLACE(0x14064ca9c,engine::ai::Delete_Cached_Secondary);
REIMPL_REPLACE(0x14064f45c,engine::ai::Delete_Cached_Secondary);
REIMPL_REPLACE(0x1406508f4,engine::ai::Delete_Cached_Secondary);
REIMPL_REPLACE(0x14064d570,engine::ai::Make_Visible_Node);
REIMPL_REPLACE(0x14064fc60,engine::ai::Make_Type_Node);
REIMPL_REPLACE(0x1406510f0,engine::ai::Make_Planet_Node);
REIMPL_REPLACE(0x140651f80,engine::ai::Delete_Script_Evaluator);
REIMPL_REPLACE(0x140651f74,engine::ai::Delete_Script_Secondary);
REIMPL_REPLACE(0x140652390,engine::ai::Script_Owner);
REIMPL_REPLACE(0x1406d1c50,engine::ai::Delete_Location_Evaluator);
REIMPL_REPLACE(0x1406d1c34,engine::ai::Delete_Location_Secondary);
REIMPL_REPLACE(0x1406d1c40,engine::ai::Delete_Location_Listener);
REIMPL_REPLACE(0x14072c678,engine::ai::Delete_Location_Secondary);
REIMPL_REPLACE(0x14072c684,engine::ai::Delete_Location_Listener);
REIMPL_REPLACE(0x1406df370,engine::ai::Delete_Root_Lookup_Evaluator);
REIMPL_REPLACE(0x1406df35c,engine::ai::Delete_Root_Lookup_Secondary);
REIMPL_REPLACE(0x1406df600,engine::ai::Make_Root_Lookup_Node);
REIMPL_REPLACE(0x1406dfaa0,engine::ai::Set_Root_Lookup_Id);
REIMPL_REPLACE(0x1406d8100,engine::ai::Initialize_Game_Object_Evaluator);
REIMPL_REPLACE(0x1407320d0,engine::ai::Construct_Tactical_Unit_Evaluator);
REIMPL_REPLACE(0x1406d1ecc,engine::ai::Delete_Space_Ship_Secondary);
REIMPL_REPLACE(0x1406d1ed8,engine::ai::Delete_Space_Ship_Listener);
REIMPL_REPLACE(0x1406d3320,engine::ai::Delete_Tactical_Object_Evaluator);
REIMPL_REPLACE(0x1406d3300,engine::ai::Delete_Tactical_Object_Secondary);
REIMPL_REPLACE(0x1406d330c,engine::ai::Delete_Tactical_Object_Listener);
REIMPL_REPLACE(0x1406d3400,engine::ai::Delete_Player_Evaluator);
REIMPL_REPLACE(0x1406d33e8,engine::ai::Delete_Tactical_Player_Secondary);
REIMPL_REPLACE(0x1406d33f4,engine::ai::Delete_Tactical_Player_Listener);
