#include "game/modes/mode_vectors.hpp"
#include "game/foundation/scalar_one.hpp"
#include "game/ui/named_category_count.hpp"
#include "game/statics/static_templates.hpp"
#include "game/maps/markers.hpp"
#include "game/leaf/leaf_zx/leaf_api_zx.hpp"
#include "game/leaf/leaf_zv/leaf_api_zv.hpp"
#include "game/leaf/leaf_wd/leaf_api_wd.hpp"
#include "game/leaf/leaf_wt/leaf_api_wt.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "game/lua/lua_ag/leaf_api_lua_ag.hpp"
#include "game/lua/lua_am/leaf_api_lua_am.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
#include "game/lua/lua_ay/leaf_api_lua_ay.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/lua/lua_ai/leaf_api_lua_ai.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/lua/lua_an/leaf_api_lua_an.hpp"
#include "game/leaf/leaf_zc/leaf_api_zc.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include "game/leaf/leaf_aat/leaf_api_aat.hpp"
#include "game/leaf/leaf_vz/leaf_api_vz.hpp"
#include "game/leaf/leaf_aaa/leaf_api_aaa.hpp"
#include "game/leaf/leaf_yl/leaf_api_yl.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_oe/leaf_api_oe.hpp"
#include "game/leaf/leaf_ec/leaf_api_ec.hpp"
#include "game/audio/music_database.hpp"
#include "game/leaf/leaf_ed/leaf_api_ed.hpp"
#include "game/lua/lua_ba/leaf_api_lua_ba.hpp"
#include "game/lua/lua_bb/leaf_api_lua_bb.hpp"
#include "game/leaf/leaf_sc/leaf_api_sc.hpp"
#include "game/lua/lua_av/leaf_api_lua_av.hpp"
#include "game/leaf/leaf_aay/leaf_api_aay.hpp"
#include "game/lua/script/fog_reveal.hpp"
#include "game/leaf/leaf_wf/leaf_api_wf.hpp"
#include "game/leaf/leaf_wg/leaf_api_wg.hpp"
#include "game/leaf/leaf_wj/leaf_api_wj.hpp"
#include "game/leaf/leaf_vy/leaf_api_vy.hpp"
#include "game/leaf/leaf_wn/leaf_api_wn.hpp"
#include "game/lua/lua_ax/leaf_api_lua_ax.hpp"
#include "game/lua/lua_ae/leaf_api_lua_ae.hpp"
#include "game/lua/lua_aj/leaf_api_lua_aj.hpp"
#include "game/ui/modal_state.hpp"
#include "game/leaf/leaf_xa/leaf_api_xa.hpp"
#include "game/lua/script/discrete_distribution.hpp"
#include "game/lua/lua_aw/leaf_api_lua_aw.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/lua/lua_au/leaf_api_lua_au.hpp"
#include "game/lua/lua_bc/leaf_api_lua_bc.hpp"
#include "game/leaf/leaf_wk/leaf_api_wk.hpp"
#include "game/leaf/leaf_ws/leaf_api_ws.hpp"
#include "game/leaf/leaf_wu/leaf_api_wu.hpp"
#include "game/leaf/leaf_tv/leaf_api_tv.hpp"
#include "game/lua/lua_az/leaf_api_lua_az.hpp"
#include "game/lua/lua_au/leaf_api_lua_au.hpp"
#include "game/lua/lua_ac/leaf_api_lua_ac.hpp"
#include "game/lua/script/weighted_type_list.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/lua/script/game_commands.hpp"
#include "game/lua/script/user_value.hpp"
#include "game/lua/script/startup_builtins.hpp"
#include "game/lua/script/type_wrapper.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/lua/cleanup.hpp"
#include "game/leaf/leaf_ww/leaf_api_ww.hpp"
#include "game/leaf/leaf_yn/leaf_api_yn.hpp"
#include "game/leaf/leaf_yk/leaf_api_yk.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/leaf/leaf_wr/leaf_api_wr.hpp"
#include "game/leaf/leaf_ze/leaf_api_ze.hpp"
#include "game/leaf/leaf_ne/leaf_api_ne.hpp"
#include "game/leaf/leaf_nk/leaf_api_nk.hpp"
#include <array>
#include "game/lua/script/production_command.hpp"
#include "game/lua/script/find_commands.hpp"
#include "game/lua/script/blocking_status.hpp"
#include "game/foundation/type_directory.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_xc/leaf_api_xc.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_wj/leaf_api_wj.hpp"
#include "game/leaf/leaf_wn/leaf_api_wn.hpp"
#include "game/leaf/leaf_wo/leaf_api_wo.hpp"
#include "game/leaf/leaf_wq/leaf_api_wq.hpp"
#include "game/leaf/leaf_wv/leaf_api_wv.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
// LuaScriptClass: 0x140546c76 gates command registration on this byte.
struct Script_XC { std::uint8_t Padding[0x122]; std::uint8_t Register_Commands; };
static_assert(offsetof(Script_XC, Register_Commands) == 0x122);
// LuaUserVar and LuaMemberFunctionWrapper: fields written by the registration
// blocks and constructor 0x140249c20. Derived RTTI is listed at each call below.
struct Command_XC {
    void* Vtable;
    std::uint32_t References;
    std::uint32_t Padding;
    void* Members;
    void* Context;
    std::uint32_t Type;
    std::uint32_t Tail;
};
static_assert(sizeof(Command_XC) == 0x28);
static_assert(offsetof(Command_XC, Vtable) == 0);
static_assert(offsetof(Command_XC, References) == 8);
static_assert(offsetof(Command_XC, Padding) == 0xc);
static_assert(offsetof(Command_XC, Members) == 0x10);
static_assert(offsetof(Command_XC, Context) == 0x18);
static_assert(offsetof(Command_XC, Type) == 0x20);
static_assert(offsetof(Command_XC, Tail) == 0x24);

}
namespace leaf {
void Register_Core_Game_Lua_Commands_XC(void* self){
    if(!static_cast<Script_XC*>(self)->Register_Commands)return;
    // 0x140546cdc: _ProduceObject / .?AVProduceObjectClass@@
    engine::lua::Publish_Produce_Command(self);
    // 0x140546d05: FindPlanet
    engine::lua::Publish_Find_Command(self,engine::lua::Find_Command::Planet,"FindPlanet");
    // 0x140546d2e: FindTarget
    engine::lua::Publish_Find_Command(self,engine::lua::Find_Command::Target,"FindTarget");
    // 0x140546d5e: BlockForever
    engine::lua::Publish_Block_Forever(self);
    // 0x140546dad: _FindStageArea / .?AVFindStageAreaClass@@
    engine::lua::Publish_Find_Command(self,engine::lua::Find_Command::StageArea,"_FindStageArea");
    // 0x140546dfc: EvaluatePerception / .?AVEvaluatePerceptionClass@@
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::EvaluatePerception);
    // 0x140546e4b: GiveDesireBonus / .?AVGiveDesireBonusClass@@
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::GiveDesireBonus);
    // 0x140546e9a: GetNextStarbaseType / .?AVGetNextStarbaseTypeClass@@
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::NextStarbase);
    // 0x140546ee9: GetNextGroundbaseType / .?AVGetNextGroundbaseTypeClass@@
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::NextGroundbase);
    // 0x140546f28: WaitForGroundbase / .?AVWaitForGroundbaseClass@@
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::WaitGroundbase);
    // 0x140546f67: WaitForStarbase / .?AVWaitForStarbaseClass@@
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::WaitStarbase);
    // 0x140546fb6: EvaluateTypeList / .?AVEvaluateTypeListClass@@
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::EvaluateTypeList);
    // 0x140546fe6: WeightedTypeList
    engine::lua::Publish_Weighted_Type_List(self);
    // 0x140547035: FindDeadlyEnemy / .?AVFindDeadlyEnemyClass@@
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::FindDeadlyEnemy);
    // 0x14054705e: Find_First_Object
    engine::lua::Publish_Find_Command(self,engine::lua::Find_Command::Planet,"Find_First_Object");
    // 0x1405470ad: Purge_Goals / .?AVPurgeGoalsClass@@
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::PurgeGoals);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::ApplyMarkup);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::FindPath);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::StoryEvent);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::EvaluateGalactic);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::IsCampaign);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::FindNearest);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::MostDefended);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::ProjectRange);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::Reinforce);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::FindObjectType);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::Spawn);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::FindHint);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::PointCamera);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::StoryPlot);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::StoryFlag);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::RetryDialog);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::GameMessage);
    engine::lua::Publish_Distribution(self);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::OppositeShield);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::FadeOn);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::FadeOff);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::LetterBoxOn);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::LetterBoxOff);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::LetterBoxIn);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::LetterBoxOut);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::FadeScreenIn);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::FadeScreenOut);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::ScrollCameraTo);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::CameraToFollow);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::ZoomCamera);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::RotateCameraBy);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::RotateCameraTo);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::LockControls);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::SuspendAI);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::FindAllObjects);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::FindPlayer);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::Nebula);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::IonStorm);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::AsteroidField);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::FogOfWar);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::PlayLightning);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::AssembleFleet);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::FindAllHints);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::StartCinematicCamera);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::EndCinematicCamera);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::SetCinematicTargetKey);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::TransitionCinematicTargetKey);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::SetCinematicCameraKey);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::TransitionCinematicCameraKey);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::TransitionToTacticalCamera);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::CinematicZoom);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::CinematicTransport);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::HideObject);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::HideSubObject);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::NearestSpaceField);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::EnableFog);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::PromoteSpaceLayer);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::PlayBinkMovie);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::StopBinkMovie);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::PlayMusic);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::StopAllMusic);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::ResumeModeMusic);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::ForceWeather);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::AddRadarBlip);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::RemoveRadarBlip);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::AddPlanetHighlight);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::RemovePlanetHighlight);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::ResumeHyperspaceIn);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::StopAllSpeech);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::RemoveAllText);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::AllowLocalizedSFX);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::MasterVolumeRestore);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::GetGameMode);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::SetCinematicEnvironment);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::SetNewEnvironment);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::StartCinematicMode);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::EndCinematicMode);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::CreateGenericObject);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::WeatherAudioPause);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::StartCinematicSpaceRetreat);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::EndCinematicCleanup);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::BestLocalThreatCenter);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::SFXManager);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::AddObjective);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::IsMultiplayerMode);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::CancelFastForward);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::CurrentTime);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::GameRandom);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::SpawnReinforcementPool);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::SpawnSpecialWeapon);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::EnableDistanceFog);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::CreatePosition);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::GUIVisibility);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::GUIEnable);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::GUIText);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::GUIPlayAnim);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::GUIStopAnim);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::GUIColor);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::GUIBlink);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::GUIFlash);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::GUIStopFlash);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::GUITextColor);
    engine::lua::Publish_Game_Command(self,engine::lua::Game_Command::GUIButtonIcon);
}
// Register all mandatory game commands through the owned core and its rollback.
void Register_Game_Lua_Commands_XC(void* self) {
    if (!static_cast<Script_XC*>(self)->Register_Commands) return;
    Register_Core_Game_Lua_Commands_XC(self);
    // 0x1405472d6: Get_Most_Defended_Position / .?AVGetMostDefendedPositionClass@@
    // Published by the native core prefix above.
    // 0x140547325: Project_By_Unit_Range / .?AVProjectByUnitRangeClass@@
    // Published by the native core prefix above.
    // 0x140547374: Reinforce_Unit / .?AVLuaReinforceCommandClass@@
    // Reinforce_Unit is published by the native prefix.
    // 0x1405473c3: Find_Object_Type is published by the native prefix.
    // 0x140547412: Spawn_Unit / .?AVLuaSpawnUnitCommandClass@@
    // Spawn_Unit is published by the native prefix.
    // 0x140547461: Find_Hint / .?AVLuaFindMarkerCommandClass@@
    // Find_Hint is published by the native prefix.
    // 0x1405474b0: Point_Camera_At / .?AVLuaPointCamera@@
    // Point_Camera_At is published by the native prefix.
    // 0x1405474ff: Get_Story_Plot / .?AVGetStoryPlotClass@@
    // Get_Story_Plot is published by the native prefix.
    // 0x14054754e: Check_Story_Flag / .?AVCheckStoryFlagClass@@
    // Check_Story_Flag is published by the native prefix.
    // 0x14054759d: Activate_Retry_Dialog / .?AVActivateRetryDialog@@
    // Activate_Retry_Dialog is published by the native prefix.
    // 0x1405475ec: Game_Message / .?AVLuaGameMessageClass@@
    // Game_Message is published by the native prefix.
    // 0x14054761c: DiscreteDistribution
    // DiscreteDistribution is published by the native prefix.
    // 0x14054766b: Are_On_Opposite_Sides_Of_Shield / .?AVOppositeSidesOfShieldClass@@
    // Are_On_Opposite_Sides_Of_Shield is published by the native prefix.
    // 0x1405476ba: Fade_On / .?AVLuaFadeOn@@
    // Fade_On is published by the native prefix.
    // 0x140547709: Fade_Off / .?AVLuaFadeOff@@
    // Fade_Off is published by the native prefix.
    // 0x140547758: Letter_Box_On / .?AVLuaLetterBoxOn@@
    // Published by the native prefix.
    // 0x1405477a7: Letter_Box_Off / .?AVLuaLetterBoxOff@@
    // Published by the native prefix.
    // 0x1405477f6: Letter_Box_In / .?AVLuaLetterBoxIn@@
    // Published by the native prefix.
    // 0x140547845: Letter_Box_Out / .?AVLuaLetterBoxOut@@
    // Published by the native prefix.
    // 0x140547894: Fade_Screen_In / .?AVLuaFadeScreenIn@@
    // Published by the native prefix.
    // 0x1405478e3: Fade_Screen_Out / .?AVLuaFadeScreenOut@@
    // Published by the native prefix.
    // 0x140547932: Scroll_Camera_To / .?AVLuaScrollCameraTo@@
    // Published by the native prefix above.
    // 0x140547981: Camera_To_Follow / .?AVLuaCameraToFollow@@
    // Published by the native prefix above.
    // 0x1405479d0: Zoom_Camera / .?AVLuaZoomCamera@@
    // Published by the native prefix above.
    // 0x140547a1f: Rotate_Camera_By / .?AVLuaRotateCameraBy@@
    // Published by the native prefix above.
    // 0x140547a6e: Rotate_Camera_To / .?AVLuaRotateCameraTo@@
    // Published by the native prefix above.
    // 0x140547abd: Lock_Controls / .?AVLuaLockControls@@
    // Published by the native prefix above.
    // 0x140547b0c: Suspend_AI / .?AVLuaSuspendAI@@
    // Published by the native prefix above.
    // 0x140547b5b: Find_All_Objects_Of_Type / .?AVFindAllObjectsOfType@@
    // Published by the native prefix above.
    // 0x140547baa: Find_Player / .?AVFindPlayerClass@@
    // Published by the native prefix above.
    // 0x140547bf9: Is_Point_In_Nebula / .?AVIsPointInNebulaClass@@
    // Published by the native prefix above.
    // 0x140547c48: Is_Point_In_Ion_Storm / .?AVIsPointInIonStormClass@@
    // Published by the native prefix above.
    // 0x140547c97: Is_Point_In_Asteroid_Field / .?AVIsPointInAsteroidFieldClass@@
    // Published by the native prefix above.
    // 0x140547cc0: FogOfWar
    // Published by the native prefix above.
    // 0x140547d0f: Play_Lightning_Effect / .?AVPlayLightningEffectClass@@
    // Published by the native core prefix above.
    // 0x140547d5e: Assemble_Fleet / .?AVAssembleFleetClass@@
    // Published by the native core prefix above.
    // 0x140547d9d: Find_All_Objects_With_Hint / .?AVLuaFindAllHintsCommandClass@@
    // Published by the native core prefix above.
    // 0x140547dec: Start_Cinematic_Camera / .?AVLuaStartCinematicCamera@@
    // Published above through the complete owned command table.
    // 0x140547e3b: End_Cinematic_Camera / .?AVLuaEndCinematicCamera@@
    // Published above through the complete owned command table.
    // 0x140547e8a: Set_Cinematic_Target_Key / .?AVLuaSetCinematicTargetKey@@
    // Published above through the complete owned command table.
    // 0x140547ed9: Transition_Cinematic_Target_Key / .?AVLuaTransitionCinematicTargetKey@@
    // Published above through the complete owned command table.
    // 0x140547f28: Set_Cinematic_Camera_Key / .?AVLuaSetCinematicCameraKey@@
    // Published above through the complete owned command table.
    // 0x140547f77: Transition_Cinematic_Camera_Key / .?AVLuaTransitionCinematicCameraKey@@
    // Published above through the complete owned command table.
    // 0x140547fc6: Transition_To_Tactical_Camera / .?AVLuaTransitionToTacticalCamera@@
    // Published above through the complete owned command table.
    // 0x140548015: Cinematic_Zoom / .?AVLuaCinematicZoom@@
    // Published above through the complete owned command table.
    // 0x140548064: Create_Cinematic_Transport / .?AVLuaCreateCinematicTransport@@
    // Published above through the complete owned command table.
    // 0x1405480b3: Hide_Object / .?AVLuaHideObject@@
    // Published above through the complete owned command table.
    // 0x140548102: Hide_Sub_Object / .?AVLuaHideSubObject@@
    // Published above through the complete owned command table.
    // 0x140548151: Find_Nearest_Space_Field / .?AVFindNearestSpaceFieldClass@@
    // Published above through the complete owned command table.
    // 0x1405481a0: Enable_Fog / .?AVLuaEnableFog@@
    // Published above through the complete owned command table.
    // 0x1405481ef: Promote_To_Space_Cinematic_Layer / .?AVLuaPromoteToSpaceCinematicLayer@@
    // Published above through the complete owned command table.
    // 0x14054823e: Play_Bink_Movie / .?AVLuaPlayBinkMovie@@
    // Published above through the complete owned command table.
    // 0x14054828d: Stop_Bink_Movie / .?AVLuaStopBinkMovie@@
    // Published above through the complete owned command table.
    // 0x1405482dc: Play_Music / .?AVLuaPlayMusicClass@@
    // Published above through the complete owned command table.
    // 0x14054832b: Stop_All_Music / .?AVLuaStopAllMusicClass@@
    // Published above through the complete owned command table.
    // 0x14054837a: Resume_Mode_Based_Music / .?AVLuaResumeModeBasedMusicClass@@
    // Published above through the complete owned command table.
    // 0x1405483c9: Force_Weather / .?AVLuaForceWeather@@
    // Published above through the complete owned command table.
    // 0x140548418: Add_Radar_Blip / .?AVAddRadarBlipClass@@
    // Published above through the complete owned command table.
    // 0x140548467: Remove_Radar_Blip / .?AVRemoveRadarBlipClass@@
    // Published above through the complete owned command table.
    // 0x1405484b6: Add_Planet_Highlight / .?AVAddPlanetHighlightClass@@
    // Published above through the complete owned command table.
    // 0x140548505: Remove_Planet_Highlight / .?AVRemovePlanetHighlightClass@@
    // Published above through the complete owned command table.
    // 0x140548554: Resume_Hyperspace_In / .?AVLuaResumeHyperspaceIn@@
    // Published above through the complete owned command table.
    // 0x1405485a3: Stop_All_Speech / .?AVLuaStopAllSpeech@@
    // Published above through the complete owned command table.
    // 0x1405485f2: Remove_All_Text / .?AVLuaRemoveAllText@@
    // Published above through the complete owned command table.
    // 0x140548641: Allow_Localized_SFX / .?AVLuaAllowLocalizedSFX@@
    // Published above through the complete owned command table.
    // 0x140548690: Master_Volume_Restore / .?AVLuaMasterVolumeRestore@@
    // Published above through the complete owned command table.
    // 0x1405486df: Get_Game_Mode / .?AVLuaGetGameMode@@
    // Published above through the complete owned command table.
    // 0x14054872e: Set_Cinematic_Environment / .?AVLuaSetCinematicEnvironment@@
    // Published above through the complete owned command table.
    // 0x14054877d: Set_New_Environment / .?AVLuaSetNewEnvironment@@
    // Published above through the complete owned command table.
    // 0x1405487cc: Start_Cinematic_Mode / .?AVLuaStartCinematicMode@@
    // Published above through the complete owned command table.
    // 0x14054881b: End_Cinematic_Mode / .?AVLuaEndCinematicMode@@
    // Published above through the complete owned command table.
    // 0x14054886a: Create_Generic_Object / .?AVLuaCreateGenericObjectClass@@
    // Published above through the complete owned command table.
    // 0x1405488b9: Weather_Audio_Pause / .?AVLuaWeatherAudioPause@@
    // Published above through the complete owned command table.
    // 0x140548908: Start_Cinematic_Space_Retreat / .?AVLuaStartCinematicSpaceRetreat@@
    // Published above through the complete owned command table.
    // 0x140548957: Do_End_Cinematic_Cleanup / .?AVLuaDoEndCinematicCleanup@@
    // Published above through the complete owned command table.
    // 0x1405489a6: Find_Best_Local_Threat_Center / .?AVFindBestLocalThreatCenterClass@@
    // Published above through the complete owned command table.
    // 0x1405489cf: SFXManager
    // Published above through the complete owned command and member tables.
    // 0x140548a0e: Add_Objective / .?AVLuaAddObjectiveClass@@
    // Published above through the complete owned command table.
    // 0x140548a5d: Is_Multiplayer_Mode / .?AVLuaIsMultiplayerMode@@
    // Published above through the complete owned command table.
    // 0x140548ab6: Cancel_Fast_Forward / .?AVCancelFastForwardClass@@
    // Published above through the complete owned command table.
    // 0x140548b96: GetCurrentTime / .?AVLuaGetTime@@
    // Time and random commands and their extended tables are published above.
    // 0x140548cbf: Spawn_From_Reinforcement_Pool / .?AVSpawnFromReinforcePoolClass@@
    // Published above through the complete owned command table.
    // 0x140548cfe: Spawn_Special_Weapon / .?AVSpawnSpecialWeaponClass@@
    // Published above through the complete owned command table.
    // 0x140548d4d: Enable_Distance_Fog / .?AVEnableDistanceFogClass@@
    // Published above through the complete owned command table.
    // 0x140548d9c: Create_Position / .?AVLuaCreatePosition@@
    // Published above through the complete owned command table.
    // 0x140548deb: GUI_Component_Visibility / .?AVGUIComponentVisibilityClass@@
    // Published above through the complete owned command table.
    // 0x140548e3a: GUI_Component_Enable / .?AVGUIComponentEnableClass@@
    // Published above through the complete owned command table.
    // 0x140548e89: GUI_Component_Text / .?AVGUIComponentTextClass@@
    // Published above through the complete owned command table.
    // 0x140548ed8: GUI_Component_Play_Anim / .?AVGUIComponentPlayAnimClass@@
    // Published above through the complete owned command table.
    // 0x140548f27: GUI_Component_Stop_Anim / .?AVGUIComponentStopAnimClass@@
    // Published above through the complete owned command table.
    // 0x140548f76: GUI_Component_Color / .?AVGUIComponentColorClass@@
    // Published above through the complete owned command table.
    // 0x140548fc5: GUI_Component_Blink / .?AVGUIComponentBlinkClass@@
    // Published above through the complete owned command table.
    // 0x140549014: GUI_Component_Flash / .?AVGUIComponentFlashClass@@
    // Published above through the complete owned command table.
    // 0x140549063: GUI_Component_Stop_Flash / .?AVGUIComponentStopFlashClass@@
    // Published above through the complete owned command table.
    // 0x1405490b2: GUI_Text_Color / .?AVGUITextColorClass@@
    // Published above through the complete owned command table.
    // 0x140549101: GUI_Button_Icon / .?AVGUIButtonIconClass@@
    // Published above through the complete owned command table.
}
REIMPL_REPLACE(0x140546c70, leaf::Register_Game_Lua_Commands_XC);
} // namespace leaf

#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_ne/leaf_api_ne.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
namespace {
// UIMarkerHeaderData: id and normalized map position (0x1403da069,
// 0x1403daee8). The source array has 0x10-byte stride.
struct Marker_XC { std::uint32_t Unknown; std::uint32_t Id; float X; float Y; };
static_assert(sizeof(Marker_XC) == 0x10);
static_assert(offsetof(Marker_XC, Id) == 4);
static_assert(offsetof(Marker_XC, X) == 8);
static_assert(offsetof(Marker_XC, Y) == 0xc);
struct Marker_Source_XC { void* Vtable; Marker_XC* Data; std::int32_t Count; };
static_assert(offsetof(Marker_Source_XC, Data) == 8);
static_assert(offsetof(Marker_Source_XC, Count) == 0x10);
struct Pointer_List_XC { void* Vtable; void** Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(sizeof(Pointer_List_XC) == 0x18);
static_assert(offsetof(Pointer_List_XC, Vtable) == 0);
static_assert(offsetof(Pointer_List_XC, Data) == 8);
static_assert(offsetof(Pointer_List_XC, Count) == 0x10);
static_assert(offsetof(Pointer_List_XC, Capacity) == 0x14);
// std::map node: unsigned key +0x20, marker-vector pointer +0x30.
struct Marker_Node_XC {
    Marker_Node_XC* Left; Marker_Node_XC* Parent; Marker_Node_XC* Right;
    std::uint8_t Color; std::uint8_t Nil; std::uint8_t Padding[6];
    std::uint64_t Key; std::uint64_t Unknown; Marker_Source_XC* Markers;
};
static_assert(offsetof(Marker_Node_XC, Left) == 0);
static_assert(offsetof(Marker_Node_XC, Parent) == 8);
static_assert(offsetof(Marker_Node_XC, Right) == 0x10);
static_assert(offsetof(Marker_Node_XC, Nil) == 0x19);
static_assert(offsetof(Marker_Node_XC, Key) == 0x20);
static_assert(offsetof(Marker_Node_XC, Markers) == 0x30);
struct Marker_Key_Owner_XC { std::uint8_t Padding[0x298]; std::uint64_t Key; };
static_assert(offsetof(Marker_Key_Owner_XC, Key) == 0x298);
struct Marker_UI_XC {
    std::uint8_t Padding0[0x2150]; Marker_Key_Owner_XC* Key_Owner;
    std::uint8_t Padding1[0x2a40 - 0x2158]; Marker_Node_XC* Head;
    std::uint8_t Padding2[8]; Pointer_List_XC Inside; Pointer_List_XC Outside;
    Pointer_List_XC Structures; Pointer_List_XC Defenders;
};
static_assert(offsetof(Marker_UI_XC, Key_Owner) == 0x2150);
static_assert(offsetof(Marker_UI_XC, Head) == 0x2a40);
static_assert(offsetof(Marker_UI_XC, Inside) == 0x2a50);
static_assert(offsetof(Marker_UI_XC, Outside) == 0x2a68);
static_assert(offsetof(Marker_UI_XC, Structures) == 0x2a80);
static_assert(offsetof(Marker_UI_XC, Defenders) == 0x2a98);
struct Marker_Type_XC {
    std::uint8_t Padding0[0xf8]; game_stl::String Name;
    std::uint8_t Padding1[0x2108 - 0x118]; std::int32_t Special_Structure;
};
static_assert(offsetof(Marker_Type_XC, Name) == 0xf8);
static_assert(offsetof(Marker_Type_XC, Special_Structure) == 0x2108);
struct Marker_Control_XC { void* Vtable; std::uint8_t Padding[0xbc - 8]; std::uint32_t Style; };
static_assert(offsetof(Marker_Control_XC, Style) == 0xbc);

// The seven temporary arrays begin with zero capacity and never set its heap
// flag. Their inlined growth copies capacity (not just the active prefix).
void Append_Local_Marker_XC(Pointer_List_XC& list, Marker_XC* marker) {
    const auto capacity = static_cast<std::int32_t>(list.Capacity);
    if (list.Count >= capacity) {
        auto growth = capacity / 10;
        if (growth < 10) growth = 10;
        const auto next = static_cast<std::int32_t>(static_cast<std::uint32_t>(capacity) + static_cast<std::uint32_t>(growth));
        if (next == 0) {
            if (list.Data) { game_stl::Game_Delete(list.Data, 0); list.Data = nullptr; list.Count = 0; list.Capacity = 0; }
        } else {
            const auto count = static_cast<std::uint64_t>(static_cast<std::int64_t>(next));
            const auto bytes = count > 0x1fffffffffffffffull ? ~std::uint64_t{0} : count * 8;
            auto** data = static_cast<void**>(reimpl::call<void*>(0x140769c9c, bytes));
            if (list.Data) {
                const auto copied = capacity < next ? capacity : next;
                for (std::int32_t i = 0; i < copied; ++i) data[i] = list.Data[i];
                game_stl::Game_Delete(list.Data, 0);
                if (list.Count > next) list.Count = next;
            } else list.Count = 0;
            list.Data = data;
            list.Capacity = static_cast<std::uint32_t>(next) & 0x7fffffffu;
        }
    }
    list.Data[list.Count++] = marker;
}
void Append_Control_XC(Pointer_List_XC& list, void* control) {
    const auto capacity = static_cast<std::int32_t>(list.Capacity << 1) >> 1;
    if (list.Count >= capacity) {
        auto growth = capacity / 10; if (growth < 10) growth = 10;
        leaf::Resize_Pointer_Vector_BV(&list, static_cast<std::uint32_t>(capacity + growth), 0, 1);
    }
    list.Data[list.Count++] = control;
}
void* Marker_Control_At_XC(std::int32_t index) {
    return reinterpret_cast<void*>(leaf_c::Global_Table72_Value(index));
}
std::int32_t Marker_Control_Count_XC(std::int32_t index) {
    return Owned_Named_Category_Count(index);
}
template<typename Fn> Fn Marker_Slot_XC(void* control, std::size_t slot) {
    return (*static_cast<Fn**>(control))[slot];
}
// Signature from call sites 0x1403daf73, 0x1403db19a, 0x1403db2ab,
// 0x1403db351, 0x1403db47a, 0x1403db53e, 0x1403db68a, 0x1403db75b:
// rcx=control, dl=1; no return read. Slot 16.
void Show_Marker_XC(void* control) {
    Marker_Slot_XC<void (*)(void*, std::uint8_t)>(control, 16)(control, 1);
}
// Signature from call sites 0x1403db2ba, 0x1403db489, 0x1403db6cf,
// 0x1403db7a0: rcx=control, dl=1; r8 is vtable scratch at the first.
void Hide_Marker_XC(void* control) {
    Marker_Slot_XC<void (*)(void*, std::uint8_t)>(control, 15)(control, 1);
}
// Signature from call sites 0x1403daf84, 0x1403db1ab, 0x1403db2c9,
// 0x1403db36b, 0x1403db497, 0x1403db55b, 0x1403db69b, 0x1403db76c:
// rcx=control, rdx=texture (or edx=0), r8d=0; no return read. Slot 20.
void Marker_Texture_XC(void* control, const char* texture) {
    Marker_Slot_XC<void (*)(void*, const char*, std::uint32_t)>(control, 20)(control, texture, 0);
}
// Signature from call sites 0x1403dafa0, 0x1403db07a, 0x1403db1c4,
// 0x1403db6b4, 0x1403db785: rcx=control, rdx=text/edx=0. Slot 22.
void Marker_Text_XC(void* control, const char* text) {
    Marker_Slot_XC<void (*)(void*, const char*)>(control, 22)(control, text);
}
// Signature from call sites 0x1403db08a, 0x1403db222, 0x1403db37b,
// 0x1403db56b, 0x1403db6c4, 0x1403db795: rcx=control, xmm1=1.0;
// integer position 2 is volatile, not an argument. Slot 7.
void Marker_Opacity_XC(void* control) {
    Marker_Slot_XC<void (*)(void*, float)>(control, 7)(control, ::engine::constants::Scalar_One);
}
void Reset_Marker_XC(void* self, void* control, const float* origin, bool clear_kind) {
    leaf::Position_UI_Component_NE(self, control, origin, 1);
    leaf::Set_Pointer_Slot_RX(control, nullptr, 0);
    leaf::Set_Pointer_Slot_RX(control, nullptr, 2);
    leaf::Set_Pointer_Slot_RX(control, nullptr, 1);
    if (clear_kind) leaf::Set_Pointer_Slot_RX(control, nullptr, 3);
    Show_Marker_XC(control);
    Marker_Texture_XC(control, nullptr);
    auto text = Marker_Slot_XC<void (*)(void*, const char*)>(control, 22);
    const char* image = reimpl::original<const char* (*)(void*, std::int32_t)>(0x14034be00)(control, 0);
    text(control, image);
    Marker_Opacity_XC(control);
    Hide_Marker_XC(control);
}
}
namespace leaf {
// Original name unknown: creates the tactical map's structure/reinforcement
// markers. Virtual signatures are derived from the individual call sites above.
void Populate_Map_Markers_XC(void* self) {
    engine::maps::Detach_Marker_Borrowers(self);
    auto* ui = static_cast<Marker_UI_XC*>(self);
    Marker_Source_XC* source = nullptr;
    auto* head = ui->Head;
    auto* candidate = head;
    auto* node = head->Parent;
    const auto key = ui->Key_Owner->Key;
    while (!node->Nil) {
        if (node->Key < key) node = node->Right;
        else { candidate = node; node = node->Left; }
    }
    if (!candidate->Nil && key >= candidate->Key && candidate != head) source = candidate->Markers;
    const auto structure_limit = Marker_Control_Count_XC(0x2df);
    const auto defender_limit = Marker_Control_Count_XC(0x32f);
    const auto reinforcement_limit = Marker_Control_Count_XC(0x300);
    const auto capturable_limit = Marker_Control_Count_XC(0x307);
    Pointer_List_XC inside{}, outside{}, structures{}, defenders{}, reinforcement{}, bunkers{}, pads{};
    // Temporary entries borrow map-owned headers; native pointer storage owns only its allocation.
    engine::modes::Install_Vector_Table(&inside,engine::modes::Vector_Kind::Object_Pointers);
    float origin[2] = {0.0f, 0.0f};
    ui->Inside.Count = 0; ui->Outside.Count = 0; ui->Structures.Count = 0; ui->Defenders.Count = 0;
    std::int32_t displayed_structures = 0, displayed_defenders = 0;
    if (source && source->Count > 0) {
        for (std::int32_t i = 0; i < source->Count; ++i) {
            auto* marker = source->Data + i;
            auto* type = static_cast<Marker_Type_XC*>(Find_Record_By_Id_BX(foundation::Type_Directory_Field<void,0x0>(), marker->Id));
            if (!type) continue;
            if (_stricmp(type->Name.c_str(), "OUT BASE SPECIAL STRUCTURE POSITION") == 0) Append_Local_Marker_XC(outside, marker);
            else if (_stricmp(type->Name.c_str(), "IN BASE SPECIAL STRUCTURE POSITION") == 0) Append_Local_Marker_XC(inside, marker);
            else if (_stricmp(type->Name.c_str(), "DEFENDING FORCES POSITION") == 0) Append_Local_Marker_XC(defenders, marker);
            else if (type->Special_Structure > 0) Append_Local_Marker_XC(structures, marker);
            else if (_strnicmp(type->Name.c_str(), "REINFORCEMENT_POINT", 0x13) == 0) Append_Local_Marker_XC(reinforcement, marker);
            else if (_stricmp(type->Name.c_str(), "GARRISON_BUNKER_CAPTURABLE") == 0) Append_Local_Marker_XC(bunkers, marker);
            else if (_stricmp(type->Name.c_str(), "SKIRMISH_BUILD_PAD") == 0) Append_Local_Marker_XC(pads, marker);
        }
        Sort_Symbols_Around_Center_WI(self, &inside);
        displayed_structures = inside.Count + outside.Count + structures.Count;
        if (displayed_structures > structure_limit) displayed_structures = structure_limit;
        for (std::int32_t i = 0; i < displayed_structures; ++i) {
            const auto id = 0x2df + i;
            if (id >= 0x300) continue;
            Marker_XC* marker = nullptr;
            bool special = false, external = false;
            if (i < inside.Count) marker = static_cast<Marker_XC*>(inside.Data[i]);
            else if (i - inside.Count < structures.Count) { special = true; marker = static_cast<Marker_XC*>(structures.Data[i - inside.Count]); }
            else { external = true; if (i - inside.Count - structures.Count < outside.Count) marker = static_cast<Marker_XC*>(outside.Data[i - inside.Count - structures.Count]); }
            // Coordinates are read even when the control lookup returns null.
            const float half = (0.5f), twice = (2.0f);
            float offset[2] = {(marker->X - half) * twice, (marker->Y - half) * twice};
            void* control = Marker_Control_At_XC(id);
            if (!control) continue;
            Position_UI_Component_NE(self, control, offset, 0);
            Set_Pointer_Slot_RX(control, nullptr, 0); Set_Pointer_Slot_RX(control, nullptr, 2); Set_Pointer_Slot_RX(control, marker, 1);
            Show_Marker_XC(control); Marker_Texture_XC(control, nullptr);
            // Signature from call site 0x1403daf92: rcx=control, edx=0,
            // no return read; slot 26.
            Marker_Slot_XC<void (*)(void*, std::uint32_t)>(control, 26)(control, 0);
            Marker_Text_XC(control, nullptr);
            Append_Control_XC(special ? ui->Structures : external ? ui->Outside : ui->Inside, control);
            Set_Pointer_Slot_RX(control, reinterpret_cast<void*>(special ? std::uintptr_t{3} : std::uintptr_t{1}), 3);
            Marker_Text_XC(control, nullptr); Marker_Opacity_XC(control);
            static_cast<Marker_Control_XC*>(control)->Style = reimpl::original<std::uint32_t (*)(void*)>(0x14034c010)(control);
        }
        displayed_defenders = defenders.Count < defender_limit ? defenders.Count : defender_limit;
        for (std::int32_t i = 0; i < displayed_defenders; ++i) {
            if (0x32f + i >= 0x339) continue;
            auto* marker = static_cast<Marker_XC*>(defenders.Data[i]);
            const float half = (0.5f), twice = (2.0f);
            float offset[2] = {(marker->X - half) * twice, (marker->Y - half) * twice};
            void* control = Marker_Control_At_XC(0x32f + i);
            if (!control) continue;
            Position_UI_Component_NE(self, control, offset, 0);
            Set_Pointer_Slot_RX(control, nullptr, 0); Set_Pointer_Slot_RX(control, nullptr, 2); Set_Pointer_Slot_RX(control, marker, 1);
            Show_Marker_XC(control); Marker_Texture_XC(control, nullptr);
            auto text = Marker_Slot_XC<void (*)(void*, const char*)>(control, 22);
            const char* image = reimpl::original<const char* (*)(void*, std::int32_t)>(0x14034be00)(control, 0);
            text(control, image);
            Append_Control_XC(ui->Defenders, control); Marker_Opacity_XC(control);
        }
        for (std::int32_t i = 0; i < reinforcement_limit; ++i) {
            if (0x300 + i >= 0x307) continue;
            void* control = Marker_Control_At_XC(0x300 + i);
            if (i < reinforcement.Count) {
                auto* marker = static_cast<Marker_XC*>(reinforcement.Data[i]);
                // The original reads coordinates before checking control.
                const float half = (0.5f), twice = (2.0f);
                float offset[2] = {(marker->X - half) * twice, (marker->Y - half) * twice};
                if (control) {
                    Position_UI_Component_NE(self, control, offset, 0);
                    Set_Pointer_Slot_RX(control, nullptr, 0); Set_Pointer_Slot_RX(control, nullptr, 2); Set_Pointer_Slot_RX(control, marker, 1);
                    Show_Marker_XC(control);
                    auto texture = Marker_Slot_XC<void (*)(void*, const char*, std::uint32_t)>(control, 20);
                    const char* image = ::statics::String_Field_Or_Null<0x70>(reinterpret_cast<const std::uint8_t*>(control));
                    texture(control, image, 0); Marker_Opacity_XC(control);
                }
            } else {
                Position_UI_Component_NE(self, control, origin, 1); Show_Marker_XC(control); Hide_Marker_XC(control); Marker_Texture_XC(control, nullptr);
            }
        }
        for (std::int32_t i = 0; i < capturable_limit; ++i) {
            if (0x307 + i >= 0x32f) continue;
            void* control = Marker_Control_At_XC(0x307 + i);
            if (i < pads.Count + bunkers.Count) {
                const bool pad = i >= bunkers.Count;
                auto* marker = static_cast<Marker_XC*>(pad ? pads.Data[i - bunkers.Count] : bunkers.Data[i]);
                const float half = (0.5f), twice = (2.0f);
                float offset[2] = {(marker->X - half) * twice, (marker->Y - half) * twice};
                if (control) {
                    Position_UI_Component_NE(self, control, offset, 0);
                    Set_Pointer_Slot_RX(control, nullptr, 0); Set_Pointer_Slot_RX(control, nullptr, 2); Set_Pointer_Slot_RX(control, marker, 1);
                    Show_Marker_XC(control);
                    auto texture = Marker_Slot_XC<void (*)(void*, const char*, std::uint32_t)>(control, 20);
                    const char* image = statics::String_Element_Or_Null<0x90>(reinterpret_cast<const std::uint8_t*>(control), pad ? 1u : 0u);
                    texture(control, image, 0); Marker_Opacity_XC(control);
                }
            } else {
                Position_UI_Component_NE(self, control, origin, 1); Show_Marker_XC(control); Hide_Marker_XC(control); Marker_Texture_XC(control, nullptr);
            }
        }
    }
    for (auto i = displayed_structures; i < structure_limit; ++i) {
        void* control = Marker_Control_At_XC(0x2df + i);
        if (control) Reset_Marker_XC(self, control, origin, true);
    }
    for (auto i = displayed_defenders; i < defender_limit; ++i) {
        void* control = Marker_Control_At_XC(0x32f + i);
        if (control) Reset_Marker_XC(self, control, origin, false);
    }
    if (pads.Data) game_stl::Game_Delete(pads.Data, 0);
    if (bunkers.Data) game_stl::Game_Delete(bunkers.Data, 0);
    if (reinforcement.Data) game_stl::Game_Delete(reinforcement.Data, 0);
    if (defenders.Data) game_stl::Game_Delete(defenders.Data, 0);
    if (structures.Data) game_stl::Game_Delete(structures.Data, 0);
    if (outside.Data) game_stl::Game_Delete(outside.Data, 0);
    if (inside.Data) game_stl::Game_Delete(inside.Data, 0);
}
REIMPL_REPLACE(0x1403d9ea0, leaf::Populate_Map_Markers_XC);
}

namespace {
using GKind=engine::lua::Game_Command;
constexpr auto game_command_count=static_cast<unsigned>(GKind::Count);
struct Game_Command_Record {std::uint64_t Unused;const void* Parent;};
template<GKind K>const void* Game_Descriptor(void*){return engine::lua::Game_Command_Type(K);}
template<GKind K>std::uintptr_t Game_Invoke(void* p,std::uintptr_t s,std::uintptr_t a,std::uintptr_t){
 if constexpr(K==GKind::SpawnReinforcementPool)return reinterpret_cast<std::uintptr_t>(leaf::Spawn_From_Reinforcement_Pool_ZX(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));
 if constexpr(K==GKind::SpawnSpecialWeapon)return reinterpret_cast<std::uintptr_t>(leaf::Spawn_Special_Weapon_ZV(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));
 if constexpr(K==GKind::EnableDistanceFog)return static_cast<std::uintptr_t>(leaf::Enable_Distance_Fog_WU(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));
 if constexpr(K==GKind::CreatePosition)return reinterpret_cast<std::uintptr_t>(leaf::LuaCreatePosition_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::GUIVisibility)return static_cast<std::uintptr_t>(leaf::Script_Component_Visibility_VY(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));
 if constexpr(K==GKind::GUIEnable)return static_cast<std::uintptr_t>(leaf::Enable_GUI_Component_WF(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));
 if constexpr(K==GKind::GUIText)return static_cast<std::uintptr_t>(leaf::Set_GUI_Component_Text_WJ(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));
 if constexpr(K==GKind::GUIPlayAnim)return reinterpret_cast<std::uintptr_t>(leaf::GUI_Component_Play_Anim_WS(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));
 if constexpr(K==GKind::GUIStopAnim)return static_cast<std::uintptr_t>(leaf::Stop_GUI_Component_Animation_WD(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));
 if constexpr(K==GKind::GUIColor)return reinterpret_cast<std::uintptr_t>(leaf::GUI_Component_Color_WT(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));
 if constexpr(K==GKind::GUIBlink)return static_cast<std::uintptr_t>(leaf::GUI_Component_Blink_WC(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));
 if constexpr(K==GKind::GUIFlash)return static_cast<std::uintptr_t>(leaf::Flash_GUI_Component_WB(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));
 if constexpr(K==GKind::GUIStopFlash)return static_cast<std::uintptr_t>(leaf::GUI_Component_Stop_Flash_WC(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));
 if constexpr(K==GKind::GUITextColor)return reinterpret_cast<std::uintptr_t>(leaf::Set_GUI_Text_Color_WG(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));
 if constexpr(K==GKind::GUIButtonIcon)return static_cast<std::uintptr_t>(leaf::Set_GUI_Button_Icon_WN(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));
 if constexpr(K==GKind::GameRandom)return reinterpret_cast<std::uintptr_t>(leaf::LuaGameRandom_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::CurrentTime)return reinterpret_cast<std::uintptr_t>(leaf::LuaGetTime_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::AddObjective)return reinterpret_cast<std::uintptr_t>(leaf::LuaAddObjectiveClass_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::IsMultiplayerMode)return reinterpret_cast<std::uintptr_t>(leaf::LuaIsMultiplayerMode_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::CancelFastForward)return static_cast<std::uintptr_t>(engine::lua::Cancel_Fast_Forward());
 if constexpr(K==GKind::SFXManager)return reinterpret_cast<std::uintptr_t>(leaf::LuaFOWRevealCommandClass_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::AddRadarBlip)return reinterpret_cast<std::uintptr_t>(leaf::Add_Radar_Blip_ZC(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));
 if constexpr(K==GKind::RemoveRadarBlip)return static_cast<std::uintptr_t>(leaf::Remove_Radar_Blip_WL(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));
 if constexpr(K==GKind::AddPlanetHighlight)return static_cast<std::uintptr_t>(leaf::Add_Planet_Highlight_AAT(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));
 if constexpr(K==GKind::RemovePlanetHighlight)return static_cast<std::uintptr_t>(leaf::Remove_Planet_Highlight_VZ(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));
 if constexpr(K==GKind::ResumeHyperspaceIn)return reinterpret_cast<std::uintptr_t>(leaf::LuaResumeHyperspaceIn_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::StopAllSpeech)return static_cast<std::uintptr_t>(engine::lua::Stop_All_Speech());
 if constexpr(K==GKind::RemoveAllText)return static_cast<std::uintptr_t>(engine::lua::Remove_All_Text());
 if constexpr(K==GKind::AllowLocalizedSFX)return reinterpret_cast<std::uintptr_t>(leaf::LuaAllowLocalizedSFX_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::MasterVolumeRestore)return static_cast<std::uintptr_t>(leaf_ec::LuaMasterVolumeRestoreClass_Restore_Entry_0(p));
 if constexpr(K==GKind::GetGameMode)return reinterpret_cast<std::uintptr_t>(leaf::LuaGetGameMode_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::SetCinematicEnvironment)return reinterpret_cast<std::uintptr_t>(leaf::LuaSetCinematicEnvironment_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::SetNewEnvironment)return reinterpret_cast<std::uintptr_t>(leaf::LuaSetNewEnvironment_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::StartCinematicMode)return reinterpret_cast<std::uintptr_t>(leaf_ed::LuaStartCinematicMode_Call_Cursor_Update_Zero(p));
 if constexpr(K==GKind::EndCinematicMode)return static_cast<std::uintptr_t>(engine::lua::End_Cinematic_Mode());
 if constexpr(K==GKind::CreateGenericObject)return reinterpret_cast<std::uintptr_t>(leaf::LuaCreateGenericObjectClass_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::WeatherAudioPause)return reinterpret_cast<std::uintptr_t>(leaf::LuaWeatherAudioPause_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::StartCinematicSpaceRetreat)return static_cast<std::uintptr_t>(leaf::Lua_Start_Cinematic_Space_Retreat_AAA(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));
 if constexpr(K==GKind::EndCinematicCleanup)return static_cast<std::uintptr_t>(leaf::End_Cinematic_Cleanup_YL());
 if constexpr(K==GKind::BestLocalThreatCenter)return reinterpret_cast<std::uintptr_t>(leaf::Find_Best_Local_Threat_Center_WQ(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));
 if constexpr(K==GKind::EvaluatePerception)return reinterpret_cast<std::uintptr_t>(leaf::Lua_Evaluate_Perception_WW(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));
 if constexpr(K==GKind::GiveDesireBonus)return reinterpret_cast<std::uintptr_t>(leaf::Give_Desire_Bonus_WJ(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));
 if constexpr(K==GKind::NextStarbase)return reinterpret_cast<std::uintptr_t>(leaf::Get_Next_Starbase_Type_YN(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));
 if constexpr(K==GKind::NextGroundbase)return reinterpret_cast<std::uintptr_t>(leaf::Next_Ground_Base_Type_YK(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));
 if constexpr(K==GKind::WaitGroundbase)return reinterpret_cast<std::uintptr_t>(leaf::Wait_For_Groundbase_VX(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));
 if constexpr(K==GKind::WaitStarbase)return reinterpret_cast<std::uintptr_t>(leaf::Wait_For_Ground_Base_WJ(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));
 if constexpr(K==GKind::EvaluateTypeList)return reinterpret_cast<std::uintptr_t>(leaf::Evaluate_Type_List_WQ(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));
 if constexpr(K==GKind::FindDeadlyEnemy)return reinterpret_cast<std::uintptr_t>(leaf::Find_Deadly_Enemy_WR(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));
 if constexpr(K==GKind::PurgeGoals)return static_cast<std::uintptr_t>(leaf::Purge_AI_Goals_ZE(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));
 if constexpr(K==GKind::ApplyMarkup)return reinterpret_cast<std::uintptr_t>(leaf::Set_Cinematic_Weight_WR(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));
 if constexpr(K==GKind::FindPath)return reinterpret_cast<std::uintptr_t>(leaf::LuaFindPathClass_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::StoryEvent)return reinterpret_cast<std::uintptr_t>(leaf::LuaStoryEventClass_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::EvaluateGalactic)return reinterpret_cast<std::uintptr_t>(leaf::Evaluate_In_Galactic_Context_WS(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));
 if constexpr(K==GKind::IsCampaign)return reinterpret_cast<std::uintptr_t>(leaf::Return_Last_Player_Bool_TV());
 if constexpr(K==GKind::FindNearest)return reinterpret_cast<std::uintptr_t>(leaf::Find_Nearest_WU(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));
 if constexpr(K==GKind::GameMessage)return reinterpret_cast<std::uintptr_t>(leaf::LuaGameMessageClass_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::RetryDialog)return leaf::ActivateRetryDialog_Notify_LY();
 if constexpr(K==GKind::StoryFlag)return reinterpret_cast<std::uintptr_t>(leaf::Check_AI_Story_Flag_WK(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));
 if constexpr(K==GKind::StoryPlot)return reinterpret_cast<std::uintptr_t>(leaf::Get_Story_Plot_WW(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));
 if constexpr(K==GKind::PointCamera)return reinterpret_cast<std::uintptr_t>(leaf::LuaPointCamera_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::LetterBoxOn)return engine::ui::Letter_Box_On_Command();
 if constexpr(K==GKind::LetterBoxOff)return engine::ui::Letter_Box_Off_Command();
 if constexpr(K==GKind::LetterBoxIn)return reinterpret_cast<std::uintptr_t>(leaf::LuaLetterBoxIn_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::LetterBoxOut)return reinterpret_cast<std::uintptr_t>(leaf::LuaLetterBoxOut_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::FadeScreenIn)return reinterpret_cast<std::uintptr_t>(leaf::LuaFadeScreenIn_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::TransitionCinematicTargetKey)return reinterpret_cast<std::uintptr_t>(leaf::LuaTransitionCinematicTargetKey_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::ForceWeather)return reinterpret_cast<std::uintptr_t>(leaf::LuaForceWeather_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::ResumeModeMusic)return static_cast<std::uintptr_t>(leaf_ec::LuaResumeModeBasedMusicClass_Call_Global_With_True(p));
 if constexpr(K==GKind::StopAllMusic)return static_cast<std::uintptr_t>(audio::Clear_Primary_Music_Playback());
 if constexpr(K==GKind::PlayMusic)return reinterpret_cast<std::uintptr_t>(leaf::LuaPlayMusicClass_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::StopBinkMovie)return reinterpret_cast<std::uintptr_t>(leaf_ed::LuaStopBinkMovie_Call_Bink_Close_If_Started(p));
 if constexpr(K==GKind::PlayBinkMovie)return reinterpret_cast<std::uintptr_t>(leaf::LuaPlayBinkMovie_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::PromoteSpaceLayer)return reinterpret_cast<std::uintptr_t>(leaf::LuaPromoteToSpaceCinematicLayer_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::EnableFog)return reinterpret_cast<std::uintptr_t>(leaf::LuaEnableFog_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::NearestSpaceField)return reinterpret_cast<std::uintptr_t>(leaf::Find_Nearest_Space_Field_WU(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));
 if constexpr(K==GKind::HideSubObject)return reinterpret_cast<std::uintptr_t>(leaf::LuaHideSubObject_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::HideObject)return reinterpret_cast<std::uintptr_t>(leaf::LuaHideObject_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::CinematicTransport)return reinterpret_cast<std::uintptr_t>(leaf::LuaCreateCinematicTransport_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::CinematicZoom)return reinterpret_cast<std::uintptr_t>(leaf::LuaCinematicZoom_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::TransitionToTacticalCamera)return reinterpret_cast<std::uintptr_t>(leaf::LuaTransitionToTacticalCamera_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::TransitionCinematicCameraKey)return reinterpret_cast<std::uintptr_t>(leaf::LuaTransitionCinematicCameraKey_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::SetCinematicCameraKey)return reinterpret_cast<std::uintptr_t>(leaf::LuaSetCinematicCameraKey_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::SetCinematicTargetKey)return reinterpret_cast<std::uintptr_t>(leaf::LuaSetCinematicTargetKey_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::EndCinematicCamera){leaf::Reset_Global_Mode_SC();return 0;}
 if constexpr(K==GKind::StartCinematicCamera)return reinterpret_cast<std::uintptr_t>(leaf::LuaStartCinematicCamera_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::FindAllHints)return reinterpret_cast<std::uintptr_t>(leaf::LuaFindAllHintsCommandClass_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::AssembleFleet)return reinterpret_cast<std::uintptr_t>(leaf::Assemble_Fleet_AAY(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));
 if constexpr(K==GKind::PlayLightning)return reinterpret_cast<std::uintptr_t>(leaf::Play_Lightning_Effect_WI(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));
 if constexpr(K==GKind::FogOfWar)return reinterpret_cast<std::uintptr_t>(leaf::LuaFOWRevealCommandClass_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::Nebula)return reinterpret_cast<std::uintptr_t>(leaf::Any_Static_Collider_Flag_WF(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));
 if constexpr(K==GKind::IonStorm)return reinterpret_cast<std::uintptr_t>(leaf::Any_Static_Collider_WJ(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));
 if constexpr(K==GKind::AsteroidField)return reinterpret_cast<std::uintptr_t>(leaf::Any_Static_Collider_WG(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));
 if constexpr(K==GKind::FindPlayer)return reinterpret_cast<std::uintptr_t>(leaf::Script_Find_Player_VY(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));
 if constexpr(K==GKind::FindAllObjects)return reinterpret_cast<std::uintptr_t>(leaf::Find_All_Objects_Of_Type_WN(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));
 if constexpr(K==GKind::SuspendAI)return reinterpret_cast<std::uintptr_t>(leaf::LuaSuspendAI_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::LockControls)return reinterpret_cast<std::uintptr_t>(leaf::LuaLockControls_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::RotateCameraTo)return reinterpret_cast<std::uintptr_t>(leaf::LuaRotateCameraTo_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::RotateCameraBy)return reinterpret_cast<std::uintptr_t>(leaf::LuaRotateCameraBy_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::ZoomCamera)return reinterpret_cast<std::uintptr_t>(leaf::LuaZoomCamera_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::CameraToFollow)return reinterpret_cast<std::uintptr_t>(leaf::LuaCameraToFollow_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::ScrollCameraTo)return reinterpret_cast<std::uintptr_t>(leaf::LuaScrollCameraTo_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::FadeScreenOut)return reinterpret_cast<std::uintptr_t>(leaf::LuaFadeScreenOut_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::FadeOn)return engine::ui::Fade_On_Command();
 if constexpr(K==GKind::FadeOff)return engine::ui::Fade_Off_Command();
 if constexpr(K==GKind::OppositeShield)return reinterpret_cast<std::uintptr_t>(leaf::Are_On_Opposite_Sides_Of_Shield_XA(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));
 if constexpr(K==GKind::FindHint)return reinterpret_cast<std::uintptr_t>(leaf::LuaFindMarkerCommandClass_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::Spawn)return reinterpret_cast<std::uintptr_t>(leaf::LuaSpawnUnitCommandClass_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::Reinforce)return reinterpret_cast<std::uintptr_t>(leaf::LuaReinforceCommandClass_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
 if constexpr(K==GKind::ProjectRange)return reinterpret_cast<std::uintptr_t>(leaf::Project_By_Unit_Range_WK(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));
 if constexpr(K==GKind::MostDefended)return reinterpret_cast<std::uintptr_t>(engine::lua::Query_Most_Defended(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a)));
 if constexpr(K==GKind::FindObjectType)return reinterpret_cast<std::uintptr_t>(leaf::LuaFindObjectType_Function_Call(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));
}
const char* const game_names[]={"EvaluatePerception","GiveDesireBonus","GetNextStarbaseType","GetNextGroundbaseType","WaitForGroundbase","WaitForStarbase","EvaluateTypeList","FindDeadlyEnemy","Purge_Goals","Apply_Markup","Find_Path","Story_Event","Evaluate_In_Galactic_Context","Is_Campaign_Game","Find_Nearest","Find_Object_Type","Get_Most_Defended_Position","Project_By_Unit_Range","Reinforce_Unit","Spawn_Unit","Find_Hint","Point_Camera_At","Get_Story_Plot","Check_Story_Flag","Activate_Retry_Dialog","Game_Message","Are_On_Opposite_Sides_Of_Shield","Fade_On","Fade_Off","Letter_Box_On","Letter_Box_Off","Letter_Box_In","Letter_Box_Out","Fade_Screen_In","Fade_Screen_Out","Scroll_Camera_To","Camera_To_Follow","Zoom_Camera","Rotate_Camera_By","Rotate_Camera_To","Lock_Controls","Suspend_AI","Find_All_Objects_Of_Type","Find_Player","Is_Point_In_Nebula","Is_Point_In_Ion_Storm","Is_Point_In_Asteroid_Field","FogOfWar","Play_Lightning_Effect","Assemble_Fleet","Find_All_Objects_With_Hint","Start_Cinematic_Camera","End_Cinematic_Camera","Set_Cinematic_Target_Key","Transition_Cinematic_Target_Key","Set_Cinematic_Camera_Key","Transition_Cinematic_Camera_Key","Transition_To_Tactical_Camera","Cinematic_Zoom","Create_Cinematic_Transport","Hide_Object","Hide_Sub_Object","Find_Nearest_Space_Field","Enable_Fog","Promote_To_Space_Cinematic_Layer","Play_Bink_Movie","Stop_Bink_Movie","Play_Music","Stop_All_Music","Resume_Mode_Based_Music","Force_Weather","Add_Radar_Blip","Remove_Radar_Blip","Add_Planet_Highlight","Remove_Planet_Highlight","Resume_Hyperspace_In","Stop_All_Speech","Remove_All_Text","Allow_Localized_SFX","Master_Volume_Restore","Get_Game_Mode","Set_Cinematic_Environment","Set_New_Environment","Start_Cinematic_Mode","End_Cinematic_Mode","Create_Generic_Object","Weather_Audio_Pause","Start_Cinematic_Space_Retreat","Do_End_Cinematic_Cleanup","Find_Best_Local_Threat_Center","SFXManager","Add_Objective","Is_Multiplayer_Mode","Cancel_Fast_Forward","GetCurrentTime","GameRandom","Spawn_From_Reinforcement_Pool","Spawn_Special_Weapon","Enable_Distance_Fog","Create_Position","GUI_Component_Visibility","GUI_Component_Enable","GUI_Component_Text","GUI_Component_Play_Anim","GUI_Component_Stop_Anim","GUI_Component_Color","GUI_Component_Blink","GUI_Component_Flash","GUI_Component_Stop_Flash","GUI_Text_Color","GUI_Button_Icon"};
constexpr std::uintptr_t game_type_tokens[]={0x140a444f0,0x140a44500,0x140a44520,0x140a44530,0x140a44540,0x140a44550,0x140a44570,0x140a44580,0x140a44590,0x140a445a0,0x140a445c0,0x140a445d0,0x140a445f0,0x140a44600,0x140a44610,0x140a43868,0x140a44630,0x140a44640,0x140a44660,0x140a44670,0x140a44690,0x140a43858,0x140a446b0,0x140a446c0,0x140a43888,0x140a446d0,0x140a446f0,0x140a437d8,0x140a437e8,0x140a437f8,0x140a43808,0x140a43818,0x140a43828,0x140a43838,0x140a43848,0x140a437c8,0x140a437b8,0x140a437a8,0x140a43798,0x140a43788,0x140a43778,0x140a43758,0x140a43878,0x140a44700,0x140a44710,0x140a44720,0x140a44730,0x140a44740,0x140a44760,0x140a44780,0x140a446a0,0x140a43738,0x140a43748,0x140a43898,0x140a438a8,0x140a438b8,0x140a438c8,0x140a438f8,0x140a43988,0x140a43908,0x140a438d8,0x140a438e8,0x140a44620,0x140a43918,0x140a43928,0x140a43948,0x140a43958,0x140a44790,0x140a447a0,0x140a447b0,0x140a43968,0x140a447c0,0x140a447d0,0x140a447e0,0x140a447f0,0x140a43978,0x140a43998,0x140a439a8,0x140a439b8,0x140a439c8,0x140a439d8,0x140a439e8,0x140a439f8,0x140a43a08,0x140a43a18,0x140a44680,0x140a43a28,0x140a43a38,0x140a43a48,0x140a448b0,0x140a448c0,0x140a445e0,0x140a43a58,0x140a448d0,0x140a43a68,0x140a43a78,0x140a448e0,0x140a448f0,0x140a44900,0x140a43768,0x140a44800,0x140a44810,0x140a44820,0x140a44830,0x140a44840,0x140a44850,0x140a44860,0x140a44870,0x140a44880,0x140a44890,0x140a448a0};
const auto& Game_Command_Tables(){static const auto tables=[] {std::array<engine::lua::User_Method_Table,game_command_count> t;for(auto& v:t)v=engine::lua::User_Table();
 t[0].Descriptor=Game_Descriptor<GKind::EvaluatePerception>;t[0].Invoke=Game_Invoke<GKind::EvaluatePerception>;
 t[1].Descriptor=Game_Descriptor<GKind::GiveDesireBonus>;t[1].Invoke=Game_Invoke<GKind::GiveDesireBonus>;
 t[2].Descriptor=Game_Descriptor<GKind::NextStarbase>;t[2].Invoke=Game_Invoke<GKind::NextStarbase>;
 t[3].Descriptor=Game_Descriptor<GKind::NextGroundbase>;t[3].Invoke=Game_Invoke<GKind::NextGroundbase>;
 t[4].Descriptor=Game_Descriptor<GKind::WaitGroundbase>;t[4].Invoke=Game_Invoke<GKind::WaitGroundbase>;
 t[5].Descriptor=Game_Descriptor<GKind::WaitStarbase>;t[5].Invoke=Game_Invoke<GKind::WaitStarbase>;
 t[6].Descriptor=Game_Descriptor<GKind::EvaluateTypeList>;t[6].Invoke=Game_Invoke<GKind::EvaluateTypeList>;
 t[7].Descriptor=Game_Descriptor<GKind::FindDeadlyEnemy>;t[7].Invoke=Game_Invoke<GKind::FindDeadlyEnemy>;
 t[8].Descriptor=Game_Descriptor<GKind::PurgeGoals>;t[8].Invoke=Game_Invoke<GKind::PurgeGoals>;
 t[9].Descriptor=Game_Descriptor<GKind::ApplyMarkup>;t[9].Invoke=Game_Invoke<GKind::ApplyMarkup>;
 t[10].Descriptor=Game_Descriptor<GKind::FindPath>;t[10].Invoke=Game_Invoke<GKind::FindPath>;
 t[11].Descriptor=Game_Descriptor<GKind::StoryEvent>;t[11].Invoke=Game_Invoke<GKind::StoryEvent>;
 t[12].Descriptor=Game_Descriptor<GKind::EvaluateGalactic>;t[12].Invoke=Game_Invoke<GKind::EvaluateGalactic>;
 t[13].Descriptor=Game_Descriptor<GKind::IsCampaign>;t[13].Invoke=Game_Invoke<GKind::IsCampaign>;
 t[14].Descriptor=Game_Descriptor<GKind::FindNearest>;t[14].Invoke=Game_Invoke<GKind::FindNearest>;
 t[15].Descriptor=Game_Descriptor<GKind::FindObjectType>;t[15].Invoke=Game_Invoke<GKind::FindObjectType>;
 t[16].Descriptor=Game_Descriptor<GKind::MostDefended>;t[16].Invoke=Game_Invoke<GKind::MostDefended>;
 t[17].Descriptor=Game_Descriptor<GKind::ProjectRange>;t[17].Invoke=Game_Invoke<GKind::ProjectRange>;
 t[18].Descriptor=Game_Descriptor<GKind::Reinforce>;t[18].Invoke=Game_Invoke<GKind::Reinforce>;
 t[19].Descriptor=Game_Descriptor<GKind::Spawn>;t[19].Invoke=Game_Invoke<GKind::Spawn>;
 t[20].Descriptor=Game_Descriptor<GKind::FindHint>;t[20].Invoke=Game_Invoke<GKind::FindHint>;
 t[21].Descriptor=Game_Descriptor<GKind::PointCamera>;t[21].Invoke=Game_Invoke<GKind::PointCamera>;
 t[22].Descriptor=Game_Descriptor<GKind::StoryPlot>;t[22].Invoke=Game_Invoke<GKind::StoryPlot>;
 t[23].Descriptor=Game_Descriptor<GKind::StoryFlag>;t[23].Invoke=Game_Invoke<GKind::StoryFlag>;
 t[24].Descriptor=Game_Descriptor<GKind::RetryDialog>;t[24].Invoke=Game_Invoke<GKind::RetryDialog>;
 t[25].Descriptor=Game_Descriptor<GKind::GameMessage>;t[25].Invoke=Game_Invoke<GKind::GameMessage>;
 t[26].Descriptor=Game_Descriptor<GKind::OppositeShield>;t[26].Invoke=Game_Invoke<GKind::OppositeShield>;
 t[27].Descriptor=Game_Descriptor<GKind::FadeOn>;t[27].Invoke=Game_Invoke<GKind::FadeOn>;
 t[28].Descriptor=Game_Descriptor<GKind::FadeOff>;t[28].Invoke=Game_Invoke<GKind::FadeOff>;
 t[29].Descriptor=Game_Descriptor<GKind::LetterBoxOn>;t[29].Invoke=Game_Invoke<GKind::LetterBoxOn>;
 t[30].Descriptor=Game_Descriptor<GKind::LetterBoxOff>;t[30].Invoke=Game_Invoke<GKind::LetterBoxOff>;
 t[31].Descriptor=Game_Descriptor<GKind::LetterBoxIn>;t[31].Invoke=Game_Invoke<GKind::LetterBoxIn>;
 t[32].Descriptor=Game_Descriptor<GKind::LetterBoxOut>;t[32].Invoke=Game_Invoke<GKind::LetterBoxOut>;
 t[33].Descriptor=Game_Descriptor<GKind::FadeScreenIn>;t[33].Invoke=Game_Invoke<GKind::FadeScreenIn>;
 t[34].Descriptor=Game_Descriptor<GKind::FadeScreenOut>;t[34].Invoke=Game_Invoke<GKind::FadeScreenOut>;
t[35].Descriptor=Game_Descriptor<GKind::ScrollCameraTo>;t[35].Invoke=Game_Invoke<GKind::ScrollCameraTo>;
t[36].Descriptor=Game_Descriptor<GKind::CameraToFollow>;t[36].Invoke=Game_Invoke<GKind::CameraToFollow>;
t[37].Descriptor=Game_Descriptor<GKind::ZoomCamera>;t[37].Invoke=Game_Invoke<GKind::ZoomCamera>;
t[38].Descriptor=Game_Descriptor<GKind::RotateCameraBy>;t[38].Invoke=Game_Invoke<GKind::RotateCameraBy>;
t[39].Descriptor=Game_Descriptor<GKind::RotateCameraTo>;t[39].Invoke=Game_Invoke<GKind::RotateCameraTo>;
t[40].Descriptor=Game_Descriptor<GKind::LockControls>;t[40].Invoke=Game_Invoke<GKind::LockControls>;
t[41].Descriptor=Game_Descriptor<GKind::SuspendAI>;t[41].Invoke=Game_Invoke<GKind::SuspendAI>;
t[42].Descriptor=Game_Descriptor<GKind::FindAllObjects>;t[42].Invoke=Game_Invoke<GKind::FindAllObjects>;
t[43].Descriptor=Game_Descriptor<GKind::FindPlayer>;t[43].Invoke=Game_Invoke<GKind::FindPlayer>;
t[44].Descriptor=Game_Descriptor<GKind::Nebula>;t[44].Invoke=Game_Invoke<GKind::Nebula>;
t[45].Descriptor=Game_Descriptor<GKind::IonStorm>;t[45].Invoke=Game_Invoke<GKind::IonStorm>;
t[46].Descriptor=Game_Descriptor<GKind::AsteroidField>;t[46].Invoke=Game_Invoke<GKind::AsteroidField>;
t[47].Descriptor=Game_Descriptor<GKind::FogOfWar>;t[47].Invoke=Game_Invoke<GKind::FogOfWar>;
t[48].Descriptor=Game_Descriptor<GKind::PlayLightning>;t[48].Invoke=Game_Invoke<GKind::PlayLightning>;
t[49].Descriptor=Game_Descriptor<GKind::AssembleFleet>;t[49].Invoke=Game_Invoke<GKind::AssembleFleet>;
t[50].Descriptor=Game_Descriptor<GKind::FindAllHints>;t[50].Invoke=Game_Invoke<GKind::FindAllHints>;
t[51].Descriptor=Game_Descriptor<GKind::StartCinematicCamera>;t[51].Invoke=Game_Invoke<GKind::StartCinematicCamera>;
t[52].Descriptor=Game_Descriptor<GKind::EndCinematicCamera>;t[52].Invoke=Game_Invoke<GKind::EndCinematicCamera>;
t[53].Descriptor=Game_Descriptor<GKind::SetCinematicTargetKey>;t[53].Invoke=Game_Invoke<GKind::SetCinematicTargetKey>;
t[54].Descriptor=Game_Descriptor<GKind::TransitionCinematicTargetKey>;t[54].Invoke=Game_Invoke<GKind::TransitionCinematicTargetKey>;
t[55].Descriptor=Game_Descriptor<GKind::SetCinematicCameraKey>;t[55].Invoke=Game_Invoke<GKind::SetCinematicCameraKey>;
t[56].Descriptor=Game_Descriptor<GKind::TransitionCinematicCameraKey>;t[56].Invoke=Game_Invoke<GKind::TransitionCinematicCameraKey>;
t[57].Descriptor=Game_Descriptor<GKind::TransitionToTacticalCamera>;t[57].Invoke=Game_Invoke<GKind::TransitionToTacticalCamera>;
t[58].Descriptor=Game_Descriptor<GKind::CinematicZoom>;t[58].Invoke=Game_Invoke<GKind::CinematicZoom>;
t[59].Descriptor=Game_Descriptor<GKind::CinematicTransport>;t[59].Invoke=Game_Invoke<GKind::CinematicTransport>;
t[60].Descriptor=Game_Descriptor<GKind::HideObject>;t[60].Invoke=Game_Invoke<GKind::HideObject>;
t[61].Descriptor=Game_Descriptor<GKind::HideSubObject>;t[61].Invoke=Game_Invoke<GKind::HideSubObject>;
t[62].Descriptor=Game_Descriptor<GKind::NearestSpaceField>;t[62].Invoke=Game_Invoke<GKind::NearestSpaceField>;
t[63].Descriptor=Game_Descriptor<GKind::EnableFog>;t[63].Invoke=Game_Invoke<GKind::EnableFog>;
t[64].Descriptor=Game_Descriptor<GKind::PromoteSpaceLayer>;t[64].Invoke=Game_Invoke<GKind::PromoteSpaceLayer>;
t[65].Descriptor=Game_Descriptor<GKind::PlayBinkMovie>;t[65].Invoke=Game_Invoke<GKind::PlayBinkMovie>;
t[66].Descriptor=Game_Descriptor<GKind::StopBinkMovie>;t[66].Invoke=Game_Invoke<GKind::StopBinkMovie>;
t[67].Descriptor=Game_Descriptor<GKind::PlayMusic>;t[67].Invoke=Game_Invoke<GKind::PlayMusic>;
t[68].Descriptor=Game_Descriptor<GKind::StopAllMusic>;t[68].Invoke=Game_Invoke<GKind::StopAllMusic>;
t[69].Descriptor=Game_Descriptor<GKind::ResumeModeMusic>;t[69].Invoke=Game_Invoke<GKind::ResumeModeMusic>;
t[70].Descriptor=Game_Descriptor<GKind::ForceWeather>;t[70].Invoke=Game_Invoke<GKind::ForceWeather>;
t[71].Descriptor=Game_Descriptor<GKind::AddRadarBlip>;t[71].Invoke=Game_Invoke<GKind::AddRadarBlip>;
t[72].Descriptor=Game_Descriptor<GKind::RemoveRadarBlip>;t[72].Invoke=Game_Invoke<GKind::RemoveRadarBlip>;
t[73].Descriptor=Game_Descriptor<GKind::AddPlanetHighlight>;t[73].Invoke=Game_Invoke<GKind::AddPlanetHighlight>;
t[74].Descriptor=Game_Descriptor<GKind::RemovePlanetHighlight>;t[74].Invoke=Game_Invoke<GKind::RemovePlanetHighlight>;
t[75].Descriptor=Game_Descriptor<GKind::ResumeHyperspaceIn>;t[75].Invoke=Game_Invoke<GKind::ResumeHyperspaceIn>;
t[76].Descriptor=Game_Descriptor<GKind::StopAllSpeech>;t[76].Invoke=Game_Invoke<GKind::StopAllSpeech>;
t[77].Descriptor=Game_Descriptor<GKind::RemoveAllText>;t[77].Invoke=Game_Invoke<GKind::RemoveAllText>;
t[78].Descriptor=Game_Descriptor<GKind::AllowLocalizedSFX>;t[78].Invoke=Game_Invoke<GKind::AllowLocalizedSFX>;
t[79].Descriptor=Game_Descriptor<GKind::MasterVolumeRestore>;t[79].Invoke=Game_Invoke<GKind::MasterVolumeRestore>;
t[80].Descriptor=Game_Descriptor<GKind::GetGameMode>;t[80].Invoke=Game_Invoke<GKind::GetGameMode>;
t[81].Descriptor=Game_Descriptor<GKind::SetCinematicEnvironment>;t[81].Invoke=Game_Invoke<GKind::SetCinematicEnvironment>;
t[82].Descriptor=Game_Descriptor<GKind::SetNewEnvironment>;t[82].Invoke=Game_Invoke<GKind::SetNewEnvironment>;
t[83].Descriptor=Game_Descriptor<GKind::StartCinematicMode>;t[83].Invoke=Game_Invoke<GKind::StartCinematicMode>;
t[84].Descriptor=Game_Descriptor<GKind::EndCinematicMode>;t[84].Invoke=Game_Invoke<GKind::EndCinematicMode>;
t[85].Descriptor=Game_Descriptor<GKind::CreateGenericObject>;t[85].Invoke=Game_Invoke<GKind::CreateGenericObject>;
t[86].Descriptor=Game_Descriptor<GKind::WeatherAudioPause>;t[86].Invoke=Game_Invoke<GKind::WeatherAudioPause>;
t[87].Descriptor=Game_Descriptor<GKind::StartCinematicSpaceRetreat>;t[87].Invoke=Game_Invoke<GKind::StartCinematicSpaceRetreat>;
t[88].Descriptor=Game_Descriptor<GKind::EndCinematicCleanup>;t[88].Invoke=Game_Invoke<GKind::EndCinematicCleanup>;
t[89].Descriptor=Game_Descriptor<GKind::BestLocalThreatCenter>;t[89].Invoke=Game_Invoke<GKind::BestLocalThreatCenter>;
t[90].Descriptor=Game_Descriptor<GKind::SFXManager>;t[90].Invoke=Game_Invoke<GKind::SFXManager>;
t[91].Descriptor=Game_Descriptor<GKind::AddObjective>;t[91].Invoke=Game_Invoke<GKind::AddObjective>;
t[92].Descriptor=Game_Descriptor<GKind::IsMultiplayerMode>;t[92].Invoke=Game_Invoke<GKind::IsMultiplayerMode>;
t[93].Descriptor=Game_Descriptor<GKind::CancelFastForward>;t[93].Invoke=Game_Invoke<GKind::CancelFastForward>;
t[94].Descriptor=Game_Descriptor<GKind::CurrentTime>;t[94].Invoke=Game_Invoke<GKind::CurrentTime>;
t[95].Descriptor=Game_Descriptor<GKind::GameRandom>;t[95].Invoke=Game_Invoke<GKind::GameRandom>;
t[96].Descriptor=Game_Descriptor<GKind::SpawnReinforcementPool>;t[96].Invoke=Game_Invoke<GKind::SpawnReinforcementPool>;
t[97].Descriptor=Game_Descriptor<GKind::SpawnSpecialWeapon>;t[97].Invoke=Game_Invoke<GKind::SpawnSpecialWeapon>;
t[98].Descriptor=Game_Descriptor<GKind::EnableDistanceFog>;t[98].Invoke=Game_Invoke<GKind::EnableDistanceFog>;
t[99].Descriptor=Game_Descriptor<GKind::CreatePosition>;t[99].Invoke=Game_Invoke<GKind::CreatePosition>;
t[100].Descriptor=Game_Descriptor<GKind::GUIVisibility>;t[100].Invoke=Game_Invoke<GKind::GUIVisibility>;
t[101].Descriptor=Game_Descriptor<GKind::GUIEnable>;t[101].Invoke=Game_Invoke<GKind::GUIEnable>;
t[102].Descriptor=Game_Descriptor<GKind::GUIText>;t[102].Invoke=Game_Invoke<GKind::GUIText>;
t[103].Descriptor=Game_Descriptor<GKind::GUIPlayAnim>;t[103].Invoke=Game_Invoke<GKind::GUIPlayAnim>;
t[104].Descriptor=Game_Descriptor<GKind::GUIStopAnim>;t[104].Invoke=Game_Invoke<GKind::GUIStopAnim>;
t[105].Descriptor=Game_Descriptor<GKind::GUIColor>;t[105].Invoke=Game_Invoke<GKind::GUIColor>;
t[106].Descriptor=Game_Descriptor<GKind::GUIBlink>;t[106].Invoke=Game_Invoke<GKind::GUIBlink>;
t[107].Descriptor=Game_Descriptor<GKind::GUIFlash>;t[107].Invoke=Game_Invoke<GKind::GUIFlash>;
t[108].Descriptor=Game_Descriptor<GKind::GUIStopFlash>;t[108].Invoke=Game_Invoke<GKind::GUIStopFlash>;
t[109].Descriptor=Game_Descriptor<GKind::GUITextColor>;t[109].Invoke=Game_Invoke<GKind::GUITextColor>;
t[110].Descriptor=Game_Descriptor<GKind::GUIButtonIcon>;t[110].Invoke=Game_Invoke<GKind::GUIButtonIcon>;
return t;}();return tables;}
}
const void* engine::lua::Game_Command_Type(Game_Command kind) noexcept{static const auto records=[] {std::array<Game_Command_Record,game_command_count> r;for(auto& v:r)v={0,User_Type()};return r;}();return &records[static_cast<unsigned>(kind)];}
bool engine::lua::Game_Command_Identity(const void* p,std::uintptr_t& token) noexcept {
    // Game_Command_Type returns elements of a single stable descriptor array.
    // Use integer offsets since the common miss is an unrelated Lua type.
    static_assert(std::size(game_type_tokens) == game_command_count);
    const auto base = reinterpret_cast<std::uintptr_t>(Game_Command_Type(static_cast<Game_Command>(0)));
    const auto offset = reinterpret_cast<std::uintptr_t>(p) - base;
    if (offset >= sizeof(Game_Command_Record) * game_command_count || offset % sizeof(Game_Command_Record)) return false;
    token = game_type_tokens[offset / sizeof(Game_Command_Record)];
    return true;
}
const char* engine::lua::Game_Command_Name(Game_Command kind) noexcept{return game_names[static_cast<unsigned>(kind)];}
namespace {
struct Command_Member {char Base[0x28];engine::lua::User_Call Call;void* Owner;std::uint8_t Bound;};
static_assert(sizeof(Command_Member)==0x40 && offsetof(Command_Member,Owner)==0x30 && offsetof(Command_Member,Bound)==0x38);
template<auto F>std::uintptr_t SFX_Invoke(void* p,std::uintptr_t s,std::uintptr_t a,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(F(static_cast<luascript::LuaUserVar*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));}
void Bind_Command_Member(void* owner,const char* name,engine::lua::User_Call call){
 auto* member=static_cast<Command_Member*>(game_stl::Game_New(0x40));bool ready=false;
 try{leaf::Construct_Lua_User_WI(member,0,0);ready=true;engine::lua::Install_User_Table(member,true);member->Call=call;member->Owner=owner;member->Bound=0;leaf::Set_Named_Reference_TZ(owner,name,member);}
 catch(...){if(ready)engine::lua::Destroy_User_Value(member,1,0x40);else game_stl::Game_Delete(member,0x40);throw;}
}
std::uintptr_t Time_Frame(void* p,std::uintptr_t s,std::uintptr_t a,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::LuaGetTime_Frame(static_cast<leaf::lua_ag::LuaGetTime*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));}
std::uintptr_t Time_Galactic(void* p,std::uintptr_t s,std::uintptr_t a,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(leaf::LuaGetTime_Galactic_Time(static_cast<leaf::lua_ag::LuaGetTime*>(p),reinterpret_cast<luascript::LuaScriptClass*>(s),reinterpret_cast<luascript::LuaTable*>(a)));}
std::uintptr_t Forward19(void* p,std::uintptr_t s,std::uintptr_t a,std::uintptr_t r){return leaf::Forward_Lua_Slot_19_RZ(p,reinterpret_cast<void*>(s),a,r);}
std::uintptr_t Forward20(void* p,std::uintptr_t s,std::uintptr_t a,std::uintptr_t r){return reinterpret_cast<std::uintptr_t>(leaf::Lua_Thread_Get_Name_SA(p,reinterpret_cast<void*>(s),reinterpret_cast<void*>(a),r));}
struct Time_Command_Table {engine::lua::User_Method_Table Base;engine::lua::User_Call Frame,Galactic;};
struct Random_Command_Table {engine::lua::User_Method_Table Base;engine::lua::User_Call Float;};
static_assert(offsetof(Time_Command_Table,Frame)==19*8 && offsetof(Time_Command_Table,Galactic)==20*8 && sizeof(Time_Command_Table)==21*8);
static_assert(offsetof(Random_Command_Table,Float)==19*8 && sizeof(Random_Command_Table)==20*8);
const engine::lua::User_Method_Table* Complete_Command_Table(GKind kind){
 if(kind==GKind::CurrentTime){static const Time_Command_Table t{Game_Command_Tables()[static_cast<unsigned>(GKind::CurrentTime)],Time_Frame,Time_Galactic};return &t.Base;}
 if(kind==GKind::GameRandom){static const Random_Command_Table t{Game_Command_Tables()[static_cast<unsigned>(GKind::GameRandom)],SFX_Invoke<leaf::LuaGameRandom_Get_Float>};return &t.Base;}
 return &Game_Command_Tables()[static_cast<unsigned>(kind)];
}
void Bind_Time_Random_Members(void* p,GKind kind){
 if(kind==GKind::CurrentTime){Bind_Command_Member(p,"Frame",Forward19);Bind_Command_Member(p,"Galactic_Time",Forward20);}
 else {Bind_Command_Member(p,"Get_Float",Forward19);Bind_Command_Member(p,"Free_Random",SFX_Invoke<leaf::LuaGameRandom_Free_Random>);}
}
void Bind_Command_Members(void* p){
 Bind_Command_Member(p,"Allow_Localized_SFXEvents",SFX_Invoke<leaf::LuaSFXCommandsClassClass_Allow_Localized_SFXEvents>);
 Bind_Command_Member(p,"Allow_Unit_Reponse_VO",SFX_Invoke<leaf::LuaSFXCommandsClassClass_Allow_Unit_Reponse_VO>);
 Bind_Command_Member(p,"Allow_HUD_VO",SFX_Invoke<leaf::LuaSFXCommandsClassClass_Allow_HUD_VO>);
 Bind_Command_Member(p,"Allow_Ambient_VO",SFX_Invoke<leaf::LuaSFXCommandsClassClass_Allow_Ambient_VO>);
 Bind_Command_Member(p,"Allow_Enemy_Sighted_VO",SFX_Invoke<leaf::LuaSFXCommandsClassClass_Allow_Enemy_Sighted_VO>);
}
}
void* engine::lua::Construct_Game_Command(void* p,Game_Command kind){leaf::Construct_Lua_User_WI(p,0,1);*static_cast<const User_Method_Table**>(p)=Complete_Command_Table(kind);if(kind==Game_Command::FogOfWar || kind==Game_Command::SFXManager || kind==Game_Command::CurrentTime || kind==Game_Command::GameRandom){try{if(kind==Game_Command::FogOfWar)Bind_Fog_Members(p);else if(kind==Game_Command::SFXManager)Bind_Command_Members(p);else Bind_Time_Random_Members(p,kind);}catch(...){Destroy_User_Value(p,0,0x28);throw;}}return p;}
void* engine::lua::New_Game_Command(Game_Command kind){void* p=game_stl::Game_New(0x28);if(kind!=Game_Command::WaitGroundbase && kind!=Game_Command::WaitStarbase && kind!=Game_Command::FogOfWar)std::memset(p,0,0x28);try{return Construct_Game_Command(p,kind);}catch(...){game_stl::Game_Delete(p,0x28);throw;}}
void engine::lua::Publish_Game_Command(void* script,Game_Command kind){Publish_Startup_Builtin(script,New_Game_Command(kind),Game_Command_Name(kind));}
void* engine::lua::Query_Next_Base(void* self,void* script,void* input,bool ground){
 auto* args=static_cast<luascript::LuaTable*>(input);const auto count=luascript::Param_Count(args);
 if(count!=1){leaf::Script_Error_VR(script,ground?"GetNextGroundbaseType : invalid number of parameters.  Expected 1, got %d.":"GetNextStarbaseType : invalid number of parameters.  Expected 1, got %d.",count);return nullptr;}
 auto* value=luascript::Param(args,0);luascript::LuaVar* planet=nullptr;
 if(value){value->AddRef();With_Reference(value,[&]{if(luascript::Is_Kind_Of(value,0x140a43b18)){value->AddRef();planet=value;}});}
 return With_Reference(planet,[&]()->void* {
  auto* object=planet?*reinterpret_cast<std::uint8_t**>(reinterpret_cast<std::uint8_t*>(planet)+0x60):nullptr;
  if(!object || object[0x335]==0xff){leaf::Script_Error_VR(script,ground?"GetNextGroundbaseType : invalid parameter type.  Expected planet game object.":"GetNextStarbaseType : invalid parameter type.  Expected planet game object.");return nullptr;}
  void* behavior=(*reinterpret_cast<void*(***)(void*,std::uint32_t)>(object))[2](object,3);
  // Interface dispatch can reenter; preserve the original wrapper payload reload.
  object=*reinterpret_cast<std::uint8_t**>(reinterpret_cast<std::uint8_t*>(planet)+0x60);
  if(!object){leaf::Script_Error_VR(script,ground?"GetNextGroundbaseType : invalid parameter type.  Expected planet game object.":"GetNextStarbaseType : invalid parameter type.  Expected planet game object.");return nullptr;}
  void* type=ground?leaf::PlanetaryBehaviorClass_Next_Ground_Base_NK(behavior,object):leaf::Next_Starbase_Type_NE(behavior,object);if(!type)return nullptr;
  auto* wrapped=static_cast<luascript::LuaVar*>(Wrap_Type(type,script));if(wrapped)wrapped->AddRef();
  return With_Reference(wrapped,[&]()->void* {return luascript::Return_Variable(static_cast<luascript::LuaUserVar*>(self),wrapped);});
 });
}

// Shared native static adapters and Lua invocation use the same service owners.
int engine::lua::Stop_All_Speech(){leaf::Close_All_Audio_Streams_OE(&audio::Primary_Audio().Ambient);return 0;}
int engine::lua::Remove_All_Text(){leaf::Clear_Named_Buttons_VS(engine::ui::Command_Bar());return 0;}
int engine::lua::End_Cinematic_Mode(){leaf::Reset_State_Block(engine::camera::Motion_System());return 0;}

int engine::lua::Cancel_Fast_Forward(){leaf::Reset_Mode_Button_Color_PG(engine::ui::Command_Bar());return 0;}
