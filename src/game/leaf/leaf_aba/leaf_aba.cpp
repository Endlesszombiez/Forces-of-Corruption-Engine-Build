#include "game/ai/scoring_stat.hpp"
#include <stdexcept>
#include <charconv>
#include "game/ui/campaign_score.hpp"
#include "game/leaf/leaf_iz/leaf_api_iz.hpp"
#include "game/ui/staging_menu.hpp"
#include "game/ui/menu_dialogs.hpp"
#include "game/behaviors/indigenous_registry.hpp"
#include "game/application/development_session.hpp"
#include <cstdio>
#include "game/ai/hint_sets.hpp"
#include "game/modes/galactic_pathfinder.hpp"
#include "game/leaf/leaf_ka/leaf_api_ka.hpp"
#include "game/leaf/leaf_ea/leaf_api_ea.hpp"
#include "game/leaf/leaf_x/leaf_api_x.hpp"
#include "game/modes/movement_coordinator.hpp"
#include "game/foundation/last_formation_order.hpp"
#include "game/leaf/leaf_ad/leaf_api_ad.hpp"
#include "game/leaf/leaf_es/leaf_api_es.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/leaf/leaf_gj/leaf_api_gj.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/foundation/formation_member_count.hpp"
#include "game/players/control_source_query.hpp"
#include "game/lua/script/wrapped_object_value.hpp"
#include "game/leaf/leaf_g/ratio_predicate.hpp"
#include "game/statics/planetary_type.hpp"
#include "game/players/index_lookup.hpp"
#include "game/players/deferred_players.hpp"
#include "game/video/playback.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/players/required_players.hpp"
#include "game/maps/catalog.hpp"
#include "game/ui/game_callbacks.hpp"
#include "game/ability/callbacks.hpp"
#include "game/audio/speech_database.hpp"
#include "game/render/radar_database.hpp"
#include "game/render/surface_fx_database.hpp"
#include "game/render/galactic_camera.hpp"
#include "game/config/game_constants.hpp"
#include "game/application/runtime.hpp"
#include "game/application/demo_state.hpp"
#include "game/ui/targeting_hud.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/simulation/random_state.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/foundation/random_state.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/ui/dialog_storage.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/profile/player_profile.hpp"
#include "game/localization/database.hpp"
#include "game/players/registry_access.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_nr/leaf_api_nr.hpp"
#include "game/leaf/leaf_nv/leaf_api_nv.hpp"
#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
#include "game/leaf/leaf_pi/leaf_api_pi.hpp"
#include "game/leaf/leaf_px/leaf_api_px.hpp"
#include "game/leaf/leaf_qt/leaf_api_qt.hpp"
#include "game/leaf/leaf_wm/leaf_api_wm.hpp"
#include "game/leaf/leaf_wh/leaf_api_wh.hpp"
#include "game/leaf/leaf_wv/leaf_api_wv.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_qm/leaf_api_qm.hpp"
#include "game/leaf/leaf_tl/leaf_api_tl.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_vp/leaf_api_vp.hpp"
#include "game/leaf/leaf_xv/leaf_api_xv.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_oa/leaf_api_oa.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_sk/leaf_api_sk.hpp"
#include "game/leaf/leaf_sp/leaf_api_sp.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_wo/leaf_api_wo.hpp"
#include "game/leaf/leaf_zg/leaf_api_zg.hpp"
#include <cmath>
#include "game/leaf/leaf_bl/leaf_api_bl.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_wp/leaf_api_wp.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include <intrin.h>
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_pl/fleet_tolls.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_aaa/leaf_api_aaa.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_tt/leaf_api_tt.hpp"
#include "game/leaf/leaf_ti/leaf_api_ti.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_yo/leaf_api_yo.hpp"
#include "game/leaf/leaf_yr/leaf_api_yr.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/foundation/random_hash.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_aba/leaf_api_aba.hpp"
#include "game/leaf/leaf_aau/leaf_api_aau.hpp"
#include "game/leaf/leaf_aan/leaf_api_aan.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aag/leaf_api_aag.hpp"
#include "game/leaf/leaf_aao/leaf_api_aao.hpp"
#include "game/leaf/leaf_cc/leaf_api_cc.hpp"
#include "game/leaf/leaf_pk/leaf_api_pk.hpp"
#include "game/leaf/leaf_pq/leaf_api_pq.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_aat/leaf_api_aat.hpp"
#include "game/leaf/leaf_md/leaf_api_md.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_ne/leaf_api_ne.hpp"
#include "game/leaf/leaf_o/leaf_api_o.hpp"
#include "game/leaf/leaf_zh/leaf_api_zh.hpp"
#include "game/leaf/leaf_cl/leaf_api_cl.hpp"
#include "game/leaf/leaf_aaj/leaf_api_aaj.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_aas/leaf_api_aas.hpp"
#include "game/leaf/leaf_aab/leaf_api_aab.hpp"
#include "game/leaf/leaf_aah/leaf_api_aah.hpp"
#include "game/leaf/leaf_aai/leaf_api_aai.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_ws/leaf_api_ws.hpp"
#include "game/leaf/leaf_zj/leaf_api_zj.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_zt/leaf_api_zt.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_aap/leaf_api_aap.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_rb/leaf_api_rb.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_wq/leaf_api_wq.hpp"
#include "game/leaf/leaf_zb/leaf_api_zb.hpp"
#include "game/leaf/leaf_zp/leaf_api_zp.hpp"
#include "game/leaf/leaf_aam/leaf_api_aam.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include <windows.h>
#include <cstddef>
#include <cstring>
namespace {
// Pointer hops in 14028c4c0; original class names unknown.
struct Linked_Objects_ABA { std::uint8_t Pad[0x18]; void* Objects; };
struct Link_Owner_ABA { std::uint8_t Pad[0x38]; Linked_Objects_ABA* Link; };
static_assert(offsetof(Linked_Objects_ABA,Objects)==0x18);
static_assert(offsetof(Link_Owner_ABA,Link)==0x38);
// StoryEvent tech-level specialization: event kind and previous/required levels.
struct Tech_Event_ABA { std::uint8_t Pad[0x38]; std::int32_t Kind; std::uint8_t Pad3c[0x324]; std::int32_t Previous,Required; };
static_assert(offsetof(Tech_Event_ABA,Kind)==0x38);
static_assert(offsetof(Tech_Event_ABA,Previous)==0x360);
static_assert(offsetof(Tech_Event_ABA,Required)==0x364);
struct Type_ABA { std::uint8_t Pad[0xf8]; game_stl::String Name; };
struct Object_ABA { std::uint8_t Pad[0x298]; Type_ABA* Type; };
struct Type_Event_ABA { std::uint8_t Pad[0x360]; game_stl::Vector<game_stl::String> Types; void* Context; };
static_assert(offsetof(Type_ABA,Name)==0xf8);
static_assert(offsetof(Object_ABA,Type)==0x298);
static_assert(offsetof(Type_Event_ABA,Types)==0x360);
static_assert(offsetof(Type_Event_ABA,Context)==0x378);
}
namespace leaf {
void Refresh_Linked_Objects_ABA(void* self) {
    auto* link=static_cast<Link_Owner_ABA*>(self)->Link;
    if(link) Refresh_Objects_In_Dependency_Order_AAU(link->Objects);
}
REIMPL_REPLACE(0x14028c4c0,leaf::Refresh_Linked_Objects_ABA);
void Check_Story_Tech_Level_ABA(void* self,const std::int32_t* level) {
    if(!level) return;
    auto* event=static_cast<Tech_Event_ABA*>(self);
    const auto current=*level;
    const char* message;
    if(current<event->Required) {
        if(event->Required!=-1) return;
        if(event->Previous==-1) {event->Previous=current;return;}
        if(event->Previous==current) return;
        message=event->Kind==9?"STORY next ERA %d reached\r\n":"STORY next TECH LEVEL %d reached\r\n";
    } else message=event->Kind==9?"STORY ERA %d reached\r\n":"STORY TECH LEVEL %d reached\r\n";
    Story_Log_Printf_NL(message,current);
    Trigger_Story_Event_AAN(self,nullptr,0);
}
REIMPL_REPLACE(0x140454030,leaf::Check_Story_Tech_Level_ABA);
void Check_Story_Type_And_Context_ABA(void* self,void* object,void* context) {
    if(!object) return;
    auto* event=static_cast<Type_Event_ABA*>(self);
    auto* first=event->Types.First;
    const auto count=event->Types.size();
    if(!count) return;
    auto* type=static_cast<Object_ABA*>(object)->Type;
    const auto capacity=type->Name.Capacity;
    for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<count;++i) {
        const auto& name=first[i];
        const char* target=capacity>=16?type->Name.Pointer:type->Name.Buffer;
        const char* source=name.Capacity>=16?name.Pointer:name.Buffer;
        if(name.Size==type->Name.Size && std::memcmp(source,target,name.Size)==0 && context==event->Context) {
            Trigger_Story_Event_AAN(self,nullptr,0);return;
        }
    }
}
REIMPL_REPLACE(0x1404540b0,leaf::Check_Story_Type_And_Context_ABA);
}

namespace {
// StoryEventClass common fields and specialized payloads, from assigned bodies.
struct Story_Owner_ABA { std::uint8_t Pad[0x630]; void* Objectives; void* Player; };
struct Story_Base_ABA {
    std::uint8_t Pad[0x18]; game_stl::String Name;
    std::uint8_t Pad38[0x17]; std::uint8_t Disabled;
    std::uint8_t Pad50[0x1d8]; Story_Owner_ABA* Owner;
    std::uint8_t Pad230[0x130];
};
static_assert(offsetof(Story_Base_ABA,Name)==0x18);
static_assert(offsetof(Story_Base_ABA,Disabled)==0x4f);
static_assert(offsetof(Story_Base_ABA,Owner)==0x228);
static_assert(sizeof(Story_Base_ABA)==0x360);
static_assert(offsetof(Story_Owner_ABA,Objectives)==0x630);
static_assert(offsetof(Story_Owner_ABA,Player)==0x638);
struct Timeout_ABA { Story_Base_ABA Base; float Last,Elapsed,Limit; std::uint8_t Started; std::uint8_t Pad[3]; game_stl::String Objective; };
static_assert(offsetof(Timeout_ABA,Last)==0x360);
static_assert(offsetof(Timeout_ABA,Elapsed)==0x364);
static_assert(offsetof(Timeout_ABA,Limit)==0x368);
static_assert(offsetof(Timeout_ABA,Started)==0x36c);
static_assert(offsetof(Timeout_ABA,Objective)==0x370);
struct Planet_Event_ABA { Story_Base_ABA Base; game_stl::Vector<game_stl::String> Types; std::uint8_t Pad378[0x30]; std::uint32_t Mode; std::uint8_t Allow; };
static_assert(offsetof(Planet_Event_ABA,Types)==0x360);
static_assert(offsetof(Planet_Event_ABA,Mode)==0x3a8);
static_assert(offsetof(Planet_Event_ABA,Allow)==0x3ac);
struct Script_Event_ABA { Story_Base_ABA Base; game_stl::Vector<game_stl::String> Types; game_stl::String Script; };
static_assert(offsetof(Script_Event_ABA,Types)==0x360);
static_assert(offsetof(Script_Event_ABA,Script)==0x378);
struct Victory_Event_ABA { Story_Base_ABA Base; void* Player; };
static_assert(offsetof(Victory_Event_ABA,Player)==0x360);
struct Matrix_ABA { float M[3][4]; };
struct Rendered_Object_ABA { std::uint8_t Pad[0x2a0]; void* Render; };
static_assert(offsetof(Rendered_Object_ABA,Render)==0x2a0);
const char* Text_ABA(const game_stl::String& s) {return s.Capacity>=16?s.Pointer:s.Buffer;}
bool Equal_ABA(const game_stl::String& a,const game_stl::String& b) {return a.Size==b.Size && std::memcmp(Text_ABA(a),Text_ABA(b),a.Size)==0;}
}
namespace leaf {
void Check_Story_Objective_Timeout_ABA(void* self,const float* time,const std::uint8_t* paused) {
    if(!time || !paused) return;
    auto* e=static_cast<Timeout_ABA*>(self);
    const auto pause=*paused;
    const float current=*time;
    if(!e->Started) {e->Last=current;e->Started=1;return;}
    if(e->Last>current) {
        Story_Log_Printf_NL("STORY_OBJECTIVE_TIMEOUT %s, LastTime %f > elapsed time %f\r\n",Text_ABA(e->Base.Name),static_cast<double>(e->Last),static_cast<double>(current));
        e->Last=current;return;
    }
    if(!pause) e->Elapsed=(current-e->Last)+e->Elapsed;
    e->Last=current;
    if(e->Elapsed>=e->Limit) {
        if(leaf::Objective_State_GJ(e->Base.Owner->Objectives,&e->Objective)==0) {
            Story_Log_Printf_NL("STORY_OBJECTIVE_TIMEOUT %s triggered at %f\r\n",Text_ABA(e->Base.Name),static_cast<double>(current));
            Trigger_Story_Event_AAN(self,nullptr,0);
        } else e->Base.Disabled=1;
    }
}
REIMPL_REPLACE(0x140455340,leaf::Check_Story_Objective_Timeout_ABA);
void Check_Story_Planet_ABA(void* self,void* planet,void* object) {
    if(!planet) return;
    auto* e=static_cast<Planet_Event_ABA*>(self);
    if(e->Types.First==e->Types.Last) {
        Story_Log_Printf_NL("STORY EVENT - No planet specified in script.  Assuming any planet will trigger event\r\n");
        if(e->Allow || !object || !static_cast<std::uint8_t>(Get_Object_Gate(object))) Trigger_Story_Event_AAN(self,planet,0);
        return;
    }
    for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<e->Types.size();++i) {
        if(Equal_ABA(e->Types.First[i],static_cast<Object_ABA*>(planet)->Type->Name) &&
           (!object || Faction_Selection_Mode_Matches_CC(self,object,e->Mode)) &&
           static_cast<std::uint8_t>(Selection_Contains_Required_Types_PK(self,object)) &&
           static_cast<std::uint8_t>(Matches_Contained_Type_Name_PQ(self,planet))) Trigger_Story_Event_AAN(self,planet,0);
    }
}
REIMPL_REPLACE(0x140454a90,leaf::Check_Story_Planet_ABA);
void Check_Story_And_Load_Script_ABA(void* self,void* script,void* object) {
    if(!script) return;
    auto* e=static_cast<Script_Event_ABA*>(self);
    if(!object || e->Types.size()==0) {
        Trigger_Story_Event_AAN(self,nullptr,0);
        if(e->Script.Size) Load_Story_XML_AAG(script,&e->Script,e->Base.Owner->Player);
        return;
    }
    for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<e->Types.size();++i) {
        if(Equal_ABA(e->Types.First[i],static_cast<Object_ABA*>(object)->Type->Name)) {
            Trigger_Story_Event_AAN(self,object,0);
            if(e->Script.Size) Load_Story_XML_AAG(script,&e->Script,e->Base.Owner->Player);
        }
    }
}
REIMPL_REPLACE(0x140455710,leaf::Check_Story_And_Load_Script_ABA);
void Check_Story_Victory_ABA(void* self,void* player,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
    auto* e=static_cast<Victory_Event_ABA*>(self);
    if(!e->Player) {
        // Tail logging forwards unchanged integer positions (rule 9).
        Story_Log_Printf_NL("ERROR! STORY_VICTORY - Can't trigger event, we couldn't find the player at startup.\015\012",player,pass_r8,pass_r9);
    } else if(e->Player==player) Trigger_Story_Event_AAN(self,nullptr,0);
}
REIMPL_REPLACE(0x140455a20,leaf::Check_Story_Victory_ABA);
void Focus_And_Select_Campaign_Object_ABA(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
    if(!self) return;
    void* render=static_cast<Rendered_Object_ABA*>(self)->Render;
    // signature from call site 1402b04c7: RCX render, untouched incoming RDX/R8/R9.
    using Get=const Matrix_ABA*(*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t);
    const auto* matrix=(*static_cast<Get**>(render))[7](render,pass_rdx,pass_r8,pass_r9);
    float position[3]={matrix->M[0][3],matrix->M[1][3],matrix->M[2][3]};
    Set_Camera_Ray_Target_TB(engine::tutorial::Field<void>(0x0),position);
    Select_Campaign_Planet_AAO(engine::ui::Command_Bar_At<void,0x140b27f60>(),self,0);
}
REIMPL_REPLACE(0x1402b04b0,leaf::Focus_And_Select_Campaign_Object_ABA);
}

namespace {
struct Game_ABA {std::uint8_t Pad[0x18]; void* Registry;};
static_assert(offsetof(Game_ABA,Registry)==0x18);
void* Registry_ABA() {return (*engine::modes::Manager_Field<Game_ABA*,0x38>())->Registry;}
struct List_Node_ABA {std::uint8_t Pad[8]; List_Node_ABA* Next; std::uint8_t Pad10[8]; void* ObjectMember;};
struct List_Entry_ABA {std::uint8_t Pad[8]; List_Node_ABA Sentinel;};
static_assert(offsetof(List_Node_ABA,Next)==8);
static_assert(offsetof(List_Node_ABA,ObjectMember)==0x18);
static_assert(offsetof(List_Entry_ABA,Sentinel)==8);
struct Hyperspace_Event_ABA {std::uint8_t Pad[0x24]; std::uint32_t Owner; std::uint8_t Pad28[0x20]; std::uint32_t Destination; std::uint32_t Objects[127]; std::int32_t Count;};
static_assert(offsetof(Hyperspace_Event_ABA,Owner)==0x24);
static_assert(offsetof(Hyperspace_Event_ABA,Destination)==0x48);
static_assert(offsetof(Hyperspace_Event_ABA,Objects)==0x4c);
static_assert(offsetof(Hyperspace_Event_ABA,Count)==0x248);
struct Fleet_Object_ABA {std::uint8_t Pad[0x2b0]; void* Container; std::uint8_t Pad2b8[0x7e]; std::int8_t FleetBehavior;};
static_assert(offsetof(Fleet_Object_ABA,Container)==0x2b0);
static_assert(offsetof(Fleet_Object_ABA,FleetBehavior)==0x336);
struct Availability_Event_ABA {Story_Base_ABA Base; void* Player; std::int32_t Mode; std::uint8_t Pad[4]; Type_ABA* Type;};
static_assert(offsetof(Availability_Event_ABA,Player)==0x360);
static_assert(offsetof(Availability_Event_ABA,Mode)==0x368);
static_assert(offsetof(Availability_Event_ABA,Type)==0x370);
struct Flagged_Object_ABA {std::uint8_t Pad[0x298]; Type_ABA* Type; std::uint8_t Pad2a0[0x100]; std::uint8_t Flags;};
static_assert(offsetof(Flagged_Object_ABA,Type)==0x298);
static_assert(offsetof(Flagged_Object_ABA,Flags)==0x3a0);
struct Player_Id_ABA {std::uint8_t Pad[0x4c]; std::int32_t Id;};
static_assert(offsetof(Player_Id_ABA,Id)==0x4c);
struct Object_List_ABA {std::uint8_t Pad[8]; Flagged_Object_ABA** Objects; std::int32_t Count;};
static_assert(offsetof(Object_List_ABA,Objects)==8);
static_assert(offsetof(Object_List_ABA,Count)==0x10);
struct Unfogged_Event_ABA {Story_Base_ABA Base; float Position[3]; std::uint8_t Pad36c[4]; game_stl::String Type;};
static_assert(offsetof(Unfogged_Event_ABA,Position)==0x360);
static_assert(offsetof(Unfogged_Event_ABA,Type)==0x370);
}
namespace leaf {
void Start_Event_Hyperspace_ABA(void* self) {
    auto* e=static_cast<Hyperspace_Event_ABA*>(self);
    const auto apply=[&](void* p) {
        auto* o=static_cast<Fleet_Object_ABA*>(p);
        if(o->FleetBehavior==-1 || o->Container) Start_Hyperspace_AAU(p,e->Destination,0);
    };
    if(e->Count==0) {
        auto* entry=reinterpret_cast<List_Entry_ABA*>(leaf_c::Entry72_At(static_cast<leaf_c::Entry72Owner*>(Registry_ABA()),static_cast<std::int32_t>(e->Owner)));
        auto* sentinel=&entry->Sentinel;
        for(auto* node=sentinel->Next;node!=sentinel;node=node->Next) {
            auto* member=static_cast<std::uint8_t*>(node->ObjectMember);
            apply(member?member-0x18:nullptr);
        }
    } else for(std::int32_t i=0;i<e->Count;++i) {
        void* object=collision::Find_Object_By_Id(Registry_ABA(),e->Objects[i]);
        if(object) apply(object);
    }
}
REIMPL_REPLACE(0x1403af090,leaf::Start_Event_Hyperspace_ABA);
void Check_Story_Object_Availability_ABA(void* self) {
    auto* e=static_cast<Availability_Event_ABA*>(self);
    if(!e->Player) return;
    bool trigger=false;
    switch(e->Mode) {
    case 1: trigger=All_Planetary_Objects_Unavailable_QK(self,e->Player,1);break;
    case 2: trigger=All_Planetary_Objects_Unavailable_QK(self,e->Player,0);break;
    case 3: {
        float point[3]={0,0,0};
        auto* list=static_cast<Object_List_ABA*>(Filter_Objects_KX(Registry_ABA(),0x62,static_cast<Player_Id_ABA*>(e->Player)->Id,-1,point,0.0f,0x7fffffff,-1));
        if(list->Count==1) trigger=(list->Objects[0]->Flags&0x42)!=0;
        else trigger=list->Count==0;
        break;
    }
    case 4: {
        const auto count=behaviors::Indigenous_Spawners().Objects.ActiveCount;
        auto** objects=reinterpret_cast<Flagged_Object_ABA**>(behaviors::Indigenous_Spawners().Objects.Vector);
        for(std::int32_t i=0;i<count;++i) if(objects[i] && !(objects[i]->Flags&0x42)) {
            if(!e->Type || objects[i]->Type==e->Type) return;
        }
        trigger=true;break;
    }
    default:return;
    }
    if(trigger) Trigger_Story_Event_AAN(self,nullptr,0);
}
REIMPL_REPLACE(0x140453ce0,leaf::Check_Story_Object_Availability_ABA);
void Check_Story_Unfogged_ABA(void* self) {
    auto* e=static_cast<Unfogged_Event_ABA*>(self);
    void* game=*engine::modes::Manager_Field<void*,0x38>();
    const auto player=[&]() {return static_cast<Player_Id_ABA*>(e->Base.Owner->Player)->Id;};
    if(static_cast<Tech_Event_ABA*>(self)->Kind==0x20) {
        if(!leaf::GameModeClass_Grid_Point_OJ(game,player(),e->Position,0)) {
            Story_Log_Printf_NL("STORY EVENT - Position (%f,%f,%f) unfogged\r\n",static_cast<double>(e->Position[0]),static_cast<double>(e->Position[1]),static_cast<double>(e->Position[2]));
            Trigger_Story_Event_AAN(self,nullptr,0);
        }
    } else {
        void* type=leaf::Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),Text_ABA(e->Type));
        if(!type) return;
        auto* list=static_cast<Object_List_ABA*>(leaf::Collect_Objects_Of_Type_BQ(Registry_ABA(),type,nullptr));
        for(std::int32_t i=0;i<list->Count;++i) {
            if(!leaf::Check_Mode_Grid_Points_PC(game,player(),list->Objects[i],0)) {
                Story_Log_Printf_NL("STORY EVENT - Object %s unfogged\r\n",Text_ABA(e->Type));
                Trigger_Story_Event_AAN(self,nullptr,0);
            }
        }
    }
}
REIMPL_REPLACE(0x140454d00,leaf::Check_Story_Unfogged_ABA);
}

namespace {
struct Ability_State_ABA {std::uint8_t Pad[0x108]; float Current,Previous; std::uint8_t Active; std::uint8_t Pad111[0x147]; std::int32_t Attachment;};
static_assert(offsetof(Ability_State_ABA,Current)==0x108);
static_assert(offsetof(Ability_State_ABA,Previous)==0x10c);
static_assert(offsetof(Ability_State_ABA,Active)==0x110);
static_assert(offsetof(Ability_State_ABA,Attachment)==0x258);
struct Ability_Object_ABA {void** VTable; std::uint8_t Pad8[0x70]; float Position[3]; std::uint8_t Pad84[0x7c]; Ability_State_ABA* Ability;};
static_assert(offsetof(Ability_Object_ABA,Position)==0x78);
static_assert(offsetof(Ability_Object_ABA,Ability)==0x100);
struct Attachment_Type_ABA {std::uint8_t Pad[0x20]; std::int32_t Id; std::uint8_t Pad24[0x29]; std::uint8_t Limited;};
static_assert(offsetof(Attachment_Type_ABA,Id)==0x20);
static_assert(offsetof(Attachment_Type_ABA,Limited)==0x4d);
struct Attachment_ABA {std::uint8_t Pad[0x20]; Attachment_Type_ABA* Type; float Remaining;};
static_assert(offsetof(Attachment_ABA,Type)==0x20);
static_assert(offsetof(Attachment_ABA,Remaining)==0x28);
struct Ability_Target_ABA {std::uint8_t Pad[0x10]; void* Object; std::uint8_t Pad18[8]; Attachment_Type_ABA* Type;};
struct Ability_Config_ABA {std::uint8_t Pad[8]; Ability_Target_ABA* Target; std::uint8_t Pad10; std::uint8_t IgnoreDistance;};
static_assert(offsetof(Ability_Target_ABA,Object)==0x10);
static_assert(offsetof(Ability_Target_ABA,Type)==0x20);
static_assert(offsetof(Ability_Config_ABA,Target)==8);
static_assert(offsetof(Ability_Config_ABA,IgnoreDistance)==0x11);
struct Ability_Effect_ABA {void** VTable; std::uint8_t Pad[0x168]; Ability_Config_ABA* Config; float Minimum,Maximum; std::uint8_t Pad180[4]; float Radius,Duration;};
static_assert(offsetof(Ability_Effect_ABA,Config)==0x170);
static_assert(offsetof(Ability_Effect_ABA,Minimum)==0x178);
static_assert(offsetof(Ability_Effect_ABA,Maximum)==0x17c);
static_assert(offsetof(Ability_Effect_ABA,Radius)==0x184);
static_assert(offsetof(Ability_Effect_ABA,Duration)==0x188);
struct Dynamic_List_ABA {void* VTable; void* Data; std::uint32_t Count,Capacity;};
static_assert(offsetof(Dynamic_List_ABA,Data)==8);
static_assert(offsetof(Dynamic_List_ABA,Count)==0x10);
static_assert(offsetof(Dynamic_List_ABA,Capacity)==0x14);
void Free_Dynamic_List_ABA(const Dynamic_List_ABA& list) {
    if(!list.Data) return;
    if(list.Capacity&0x80000000) {
        auto heap=(*reimpl::at<HANDLE(WINAPI*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
        (*reimpl::at<BOOL(WINAPI*)(HANDLE,DWORD,LPVOID)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,list.Data);
    } else reimpl::original<void(*)(void*,std::uint64_t)>(0x140769c94)(list.Data,0);
}
struct Mode_Resources_ABA {std::uint8_t Pad[0x320]; void* First; void* Second; void* Third; void* Fourth;};
static_assert(offsetof(Mode_Resources_ABA,First)==0x320);
static_assert(offsetof(Mode_Resources_ABA,Second)==0x328);
static_assert(offsetof(Mode_Resources_ABA,Third)==0x330);
static_assert(offsetof(Mode_Resources_ABA,Fourth)==0x338);
struct Record64_ABA {std::uint8_t Data[0x40];};
}
namespace leaf {
bool Activate_Energy_Weapon_ABA(void* self,void* source,void* target) {
    auto* e=static_cast<Ability_Effect_ABA*>(self);
    // signature from call site 1406f9aeb: RCX/RDX/R8 are incoming arguments.
    using Ready=bool(*)(void*,void*,void*);
    if(!reinterpret_cast<Ready>(e->VTable[5])(self,source,target)) return false;
    auto* object=static_cast<Ability_Object_ABA*>(source);
    if(!object->Ability || !Scan_Records_From_Index_Entry(source,0x1f)) return false;
    if(!Check_Target_With_Script_Override(self,source,target,nullptr) || Check_Target_Exclusion_With_Script_Override(self,source,target,nullptr)) return false;
    Apply_Named_Object_Effect(self,source,target,0,0);
    float position[3]={0,0,0};
    Perform_Ability_ZH(source,0x1f,1,position,-1,0x3fffff);
    auto* state=object->Ability;
    if(!state) return true;
    Attachment_ABA* attachment=nullptr;
    auto* selected=e->Config->Target;
    bool usePreferred=true;
    if(selected && selected->Object==target) {
        state->Attachment=selected->Type->Id;
        attachment=static_cast<Attachment_ABA*>(Find_Listed_Entry_By_Id(target,selected->Type->Id));
        if(attachment && (!attachment->Type || attachment->Type->Limited!=1 || !(0.0f>=attachment->Remaining))) usePreferred=false;
    }
    if(usePreferred) {
        attachment=static_cast<Attachment_ABA*>(Find_Preferred_Attachment_NE(target,source));
        state->Attachment=attachment?attachment->Type->Id:0;
    }
    Update_Energy_Weapon_Line_AAU(self,source,target,attachment);
    // signature from call site 1406f9c3f: RCX source, EDX interface 0x46.
    using Get=void*(*)(void*,std::int32_t);
    void* interface=reinterpret_cast<Get>(object->VTable[2])(source,0x46);
    if(interface) reimpl::original<void(*)(void*,std::int32_t)>(0x14042fde0)(interface,0x1f);
    return true;
}
REIMPL_REPLACE(0x1406f9ad0,leaf::Activate_Energy_Weapon_ABA);
bool Activate_Area_Disable_ABA(void* self,void* source,void* target) {
    auto* e=static_cast<Ability_Effect_ABA*>(self);
    // signature from call site 140711c7b: incoming RCX/RDX/R8, AL tested.
    using Ready=bool(*)(void*,void*,void*);
    if(!reinterpret_cast<Ready>(e->VTable[5])(self,source,target)) return false;
    auto* object=static_cast<Ability_Object_ABA*>(source);
    auto* state=object->Ability;
    if(!state) return false;
    if(!e->Config->IgnoreDistance && target) {
        if(state->Active==1) return true;
        auto* other=static_cast<Ability_Object_ABA*>(target);
        const float y=object->Position[1]-other->Position[1];
        const float x=object->Position[0]-other->Position[0];
        const float z=object->Position[2]-other->Position[2];
        const float distance=(x*x+y*y)+z*z;
        if(e->Minimum*e->Minimum>distance || distance>e->Maximum*e->Maximum) return false;
        Dynamic_List_ABA list{reimpl::at<void>(0x140800488),nullptr,0,0x80000000};
        const bool collected=Collect_Unlisted_Second_MD(self,source,e->Radius,&list);
        Free_Dynamic_List_ABA(list);
        if(!collected) return false;
    }
    bool scaled=false;
    float radius=e->Radius;
    if(e->Duration>0.0f) {
        // signature from call site 140711dfc: only RCX defined; EAX consumed.
        using Frames=std::int32_t(*)(void*);
        const auto frames=reinterpret_cast<Frames>(e->VTable[3])(self);
        const float current=((static_cast<float>(frames)/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()))/e->Duration)*e->Radius;
        if(e->Radius>=current) {scaled=true;radius=current;}
    }
    if(!static_cast<std::uint8_t>(Disable_And_Record_Targets_AAT(self,source,radius))) return false;
    if(scaled) {state->Current=radius;state->Previous=radius;state->Active=1;}
    Set_Object_Animation_CL(source,0x1f,0xffff,1.0f);
    Apply_Effect_To_Two_Objects_CG(self,source,target);
    Set_Interface_46_Value(static_cast<GameObjectClass*>(source),0x31);
    return true;
}
REIMPL_REPLACE(0x140711c50,leaf::Activate_Area_Disable_ABA);
void Clear_Mode_Resources_ABA(void* self) {
    ModeClass_Clear_Resources_AAU(self);
    auto* e=static_cast<Mode_Resources_ABA*>(self);
    const auto release=[](void*& p) {
        if(p) {
            // signature from call sites 1404b3378/3391/33aa/33c3: RCX only; return ignored.
            using Release=void(*)(void*);
            (*static_cast<Release**>(p))[1](p);p=nullptr;
        }
    };
    release(e->First);release(e->Second);release(e->Third);release(e->Fourth);
    Set_Command_UI_Mode_AAJ(engine::ui::Command_Bar_At<void,0x140b27f60>(),0);
    void* singleton=engine::modes::Get_Galactic_Pathfinder();
    engine::modes::Clear_Galactic_Pathfinder(singleton);
    auto* names=static_cast<game_stl::Vector<game_stl::String>*>(engine::ai::Player_Hint_Names_Vector());
    auto* end=names->Last;
    for(auto* name=names->First;name!=end;++name) game_stl::Tidy(name);
    names->Last=names->First;
    auto* records=static_cast<game_stl::Vector<Record64_ABA>*>(engine::ai::Player_Hint_Maps_Vector());
    auto* last=records->Last;
    for(auto* record=records->First;record!=last;++record) Destroy_Nested_Name_Map_KS(record);
    records->Last=records->First;
}
REIMPL_REPLACE(0x1404b3350,leaf::Clear_Mode_Resources_ABA);
}

namespace {
struct Listener_ABA {std::uint8_t Pad[0x10]; void* Owner;};
static_assert(offsetof(Listener_ABA,Owner)==0x10);
struct Impact_Definition_ABA {
    std::uint8_t Pad[0x6c]; std::uint8_t Stun,Repair,Distract,Capture;
    std::uint8_t Pad70; std::uint8_t Invulnerable;
    std::uint8_t Pad72[0x39]; std::uint8_t Ion;
    std::uint8_t Padac[0x3d0]; float Damage,Radius;
    std::uint8_t Pad484[0x54]; float IonDuration;
    std::uint8_t Pad4dc[0xdd4]; void* Sound;
    std::uint8_t Pad12b8[0x798]; void* DamageEffect;
    std::uint8_t Pad1a58[0x30]; std::int32_t Particle;
    std::uint8_t Pad1a8c[0x9a4]; std::int32_t RadiusModifier;
};
static_assert(offsetof(Impact_Definition_ABA,Stun)==0x6c);
static_assert(offsetof(Impact_Definition_ABA,Repair)==0x6d);
static_assert(offsetof(Impact_Definition_ABA,Distract)==0x6e);
static_assert(offsetof(Impact_Definition_ABA,Capture)==0x6f);
static_assert(offsetof(Impact_Definition_ABA,Invulnerable)==0x71);
static_assert(offsetof(Impact_Definition_ABA,Ion)==0xab);
static_assert(offsetof(Impact_Definition_ABA,Damage)==0x47c);
static_assert(offsetof(Impact_Definition_ABA,Radius)==0x480);
static_assert(offsetof(Impact_Definition_ABA,IonDuration)==0x4d8);
static_assert(offsetof(Impact_Definition_ABA,Sound)==0x12b0);
static_assert(offsetof(Impact_Definition_ABA,DamageEffect)==0x1a50);
static_assert(offsetof(Impact_Definition_ABA,Particle)==0x1a88);
static_assert(offsetof(Impact_Definition_ABA,RadiusModifier)==0x2430);
struct Detail_ABA {std::uint8_t Pad[0x14]; float Effects; std::uint8_t Tail[0x1c];};
static_assert(offsetof(Detail_ABA,Effects)==0x14);
static_assert(sizeof(Detail_ABA)==0x34);
struct Impact_ABA {std::uint8_t Pad[8]; std::uint32_t Id; std::uint8_t Padc[0xc]; float Position[3];};
static_assert(offsetof(Impact_ABA,Id)==8);
static_assert(offsetof(Impact_ABA,Position)==0x18);
struct Damage_Effect_ABA {std::uint8_t Pad[0x3b]; std::uint8_t Enabled;};
static_assert(offsetof(Damage_Effect_ABA,Enabled)==0x3b);
}
namespace leaf {
void Receive_Shield_Signal_ABA(void* self,void* generator,std::int32_t signal,void* data) {
    if(signal!=0x28) {
        // BehaviorClass::Receive_Signal exact four-register signature; no fifth argument is read.
        reimpl::original<void(*)(void*,void*,std::int32_t,void*)>(0x1404c30c0)(self,generator,signal,data);return;
    }
    auto* sender=generator?static_cast<std::uint8_t*>(generator)-0x38:nullptr;
    if(!sender) return;
    auto* base=static_cast<std::uint8_t*>(self)-0x18;
    Clear_Object_Effects_AAS(base,sender,static_cast<Listener_ABA*>(self)->Owner);
    Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),generator,base?self:nullptr,0x28);
}
REIMPL_REPLACE(0x1405026e0,leaf::Receive_Shield_Signal_ABA);
void Apply_Projectile_Impact_ABA(void* self,void* object,void* impact) {
    auto* type=reinterpret_cast<Impact_Definition_ABA*>(static_cast<Object_ABA*>(object)->Type);
    auto* hit=static_cast<Impact_ABA*>(impact);
    Detail_ABA detail;
    const float effects=static_cast<Detail_ABA*>(Get_Current_Graphics_Detail_VR(&detail))->Effects;
    auto* damageEffect=static_cast<Damage_Effect_ABA*>(type->DamageEffect);
    if(effects>0.6f || (damageEffect && !damageEffect->Enabled)) Create_Damage_Effect_ZJ(self,damageEffect,object,hit->Position);
    Matrix_ABA transform={{{1.0f,0.0f,0.0f,hit->Position[0]+0.0f},{0.0f,1.0f,0.0f,hit->Position[1]+0.0f},{0.0f,0.0f,1.0f,hit->Position[2]+0.1f}}};
    if(type->Particle!=-1 && effects>0.6f) engine::graphics::Emit_Surface_FX(engine::graphics::Surface_FX_Database(),type->Particle,&transform,hit->Id);
    if(type->Sound) Forward_To_1402d5440(audio::Primary_Sound_Manager_Field<void,0x0>(),type->Sound,hit->Position,object,0.0f,0);
    if(type->Damage>0.0f && type->Radius>0.0f) Apply_Area_Damage_ZJ(self,object,hit->Position,nullptr,nullptr);
    if(type->Stun==1) Apply_Radius_Behavior_Disable_AAT(self,type);
    if(type->Distract==1) Distract_Nearby_Objects_AAH(self,type);
    if(type->Repair==1) Repair_Nearby_Allies_AAI(self,type);
    if(type->Capture==1) Capture_Nearby_Units_AAS(self,type);
    if(type->Invulnerable==1) Apply_Invulnerability_WS(self,type);
    if(type->Ion==1 && type->IonDuration>0.0f) Apply_Radial_Ion_Stun_AAB(self,type);
    if(type->RadiusModifier) Apply_Radius_Modifier_AAG(self,type);
}
REIMPL_REPLACE(0x1404cb070,leaf::Apply_Projectile_Impact_ABA);
}

namespace {
struct Task_ABA {std::uint8_t Pad[0x78]; game_stl::Vector<void*> Units; std::uint8_t Pad90[0x58]; void* Definition; void* Context; std::uint8_t Padf8[0x28]; void* Fleet;};
static_assert(offsetof(Task_ABA,Units)==0x78);
static_assert(offsetof(Task_ABA,Definition)==0xe8);
static_assert(offsetof(Task_ABA,Context)==0xf0);
static_assert(offsetof(Task_ABA,Fleet)==0x120);
struct Task_Definition_ABA {std::uint8_t Pad[0x28]; game_stl::String Name;};
static_assert(offsetof(Task_Definition_ABA,Name)==0x28);
struct Task_Object_ABA {std::uint8_t Pad[0x50]; std::uint32_t Id; std::uint8_t Pad54[0x25c]; Task_Object_ABA* Planet; std::uint8_t Pad2b8[0x7d]; std::int8_t PlanetBehavior; std::uint8_t Pad336[0x6a]; std::uint8_t Flags;};
static_assert(offsetof(Task_Object_ABA,Id)==0x50);
static_assert(offsetof(Task_Object_ABA,Planet)==0x2b0);
static_assert(offsetof(Task_Object_ABA,PlanetBehavior)==0x335);
static_assert(offsetof(Task_Object_ABA,Flags)==0x3a0);
struct Fleet_Event_ABA {std::uint8_t Pad[0x24]; std::int32_t Player; std::uint8_t Pad28[8]; Dynamic_List_ABA List; std::uint8_t Tail[0x20];};
static_assert(offsetof(Fleet_Event_ABA,Player)==0x24);
static_assert(offsetof(Fleet_Event_ABA,List)==0x30);
static_assert(sizeof(Fleet_Event_ABA)==0x68);
struct Formation_ABA {std::uint8_t Pad[0x20]; std::uint32_t Kind;};
static_assert(offsetof(Formation_ABA,Kind)==0x20);
Task_Object_ABA* Unwrap_ABA(void* wrapper) {return ::engine::lua::Wrapped_Object_Value<Task_Object_ABA*>(wrapper);}
}
namespace leaf {
void* Form_Task_Units_ABA(void* self,void* script) {
    auto* task=static_cast<Task_ABA*>(self);
    if(!task->Fleet || !Unwrap_ABA(task->Fleet) || (Unwrap_ABA(task->Fleet)->Flags&2) || task->Units.First==task->Units.Last) {
        Script_Error_VR(script,"GalacticTaskForceClass::Form_Units -- No units in TaskForce %s, or no FleetObject",Text_ABA(static_cast<Task_Definition_ABA*>(task->Definition)->Name));return nullptr;
    }
    auto* planet=Unwrap_ABA(task->Fleet)->Planet;
    if(!planet || planet->PlanetBehavior==-1) {
        Script_Error_VR(script,"GalacticTaskForceClass::Form_Units -- TaskForce %s is not at any planet",Text_ABA(static_cast<Task_Definition_ABA*>(task->Definition)->Name));return nullptr;
    }
    void* storage=game_stl::Game_New(0x60);
    auto* status=storage?reimpl::original<Formation_ABA*(*)(void*)>(0x140511ec0)(storage):nullptr;
    status->Kind=0x807;
    Set_Reference_And_Attach_RI(status,self,task->Fleet);
    game_stl::Vector<std::uint64_t> planets{};
    for(std::int32_t i=0;i<static_cast<std::int32_t>(task->Units.size());++i) {
        auto* destination=Unwrap_ABA(task->Units.First[i])->Planet;
        if(destination==Unwrap_ABA(task->Fleet) || destination==planet) continue;
        bool found=false;
        for(auto* p=planets.First;p!=planets.Last;++p) if(*p==reinterpret_cast<std::uint64_t>(destination)) {found=true;break;}
        if(found) continue;
        std::uint64_t value=reinterpret_cast<std::uint64_t>(destination);
        if(planets.Last==planets.End) Insert_Qword_Vector_TB(&planets,planets.Last,&value);
        else *planets.Last++=value;
        reimpl::original<void(*)(void*,void*)>(0x140511fd0)(status,destination);
        Fleet_Event_ABA event;
        Construct_FleetManagementEvent_Entry(&event);
        auto* fleet=Unwrap_ABA(task->Fleet);
        Set_Object_Reference_Ids(&event,planet->Id,fleet->Id,destination->Id,3,0,0x3fffff,0x3fffff);
        event.Player=static_cast<Player_Id_ABA*>(reimpl::original<void*(*)(void*)>(0x1405f7020)(task->Context))->Id;
        FleetManagementEvent_Execute_AAU(&event);
        ::engine::modes::Destroy_Indices(&event.List);
    }
    void* result=reimpl::original<void*(*)(void*,void*)>(0x140256d40)(self,status);
    if(planets.First) game_stl::Free_Storage(&planets);
    return result;
}
REIMPL_REPLACE(0x1406cd5b0,leaf::Form_Task_Units_ABA);
}

namespace {
struct Weapon_Record_ABA {std::uint8_t Pad[0x1a0]; void* Audio;};
static_assert(offsetof(Weapon_Record_ABA,Audio)==0x1a0);
struct Target_Hull_ABA {std::uint8_t Pad[0xf0]; void* Hull;};
static_assert(offsetof(Target_Hull_ABA,Hull)==0xf0);
struct Effect_Name_ABA {std::uint8_t Pad[0x18]; std::string Name;};
static_assert(offsetof(Effect_Name_ABA,Name)==0x18);
struct Target_Id_ABA {std::uint8_t Pad[0x10]; std::uint32_t Id;};
static_assert(offsetof(Target_Id_ABA,Id)==0x10);
struct Target_Records_ABA {Target_Id_ABA** First; std::uint64_t Size;};
static_assert(offsetof(Target_Records_ABA,First)==0);
static_assert(offsetof(Target_Records_ABA,Size)==8);
struct Attachment_Bone_ABA {std::uint8_t Pad[0xa0]; game_stl::String Bone;};
static_assert(offsetof(Attachment_Bone_ABA,Bone)==0xa0);
}
namespace leaf {
void Update_Energy_Weapon_ABA(void* self,void* source) {
    if(!source) return;
    auto* object=static_cast<Ability_Object_ABA*>(source);
    auto* state=object->Ability;
    if(!state) return;
    auto* record=static_cast<Weapon_Record_ABA*>(Scan_Records_From_Index_Entry(source,0x1f));
    if(!record || !object->Ability) return;
    auto* targets=static_cast<Target_Records_ABA*>(Find_Crc_Keyed_Entry(object->Ability,static_cast<Effect_Name_ABA*>(self)->Name));
    if(!targets->Size) return;
    void* target=collision::Find_Object_By_Id(Registry_ABA(),targets->First[0]->Id);
    if(!target) return;
    const auto cancel=[&]() {
        // EnergyWeaponAttackAbilityClass slot 31; signature from call sites 1406f9f1c, 1406fa013 and 1406fa109: RCX/RDX/R8.
        using Cancel=void(*)(void*,void*,void*);
        auto** vtable=*static_cast<void***>(self);
        reinterpret_cast<Cancel>(vtable[31])(self,source,target);
    };
    if(!Is_Unit_Ability_Enabled_VU(source,0x1f,1)) {cancel();return;}
    if(!Can_Perform_Object_Action_VN(source,0x1f,0,1)) {cancel();return;}
    auto* hull=static_cast<Target_Hull_ABA*>(target)->Hull;
    if(hull && ::leaf::Ratio_104_Below_Limit_Entry(hull)) {cancel();return;}
    if(!Check_Target_With_Script_Override(self,source,target,nullptr) || Check_Target_Exclusion_With_Script_Override(self,source,target,nullptr)) {cancel();return;}
    // signature from call site 1406f9f98: RCX source, EDX interface 0x46.
    using Get=void*(*)(void*,std::int32_t);
    void* interface=reinterpret_cast<Get>(object->VTable[2])(source,0x46);
    if(!interface) return;
    if(Slot_Flag_Clear_Or_Value_Ordered(interface,0x1f)) {cancel();return;}
    Attachment_ABA* attachment=nullptr;
    if(state->Attachment) {
        attachment=static_cast<Attachment_ABA*>(Find_Listed_Entry_By_Id(target,state->Attachment));
        if(!attachment || (attachment->Type && attachment->Type->Limited==1 && 0.0f>=attachment->Remaining)) {cancel();return;}
    }
    const char* bone=nullptr;
    if(attachment && attachment->Type) bone=Text_ABA(reinterpret_cast<Attachment_Bone_ABA*>(attachment->Type)->Bone);
    Take_Damage_ZT(target,1,static_cast<Ability_Effect_ABA*>(self)->Minimum,source,bone,nullptr,nullptr,0,0,0xffffffff,0,nullptr,0,nullptr);
    Update_Energy_Weapon_Line_AAU(self,source,target,attachment);
    if(record->Audio) {
        Set_Object_Loop_Audio_BU(source,1,record->Audio);
        Set_Object_Loop_Audio_BU(target,1,record->Audio);
    }
}
REIMPL_REPLACE(0x1406f9e60,leaf::Update_Energy_Weapon_ABA);
}

namespace {
// Only the private live local skirmish fixture may repeat another run's
// initial seed. No recorded orders, saved state or network inputs are read.
std::uint32_t Local_Skirmish_Seed_ABA(std::uint32_t game_type) {
    using namespace engine;
    const auto& session=development::Current();
    const auto& menu=ui::Skirmish();
    if (game_type==3 && menu.Space && menu.Mode==3 && !menu.Custom && menu.Replay_Path.empty() &&
        development::Background() && session.Installed && application::Current().Windowed &&
        session.ID.starts_with("check-base-space-") && development::Environment("EAW_FORK_MENU_INPUT")=="space" &&
        development::Environment("EAW_FORK_COMBAT")=="1" && !*modes::Manager_Field<std::uint8_t,0xe8>()) {
        const auto value=development::Environment("EAW_FORK_SKIRMISH_SEED");
        std::uint32_t seed=0;
        const auto end=value.data()+value.size();
        const auto parsed=std::from_chars(value.data(),end,seed);
        if (parsed.ec==std::errc{} && parsed.ptr==end) {
            std::fprintf(stderr,"Fork live skirmish seed=%u\n",seed);
            return seed;
        }
    }
    return leaf::Query_Perf_Counter_Low();
}
struct Campaign_Map_ABA {std::uint8_t Pad[0x50]; void* Valid; std::uint8_t Pad58[8]; game_stl::WString Planet;};
static_assert(offsetof(Campaign_Map_ABA,Valid)==0x50);
static_assert(offsetof(Campaign_Map_ABA,Planet)==0x60);
}
namespace leaf {
void Restart_Campaign_Battle_ABA() {
    // Tearing down the menu mode clears the game type. Keep it alongside
    // the other local match settings for the incoming tactical map.
    const auto gameType = *engine::modes::Manager_Field<std::uint32_t,0x20>();
    if(*engine::application::Demo_Field<std::uint8_t,0xc>()) reimpl::original<void(*)(void*,std::uint32_t)>(0x140022bf0)(engine::application::Demo_Field<void,0x0>(),0);
    Clear_Targeting_Reticles_RV(engine::ui::HUD_Field<void,0x0>());
    Pop_Active_Mode_WQ(engine::modes::Manager_Field<void,0x0>(),1);
    Reset_Players_And_Colors_AAP(::players::Primary_Field<void>(),0);
    ::players::Required_Players()=0;
    Clear_Link_SB(engine::ui::HUD_Field<void,0x0>());
    engine::ui::Close_All_Dialogs(engine::ui::Primary_GUI_Field<void,0>());
    *engine::modes::Manager_Field<std::uint32_t,0x80>()=1;
    Shutdown_Script_Globals_ZB();Reset_Lua_Debugger_RB();
    game_stl::String map;
    map.Pointer=nullptr;game_stl::Construct_Empty(&map);
    const auto* name=player_profile::Field<game_stl::String>(engine::ui::Skirmish().Space?&PlayerProfileClass::LastInternetMapSpace:&PlayerProfileClass::LastInternetMapLand);
    Assign_String_TA(&map,Text_ABA(*name),name->Size);
    *engine::modes::Manager_Field<std::uint32_t,0xe0>()=!engine::ui::Skirmish().Replay_Path.empty()?Resolve_Changed_Name_CB(events::Scheduled_Field<void,0x0>(),&engine::ui::Skirmish().Replay_Path):Local_Skirmish_Seed_ABA(gameType);
    auto* record=static_cast<Campaign_Map_ABA*>(Find_Named_Record_KL(engine::maps::Get(),&map));
    game_stl::WString planet;
    planet.Pointer=nullptr;planet.Size=0;planet.Capacity=7;
    if(record && record->Valid && &planet!=&record->Planet) Assign_Wide_Text_TC(&planet,record->Planet.Capacity>=8?record->Planet.Pointer:record->Planet.Buffer,record->Planet.Size);
    game_stl::String narrow;
    Construct_Utf8_From_Wide_BV(&narrow,planet.Capacity>=8?planet.Pointer:planet.Buffer);
    void* type=Find_Name_Record_String_BX(foundation::Type_Directory_Field<void,0x0>(),reinterpret_cast<const std::string*>(&narrow));
    game_stl::Tidy(&narrow);
    if(!type) type=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),"ALDERAAN");
    *engine::modes::Manager_Field<std::uint32_t,0x20>() = gameType;
    Activate_Battle_Load_ZP(3,(engine::ui::Skirmish().Space!=0)+1,nullptr,0xffffffff,Text_ABA(map),reinterpret_cast<std::uint64_t>(type),nullptr);
    game_stl::Tidy(&planet);game_stl::Tidy(&map);
}
REIMPL_REPLACE(0x1400ef700,leaf::Restart_Campaign_Battle_ABA);
}

namespace {
struct Owned_List_ABA {List_Entry_ABA Base; std::uint8_t Pad28[8]; std::int32_t Count;};
static_assert(offsetof(Owned_List_ABA,Count)==0x30);
struct Destructible_ABA {std::uint8_t Pad[0x33a]; std::int8_t Special; std::uint8_t Pad33b[0xd]; std::int8_t Immortal; std::uint8_t Pad349[0x59]; std::uint8_t Flags;};
static_assert(offsetof(Destructible_ABA,Special)==0x33a);
static_assert(offsetof(Destructible_ABA,Immortal)==0x348);
static_assert(offsetof(Destructible_ABA,Flags)==0x3a2);
void Play_Common_Button_ABA() {
    game_stl::String sound;
    sound.Pointer=static_cast<char*>(game_stl::Game_New(0x20));sound.Size=0x1e;sound.Capacity=0x1f;
    std::memcpy(sound.Pointer,"GUI_Common_Dialog_Button_Press\0",0x1f);
    leaf::Play_Named_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),&sound,0.0f,0,0);
    game_stl::Tidy(&sound);
}
}
namespace leaf {
void Destroy_Player_Assets_ABA(void* player,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
    if(!player) return;
    void* game=*engine::modes::Manager_Field<void*,0x38>();
    if(!game) return;
    // signature from call site 14005fec2: RCX game plus untouched incoming RDX/R8/R9; EAX tested.
    using Mode=std::int32_t(*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t);
    const auto mode=(*static_cast<Mode**>(game))[28](game,pass_rdx,pass_r8,pass_r9);
    if(mode==0) {
        void* planet=*engine::ui::Command_Bar_At<void*,0x140b2a0b0>();
        if(planet) {
            // signature from call site 14005feeb: RCX planet and EDX interface 3.
            using Get=void*(*)(void*,std::int32_t);
            void* behavior=(*static_cast<Get**>(planet))[2](planet,3);
            Obliterate_Player_Planet_Assets_AAM(behavior,planet,player);
            Play_Common_Button_ABA();
        }
        return;
    }
    auto* list=static_cast<Owned_List_ABA*>(Record72_At_Index_Entry(Registry_ABA(),static_cast<Player_Id_ABA*>(player)->Id));
    if(!list || list->Count<=0) return;
    game_stl::Vector<std::uint32_t> ids{};
    auto* sentinel=&list->Base.Sentinel;
    for(auto* node=sentinel->Next;node!=sentinel;node=node->Next) {
        auto* member=static_cast<std::uint8_t*>(node->ObjectMember);
        if(!member) continue;
        auto* object=reinterpret_cast<Task_Object_ABA*>(member-0x18);
        const auto id=object->Id;
        if(ids.Last==ids.End) Insert_Dword_Reallocate_TA(&ids,ids.Last,&id);
        else *ids.Last++=id;
    }
    auto* begin=ids.First;auto* end=ids.Last;auto* capacity=ids.End;
    for(auto* id=begin;id!=end;++id) if(*id!=0x3fffff) {
        auto* object=static_cast<Destructible_ABA*>(collision::Find_Object_By_Id(Registry_ABA(),*id));
        if(object && object->Special==-1 && object->Immortal==-1) {
            object->Flags&=0xdf;
            Take_Damage_ZT(object,0,1000000.0f,nullptr,nullptr,nullptr,nullptr,0,0,0xffffffff,0,nullptr,0,nullptr);
        }
    }
    Play_Common_Button_ABA();
    if(begin) game_stl::Deallocate_Bytes(begin,static_cast<std::uint64_t>(capacity-begin)*4);
}
REIMPL_REPLACE(0x14005fe90,leaf::Destroy_Player_Assets_ABA);
}

namespace {
// SabotageAbilityClass fields and object/player records read by 1405b1920.
struct Sabotage_ABA {void** Vtable; std::uint8_t Pad8[0x173]; std::uint8_t Requires_Target;};
struct Sabotage_Type_ABA {std::uint8_t Pad[0x14]; std::uint8_t Agent; std::uint8_t Pad15[0xab]; std::uint8_t Vigilance;};
struct Sabotage_Object_ABA {std::uint8_t Pad[0x58]; std::int32_t Owner; std::uint8_t Pad5c[0x23c]; Sabotage_Type_ABA* Type;};
struct Sabotage_Player_ABA {std::uint8_t Pad[0x62]; std::uint8_t Disabled; std::uint8_t Pad63[5]; void* Faction;};
struct Cached_Owner_ABA {std::uint8_t Pad[0xc]; std::int32_t Player;};
struct Story_Game_ABA {std::uint8_t Pad[0xa0]; std::uint8_t Story;};
static_assert(offsetof(Sabotage_ABA,Requires_Target)==0x17b);
static_assert(offsetof(Sabotage_Type_ABA,Agent)==0x14);
static_assert(offsetof(Sabotage_Type_ABA,Vigilance)==0xc0);
static_assert(offsetof(Sabotage_Object_ABA,Owner)==0x58);
static_assert(offsetof(Sabotage_Object_ABA,Type)==0x298);
static_assert(offsetof(Sabotage_Player_ABA,Disabled)==0x62);
static_assert(offsetof(Sabotage_Player_ABA,Faction)==0x68);
static_assert(offsetof(Cached_Owner_ABA,Player)==0xc);
static_assert(offsetof(Story_Game_ABA,Story)==0xa0);
}
namespace leaf {
bool Activate_Sabotage_ABA(void* self,void* source,void* target) {
    // signature from call site 1405b1941: RCX/RDX/R8 are incoming arguments; AL tested.
    using Ready=bool(*)(void*,void*,void*);
    if(!(*static_cast<Ready**>(self))[5](self,source,target)) return false;
    auto* actor=static_cast<Sabotage_Object_ABA*>(source);
    auto* victim=static_cast<Sabotage_Object_ABA*>(target);
    void* players=::players::Primary_Field<void>();
    auto lookup=[players](std::int32_t id) {return ::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(players,id);};
    if(actor->Owner!=Current_Pointer_Field_4C(players)) {
        auto* player=static_cast<Sabotage_Player_ABA*>(lookup(actor->Owner));
        if( ::players::Control_Source_Present<bool, void*>(player)!=true || player->Disabled) return false;
    }
    game_stl::Vector<std::int32_t> choices;
    Collect_Effect_Categories_TT(self,&choices,source,target);
    bool result=false;
    auto failure=[&]() {Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),*audio::Audio_Constants_Field<void*,0x68>(),0.0f,0,0);};
    if(choices.First==choices.Last) {
        if(actor->Owner==Current_Pointer_Field_4C(players) && (!static_cast<Sabotage_ABA*>(self)->Requires_Target || Target_Field_2f4_Not_Minus_One(target))) failure();
    } else {
        const auto action=choices.First[foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(),0,static_cast<std::int32_t>(choices.Last-choices.First)-1)];
        if(action==-1) {
            if(actor->Owner==Current_Pointer_Field_4C(players)) failure();
        } else if(victim->Type->Vigilance && actor->Type->Agent) {
            using Notify=void(*)(void*,void*,const char*,void*,void*);
            if(engine::abilities::Callbacks().Notification) {
                auto notify=[&](Sabotage_Player_ABA* player,const char* key) {
                    void* faction=Select_Field_By_Current(player?player->Faction:nullptr,0);
                    void* text=Find_Localized_Text_UP(localization::Master_As<void>(),key);
                    // signature from call sites 1405b1aea/1405b1b5a: RCX,RDX,R8,R9 and stack target.
                    (engine::abilities::Callbacks().Notification)(text,faction,"i_button_temporary.tga",reinterpret_cast<void*>(&Focus_And_Select_Campaign_Object_ABA),target);
                };
                if(lookup(actor->Owner)==Current_Pointer(players)) notify(static_cast<Sabotage_Player_ABA*>(lookup(actor->Owner)),"TEXT_SABOTAGE_FAILURE_VIGILANCE");
                auto* owner=static_cast<Cached_Owner_ABA*>(Get_Cached_Owner_Value_KR(target));
                auto* player=static_cast<Sabotage_Player_ABA*>(lookup(owner->Player));
                if(player && player==Current_Pointer(players)) notify(player,"TEXT_SABOTAGE_PREVENTED_VIGILANCE");
            }
            // signature from call site 1405b1b66: RCX ability, XMM0 return consumed.
            using Chance=float(*)(void*);
            const float chance=(*static_cast<Chance**>(self))[12](self);
            if(!(0.0f>=chance)) Schedule_Hero_Respawn_ZI(source,target,chance,1);
            Destroy_Object_ZI(source,1);result=true;
        } else {
            switch(action) {
            case 0: result=Sabotage_Ground_Base_AAT(self,source,target);break;
            case 1: result=Sabotage_Starbase_YR(self,source,target);break;
            case 2: result=Sabotage_Production_YO(self,source,target,1);if(!result) result=Sabotage_Production_YO(self,source,target,0);break;
            case 3: result=Sabotage_Planet_Production_AAH(self,source,target)!=0;break;
            case 4: result=Sabotage_Credit_Production_TI(self,source,target);break;
            }
            if(result) {
                Story_Hero_Landed_BT(&(*engine::modes::Manager_Field<Story_Game_ABA*,0x38>())->Story,target,source);
                Apply_Named_Object_Effect(self,source,target,0,1);
                Apply_Effect_To_Two_Objects_CG(self,source,target);
            }
        }
    }
    if(choices.First) game_stl::Deallocate_Bytes(choices.First,static_cast<std::uint64_t>(choices.End-choices.First)*4);
    return result;
}
REIMPL_REPLACE(0x1405b1920,leaf::Activate_Sabotage_ABA);
}

namespace {
struct Raid_Event_ABA {std::uint8_t Pad[0x24]; std::int32_t Player; std::uint8_t Pad28[0x20]; game_stl::Vector<std::uint32_t> Path; std::uint32_t Destination;};
struct Raid_Faction_ABA {std::uint8_t Pad[0x10b]; std::uint8_t Pays_Tolls;};
struct Credit_Player_ABA {std::uint8_t Pad[0x68]; Raid_Faction_ABA* Faction; float Credits;};
struct Raid_Object_ABA {std::uint8_t Pad[0x50]; std::uint32_t Id; std::uint8_t Pad54[4]; std::int32_t Owner; std::uint8_t Pad5c[0x23c]; Type_ABA* Type; std::uint8_t Pad2a0[0x10]; void* Planet;};
static_assert(offsetof(Raid_Event_ABA,Player)==0x24);
static_assert(offsetof(Raid_Event_ABA,Path)==0x48);
static_assert(offsetof(Raid_Event_ABA,Destination)==0x60);
static_assert(offsetof(Raid_Faction_ABA,Pays_Tolls)==0x10b);
static_assert(offsetof(Credit_Player_ABA,Faction)==0x68);
static_assert(offsetof(Credit_Player_ABA,Credits)==0x70);
static_assert(offsetof(Raid_Object_ABA,Id)==0x50);
static_assert(offsetof(Raid_Object_ABA,Owner)==0x58);
static_assert(offsetof(Raid_Object_ABA,Type)==0x298);
static_assert(offsetof(Raid_Object_ABA,Planet)==0x2b0);
void* Lookup_Player_ABA(std::int32_t id) {return ::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),id);}
std::int32_t Player_Count_ABA() {return static_cast<std::int32_t>(*::players::Primary_Field<void**, 0x8>()-*::players::Primary_Field<void**>());}
void* Interface_ABA(void* object,std::int32_t id) {
    // signature from call sites 1403c457c/1403c496a/1402aa90b/1402aaa5d/1402aaa87: RCX object, EDX interface ID, RAX used.
    using Get=void*(*)(void*,std::int32_t);
    return (*static_cast<Get**>(object))[2](object,id);
}
}
namespace leaf {
void Send_Player_Fleets_ABA(void* self) {
    const bool trace=engine::development::Background()&&
        (engine::development::Environment("EAW_FORK_MOVE_FLEET")=="1"||
         engine::development::Environment("EAW_FORK_OCCUPIED_BOARDING")=="1"||
         engine::development::Environment("EAW_FORK_EMPTY_BOARDING")=="1");
    if(trace){std::fprintf(stderr,"Fork fleet execute entered\n");std::fflush(stderr);}
    auto* event=static_cast<Raid_Event_ABA*>(self);
    void* game=*engine::modes::Manager_Field<void*,0x38>();
    if(!game || !event || !Registry_ABA()) return;
    // signature from call site 1403c448b: only RCX game defined, EAX tested (GameMode slot 28).
    using Mode=std::int32_t(*)(void*);
    const bool blocked=(*static_cast<Mode**>(game))[28](game)==0 && *engine::modes::Manager_Field<std::int32_t,0x2c>()>0;
    if((*engine::modes::Manager_Field<std::uint8_t,0xf0>() || static_cast<std::int32_t>(*audio::Speech_Field<void**,0x68>()-*audio::Speech_Field<void**,0x60>())!=0)
       && !leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>()) && Has_Current_Owner_Record_BZ(Registry_ABA())) return;
    if(trace){std::fprintf(stderr,"Fork fleet execute gates: blocked=%u\n",unsigned(blocked));std::fflush(stderr);}
    if(blocked) return;
    auto* registry=Registry_ABA();
    const auto route=Resolve_Fleet_Route_AAM(registry,event->Path);
    if(!route.Destination) return;
    // Raid destinations are optional and separate from the last waypoint.
    void* destination=nullptr;
    if(event->Destination!=0x3fffff) {
        auto* mode=static_cast<Game_ABA*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0));
        if(!mode || !mode->Registry) return;
        destination=Resolve_Fleet_Planet_AAM(mode->Registry,event->Destination);
        if(!destination) return;
    }
    const auto count=Player_Count_ABA();
    auto* selections=static_cast<leaf_c::Entry72Owner*>(registry);
    if(event->Player<0 || event->Player>=count || !selections->Entries) return;
    auto* list=reinterpret_cast<List_Entry_ABA*>(leaf_c::Entry72_At(selections,event->Player));
    if(!list->Sentinel.Next || list->Sentinel.Next==&list->Sentinel) return;
    auto* member=list->Sentinel.Next->ObjectMember;
    if(!member) return;
    auto* first=reinterpret_cast<Raid_Object_ABA*>(static_cast<std::uint8_t*>(member)-0x18);
    if(first->Owner<0 || first->Owner>=count || !Can_Follow_Fleet_Route_AAM(first,route)) return;
    auto* player=static_cast<Credit_Player_ABA*>(Lookup_Player_ABA(first->Owner));
    auto* faction=player?player->Faction:nullptr;
    if(!faction) return;
    if(faction->Pays_Tolls) {
        void* fleet=Interface_ABA(first,4);
        if(!fleet) return;
        const auto quote = Quote_Fleet_Route_PL(registry, fleet, {event->Path.First, event->Path.Last}, count);
        if (!quote) return;
        if (!(static_cast<float>(quote->Total) <= player->Credits)) {
            Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),*audio::Audio_Constants_Field<void*,0x68>(),0.0f,0,0);
            return;
        }
        Player_Add_Credits_NF(player,static_cast<float>(-quote->Total),0);
        for(std::int32_t i=0;i<count;++i) if(void* owner=Lookup_Player_ABA(i)) Player_Add_Credits_NF(owner,static_cast<float>(quote->ByOwner[i]),0);
    }
    auto* sentinel=&list->Sentinel;
    for(auto* node=sentinel->Next;node!=sentinel;node=node->Next) {
        auto* object=node->ObjectMember?reinterpret_cast<Raid_Object_ABA*>(static_cast<std::uint8_t*>(node->ObjectMember)-0x18):nullptr;
        if(!Can_Follow_Fleet_Route_AAM(object,route)) continue;
        void* fleet=Interface_ABA(object,4);
        if(fleet) {
            reimpl::original<void(*)(void*,void*,void*)>(0x140435750)(fleet,object,destination);
            if(event->Destination!=0x3fffff) Debug_Printf_RZ("Set Fleet%d raid destination planet to %s\012",object->Id,Text_ABA(static_cast<Raid_Object_ABA*>(destination)->Type->Name));
        }
        const bool sent=Send_Fleet_Along_Path_AAM(object,&event->Path);
        if(trace){std::fprintf(stderr,"Fork fleet send result: object=%u sent=%u path_count=%llu\n",object->Id,unsigned(sent),static_cast<unsigned long long>(event->Path.Last-event->Path.First));std::fflush(stderr);}
    }
}
REIMPL_REPLACE(0x1403c4460,leaf::Send_Player_Fleets_ABA);
}
namespace {
struct Conflict_Players_ABA {std::uint32_t Pad; std::int32_t First,Second;};
struct Conflict_Registry_ABA {std::uint8_t Pad[0x470]; Conflict_Players_ABA* Players; std::uint8_t Pad478[0x1a4]; std::int32_t Mode;};
struct Planet_Assets_ABA {std::uint8_t Pad[0xc8]; void** Objects; std::int32_t Count;};
struct Asset_Object_ABA {std::uint8_t Pad[0xb8]; Planet_Assets_ABA* Assets;};
struct Asset_Children_ABA {std::uint8_t Pad[0x336]; std::int8_t Fleet,Transport;};
struct Planet_Behavior_ABA {std::uint8_t Pad[0x28]; void* Object;};
static_assert(offsetof(Conflict_Players_ABA,First)==4);
static_assert(offsetof(Conflict_Players_ABA,Second)==8);
static_assert(offsetof(Conflict_Registry_ABA,Players)==0x470);
static_assert(offsetof(Conflict_Registry_ABA,Mode)==0x61c);
static_assert(offsetof(Planet_Assets_ABA,Objects)==0xc8);
static_assert(offsetof(Planet_Assets_ABA,Count)==0xd0);
static_assert(offsetof(Asset_Object_ABA,Assets)==0xb8);
static_assert(offsetof(Asset_Children_ABA,Fleet)==0x336);
static_assert(offsetof(Asset_Children_ABA,Transport)==0x337);
static_assert(offsetof(Planet_Behavior_ABA,Object)==0x28);
}
namespace leaf {
void Resolve_Planet_Asset_Ownership_ABA(void* self,void* object) {
    auto* registry=static_cast<Conflict_Registry_ABA*>(self);
    auto finish=[&](){registry->Mode=0;};
    if(!object) {finish();return;}
    void* behavior=Interface_ABA(object,3);
    if(!behavior) {finish();return;}
    const auto mode=registry->Mode;
    if(mode==1 || mode==2) {
        auto evacuate=[&](std::int32_t id) {auto* p=static_cast<Sabotage_Player_ABA*>(Lookup_Player_ABA(id));if(p && (p->Disabled!=0)==(mode==1)) Evacuate_Owner_Fleets_AAM(self,object,id);};
        evacuate(registry->Players->First);evacuate(registry->Players->Second);
    } else if(mode==3) {
        auto* assets=static_cast<Asset_Object_ABA*>(object)->Assets;
        for(std::int64_t i=assets->Count-1;i>=0;--i) {
            void* asset=assets->Objects[i];
            if(!asset || static_cast<Sabotage_Player_ABA*>(Lookup_Player_ABA(static_cast<Sabotage_Object_ABA*>(asset)->Owner))->Disabled) continue;
            Dynamic_List_ABA children{reimpl::at<void>(0x140800488),nullptr,0,0};
            Append_Contained_Objects_CF(asset,&children,0);
            for(std::int64_t j=static_cast<std::int32_t>(children.Count)-1;j>=0;--j) {
                void* child=static_cast<void**>(children.Data)[j];if(!child) continue;
                void* type=GameObject_Get_Effective_Type_OV(child);
                if(static_cast<std::int32_t>(Get_Type_Cost_VS(type,nullptr))>0) {
                    void* player=Lookup_Player_ABA(static_cast<Sabotage_Object_ABA*>(child)->Owner);
                    Player_Add_Credits_NF(player,static_cast<float>(static_cast<std::int32_t>(Get_Type_Cost_VS(type,nullptr))),1);
                }
                auto* flags=static_cast<Asset_Children_ABA*>(child);
                if(flags->Transport!=-1) if(void* transport=Interface_ABA(child,5)) Destroy_Child_Objects_CA(reinterpret_cast<std::uintptr_t>(transport),child,nullptr);
                if(flags->Fleet!=-1) if(void* fleet=Interface_ABA(child,4)) Remove_Contained_Heroes_AAA(fleet,child);
                Destroy_Object_ZI(child,1);
            }
            Destroy_Object_ZI(asset,1);children.VTable=reimpl::at<void>(0x140800488);Free_Dynamic_List_ABA(children);
        }
    } else {finish();return;}
    auto owner=[&](){return reimpl::original<std::int32_t(*)(void*,void*)>(0x1403f9520)(behavior,object);};
    if(owner()==-1) {finish();return;}
    auto* player=static_cast<Sabotage_Player_ABA*>(Lookup_Player_ABA(owner()));
    if(player && (player->Disabled!=0)!=(mode==1)) {finish();return;}
    if(mode!=1) {
        auto* list=static_cast<Dynamic_List_ABA*>(Get_Behavior_Record_RY(behavior,object));
        for(std::int32_t i=0;i<static_cast<std::int32_t>(list->Count);++i) {
            auto* asset=static_cast<Sabotage_Object_ABA*>(static_cast<void**>(list->Data)[i]);
            void* type=asset->Type;
            if(static_cast<std::int32_t>(Get_Type_Cost_VS(type,object))>0) {
                void* recipient=Lookup_Player_ABA(static_cast<Sabotage_Object_ABA*>(static_cast<void**>(list->Data)[i])->Owner);
                Player_Add_Credits_NF(recipient,static_cast<float>(static_cast<std::int32_t>(Get_Type_Cost_VS(type,nullptr))),1);
            }
        }
        void* type=static_cast<void*>(tiny::Planetary_Type_Through_Object(behavior,static_cast<Planet_Behavior_ABA*>(behavior)->Object));
        if(type && static_cast<std::int32_t>(Get_Type_Cost_VS(type,nullptr))>0) {
            void* recipient=Lookup_Player_ABA(owner());
            Player_Add_Credits_NF(recipient,static_cast<float>(static_cast<std::int32_t>(Get_Type_Cost_VS(type,nullptr))),1);
        }
    }
    Process_Owner_Pending_RW(behavior,object);Update_Production_Owner_VX(behavior,object,0,nullptr);finish();
}
REIMPL_REPLACE(0x1402aa8e0,leaf::Resolve_Planet_Asset_Ownership_ABA);
}

namespace {
struct Score_Input_ABA {std::int32_t Kind,Winner;};
struct Score_Faction_ABA {std::uint8_t Pad[0x2d70]; game_stl::String Ground_Movie,Space_Movie,Movie_A,Movie_B,Movie_C,Victory_Text,Defeat_Text,Victory_Image_A,Defeat_Image_A,Victory_Image_B,Defeat_Image_B;};
struct Score_Player_ABA {std::uint8_t Pad[0x4c]; std::int32_t Id; std::uint8_t Pad50[0x18]; Score_Faction_ABA* Faction;};
static_assert(offsetof(Score_Input_ABA,Kind)==0);
static_assert(offsetof(Score_Input_ABA,Winner)==4);
static_assert(offsetof(Score_Faction_ABA,Ground_Movie)==0x2d70);
static_assert(offsetof(Score_Faction_ABA,Space_Movie)==0x2d90);
static_assert(offsetof(Score_Faction_ABA,Movie_A)==0x2db0);
static_assert(offsetof(Score_Faction_ABA,Movie_B)==0x2dd0);
static_assert(offsetof(Score_Faction_ABA,Movie_C)==0x2df0);
static_assert(offsetof(Score_Faction_ABA,Victory_Text)==0x2e10);
static_assert(offsetof(Score_Faction_ABA,Defeat_Text)==0x2e30);
static_assert(offsetof(Score_Faction_ABA,Victory_Image_A)==0x2e50);
static_assert(offsetof(Score_Faction_ABA,Defeat_Image_A)==0x2e70);
static_assert(offsetof(Score_Faction_ABA,Victory_Image_B)==0x2e90);
static_assert(offsetof(Score_Faction_ABA,Defeat_Image_B)==0x2eb0);
static_assert(offsetof(Score_Player_ABA,Id)==0x4c);
static_assert(offsetof(Score_Player_ABA,Faction)==0x68);
void Copy_String_ABA(game_stl::String* to,const game_stl::String* from) {if(to!=from) leaf::Assign_String_TA(to,Text_ABA(*from),from->Size);}
void Copy_Wide_ABA(game_stl::WString* to,const game_stl::WString* from) {if(to!=from) leaf::Assign_Wide_Text_TC(to,from->Capacity>=8?from->Pointer:from->Buffer,from->Size);}
game_stl::String Score_Key_ABA(const char* text,std::size_t length,bool allocated=false) {
    game_stl::String key;key.Pointer=nullptr;game_stl::Construct_Empty(&key);
    if(allocated) {key.Pointer=static_cast<char*>(game_stl::Game_New(0x20));key.Size=length;key.Capacity=0x1f;const auto characters=std::strlen(text);std::memcpy(key.Pointer,text,characters);std::memset(key.Pointer+characters,0,length+1-characters);}
    else leaf::Assign_String_TA(&key,text,length);
    return key;
}
void Score_Set_Text_ABA(const char* key,std::size_t length,void* value,bool allocated=false) {
    auto name=Score_Key_ABA(key,length,allocated);
    leaf::Set_Gadget_Text_NY(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Campaign_Score().Dialog,reinterpret_cast<std::string*>(&name),value);
    game_stl::Tidy(&name);
}
void Stat_Ref_ABA(void* object,std::size_t slot) {
    // signature from call sites 1400932ad/2be/3479/348a/3631/3642/376x/3dxx: only RCX stat, no return used.
    using Ref=void(*)(void*);(*static_cast<Ref**>(object))[slot](object);
}
}

namespace leaf {
void Show_Campaign_Score_ABA(void* input,std::uint8_t force) {
    void* gui=engine::ui::Primary_GUI_Field<void,0>();
    auto& presentation=engine::ui::Campaign_Score();
    auto& dialog=presentation.Dialog;
    if(engine::ui::Menu_Dialogs().Campaign_Score==1 && engine::ui::Find_Visible_Dialog_By_Id(gui,dialog)) return;
    void* modes=engine::modes::Manager_Field<void,0x0>();
    auto tactical=[&](){return leaf_c::Kind_Is_1_2_Or_4(static_cast<leaf_c::Kind18Object*>(modes));};
    void* players=::players::Primary_Field<void>();
    if(!force && tactical()) {
        const auto id=Current_Pointer_Field_4C(players);
        auto* deferred=&::players::Deferred_Players();
        if(deferred->Vector) for(std::int32_t i=0;i<deferred->ActiveCount;++i) if(deferred->Vector[i]==id && i!=-1) return;
        const auto current=Current_Pointer_Field_4C(players);::players::Append_Deferred_Player(current);return;
    }
    auto* score=static_cast<Score_Input_ABA*>(input);
    if(!score || score->Winner==-1) return;
    // Closing the previous screen is destructive. Resolve both participants
    // before creating a dialog that would have no owner or close callback.
    auto* winner=static_cast<Score_Player_ABA*>(Lookup_Player_ABA(score->Winner));
    auto* current=static_cast<Score_Player_ABA*>(Current_Pointer(players));
    if (!winner || !current || !winner->Faction || !current->Faction) {
        if (engine::development::Background() && engine::development::Environment("EAW_FORK_CAMPAIGN_END")=="1")
            throw std::runtime_error("Campaign score has no valid winner or local faction");
        return;
    }
    presentation.Mode=*engine::modes::Manager_Field<std::int32_t,0x18>();
    presentation.Force=force;
    engine::ui::Close_All_Dialogs(gui);
    auto name=Score_Key_ABA("IDD_CAMPAIGN_SCORE_DIALOG",0x19,true);
    dialog=static_cast<std::int32_t>(Create_Named_Dialog_UZ(gui,&name,reinterpret_cast<void*>(&Quit_Button_Event_IZ),9,1,1.0f,1));game_stl::Tidy(&name);
    if(dialog<0) return;
    name=Score_Key_ABA("IDC_DIALOG_CLOSE_BUTTON",0x17,true);
    Set_Gadget_Visible_NY(gui,dialog,reinterpret_cast<std::string*>(&name),0);game_stl::Tidy(&name);
    game_stl::String movie;movie.Pointer=nullptr;game_stl::Construct_Empty(&movie);
    if(*engine::tutorial::Field<std::uint8_t>(0x29e) && !tactical()) {
        auto* faction=winner->Faction;
        Copy_String_ABA(&movie,static_cast<std::uint32_t>(score->Kind-6)<2 || score->Kind==3?&faction->Ground_Movie:&faction->Space_Movie);
        presentation.Movie_A.assign(winner->Faction->Movie_A.c_str(),winner->Faction->Movie_A.Size);
        presentation.Movie_B.assign(winner->Faction->Movie_B.c_str(),winner->Faction->Movie_B.Size);
        presentation.Movie_C.assign(winner->Faction->Movie_C.c_str(),winner->Faction->Movie_C.Size);
    } else {
        movie.Size=0;(movie.Capacity>=16?movie.Pointer:movie.Buffer)[0]=0;
        presentation.Movie_A.clear();
    }
    game_stl::WString text;text.Pointer=nullptr;text.Size=0;text.Capacity=7;
    game_stl::String key;key.Pointer=nullptr;game_stl::Construct_Empty(&key);
    const bool victory=winner->Id==current->Id;
    if (engine::development::Background() && engine::development::Environment("EAW_FORK_CAMPAIGN_END")=="1") {
        const auto* galaxy=*engine::modes::Manager_Field<const unsigned char*,0x38>();
        if (galaxy) {
            std::uint32_t cycle, frame;
            std::memcpy(&cycle,galaxy+0x370,sizeof cycle);
            std::memcpy(&frame,galaxy+0x10,sizeof frame);
            std::fprintf(stderr,"Fork ending score: kind=%d winner=%d local=%d victory=%u cycle=%u frame=%u\n",
                         score->Kind,winner->Id,current->Id,unsigned(victory),cycle,frame);
            std::fflush(stderr);
        }
    }
    Copy_Wide_ABA(&text,static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),victory?"TEXT_VICTORY":"TEXT_DEFEAT")));
    current=static_cast<Score_Player_ABA*>(Current_Pointer(players));
    Copy_String_ABA(&key,victory?&current->Faction->Victory_Text:&current->Faction->Defeat_Text);
    Score_Set_Text_ABA("IDC_VICTORY_STATIC",0x12,&text,true);
    auto* listName=static_cast<char*>(game_stl::Game_New(0x20));std::memcpy(listName,"IDC_VICTORY_LIST",0x11);
    auto localize=[&](){Copy_Wide_ABA(&text,static_cast<game_stl::WString*>(leaf::Find_Localized_Name_UQ(localization::Master_As<void>(),&key,1)));};
    localize();
    game_stl::WString copy;copy.Pointer=nullptr;copy.Size=0;copy.Capacity=7;
    const auto* wide=text.Capacity>=8?text.Pointer:text.Buffer;
    if(text.Size<8) {std::memcpy(copy.Buffer,wide,16);copy.Capacity=7;}
    else {copy.Capacity=text.Size|7;if(copy.Capacity>0x7ffffffffffffffeULL) copy.Capacity=0x7ffffffffffffffeULL;copy.Pointer=static_cast<wchar_t*>(leaf::Allocate_Count_Wchars_IY(&copy,copy.Capacity+1));std::memcpy(copy.Pointer,wide,text.Size*2+2);}
    copy.Size=text.Size;
    name=Score_Key_ABA(listName,0x10,true);Populate_Dialog_Lines_KU(&name,&copy); // consumes both by-value records.
    void* player=Current_Pointer(players);
    const bool trace_stats=engine::development::Background() &&
                           engine::development::Environment("EAW_FORK_CAMPAIGN_END")=="1";
    {
        auto control=Score_Key_ABA("IDC_TITLE_STATIC",0x10);
        engine::ai::Scoring_Stat stat(statics::Quit_Handler_Singleton(),player,control,false);
        game_stl::Tidy(&control);
        const auto* title=stat.Title();
        if(trace_stats) {
            std::fprintf(stderr,"Fork ending stat: control=IDC_TITLE_STATIC type=%s valid=%u value=%s\n",
                         stat.Type(),unsigned(title!=nullptr),title?title->c_str():"-");
            std::fflush(stderr);
        }
        if(title) {Copy_String_ABA(&key,title);localize();}
        else Assign_Wide_Text_TC(&text,L"",0);
        Score_Set_Text_ABA("IDC_TITLE_STATIC",0x10,&text);
    }
    for(const char* id : {"IDC_MILITARY_EFFICIENCY_STATIC","IDC_CONQUEST_EFFICIENCY_STATIC","IDC_KILL_EFFICIENCY_STATIC"}) {
        auto control=Score_Key_ABA(id,std::strlen(id));
        engine::ai::Scoring_Stat stat(statics::Quit_Handler_Singleton(),player,control,false);
        game_stl::Tidy(&control);
        const auto raw=stat.Number();
        if(trace_stats) {
            if(raw) std::fprintf(stderr,"Fork ending stat: control=%s type=number valid=1 value=%.17g\n",id,*raw);
            else std::fprintf(stderr,"Fork ending stat: control=%s type=%s valid=0 value=-\n",id,stat.Type());
            std::fflush(stderr);
        }
        if(raw) {
            const int percent=*raw<=0.0?0:*raw>=1.0?100:static_cast<int>(*raw*100.0);
            Format_Wide_String_TZ(&text,L"%d",percent);
        } else Assign_Wide_Text_TC(&text,L"",0);
        Score_Set_Text_ABA(id,std::strlen(id),&text);
    }
    if(tactical()) Score_Set_Text_ABA("IDC_QUIT_BUTTON",0xf,Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_BUTTON_CONTINUE"));
    else {Copy_Wide_ABA(&text,static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_BUTTON_MAIN_MENU")));Score_Set_Text_ABA("IDC_QUIT_BUTTON",0xf,&text);}
    game_stl::String image;image.Pointer=nullptr;game_stl::Construct_Empty(&image);
    current=static_cast<Score_Player_ABA*>(Current_Pointer(players));
    const bool won=winner->Id==current->Id;
    const auto alternate=foundation::random_integer(foundation::Free_Random_State_Field<std::uint32_t>(),0,1);
    current=static_cast<Score_Player_ABA*>(Current_Pointer(players));
    Copy_String_ABA(&image,won?(alternate?&current->Faction->Victory_Image_B:&current->Faction->Victory_Image_A):(alternate?&current->Faction->Defeat_Image_B:&current->Faction->Defeat_Image_A));
    name=Score_Key_ABA("IDC_BATTLE_VICTORY_IMAGE",0x18);
    float color[4];auto* colorResult=engine::graphics::Color_Set<float*(*)(float*,float,float,float,float)>(color,1.0f,1.0f,1.0f,1.0f);
    Set_Gadget_Image_By_Name_BS(gui,dialog,reinterpret_cast<std::string*>(&name),reinterpret_cast<std::string*>(&image),colorResult,2,1);
    game_stl::Tidy(&name);
    name=Score_Key_ABA("IDC_BATTLE_VICTORY_IMAGE",0x18);
    engine::ui::Clear_Named_Custom_Image_Border_Color(gui,dialog,&name);game_stl::Tidy(&name);
    Clear_Targeting_Reticles_RV(engine::ui::HUD_Field<void,0x0>());Clear_All_Game_Modes_WP(modes);Reset_Players_And_Colors_AAP(players,0);Clear_Link_SB(engine::ui::HUD_Field<void,0x0>());Reset_Interface_Resources_WL(engine::ui::Command_Bar_At<void,0x140b27f60>());
    Play_Movie_WI(engine::video::Field<void,0x140b306dd>(),Text_ABA(movie),0,&Start_End_Movie_WQ,1,0);
    engine::ui::Menu_Dialogs().Campaign_Score=1;
    game_stl::Tidy(&image);game_stl::Tidy(&key);reimpl::original<void(*)(void*,std::uint64_t)>(0x140769c94)(listName,0x20);game_stl::Tidy(&text);game_stl::Tidy(&movie);
}
REIMPL_REPLACE(0x140092bb0,leaf::Show_Campaign_Score_ABA);
}

namespace {
struct UI_Tree_ABA {UI_Tree_ABA* Left;UI_Tree_ABA* Parent;UI_Tree_ABA* Right;std::uint8_t Color,Nil;std::uint8_t Pad1a[0xe];void* Component;};
struct UI_Row_ABA {void* Component;std::uint8_t Pad[0x20];};
struct UI_Label_ABA {UI_Label_ABA* Next;UI_Label_ABA* Previous;game_stl::String Name;float World[3];float OffsetX,OffsetY;std::uint8_t Pad44[4];void* Component;};
struct UI_Camera_ABA {std::uint8_t Pad[0x40];void* Camera;};
struct UI_Mode_ABA {std::uint8_t Pad[0x90];void* Camera;};
struct UI_Player_ABA {std::uint8_t Pad[0x3c0];std::uint8_t Observer;};
struct UI_State_ABA {std::uint8_t Pad[0x44];std::int32_t Kind;};
struct UI_Object_ABA {std::uint8_t Pad[0x3a0];std::uint8_t Flags;};
static_assert(offsetof(UI_Tree_ABA,Left)==0);
static_assert(offsetof(UI_Tree_ABA,Parent)==8);
static_assert(offsetof(UI_Tree_ABA,Right)==0x10);
static_assert(offsetof(UI_Tree_ABA,Nil)==0x19);
static_assert(offsetof(UI_Tree_ABA,Component)==0x28);
static_assert(offsetof(UI_Label_ABA,Next)==0);
static_assert(offsetof(UI_Label_ABA,Previous)==8);
static_assert(offsetof(UI_Label_ABA,Name)==0x10);
static_assert(offsetof(UI_Label_ABA,World)==0x30);
static_assert(offsetof(UI_Label_ABA,OffsetX)==0x3c);
static_assert(offsetof(UI_Label_ABA,OffsetY)==0x40);
static_assert(offsetof(UI_Label_ABA,Component)==0x48);
static_assert(offsetof(UI_Camera_ABA,Camera)==0x40);
static_assert(offsetof(UI_Mode_ABA,Camera)==0x90);
static_assert(offsetof(UI_Player_ABA,Observer)==0x3c0);
static_assert(offsetof(UI_State_ABA,Kind)==0x44);
static_assert(offsetof(UI_Object_ABA,Flags)==0x3a0);
struct Render_UI_ABA {
    std::uint8_t Pad0[0x570];
    std::int32_t Lines_Count;
    std::uint8_t Pad574[0x1c];
    void* Lines;
    std::uint8_t Pad598[0x48];
    void** Hint_Items;
    std::int32_t Hint_Count;
    std::uint8_t Pad5ec[0x4];
    void* Hint_A;
    void* Hint_B;
    void* Hint_C;
    std::uint8_t Pad608[0x38];
    UI_Tree_ABA* Components;
    std::uint8_t Pad648[0x978];
    UI_Camera_ABA* Scene;
    std::uint8_t Padfc8[0x40];
    float ScaleX;
    float ScaleY;
    std::uint8_t Pad1010[0x1060];
    void* Ability_A;
    void* Ability_B;
    void* Ability_Label_A;
    void* Ability_Label_B;
    std::int32_t Primary;
    std::int32_t Secondary;
    UI_Object_ABA* Target;
    float TargetX;
    float TargetY;
    std::uint8_t Pad20a8[0x4];
    std::uint8_t Targeting;
    std::uint8_t Pad20ad[0x4b];
    void** Objective_Items;
    std::int32_t Objective_Count;
    std::uint8_t Pad2104[0x4];
    void* Objective_Header;
    std::uint8_t Pad2110[0x8];
    std::uint8_t Objectives;
    std::uint8_t Pad2119[0x3];
    std::int32_t Mode;
    std::uint8_t Pad2120[0xc];
    float MouseX;
    float MouseY;
    std::uint8_t Pad2134[0x4];
    void* Commands;
    std::uint8_t Pad2140[0x10];
    void* Hint_Object;
    std::uint8_t Pad2158[0x70];
    void* Buttons[10];
    std::uint8_t Pad2218[0x18];
    UI_Row_ABA* Rows;
    std::int32_t Row_Count;
    std::uint8_t Pad223c[0x45d];
    std::uint8_t Hidden;
    std::uint8_t Pad269a[0x6];
    std::int32_t Modal_Count;
    std::uint8_t Enabled;
    std::uint8_t Pad26a5[0x37b];
    void** Extra_Items;
    std::int32_t Extra_Count;
    std::uint8_t Pad2a2c[0x8];
    std::uint8_t Hint_Disabled;
    std::uint8_t Pad2a35[0xc3];
    UI_Label_ABA* Labels;
    std::uint64_t Label_Count;
};
static_assert(offsetof(Render_UI_ABA,Lines_Count)==0x570);
static_assert(offsetof(Render_UI_ABA,Lines)==0x590);
static_assert(offsetof(Render_UI_ABA,Hint_Items)==0x5e0);
static_assert(offsetof(Render_UI_ABA,Hint_Count)==0x5e8);
static_assert(offsetof(Render_UI_ABA,Hint_A)==0x5f0);
static_assert(offsetof(Render_UI_ABA,Hint_B)==0x5f8);
static_assert(offsetof(Render_UI_ABA,Hint_C)==0x600);
static_assert(offsetof(Render_UI_ABA,Components)==0x640);
static_assert(offsetof(Render_UI_ABA,Scene)==0xfc0);
static_assert(offsetof(Render_UI_ABA,ScaleX)==0x1008);
static_assert(offsetof(Render_UI_ABA,ScaleY)==0x100c);
static_assert(offsetof(Render_UI_ABA,Ability_A)==0x2070);
static_assert(offsetof(Render_UI_ABA,Ability_B)==0x2078);
static_assert(offsetof(Render_UI_ABA,Ability_Label_A)==0x2080);
static_assert(offsetof(Render_UI_ABA,Ability_Label_B)==0x2088);
static_assert(offsetof(Render_UI_ABA,Primary)==0x2090);
static_assert(offsetof(Render_UI_ABA,Secondary)==0x2094);
static_assert(offsetof(Render_UI_ABA,Target)==0x2098);
static_assert(offsetof(Render_UI_ABA,TargetX)==0x20a0);
static_assert(offsetof(Render_UI_ABA,TargetY)==0x20a4);
static_assert(offsetof(Render_UI_ABA,Targeting)==0x20ac);
static_assert(offsetof(Render_UI_ABA,Objective_Items)==0x20f8);
static_assert(offsetof(Render_UI_ABA,Objective_Count)==0x2100);
static_assert(offsetof(Render_UI_ABA,Objective_Header)==0x2108);
static_assert(offsetof(Render_UI_ABA,Objectives)==0x2118);
static_assert(offsetof(Render_UI_ABA,Mode)==0x211c);
static_assert(offsetof(Render_UI_ABA,MouseX)==0x212c);
static_assert(offsetof(Render_UI_ABA,MouseY)==0x2130);
static_assert(offsetof(Render_UI_ABA,Commands)==0x2138);
static_assert(offsetof(Render_UI_ABA,Hint_Object)==0x2150);
static_assert(offsetof(Render_UI_ABA,Buttons)==0x21c8);
static_assert(offsetof(Render_UI_ABA,Rows)==0x2230);
static_assert(offsetof(Render_UI_ABA,Row_Count)==0x2238);
static_assert(offsetof(Render_UI_ABA,Hidden)==0x2699);
static_assert(offsetof(Render_UI_ABA,Modal_Count)==0x26a0);
static_assert(offsetof(Render_UI_ABA,Enabled)==0x26a4);
static_assert(offsetof(Render_UI_ABA,Extra_Items)==0x2a20);
static_assert(offsetof(Render_UI_ABA,Extra_Count)==0x2a28);
static_assert(offsetof(Render_UI_ABA,Hint_Disabled)==0x2a34);
static_assert(offsetof(Render_UI_ABA,Labels)==0x2af8);
static_assert(offsetof(Render_UI_ABA,Label_Count)==0x2b00);

void Render_Component_ABA(void* component) {
    // signature from call sites 1402ff6e7,7d0,7dd,7ea,80e,8ae,920,93f,97e,9c8,b17,b24,b31,b3e,c53: RCX only, no return read; GUI slot 13.
    using Render=void(*)(void*);(*static_cast<Render**>(component))[13](component);
}
}
namespace leaf {
void Render_Campaign_UI_ABA(void* self) {
    auto* ui=static_cast<Render_UI_ABA*>(self);
    if(!ui->Mode || ui->Hidden || ui->Modal_Count>0 || !ui->Enabled) {if(ui->Commands) Position_Command_Components_SP(self);return;}
    Apply_Camera_Range_TD(ui->Scene->Camera);
    std::uint32_t matrix[12]{0x3f800000,0,0,0,0,0x3f800000,0,0,0,0,0x3f800000,0};Set_Matrix_And_Enable_SQ(matrix);
    float upper[2]{},lower[2]{};Credits_Screen_Bounds_RP(self,upper,lower);
    auto* bounds=ui->Mode==2?engine::graphics::Radar_Database().SpaceBounds:engine::graphics::Radar_Database().LandBounds;bounds[0]=lower[0];bounds[1]=lower[1];bounds[2]=upper[0];bounds[3]=upper[1];
    Update_Radar_Bounds_QK(engine::graphics::Radar_Field<void,0x0>(),lower,upper);
    for(auto* node=ui->Components->Left;node!=ui->Components;) {
        Render_Component_ABA(node->Component);
        if(!node->Right->Nil) {node=node->Right;while(!node->Left->Nil) node=node->Left;}
        else {auto* parent=node->Parent;while(!parent->Nil && node==parent->Right) {node=parent;parent=parent->Parent;}node=parent;}
    }
    auto* state=engine::graphics::Galactic_Camera<UI_State_ABA>();
    if(state->Kind==1 || state->Kind==2) leaf::Float_3c_If_Int_44_Nonzero_AD(state);
    else if(state->Kind==3) {
        if(ui->Mode==1 && ui->Enabled && !static_cast<UI_Player_ABA*>(Current_Pointer(::players::Primary_Field<void>()))->Observer && !ui->Hint_Disabled) {
            if(!ui->Hint_A || !ui->Hint_B || !ui->Hint_C) Populate_Object_Tooltip_AAO(self,ui->Hint_Object,1);
            else {Render_Component_ABA(ui->Hint_B);Render_Component_ABA(ui->Hint_A);Render_Component_ABA(ui->Hint_C);for(std::int32_t i=0;i<ui->Hint_Count;++i) Render_Component_ABA(ui->Hint_Items[i]);}
        } else Destroy_Owned_Text_Buttons_WI(self);
    }
    if(ui->Commands) Position_Command_Components_SP(self);
    if(ui->Lines && ui->Lines_Count>0) Render_GUI_Lines_OA(self);
    else {
        // signature from call site 1402ff88a: no argument registers defined after prior calls, AL tested.
        using Suppress=bool(*)();auto fn=*engine::ui::Game_Callback_Field<Suppress>(0x140b311e0);
        if(!fn || !fn()) for(std::int32_t i=0;i<ui->Extra_Count;++i) Render_Component_ABA(ui->Extra_Items[i]);
    }
    if(ui->Objectives && !ui->Hidden && ui->Modal_Count<=0 && ui->Enabled) {
        auto* currentState=engine::graphics::Galactic_Camera<UI_State_ABA>();
        if(ui->Mode!=1 || !currentState || currentState->Kind!=3) {
            if(!ui->Objective_Count) Rebuild_Objective_Panel_ZG(self,0);
            else {Render_Component_ABA(ui->Objective_Header);for(std::int32_t i=0;i<ui->Objective_Count;++i) Render_Component_ABA(ui->Objective_Items[i]);}
        }
    }
    if(!ui->Hidden && ui->Modal_Count<=0) for(std::int32_t i=0;i<ui->Row_Count;++i) Render_Component_ABA(ui->Rows[i].Component);
    if((ui->Mode!=1 || ui->Enabled) && (static_cast<std::uint32_t>(ui->Mode-2)>1 || ui->Modal_Count<=0)) for(auto* button:ui->Buttons) Render_Component_ABA(button);
    Render_Component_List_2940_ES(self);Render_Component_List_2958_ES(self);
    if(ui->Targeting==1) {
        if(ui->Target->Flags&2) Reset_Tactical_Components_PT(self);
        float origin[4];float direction[4];
        Camera_Pixel_Ray_RY(ui->Scene,_mm_cvttss_si32(_mm_set_ss(ui->MouseX)),_mm_cvttss_si32(_mm_set_ss(ui->MouseY)),origin,direction);
        const float dx=ui->TargetX-origin[0],dy=ui->TargetY-origin[1];
        const float distance=std::sqrt(dx*dx+dy*dy);
        if(distance>150.0f) Reset_Tactical_Components_PT(self);
        else {
            void* button=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x278));
            auto value=Update_Ability_Button_WO(self,button,ui->Target,ui->Primary,0);if(value==0.0f) value=1.0f;
            // signature from call sites 1402ffabf/1402ffb07: RCX component, XMM1 float, R8D zero; GUI slot 30.
            using Set=void(*)(void*,float,std::uint32_t);(*static_cast<Set**>(ui->Ability_A))[30](ui->Ability_A,value,0);
            if(ui->Secondary) {value=Update_Ability_Button_WO(self,button,ui->Target,ui->Secondary,1);if(value==0.0f) value=1.0f;(*static_cast<Set**>(ui->Ability_B))[30](ui->Ability_B,value,0);}
        }
        Render_Component_ABA(ui->Ability_A);Render_Component_ABA(ui->Ability_Label_A);Render_Component_ABA(ui->Ability_B);Render_Component_ABA(ui->Ability_Label_B);
    }
    Position_Target_Tooltip_SK(self);Position_Fleet_Hint_SW(self);
    void* camera=(*engine::modes::Manager_Field<UI_Mode_ABA*,0x38>())->Camera;
    if(camera) for(auto* node=ui->Labels->Next;node!=ui->Labels;) {
        if(!node->Component) {
            auto* next=node->Next;node->Previous->Next=next;node->Next->Previous=node->Previous;--ui->Label_Count;game_stl::Tidy(&node->Name);reimpl::original<void(*)(void*,std::uint64_t)>(0x140769c94)(node,0x50);node=next;
        } else {
            float position[2]{};bool front=false;Project_World_Point_BW(camera,node->World,&position[0],&position[1],&front);
            // signature from call site 1402ffbf8: RCX component, EDX byte flag, no return read; GUI slot 15.
            using Show=void(*)(void*,std::uint8_t);(*static_cast<Show**>(node->Component))[15](node->Component,front);
            if(front!=true) {position[0]=position[0]*ui->ScaleX+node->OffsetX;position[1]=position[1]*ui->ScaleY+node->OffsetY;Set_Component_Position_OQ(node->Component,position,nullptr,1);Render_Component_ABA(node->Component);}
            node=node->Next;
        }
    }
}
REIMPL_REPLACE(0x1402ff5a0,leaf::Render_Campaign_UI_ABA);
}

namespace {
struct Refit_ABA {std::uint8_t Pad[0x28];std::uint8_t Listener[0x38];game_stl::Vector<void*> Types;game_stl::Vector<void*> Units;game_stl::Vector<std::int32_t> Indices;std::uint8_t Pada8[0x40];void* Definition;void* Context;std::uint8_t Padf8[0x28];void* Fleet;};
struct Refit_Context_ABA {std::uint8_t Pad[0x28];void* Parent;};
struct Refit_Parent_ABA {std::uint8_t Pad[0x50];void* Manager;};
struct Refit_Manager_ABA {std::uint8_t Pad[0x38];void* Units;};
struct Refit_Budget_ABA {std::uint8_t Pad[0x88];void* Budget;};
struct Refit_Weight_ABA {std::uint32_t Index;float Weight;};
struct Refit_TLS_ABA {std::uint8_t Pad[0xd4];std::int32_t Epoch;};
struct Refit_Event_ABA {void* Vtable;std::uint32_t Base_Id;std::uint8_t Padc[4];std::uint64_t LinkA,LinkB;std::int32_t Kind,Player,Flags;std::uint8_t Pad2c[4];Dynamic_List_ABA List;std::uint32_t IdA,IdB,IdC,IdD,IdE,IdF,Operation;std::uint8_t Tail[4];};
static_assert(offsetof(Refit_ABA,Listener)==0x28);
static_assert(offsetof(Refit_ABA,Types)==0x60);
static_assert(offsetof(Refit_ABA,Units)==0x78);
static_assert(offsetof(Refit_ABA,Indices)==0x90);
static_assert(offsetof(Refit_ABA,Definition)==0xe8);
static_assert(offsetof(Refit_ABA,Context)==0xf0);
static_assert(offsetof(Refit_ABA,Fleet)==0x120);
static_assert(offsetof(Refit_Context_ABA,Parent)==0x28);
static_assert(offsetof(Refit_Parent_ABA,Manager)==0x50);
static_assert(offsetof(Refit_Manager_ABA,Units)==0x38);
static_assert(offsetof(Refit_Budget_ABA,Budget)==0x88);
static_assert(offsetof(Refit_TLS_ABA,Epoch)==0xd4);
static_assert(offsetof(Refit_Event_ABA,Base_Id)==8);
static_assert(offsetof(Refit_Event_ABA,LinkA)==0x10);
static_assert(offsetof(Refit_Event_ABA,LinkB)==0x18);
static_assert(offsetof(Refit_Event_ABA,Kind)==0x20);
static_assert(offsetof(Refit_Event_ABA,Player)==0x24);
static_assert(offsetof(Refit_Event_ABA,Flags)==0x28);
static_assert(offsetof(Refit_Event_ABA,List)==0x30);
static_assert(offsetof(Refit_Event_ABA,IdA)==0x48);
static_assert(offsetof(Refit_Event_ABA,IdB)==0x4c);
static_assert(offsetof(Refit_Event_ABA,IdC)==0x50);
static_assert(offsetof(Refit_Event_ABA,IdD)==0x54);
static_assert(offsetof(Refit_Event_ABA,IdE)==0x58);
static_assert(offsetof(Refit_Event_ABA,IdF)==0x5c);
static_assert(offsetof(Refit_Event_ABA,Operation)==0x60);
static_assert(sizeof(Refit_Event_ABA)==0x68);
void* Refit_Unit_ABA(void* wrapper) {return ::engine::lua::Wrapped_Object_Value<void*>(wrapper);}
void Refit_Erase_ABA(game_stl::Vector<void*>& vector,std::size_t index) {
    auto* last=vector.Last;
    for(auto* next=vector.First+index+1;next!=last;++next) {
        if(next[-1]!=*next) {if(next[-1]) Stat_Ref_ABA(next[-1],1);next[-1]=*next;if(*next) Stat_Ref_ABA(*next,0);}
    }
    last=vector.Last;if(last[-1]) {Stat_Ref_ABA(last[-1],1);last=vector.Last;}vector.Last=last-1;
}
void Refit_Copy_Default_ABA(Refit_Event_ABA& event,const Refit_Event_ABA& from) {
    event.Base_Id=from.Base_Id;event.LinkA=from.LinkA;event.LinkB=from.LinkB;event.Kind=from.Kind;event.Player=from.Player;event.Flags=from.Flags;
    Free_Dynamic_List_ABA(event.List);event.List.Data=nullptr;event.List.Count=0;event.List.Capacity=from.List.Capacity;
    const auto capacity=static_cast<std::int32_t>(event.List.Capacity<<1)>>1;
    if(capacity) {
        const auto bytes=static_cast<std::size_t>(capacity)*4;
        if(event.List.Capacity&0x80000000) {auto heap=(*reimpl::at<HANDLE(WINAPI*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();event.List.Data=(*reimpl::at<void*(WINAPI*)(HANDLE,DWORD,SIZE_T)>(reimpl::Import::KERNEL32_HeapAlloc))(heap,0,bytes);}
        else event.List.Data=reimpl::original<void*(*)(std::size_t)>(0x140769c9c)(bytes);
        for(std::int32_t i=0;i<static_cast<std::int32_t>(from.List.Count);++i) static_cast<std::uint32_t*>(event.List.Data)[i]=static_cast<std::uint32_t*>(from.List.Data)[i];
        event.List.Count=from.List.Count;
    }
    event.IdA=from.IdA;event.IdB=from.IdB;event.IdC=from.IdC;event.IdD=from.IdD;event.IdE=from.IdE;event.IdF=from.IdF;event.Operation=from.Operation;
}
}
namespace leaf {
void Refit_Task_Units_ABA(void* self,float budget,void* planet,std::int32_t** counts,float scale,std::int32_t divisor) {
    auto* task=static_cast<Refit_ABA*>(self);
    auto** tls=reinterpret_cast<Refit_TLS_ABA**>(__readgsqword(0x58));
    auto* guard=reimpl::at<std::int32_t>(0x140b3a868);
    if(*guard>tls[*reimpl::at<std::uint32_t>(0x140b3b9a0)]->Epoch) {
        reimpl::original<void(*)(std::int32_t*)>(0x14076a054)(guard);
        if(*guard==-1) {reimpl::original<std::int32_t(*)(void*)>(0x140769ee4)(reimpl::at<void>(0x1407f98b0));reimpl::original<void(*)(std::int32_t*)>(0x140769ff4)(guard);}
    }
    auto* weights=reimpl::at<game_stl::Vector<Refit_Weight_ABA>>(0x140b3a850);
    if(weights->Last!=weights->First) weights->Last=weights->First;
    auto* context=static_cast<Refit_Context_ABA*>(Get_Target_Child_Value_UB(task->Context));
    auto* manager=static_cast<Refit_Manager_ABA*>(static_cast<Refit_Parent_ABA*>(context->Parent)->Manager);
    for(std::uint32_t i=0;i<task->Indices.size();++i) {
        const auto id=task->Indices.First[i];
        const auto count=(*counts)[id];
        const auto existing=Pointer_Table_Item_Field_18_Entry(task->Definition,id);
        const float weight=(static_cast<float>(count)/static_cast<float>(divisor)+1.0f)-static_cast<float>(existing)/scale;
        if(!(0.0f>=weight)) {
            Refit_Weight_ABA entry{i,(weights->First==weights->Last?0.0f:weights->Last[-1].Weight)+weight};
            if(weights->Last==weights->End) Insert_Qword_SU(weights,weights->Last,&entry);else *weights->Last++=entry;
        }
    }
    while(budget<0.0f) {
        std::uint32_t choice=0;
        auto n=static_cast<std::uint32_t>(weights->Last-weights->First);
        if(n && !(0.0f>=weights->First[n-1].Weight)) {
            const double draw=leaf_h::Random_Float_Between(0.0f,weights->First[n-1].Weight);
            n=static_cast<std::uint32_t>(weights->Last-weights->First);
            std::uint32_t lo=0,hi=n-1,selected=n-1;
            for(;;) {
                const auto mid=(lo+hi)>>1;
                const double previous=mid?weights->First[mid-1].Weight:0.0;
                if(previous>=draw) {if(!mid) {selected=0;break;}hi=mid-1;}
                else {if(!(draw>static_cast<double>(weights->First[mid].Weight))) {selected=mid;break;}if(mid>=n-1) break;lo=mid+1;}
            }
            choice=weights->First[selected].Index;
        }
        if(choice>=task->Types.size()) return;
        void* type=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x28>(task->Types.First[choice]));
        std::uint32_t index=0;void* location=nullptr;
        for(;;++index) {
            if(index>=task->Units.size()) return;
            location=static_cast<Task_Object_ABA*>(Refit_Unit_ABA(task->Units.First[index]))->Planet;
            if(location==planet || (task->Fleet && location==Refit_Unit_ABA(task->Fleet) && static_cast<Task_Object_ABA*>(location)->Planet==planet)) {
                if(Resolve_Object_Type_BX(Refit_Unit_ABA(task->Units.First[index]))==type) break;
            }
        }
        if(location!=planet) {
            Refit_Event_ABA event;Construct_FleetManagementEvent_Entry(&event);
            auto* unit=static_cast<Task_Object_ABA*>(Refit_Unit_ABA(task->Units.First[index]));
            auto* fleet=static_cast<Task_Object_ABA*>(Refit_Unit_ABA(task->Fleet));
            Set_Object_Reference_Ids(&event,static_cast<Task_Object_ABA*>(planet)->Id,fleet->Id,unit->Id,2,0,0x3fffff,0x3fffff);
            event.Player=static_cast<Player_Id_ABA*>(reimpl::original<void*(*)(void*)>(0x1405f7020)(task->Context))->Id;FleetManagementEvent_Execute_AAU(&event);
            Refit_Event_ABA empty;Construct_FleetManagementEvent_Entry(&empty);Refit_Copy_Default_ABA(event,empty);empty.List.VTable=reimpl::at<void>(0x1407ff900);Free_Dynamic_List_ABA(empty.List);
            unit=static_cast<Task_Object_ABA*>(Refit_Unit_ABA(task->Units.First[index]));
            Set_Object_Reference_Ids(&event,static_cast<Task_Object_ABA*>(planet)->Id,0x3fffff,unit->Id,0,0,0x3fffff,0x3fffff);
            event.Player=static_cast<Player_Id_ABA*>(reimpl::original<void*(*)(void*)>(0x1405f7020)(task->Context))->Id;FleetManagementEvent_Execute_AAU(&event);
            event.List.VTable=reimpl::at<void>(0x1407ff900);Free_Dynamic_List_ABA(event.List);
        }
        budget+=static_cast<float>(static_cast<std::int32_t>(Get_Type_Cost_VS(type,nullptr)));
        void* units=manager->Units;auto** table=*static_cast<void***>(units);
        void* unit=Refit_Unit_ABA(task->Units.First[index]);
        // signature from call site 1406d0de4: RCX manager, RDX unit, no return consumed; slot 19.
        reinterpret_cast<void(*)(void*,void*)>(table[19])(units,unit);
        unit=Refit_Unit_ABA(task->Units.First[index]);
        auto* listener=self?task->Listener:nullptr;
        Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),unit?static_cast<std::uint8_t*>(unit)+0x38:nullptr,listener,0x1b);
        unit=Refit_Unit_ABA(task->Units.First[index]);
        Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),unit?static_cast<std::uint8_t*>(unit)+0x38:nullptr,listener,0x10);
        Refit_Erase_ABA(task->Units,index);Refit_Erase_ABA(task->Types,choice);
        auto* erased=task->Indices.First+choice;std::memmove(erased,erased+1,static_cast<std::size_t>(task->Indices.Last-erased-1)*4);--task->Indices.Last;
        const auto cost=Get_Type_Cost_VS(type,nullptr);
        reimpl::original<void(*)(void*,float)>(0x140691930)(static_cast<Refit_Budget_ABA*>(task->Context)->Budget,static_cast<float>(static_cast<std::int32_t>(cost)));
    }
}
REIMPL_REPLACE(0x1406d0680,leaf::Refit_Task_Units_ABA);
}

namespace {
struct Movement_Group_ABA {std::uint8_t Pad[0x40];float Destination[3];std::uint8_t Pad4c[0x18];std::int32_t Formation;std::uint8_t Pad68[0x35];std::uint8_t Preserve_Speed;std::uint8_t Pad9e[0x12];std::uint32_t Last_Frame;};
struct Movement_Object_ABA {std::uint8_t Pad[0x50];std::uint32_t Id;std::uint8_t Pad54[0x24];float Position[3];std::uint8_t Pad84[8];float Heading;std::uint8_t Pad90[0x18];void* Locomotor;std::uint8_t Padb0[0x1e8];void* Type;};
struct Movement_Locomotor_ABA {std::uint8_t Pad[0xec];float Speed;};
struct Movement_Flags_ABA {std::uint8_t Pad[0x48];std::uint32_t Flags;};
struct Movement_Order_ABA {float Position[3];std::uint32_t ZeroC;std::uint64_t Zero10,Sentinel18;std::uint32_t Sentinel20,One;void* Target;std::uint64_t Zero30;std::uint32_t Intercept;float Value3c,Value40,Value44;std::uint32_t Value48,Mask,Zero50,Sentinel54,Frame,Zero5c;std::uint8_t Flags[4];std::uint8_t Tail[4];};
static_assert(offsetof(Movement_Group_ABA,Destination)==0x40);
static_assert(offsetof(Movement_Group_ABA,Formation)==0x64);
static_assert(offsetof(Movement_Group_ABA,Preserve_Speed)==0x9d);
static_assert(offsetof(Movement_Group_ABA,Last_Frame)==0xb0);
static_assert(offsetof(Movement_Object_ABA,Id)==0x50);
static_assert(offsetof(Movement_Object_ABA,Position)==0x78);
static_assert(offsetof(Movement_Object_ABA,Heading)==0x8c);
static_assert(offsetof(Movement_Object_ABA,Locomotor)==0xa8);
static_assert(offsetof(Movement_Object_ABA,Type)==0x298);
static_assert(offsetof(Movement_Locomotor_ABA,Speed)==0xec);
static_assert(offsetof(Movement_Flags_ABA,Flags)==0x48);
static_assert(offsetof(Movement_Order_ABA,Position)==0x0);
static_assert(offsetof(Movement_Order_ABA,ZeroC)==0xc);
static_assert(offsetof(Movement_Order_ABA,Zero10)==0x10);
static_assert(offsetof(Movement_Order_ABA,Sentinel18)==0x18);
static_assert(offsetof(Movement_Order_ABA,Sentinel20)==0x20);
static_assert(offsetof(Movement_Order_ABA,One)==0x24);
static_assert(offsetof(Movement_Order_ABA,Target)==0x28);
static_assert(offsetof(Movement_Order_ABA,Zero30)==0x30);
static_assert(offsetof(Movement_Order_ABA,Intercept)==0x38);
static_assert(offsetof(Movement_Order_ABA,Value3c)==0x3c);
static_assert(offsetof(Movement_Order_ABA,Value40)==0x40);
static_assert(offsetof(Movement_Order_ABA,Value44)==0x44);
static_assert(offsetof(Movement_Order_ABA,Value48)==0x48);
static_assert(offsetof(Movement_Order_ABA,Mask)==0x4c);
static_assert(offsetof(Movement_Order_ABA,Zero50)==0x50);
static_assert(offsetof(Movement_Order_ABA,Sentinel54)==0x54);
static_assert(offsetof(Movement_Order_ABA,Frame)==0x58);
static_assert(offsetof(Movement_Order_ABA,Zero5c)==0x5c);
static_assert(offsetof(Movement_Order_ABA,Flags)==0x60);

static_assert(sizeof(Movement_Order_ABA)==0x68);
void* Movement_Object_At_ABA(void* group) {return leaf_h::Pointer_Span_At_Or_Null(static_cast<leaf_h::PointerSpanOwner*>(group),0);}
void Movement_Clear_ABA(void* object) {static_cast<LocomotorDataPackClass*>(static_cast<Movement_Object_ABA*>(object)->Locomotor)->LocomotorDataPackClass::Clear_Queued_Elements(nullptr,0);}
void Movement_Remove_ABA(void* manager,void* object) {leaf::Apply_Mask_When_Object_Matches_Entry(manager,object);}
}
namespace leaf {
void Issue_Group_Movement_ABA(void* self,void* wrappers,void* settings,float duration) {
    auto* input=static_cast<game_stl::Vector<void*>*>(wrappers);
    if(input->First==input->Last) return;
    auto* group=static_cast<Movement_Group_ABA*>(self);
    auto* order=static_cast<Movement_Order_ABA*>(settings);
    void* game=*engine::modes::Manager_Field<void*,0x38>();
    // signature from call site 1405d4790: RCX game, incoming RDX/R8 and XMM3 duration retained. Rule 14: RDX/R8 are arguments; XMM3 is position 4.
    using Manager=void*(*)(void*,void*,void*,float);
    void* manager=(*static_cast<Manager**>(game))[71](game,wrappers,settings,duration);
    game_stl::Vector<void*> active{},remaining{};
    for(std::uint32_t i=0;i<input->size();++i) {
        void* wrapper=input->First[i];if(!wrapper) continue;
        auto* flags=static_cast<Movement_Flags_ABA*>(foundation::Last_Movement_Command(wrapper));
        if(flags->Flags&0x40 || static_cast<std::int32_t>(foundation::Formation_Member_Count(wrapper))!=1) continue;
        void* object=Movement_Object_At_ABA(wrapper);if(!object) continue;
        if(active.Last==active.End) Insert_Qword_SV(&active,active.Last,&wrapper);else *active.Last++=wrapper;
        if(manager) {
            void* behavior=Interface_ABA(object,1);float position[4];
            // signature from call site 1405d4871: RCX behavior, RDX output; R8 is the vtable scratch, RAX output used.
            using Position=const float*(*)(void*,float*);const auto* point=(*static_cast<Position**>(behavior))[61](behavior,position);
            Set_Object_Position_Pair(object,point);
        }
    }
    if(active.First!=active.Last) {
        float position[4];float* facing;
        if(group->Formation==3) {
            Movement_Order_ABA copy;std::memcpy(&copy,order,0x64);
            copy.Intercept=Compute_Group_Intercept_Frame_WP(self,&active,order->Target);
            facing=Group_Formation_Placement_XV(self,position,&active,&copy,&remaining);
        } else facing=Position_Formation_Orders_WP(self,position,&active,settings);
        auto* direction=engine::modes::Formation_Sort_State().Direction;direction[0]=facing[0];direction[1]=facing[1];direction[2]=facing[2];
        float magnitude=std::sqrt(direction[1]*direction[1]+direction[0]*direction[0]+direction[2]*direction[2]);
        if(magnitude>0.0f) {const float inv=1.0f/magnitude;direction[0]*=inv;direction[1]*=inv;direction[2]*=inv;}
        const auto count=active.size();
        Sort_Pointers_By_Callback_VP(active.First,active.Last,static_cast<std::int64_t>(count),engine::modes::Compare_Formation_Projection);
        const auto now=*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>();std::uint32_t delay=0;
        game_stl::Vector<std::uint32_t> frames{};
        for(std::uint32_t i=0;i<count;++i) {
            void* object=Movement_Object_At_ABA(active.First[i]);
            const auto frame=order->Flags[3]?now+delay:now;
            if(frames.Last==frames.End) Insert_Dword_Reallocate_TA(&frames,frames.Last,&frame);else *frames.Last++=frame;
            if(frame==now) {Movement_Clear_ABA(object);Movement_Remove_ABA(manager,object);}
            else leaf_ea::Ensure_Entry_Then_Apply_Mask(manager,object,static_cast<std::int32_t>(frame));
            delay+=*engine::config::Game_Constants_Field<std::uint32_t,0x13fc>();
        }
        const auto remainderCount=remaining.size();
        for(std::uint32_t i=0;i<remainderCount;++i) {void* wrapper=remaining.First[i];void* object=Movement_Object_At_ABA(wrapper);Movement_Clear_ABA(object);Movement_Remove_ABA(manager,object);Update_Object_Movement_Mask_US(manager,object,1);Update_Group_Movement_AAS(wrapper);}
        for(std::uint32_t i=0;i<count;++i) {
            void* wrapper=active.First[i];auto* object=static_cast<Movement_Object_ABA*>(Movement_Object_At_ABA(wrapper));
            if(!group->Preserve_Speed) {
                float speed=collision::Collision_Type_Speed(object->Type,object);
                if(duration>0.0f) {
                    const float ratio=Estimate_Travel_Time_QM(self,object,group->Destination)/duration;
                    const float factor=0.0f>ratio?0.0f:(1.0f<ratio?1.0f:ratio); // MINSS selects ratio on unordered comparison.
                    speed*=factor;const auto minimum=*engine::config::Game_Constants_Field<float,0x1554>();speed=minimum>speed?minimum:speed; // MAXSS selects speed on unordered comparison.
                }
                ::tiny::Set_Float_Field<0x21c>(wrapper,speed);
            }
            auto frame=frames.First[i];
            if(frame==now) Update_Object_Movement_Mask_US(manager,object,1);
            else {
                std::uint32_t previousFrame=now;
                const bool hasFrame=leaf_ea::Get_Last_Id_For_Object(manager,object,reinterpret_cast<std::int32_t*>(&previousFrame));
                float destination[3]{object->Position[0],object->Position[1],object->Position[2]};
                const bool hasPosition=leaf::Find_Triple_By_Id_KA_Entry(manager,object->Id,static_cast<std::int32_t>(previousFrame),destination);
                if(hasFrame && hasPosition && previousFrame && previousFrame<frame && previousFrame>=now) {
                    float prior[4]{destination[0],destination[1],destination[2]};
                    leaf::Find_Triple_By_Id_KA_Entry(manager,object->Id,static_cast<std::int32_t>(previousFrame-1),prior);
                    float tangent[2]{destination[0]-prior[0],destination[1]-prior[1]};
                    float speed=std::sqrt(tangent[0]*tangent[0]+tangent[1]*tangent[1]);
                    const float length=std::sqrt(tangent[1]*tangent[1]+tangent[0]*tangent[0]);
                    if(static_cast<double>(length)>0.0) {const float inv=1.0f/length;tangent[0]*=inv;tangent[1]*=inv;}
                    if(tangent[1]*tangent[1]+tangent[0]*tangent[0]==0.0f) {
                        float angle=((3.1415927410125732f*2.0f)/360.0f)*object->Heading;
                        std::uint32_t bits;std::memcpy(&bits,&angle,4);
                        const bool large=(bits&0x7f800000)>0x1d000000;
                        tangent[1]=large?foundation::Sine(angle):angle;
                        tangent[0]=large?foundation::Cosine(angle):1.0f;
                        speed=static_cast<Movement_Locomotor_ABA*>(object->Locomotor)->Speed;
                    }
                    Add_Projected_Movement_TL(wrapper,previousFrame,frame-previousFrame,destination,tangent,speed,1);frame=previousFrame;
                }
                Movement_Order_ABA next;
                next.Position[0]=destination[0];next.Position[1]=destination[1];next.Position[2]=destination[2];next.ZeroC=0;
                next.Zero10=0;next.Sentinel18=0x5d5e0b6b5d5e0b6bULL;next.Sentinel20=0x5d5e0b6b;next.One=1;next.Target=nullptr;next.Zero30=0;next.Intercept=0;next.Value3c=0.0f;next.Value40=0.0f;next.Value44=0.0f;next.Value48=0;next.Mask=0x3f;next.Zero50=0;next.Sentinel54=0x5d5e0b6b;next.Frame=frame;next.Zero5c=0;next.Flags[0]=1;next.Flags[1]=1;next.Flags[2]=0;next.Flags[3]=1;
                Append_Record104_UC(wrapper,&next);
            }
            Update_Group_Movement_AAS(wrapper);
        }
        const auto last=now+delay;if(group->Last_Frame<=last) group->Last_Frame=last;
        if(frames.First) game_stl::Deallocate_Bytes(frames.First,static_cast<std::uint64_t>(frames.End-frames.First)*4);
    }
    if(active.First) game_stl::Deallocate_Bytes(active.First,static_cast<std::uint64_t>(active.End-active.First)*8);
    if(remaining.First) game_stl::Deallocate_Bytes(remaining.First,static_cast<std::uint64_t>(remaining.End-remaining.First)*8);
}
REIMPL_REPLACE(0x1405d4730,leaf::Issue_Group_Movement_ABA);
}

namespace {
// MovingVsMovingCollisionClass, state-machine fields read/written by 1406814f0.
struct Moving_Collision_ABA {std::uint8_t Pad[0x38];std::uint32_t Ticket;std::uint8_t Pad3c[4];game_stl::Vector<Movement_Object_ABA*> Objects;std::uint8_t Pad58[0x18];std::uint32_t Expiry;std::uint8_t Pad74[4];std::int32_t State;std::uint32_t First,Second;float First_Speed,Second_Speed;std::uint8_t Pad8c[0x28];std::uint32_t Retry;std::uint8_t Padb8[5];std::uint8_t First_Ready,Second_Ready;};
static_assert(offsetof(Moving_Collision_ABA,Ticket)==0x38);
static_assert(offsetof(Moving_Collision_ABA,Objects)==0x40);
static_assert(offsetof(Moving_Collision_ABA,Expiry)==0x70);
static_assert(offsetof(Moving_Collision_ABA,State)==0x78);
static_assert(offsetof(Moving_Collision_ABA,First)==0x7c);
static_assert(offsetof(Moving_Collision_ABA,Second)==0x80);
static_assert(offsetof(Moving_Collision_ABA,First_Speed)==0x84);
static_assert(offsetof(Moving_Collision_ABA,Second_Speed)==0x88);
static_assert(offsetof(Moving_Collision_ABA,Retry)==0xb4);
static_assert(offsetof(Moving_Collision_ABA,First_Ready)==0xbd);
static_assert(offsetof(Moving_Collision_ABA,Second_Ready)==0xbe);
float Collision_Speed_ABA(Movement_Object_ABA* object) {return collision::Collision_Type_Speed(object->Type,object);}
bool Collision_Ticket_ABA(void* behavior,std::uint32_t ticket) {
    // signature from call site 140681ccf: RCX locomotor behavior, EDX ticket, AL tested; slot 56.
    using Ticket=bool(*)(void*,std::uint32_t);return (*static_cast<Ticket**>(behavior))[56](behavior,ticket);
}
}
namespace leaf {
void Update_Moving_Pair_State_ABA(void* self) {
    auto* state=static_cast<Moving_Collision_ABA*>(self);
    if(state->Expiry && state->Expiry<=*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()) {state->Expiry=0;reimpl::original<void(*)(void*)>(0x1405c6970)(self);state->State=0;}
    auto reset=[&](){state->State=0;};
    auto ready=[&](){return Check_Object_Pair_WH(self,0,0,0);}; // WH extra positions are don't-care forwarding parameters (rule 9).
    auto refresh=[&](){reimpl::original<void(*)(void*)>(0x14067f080)(self);};
    auto ids=[&](){return state->First!=0x3fffff && state->Second!=0x3fffff;};
    auto first=[&](){return static_cast<Movement_Object_ABA*>(collision::Find_Object_By_Id(Registry_ABA(),state->First));};
    auto second=[&](){return static_cast<Movement_Object_ABA*>(collision::Find_Object_By_Id(Registry_ABA(),state->Second));};
    auto intersect=[&](void* a,void* b){return Moving_Paths_Intersect_NR(a,b,*engine::config::Game_Constants_Field<float,0x14e0>(),0.0f);};
    auto select=[&](){if(!Select_Collision_Pair_PX(self)) return false;state->State=0;return true;};
    auto resolve=[&](std::uint32_t expected) {
        struct Dword_Output {std::uint32_t Value;std::uint8_t Padding[4];};
        struct Id_Output {std::int32_t Value;std::uint8_t Padding[4];};
        struct Flag_Output {std::uint8_t Value;std::uint8_t Padding[7];};
        Dword_Output reason,action;Id_Output firstId,secondId;Flag_Output allow;reason.Value=2;
        Resolve_Movement_Conflict_QT(self,&reason.Value,&firstId.Value,&secondId.Value,&action.Value,&allow.Value);return reason.Value==expected;
    };
    for(;;) switch(state->State) {
    case 0:
        if(state->Objects.size()>=2) {state->First=state->Objects.First[0]->Id;state->Second=state->Objects.First[1]->Id;state->First_Speed=0.0f;state->Second_Speed=0.0f;state->First_Ready=1;state->Second_Ready=1;}return;
    case 1: if(Update_Moving_Collision_WV(self)) return;break;
    case 2: {
        if(ready()) return;if(!ids() || !resolve(2)) {reset();return;}
        auto* a=first();auto* b=second();if(!a || !b) {reset();return;}
        refresh();state->First_Speed=Collision_Speed_ABA(a);state->Second_Speed=Movement_Alignment_Speed_QM(self,b,a);
        if(state->Second_Speed==0.0f) state->Second_Ready=1;
        if(Pair_Faces_Away_PI(self)) {state->State=8;return;}
        if(!select()) return;break;
    }
    case 3:
        if(ready()) return;if(Pair_Faces_Away_PI(self)) {state->State=8;return;}
        if(!ids()) {reset();return;} {auto* a=first();auto* b=second();if(!a || !b) {reset();return;}state->First_Speed=Collision_Speed_ABA(a);state->Second_Speed=Collision_Speed_ABA(b);}return;
    case 4: if(Update_Movement_Collision_WS(self)) return;break;
    case 5: {
        refresh();if(ready()) return;if(!ids()) {reset();return;}
        auto* a=first();auto* b=second();if(!a || !b) {reset();return;}
        state->First_Speed=Movement_Alignment_Speed_QM(self,a,b);state->Second_Speed=Collision_Speed_ABA(b);
        if(static_cast<std::uint8_t>(MovingVsMovingCollisionClass_Try_Clear_NV(self))) return;
        void* behavior=Interface_ABA(b,1);if(!behavior) {state->State=9;return;}
        if(!Collision_Ticket_ABA(behavior,state->Ticket)) state->State=8;return;
    }
    case 6: {
        if(ready()) return;if(!ids()) {reset();return;}
        auto* a=first();auto* b=second();if(!a || !b) {reset();return;}
        refresh();if(!resolve(6)) {reset();return;}
        state->First_Speed=Collision_Speed_ABA(a);
        state->Second_Speed=reimpl::original<bool(*)(void*,void*)>(0x1405c8900)(b,a)?Collision_Speed_ABA(b):Movement_Collision_Speed_PH(self,b,a);
        if(!intersect(a,b)) state->State=8;return;
    }
    case 7:
        refresh();if(ready()) return;if(!ids()) {reset();return;}
        {auto* a=first();auto* b=second();if(!a || !b) {reset();return;}state->First_Speed=Collision_Speed_ABA(a);state->Second_Speed=Collision_Speed_ABA(b);}return;
    case 8:case 9:return;
    case 10:if(Update_Pair_Facing_Speeds_WO(self)) return;break;
    case 11:if(Update_Collision_Speeds_WM(self,0,0,0)) return;break;
    case 12: {
        if(ready()) return;if(!ids()) {reset();return;}
        auto* a=first();auto* b=second();if(!a || !b) {reset();return;}
        refresh();state->First_Speed=Collision_Speed_ABA(a);state->Second_Speed=Movement_Collision_Speed_PH(self,b,a);
        if(state->Retry<=*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()) {const auto random=foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(),0,15);state->Retry=static_cast<std::uint32_t>(random)+*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()+30;reset();return;}
        if(!intersect(a,b)) state->State=8;return;
    }
    case 13: {
        if(!ids()) {reset();return;}auto* a=first();auto* b=second();if(!a || !b) {reset();return;}
        Swap_Locomotor_Queued_Paths(static_cast<GameObjectClass*>(static_cast<void*>(a)),static_cast<GameObjectClass*>(static_cast<void*>(b)));state->State=8;return;
    }
    case 14: {
        if(ready()) return;if(!ids()) {reset();return;}
        auto* a=first();auto* b=second();if(!a || !b) {reset();return;}
        refresh();state->First_Speed=Movement_Collision_Speed_PH(self,a,b);state->Second_Speed=Movement_Collision_Speed_PH(self,b,a);
        if(!intersect(a,b)) {state->State=8;return;}if(!select()) return;break;
    }
    case 15:if(Begin_Single_Peer_Collision_Path_AAT(self,0,0,0)) return;break;
    case 16: {
        if(ready()) return;if(!ids()) {reset();return;}
        auto* a=first();auto* b=second();if(!a || !b) {reset();return;}
        refresh();state->First_Speed=Collision_Speed_ABA(a);state->Second_Speed=0.0f;
        void* behavior=Interface_ABA(a,1);if(!behavior) return;
        std::uint32_t ticket[4]{};if(!Copy_Unused_Ticket_Record_KT(self,a,ticket)) return;
        if(!Collision_Ticket_ABA(behavior,state->Ticket)) state->State=8;return;
    }
    default:break; // Original polls the state again for values outside 0..16.
    }
}
REIMPL_REPLACE(0x1406814f0,leaf::Update_Moving_Pair_State_ABA);
}
