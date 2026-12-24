#include "game/ui/gameplay_options.hpp"
#include "game/platform/steam_context.hpp"
#include "game/modes/land_pathfinder.hpp"
#include "game/render/blob.hpp"
#include "game/gameobject/registry_resources.hpp"
#include "game/leaf/leaf_acj/leaf_api_acj.hpp"
#include "game/ui/battle_load.hpp"
#include "game/simulation/company_combatant.hpp"
#include "game/ui/land_auto_resolve.hpp"
#include "game/simulation/base_combatant.hpp"
#include "game/simulation/squadron_combatant.hpp"
#include "game/events/ev_c/move_object_to_object_event.hpp"
#include "game/story/planet_events.hpp"
#include "game/factions/notice_text.hpp"
#include "game/ai/group_scratch.hpp"
#include "game/ai/plan_behavior.hpp"
#include "game/ai/budget_category.hpp"
#include "game/ai/execution_path.hpp"
#include "game/ai/free_store.hpp"
#include "game/ai/perception_selectors.hpp"
#include "game/ai/perception_scratch.hpp"
#include "game/ai/travel_matrices.hpp"
#include "game/production/pending_records.hpp"
#include "game/behaviors/locomotor_runtime.hpp"
#include "game/modes/galactic_pathfinder.hpp"
#include "game/pathfinding/space_pathfinder.hpp"
#include "game/render/draw_primitive_registry.hpp"
#include "game/ui/render_pointer_vectors.hpp"
#include "game/io/story_log.hpp"
#include "game/ai/area_match_scratch.hpp"
#include "game/foundation/trivial_hash_cleanup.hpp"
#include "game/foundation/byte_calculation.hpp"
#include "game/ai/perception_parameters.hpp"
#include "game/foundation/record_vector_cleanup.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/ai/budget_category.hpp"
#include "game/foundation/formation_member_count.hpp"
#include "game/foundation/last_formation_order.hpp"
#include "game/gameobject/animation_state.hpp"
#include "game/leaf/leaf_nx/leaf_api_nx.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/modes/indexed_access.hpp"
#include "game/gameobject/hardpoint_count.hpp"
#include "game/render/geometry_triangle_count.hpp"
#include "game/statics/model_slot_settings.hpp"
#include "game/statics/record104_storage.hpp"
#include "game/gameobject/team_types.hpp"
#include "game/statics/record12_storage.hpp"
#include "game/modes/fighter_cells.hpp"
#include "game/modes/mode_dispatch.hpp"
#include "game/players/ship_names.hpp"
#include "game/players/deferred_players.hpp"
#include "game/foundation/story_flags.hpp"
#include "game/ui/preview_lists.hpp"
#include "game/lua/script/diagnostics.hpp"
#include "game/video/playback.hpp"
#include "game/maps/catalog.hpp"
#include "game/resources/black_market_items.hpp"
#include "game/audio/weather_audio.hpp"
#include "game/render/asset_loading.hpp"
#include "game/render/lens_flare_database.hpp"
#include "game/render/lens_flare.hpp"
#include "game/render/light_database.hpp"
#include "game/lua/script/global_values.hpp"
#include "game/ai/scoring_manager.hpp"
#include "game/ai/terrain_effectiveness.hpp"
#include "game/ai/contrast_settings.hpp"
#include "game/ai/hint_sets.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/ai/perception_runtime.hpp"
#include "game/foundation/movement_classes.hpp"
#include "game/ability/stun_runtime.hpp"
#include "game/ability/summon_runtime.hpp"
#include "game/ability/permanent_weapon_swap_runtime.hpp"
#include "game/ability/blast_runtime.hpp"
#include "game/ability/tactical_bribe_runtime.hpp"
#include "game/ability/black_market_runtime.hpp"
#include "game/ability/corrupt_systems_runtime.hpp"
#include "game/ability/radioactive_contaminate_runtime.hpp"
#include "game/ability/infection_runtime.hpp"
#include "game/ability/hack_super_weapon_runtime.hpp"
#include "game/ability/bounty_on_faction_runtime.hpp"
#include "game/ability/remote_bomb_runtime.hpp"
#include "game/ability/corruption_runtime.hpp"
#include "game/ability/galactic_sabotage_runtime.hpp"
#include "game/ability/leech_shields_runtime.hpp"
#include "game/ability/buzz_droids_runtime.hpp"
#include "game/ability/spawn_runtime.hpp"
#include "game/ability/proximity_mines_runtime.hpp"
#include "game/ability/cluster_bomb_runtime.hpp"
#include "game/ability/shield_flare_runtime.hpp"
#include "game/ability/force_cloak_runtime.hpp"
#include "game/ability/saber_throw_runtime.hpp"
#include "game/ability/force_sight_runtime.hpp"
#include "game/ability/berserker_runtime.hpp"
#include "game/ability/laser_defense_runtime.hpp"
#include "game/ability/stealth_runtime.hpp"
#include "game/ability/starbase_upgrade_runtime.hpp"
#include "game/ability/enable_ability_runtime.hpp"
#include "game/ability/weatherproof_runtime.hpp"
#include "game/ability/garrison_upgrade_runtime.hpp"
#include "game/ability/repair_runtime.hpp"
#include "game/ability/hack_runtime.hpp"
#include "game/ability/ion_cannon_runtime.hpp"
#include "game/ability/concentrate_fire_runtime.hpp"
#include "game/ability/maximum_firepower_runtime.hpp"
#include "game/ability/energy_weapon_runtime.hpp"
#include "game/ability/tech_price_runtime.hpp"
#include "game/ability/reduce_time_runtime.hpp"
#include "game/ability/galaxy_upgrade_runtime.hpp"
#include "game/ability/lucky_shot_runtime.hpp"
#include "game/ability/enable_radar_runtime.hpp"
#include "game/ability/income_mod_runtime.hpp"
#include "game/ability/base_power_runtime.hpp"
#include "game/ability/planet_bonus_runtime.hpp"
#include "game/ability/planet_gambling_runtime.hpp"
#include "game/lua/script/game_commands.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/modes/movement_coordinator.hpp"
#include "game/production/construction_record.hpp"
#include "game/io/random_history.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/events/fleet_runtime.hpp"
#include "game/modes/world_callbacks.hpp"
#include "game/collision/static_query_storage.hpp"
#include "game/ai/the_ai.hpp"
#include "game/ability/battlefield_modifier_runtime.hpp"
#include "game/ability/enhance_defense_runtime.hpp"
#include "game/ability/find_weakness_runtime.hpp"
#include "game/ability/slicer_runtime.hpp"
#include "game/ability/force_telekinesis_runtime.hpp"
#include "game/ability/force_whirlwind_runtime.hpp"
#include "game/ability/force_confuse_runtime.hpp"
#include "game/ability/vehicle_thief_runtime.hpp"
#include "game/ability/hero_protection_runtime.hpp"
#include "game/ability/siphon_credits_runtime.hpp"
#include "game/ability/retreat_prevention_runtime.hpp"
#include "game/ability/control_protection_runtime.hpp"
#include "game/ability/transition_bonus_runtime.hpp"
#include "game/ability/earthquake_runtime.hpp"
#include "game/ability/lightning_runtime.hpp"
#include "game/ability/absorb_blaster_runtime.hpp"
#include "game/ability/remove_corruption_runtime.hpp"
#include "game/ability/reduce_price_runtime.hpp"
#include "game/ability/combat_bonus_runtime.hpp"
#include "game/ability/personal_flame_runtime.hpp"
#include "game/ability/neutralize_runtime.hpp"
#include "game/ability/system_spy_runtime.hpp"
#include "game/ability/galactic_stealth_runtime.hpp"
#include "game/ability/income_stream_runtime.hpp"
#include "game/ability/super_laser_runtime.hpp"
#include "game/ability/planet_destruction_runtime.hpp"
#include "game/ability/tractor_runtime.hpp"
#include "game/ability/arc_runtime.hpp"
#include "game/ability/eat_runtime.hpp"
#include "game/ability/generic_runtime.hpp"
#include "game/ability/cable_runtime.hpp"
#include "game/ability/redirect_runtime.hpp"
#include "game/ability/grenade_runtime.hpp"
#include "game/ability/ability_runtime.hpp"
#include "game/modes/hero_clash_types.hpp"
#include "game/modes/hero_clash_types.hpp"
#include "game/modes/action_runtime.hpp"
#include "game/modes/ability_factories.hpp"
#include <stdexcept>
#include "game/render/trade_routes.hpp"
#include "game/ui/named_metadata.hpp"
#include "game/render/game_scene.hpp"
#include "game/audio/animation_database.hpp"
#include "game/audio/music_database.hpp"
#include "game/render/radar_database.hpp"
#include "game/camera/tactical_runtime.hpp"
#include "game/text/text_crawl.hpp"
#include "game/ui/listbox.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/ui/radio.hpp"
#include "game/config/game_constants.hpp"
#include "game/render/startup_targets.hpp"
#include "game/application/debug_window_manager.hpp"
#include "game/config/game_constants.hpp"
#include "game/ai/difficulty_manager.hpp"
#include "game/ai/targeting_priority_manager.hpp"
#include "game/ai/evaluator_manager.hpp"
#include "game/ai/plan_manager.hpp"
#include "game/ai/template_manager.hpp"
#include "game/ai/goal_manager.hpp"
#include "game/ai/proposal_manager.hpp"
#include "game/foundation/database_byte.hpp"
#include "game/ui/targeting_hud.hpp"
#include "game/lua/script/signal_wrapper_cache.hpp"
#include "game/lua/script/debugger_state.hpp"
#include "game/io/story_log.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_xk/leaf_api_xk.hpp"
namespace leaf {bool Reset_Global_Mode_SC();}
#include "game/ui/modal_state.hpp"
#include "game/simulation/auto_resolve.hpp"
#include "game/ai/perception_lifetime.hpp"
#include "game/ai/player_lifetime.hpp"
#include "game/players/player_lifetime.hpp"
#include "game/story/dialog_runtime.hpp"
#include "game/story/name_registry.hpp"
#include "game/story/event_runtime.hpp"
#include "game/story/subplot_runtime.hpp"
#include "game/lua/script/target_wrapper.hpp"
#include "game/lua/script/weighted_type_list.hpp"
#include "game/lua/script/budget_wrapper.hpp"
#include "game/lua/script/player_wrapper.hpp"
#include "game/lua/script/type_wrapper.hpp"
#include "game/lua/script/game_object_wrapper.hpp"
#include "game/lua/script/position_value.hpp"
#include "game/lua/script/named_pool.hpp"
#include "game/lua/script/script_proxy.hpp"
#include "game/lua/script/script_lifetime.hpp"
#include "game/lua/script/blocking_status.hpp"
#include "game/lua/script/member_map.hpp"
#include "game/lua/script/thread_value.hpp"
#include "game/lua/script/event_value.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/lua/script/instance_registry.hpp"
#include "game/lua/script/search_paths.hpp"
#include "game/foundation/property_registry.hpp"
#include "game/foundation/saved_pointer_diagnostics.hpp"
#include "game/foundation/reference_identity_maps.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/foundation/completion_callbacks.hpp"
#include "game/signals/singleton.hpp"
#include "game/signals/runtime.hpp"
#include "game/signals/dispatcher_resources.hpp"
#include "game/events/factory_definitions.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/console/commands.hpp"
#include "game/render/fill_rect.hpp"
#include "game/application/startup_settings.hpp"
#include "game/platform/steam_connection.hpp"
#include "game/ui/custom_image.hpp"
#include "game/ui/frame_control.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/render/texture_rect.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/leaf/leaf_oe/leaf_api_oe.hpp"
#include "game/render/scene.hpp"
#include "game/render/dynamic_terrain_track.hpp"
#include "game/render/terrain_track.hpp"
#include "game/render/cubic_spline.hpp"
#include "game/render/terrain_source.hpp"
#include "game/render/terrain_material.hpp"
#include "game/render/terrain_renderer_resources.hpp"
#include "game/render/terrain_renderer.hpp"
#include "game/render/render_state.hpp"
#include "game/render/device_state.hpp"
// GENERATED by tools/static_families.py: initializers and at-exit destructors
// of global std::wstring / std::vector objects (see static_templates.hpp).
#include "game/statics/static_templates.hpp"

namespace gameobject {
void Set_Team_Group_Type(void* team,void* type) {
    statics::Set_Nested_Pointer<0x110,0x50>(static_cast<std::uint8_t*>(team),type);
}
void Set_Team_Source_Type(void* team,void* type) {
    statics::Set_Nested_Pointer<0x110,0x58>(static_cast<std::uint8_t*>(team),type);
}
}

namespace {template<unsigned Mode> float Audio_Listener_Adapter() {
    const auto paused = *engine::camera::Motion_Field<std::uint8_t,0x34a>();
    if (paused == 1) return 0.0f;
    return audio::Audio_Listener_Pullback(audio::Primary_Audio_Constants(), Mode, paused);
}}

template<std::uintptr_t Target>std::uint64_t Forward_With_Targeting_HUD(void* a,bool flag){return reimpl::call<std::uint64_t>(Target,engine::ui::Targeting_HUD(),a,flag);}
namespace statics { template <std::uintptr_t Target,std::uintptr_t Fourth,std::uintptr_t Fifth>
std::uint64_t Forward_With_Two_Perception_Tokens(std::uint64_t a,std::uint64_t b,std::uint64_t c){return reimpl::call<std::uint64_t>(Target,a,b,c,static_cast<std::uint32_t>(engine::ai::Perception_Token_Slot(Fourth)),static_cast<std::uint32_t>(engine::ai::Perception_Token_Slot(Fifth)));} }
REIMPL_REPLACE(0x140011c80, (statics::Initialize_Global_WString<0x1409cf030, 0x1407ff7e8, 0, 0x1407e6470>));
REIMPL_REPLACE(0x140011cb0, (statics::Initialize_Global_WString<0x1409cf010, 0x1407ff620, 6, 0x1407e64e0>));
REIMPL_REPLACE(0x140011d30, (statics::Initialize_Global_WString<0x1409cf118, 0x1407fffe8, 7, 0x1407e6610>));
REIMPL_REPLACE(0x140011d60, (statics::Initialize_Global_WString<0x1409cf0f8, 0x1407ff7e8, 0, 0x1407e6680>));
REIMPL_REPLACE(0x140011d90, (statics::Initialize_Global_WString<0x1409cf0d8, 0x1407ff620, 6, 0x1407e66f0>));
REIMPL_REPLACE(0x140011dc0, (statics::Initialize_Global_WString<0x1409cf198, 0x1407fffe8, 7, 0x1407e67d0>));
REIMPL_REPLACE(0x140011df0, (statics::Initialize_Global_WString<0x1409cf178, 0x1407ff7e8, 0, 0x1407e6840>));
REIMPL_REPLACE(0x140011e20, (statics::Initialize_Global_WString<0x1409cf158, 0x1407ff620, 6, 0x1407e68b0>));
REIMPL_REPLACE(0x140011ec0, (statics::Initialize_Global_WString<0x1409cf1f8, 0x1407ff7e8, 0, 0x1407e6960>));
REIMPL_REPLACE(0x140011ef0, (statics::Initialize_Global_WString<0x1409cf1d8, 0x1407ff620, 6, 0x1407e69d0>));
REIMPL_REPLACE(0x140012220, (statics::Initialize_Global_WString<0x140a108c8, 0x1407ff7e8, 0, 0x1407e6c50>));
REIMPL_REPLACE(0x140012250, (statics::Initialize_Global_WString<0x140a108a8, 0x1407ff620, 6, 0x1407e6cc0>));
REIMPL_REPLACE(0x140012280, engine::config::Initialize_Game_Constants_Filename);
REIMPL_REPLACE(0x140012300, (+[]()->int{return 0;}));
REIMPL_REPLACE(0x140012390, (statics::Initialize_Global_WString<0x140a109e0, 0x1407fffe8, 7, 0x1407e6f00>));
REIMPL_REPLACE(0x1400123c0, (statics::Initialize_Global_WString<0x140a10a70, 0x1407ff7e8, 0, 0x1407e6f70>));
REIMPL_REPLACE(0x1400123f0, (statics::Initialize_Global_WString<0x140a10a50, 0x1407ff620, 6, 0x1407e6fe0>));
REIMPL_REPLACE(0x140012540, (statics::Initialize_Global_WString<0x140a10c80, 0x1407fffe8, 7, 0x1407e73d0>));
REIMPL_REPLACE(0x140012570, (statics::Initialize_Global_WString<0x140a10c60, 0x1407ff7e8, 0, 0x1407e7440>));
REIMPL_REPLACE(0x1400125a0, (statics::Initialize_Global_WString<0x140a10c40, 0x1407ff620, 6, 0x1407e74b0>));
REIMPL_REPLACE(0x140012750, (statics::Initialize_Global_WString<0x140a10ed8, 0x1407ff7e8, 0, 0x1407e7970>));
REIMPL_REPLACE(0x140012780, (statics::Initialize_Global_WString<0x140a10eb8, 0x1407ff620, 6, 0x1407e79e0>));
REIMPL_REPLACE(0x140012820, (statics::Initialize_Global_WString<0x140a10f80, 0x1407ff7e8, 0, 0x1407e7ca0>));
REIMPL_REPLACE(0x140012850, (statics::Initialize_Global_WString<0x140a10f60, 0x1407ff620, 6, 0x1407e7d10>));
REIMPL_REPLACE(0x140012880, (statics::Initialize_Global_WString<0x140a10fc8, 0x1407ff7e8, 0, 0x1407e7d80>));
REIMPL_REPLACE(0x1400128b0, (statics::Initialize_Global_WString<0x140a10fa8, 0x1407ff620, 6, 0x1407e7df0>));
REIMPL_REPLACE(0x140012900, (statics::Initialize_Global_Object<0x140a61ce0, 0x140490610, 0x1407e7f40>));
REIMPL_REPLACE(0x140012930, (statics::Initialize_Global_Tree<0x140a61cd0, 0x30, 0x1407e7fc0>));
REIMPL_REPLACE(0x140012970, (statics::Initialize_Global_Tree<0x140a61cc0, 0x30, 0x1407e8030>));
REIMPL_REPLACE(0x140012a40, (statics::Initialize_Global_WString<0x140a11288, 0x1407fffe8, 7, 0x1407e8330>));
REIMPL_REPLACE(0x140012a70, (statics::Initialize_Global_WString<0x140a11268, 0x1407ff7e8, 0, 0x1407e83a0>));
REIMPL_REPLACE(0x140012aa0, (statics::Initialize_Global_WString<0x140a11248, 0x1407ff620, 6, 0x1407e8410>));
REIMPL_REPLACE(0x140012b10, (statics::Initialize_Global_WString<0x140a11400, 0x1407ff7e8, 0, 0x1407e8600>));
REIMPL_REPLACE(0x140012b40, (statics::Initialize_Global_WString<0x140a113e0, 0x1407ff620, 6, 0x1407e8670>));
REIMPL_REPLACE(0x140012b80, (statics::Initialize_Global_WString<0x140a114f0, 0x1407fffe8, 7, 0x1407e8750>));
REIMPL_REPLACE(0x140012bb0, (statics::Initialize_Global_WString<0x140a114d0, 0x1407ff7e8, 0, 0x1407e87c0>));
REIMPL_REPLACE(0x140012be0, (statics::Initialize_Global_WString<0x140a114b0, 0x1407ff620, 6, 0x1407e8830>));
REIMPL_REPLACE(0x140012c10, (statics::Initialize_Global_WString<0x140a11550, 0x1407ff7e8, 0, 0x1407e88a0>));
REIMPL_REPLACE(0x140012c40, (statics::Initialize_Global_WString<0x140a11530, 0x1407ff620, 6, 0x1407e8910>));
REIMPL_REPLACE(0x140012c70, (statics::Initialize_Global_WString<0x140a115a0, 0x1407ff7e8, 0, 0x1407e8980>));
REIMPL_REPLACE(0x140012ca0, (statics::Initialize_Global_WString<0x140a11580, 0x1407ff620, 6, 0x1407e89f0>));
REIMPL_REPLACE(0x140012cd0, (statics::Initialize_Global_WString<0x140a115f0, 0x1407ff7e8, 0, 0x1407e8a60>));
REIMPL_REPLACE(0x140012d00, (statics::Initialize_Global_WString<0x140a115d0, 0x1407ff620, 6, 0x1407e8ad0>));
REIMPL_REPLACE(0x140012d30, (statics::Initialize_Global_WString<0x140a11640, 0x1407ff7e8, 0, 0x1407e8b40>));
REIMPL_REPLACE(0x140012d60, (statics::Initialize_Global_WString<0x140a11620, 0x1407ff620, 6, 0x1407e8bb0>));
REIMPL_REPLACE(0x140012d90, (statics::Initialize_Global_WString<0x140a11690, 0x1407ff7e8, 0, 0x1407e8c20>));
REIMPL_REPLACE(0x140012dc0, (statics::Initialize_Global_WString<0x140a11670, 0x1407ff620, 6, 0x1407e8c90>));
REIMPL_REPLACE(0x140012e00, (statics::Initialize_Global_WString<0x140a11710, 0x1407fffe8, 7, 0x1407e8d70>));
REIMPL_REPLACE(0x140012e30, (statics::Initialize_Global_WString<0x140a116f0, 0x1407ff7e8, 0, 0x1407e8de0>));
REIMPL_REPLACE(0x140012e60, (statics::Initialize_Global_WString<0x140a116d0, 0x1407ff620, 6, 0x1407e8e50>));
REIMPL_REPLACE(0x140012eb0, (statics::Initialize_Global_WString<0x140a11760, 0x1407ff7e8, 0, 0x1407e8fa0>));
REIMPL_REPLACE(0x140012ef0, (statics::Initialize_Global_WString<0x140a117d8, 0x1407ff7e8, 0, 0x1407e9080>));
REIMPL_REPLACE(0x140012f20, (statics::Initialize_Global_WString<0x140a117b8, 0x1407ff620, 6, 0x1407e90f0>));
REIMPL_REPLACE(0x140012f90, (statics::Initialize_Global_WString<0x140a11860, 0x1407fffe8, 7, 0x1407e93a0>));
// Alternate player registry startup is owned by players/registry.cpp.
REIMPL_REPLACE(0x1400130a0, (statics::Initialize_Global_WString<0x140a11988, 0x1407ff7e8, 0, 0x1407e97e0>));
REIMPL_REPLACE(0x1400130d0, (statics::Initialize_Global_WString<0x140a11968, 0x1407ff620, 6, 0x1407e9850>));
REIMPL_REPLACE(0x140013100, (statics::Initialize_Global_WString<0x140a11b40, 0x1407fffe8, 7, 0x1407e98d0>));
REIMPL_REPLACE(0x140013140, (statics::Initialize_Global_WString<0x140a11b98, 0x1407ff7e8, 0, 0x1407e9a00>));
REIMPL_REPLACE(0x140013170, (statics::Initialize_Global_WString<0x140a11b78, 0x1407ff620, 6, 0x1407e9a70>));
REIMPL_REPLACE(0x1400131a0, (statics::Initialize_Global_Hash_Map<0x140a62110, 0x1407e9ae0, 0x20>));
REIMPL_REPLACE(0x1400132a0, (statics::Initialize_Global_WString<0x140a11c58, 0x1407ff7e8, 0, 0x1407e9d70>));
REIMPL_REPLACE(0x1400132d0, (statics::Initialize_Global_WString<0x140a11c38, 0x1407ff620, 6, 0x1407e9de0>));
REIMPL_REPLACE(0x140013300, (statics::Initialize_Global_Tree<0x140a621b0, 0x40, 0x1407e9e50>));
REIMPL_REPLACE(0x140013350, (statics::Initialize_Global_WString<0x140a11d40, 0x1407ff7e8, 0, 0x1407e9f00>));
REIMPL_REPLACE(0x140013380, (statics::Initialize_Global_WString<0x140a11d20, 0x1407ff620, 6, 0x1407e9f70>));
REIMPL_REPLACE(0x1400133e0, (statics::Initialize_Global_WString<0x140a11de0, 0x1407ff7e8, 0, 0x1407ea130>));
REIMPL_REPLACE(0x140013410, (statics::Initialize_Global_WString<0x140a11dc0, 0x1407ff620, 6, 0x1407ea1a0>));
REIMPL_REPLACE(0x140013450, (statics::Initialize_Global_WString<0x140a11f00, 0x1407fffe8, 7, 0x1407ea2f0>));
REIMPL_REPLACE(0x140013480, (statics::Initialize_Global_WString<0x140a11ee0, 0x1407ff7e8, 0, 0x1407ea360>));
REIMPL_REPLACE(0x1400134b0, (statics::Initialize_Global_WString<0x140a11ec0, 0x1407ff620, 6, 0x1407ea3d0>));
REIMPL_REPLACE(0x1400134f0, (statics::Initialize_Global_Tree<0x140a62270, 0x40, 0x1407ea4e0>));
REIMPL_REPLACE(0x1400135a0, (statics::Initialize_Global_WString<0x140a121b8, 0x1407fffe8, 7, 0x1407ea7b0>));
REIMPL_REPLACE(0x1400135d0, (statics::Initialize_Global_WString<0x140a12198, 0x1407ff7e8, 0, 0x1407ea820>));
REIMPL_REPLACE(0x140013600, (statics::Initialize_Global_WString<0x140a12178, 0x1407ff620, 6, 0x1407ea890>));
REIMPL_REPLACE(0x1400136d0, (statics::Initialize_Global_Object<0x140a62390, 0x14010ea10, 0x1407eaa90>));
REIMPL_REPLACE(0x140013710,engine::ui::Initialize_Tech_Tree_Map);
REIMPL_REPLACE(0x1400137a0, (statics::Initialize_Global_Tree<0x140a62608, 0x40, 0x1407eac10>));
REIMPL_REPLACE(0x140013800, (statics::Initialize_Global_WString<0x140a122f8, 0x1407fffe8, 7, 0x1407ead30>));
REIMPL_REPLACE(0x140013830, (statics::Initialize_Global_WString<0x140a12348, 0x1407ff7e8, 0, 0x1407eada0>));
REIMPL_REPLACE(0x140013860, (statics::Initialize_Global_WString<0x140a12328, 0x1407ff620, 6, 0x1407eae10>));


REIMPL_REPLACE(0x1400142e0, foundation::initialize_alternate_saved_identity_map);
REIMPL_REPLACE(0x140014370, foundation::initialize_alternate_live_identity_map);
REIMPL_REPLACE(0x140014430, foundation::initialize_primary_saved_identity_map);
REIMPL_REPLACE(0x1400144c0, foundation::initialize_primary_live_identity_map);
REIMPL_REPLACE(0x140014d00, (statics::Initialize_Global_WString<0x140a151c0, 0x1407ff7e8, 0, 0x1407ed650>));
REIMPL_REPLACE(0x140014d30, (statics::Initialize_Global_WString<0x140a151a0, 0x1407ff620, 6, 0x1407ed6c0>));
// Entry implemented by game/net/firewall.cpp.
REIMPL_REPLACE(0x1400151b0, engine::lua::Initialize_Instance_Registry);
REIMPL_REPLACE(0x140015290,engine::lua::Initialize_Named_Script_Pool);
REIMPL_REPLACE(0x1400153a0, (statics::Initialize_Global_Hash_Map<0x140b09ec0, 0x1407ee090, 0x38>));
REIMPL_REPLACE(0x140015430,engine::lua::Initialize_Global_Values);
REIMPL_REPLACE(0x1400154c0, (statics::Register_In_Global_Hash_Map<0x140b09e08, 0x41, 0x140254b30, 0x1407ee200>));
REIMPL_REPLACE(0x140015590, (statics::Initialize_Global_Hash_Map<0x140b0a020, 0x1407ee240, 0x38>));
REIMPL_REPLACE(0x140015620, (statics::Register_In_Global_Hash_Map<0x140b09e08, 0x42, 0x140258400, 0x1407ee2d0>));
REIMPL_REPLACE(0x1400156f0, (statics::Register_In_Global_Hash_Map<0x140b09e08, 0x43, 0x140259340, 0x1407ee310>));
REIMPL_REPLACE(0x1400157c0, (statics::Register_In_Global_Hash_Map<0x140b09e08, 0x3d, 0x14025a050, 0x1407ee350>));
REIMPL_REPLACE(0x1400158f0, (statics::Initialize_Global_WString<0x140a15ae0, 0x1407ff7e8, 0, 0x1407ee4d0>));
REIMPL_REPLACE(0x140015920, (statics::Initialize_Global_WString<0x140a15ac0, 0x1407ff620, 6, 0x1407ee540>));
REIMPL_REPLACE(0x140015a20, (statics::Initialize_Global_WString<0x140a15cd8, 0x1407ff7e8, 0, 0x1407ee610>));
REIMPL_REPLACE(0x140015a50, (statics::Initialize_Global_WString<0x140a15cb8, 0x1407ff620, 6, 0x1407ee680>));
REIMPL_REPLACE(0x140016e90, engine::ui::Initialize_Primary_Previews);
REIMPL_REPLACE(0x140016ec0, engine::ui::Initialize_Secondary_Previews);
REIMPL_REPLACE(0x140016ef0, engine::simulation::Initialize_Synchronizer);
REIMPL_REPLACE(0x140016f40, (statics::Initialize_Global_WString<0x140a16db8, 0x1407ff7e8, 0, 0x1407eedb0>));
REIMPL_REPLACE(0x140016f70, (statics::Initialize_Global_WString<0x140a16d98, 0x1407ff620, 6, 0x1407eee20>));
REIMPL_REPLACE(0x1400171d0, (statics::Initialize_Global_WString<0x140a17090, 0x1407ff7e8, 0, 0x1407eef80>));
REIMPL_REPLACE(0x140017200, (statics::Initialize_Global_WString<0x140a17070, 0x1407ff620, 6, 0x1407eeff0>));
REIMPL_REPLACE(0x1400174a0, (statics::Initialize_Global_WString<0x140a17170, 0x1407ff7e8, 0, 0x1407ef260>));
REIMPL_REPLACE(0x1400174d0, (statics::Initialize_Global_WString<0x140a17150, 0x1407ff620, 6, 0x1407ef2d0>));
REIMPL_REPLACE(0x140017840, (statics::Initialize_Global_WString<0x140a171c0, 0x1407ff7e8, 0, 0x1407ef490>));
REIMPL_REPLACE(0x140017870, (statics::Initialize_Global_WString<0x140a171a0, 0x1407ff620, 6, 0x1407ef500>));
REIMPL_REPLACE(0x140017960, story::Initialize);
REIMPL_REPLACE(0x140017a20, (statics::Initialize_Global_WString<0x140a17368, 0x1407ff7e8, 0, 0x1407ef9d0>));
REIMPL_REPLACE(0x140017a50, (statics::Initialize_Global_WString<0x140a17348, 0x1407ff620, 6, 0x1407efa40>));
REIMPL_REPLACE(0x140017aa0, (statics::Initialize_Global_WString<0x140a174a0, 0x1407ff7e8, 0, 0x1407efc30>));
REIMPL_REPLACE(0x140017ad0, (statics::Initialize_Global_WString<0x140a17480, 0x1407ff620, 6, 0x1407efca0>));
REIMPL_REPLACE(0x140017b40, engine::graphics::Initialize_Radar_Database);
REIMPL_REPLACE(0x140017bc0, (statics::Initialize_Global_WString<0x140a284e8, 0x1407ff7e8, 0, 0x1407eff40>));
REIMPL_REPLACE(0x140017bf0, (statics::Initialize_Global_WString<0x140a284c8, 0x1407ff620, 6, 0x1407effb0>));
// Type-tag tree initializer is owned by foundation/type_tag_registry.cpp.
REIMPL_REPLACE(0x140017d70, (statics::Initialize_Global_WString<0x140a285c0, 0x1407ff7e8, 0, 0x1407f0270>));
REIMPL_REPLACE(0x140017da0, (statics::Initialize_Global_WString<0x140a285a0, 0x1407ff620, 6, 0x1407f02e0>));
REIMPL_REPLACE(0x140017dd0, (statics::Initialize_Global_WString<0x140a28678, 0x1407ff7e8, 0, 0x1407f0430>));
REIMPL_REPLACE(0x140017e00, (statics::Initialize_Global_WString<0x140a28658, 0x1407ff620, 6, 0x1407f04a0>));
REIMPL_REPLACE(0x140017e40, (events::Initialize_Static_Factory_Entry<0x140b2ecc8>));
REIMPL_REPLACE(0x140017e70, (events::Initialize_Static_Factory_Entry<0x140b2ecd0>));
REIMPL_REPLACE(0x140017ea0, (events::Initialize_Static_Factory_Entry<0x140b2ecd8>));
REIMPL_REPLACE(0x140017ed0, (events::Initialize_Static_Factory_Entry<0x140b2ece0>));
REIMPL_REPLACE(0x140017f00, (events::Initialize_Static_Factory_Entry<0x140b2ece8>));
REIMPL_REPLACE(0x140017f30, (events::Initialize_Static_Factory_Entry<0x140b2ecf0>));
REIMPL_REPLACE(0x140017f60, (events::Initialize_Static_Factory_Entry<0x140b2ecf8>));
REIMPL_REPLACE(0x140017f90, (events::Initialize_Static_Factory_Entry<0x140b2ed00>));
REIMPL_REPLACE(0x140017fc0, (events::Initialize_Static_Factory_Entry<0x140b2ed08>));
REIMPL_REPLACE(0x140017ff0, (events::Initialize_Static_Factory_Entry<0x140b2ed10>));
REIMPL_REPLACE(0x140018190, (events::Initialize_Static_Factory_Entry<0x140b2eea8>));
REIMPL_REPLACE(0x1400181c0, (statics::Initialize_Global_WString<0x140a28860, 0x1407ff7e8, 0, 0x1407f0c50>));
REIMPL_REPLACE(0x1400181f0, (statics::Initialize_Global_WString<0x140a28840, 0x1407ff620, 6, 0x1407f0cc0>));
REIMPL_REPLACE(0x140018260, (events::Initialize_Static_Factory_Entry<0x140b2efc8>));
REIMPL_REPLACE(0x140018390, (events::Initialize_Static_Factory_Entry<0x140b2f0d8>));
REIMPL_REPLACE(0x1400183c0, (events::Initialize_Static_Factory_Entry<0x140b2f0e0>));
REIMPL_REPLACE(0x140018410, (events::Initialize_Static_Factory_Entry<0x140b2f160>));
REIMPL_REPLACE(0x1400185c0, (events::Initialize_Static_Factory_Entry<0x140b2f1c8>));
REIMPL_REPLACE(0x1400185f0, (events::Initialize_Static_Factory_Entry<0x140b2f1d0>));
REIMPL_REPLACE(0x140018620, (events::Initialize_Static_Factory_Entry<0x140b2f230>));
REIMPL_REPLACE(0x140018650, (events::Initialize_Static_Factory_Entry<0x140b2f238>));
REIMPL_REPLACE(0x1400186c0, (events::Initialize_Static_Factory_Entry<0x140b2f250>));
REIMPL_REPLACE(0x1400186f0, (events::Initialize_Static_Factory_Entry<0x140b2f258>));
REIMPL_REPLACE(0x140018720, (events::Initialize_Static_Factory_Entry<0x140b2f260>));
REIMPL_REPLACE(0x1400187a0, (events::Initialize_Static_Factory_Entry<0x140b30150>));
REIMPL_REPLACE(0x1400187f0, (statics::Initialize_Global_WString<0x140a28bf0, 0x1407ff7e8, 0, 0x1407f15f0>));
REIMPL_REPLACE(0x140018820, (statics::Initialize_Global_WString<0x140a28bd0, 0x1407ff620, 6, 0x1407f1660>));
REIMPL_REPLACE(0x140018850,engine::tutorial::Initialize_Owned);
REIMPL_REPLACE(0x140018880, (events::Initialize_Static_Factory_Entry<0x140b30670>));
REIMPL_REPLACE(0x1400188b0, (events::Initialize_Static_Factory_Entry<0x140b30680>));
REIMPL_REPLACE(0x1400188f0, engine::video::Initialize_Lists);
REIMPL_REPLACE(0x140018920, engine::video::Initialize_Lists);
REIMPL_REPLACE(0x140018990, (statics::Initialize_Global_WString<0x140a28cf8, 0x1407ff7e8, 0, 0x1407f1910>));
REIMPL_REPLACE(0x1400189c0, (statics::Initialize_Global_WString<0x140a28cd8, 0x1407ff620, 6, 0x1407f1980>));
REIMPL_REPLACE(0x1400189f0, engine::story::Initialize_Name_Registry);
REIMPL_REPLACE(0x140018a30, (statics::Initialize_Global_WString<0x140a28d48, 0x1407ff7e8, 0, 0x1407f1a60>));
REIMPL_REPLACE(0x140018a60, (statics::Initialize_Global_WString<0x140a28d28, 0x1407ff620, 6, 0x1407f1ad0>));
REIMPL_REPLACE(0x140018d60, (statics::Initialize_Global_WString<0x140a29ff8, 0x1407ff7e8, 0, 0x1407f1e40>));
REIMPL_REPLACE(0x140018d90, (statics::Initialize_Global_WString<0x140a29fd8, 0x1407ff620, 6, 0x1407f1eb0>));
REIMPL_REPLACE(0x140019310, engine::story::Initialize_Dialog_Cache);
REIMPL_REPLACE(0x1400193f0, engine::modes::Initialize_Hero_Clash_Types);
namespace {void Initialize_Lens_Flares(){(void)engine::graphics::Lens_Flares();}}
REIMPL_REPLACE(0x1400194b0, Initialize_Lens_Flares);
namespace { void Initialize_Light_Types(){(void)engine::graphics::Light_Types();} }
REIMPL_REPLACE(0x140019550, Initialize_Light_Types);
REIMPL_REPLACE(0x140019760, (events::Initialize_Static_Factory_Entry<0x140b313e0>));
REIMPL_REPLACE(0x140019790, (events::Initialize_Static_Factory_Entry<0x140b313f8>));
REIMPL_REPLACE(0x140019800, (events::Initialize_Static_Factory_Entry<0x140b31428>));
REIMPL_REPLACE(0x140019840, (events::Initialize_Static_Factory_Entry<0x140b31430>));
REIMPL_REPLACE(0x140019870, (events::Initialize_Static_Factory_Entry<0x140b316a0>));
REIMPL_REPLACE(0x1400198a0, (events::Initialize_Static_Factory_Entry<0x140b316a8>));
REIMPL_REPLACE(0x1400198d0, (events::Initialize_Static_Factory_Entry<0x140b316b0>));
REIMPL_REPLACE(0x140019900, (events::Initialize_Static_Factory_Entry<0x140b31720>));
REIMPL_REPLACE(0x140019ab0, (events::Initialize_Static_Factory_Entry<0x140b317a8>));
REIMPL_REPLACE(0x140019af0, (events::Initialize_Static_Factory_Entry<0x140b318c0>));
REIMPL_REPLACE(0x140019b20, (events::Initialize_Static_Factory_Entry<0x140b318d0>));
REIMPL_REPLACE(0x140019b50, (events::Initialize_Static_Factory_Entry<0x140b318e0>));
REIMPL_REPLACE(0x140019dd0, (events::Initialize_Static_Factory_Entry<0x140b318f8>));
namespace {std::int32_t Initialize_Hint_Sets(){(void)engine::ai::Hint_Sets();return 0;}}
REIMPL_REPLACE(0x140019e00, Initialize_Hint_Sets);
namespace {std::int32_t Initialize_Perception_Map(){(void)engine::ai::Global_Perception_Evaluators();return 0;}}
REIMPL_REPLACE(0x140019e90, Initialize_Perception_Map);
REIMPL_REPLACE(0x14001a0e0, (statics::Initialize_Global_Hash_Map<0x140b36b50, 0x1407f4390, 0x18>));
REIMPL_REPLACE(0x14001a1b0, (statics::Register_In_Global_Hash_Map<0x140b09e08, 0x80a, 0x1405118d0, 0x1407f43a0>));
REIMPL_REPLACE(0x14001a280, (statics::Register_In_Global_Hash_Map<0x140b09e08, 0x807, 0x140512010, 0x1407f43e0>));
REIMPL_REPLACE(0x14001a980, (events::Initialize_Static_Factory_Entry<0x140b39050>));
REIMPL_REPLACE(0x14001a9b0, (events::Initialize_Static_Factory_Entry<0x140b39058>));
REIMPL_REPLACE(0x14001a9e0, (events::Initialize_Static_Factory_Entry<0x140b39068>));
REIMPL_REPLACE(0x14001abb0, (events::Initialize_Static_Factory_Entry<0x140b39320>));
REIMPL_REPLACE(0x14001abe0, (events::Initialize_Static_Factory_Entry<0x140b39328>));
REIMPL_REPLACE(0x14001ac20, (statics::Register_In_Global_Hash_Map<0x140b09e08, 0x82a, 0x140540650, 0x1407f5270>));
REIMPL_REPLACE(0x14001acf0, (statics::Register_In_Global_Hash_Map<0x140b09e08, 0x802, 0x1405761a0, 0x1407f52b0>));
REIMPL_REPLACE(0x14001adf0, (events::Initialize_Static_Factory_Entry<0x140b39570>));
REIMPL_REPLACE(0x14001ae20, (events::Initialize_Static_Factory_Entry<0x140b39578>));
REIMPL_REPLACE(0x14001ae50, (events::Initialize_Static_Factory_Entry<0x140b39588>));
REIMPL_REPLACE(0x14001ae80, (events::Initialize_Static_Factory_Entry<0x140b39598>));
REIMPL_REPLACE(0x14001aeb0, (events::Initialize_Static_Factory_Entry<0x140b395a0>));
REIMPL_REPLACE(0x14001aee0, (statics::Initialize_Global_WString<0x140a43ff0, 0x1407ff7e8, 0, 0x1407f5790>));
REIMPL_REPLACE(0x14001af10, (statics::Initialize_Global_WString<0x140a43fd0, 0x1407ff620, 6, 0x1407f5800>));
REIMPL_REPLACE(0x14001af40, (events::Initialize_Static_Factory_Entry<0x140b39668>));
REIMPL_REPLACE(0x14001af70, (events::Initialize_Static_Factory_Entry<0x140b39670>));
REIMPL_REPLACE(0x14001afa0, (statics::Initialize_Global_WString<0x140a44148, 0x1407ff7e8, 0, 0x1407f5a00>));
REIMPL_REPLACE(0x14001afd0, (statics::Initialize_Global_WString<0x140a44128, 0x1407ff620, 6, 0x1407f5a70>));
REIMPL_REPLACE(0x14001b000, (statics::Initialize_Global_WString<0x140a44188, 0x1407ff7e8, 0, 0x1407f5ae0>));
REIMPL_REPLACE(0x14001b030, (statics::Initialize_Global_WString<0x140a44168, 0x1407ff620, 6, 0x1407f5b50>));
REIMPL_REPLACE(0x14001b060, engine::ai::Initialize_Global_Contrast);
REIMPL_REPLACE(0x14001b0f0, engine::ai::Initialize_Terrain_Effectiveness);
REIMPL_REPLACE(0x14001b340, (statics::Register_In_Global_Hash_Map<0x140b09e08, 0x801, 0x1405fc1d0, 0x1407f5df0>));
REIMPL_REPLACE(0x14001b410, (statics::Register_In_Global_Hash_Map<0x140b09e08, 0x803, 0x140602020, 0x1407f5f80>));
REIMPL_REPLACE(0x14001b4e0, (statics::Register_In_Global_Hash_Map<0x140b09e08, 0x804, 0x1406052e0, 0x1407f5fc0>));
REIMPL_REPLACE(0x14001b5b0, (statics::Register_In_Global_Hash_Map<0x140b09e08, 0x810, 0x14060e240, 0x1407f6080>));
REIMPL_REPLACE(0x14001b680, (statics::Register_In_Global_Hash_Map<0x140b09e08, 0x820, 0x14060ebd0, 0x1407f60c0>));
REIMPL_REPLACE(0x14001b9d0, (statics::Initialize_Global_WString<0x140a44358, 0x1407ff7e8, 0, 0x1407f6330>));
REIMPL_REPLACE(0x14001ba00, (statics::Initialize_Global_WString<0x140a44338, 0x1407ff620, 6, 0x1407f63a0>));
REIMPL_REPLACE(0x14001ba70, (events::Initialize_Static_Factory_Entry<0x140b3a218>));
REIMPL_REPLACE(0x14001baa0, (events::Initialize_Static_Factory_Entry<0x140b3a220>));
REIMPL_REPLACE(0x14001bad0, (events::Initialize_Static_Factory_Entry<0x140b3a228>));
REIMPL_REPLACE(0x14001bb00, (events::Initialize_Static_Factory_Entry<0x140b3a230>));
REIMPL_REPLACE(0x14001bb30, engine::modes::Initialize_Ability_Factories);
REIMPL_REPLACE(0x14001bbc0, (statics::Register_In_Global_Hash_Map<0x140b09e08, 0x813, 0x14068da30, 0x1407f8130>));
REIMPL_REPLACE(0x14001bc90, (statics::Initialize_Global_With_Int_And_Pointer<0x140b3a282, 0x140696630, 2054, 0x1406967c0, 0x1407f8170>));
REIMPL_REPLACE(0x14001bcc0, (statics::Initialize_Global_With_Int_And_Pointer<0x140b3a281, 0x140696630, 2053, 0x140696830, 0x1407f81b0>));
REIMPL_REPLACE(0x14001bcf0, (statics::Register_In_Global_Hash_Map<0x140b09e08, 0x80d, 0x140698f30, 0x1407f81f0>));
REIMPL_REPLACE(0x14001bdc0, (statics::Register_In_Global_Hash_Map<0x140b09e08, 0x811, 0x140699a40, 0x1407f8230>));
REIMPL_REPLACE(0x14001be90, (statics::Register_In_Global_Hash_Map<0x140b09e08, 0x812, 0x14069a680, 0x1407f8270>));
REIMPL_REPLACE(0x14001bf60, (statics::Register_In_Global_Hash_Map<0x140b09e08, 0x81b, 0x14069d0a0, 0x1407f8320>));
REIMPL_REPLACE(0x14001c040, (statics::Register_In_Global_Hash_Map<0x140b09e08, 0x81a, 0x14069fbb0, 0x1407f8460>));
REIMPL_REPLACE(0x14001c110, (statics::Register_In_Global_Hash_Map<0x140b09e08, 0x823, 0x1406a3a50, 0x1407f8510>));
REIMPL_REPLACE(0x14001c1e0, (statics::Register_In_Global_Hash_Map<0x140b09e08, 0x828, 0x1406a5480, 0x1407f8710>));
REIMPL_REPLACE(0x14001c2b0, (statics::Register_In_Global_Hash_Map<0x140b09e08, 0x829, 0x1406a5f50, 0x1407f8750>));
REIMPL_REPLACE(0x14001c380, (statics::Register_In_Global_Hash_Map<0x140b09e08, 0x824, 0x1405761e0, 0x1407f8950>));
REIMPL_REPLACE(0x14001c450, (statics::Register_In_Global_Hash_Map<0x140b09e08, 0x825, 0x1406ae620, 0x1407f8990>));
REIMPL_REPLACE(0x14001c520, (statics::Register_In_Global_Hash_Map<0x140b09e08, 0x826, 0x1406aea90, 0x1407f89d0>));
REIMPL_REPLACE(0x14001c620, (statics::Register_In_Global_Hash_Map<0x140b09e08, 0x808, 0x1406aed50, 0x1407f8a10>));
REIMPL_REPLACE(0x14001c6f0, (statics::Register_In_Global_Hash_Map<0x140b09e08, 0x827, 0x1406afd90, 0x1407f8a50>));
REIMPL_REPLACE(0x14001c7c0, (statics::Register_In_Global_Hash_Map<0x140b09e08, 0x82b, 0x1406b0250, 0x1407f8a90>));
REIMPL_REPLACE(0x14001c890, (statics::Initialize_Global_With_Int_And_Pointer<0x140b3a514, 0x140696630, 2063, 0x1406bcd50, 0x1407f8bc0>));
REIMPL_REPLACE(0x14001c8c0, (statics::Initialize_Global_With_Int_And_Pointer<0x140b3a515, 0x140696630, 2062, 0x1406bcdb0, 0x1407f8c00>));
REIMPL_REPLACE(0x14001cb10, (statics::Register_In_Global_Hash_Map<0x140b09e08, 0x80b, 0x1406c66a0, 0x1407f9750>));
REIMPL_REPLACE(0x14001cc20, (statics::Register_In_Global_Hash_Map<0x140b09e08, 0x815, 0x1406cd3c0, 0x1407f9790>));
REIMPL_REPLACE(0x14001cd70, (statics::Register_In_Global_Hash_Map<0x140b09e08, 0x816, 0x1406e67f0, 0x1407fa5b0>));
REIMPL_REPLACE(0x14001ce80, (statics::Register_In_Global_Hash_Map<0x140b09e08, 0x818, 0x1406eacf0, 0x1407fa660>));
REIMPL_REPLACE(0x14001cf50, (statics::Register_In_Global_Hash_Map<0x140b09e08, 0x814, 0x14071f900, 0x1407fa990>));
REIMPL_REPLACE(0x14001d020, (statics::Register_In_Global_Hash_Map<0x140b09e08, 0x81f, 0x140723520, 0x1407fa9d0>));
REIMPL_REPLACE(0x14001d0f0, (statics::Register_In_Global_Hash_Map<0x140b09e08, 0x821, 0x140724440, 0x1407faa10>));
REIMPL_REPLACE(0x14001d1c0, (statics::Register_In_Global_Hash_Map<0x140b09e08, 0x80c, 0x1406cd400, 0x1407faa50>));
REIMPL_REPLACE(0x14001d290, (statics::Register_In_Global_Hash_Map<0x140b09e08, 0x817, 0x1406e67b0, 0x1407fbd70>));
REIMPL_REPLACE(0x14001d360, (statics::Register_In_Global_Hash_Map<0x140b09e08, 0x81d, 0x14073a0b0, 0x1407fbdb0>));
REIMPL_REPLACE(0x14001d430, (statics::Register_In_Global_Hash_Map<0x140b09e08, 0x81e, 0x1406e6830, 0x1407fbdf0>));
REIMPL_REPLACE(0x14001d500, (statics::Register_In_Global_Hash_Map<0x140b09e08, 0x819, 0x1406eacb0, 0x1407fbe30>));
REIMPL_REPLACE(0x14001d5d0, (statics::Register_In_Global_Hash_Map<0x140b09e08, 0x81c, 0x14073db20, 0x1407fbe70>));
REIMPL_REPLACE(0x14001d6a0, (statics::Register_In_Global_Hash_Map<0x140b09e08, 0x822, 0x14073e950, 0x1407fbeb0>));
REIMPL_REPLACE(0x14001d7a0, (statics::Initialize_Global_Object<0x140b3b6b0, 0x140740ac8, 0x1407fc1b0>));
REIMPL_REPLACE(0x14001d870, (statics::Register_In_Global_Hash_Map<0x140b09e08, 0x40, 0x1407d8e60, 0x1407fc3f0>));
// Console holder lifetime is owned by game/console/storage.cpp.
// Console holder lifetime is owned by game/console/storage.cpp.
// Float-vector construction is owned by gameobject/type_lifetime.cpp.
REIMPL_REPLACE(0x14001e780, (statics::Copy_Construct_Exception<0x1407ff828>));
REIMPL_REPLACE(0x14001e7c0, (statics::Copy_Construct_Exception<0x1407ff840>));
REIMPL_REPLACE(0x14001eb70, (statics::Tidy_Pointer_Vector_Releasing<0x40>));
REIMPL_REPLACE(0x14001ee60, (statics::Destroy_String_And_Member<0x20, 0x14001eb00>));
REIMPL_REPLACE(0x14001f730, engine::lua::Delete_Bool_Value);
REIMPL_REPLACE(0x14001f760, engine::console::Delete_Command);
REIMPL_REPLACE(0x14001f970, (statics::Clear_Vector_Class<0x14001f020>));
REIMPL_REPLACE(0x14001fa10, engine::console::Players_Description);
REIMPL_REPLACE(0x14001fa50, engine::console::Switch_Description);
REIMPL_REPLACE(0x1400225a0, (statics::Release_Range<0x40>));
REIMPL_REPLACE(0x140024260, (statics::Release_Global_Registration<0x140a60da8, 0x140a78510, 0x1409cf094, 0x1401c1d20>));
REIMPL_REPLACE(0x140025080, (statics::Compare_Wide_Names_No_Case));
REIMPL_REPLACE(0x140025180, (statics::Destroy_Range_Strings<0x20>));
REIMPL_REPLACE(0x140025800, (statics::Destroy_Range<0x1401cb250, 0x50>));
REIMPL_REPLACE(0x140025840, (statics::Reorder_Thunk<0x140025180>));
REIMPL_REPLACE(0x1400259b0, (statics::Deallocate<0x50>));
REIMPL_REPLACE(0x140025a90, (statics::Scalar_Deleting_Destructor_Trivial<0x1407ffcb0, 0x10>));
REIMPL_REPLACE(0x140028880, (statics::Dialog_Check_If_Flag<0x140a60db0, 0x1409cf0b8>));
REIMPL_REPLACE(0x14002cbc0, (statics::Clear_Vector_Class<0x14001f160>));
REIMPL_REPLACE(0x14002cc20, (statics::Clear_Vector_Class<0x14001f270>));
REIMPL_REPLACE(0x14002dd40, (statics::Scalar_Deleting_Destructor_Trivial<0x140800448, 0x10>));
REIMPL_REPLACE(0x14002dd70,engine::modes::Release_Galactic_Pathfinder_Holder);
REIMPL_REPLACE(0x14002ddc0,engine::modes::Delete_Galactic_Pathfinder_Holder);
REIMPL_REPLACE(0x140037450, (Forward_With_Targeting_HUD< 0x14003a690>));
REIMPL_REPLACE(0x1400462a0, (statics::Construct_Dynamic_Vector<0x140800488, 8>));
REIMPL_REPLACE(0x140046490, (::foundation::Dynamic_Vector_Destructor<0x140800488, ::foundation::kTrivialElements>));
REIMPL_REPLACE(0x1400465e0, engine::ai::Destroy_Plan_Reference_Map);
REIMPL_REPLACE(0x140046640, (statics::Destroy_List_Releasing<0x18, 0x20>));
REIMPL_REPLACE(0x140046ed0, (statics::Scalar_Deleting_Destructor_With_Base<0x1408004b8, 0x1400472a0, 0x18>));
REIMPL_REPLACE(0x1400476f0,engine::modes::Get_Galactic_Pathfinder);
REIMPL_REPLACE(0x14004b0f0, (statics::Scalar_Deleting_Destructor_Trivial<0x140800918, 0x10>));
REIMPL_REPLACE(0x14004b120, engine::application::Delete_Debug_Window_Holder);
REIMPL_REPLACE(0x14004b150, (statics::Scalar_Deleting_Destructor_Trivial<0x140800948, 0x10>));
REIMPL_REPLACE(0x14004b180, (statics::Scalar_Deleting_Destructor_Trivial<0x140800960, 0x10>));
REIMPL_REPLACE(0x14004b1b0, (statics::Scalar_Deleting_Destructor_Trivial<0x140800978, 0x10>));
REIMPL_REPLACE(0x14004b220, foundation::Delete_Database_Byte_Holder);
REIMPL_REPLACE(0x14004f670, (statics::Erase_Tree<0x14004f9f0, 0x20, 0x60>));
REIMPL_REPLACE(0x14004faa0, engine::ai::Get_Diagnostics_Manager);
// AI-data-manager accessor is owned by game/ai/data_manager.cpp.
REIMPL_REPLACE(0x14004fcc0, engine::application::Get_Debug_Window_Manager);
REIMPL_REPLACE(0x14004fd50, engine::ai::Get_Scoring_Manager);
REIMPL_REPLACE(0x14004fde0, foundation::Get_Movement_Class_Manager);
REIMPL_REPLACE(0x1400527f0, engine::signals::Delete_Dispatcher_Holder);
REIMPL_REPLACE(0x140058510, (statics::Clear_Vector_Class<0x1400583d0>));
REIMPL_REPLACE(0x140058570, engine::signals::Get_Dispatcher);
REIMPL_REPLACE(0x14005d800, (statics::Compare_Wide_Names_No_Case));
REIMPL_REPLACE(0x140066530, (statics::Erase_Tree_Trivial<0x28>));
REIMPL_REPLACE(0x14006a210, (statics::Forward_To_Field<0x10, 0x14006bae0>));
REIMPL_REPLACE(0x14006a230, (statics::Forward_To_Field<0x10, 0x14006bc00>));
REIMPL_REPLACE(0x14006c2e0, (statics::Erase_Tree_Trivial<0x30>));
REIMPL_REPLACE(0x14006e1c0, (statics::Return_Member_Copy<0x1f0, 0x140200870>));
REIMPL_REPLACE(0x14006e210, (statics::Return_Member_Copy<0x1d0, 0x140200870>));
// FoC menu overlay arguments are immutable literals, not pointers into a
// loaded game image. Keep each original SteamFriends015 slot and entry point.
namespace statics {
static void Open_Menu_Overlay(std::size_t slot, const char* argument) {
    auto* friends = engine::steam::Shared_Context().Get()->Fields[2];
    if (!friends) return;
    using Method = void (*)(void*, const char*);
    (*static_cast<Method**>(friends))[slot](friends, argument);
}
template<> void Steam_Friends_Call<28, 0x140804188>() { Open_Menu_Overlay(28, "Friends"); }
template<> void Steam_Friends_Call<28, 0x1408041e8>() { Open_Menu_Overlay(28, "Players"); }
template<> void Steam_Friends_Call<28, 0x1408041f0>() { Open_Menu_Overlay(28, "Settings"); }
template<> void Steam_Friends_Call<28, 0x140804200>() { Open_Menu_Overlay(28, "OfficialGameGroup"); }
template<> void Steam_Friends_Call<30, 0x140804240>() { Open_Menu_Overlay(30, "http://www.petroglyphgames.com/"); }
}
REIMPL_REPLACE(0x140071bd0, (statics::Steam_Friends_Call<28, 0x140804188>));
REIMPL_REPLACE(0x140071d80, (statics::Steam_Friends_Call<28, 0x1408041e8>));
REIMPL_REPLACE(0x140071db0, (statics::Steam_Friends_Call<28, 0x1408041f0>));
REIMPL_REPLACE(0x140071de0, (statics::Steam_Friends_Call<28, 0x140804200>));
REIMPL_REPLACE(0x140071ed0, (statics::Steam_Friends_Call<30, 0x140804240>));
REIMPL_REPLACE(0x140079450, (statics::Destroy_Range_Two_Strings<0x20, 0x0, 0x40>));
REIMPL_REPLACE(0x140079530, (statics::Destroy_Range_Two_Strings<0x20, 0x0, 0x60>));
REIMPL_REPLACE(0x14007b260, foundation::Destroy_Trivial_Hash_Map32);
// Native lobby descriptor-vector cleanup: game/platform/lobby_storage.cpp.
REIMPL_REPLACE(0x14007b490, (statics::Destroy_Vector<0x140079530, 0x60>));
REIMPL_REPLACE(0x14007bf50, (statics::Clear_Vector_Class<0x14007bdf0>));
REIMPL_REPLACE(0x14007bfb0, (statics::Get_Lazy_Singleton<0x1409cf0b0, 0x10, 0x140025b30, 0x140a7bc08>));
REIMPL_REPLACE(0x14007c440, (statics::Reorder_Thunk<0x140079450>));
REIMPL_REPLACE(0x14007c460, (statics::Destroy_Range<0x14001ece0, 0x1d8>));
REIMPL_REPLACE(0x14007c4a0, (statics::Destroy_Range<0x14007b520, 0xd0>));
REIMPL_REPLACE(0x14007c4e0, (statics::Reorder_Thunk<0x140079530>));
REIMPL_REPLACE(0x14007ccf0, (statics::Clear_Vector_Destroying<0x14001ece0, 0x1d8>));
REIMPL_REPLACE(0x14007cde0, (statics::Deallocate<0x1d8>));
REIMPL_REPLACE(0x14007ce30, (statics::Deallocate<0xd0>));
REIMPL_REPLACE(0x14007ce80, (statics::Deallocate<0x60>));
REIMPL_REPLACE(0x14007f600, (statics::Tidy_Vector_Destroying<0x14001eb00, 0x20>));
REIMPL_REPLACE(0x14007f6c0, (statics::Destroy_Range<0x14001eb00, 0x20>));
REIMPL_REPLACE(0x140083bd0,engine::ui::Release_Land_Auto_Resolve);
REIMPL_REPLACE(0x140085200, (statics::Release_Global_Registration<0x140a61c28, 0x140a78510, 0x140a11030, 0x1401c1d20>));
// Native callback registration owned by game/ui/game_callbacks.cpp.
// Native auto-resolve result registration is owned by ui/ingame_options_state.cpp.
REIMPL_REPLACE(0x1400864d0, (statics::Erase_Tree<0x14001eb00, 0x20, 0x48>));
// Native callback registration owned by game/ui/game_callbacks.cpp.
REIMPL_REPLACE(0x14008ca80, (statics::Return_Member_Copy<0x1820, 0x14001e680>));
REIMPL_REPLACE(0x14008cac0, (statics::Clear_Tree<0x14006c2e0, 0x30>));
REIMPL_REPLACE(0x14008e830, engine::ui::Assign_Battle_Load_Object);
REIMPL_REPLACE(0x1400928f0, (statics::Scalar_Deleting_Destructor<0x140092850, 0x70>));
REIMPL_REPLACE(0x14009f290, (statics::Deallocate<0x30>));
REIMPL_REPLACE(0x1400a0ef0, engine::ui::Close_Gameplay_Options);
REIMPL_REPLACE(0x1400a40f0, (statics::Release_Global_Registration<0x140a61ec0, 0x140a78510, 0x140a11428, 0x1401c1d20>));
// Native chat close registration owned by game/leaf/leaf_vz/leaf_vz.cpp.
REIMPL_REPLACE(0x1400a6180, (statics::Release_Global_Registration<0x140a61ed2, 0x140a78510, 0x140a114a8, 0x1401c1d20>));
REIMPL_REPLACE(0x1400a7da0, (statics::Release_Global_Registration<0x140a61ee8, 0x140a78510, 0x140a11514, 0x1401c1d20>));
REIMPL_REPLACE(0x1400a7f70, (statics::Release_Global_Registration<0x140a61f00, 0x140a78510, 0x140a11518, 0x1401c1d20>));
REIMPL_REPLACE(0x1400a9e30, (statics::Release_Global_Registration<0x140a61f18, 0x140a78510, 0x140a11520, 0x1401c1d20>));
REIMPL_REPLACE(0x1400abd20, (statics::Release_Global_Registration<0x140a61f19, 0x140a78510, 0x140a11570, 0x1401c1d20>));
REIMPL_REPLACE(0x1400ac540, (statics::Register_Dialog_Table_Names<24, 46, 0x1408097d0, 0x140a11570>));
REIMPL_REPLACE(0x1400ad3c0, (statics::Release_Global_Registration<0x140a61f1a, 0x140a78510, 0x140a115c0, 0x1401c1d20>));
REIMPL_REPLACE(0x1400adbe0, (statics::Register_Dialog_Table_Names<46, 67, 0x14080c620, 0x140a115c0>));
REIMPL_REPLACE(0x1400aea60, (statics::Release_Global_Registration<0x140a61f1b, 0x140a78510, 0x140a11610, 0x1401c1d20>));
REIMPL_REPLACE(0x1400af280, (statics::Register_Dialog_Table_Names<67, 90, 0x14080f470, 0x140a11610>));
REIMPL_REPLACE(0x1400b0100, (statics::Release_Global_Registration<0x140a61f1c, 0x140a78510, 0x140a11660, 0x1401c1d20>));
REIMPL_REPLACE(0x1400b0920, (statics::Register_Dialog_Table_Names<90, 123, 0x1408122c0, 0x140a11660>));
REIMPL_REPLACE(0x1400bae40, (statics::Release_Global_Registration<0x140a61f5c, 0x140a78510, 0x140a117f8, 0x1401c1d20>));
REIMPL_REPLACE(0x1400bae80, (statics::Dialog_Check_If_Flag<0x140a61f5c, 0x140a117f8>));
REIMPL_REPLACE(0x1400c00d0, (statics::Release_Global_Registration<0x140a61f80, 0x140a78510, 0x140a11808, 0x1401c1d20>));
REIMPL_REPLACE(0x1400c0d60, (statics::Compare_Wide_Names_No_Case));
REIMPL_REPLACE(0x1400c1690, (statics::Release_Global_Registration<0x140a61f82, 0x140a78510, 0x140a11810, 0x1401c1d20>));
REIMPL_REPLACE(0x1400c4760, (statics::Release_Global_Registration<0x140a61f9c, 0x140a78510, 0x140a11880, 0x1401c1d20>));
// Faction/type pointer-vector construction is owned by gameobject/type_lifetime.cpp.
// Main Options close registration is owned by leaf_abi/main_options.hpp.
REIMPL_REPLACE(0x1400d3dc0, (statics::Release_Global_Registration<0x140a620c9, 0x140a78510, 0x140a11bb8, 0x1401c1d20>));
REIMPL_REPLACE(0x1400dc0a0, (statics::Release_Global_Registration<0x140a62150, 0x140a78510, 0x140a11bc0, 0x1401c1d20>));
REIMPL_REPLACE(0x1400dc590, (statics::Release_Global_Registration<0x140a62151, 0x140a78510, 0x140a11bc4, 0x1401c1d20>));
REIMPL_REPLACE(0x1400dcc00, (statics::Release_Global_Registration<0x140a62152, 0x140a78510, 0x140a11bc8, 0x1401c1d20>));
REIMPL_REPLACE(0x1400e0ee0, (statics::Release_Global_Registration<0x140a62158, 0x140a78510, 0x140a11c00, 0x1401c1d20>));
REIMPL_REPLACE(0x1400e4f90, (statics::Compare_Wide_Names_No_Case));
REIMPL_REPLACE(0x1400e8ee0, (statics::Compare_Wide_Names_No_Case));
// Single Player close registration uses the live dialog state in leaf_acs.cpp.
REIMPL_REPLACE(0x1400ee3c0, (statics::Release_Global_Registration<0x140a62210, 0x140a78510, 0x140a11d88, 0x1401c1d20>));
REIMPL_REPLACE(0x1400f1030, (statics::Release_Global_Registration<0x140a6222c, 0x140a78510, 0x140a11e20, 0x1401c1d20>));
REIMPL_REPLACE(0x1400fa040, (statics::Compare_Wide_Names_No_Case));
// Native callback registration owned by game/ui/game_callbacks.cpp.
REIMPL_REPLACE(0x14010cb00, (statics::Erase_Tree_Trivial<0x38>));
REIMPL_REPLACE(0x14010f4a0, (statics::Destroy_Range<0x14010ed20, 0x1a8>));
REIMPL_REPLACE(0x14010f4e0, (statics::Clear_Tree<0x14010cb00, 0x38>));
REIMPL_REPLACE(0x14010f550, (statics::Deallocate<0x1a8>));
REIMPL_REPLACE(0x140123c70, (statics::Compare_Wide_Names_No_Case));
REIMPL_REPLACE(0x1401243b0, (statics::Release_Global_Registration<0x140a62618, 0x140a78510, 0x140a122c8, 0x1401c1d20>));
REIMPL_REPLACE(0x140124940, (statics::Release_Global_Registration<0x140a6261a, 0x140a78510, 0x140a122f0, 0x1401c1d20>));
REIMPL_REPLACE(0x14012aff0, (statics::Release_Global_Registration<0x140a62648, 0x140a78510, 0x140a12368, 0x1401c1d20>));



REIMPL_REPLACE(0x14012dc60, (statics::Copy_Six_Ints<0x120>));


REIMPL_REPLACE(0x14012ef50, (statics::List_First_Or_Null<0x8, 0x10>));
REIMPL_REPLACE(0x14012f150, (statics::Set_Bit_Flag<0x31, 6>));
REIMPL_REPLACE(0x14012f220, (statics::Release_Range_Strided<0x8, 0x10>));
REIMPL_REPLACE(0x140138d10, (statics::Scalar_Deleting_Destructor_Draining_List<0x140818f80, 0x14020ac80, 0x14020a960, 0x48>));
REIMPL_REPLACE(0x140138d90, (statics::Scalar_Deleting_Destructor_Draining_List<0x140818ef0, 0x14020ac80, 0x14020a960, 0x48>));
REIMPL_REPLACE(0x140138e10, (statics::Scalar_Deleting_Destructor_Draining_List<0x140818f68, 0x14020ac80, 0x14020a960, 0x48>));
REIMPL_REPLACE(0x140138e90, engine::graphics::Delete_Terrain_Source);
REIMPL_REPLACE(0x140138ed0, engine::graphics::Clear_Terrain_Material_Vector);
REIMPL_REPLACE(0x140138f30, (statics::Clear_Vector_Class<0x140138a30>));
// Render-task deleting destructor is owned by render/render_task.cpp.
// Render-task deleting destructor is owned by render/render_task.cpp.
// Native render-target generation: render/startup_targets.cpp.
REIMPL_REPLACE(0x14013e880, (statics::Field_Or_Zero<0x24>));
// Mesh ray queries are owned by render/mesh_queries.cpp.
REIMPL_REPLACE(0x14013eb30, engine::graphics::Create_Terrain_Renderer_With_Shared_Quality);
namespace statics {
void* Allocate_Record12_Storage(void*, std::uint64_t count) {
    if (count > ~std::uint64_t{0} / 12) throw std::bad_array_new_length();
    return game_stl::Allocate_Bytes(count * 12);
}
void Adopt_Record12_Storage(void* vector, void* first, std::uint64_t size, std::uint64_t capacity) {
    Change_Vector_Array<12>(static_cast<std::uint8_t**>(vector), static_cast<std::uint8_t*>(first), size, capacity);
}
void* Allocate_Record104_Storage(void*, std::uint64_t count) {
    if (count > ~std::uint64_t{0} / 104) throw std::bad_array_new_length();
    return game_stl::Allocate_Bytes(count * 104);
}
void Deallocate_Record104_Storage(void* allocator, void* pointer, std::uint64_t count) {
    Deallocate<104>(allocator, pointer, count);
}
void Adopt_Record104_Storage(void* vector, void* first, std::uint64_t size, std::uint64_t capacity) {
    Change_Vector_Array<104>(static_cast<std::uint8_t**>(vector), static_cast<std::uint8_t*>(first), size, capacity);
}
}
REIMPL_REPLACE(0x140141630, statics::Allocate_Record12_Storage);
REIMPL_REPLACE(0x1401416b0, (statics::Deallocate<0xc>));
REIMPL_REPLACE(0x140142ee0, engine::graphics::Add_Asset_Renderable);
REIMPL_REPLACE(0x140143010, engine::graphics::Add_Asset_Animation);
REIMPL_REPLACE(0x140144310, (statics::Create_Initialize_Assign<0x1f8, 0x14012b080, 0x14012b920, 0x140149e40>));
REIMPL_REPLACE(0x1401443a0, (statics::Create_Initialize_Assign<0x50, 0x14019de90, 0x14019df60, 0x140149f50>));
REIMPL_REPLACE(0x140144430, (statics::Create_Initialize_Assign<0xa8, 0x14019f990, 0x14019fb80, 0x140149f50>));
REIMPL_REPLACE(0x1401450b0, (statics::Destroy_Hash_Map<0x14011f6b0, 0x38>));
REIMPL_REPLACE(0x140145610, (statics::Clear_Hash_Map<0x140145470, 0x14011f6b0>));
REIMPL_REPLACE(0x140148990, (statics::Tidy_Vector<0x30>));
// Render-task list deleting destructor is owned by render/task_context.cpp.
// Asset load-context entry owned by render/asset_loading.cpp.
// Asset load-context entry owned by render/asset_loading.cpp.
// Asset load-context entry owned by render/asset_loading.cpp.
// Asset load-context entry owned by render/asset_loading.cpp.
// Asset load-context entry owned by render/asset_loading.cpp.
// Asset load-context entry owned by render/asset_loading.cpp.
// Renderable mesh interface owned by render/renderable_mesh.cpp.
// Renderable mesh interface owned by render/renderable_mesh.cpp.
// Renderable mesh interface owned by render/renderable_mesh.cpp.
// Submesh vector deletion owned by render/renderable_mesh.cpp.
REIMPL_REPLACE(0x14014edd0, (statics::Deallocate<0x18>));
REIMPL_REPLACE(0x1401538e0, statics::Adopt_Record12_Storage);
REIMPL_REPLACE(0x1401584a0, engine::graphics::Delete_Terrain_Track);
REIMPL_REPLACE(0x14015d250, (statics::Tidy_Vector<0x2c>));
REIMPL_REPLACE(0x14015d2e0, engine::graphics::Delete_Dynamic_Terrain_Track);
REIMPL_REPLACE(0x14015d480, (statics::Change_Vector_Array<0x2c>));
REIMPL_REPLACE(0x14015d640, (statics::Allocate<0x2c>));
REIMPL_REPLACE(0x14015d6b0, (statics::Deallocate<0x2c>));
// Render-task deleting destructor is owned by render/render_task.cpp.
REIMPL_REPLACE(0x14016f050, (statics::Tidy_Vector<0x1c>));
REIMPL_REPLACE(0x140170790, (statics::Change_Vector_Array<0x1c>));
REIMPL_REPLACE(0x140170c20, (statics::Allocate<0x1c>));
REIMPL_REPLACE(0x140170c90, (statics::Deallocate<0x1c>));
// Render-task deleting destructor is owned by render/render_task.cpp.
REIMPL_REPLACE(0x14017ad70, (statics::Erase_Tree_Trivial<0x60>));
REIMPL_REPLACE(0x14017af60, (statics::Clear_Tree<0x14017ad70, 0x60>));
REIMPL_REPLACE(0x140194030, (statics::Release_Two_Members<0x3f8, 1, 0x400, 1>));
REIMPL_REPLACE(0x140194640, engine::graphics::Delete_Terrain_Renderer);
// Render-task deleting destructor is owned by render/render_task.cpp.
REIMPL_REPLACE(0x1401946c0, (statics::Scalar_Deleting_Destructor_Trivial<0x14081b588, 0x8>));
REIMPL_REPLACE(0x1401953b0, (statics::Reference_List_Deleting_Destructor<0x14081b988>));
REIMPL_REPLACE(0x140195490, engine::graphics::Destroy_Draw_Primitive_3D);
REIMPL_REPLACE(0x1401957b0, engine::graphics::Delete_Draw_Primitive_3D);
REIMPL_REPLACE(0x140196db0, (statics::Set_Two_Global_Float4<0x140a12b70, 0x140a701e0>));
REIMPL_REPLACE(0x140196e20, (statics::Set_Two_Global_Float4<0x140a12b80, 0x140a700a8>));
REIMPL_REPLACE(0x140196ff0, (engine::graphics::Lighting_Entry16<0x140a700e8>));
REIMPL_REPLACE(0x140197150, (engine::graphics::Lighting_Entry16<0x140a700b8>));
REIMPL_REPLACE(0x140197170, (engine::graphics::Lighting_Entry16<0x140a703b8>));
REIMPL_REPLACE(0x140199bd0, (statics::Assign_Member_Reference<0x208>));
REIMPL_REPLACE(0x14019a600, (statics::Change_Vector_Array<0x24>));
REIMPL_REPLACE(0x14019a740, (statics::Allocate<0x24>));
REIMPL_REPLACE(0x14019a7c0, (statics::Deallocate<0x24>));
REIMPL_REPLACE(0x14019ef30, (statics::Read_Animation_Bits<0x70>));
REIMPL_REPLACE(0x14019ef90, (statics::Read_Animation_Bits<0x80>));
// 14019f200 is owned by game/anim/clip_storage.cpp.
REIMPL_REPLACE(0x1401a1170, (statics::Read_Animation_Bits<0x68>));
REIMPL_REPLACE(0x1401a11d0, (statics::Read_Animation_Bits<0x78>));
REIMPL_REPLACE(0x1401a1cc0, (statics::Reorder_Thunk<0x1401a1460>));
REIMPL_REPLACE(0x1401a1ce0, (statics::Reorder_Thunk<0x1401a1500>));
REIMPL_REPLACE(0x1401a1fe0, (statics::Deallocate<0x88>));
REIMPL_REPLACE(0x1401a2030, (statics::Deallocate<0x48>));
REIMPL_REPLACE(0x1401a7770, (statics::Wide_To_Ansi));
REIMPL_REPLACE(0x1401a7900, (statics::Wide_To_Ansi));
REIMPL_REPLACE(0x1401a7a00, (statics::Wide_To_Ansi));
REIMPL_REPLACE(0x1401a7ba0, (statics::Wide_To_Ansi));
// Engine semantic binding registered by render/effect_bindings.cpp.
// Engine semantic binding registered by render/effect_bindings.cpp.
// Engine semantic binding registered by render/effect_bindings.cpp.
// Engine semantic binding registered by render/effect_bindings.cpp.
// Engine semantic binding registered by render/effect_bindings.cpp.
// Engine semantic binding registered by render/effect_bindings.cpp.
// Engine semantic binding registered by render/effect_bindings.cpp.
// Engine semantic binding registered by render/effect_bindings.cpp.
// Engine semantic binding registered by render/effect_bindings.cpp.
// Engine semantic binding registered by render/effect_bindings.cpp.
// Engine semantic binding registered by render/effect_bindings.cpp.
// Engine semantic binding registered by render/effect_bindings.cpp.
// Engine semantic binding registered by render/effect_bindings.cpp.
// Engine semantic binding registered by render/effect_bindings.cpp.
// Engine semantic binding registered by render/effect_bindings.cpp.
// Engine semantic binding registered by render/effect_bindings.cpp.
// Engine semantic binding registered by render/effect_bindings.cpp.
// Engine semantic binding registered by render/effect_bindings.cpp.
// Engine semantic binding registered by render/effect_bindings.cpp.
// Engine semantic binding registered by render/effect_bindings.cpp.
// Engine semantic binding registered by render/effect_bindings.cpp.
// Engine semantic binding registered by render/effect_bindings.cpp.
// Engine semantic binding registered by render/effect_bindings.cpp.
// Engine semantic binding registered by render/effect_bindings.cpp.
// Engine semantic binding registered by render/effect_bindings.cpp.
// Engine semantic binding registered by render/effect_bindings.cpp.
// Engine semantic binding registered by render/effect_bindings.cpp.
// Engine semantic binding registered by render/effect_bindings.cpp.
// Engine semantic binding registered by render/effect_bindings.cpp.
// Engine semantic binding registered by render/effect_bindings.cpp.
// Engine semantic binding registered by render/effect_bindings.cpp.
// Engine semantic binding registered by render/effect_bindings.cpp.
// Engine semantic binding registered by render/effect_bindings.cpp.
// Engine semantic binding registered by render/effect_bindings.cpp.
// Engine semantic binding registered by render/effect_bindings.cpp.
// Engine semantic binding registered by render/effect_bindings.cpp.
// Engine semantic binding registered by render/effect_bindings.cpp.
// Engine semantic binding registered by render/effect_bindings.cpp.
// Engine semantic binding registered by render/effect_bindings.cpp.
// Engine semantic binding registered by render/effect_bindings.cpp.
// Engine semantic binding registered by render/effect_bindings.cpp.
// Engine semantic binding registered by render/effect_bindings.cpp.
// Engine semantic binding registered by render/effect_bindings.cpp.
// Engine semantic binding registered by render/effect_bindings.cpp.
// Engine semantic binding registered by render/effect_bindings.cpp.
REIMPL_REPLACE(0x1401b1270, (statics::Tidy_Vector<0x48>));
// EffectTex vector clear is implemented in render/effect_records.cpp.
REIMPL_REPLACE(0x1401b1860, (statics::Change_Vector_Array<0x48>));
REIMPL_REPLACE(0x1401b1910, (statics::Allocate<0x48>));
REIMPL_REPLACE(0x1401b4850, (statics::Scalar_Deleting_Destructor_Trivial<0x14081dcd0, 0x8>));
REIMPL_REPLACE(0x1401b52d0, (statics::Forward_Two_Without_Self_Return_Zero<0x140177800>));
REIMPL_REPLACE(0x1401b52f0, (statics::Forward_One_Without_Self_Return_Zero<0x140177c10>));
REIMPL_REPLACE(0x1401b5310, (statics::Forward_Two_Without_Self_Return_Zero<0x140177bd0>));
REIMPL_REPLACE(0x1401b9a80, (statics::Erase_Tree_Trivial<0x20>));
REIMPL_REPLACE(0x1401bbaa0, (statics::Release_Two_Members<0x28, 2, 0x30, 2>));
REIMPL_REPLACE(0x1401be690, (statics::Deallocate<0x104>));
REIMPL_REPLACE(0x1401beda0, (statics::Free_List_Nodes_With_String<0x18, 0x40>));
REIMPL_REPLACE(0x1401c1110, (statics::Dialog_Control_Action<0x1401e94d0>));
REIMPL_REPLACE(0x1401c1170, (statics::Dialog_Control_Action_With<0x1401e9540>));
REIMPL_REPLACE(0x1401c11e0, (statics::Dialog_Control_Action_Pointer<0x1401e9610>));
REIMPL_REPLACE(0x1401c1250, (statics::Dialog_Control_Action_With<0x1401e96e0>));
REIMPL_REPLACE(0x1401c1320, (statics::Dialog_Control_Action<0x1401e9860>));
REIMPL_REPLACE(0x1401c2470, (statics::Dialog_Control_Action_Flag<0x1401e73c0>));
REIMPL_REPLACE(0x1401c2620, (statics::Dialog_Control_Action_Flag<0x1401e74a0>));
REIMPL_REPLACE(0x1401c26f0, (statics::Dialog_Control_Action_With<0x1401e74b0>));
REIMPL_REPLACE(0x1401c3810, (engine::ui::Custom_Image_Action<engine::ui::Clear_Custom_Image_Tint>));
REIMPL_REPLACE(0x1401c3870, (engine::ui::Custom_Image_Action<engine::ui::Clear_Custom_Image_Border_Color>));
REIMPL_REPLACE(0x1401c38d0, (engine::ui::Custom_Image_Action<engine::ui::Hide_Custom_Image_Background>));
REIMPL_REPLACE(0x1401c3930, (engine::ui::Custom_Image_Action<engine::ui::Restore_Custom_Image_Border_Color>));
REIMPL_REPLACE(0x1401c3990, (engine::ui::Custom_Image_Action<engine::ui::Show_Custom_Image_Background>));
REIMPL_REPLACE(0x1401c3b00, (engine::ui::Custom_Image_Pointer_Action<engine::ui::Set_Custom_Image_Caption>));
REIMPL_REPLACE(0x1401c3bd0, (engine::ui::Custom_Image_Pointer_Action<engine::ui::Set_Custom_Image_Name>));
REIMPL_REPLACE(0x1401c40b0, (statics::Dialog_Control_Action_Flag<0x1401cdd60>));
REIMPL_REPLACE(0x1401c4140, (statics::Dialog_Control_Action<0x1401ce3e0>));
REIMPL_REPLACE(0x1401c4760, engine::ui::Set_Named_Control_Active);
REIMPL_REPLACE(0x1401c47d0, (statics::Dialog_Control_Action_Pointer<0x1401d1270>));
REIMPL_REPLACE(0x1401c4840, (statics::Dialog_Control_Action_With<0x1401d1370>));
REIMPL_REPLACE(0x1401c48b0, (statics::Dialog_Control_Action_With<0x1401d1420>));
REIMPL_REPLACE(0x1401c4920, (statics::Dialog_Control_Action<0x1401d1690>));
REIMPL_REPLACE(0x1401c49a0, (statics::Dialog_Control_Action_With<0x1401d1760>));
REIMPL_REPLACE(0x1401c9230, (statics::Destroy_Range<0x14001ec10, 0x40>));
REIMPL_REPLACE(0x1401cb100, (statics::Destroy_Vector<0x1401c9d70, 0x50>));
REIMPL_REPLACE(0x1401cb4a0, engine::graphics::Delete_Texture_Rect);
REIMPL_REPLACE(0x1401ce3e0, leaf::Refresh_Listbox_Frame_OU);
REIMPL_REPLACE(0x1401d2010, (statics::Deallocate<0x90>));
REIMPL_REPLACE(0x1401d8fd0, (statics::Free_List_Nodes_With_String<0x18, 0x38>));
REIMPL_REPLACE(0x1401d95c0, (statics::Destroy_Hash_Map<0x1401d8fd0, 0x38>));
REIMPL_REPLACE(0x1401dc3f0, engine::ui::Delete_Frame_Control);
REIMPL_REPLACE(0x1401eb8b0, engine::ui::Set_Custom_Image_Name);
REIMPL_REPLACE(0x1401fd650, (statics::Erase_Tree<0x14001eb00, 0x28, 0x48>));
REIMPL_REPLACE(0x1401fdcb0, (statics::Destroy_Range<0x1401fdb70, 0x1b0>));
REIMPL_REPLACE(0x1401fdcf0, (statics::Clear_Vector_Destroying<0x1401fdb70, 0x1b0>));
REIMPL_REPLACE(0x1401fdd50, (statics::Deallocate<0x1b0>));
REIMPL_REPLACE(0x1402079f0, (::foundation::Dynamic_Vector_Deleting_Destructor<0x140851fc8, ::foundation::kTrivialElements>));
// Entry implemented by game/net/connection_manager.cpp.
// Native connection/event lifetime registration lives with its implementation.
REIMPL_REPLACE(0x14020e290, (statics::Is_Key_Down<0x12>));
REIMPL_REPLACE(0x14020e2b0, (statics::Is_Key_Down<0x11>));
REIMPL_REPLACE(0x14020e2d0, (statics::Is_Key_Down<0x10>));
REIMPL_REPLACE(0x14020e2f0, (statics::Is_Key_Down<0x9>));
REIMPL_REPLACE(0x14020e310, (statics::Is_Key_Down<0x20>));
REIMPL_REPLACE(0x14020e330, (statics::Is_Key_Down<0xd>));
REIMPL_REPLACE(0x1402156d0, (statics::Destroy_List<0x140215740, 0xb8>));
REIMPL_REPLACE(0x140215740, (statics::Destroy_String_And_Member<0x20, 0x1402132f0>));
REIMPL_REPLACE(0x14021b300, (statics::Free_List_Nodes_With_String<0x10, 0x48>));
// Native Miles binding: game/audio/miles_samples.cpp (0x14021d4f0).
REIMPL_REPLACE(0x1402223f0, engine::signals::Destroy_Deferred_Map);
REIMPL_REPLACE(0x140222470, engine::signals::Destroy_Deferred_Vector);
REIMPL_REPLACE(0x1402225a0, engine::signals::Destroy_Deferred_Range_Entry);
REIMPL_REPLACE(0x1402268a0, (statics::Scalar_Deleting_Destructor_With_Base<0x140853520, 0x14022e3e0, 0x28>));
REIMPL_REPLACE(0x140226970, (statics::Clear_Vector_Class<0x140226690>));
REIMPL_REPLACE(0x14022fe40, (statics::Vector_Size_Divided<0x10, 0xc>));
REIMPL_REPLACE(0x140231ad0, engine::graphics::Delete_Cubic_Spline);
REIMPL_REPLACE(0x140241580, (statics::Tidy_Hash_Map<0x1402415e0>));
REIMPL_REPLACE(0x140241670, (statics::Scalar_Deleting_Destructor_Draining_List<0x1408559c8, 0x14020ac80, 0x14020a960, 0x48>));
REIMPL_REPLACE(0x1402426d0, (statics::Destroy_List_Releasing<0x10, 0x18>));
REIMPL_REPLACE(0x140242750, engine::lua::Tidy_Script_Records);
REIMPL_REPLACE(0x140242b50, (statics::Scalar_Deleting_Destructor<0x140249eb0, 0x48>));
REIMPL_REPLACE(0x140242c90, (statics::Scalar_Deleting_Destructor<0x1402427e0, 0x138>));
REIMPL_REPLACE(0x140248da0, (statics::Destroy_Range<0x140242a10, 0x40>));
REIMPL_REPLACE(0x140249020,engine::lua::Clear_Script_Pool_Table);
REIMPL_REPLACE(0x140249cc0, engine::lua::Tidy_Member_Map);
REIMPL_REPLACE(0x140249d20, (statics::Destroy_List<0x140249d90, 0x38>));
REIMPL_REPLACE(0x14024a190, engine::lua::Delete_Table_Value);
REIMPL_REPLACE(0x14024c6c0, (statics::Destroy_Range_Two_Strings<0x30, 0x8, 0x50>));
REIMPL_REPLACE(0x1402505c0,engine::lua::Service_Connection_Debugger);
REIMPL_REPLACE(0x1402505e0, (statics::Reorder_Thunk<0x14024c630>));
REIMPL_REPLACE(0x140250600, (statics::Reorder_Thunk<0x14024c6c0>));
REIMPL_REPLACE(0x1402507e0, (statics::Deallocate<0x28>));
REIMPL_REPLACE(0x140251790, (+[](){engine::lua::Set_Debug_Mode_If_Paused(0);}));
REIMPL_REPLACE(0x1402535e0, (+[](){engine::lua::Set_Debug_Mode_If_Paused(3);}));
REIMPL_REPLACE(0x140253600, (+[](){engine::lua::Set_Debug_Mode_If_Paused(5);}));
REIMPL_REPLACE(0x140253620, (+[](){engine::lua::Set_Debug_Mode_If_Paused(4);}));
REIMPL_REPLACE(0x140254520, engine::lua::Initialize_Member_Map);
REIMPL_REPLACE(0x1402547b0, engine::lua::Tidy_Thread_Map_Vector);
REIMPL_REPLACE(0x140254a60, (statics::Scalar_Deleting_Destructor<0x140249eb0, 0x40>));
REIMPL_REPLACE(0x140254aa0, (statics::Scalar_Deleting_Destructor<0x140249eb0, 0x28>));
REIMPL_REPLACE(0x140257410, (statics::Destroy_Range<0x140249cc0, 0x40>));
REIMPL_REPLACE(0x140257ed0, (statics::Destroy_Hash_Map_Trivial<0x28>));
REIMPL_REPLACE(0x140258000, (statics::Scalar_Deleting_Destructor_With_Base<0x140857a30, 0x14020a820, 0x10>));
REIMPL_REPLACE(0x140258400, (statics::Allocate_Construct_With_Field<0x50, 0x140257d00, 0x20>));
REIMPL_REPLACE(0x140258ca0, engine::lua::Destroy_Script_Proxy_Cache);
REIMPL_REPLACE(0x140259600, (statics::Field_Equal_If_Kind_Of<0x140a15928, 0x40>));
REIMPL_REPLACE(0x140259c10, engine::lua::Destroy_Signal_Wrapper_Cache);
REIMPL_REPLACE(0x14025a000, engine::lua::Delete_Event_Value);
REIMPL_REPLACE(0x14025acd0, (statics::Reorder_Thunk<0x140259c50>));
REIMPL_REPLACE(0x14025c080, (statics::Add_Child_To_Vector<0x10>));
REIMPL_REPLACE(0x14025c190, (statics::Add_Child_To_Vector<0x70>));
REIMPL_REPLACE(0x14025c2b0, (statics::Add_Child_To_Vector<0x40>));
REIMPL_REPLACE(0x14025d140, (statics::Erase_Tree_Trivial<0x50>));
REIMPL_REPLACE(0x14025fe80, (statics::Destroy_Range<0x14025d470, 0xa0>));
REIMPL_REPLACE(0x14025fec0, (statics::Deallocate<0xa0>));
REIMPL_REPLACE(0x140260990, (statics::Destroy_List<0x14001ec10, 0x48>));
REIMPL_REPLACE(0x140264800, (statics::Field_If_Attached_Or_Minus_One<0xc8>));
REIMPL_REPLACE(0x140264820, (statics::Field_If_Attached_Or_Minus_One<0xcc>));
REIMPL_REPLACE(0x140264840, (statics::Field_If_Attached_Or_Minus_One<0xc4>));
REIMPL_REPLACE(0x140266b60,engine::graphics::Delete_Game_Scene_Models);
REIMPL_REPLACE(0x140266be0,engine::graphics::Delete_Game_Scene);
REIMPL_REPLACE(0x140267fc0, (statics::Set_Three_Ints<0x68>));
REIMPL_REPLACE(0x1402682c0, engine::graphics::Delete_Fill_Rect);
REIMPL_REPLACE(0x140272dc0, (statics::Clear_Vector_Class<0x140272aa0>));
REIMPL_REPLACE(0x1402730a0, (statics::Model_Slot_Field<0x6c>));
REIMPL_REPLACE(0x1402730d0, (statics::Model_Slot_Float<0x170>));
REIMPL_REPLACE(0x140273100, (statics::Model_Slot_Float<0x174>));
REIMPL_REPLACE(0x140273130, (statics::Model_Slot_Field<0x178>));
namespace statics {
// Read-only original 0x140819960: e0 2e 65 42, float bits 0x42652ee0.
constexpr float Model_Slot_Radians_To_Degrees = 57.2957763671875f;

void* Model_Slot_Skybox_Name(void* self, std::int32_t index) {
    return Model_Slot_Field<0x20>(static_cast<std::uint8_t*>(self), index);
}

float Model_Slot_Skybox_Angle_X(void* self, std::int32_t index) {
    return Model_Slot_Float<0x124>(static_cast<const std::uint8_t*>(self), index) * Model_Slot_Radians_To_Degrees;
}

float Model_Slot_Skybox_Angle_Z(void* self, std::int32_t index) {
    return Model_Slot_Float<0x128>(static_cast<const std::uint8_t*>(self), index) * Model_Slot_Radians_To_Degrees;
}

void* Model_Slot_Background_Name(void* self, std::int32_t index) {
    return Model_Slot_Field<0x40>(static_cast<std::uint8_t*>(self), index);
}

float Model_Slot_Background_Angle_X(void* self, std::int32_t index) {
    return Model_Slot_Float<0x130>(static_cast<const std::uint8_t*>(self), index) * Model_Slot_Radians_To_Degrees;
}

float Model_Slot_Background_Angle_Z(void* self, std::int32_t index) {
    return Model_Slot_Float<0x134>(static_cast<const std::uint8_t*>(self), index) * Model_Slot_Radians_To_Degrees;
}

} // namespace statics

REIMPL_REPLACE(0x140273190, statics::Model_Slot_Skybox_Name);
REIMPL_REPLACE(0x1402731c0, statics::Model_Slot_Skybox_Angle_X);
REIMPL_REPLACE(0x1402731f0, statics::Model_Slot_Skybox_Angle_Z);
REIMPL_REPLACE(0x140273220, statics::Model_Slot_Background_Name);
REIMPL_REPLACE(0x140273250, statics::Model_Slot_Background_Angle_X);
REIMPL_REPLACE(0x140273280, statics::Model_Slot_Background_Angle_Z);
REIMPL_REPLACE(0x1402732b0, (statics::Model_Slot_Float<0x168>));
REIMPL_REPLACE(0x1402732e0, (statics::Model_Slot_Float<0x16c>));
REIMPL_REPLACE(0x1402733e0, (statics::Model_Slot_Field<0x104>));
REIMPL_REPLACE(0x140273410, (statics::Model_Slot_Field<0x60>));
REIMPL_REPLACE(0x14027eb10, (statics::Tidy_Hash_Map<0x14027ebe0>));
REIMPL_REPLACE(0x14027ebe0, (statics::Destroy_List<0x14027ec50, 0x38>));
REIMPL_REPLACE(0x14027ecc0, (statics::Tidy_Vector<0x14>));
REIMPL_REPLACE(0x14027f290,engine::players::Delete_Player);
REIMPL_REPLACE(0x14027ff80, (statics::Forward_To_Field<0x360, 0x1404af9b0>));
REIMPL_REPLACE(0x140281490, (statics::Pointer_Element_Or_Null<0x320>));
REIMPL_REPLACE(0x1402814b0, (statics::Pointer_Element_Or_Null<0x308>));
REIMPL_REPLACE(0x140282070, (statics::Contains_Pointer<0x438, 0x440>));
REIMPL_REPLACE(0x140282550, (statics::Contains_Pointer<0x1c8, 0x1d0>));
REIMPL_REPLACE(0x140282580, (statics::Contains_Pointer<0x1b0, 0x1b8>));
REIMPL_REPLACE(0x1402825b0, (statics::Contains_Pointer<0x298, 0x2a0>));
REIMPL_REPLACE(0x140285ee0, (statics::Remove_From_Vector<0x318>));
REIMPL_REPLACE(0x140285f30, (statics::Remove_From_Vector<0x300>));
REIMPL_REPLACE(0x1402860b0, (statics::Remove_From_Vector<0x1d8>));
REIMPL_REPLACE(0x140286100, (statics::Remove_From_Vector<0x1c0>));
REIMPL_REPLACE(0x140286150, (statics::Remove_From_Vector<0x1a8>));
REIMPL_REPLACE(0x1402861a0, (statics::Remove_From_Vector<0x2d8>));
REIMPL_REPLACE(0x140289150, (statics::Destroy_Range_Member<0x10, 0x1404ad530, 0x30>));
REIMPL_REPLACE(0x140289600, (statics::Deallocate<0x14>));
REIMPL_REPLACE(0x140289650, (statics::Scalar_Deleting_Destructor_Trivial<0x14085aec0, 0x10>));
REIMPL_REPLACE(0x140289680, ::players::ship_names::Delete_Holder);
REIMPL_REPLACE(0x1402896b0,engine::ai::Delete_The_AI_Holder);

REIMPL_REPLACE(0x14028a5d0,engine::ai::Get_The_AI);
// Personality getter registration is owned by ai/personality_manager.cpp.
REIMPL_REPLACE(0x14028a6f0, ::players::ship_names::Get);
REIMPL_REPLACE(0x14028a930, (statics::Pointer_Element_Or_Null<0x48>));
REIMPL_REPLACE(0x1402913e0, (statics::Scalar_Deleting_Destructor_With_Base<0x14085b178, 0x1402932d0, 0x18>));
REIMPL_REPLACE(0x140291970, (statics::Tidy_Pointer_Vector_Releasing<0x18>));
REIMPL_REPLACE(0x140294df0, (statics::Field_Of_Member_Or_Zero<0x2d0, 0x10>));
REIMPL_REPLACE(0x140298180, (statics::Release_Range<0x18>));
REIMPL_REPLACE(0x140298200, engine::modes::fighter_cells::Release_Holder);
REIMPL_REPLACE(0x140298250, engine::modes::fighter_cells::Delete_Holder);
REIMPL_REPLACE(0x14029a810, (::foundation::Dynamic_Vector_Destructor<0x14085ba10, ::foundation::kTrivialElements>));
REIMPL_REPLACE(0x14029b890, (statics::Scalar_Deleting_Destructor_VTable_Call_Base<0x14085b960, 0x14029c770, 0x140046490, 0x18>));

REIMPL_REPLACE(0x14029b960, events::Delete_Fleet_Result);
REIMPL_REPLACE(0x14029b9d0, engine::production::Delete_Reinforcements_Unloaded);
// 14029ba20: native SignalData base lifetime.
REIMPL_REPLACE(0x14029ba50, engine::production::Delete_Object_Owner_Change);
REIMPL_REPLACE(0x14029c710, (statics::Clear_Vector_Class<0x14029b5c0>));
REIMPL_REPLACE(0x1402ac2f0, (statics::List_First_Or_Null<0x8, 0x18>));
REIMPL_REPLACE(0x1402c0790, (statics::Deallocate<0x28>));
REIMPL_REPLACE(0x1402c5aa0, (statics::Destroy_Vector_Self_First<0x1402cb610, 0x48>));
// Owned faction record/interpolator lifetime:game/factions/record_runtime.cpp.
// Owned faction record/interpolator lifetime:game/factions/record_runtime.cpp.
REIMPL_REPLACE(0x1402c7bf0, (statics::Element_Or_Null<0x11fc0, 0x11fb8, 32>));
REIMPL_REPLACE(0x1402c7c10, (statics::Element_Or_Null<0x11ff0, 0x11fe8, 32>));
REIMPL_REPLACE(0x1402c7c30, (statics::Element_Or_Null<0x11f90, 0x11f88, 32>));
REIMPL_REPLACE(0x1402c7c50, (statics::Element_Or_Null<0x11fa8, 0x11fa0, 32>));
REIMPL_REPLACE(0x1402c7c70, (statics::Element_Or_Null<0x11fd8, 0x11fd0, 32>));
REIMPL_REPLACE(0x1402c7c90, (statics::Float_Pair_Select<0x11ef0>));
REIMPL_REPLACE(0x1402c7cc0, (statics::Float_Pair_Select<0x11f20>));
REIMPL_REPLACE(0x1402c7cf0, (statics::Float_Pair_Select<0x11f08>));
REIMPL_REPLACE(0x1402c7d20, (statics::Element_Or_Null<0x12008, 0x12000, 32>));
REIMPL_REPLACE(0x1402c7d40, (statics::Element_Or_Null<0x12038, 0x12030, 32>));
REIMPL_REPLACE(0x1402c7d60, (statics::Element_Or_Null<0x12020, 0x12018, 32>));
REIMPL_REPLACE(0x1402c7fa0, (statics::List_Element_Or_Default<0x708>));
REIMPL_REPLACE(0x1402c7fe0, (statics::List_Element_Or_Default<0x840>));
REIMPL_REPLACE(0x1402c8080, (statics::List_Element_Or_Default<0xbe8>));
REIMPL_REPLACE(0x1402c80c0, (statics::List_Element_Or_Default<0x978>));
REIMPL_REPLACE(0x1402c8100, (statics::List_Element_Or_Default<0xab0>));
REIMPL_REPLACE(0x1402c83e0, (statics::List_Count_Or_Zero<0x710>));
REIMPL_REPLACE(0x1402c8400, (statics::List_Count_Or_Zero<0x848>));
REIMPL_REPLACE(0x1402c8420, (statics::List_Count_Or_Zero<0xbf0>));
REIMPL_REPLACE(0x1402c8440, (statics::List_Count_Or_Zero<0x980>));
REIMPL_REPLACE(0x1402c8460, (statics::List_Count_Or_Zero<0xab8>));
REIMPL_REPLACE(0x1402d9480, (statics::Construct_Dynamic_Vector<0x14085c9f0, 8>));
REIMPL_REPLACE(0x1402d9530, (statics::Construct_Dynamic_Vector<0x14085c9d0, 8>));
REIMPL_REPLACE(0x1402da8d0, (statics::Destroy_Hash_Map_Trivial<0x18>));
REIMPL_REPLACE(0x1402da980, (statics::Destroy_List<0x14001eb00, 0x50>));
REIMPL_REPLACE(0x1402dab40, (statics::Tidy_Vector_Destroying<0x1404b3e40, 0x68>));
REIMPL_REPLACE(0x1402dabf0, (statics::Tidy_Vector_Destroying<0x1404bdf30, 0x10>));
REIMPL_REPLACE(0x1402dcbb0, (statics::Scalar_Deleting_Destructor_With_Base<0x14085c980, 0x1400471e0, 0x18>));
REIMPL_REPLACE(0x1402dcbf0, (statics::Scalar_Deleting_Destructor_With_Base<0x14085ca10, 0x1402e7560, 0x18>));
REIMPL_REPLACE(0x1402e74a0, (statics::Clear_Vector_Class<0x1402dc750>));
REIMPL_REPLACE(0x1402e7500, (statics::Clear_Vector_Class<0x1402dc850>));
REIMPL_REPLACE(0x140320d40, (statics::Vector_Size<0x48, 3>));
REIMPL_REPLACE(0x140323540, (statics::Clear_Vector_Class<0x140322bf0>));
REIMPL_REPLACE(0x1403235a0, (statics::Clear_Vector_Class<0x140322d50>));
REIMPL_REPLACE(0x140323600, (statics::Clear_Vector_Class<0x140322eb0>));
REIMPL_REPLACE(0x140325eb0, (statics::Destroy_Hash_Map_Trivial<0x38>));
REIMPL_REPLACE(0x1403263c0, engine::story::Delete_Event_Strings);
REIMPL_REPLACE(0x140326b20, (statics::Clear_Vector_Class<0x14001f520>));
REIMPL_REPLACE(0x140326e50, (statics::Forward_Event_With_Int<0x36, 0x14032e5f0>));
REIMPL_REPLACE(0x140326f20, (statics::Forward_Event_With_Int<0x3a, 0x14032e5f0>));
REIMPL_REPLACE(0x140326f50, (statics::Forward_Event_With_Int<0x3b, 0x14032e5f0>));
REIMPL_REPLACE(0x14032f150, engine::story::Tutorial_Planet_Selected);
REIMPL_REPLACE(0x14032f320, engine::story::Tutorial_Planet_Ground);
REIMPL_REPLACE(0x14032f380, engine::story::Tutorial_Planet_Space);
REIMPL_REPLACE(0x14032f9f0, (statics::Destroy_Range_Strings<0x28>));
// Faction converter lifetime: factions/database_runtime.cpp.
REIMPL_REPLACE(0x140330090, (statics::Destroy_Vector<0x14032f9f0, 0x28>));

REIMPL_REPLACE(0x140332bd0, (statics::Reorder_Thunk<0x14032f9f0>));
REIMPL_REPLACE(0x140333db0, (statics::Forget_If_Equal<0x1b0>));
REIMPL_REPLACE(0x140333dd0, (statics::Forget_If_Equal<0x1e0>));
REIMPL_REPLACE(0x140333df0, (statics::Forget_If_Equal<0x1f8>));
REIMPL_REPLACE(0x140333e10, (statics::Forget_If_Equal<0x1f0>));
REIMPL_REPLACE(0x140333e30, (statics::Forget_If_Equal<0x1a0>));
REIMPL_REPLACE(0x140333e50, (statics::Forget_If_Equal<0x1d0>));
REIMPL_REPLACE(0x140333e70, (statics::Forget_If_Equal<0x1c8>));
REIMPL_REPLACE(0x140333e90, (statics::Forget_If_Equal<0x1b8>));
REIMPL_REPLACE(0x140333eb0, (statics::Forget_If_Equal<0x1e8>));
REIMPL_REPLACE(0x140333ed0, (statics::Forget_If_Equal<0x1c0>));
REIMPL_REPLACE(0x140333ef0, (statics::Forget_If_Equal<0x1a8>));
REIMPL_REPLACE(0x140333f10, (statics::Forget_If_Equal<0x1d8>));
REIMPL_REPLACE(0x14033c040, (statics::Destroy_Vector_Self_First<0x14033f570, 0x28>));
REIMPL_REPLACE(0x14033c0d0, (statics::Destroy_Vector_Self_First<0x14033f600, 0x50>));
// Owned faction record/interpolator lifetime:game/factions/record_runtime.cpp.
// Owned faction record/interpolator lifetime:game/factions/record_runtime.cpp.
// 14033e3e0: native faction production cost factor.
// 14033e410: native faction production time factor.
REIMPL_REPLACE(0x14033e440, (statics::Float_Element_Or_Default<0x3058, 0x1407ffaf8>));
REIMPL_REPLACE(0x14033e470, (statics::Float_Element_Or_Default<0x3028, 0x1407ffaf8>));
REIMPL_REPLACE(0x14033e4a0, (statics::Float_Element_Or_Default<0x3010, 0x1407ffaf8>));
REIMPL_REPLACE(0x14033e600, (statics::Pair_First_Or_Null<0x2558>));
REIMPL_REPLACE(0x14033e630, (statics::Pair_First_Or_Null<0x2528>));
REIMPL_REPLACE(0x14033e660, (statics::Pair_First_Or_Null<0x2510>));
REIMPL_REPLACE(0x14033e690, (statics::Pair_First_Or_Null<0x24e0>));
REIMPL_REPLACE(0x14033e760, (statics::Find_Record_Value<0x22f8>));
REIMPL_REPLACE(0x14033e7d0, (statics::Find_Record_Value<0x22c8>));
REIMPL_REPLACE(0x14033e840, (statics::Find_Record_Value<0x22e0>));
REIMPL_REPLACE(0x14033e8b0, (statics::Find_Record_Value<0x22b0>));
// Native Victory_Record vector cleanup341a30: modes/victory_state.cpp.
REIMPL_REPLACE(0x1403464e0, (statics::Destroy_Range_Member<0x18, 0x140066600, 0x30>));
REIMPL_REPLACE(0x140346980, engine::ui::Named_Callback_140346980);
REIMPL_REPLACE(0x1403477f0, engine::ui::Named_Callback_1403477f0);
REIMPL_REPLACE(0x140347970, engine::ui::Named_Callback_140347970);
REIMPL_REPLACE(0x14034b7c0, (statics::Set_Bit_Flag<0xc0, 2>));
REIMPL_REPLACE(0x14034bdc0, (statics::Scaled_Pair_If_Flag<0x284, 0x1, 0x2e4, 0x300>));
REIMPL_REPLACE(0x14034bf10, (statics::String_Field_Or_Null<0x240>));
REIMPL_REPLACE(0x14034bf40, (statics::Field_Subobject_Or_Null<0x80, 0x358>));
REIMPL_REPLACE(0x14034c010, (statics::Field_Of_Member_Or_Zero<0x80, 0x3b4>));
REIMPL_REPLACE(0x14034c030, (statics::Field_Subobject_Or_Null<0x80, 0x310>));
REIMPL_REPLACE(0x14034c0b0, (statics::Field_Subobject_Or_Null<0x80, 0x2e8>));
REIMPL_REPLACE(0x14034c0d0, (statics::String_Field_Or_Null<0xc0>));
REIMPL_REPLACE(0x14034c1d0, (statics::String_Field_Or_Null<0x2c0>));
REIMPL_REPLACE(0x14034c200, (statics::String_Element_Or_Null<0x90>));
REIMPL_REPLACE(0x14034c300, (statics::Scaled_Pair_If_Flag<0x270, 0x1, 0x15c, 0x178>));
REIMPL_REPLACE(0x14034c340, (statics::String_Field_Or_Null<0x70>));
REIMPL_REPLACE(0x14034c3b0, (statics::Scaled_Pair_If_Flag<0x284, 0x40, 0x4c4, 0x4e0>));
REIMPL_REPLACE(0x14034c3f0, (statics::String_Element_Or_Null<0x190>));
REIMPL_REPLACE(0x14034c440, (statics::Field_Of_Member_Or_Zero<0x80, 0x3bc>));
REIMPL_REPLACE(0x14034c5b0, (statics::String_Field_Or_Null<0x260>));
REIMPL_REPLACE(0x14034c5e0, (statics::String_Element_Or_Null<0xa8>));
REIMPL_REPLACE(0x14034c660, (statics::Field_Subobject_Or_Null<0x80, 0x2f8>));
REIMPL_REPLACE(0x14034c690, (statics::Scaled_Pair_If_Flag<0x270, 0x1, 0x5b4, 0x5d0>));
REIMPL_REPLACE(0x14034c6e0, (statics::Scaled_Pair_If_Flag<0x270, 0x1, 0x564, 0x580>));
REIMPL_REPLACE(0x14034c720, (statics::String_Element_Or_Null<0x1c0>));
REIMPL_REPLACE(0x14034c990, (statics::Field_Subobject_Or_Null<0x80, 0x2e0>));
REIMPL_REPLACE(0x14034c9c0, (statics::Field_Subobject_Or_Null<0x80, 0x378>));
REIMPL_REPLACE(0x14034c9e0, (statics::Field_Subobject_Or_Null<0x80, 0x368>));
REIMPL_REPLACE(0x14034ca20, (statics::String_Element_Or_Null<0x228>));
REIMPL_REPLACE(0x14034ce40, (statics::Record_Bit_Or_Zero<0x3e0, 1>));
REIMPL_REPLACE(0x14034ce90, (statics::Record_Bit_Or_Zero<0x3e3, 5>));
REIMPL_REPLACE(0x14034cef0, (statics::Record_Bit_Or_Zero<0x3e1, 4>));
REIMPL_REPLACE(0x140350e70, (statics::Set_Bit_Flag<0x270, 5>));
REIMPL_REPLACE(0x140351030, (statics::Set_Bit_Flag<0xc0, 5>));
REIMPL_REPLACE(0x1403527b0, (statics::Set_Bit_Flag<0xc0, 3>));
REIMPL_REPLACE(0x140355200, (statics::Release_Range_Strided<0x40, 0x50>));
REIMPL_REPLACE(0x14035a0c0, (statics::Deallocate<0x54>));
// Native nested mode-vector deleting entry: game/modes/mode_vectors.cpp.
REIMPL_REPLACE(0x14035b2a0, engine::modes::Delete_Base_Mode);
REIMPL_REPLACE(0x140364ea0, (statics::Assign_Member_Reference<0x90>));
REIMPL_REPLACE(0x140366b80, (statics::Destroy_Range_Two_Strings<0x20, 0x0, 0x50>));
REIMPL_REPLACE(0x140366fd0, (statics::Erase_Tree<0x14001ec10, 0x20, 0x48>));
REIMPL_REPLACE(0x140369be0, (statics::Tidy_Hash_Map<0x140369c40>));
REIMPL_REPLACE(0x140369c40, (statics::Destroy_List<0x1404c46c0, 0x38, 0x18>));
REIMPL_REPLACE(0x140369dd0, (statics::Tidy_Vector_Member_Destroying<0x8, 0x1404c46c0, 0x28>));
REIMPL_REPLACE(0x140369f50, (statics::Tidy_Pointer_Vector_Releasing<0x8>));
REIMPL_REPLACE(0x140369ff0, foundation::Tidy_Trivial_Vector24);
REIMPL_REPLACE(0x1403713d0, (statics::Value_For_Id_Of_Three<0x2570, 0x2710, 0x28b0>));
REIMPL_REPLACE(0x140371410, (statics::Address_For_Id_Of_Three<0x2598, 0x2738, 0x28d8>));
REIMPL_REPLACE(0x140371450, (statics::Value_For_Id_Of_Three<0x25d8, 0x2778, 0x2918>));
REIMPL_REPLACE(0x140371510, (statics::Address_For_Id_Of_Three<0x24a0, 0x2640, 0x27e0>));
REIMPL_REPLACE(0x140371590, (statics::Address_For_Id_Of_Three<0x2470, 0x2610, 0x27b0>));
REIMPL_REPLACE(0x1403715d0, (statics::Value_For_Id_Of_Three<0x25f0, 0x2790, 0x2930>));
REIMPL_REPLACE(0x140371610, (statics::Value_For_Id_Of_Three<0x2600, 0x27a0, 0x2940>));
REIMPL_REPLACE(0x1403716f0, (statics::Value_For_Id_Of_Three<0x2528, 0x26c8, 0x2868>));
REIMPL_REPLACE(0x140371800, (statics::Address_For_Id_Of_Three<0x24e0, 0x2680, 0x2820>));
REIMPL_REPLACE(0x140372740, (statics::Field_Of_Object_Or_Own<0x230, 0x92c>));
REIMPL_REPLACE(0x140372760, (statics::Field_Of_Object_Or_Own<0x234, 0x928>));
REIMPL_REPLACE(0x140372780, (statics::Field_Of_Object_Or_Own<0x238, 0x668>));
REIMPL_REPLACE(0x140379aa0, (statics::Release_Range<0x8>));
REIMPL_REPLACE(0x140379b50, (statics::Allocate<0x18>));
REIMPL_REPLACE(0x140380330, (statics::Destroy_Range_Member<0x10, 0x1401f9440, 0x74>));
REIMPL_REPLACE(0x140380490, (statics::Allocate<0x74>));
REIMPL_REPLACE(0x140380500, (statics::Deallocate<0x74>));
// Hardpoint pointer-vector deleting lifetime is owned by gameobject/hardpoint_vector.cpp.
REIMPL_REPLACE(0x140395570, (statics::Forward_To_Member_Or_Value<0x2a0, 0x1402647c0, 0>));
REIMPL_REPLACE(0x140395660, (::gameobject::Object_Animation_State_Bits));
REIMPL_REPLACE(0x140395680, (statics::Forward_To_Member_Or_Value<0x2a0, 0x140264820, -1>));
REIMPL_REPLACE(0x140395900, (statics::Field_Subobject_Or_Null<0xb8, 0xc0>));
REIMPL_REPLACE(0x140397120, (statics::Field_Subobject_Or_Null<0xb8, 0xd8>));
REIMPL_REPLACE(0x14039b000, (statics::Forward_To_Member_Or_False<0xa8, 0x140556a70>));
REIMPL_REPLACE(0x1403a8280, (statics::Forward_To_Field<0x2a0, 0x140265950>));
REIMPL_REPLACE(0x1403ac900, (statics::Deallocate<0x38>));
REIMPL_REPLACE(0x1403aca10, (statics::Scalar_Deleting_Destructor_With_Member<0x30, 0x14001e870, 0x1407ff8b8, 0x248>));
REIMPL_REPLACE(0x1403acf20, (statics::Scalar_Deleting_Destructor_With_Member<0x30, 0x14001e870, 0x1407ff8b8, 0x60>));
REIMPL_REPLACE(0x1403ad3f0, (statics::Scalar_Deleting_Destructor_With_Member<0x30, 0x14001e870, 0x1407ff8b8, 0x68>));
REIMPL_REPLACE(0x1403aee50, (statics::Construct_With_Two_Fields<0x140512c50, 0x140866ba0, 0x20, 0x2, 0x248, 0x0>));
REIMPL_REPLACE(0x1403aee90, (statics::Scalar_Deleting_Destructor_With_Member<0x30, 0x14001e870, 0x1407ff8b8, 0x250>));
REIMPL_REPLACE(0x1403af290, events::Construct_Move_Object_To_Object_Event);
REIMPL_REPLACE(0x1403af2c0, (statics::Scalar_Deleting_Destructor_With_Member<0x30, 0x14001e870, 0x1407ff8b8, 0x50>));
REIMPL_REPLACE(0x1403af500, (statics::Scalar_Deleting_Destructor_With_Member<0x30, 0x14001e870, 0x1407ff8b8, 0x258>));
REIMPL_REPLACE(0x1403b4c90, (statics::Release_Singleton_Holder<0x1403b54d0, 0x168>));
REIMPL_REPLACE(0x1403b4ce0, (statics::Scalar_Deleting_Destructor_Trivial<0x140867370, 0x10>));
REIMPL_REPLACE(0x1403b4d10, (statics::Scalar_Deleting_Destructor_Trivial<0x140867388, 0x10>));
REIMPL_REPLACE(0x1403b7f40, (statics::Array_Element<0x3a0>));
REIMPL_REPLACE(0x1403b7fd0, (statics::Vector_Size<0x3a0, 3>));
REIMPL_REPLACE(0x1403b7ff0, (Audio_Listener_Adapter<2>));
REIMPL_REPLACE(0x1403b8150, (statics::Copy_Six_Ints_Return<0x418>));
REIMPL_REPLACE(0x1403bb840, (statics::Call_Field_Then_Self<0x328, 0x140276ff0, 0x1403bbed0>));
REIMPL_REPLACE(0x1403bbb30, (statics::Call_Field_Then_Self<0x328, 0x1402770e0, 0x1403bbed0>));
REIMPL_REPLACE(0x1403bbcd0, (statics::Call_Field_Then_Self<0x328, 0x140277030, 0x1403bbed0>));
REIMPL_REPLACE(0x1403bd250, (statics::Destroy_Vector<0x1403bcb40, 0x18>));
REIMPL_REPLACE(0x1403c17b0, (statics::Reorder_Thunk<0x1403bcb40>));
// Native Select passed-object cleanup: behaviors/simple_f/select_behavior.cpp.
REIMPL_REPLACE(0x1403c5f30, (::foundation::Dynamic_Vector_Deleting_Destructor<0x1408681d0, ::foundation::kTrivialElements>));
REIMPL_REPLACE(0x1403ee600, (statics::Destroy_Range<0x1404b3e40, 0x68>));
REIMPL_REPLACE(0x1403ee640, (statics::Clear_Vector_Destroying<0x1404b3e40, 0x68>));
REIMPL_REPLACE(0x1403ee6a0, (statics::Deallocate<0x68>));
REIMPL_REPLACE(0x1403f37c0, engine::production::Delete_Ownership_Change);
REIMPL_REPLACE(0x1403f8500, gameobject::Planetary_Index);
REIMPL_REPLACE(0x1403f8b70, (statics::Nested_Field<0xb8, 0x1a8>));
// 1403ffee0: native production construction-record lifetime.
REIMPL_REPLACE(0x140403ab0, (statics::Construct_With_Two_Fields<0x140512c50, 0x140869428, 0x48, 0x3fffff, 0x20, 0xc>));
REIMPL_REPLACE(0x140403ae0, (statics::Scalar_Deleting_Destructor_With_Member<0x30, 0x14001e870, 0x1407ff8b8, 0x58>));
REIMPL_REPLACE(0x140404950, engine::modes::fighter_cells::Get);
REIMPL_REPLACE(0x140406180, (statics::Set_Nested_Pointer<0x110, 0x58>));
REIMPL_REPLACE(0x140406210, (statics::Set_Nested_Pointer<0x110, 0x50>));
REIMPL_REPLACE(0x140408130, (statics::Pointer_Element_Or_Null<0x30>));
REIMPL_REPLACE(0x140409ab0, (statics::Reorder_Thunk<0x1404071c0>));
REIMPL_REPLACE(0x14040cfc0, (statics::Construct_Hash_Map<0x20>));
REIMPL_REPLACE(0x14041a4e0, foundation::Last_Formation_Order);
REIMPL_REPLACE(0x14041a530, foundation::Last_Movement_Command_At_E8);
REIMPL_REPLACE(0x14041af10, foundation::Last_Movement_Command);
REIMPL_REPLACE(0x14041afb0, (statics::Vector_Size_Divided<0xf8, 0x68>));
REIMPL_REPLACE(0x14041b470, foundation::Formation_Member_Count);
REIMPL_REPLACE(0x1404254a0, (statics::Change_Vector_Array<0x68>));
REIMPL_REPLACE(0x140425550, (statics::Destroy_Range<0x14040d940, 0x278>));
REIMPL_REPLACE(0x140425590, (statics::Tidy_Vector<0x68>));
REIMPL_REPLACE(0x1404258b0, statics::Allocate_Record104_Storage);
REIMPL_REPLACE(0x140425920, (statics::Allocate<0x34>));
REIMPL_REPLACE(0x140425990, leaf::Clear_Formation_Path_Map_KY);
REIMPL_REPLACE(0x140425a30, (statics::Deallocate<0x278>));
REIMPL_REPLACE(0x140425a80, (statics::Deallocate<0x34>));
REIMPL_REPLACE(0x1404261d0, (statics::Field_Of_Field_Or_Null<0xa8, 0x1f0>));
REIMPL_REPLACE(0x140429370, (statics::Scalar_Deleting_Destructor_With_Member<0x30, 0x14001e870, 0x1407ff8b8, 0x268>));
REIMPL_REPLACE(0x14042b420, (statics::Set_Nested_Byte<0x148, 0x54>));
REIMPL_REPLACE(0x14042bae0, (statics::Scalar_Deleting_Destructor_Three_VTables<0x140869ea0, 0x14086a1b0, 0x14086a1d8, 0x1404c3310, 0x40>));
REIMPL_REPLACE(0x14042e3b0, gameobject::Tactical_Build_Reference);
REIMPL_REPLACE(0x14042e3d0, gameobject::Tactical_Object_Reference);
REIMPL_REPLACE(0x140432740, (statics::Field_Of_Field_Or_Null<0xc0, 0x88>));
REIMPL_REPLACE(0x140432c50, (statics::Field_Of_Field_Or_Null<0xc0, 0x80>));
REIMPL_REPLACE(0x140438ad0, engine::modes::Construct_Land_Movement_Coordinator);
REIMPL_REPLACE(0x140438b00, engine::modes::Delete_Land_Movement_Coordinator);
REIMPL_REPLACE(0x14043eab0, (statics::Record_Flag_Or_Zero<0x2b>));
REIMPL_REPLACE(0x14043fa10, (statics::Record_Flag_Or_Zero<0x29>));
REIMPL_REPLACE(0x14043fa30, (statics::Record_Flag_Or_Zero<0x2c>));
REIMPL_REPLACE(0x14043fa50, (statics::Record_Flag_Or_Zero<0x28>));
REIMPL_REPLACE(0x14043fa70, (statics::Record_Flag_Or_Zero<0x20>));
REIMPL_REPLACE(0x14043fa90, (statics::Record_Flag_Or_Zero<0x2a>));
REIMPL_REPLACE(0x1404470b0, (statics::Contains_Pointer<0x2a8, 0x2b0>));
REIMPL_REPLACE(0x1404470e0, (statics::Contains_Pointer<0x2d8, 0x2e0>));
REIMPL_REPLACE(0x140447110, (statics::Contains_Pointer<0x2c0, 0x2c8>));
REIMPL_REPLACE(0x140447140, (statics::Contains_Pointer<0x2f0, 0x2f8>));
REIMPL_REPLACE(0x140450590,engine::story::Destroy_Event_Vector);
REIMPL_REPLACE(0x140450ab0, engine::story::Delete_Event_Prerequisites);
// Owned CheckDestroyed event lifetime: story/event_runtime.cpp.
REIMPL_REPLACE(0x140450b30, (statics::Scalar_Deleting_Destructor_Two_Members<0x378, 0x140066600, 0x360, 0x140066600, 0x140450600, 0x390>));
REIMPL_REPLACE(0x140450b80, engine::story::Delete_Difficulty_Event);
REIMPL_REPLACE(0x140450bc0, engine::story::Delete_Flag_Event);
REIMPL_REPLACE(0x140450c10, engine::story::Delete_Event);
REIMPL_REPLACE(0x140450c50, engine::story::Delete_Paired_Name_Event);
REIMPL_REPLACE(0x140450ca0, engine::story::Delete_Construct_Level_Event);
REIMPL_REPLACE(0x140450cf0,engine::story::Delete_Destroy_Base_Event);
REIMPL_REPLACE(0x140450e50, engine::story::Delete_Elapsed_Event);
REIMPL_REPLACE(0x140450ef0, engine::story::Delete_Objective_Timeout_Event);
REIMPL_REPLACE(0x140451150, engine::story::Delete_String_Event);
REIMPL_REPLACE(0x1404511a0,engine::story::Delete_Win_Battles_Event);
REIMPL_REPLACE(0x14046e570, (statics::Call_Return_Argument<0x14046e590>));
REIMPL_REPLACE(0x1404758c0, (statics::Scalar_Deleting_Destructor_Trivial<0x1408736f8, 0x8>));
REIMPL_REPLACE(0x1404765b0, (statics::Return_Short_String_Literal<0x140873768, 15>));
REIMPL_REPLACE(0x140476ae0, audio::Erase_Animation_Tree);
REIMPL_REPLACE(0x140476c00, audio::Destroy_Animation_Records);
REIMPL_REPLACE(0x140476cb0, (statics::Destroy_String_Member<0x10>));
REIMPL_REPLACE(0x1404778c0, audio::Destroy_Animation_Range);
REIMPL_REPLACE(0x140477fb0, (statics::Destroy_String_And_Member<0x20, 0x1404c4770>));
// Campaign clear registrations now belong to foundation/campaign_vectors.cpp.
// Campaign clear registrations now belong to foundation/campaign_vectors.cpp.
// Campaign clear registrations now belong to foundation/campaign_vectors.cpp.
REIMPL_REPLACE(0x14047dfd0, (statics::Clear_Vector_Class<0x14047d820>));
REIMPL_REPLACE(0x140483b90, engine::ai::Destroy_Targeting_Priority_Registry_Base);
REIMPL_REPLACE(0x140483c00, engine::ai::Delete_Targeting_Priority_Registry_Base);
REIMPL_REPLACE(0x140484c30, engine::ai::Destroy_Difficulty_Registry_Base);
REIMPL_REPLACE(0x140484ca0, engine::ai::Delete_Difficulty_Registry_Base);
// Owned occlusion vector deleting adapter: render/occlusion_cache.cpp.
REIMPL_REPLACE(0x14048ca60, engine::modes::Delete_XML_Loadable);
// Black Market indexed access lives in resources/black_market_items.cpp.
REIMPL_REPLACE(0x140491300, engine::simulation::Delete_Auto_Resolve);
REIMPL_REPLACE(0x140491340, engine::simulation::Delete_Auto_Resolve_Base);
REIMPL_REPLACE(0x1404928b0, (statics::Clear_Vector_Class<0x140492670>));
REIMPL_REPLACE(0x1404993f0, (statics::Construct_With_Field<0x140512c50, 0x140875aa0, 0x20, 15>));
REIMPL_REPLACE(0x1404aded0, (statics::Construct_With_Field<0x140512c50, 0x140876030, 0x20, 49>));
REIMPL_REPLACE(0x1404adfd0, (statics::Construct_With_Field<0x140512c50, 0x1408760a0, 0x20, 51>));
REIMPL_REPLACE(0x1404af980, engine::ai::Delete_AIPlayer_Diagnostic);
REIMPL_REPLACE(0x1404aff10, engine::ai::New_AIPlayer_Diagnostic);
REIMPL_REPLACE(0x1404b2020, (Audio_Listener_Adapter<0>));
REIMPL_REPLACE(0x1404b7ed0, (statics::Lerp_Fields<0x308, 0x1404b7e20>));
REIMPL_REPLACE(0x1404b7f10, (statics::Lerp_Fields<0x318, 0x1404b7e20>));
REIMPL_REPLACE(0x1404b7f50, (statics::Lerp_Fields<0x310, 0x1404b7e20>));
REIMPL_REPLACE(0x1404b8510, engine::calculation::Planet_Control_Value);
REIMPL_REPLACE(0x1404bdda0, (statics::Change_Vector_Array<0x18>));
// Native connection/event lifetime registration lives with its implementation.
// Native connection/event lifetime registration lives with its implementation.
// Native event lifetime registration lives with its class.
// Native event lifetime registration lives with its class.
// Native event lifetime registration lives with its class.
REIMPL_REPLACE(0x1404c6740, (statics::Destroy_Range<0x14001ec10, 0x30>));
REIMPL_REPLACE(0x1404d2620, (statics::Tidy_Hash_Map<0x1404d2680>));
REIMPL_REPLACE(0x1404d2680, (statics::Destroy_List<0x1404d68c0, 0x38, 0x18>));
REIMPL_REPLACE(0x1404d26f0, (statics::Tidy_Vector_Destroying<0x1404d68c0, 0x20>));
REIMPL_REPLACE(0x1404d6600, (statics::Destroy_Range<0x1404d68c0, 0x20>));
REIMPL_REPLACE(0x1404d6640, (statics::Release_Range<0x30>));
REIMPL_REPLACE(0x1404d68c0, (statics::Tidy_Pointer_Vector_Releasing<0x30>));
REIMPL_REPLACE(0x1404d6a60, (statics::Construct_With_Field<0x1405126c0, 0x1408792a0, 0x20, 50>));
REIMPL_REPLACE(0x1404d7750, (Audio_Listener_Adapter<1>));
REIMPL_REPLACE(0x1404d7780, (statics::Copy_Six_Ints_Return<0x390>));
REIMPL_REPLACE(0x1404d77e0, (statics::Copy_Six_Ints_Return<0x3a8>));
REIMPL_REPLACE(0x1404d9ca0,engine::ai::Delete_The_AI);
REIMPL_REPLACE(0x1404daf00, (statics::Tidy_Hash_Map<0x1404daf60>));
REIMPL_REPLACE(0x1404daf60, (statics::Destroy_List<0x14001ec10, 0x40>));
REIMPL_REPLACE(0x1404db060, (statics::Scalar_Deleting_Destructor_Trivial<0x1408736f8, 0x28>));
REIMPL_REPLACE(0x1404dda30, (statics::Return_String_Literal<0x1408797b0, 17>));
REIMPL_REPLACE(0x1404e0990, (statics::Clear_Hash_Map<0x1404e0740, 0x1404da170>));
REIMPL_REPLACE(0x1404e1760, (statics::Construct_Hash_Map<0x70>));
REIMPL_REPLACE(0x1404e18c0, engine::ai::Delete_Galactic_Perception);
REIMPL_REPLACE(0x1404e4f80, (statics::Destroy_Range<0x1404b12f0, 0x40>));
REIMPL_REPLACE(0x1404e6f80, engine::ai::Construct_Plan_Registry);
REIMPL_REPLACE(0x1404e7010, engine::ai::Destroy_Plan_Registry_Base);
REIMPL_REPLACE(0x1404e7080, engine::ai::Delete_Plan_Registry_Base);
REIMPL_REPLACE(0x1404e70c0, engine::ai::Delete_Plan_Registry);
REIMPL_REPLACE(0x1404e8920, engine::ai::Construct_Template_Registry);
REIMPL_REPLACE(0x1404e89b0, engine::ai::Destroy_Template_Registry_Base);
REIMPL_REPLACE(0x1404e8fb0, engine::ai::Delete_Template_Registry_Base);
REIMPL_REPLACE(0x1404e8ff0, engine::ai::Delete_Template_Registry);
REIMPL_REPLACE(0x1404e9080, engine::ai::Release_Template_Record);
REIMPL_REPLACE(0x1404ee3f0, (statics::Assign_String_Member<0x8, 0x140022730, 16>));
REIMPL_REPLACE(0x1404f2e40, (statics::Construct_Hash_Map<0x30>));
REIMPL_REPLACE(0x1404f2f10, (statics::Destroy_Hash_Map<0x1404f2d80, 0x30>));
REIMPL_REPLACE(0x1404f2f90, (statics::Destroy_Two_Parts<0x40, 0x1404f2f10, 0x1404f2f10>));
REIMPL_REPLACE(0x1404f6450, (statics::Set_Nested_Byte<0x108, 0x38>));
REIMPL_REPLACE(0x1404f6460, (statics::Set_Nested_Byte<0x108, 0x39>));
REIMPL_REPLACE(0x1404f9c40, engine::modes::fighter_cells::Destroy);
REIMPL_REPLACE(0x140503850, (statics::Scalar_Deleting_Destructor_Trivial<0x14087b850, 0x10>));
REIMPL_REPLACE(0x140504720, (statics::Destroy_Hash_Map<0x140503920, 0x30>));
REIMPL_REPLACE(0x140505dd0, (statics::Allocate_Owner_Node<0x14087b8a0, 0x10>));
REIMPL_REPLACE(0x140508e30, engine::modes::Dynamic_Land_Pathfinder);
REIMPL_REPLACE(0x140509050, (statics::Return_String_Literal<0x14087b8c8, 16>));
REIMPL_REPLACE(0x14050b200, (statics::Clear_Hash_Map<0x14050afe0, 0x140503920>));
REIMPL_REPLACE(0x14050fea0, (statics::Reorder_Thunk<0x14050c680>));
REIMPL_REPLACE(0x1405128a0, (::foundation::Dynamic_Vector_Deleting_Destructor<0x14087bda8, ::foundation::kTrivialElements>));
REIMPL_REPLACE(0x140515da0, (statics::Call_Return_Argument<0x140515aa0>));
REIMPL_REPLACE(0x140517ae0, (statics::Script_Dispatch_Thunk<0x140a3fab0, 0x218, 2>));
REIMPL_REPLACE(0x140517b30, (statics::Script_Dispatch_Thunk<0x140a3f930, 0x210, 12>));
REIMPL_REPLACE(0x140517b80, (statics::Script_Dispatch_Thunk<0x140a3f8f0, 0x208, 2>));
REIMPL_REPLACE(0x140517bd0, (statics::Script_Dispatch_Thunk<0x140a3e890, 0x178, 3>));
REIMPL_REPLACE(0x140517c20, (statics::Script_Dispatch_Thunk<0x140a3f470, 0x1e0, 6>));
REIMPL_REPLACE(0x140517c70, (statics::Script_Dispatch_Thunk<0x140a40eb0, 0x278, 15>));
REIMPL_REPLACE(0x140517cc0, (statics::Script_Dispatch_Thunk<0x140a3f530, 0x1e8, 8>));
REIMPL_REPLACE(0x140517d60, (statics::Script_Dispatch_Thunk<0x140a3f290, 0x1d0, 2>));
REIMPL_REPLACE(0x140517db0, (statics::Script_Dispatch_Thunk<0x140a3f2d0, 0x1d8, 13>));
REIMPL_REPLACE(0x140517e00, (statics::Script_Dispatch_Thunk<0x140a421d0, 0x318, 6>));
REIMPL_REPLACE(0x140517e50, (statics::Script_Dispatch_Thunk<0x140a40750, 0x240, 17>));
REIMPL_REPLACE(0x140517ea0, (statics::Script_Dispatch_Thunk<0x140a3de50, 0xd0, 4>));
REIMPL_REPLACE(0x140517ef0, (statics::Script_Dispatch_Thunk<0x140a41ed0, 0x300, 12>));
REIMPL_REPLACE(0x140517f40, (statics::Script_Dispatch_Thunk<0x140a42f70, 0x398, 4>));
REIMPL_REPLACE(0x140517f90, (statics::Script_Dispatch_Thunk<0x140a42370, 0x338, 4>));
REIMPL_REPLACE(0x140517fe0, (statics::Script_Dispatch_Thunk<0x140a42ff0, 0x3a0, 9>));
REIMPL_REPLACE(0x140518030, (statics::Script_Dispatch_Thunk<0x140a3eff0, 0x1c0, 12>));
REIMPL_REPLACE(0x140518080, (statics::Script_Dispatch_Thunk<0x140a3aa70, 0x88, 51>));
REIMPL_REPLACE(0x140518200, (statics::Script_Dispatch_Thunk<0x140a42a50, 0x368, 3>));
REIMPL_REPLACE(0x140518250, (statics::Script_Dispatch_Thunk<0x140a3df30, 0xe0, 11>));
REIMPL_REPLACE(0x1405182a0, (statics::Script_Dispatch_Thunk<0x140a38dd0, 0x50, 103>));
REIMPL_REPLACE(0x1405182f0, (statics::Script_Dispatch_Thunk<0x140a3e090, 0xe8, 3>));
REIMPL_REPLACE(0x140518340, (statics::Script_Dispatch_Thunk<0x140a41e30, 0x2f0, 2>));
REIMPL_REPLACE(0x140518390, (statics::Script_Dispatch_Thunk<0x140a43210, 0x3b8, 5>));
REIMPL_REPLACE(0x1405183e0, (statics::Script_Dispatch_Thunk<0x140a433b0, 0x3c8, 1>));
REIMPL_REPLACE(0x140518430, (statics::Script_Dispatch_Thunk<0x140a3f7b0, 0x200, 10>));
REIMPL_REPLACE(0x140518480, (statics::Script_Dispatch_Thunk<0x140a3dab0, 0xb0, 3>));
REIMPL_REPLACE(0x1405184d0, (statics::Script_Dispatch_Thunk<0x140a40a30, 0x250, 14>));
REIMPL_REPLACE(0x140518520, (statics::Script_Dispatch_Thunk<0x140a42e50, 0x390, 9>));
REIMPL_REPLACE(0x140518570, (statics::Script_Dispatch_Thunk<0x140a39eb0, 0x70, 27>));
REIMPL_REPLACE(0x140518610, (statics::Script_Dispatch_Thunk<0x140a3ebb0, 0x198, 6>));
REIMPL_REPLACE(0x140518660, (statics::Script_Dispatch_Thunk<0x140a41090, 0x280, 16>));
REIMPL_REPLACE(0x1405186b0, (statics::Script_Dispatch_Thunk<0x140a41d50, 0x2d0, 2>));
REIMPL_REPLACE(0x140518700, (statics::Script_Dispatch_Thunk<0x140a41430, 0x298, 1>));
REIMPL_REPLACE(0x140518750, (statics::Script_Dispatch_Thunk<0x140a3e210, 0x110, 7>));
REIMPL_REPLACE(0x1405187a0, (statics::Script_Dispatch_Thunk<0x140a3ded0, 0xd8, 3>));
REIMPL_REPLACE(0x1405187f0, (statics::Script_Dispatch_Thunk<0x140a3b0d0, 0x90, 302>));
REIMPL_REPLACE(0x140518840, (statics::Script_Dispatch_Thunk<0x140a3e550, 0x150, 2>));
REIMPL_REPLACE(0x140518890, (statics::Script_Dispatch_Thunk<0x140a40690, 0x238, 6>));
REIMPL_REPLACE(0x1405188e0, (statics::Script_Dispatch_Thunk<0x140a42330, 0x330, 2>));
REIMPL_REPLACE(0x140518930, (statics::Script_Dispatch_Thunk<0x140a42730, 0x350, 6>));
REIMPL_REPLACE(0x140518980, (statics::Script_Dispatch_Thunk<0x140a3e7b0, 0x170, 7>));
REIMPL_REPLACE(0x1405189d0, (statics::Script_Dispatch_Thunk<0x140a3ea70, 0x190, 10>));
REIMPL_REPLACE(0x140518a20, (statics::Script_Dispatch_Thunk<0x140a42290, 0x320, 1>));
REIMPL_REPLACE(0x140518a70, (statics::Script_Dispatch_Thunk<0x140a3e9b0, 0x188, 6>));
REIMPL_REPLACE(0x140518ac0, (statics::Script_Dispatch_Thunk<0x140a3e8f0, 0x180, 6>));
REIMPL_REPLACE(0x140518b10, (statics::Script_Dispatch_Thunk<0x140a3e590, 0x158, 7>));
REIMPL_REPLACE(0x140518b60, (statics::Script_Dispatch_Thunk<0x140a3da90, 0xa8, 1>));
REIMPL_REPLACE(0x140518bb0, (statics::Script_Dispatch_Thunk<0x140a41d90, 0x2d8, 2>));
REIMPL_REPLACE(0x140518c00, (statics::Script_Dispatch_Thunk<0x140a33c90, 0x40, 615>));
REIMPL_REPLACE(0x140518ca0, (statics::Script_Dispatch_Thunk<0x140a41810, 0x2b8, 2>));
REIMPL_REPLACE(0x140518cf0, (statics::Script_Dispatch_Thunk<0x140a40d90, 0x270, 9>));
REIMPL_REPLACE(0x140518de0, (statics::Script_Dispatch_Thunk<0x140a3f170, 0x1c8, 9>));
REIMPL_REPLACE(0x140518e30, (statics::Script_Dispatch_Thunk<0x140a3ec70, 0x1a0, 8>));
REIMPL_REPLACE(0x140518e80, (statics::Script_Dispatch_Thunk<0x140a3a2b0, 0x80, 62>));
REIMPL_REPLACE(0x140518ed0, (statics::Script_Dispatch_Thunk<0x140a3e670, 0x160, 5>));
REIMPL_REPLACE(0x140518f20, (statics::Script_Dispatch_Thunk<0x140a32f50, 0x8, 24>));
REIMPL_REPLACE(0x140518f70, (statics::Script_Dispatch_Thunk<0x140a40d50, 0x268, 2>));
REIMPL_REPLACE(0x140518fc0, (statics::Script_Dispatch_Thunk<0x140a41290, 0x288, 6>));
REIMPL_REPLACE(0x140519010, (statics::Script_Dispatch_Thunk<0x140a41350, 0x290, 7>));
REIMPL_REPLACE(0x140519060, (statics::Script_Dispatch_Thunk<0x140a42bf0, 0x380, 12>));
REIMPL_REPLACE(0x1405190b0, (statics::Script_Dispatch_Thunk<0x140a3e1d0, 0x100, 1>));
REIMPL_REPLACE(0x140519100, (statics::Script_Dispatch_Thunk<0x140a425b0, 0x348, 12>));
REIMPL_REPLACE(0x140519150, (statics::Script_Dispatch_Thunk<0x140a427f0, 0x358, 12>));
REIMPL_REPLACE(0x1405191a0, (statics::Script_Dispatch_Thunk<0x140a40570, 0x230, 9>));
REIMPL_REPLACE(0x1405191f0, (statics::Script_Dispatch_Thunk<0x140a337f0, 0x20, 19>));
REIMPL_REPLACE(0x140519240, (statics::Script_Dispatch_Thunk<0x140a3e0f0, 0xf0, 3>));
REIMPL_REPLACE(0x140519290, (statics::Script_Dispatch_Thunk<0x140a3e1f0, 0x108, 1>));
REIMPL_REPLACE(0x1405192e0, (statics::Script_Dispatch_Thunk<0x140a41cd0, 0x2c8, 4>));
REIMPL_REPLACE(0x140519330, (statics::Script_Dispatch_Thunk<0x140a3f630, 0x1f0, 10>));
REIMPL_REPLACE(0x140519380, (statics::Script_Dispatch_Thunk<0x140a33b70, 0x30, 6>));
REIMPL_REPLACE(0x1405193d0, (statics::Script_Dispatch_Thunk<0x140a40c30, 0x260, 9>));
REIMPL_REPLACE(0x140519420, (statics::Script_Dispatch_Thunk<0x140a433d0, 0x3d0, 1>));
REIMPL_REPLACE(0x140519470, (statics::Script_Dispatch_Thunk<0x140a3eed0, 0x1b8, 9>));
REIMPL_REPLACE(0x1405194c0, (statics::Script_Dispatch_Thunk<0x140a3e450, 0x140, 4>));
REIMPL_REPLACE(0x140519510, (statics::Script_Dispatch_Thunk<0x140a3e4d0, 0x148, 4>));
REIMPL_REPLACE(0x140519560, (statics::Script_Dispatch_Thunk<0x140a3e3d0, 0x130, 2>));
REIMPL_REPLACE(0x1405195b0, (statics::Script_Dispatch_Thunk<0x140a3e410, 0x138, 2>));
REIMPL_REPLACE(0x140519600, (statics::Script_Dispatch_Thunk<0x140a42d70, 0x388, 7>));
REIMPL_REPLACE(0x140519650, (statics::Script_Dispatch_Thunk<0x140a39c50, 0x68, 19>));
REIMPL_REPLACE(0x1405196a0, (statics::Script_Dispatch_Thunk<0x140a42110, 0x310, 6>));
REIMPL_REPLACE(0x1405196f0, (statics::Script_Dispatch_Thunk<0x140a3e710, 0x168, 5>));
REIMPL_REPLACE(0x140519740, (statics::Script_Dispatch_Thunk<0x140a3e350, 0x120, 3>));
REIMPL_REPLACE(0x140519790, (statics::Script_Dispatch_Thunk<0x140a3e2f0, 0x118, 3>));
REIMPL_REPLACE(0x1405197e0, (statics::Script_Dispatch_Thunk<0x140a3e3b0, 0x128, 1>));
REIMPL_REPLACE(0x140519830, (statics::Script_Dispatch_Thunk<0x140a42b30, 0x378, 6>));
REIMPL_REPLACE(0x140519880, (statics::Script_Dispatch_Thunk<0x140a41e70, 0x2f8, 3>));
REIMPL_REPLACE(0x1405198d0, (statics::Script_Dispatch_Thunk<0x140a3ed70, 0x1a8, 8>));
REIMPL_REPLACE(0x140519920, (statics::Script_Dispatch_Thunk<0x140a40bf0, 0x258, 2>));
REIMPL_REPLACE(0x1405199c0, (statics::Script_Dispatch_Thunk<0x140a422b0, 0x328, 4>));
REIMPL_REPLACE(0x140519a10, (statics::Script_Dispatch_Thunk<0x140a3db10, 0xb8, 2>));
REIMPL_REPLACE(0x140519a60, (statics::Script_Dispatch_Thunk<0x140a42ab0, 0x370, 4>));
REIMPL_REPLACE(0x140519ab0, (statics::Script_Dispatch_Thunk<0x140a43110, 0x3a8, 3>));
REIMPL_REPLACE(0x140519b00, (statics::Script_Dispatch_Thunk<0x140a3da30, 0xa0, 3>));
REIMPL_REPLACE(0x140519b50, (statics::Script_Dispatch_Thunk<0x140a3dd70, 0xc8, 7>));
REIMPL_REPLACE(0x140519ba0, (statics::Script_Dispatch_Thunk<0x140a432b0, 0x3c0, 8>));
REIMPL_REPLACE(0x140519bf0, (statics::Script_Dispatch_Thunk<0x140a3f770, 0x1f8, 2>));
REIMPL_REPLACE(0x140519c40, (statics::Script_Dispatch_Thunk<0x140a3d690, 0x98, 29>));
REIMPL_REPLACE(0x140519c90, (statics::Script_Dispatch_Thunk<0x140a41850, 0x2c0, 36>));
REIMPL_REPLACE(0x140519ce0, (statics::Script_Dispatch_Thunk<0x140a33c30, 0x38, 3>));
REIMPL_REPLACE(0x140519d30, (statics::Script_Dispatch_Thunk<0x140a41df0, 0x2e8, 2>));
REIMPL_REPLACE(0x140519d80, (statics::Script_Dispatch_Thunk<0x140a3faf0, 0x220, 39>));
REIMPL_REPLACE(0x140519dd0, (statics::Script_Dispatch_Thunk<0x140a42050, 0x308, 6>));
REIMPL_REPLACE(0x140519e20, (statics::Script_Dispatch_Thunk<0x140a43170, 0x3b0, 5>));
REIMPL_REPLACE(0x140519e70, (statics::Script_Dispatch_Thunk<0x140a423f0, 0x340, 14>));
REIMPL_REPLACE(0x140519ec0, (statics::Script_Dispatch_Thunk<0x140a3db50, 0xc0, 17>));
REIMPL_REPLACE(0x140519f10, (statics::Script_Dispatch_Thunk<0x140a42970, 0x360, 7>));
REIMPL_REPLACE(0x140519f60, (statics::Script_Dispatch_Thunk<0x140a3ffd0, 0x228, 45>));
REIMPL_REPLACE(0x140519fb0, (statics::Script_Dispatch_Thunk<0x140a40970, 0x248, 6>));
REIMPL_REPLACE(0x14051a000, (statics::Script_Dispatch_Thunk<0x140a33690, 0x18, 11>));
REIMPL_REPLACE(0x14051a050, (statics::Script_Dispatch_Thunk<0x140a3e150, 0xf8, 4>));
REIMPL_REPLACE(0x14051a0a0, (statics::Script_Dispatch_Thunk<0x140a39ab0, 0x58, 7>));
REIMPL_REPLACE(0x14051a0f0, (statics::Script_Dispatch_Thunk<0x140a39b90, 0x60, 6>));
REIMPL_REPLACE(0x14051a140, (statics::Script_Dispatch_Thunk<0x140a3ee70, 0x1b0, 3>));
REIMPL_REPLACE(0x14051a190, (statics::Script_Dispatch_Thunk<0x140a41450, 0x2a0, 3>));
REIMPL_REPLACE(0x14051a1e0, (statics::Script_Dispatch_Thunk<0x140a3a210, 0x78, 5>));
REIMPL_REPLACE(0x14051a230, (statics::Script_Dispatch_Thunk<0x140a41dd0, 0x2e0, 1>));
REIMPL_REPLACE(0x14051ec80, (statics::Destroy_Range<0x14001ec10, 0x28>));
REIMPL_REPLACE(0x14051ecc0, (statics::Destroy_Range_Member<0x8, 0x1404c46c0, 0x28>));
REIMPL_REPLACE(0x14051ed00, (statics::Destroy_Range<0x1404c4770, 0x18>));
REIMPL_REPLACE(0x14051ed40, (statics::Destroy_Range<0x140516c60, 0x30>));
REIMPL_REPLACE(0x14051f3f0, (statics::Allocate<0x28>));
// 140523f50: native ProductionEventClass constructor.
REIMPL_REPLACE(0x140524560, (statics::Construct_With_Field<0x140512c50, 0x140890268, 0x20, 28>));
REIMPL_REPLACE(0x1405247a0, (statics::Set_Three_Ints<0x48>));
REIMPL_REPLACE(0x140524e60, engine::ai::Delete_Galactic_Execution_Path);
REIMPL_REPLACE(0x140524ea0, (statics::Scalar_Deleting_Destructor<0x140690d90, 0xa8>));
REIMPL_REPLACE(0x140525080, (statics::Allocate_Wrapper<0x10, 0x1408904c0>));
REIMPL_REPLACE(0x1405260a0, (statics::Return_String_Literal<0x1408904e8, 16>));
REIMPL_REPLACE(0x1405260e0, (statics::List_First_Or_Null<0x8, 0x40>));
REIMPL_REPLACE(0x140526280, (statics::Load_Own_Chunk_Or_Base<0x40000, 0x14064c350, 0x1405262d0>));
REIMPL_REPLACE(0x1405275f0, engine::calculation::Coordinator_Eligibility);
REIMPL_REPLACE(0x14052afc0, (statics::Construct_With_Field<0x140512c50, 0x1408906f8, 0x20, 54>));
REIMPL_REPLACE(0x14052b0c0, engine::abilities::Construct_Corruption);
REIMPL_REPLACE(0x14052b110, engine::abilities::Delete_Corruption);
REIMPL_REPLACE(0x14052bf20, engine::abilities::Corruption_Property);
REIMPL_REPLACE(0x14052e4b0,engine::story::Delete_Subplot);
REIMPL_REPLACE(0x140530b30, (statics::Scalar_Deleting_Destructor_Clear_Instance<0x140890c50, 0x140b39088, 0x140530aa0, 0xa0>));
REIMPL_REPLACE(0x140530b80, engine::event_log::Delete_Window);
REIMPL_REPLACE(0x140530bd0, engine::story_log::Delete_Window);
REIMPL_REPLACE(0x140530c70, engine::story_log::Delete_Story_Window);
REIMPL_REPLACE(0x140530cc0, engine::event_log::Append);
REIMPL_REPLACE(0x140530d30, (statics::Log_Ring_Append<0x140b39080>));
REIMPL_REPLACE(0x140530da0, engine::story_log::Append);
// 0x140532c30: native retreat_coordinator.cpp.
// 0x140534c10: native retreat_coordinator.cpp.
REIMPL_REPLACE(0x1405370d0, (statics::Self_If_Type<24>));
REIMPL_REPLACE(0x140540600, engine::lua::Delete_Blocking_Status);
namespace {int Modal_140542000(){leaf::Reset_Global_Mode_SC();return 0;}}
REIMPL_REPLACE(0x140542000,Modal_140542000);
REIMPL_REPLACE(0x140542020, engine::lua::End_Cinematic_Mode);
// Native fade callback registration lives in ui/modal_state.cpp.
// Native fade callback registration lives in ui/modal_state.cpp.
// Native letterbox callback registration lives in ui/modal_state.cpp.
// Native letterbox callback registration lives in ui/modal_state.cpp.
REIMPL_REPLACE(0x140543550, engine::lua::Remove_All_Text);
REIMPL_REPLACE(0x140544e70, engine::lua::Stop_All_Speech);
REIMPL_REPLACE(0x140549590, (statics::Set_Byte_Of_Member<0xf0, 0x131, 0>));
REIMPL_REPLACE(0x140550cf0, (statics::Change_Vector_Array<0x34>));
REIMPL_REPLACE(0x140550da0, (statics::Tidy_Vector<0x34>));
REIMPL_REPLACE(0x140559590, (statics::Destroy_Range<0x14040db50, 0x70>));
REIMPL_REPLACE(0x1405595d0, (statics::Allocate<0x70>));
REIMPL_REPLACE(0x140559640, (statics::Deallocate<0x70>));
// Special ability map destruction is owned by ability/map_storage.cpp.
// Special ability effects-vector deleting lifetime is owned by dp_f/special_ability_data_pack.cpp.
REIMPL_REPLACE(0x14055e1c0, (statics::Reset_And_Copy<0x33c, 0x344, 0x348, 0x350>));
REIMPL_REPLACE(0x14055e2f0, (statics::Reset_And_Copy<0xe0, 0xe8, 0xf0, 0xf8>));
REIMPL_REPLACE(0x14055e310, (statics::Reset_And_Copy<0x108, 0x110, 0x118, 0x120>));
REIMPL_REPLACE(0x140560820, (statics::Clear_Hash_Map<0x140560600, 0x14055cf10>));
REIMPL_REPLACE(0x140565930, (engine::abilities::Delete_Unit_Ability));
REIMPL_REPLACE(0x140568c60, (statics::Set_Nested_Pointer<0xf0, 0x160>));
REIMPL_REPLACE(0x1405696a0, behaviors::Delete_Fleet_Locomotor);
REIMPL_REPLACE(0x140569ef0, behaviors::Create_Fleet_Locomotor);
REIMPL_REPLACE(0x140569f50, (statics::Self_If_Type<1>));
REIMPL_REPLACE(0x1405701d0, (statics::Copy_Construct_Exception<0x14089a3f0>));
REIMPL_REPLACE(0x140570260, (statics::Copy_Construct_Exception<0x14089a3d8>));
REIMPL_REPLACE(0x1405702a0, engine::lua::Destroy_Game_Object_Range_Events);
REIMPL_REPLACE(0x1405703f0, (statics::Scalar_Deleting_Destructor_Trivial<0x14089a408, 0x40>));
REIMPL_REPLACE(0x140570420, (statics::Scalar_Deleting_Destructor<0x140570330, 0x78>));
REIMPL_REPLACE(0x140570500, (statics::Scalar_Deleting_Destructor_Releasing<0x28, 0x140249eb0, 0x38>));
REIMPL_REPLACE(0x140570550, (statics::Scalar_Deleting_Destructor_Trivial<0x14089a408, 0x8>));
REIMPL_REPLACE(0x1405761a0, engine::lua::New_Game_Object_Wrapper);
REIMPL_REPLACE(0x1405761e0, (statics::Allocate_Construct_With_Field<0x60, 0x1406ad850, 0x20>));
REIMPL_REPLACE(0x14057ba30, engine::lua::Game_Object_Wrapper_Equals);
REIMPL_REPLACE(0x1405812c0, engine::lua::Destroy_Game_Object_Wrapper_Cache);
REIMPL_REPLACE(0x1405822b0, engine::lua::Destroy_Game_Object_Range_Event_Range);
REIMPL_REPLACE(0x140586060, (statics::Tidy_Hash_Map<0x140586120>));
REIMPL_REPLACE(0x1405860c0, (statics::Tidy_Hash_Map<0x1405861a0>));
REIMPL_REPLACE(0x140586120, (statics::Destroy_List_Releasing<0x18, 0x28>));
REIMPL_REPLACE(0x1405861a0, (statics::Destroy_List<0x140586210, 0x38>));
REIMPL_REPLACE(0x1405885a0, (statics::Return_Short_String_Literal<0x1408a26d0, 15>));
REIMPL_REPLACE(0x1405885f0, (statics::Return_String_Literal<0x1408a2558, 19>));
REIMPL_REPLACE(0x140588630, (statics::Return_String_Literal<0x1408a24f8, 19>));
REIMPL_REPLACE(0x140588670, (statics::Return_Short_String_Literal<0x1408a25f8, 12>));
REIMPL_REPLACE(0x1405886c0, (statics::Return_Short_String_Literal<0x1408a2640, 12>));
REIMPL_REPLACE(0x140588710, (statics::Return_Short_String_Literal<0x1408a2690, 13>));
REIMPL_REPLACE(0x140588c30, (statics::Load_Own_Chunk_Or_Base<0x50000, 0x14064c350, 0x140588c80>));
REIMPL_REPLACE(0x14058b640, (statics::Release_Range_Strided<0x8, 0x18>));
REIMPL_REPLACE(0x14058b680, (statics::Destroy_Range<0x140586210, 0x28>));
REIMPL_REPLACE(0x140592e50, engine::abilities::Stealth_Property);
REIMPL_REPLACE(0x140596b20, (statics::Tidy_Vector<0x28>));
REIMPL_REPLACE(0x14059fd00, (statics::Scalar_Deleting_Destructor<0x14059fb60, 0x188>));
REIMPL_REPLACE(0x1405a8c40, (statics::Construct_Hash_Map<0x18>));
REIMPL_REPLACE(0x1405aea90, (statics::Construct_With_Two_Fields<0x140512c50, 0x1408a39d0, 0x48, 0xffffffff, 0x20, 0x1f>));
REIMPL_REPLACE(0x1405aef30, (statics::Construct_With_Field<0x140512c50, 0x1408a3a40, 0x20, 32>));
// Native Black Market item deletion lives in resources/black_market_items.cpp.
REIMPL_REPLACE(0x1405b1040,engine::abilities::Tactical_Bribe_Property);
REIMPL_REPLACE(0x1405b1370, engine::abilities::Delete_Remove_Corruption);
REIMPL_REPLACE(0x1405b17c0, (statics::Script_Wrapper<0x140b38c10, 0x140519880>));
REIMPL_REPLACE(0x1405b2170, engine::abilities::Galactic_Sabotage_Property);
REIMPL_REPLACE(0x1405c29e0, engine::graphics::Allocate_Trade_Line_Copy);
REIMPL_REPLACE(0x1405c3bb0, (statics::Forward_To_Field<0x78, 0x1405c30f0>));
REIMPL_REPLACE(0x1405cf3b0, engine::modes::Construct_Space_Movement_Coordinator);
REIMPL_REPLACE(0x1405cf3e0, engine::modes::Delete_Space_Movement_Coordinator);
REIMPL_REPLACE(0x1405d9010, engine::text::Delete_Text_Crawl);
REIMPL_REPLACE(0x1405d9050, (statics::Forward_To_Field<0x98, 0x14025c080>));
REIMPL_REPLACE(0x1405dabf0, (statics::Forward_To_Field<0x98, 0x14025c490>));
REIMPL_REPLACE(0x1405dc470, (statics::Forward_To_Field<0xa0, 0x1405dac10>));
REIMPL_REPLACE(0x1405e5c30, engine::ai::Construct_Proposal_Registry);
REIMPL_REPLACE(0x1405e5cc0, engine::ai::Destroy_Proposal_Registry_Base);
REIMPL_REPLACE(0x1405e5d30, engine::ai::Delete_Proposal_Registry_Base);
REIMPL_REPLACE(0x1405e5d70, engine::ai::Delete_Proposal_Registry);
REIMPL_REPLACE(0x1405e6690, engine::ai::Construct_Goal_Registry);
REIMPL_REPLACE(0x1405e6720, engine::ai::Destroy_Goal_Registry_Base);
REIMPL_REPLACE(0x1405e6790, engine::ai::Delete_Goal_Registry_Base);
REIMPL_REPLACE(0x1405e67d0, engine::ai::Delete_Goal_Registry);
REIMPL_REPLACE(0x1405e6860, engine::ai::Release_Goal_Record);
REIMPL_REPLACE(0x1405e77e0, engine::ai::Construct_Evaluator_Registry);
REIMPL_REPLACE(0x1405e7870, engine::ai::Destroy_Evaluator_Registry_Base);
REIMPL_REPLACE(0x1405e78e0, engine::ai::Delete_Evaluator_Registry_Base);
REIMPL_REPLACE(0x1405e7920, engine::ai::Delete_Evaluator_Registry);
REIMPL_REPLACE(0x1405ea8f0, (statics::Flag_Unless_Both_Set<0xe7>));
REIMPL_REPLACE(0x1405eaa80, (statics::Script_Wrapper<0x140b38c10, 0x140519330>));
REIMPL_REPLACE(0x1405f1920, (statics::Destroy_List<0x14007b260, 0x58, 0x18>));
REIMPL_REPLACE(0x1405f5040, (statics::Allocate_Wrapper<0x10, 0x1408a89a8>));
REIMPL_REPLACE(0x1405f61a0, (statics::Scalar_Deleting_Destructor<0x1405f5eb0, 0x68>));
REIMPL_REPLACE(0x1405f6e20, engine::ai::New_Plan_Behavior_Diagnostic);
REIMPL_REPLACE(0x1405f96c0, (statics::Scalar_Deleting_Destructor_VTable_Member_Base<0x1408a8f08, 0x10, 0x140330090, 0x1408736f8, 0x28>));
REIMPL_REPLACE(0x1405fc1d0, (statics::Allocate_Construct_With_Field<0x120, 0x1405f8760, 0x20>));
REIMPL_REPLACE(0x1405fc440, (statics::For_Each_Element_0x78<0x140576f80>));
REIMPL_REPLACE(0x1405fd3e0, (statics::For_Each_Element_0x78<0x14057c880>));
REIMPL_REPLACE(0x1405fff40, (statics::For_Each_Element_0x78<0x14057ff10>));
REIMPL_REPLACE(0x1405fffd0, (statics::For_Each_Element_0x78<0x140580750>));
REIMPL_REPLACE(0x140602020, (engine::lua::New_Player_Wrapper));
REIMPL_REPLACE(0x1406049d0, (engine::lua::Destroy_Player_Wrapper_Cache));
REIMPL_REPLACE(0x140605170, engine::lua::Delete_Type_Wrapper);
REIMPL_REPLACE(0x1406052e0, engine::lua::New_Type_Wrapper);
REIMPL_REPLACE(0x1406060b0, engine::lua::Type_Wrapper_Equals);
REIMPL_REPLACE(0x140606690, (engine::lua::Destroy_Type_Wrapper_Cache));
REIMPL_REPLACE(0x1406066f0, (statics::Destroy_String_Member<0x30>));
REIMPL_REPLACE(0x140607130, (statics::Destroy_String_And_Member<0x20, 0x14025d470>));
REIMPL_REPLACE(0x14060c560, (statics::Field_Of_Record_With_Id<0x20>));
REIMPL_REPLACE(0x14060c5b0, (statics::Field_Of_Record_With_Id<0x78>));
REIMPL_REPLACE(0x14060c8b0, (statics::Field_Of_Record_With_Id<0x10>));
REIMPL_REPLACE(0x14060c900, (statics::Field_Of_Record_With_Id<0x80>));
REIMPL_REPLACE(0x14060e6e0, engine::lua::Target_Wrapper_Equals);
REIMPL_REPLACE(0x14060ea30, engine::lua::Destroy_Target_Wrapper_Cache);
REIMPL_REPLACE(0x14060eb60, engine::lua::Delete_Position_Value);
REIMPL_REPLACE(0x140610ce0, engine::ai::Delete_Budget_Goal);
REIMPL_REPLACE(0x140612900, (statics::Allocate_Wrapper<0x10, 0x1408ac3d8>));
REIMPL_REPLACE(0x140612940, engine::ai::New_Budget_Category_Diagnostic);
REIMPL_REPLACE(0x140612980, engine::ai::New_Budget_Goal_Diagnostic);
REIMPL_REPLACE(0x140612fb0, (statics::Return_Short_String_Literal<0x1408a8bbc, 6>));
REIMPL_REPLACE(0x140616710, (statics::Script_Wrapper<0x140b38c10, 0x1405193d0>));
REIMPL_REPLACE(0x140618760, engine::abilities::Delete_Slicer);
REIMPL_REPLACE(0x140619130, (statics::Script_Wrapper<0x140b38c10, 0x140519b50>));
REIMPL_REPLACE(0x140619ea0, (statics::Destroy_Range<0x1404bdf30, 0x10>));
REIMPL_REPLACE(0x14061ab30,engine::abilities::Black_Market_Property);
REIMPL_REPLACE(0x14061b480,engine::abilities::Construct_Hack_Super_Weapon);
REIMPL_REPLACE(0x14061b4d0,engine::abilities::Delete_Hack_Super_Weapon);
REIMPL_REPLACE(0x14061df40, (statics::Record_Kind_Is<0x19>));
REIMPL_REPLACE(0x14061df60, (statics::Record_Kind_Is<0x18>));
REIMPL_REPLACE(0x14061dfd0, (statics::Record_Kind_Is<0x1a>));
REIMPL_REPLACE(0x140622310, (statics::Allocate_Construct_Three_Bases<0x40, 0x14042b9f0, 0x1408adda0, 0x1408ae0b8, 0x1408ae0e0>));
REIMPL_REPLACE(0x140622870, (statics::Allocate_Construct_Three_Bases<0x40, 0x14042b9f0, 0x1408ae250, 0x1408ae570, 0x1408ae598>));
// Native SimpleSpace locomotor owner: game/behaviors/locomotor_runtime.cpp.
REIMPL_REPLACE(0x14062ed50, (statics::Self_If_Type<9>));
// Native Targeting lifetime registration: behaviors/targeting_runtime.cpp.
// Native Targeting lifetime registration: behaviors/targeting_runtime.cpp.
REIMPL_REPLACE(0x140635d50, (statics::Scalar_Deleting_Destructor_Three_VTables<0x1408b11f0, 0x1408b12f8, 0x1408b1320, 0x1404c3310, 0x40>));
REIMPL_REPLACE(0x140635ec0, (statics::Self_If_Type<86>));
REIMPL_REPLACE(0x140635ed0, (statics::Self_If_Type<79>));
REIMPL_REPLACE(0x140636160, (statics::Self_If_Type<80>));
REIMPL_REPLACE(0x140638570, (statics::Forward_To_Member_Or_False<0x28, 0x14038e480>));
REIMPL_REPLACE(0x140638750, (statics::Nested_Field<0x298, 0x650>));
REIMPL_REPLACE(0x140638950, (statics::Self_If_Type<19>));
REIMPL_REPLACE(0x14063b8b0, (statics::Allocate_Construct_Three_Bases<0x40, 0x14042b9f0, 0x1408b2738, 0x1408b2a48, 0x1408b2a70>));
REIMPL_REPLACE(0x140640490, (statics::Allocate_Construct_Three_Bases<0x40, 0x14042b9f0, 0x1408b2e80, 0x1408b3190, 0x1408b31b8>));
REIMPL_REPLACE(0x140645320, (statics::Allocate_Construct_Three_Bases<0x40, 0x14042b9f0, 0x1408b3568, 0x1408b3880, 0x1408b38a8>));
REIMPL_REPLACE(0x140647c30, (statics::Scalar_Deleting_Destructor_Trivial<0x1408b3b78, 0x30>));
REIMPL_REPLACE(0x140647c60, (statics::Scalar_Deleting_Destructor_Draining_List<0x1408b3c00, 0x14020ac80, 0x14020a960, 0x48>));
REIMPL_REPLACE(0x14064c2a0, engine::ai::Delete_Serviced_System);
REIMPL_REPLACE(0x14064c540, (statics::Erase_Tree<0x1403ef220, 0x28, 0x80>));
// Native evaluator lifetime registration: game/ai/perceptual_wrappers.cpp.
// Native evaluator owner: ai/perceptual_wrappers.cpp.
// Native evaluator lifetime registration: game/ai/perceptual_wrappers.cpp.
REIMPL_REPLACE(0x14064d350, (statics::Dump_Perception_Bindings<0x14064cc50>));
// Native evaluator owner: ai/perceptual_wrappers.cpp.
REIMPL_REPLACE(0x14064dc30, (statics::Return_Member_Copy<0x8, 0x14001e680>));
// Native evaluator lifetime registration: game/ai/perceptual_wrappers.cpp.
// Native evaluator owner: ai/perceptual_wrappers.cpp.
// Native evaluator owner: ai/perceptual_wrappers.cpp.
REIMPL_REPLACE(0x14064fae0, (statics::Dump_Perception_Bindings<0x14064f560>));
// Native evaluator owner: ai/perceptual_wrappers.cpp.
// Native evaluator owner: ai/perceptual_wrappers.cpp.
// Native evaluator owner: ai/perceptual_wrappers.cpp.
REIMPL_REPLACE(0x140650f70, (statics::Dump_Perception_Bindings<0x1406509f0>));
// Native evaluator owner: ai/perceptual_wrappers.cpp.
// Native script evaluator lifetime/getter: ai/perceptual_wrappers.cpp.
REIMPL_REPLACE(0x1406533e0, (statics::Destroy_Vector<0x14050c680, 0x18>));

// 653660: native perception entry deleting table in modes/perception_grid_entry.cpp.
REIMPL_REPLACE(0x140659eb0, (statics::Scalar_Deleting_Destructor_With_Two_Bases<0x1408b45b8, 0x18, 0x1408b4620, 0x140659d80, 0xb0>));
REIMPL_REPLACE(0x140659f80, (statics::Scalar_Deleting_Destructor<0x140659d80, 0xb0>));
REIMPL_REPLACE(0x14065a5b0, (statics::Dump_Perception_Bindings<0x14065a030>));
REIMPL_REPLACE(0x14065a730, (statics::Allocate_Owned_String_Holder<0x1408b46d8>));
REIMPL_REPLACE(0x1406625c0, engine::ai::Destroy_Travel_Weights);
REIMPL_REPLACE(0x140665f80, (statics::Scalar_Deleting_Destructor_With_Map<0x1408b48d0, 0x1408b4920, 0x14064c540, 0x80, 0x14064c9a0, 0xb0>));
REIMPL_REPLACE(0x140666600, (statics::Dump_Perception_Bindings<0x140666080>));
REIMPL_REPLACE(0x140666780, (statics::Allocate_Owned_String_Holder<0x1408b4938>));
REIMPL_REPLACE(0x140667f70, (statics::Forward_With_Two_Perception_Tokens<0x14066a730, 0x140a43d2c, 0x140a43d4c>));
REIMPL_REPLACE(0x140667f90, (statics::Forward_With_Two_Perception_Tokens<0x14066a730, 0x140a43d2c, 0x140a43d50>));
REIMPL_REPLACE(0x140669f40, (statics::Forward_With_Two_Perception_Tokens<0x140669f60, 0x140a43c90, 0x140a43cac>));
REIMPL_REPLACE(0x14066a3c0, (statics::Forward_With_Two_Perception_Tokens<0x140669f60, 0x140a43c8c, 0x140a43cb0>));
REIMPL_REPLACE(0x14066a3e0, (statics::Forward_With_Two_Perception_Tokens<0x14066a730, 0x140a43d30, 0x140a43d4c>));
REIMPL_REPLACE(0x14066a400, (statics::Forward_With_Two_Perception_Tokens<0x14066a730, 0x140a43d30, 0x140a43d50>));
REIMPL_REPLACE(0x14066d9f0, (statics::Scalar_Deleting_Destructor_With_Map<0x1408b49d8, 0x1408b4a28, 0x14064c540, 0x80, 0x14064c9a0, 0xb0>));
REIMPL_REPLACE(0x14066e000, (statics::Dump_Perception_Bindings<0x14066da80>));
REIMPL_REPLACE(0x14066e180, (statics::Allocate_Owned_String_Holder<0x1408b4a40>));
REIMPL_REPLACE(0x14066fc90, foundation::Formation_Member_At);
REIMPL_REPLACE(0x140673a40, (statics::Construct_Hash_Map<0x58>));
REIMPL_REPLACE(0x140673ca0, (statics::Destroy_Hash_Map_Trivial<0x58>));
REIMPL_REPLACE(0x1406740d0, (statics::Scalar_Deleting_Destructor<0x140673e20, 0x198>));
REIMPL_REPLACE(0x14067ea00, (statics::Allocate_Owner_Node<0x1408b5138, 0x10>));
REIMPL_REPLACE(0x140680ca0, (statics::Return_String_Literal<0x1408b52c0, 16>));
REIMPL_REPLACE(0x140680ec0, (statics::Field_Is_One_Of_Two<0x78, 0x8>));
REIMPL_REPLACE(0x140683ea0, (statics::Allocate_Owner_Node<0x1408b5390, 0x10>));
REIMPL_REPLACE(0x140684610, (statics::Return_String_Literal<0x1408b5420, 17>));
REIMPL_REPLACE(0x1406849f0, (statics::Field_Is_One_Of_Two<0x78, 0x5>));
REIMPL_REPLACE(0x140686ae0, (statics::Allocate_Owner_Node<0x1408b54f8, 0x10>));
REIMPL_REPLACE(0x140686fd0, (statics::Return_String_Literal<0x1408b5548, 18>));
REIMPL_REPLACE(0x1406873f0, (statics::Field_Is_One_Of_Two<0x78, 0x2>));
REIMPL_REPLACE(0x140687d70, (statics::Allocate_Owner_Node<0x1408b5610, 0x10>));
REIMPL_REPLACE(0x140687e30, (statics::Return_Short_String_Literal<0x14087d080, 7>));
REIMPL_REPLACE(0x140689500, (statics::Reorder_Thunk<0x140688150>));
REIMPL_REPLACE(0x140689670, (statics::Construct_With_Field<0x140512c50, 0x1408b5670, 0x20, 4>));
REIMPL_REPLACE(0x1406899c0, (statics::Construct_With_Field<0x140512c50, 0x1408b5760, 0x20, 26>));
REIMPL_REPLACE(0x140689ad0, (statics::Construct_With_Two_Fields<0x140512c50, 0x1408b57d8, 0x48, 0xffffffff, 0x20, 0x23>));
REIMPL_REPLACE(0x14068a020, engine::abilities::New_Absorb_Blaster);
REIMPL_REPLACE(0x14068a050, (engine::abilities::New_Arc_Sweep));
REIMPL_REPLACE(0x14068a080,engine::modes::New_Attack_Action);
REIMPL_REPLACE(0x14068a0b0, (statics::Allocate_And_Construct<0x180, 0x1406ef7b0>));
REIMPL_REPLACE(0x14068a0e0, engine::abilities::New_Base_Power);
REIMPL_REPLACE(0x14068a110, engine::abilities::New_Battlefield_Modifier);
REIMPL_REPLACE(0x14068a140, (engine::abilities::New_Berserker));
REIMPL_REPLACE(0x14068a170,engine::abilities::New_Black_Market);
REIMPL_REPLACE(0x14068a1a0, engine::abilities::New_Blast);
REIMPL_REPLACE(0x14068a1d0, engine::abilities::New_Bounty_On_Faction);
REIMPL_REPLACE(0x14068a200, engine::abilities::New_Buzz_Droids);
REIMPL_REPLACE(0x14068a230, (engine::abilities::New_Cable_Attack));
REIMPL_REPLACE(0x14068a260, (statics::Allocate_And_Construct<0x178, 0x1406f3f20>));
REIMPL_REPLACE(0x14068a290, (engine::abilities::New_Cluster_Bomb));
REIMPL_REPLACE(0x14068a2c0, engine::abilities::New_Combat_Bonus);
REIMPL_REPLACE(0x14068a2f0, engine::abilities::New_Concentrate_Fire);
REIMPL_REPLACE(0x14068a320, (statics::Allocate_And_Construct<0x180, 0x1406f6080>));
REIMPL_REPLACE(0x14068a350,engine::abilities::New_Corrupt_Systems);
REIMPL_REPLACE(0x14068a380, engine::abilities::New_Corruption);
REIMPL_REPLACE(0x14068a3b0, (statics::Allocate_And_Construct<0x1b8, 0x1406f6500>));
REIMPL_REPLACE(0x14068a3e0, (statics::Allocate_And_Construct<0x188, 0x1406f6ab0>));
REIMPL_REPLACE(0x14068a410, (engine::abilities::New_Drain_Life));
REIMPL_REPLACE(0x14068a440, engine::abilities::New_Earthquake);
REIMPL_REPLACE(0x14068a470, (engine::abilities::New_Eat_Attack));
REIMPL_REPLACE(0x14068a4a0, (statics::Allocate_And_Construct<0x178, 0x1406f8b80>));
REIMPL_REPLACE(0x14068a4d0, (engine::abilities::New_Enable_Ability));
REIMPL_REPLACE(0x14068a500, engine::abilities::New_Enable_Radar);
REIMPL_REPLACE(0x14068a530, engine::abilities::New_Energy_Weapon);
REIMPL_REPLACE(0x14068a560, engine::abilities::New_Enhance_Defense);
REIMPL_REPLACE(0x14068a590, engine::abilities::New_Find_Weakness);
REIMPL_REPLACE(0x14068a5c0, (engine::abilities::New_Force_Cloak));
REIMPL_REPLACE(0x14068a5f0, engine::abilities::New_Force_Confuse);
REIMPL_REPLACE(0x14068a620, (engine::abilities::New_Force_Healing));
REIMPL_REPLACE(0x14068a650, engine::abilities::New_Lightning);
REIMPL_REPLACE(0x14068a680, (engine::abilities::New_Force_Sight));
REIMPL_REPLACE(0x14068a6b0, engine::abilities::New_Telekinesis);
REIMPL_REPLACE(0x14068a6e0, engine::abilities::New_Force_Whirlwind);
REIMPL_REPLACE(0x14068a710, engine::abilities::New_Galactic_Sabotage);
REIMPL_REPLACE(0x14068a740, (engine::abilities::New_Galactic_Stealth));
REIMPL_REPLACE(0x14068a770, (engine::abilities::New_Galaxy_Upgrade));
REIMPL_REPLACE(0x14068a7a0, engine::abilities::New_Garrison_Upgrade);
REIMPL_REPLACE(0x14068a7d0, (engine::abilities::New_Generic_Attack));
REIMPL_REPLACE(0x14068a800, (engine::abilities::New_Grenade_Attack));
REIMPL_REPLACE(0x14068a830, engine::abilities::New_Hack);
REIMPL_REPLACE(0x14068a860,engine::abilities::New_Hack_Super_Weapon);
REIMPL_REPLACE(0x14068a890, (statics::Allocate_And_Construct<0x188, 0x1407021f0>));
REIMPL_REPLACE(0x14068a8c0, engine::abilities::New_Hero_Protection);
REIMPL_REPLACE(0x14068a8f0, (engine::abilities::New_Income_Stream));
REIMPL_REPLACE(0x14068a920, engine::abilities::New_Income_Mod);
REIMPL_REPLACE(0x14068a950,engine::abilities::New_Infection);
REIMPL_REPLACE(0x14068a980, engine::abilities::New_Ion_Cannon);
REIMPL_REPLACE(0x14068a9b0, (engine::abilities::New_Laser_Defense));
REIMPL_REPLACE(0x14068a9e0, engine::abilities::New_Leech_Shields);
REIMPL_REPLACE(0x14068aa10, engine::abilities::New_Lucky_Shot);
REIMPL_REPLACE(0x14068aa40, engine::abilities::New_Maximum_Firepower);
REIMPL_REPLACE(0x14068aa70,engine::modes::New_Move_Action);
REIMPL_REPLACE(0x14068aaa0, engine::abilities::New_Neutralize);
REIMPL_REPLACE(0x14068aad0, engine::abilities::New_Permanent_Weapon_Swap);
REIMPL_REPLACE(0x14068ab00, engine::abilities::New_Personal_Flame);
REIMPL_REPLACE(0x14068ab30, (engine::abilities::New_Planet_Destruction));
REIMPL_REPLACE(0x14068ab60, engine::abilities::New_Planet_Bonus);
REIMPL_REPLACE(0x14068ab90, engine::abilities::New_Planet_Gambling);
REIMPL_REPLACE(0x14068abc0, (statics::Allocate_And_Construct<0x180, 0x1407089d0>));
REIMPL_REPLACE(0x14068abf0, engine::abilities::New_Control_Protection);
REIMPL_REPLACE(0x14068ac20, engine::abilities::New_Transition_Bonus);
REIMPL_REPLACE(0x14068ac50, (engine::abilities::New_Proximity_Mines));
REIMPL_REPLACE(0x14068ac80,engine::abilities::New_Radioactive_Contaminate);
REIMPL_REPLACE(0x14068acb0, (engine::abilities::New_Redirect_Blaster));
REIMPL_REPLACE(0x14068ace0, engine::abilities::New_Reduce_Price);
REIMPL_REPLACE(0x14068ad10, (engine::abilities::New_Reduce_Time));
REIMPL_REPLACE(0x14068ad40, (engine::abilities::New_Tech_Price));
REIMPL_REPLACE(0x14068ad70, engine::abilities::New_Remote_Bomb);
REIMPL_REPLACE(0x14068ada0, engine::abilities::New_Remove_Corruption);
REIMPL_REPLACE(0x14068add0, engine::abilities::New_Repair);
REIMPL_REPLACE(0x14068ae00, engine::abilities::New_Retreat_Prevention);
REIMPL_REPLACE(0x14068ae30, (statics::Allocate_And_Construct<0x180, 0x14070d580>));
REIMPL_REPLACE(0x14068ae60, (engine::abilities::New_Saber_Throw));
REIMPL_REPLACE(0x14068ae90, (statics::Allocate_And_Construct<0x188, 0x14070dbb0>));
REIMPL_REPLACE(0x14068aec0, (engine::abilities::New_Sensor_Jamming));
REIMPL_REPLACE(0x14068aef0, (engine::abilities::New_Shield_Flare));
REIMPL_REPLACE(0x14068af20, engine::abilities::New_Siphon_Credits);
REIMPL_REPLACE(0x14068af50, engine::abilities::New_Slicer);
REIMPL_REPLACE(0x14068af80, engine::abilities::New_Spawn);
REIMPL_REPLACE(0x14068afb0,engine::modes::New_Special_Action);
REIMPL_REPLACE(0x14068afe0, (engine::abilities::New_Unit_Ability));
REIMPL_REPLACE(0x14068b010, (engine::abilities::New_Starbase_Upgrade));
REIMPL_REPLACE(0x14068b040, (engine::abilities::New_Stealth));
REIMPL_REPLACE(0x14068b070, engine::abilities::New_Stun);
REIMPL_REPLACE(0x14068b0a0, engine::abilities::New_Summon);
REIMPL_REPLACE(0x14068b0d0, (engine::abilities::New_Super_Laser));
REIMPL_REPLACE(0x14068b100, engine::abilities::New_System_Spy);
REIMPL_REPLACE(0x14068b130,engine::abilities::New_Tactical_Bribe);
REIMPL_REPLACE(0x14068b160, (engine::abilities::New_Tractor_Beam));
REIMPL_REPLACE(0x14068b190, engine::abilities::New_Vehicle_Thief);
REIMPL_REPLACE(0x14068b1c0, (engine::abilities::New_Weatherproof));
REIMPL_REPLACE(0x14068d670, (statics::Tidy_Vector_Member_Destroying<0x10, 0x1404c4770, 0x28>));
REIMPL_REPLACE(0x14068d760, engine::lua::Delete_Weighted_Type_List);
REIMPL_REPLACE(0x14068db60, (statics::Record28_Field<0x8>));
REIMPL_REPLACE(0x14068db80, (statics::Record28_Field<0x20>));
REIMPL_REPLACE(0x14068dbb0, (statics::Record28_Field<0x18>));
REIMPL_REPLACE(0x14068dca0, (statics::Vector_Size_Divided<0x28, 0x28>));
REIMPL_REPLACE(0x14068e7d0, (statics::Destroy_Range_Member<0x10, 0x1404c4770, 0x28>));
REIMPL_REPLACE(0x14068ec80, engine::ai::Delete_Free_Store);
REIMPL_REPLACE(0x140691930, (statics::Forward_Float_To_Record<0x1406110b0>));
REIMPL_REPLACE(0x140691950, (statics::Forward_Float_To_Record<0x1406110e0>));
REIMPL_REPLACE(0x140692840, (statics::Float_From_Record<0x1406136f0>));
REIMPL_REPLACE(0x1406928c0, (statics::Float_From_Record<0x140612f90>));
REIMPL_REPLACE(0x140692ca0, (statics::Float_From_Record<0x140613690>));
REIMPL_REPLACE(0x140692cf0, (statics::Float_From_Record<0x140613790>));
REIMPL_REPLACE(0x140693170, (statics::Forward_Float_To_Record<0x140614310>));
REIMPL_REPLACE(0x1406931e0, (statics::Forward_Float_To_Record<0x140614840>));
REIMPL_REPLACE(0x1406939c0, (statics::Forward_Float_To_Record<0x140615700>));
REIMPL_REPLACE(0x140695440, (statics::Clear_Tree<0x1401b9a80, 0x20>));
namespace {void* Construct_Forever_Status(void* self){return engine::lua::Construct_Blocking_Status(self,true);}}
REIMPL_REPLACE(0x140698f00, Construct_Forever_Status);
REIMPL_REPLACE(0x1406999f0, (statics::Scalar_Deleting_Destructor_Releasing<0x28, 0x140249eb0, 0x58>));
REIMPL_REPLACE(0x14069a630, (statics::Scalar_Deleting_Destructor_Releasing<0x28, 0x140249eb0, 0x40>));
REIMPL_REPLACE(0x1406a6920, audio::Clear_Primary_Music_Playback);
REIMPL_REPLACE(0x1406aa1e0, engine::lua::Cancel_Fast_Forward);
REIMPL_REPLACE(0x1406ab1e0, (statics::Return_Member_Copy<0x30, 0x14040d040>));
REIMPL_REPLACE(0x1406b0e50, (statics::Forward_To_Field<0x18, 0x1406b0e60>));
REIMPL_REPLACE(0x1406b65e0, engine::text::Delete_Crawl_Data);
REIMPL_REPLACE(0x1406b7430, engine::ai::Destroy_Proposal_Set_Base);
REIMPL_REPLACE(0x1406b74a0, engine::ai::Delete_Proposal_Set_Base);
REIMPL_REPLACE(0x1406b74e0, engine::ai::Delete_Proposal_Set);
REIMPL_REPLACE(0x1406b7570, engine::ai::Release_Proposal_Pair);
REIMPL_REPLACE(0x1406b8630, (statics::Scaled_Global_Field<0x40>));
REIMPL_REPLACE(0x1406b87b0, (statics::Scaled_Global_Field<0x48>));
REIMPL_REPLACE(0x1406b8950, (statics::Scaled_Global_Field<0x44>));
REIMPL_REPLACE(0x1406b9350, (statics::Load_Own_Chunk_Or_Base<0x20000, 0x1404df230, 0x1406b93a0>));
REIMPL_REPLACE(0x1406ba6e0, (statics::Load_Own_Chunk_Or_Base<0x20000, 0x1404df230, 0x1406ba730>));
REIMPL_REPLACE(0x1406bae10, (statics::Allocate_Wrapper<0x10, 0x1408be578>));
REIMPL_REPLACE(0x1406bb150, (statics::Return_Short_String_Literal<0x1408be5a0, 15>));
REIMPL_REPLACE(0x1406bbe40, (statics::Allocate_Wrapper<0x10, 0x1408be5f8>));
REIMPL_REPLACE(0x1406bbe80, (statics::Return_Short_String_Literal<0x1408be638, 15>));
REIMPL_REPLACE(0x1406bc090, (statics::Load_Own_Chunk_Or_Base<0x60000, 0x14064c350, 0x1406bc0e0>));
REIMPL_REPLACE(0x1406bcbf0, (statics::Scalar_Deleting_Destructor_Releasing<0x28, 0x140249eb0, 0x48>));
REIMPL_REPLACE(0x1406bcc40, engine::lua::Delete_Budget_Wrapper);
REIMPL_REPLACE(0x1406beb90, foundation::Destroy_Reference_Record_Vector80);
REIMPL_REPLACE(0x1406c6080, (statics::Destroy_Range<0x1406bf0d0, 0xb8>));
REIMPL_REPLACE(0x1406c60c0, foundation::Destroy_Reference_Record_Range80);
REIMPL_REPLACE(0x1406c6330, (statics::Allocate<0xb8>));
REIMPL_REPLACE(0x1406c63a0, (statics::Deallocate<0xb8>));
REIMPL_REPLACE(0x1406c7b30, (statics::Scalar_Deleting_Destructor_Trivial<0x1408736f8, 0x18>));
REIMPL_REPLACE(0x1406c9da0, (statics::Return_Short_String_Literal<0x1408bf6a8, 11>));
REIMPL_REPLACE(0x1406ca0c0, (statics::Return_Short_String_Literal<0x1408bf638, 12>));
REIMPL_REPLACE(0x1406ca450, (statics::Load_Own_Chunk_Or_Base<0x20000, 0x14064c350, 0x1406ca4a0>));
REIMPL_REPLACE(0x1406cb860,engine::simulation::Delete_Base_Combatant);
REIMPL_REPLACE(0x1406cbad0,engine::simulation::Delete_Squadron_Combatant);
REIMPL_REPLACE(0x1406cbf70,engine::simulation::Delete_Company_Combatant);
REIMPL_REPLACE(0x1406cc8a0,engine::abilities::Infection_Property);
REIMPL_REPLACE(0x1406cd180, (statics::Forward_To_Member_Or_Value<0x120, 0x140570670, 0>));
REIMPL_REPLACE(0x1406cd360, (statics::Create_With_Id<0x128, 0x1406cce20, 0x815>));
REIMPL_REPLACE(0x1406cd3c0, (statics::Allocate_Construct_With_Field<0x128, 0x1406cce20, 0x20>));
REIMPL_REPLACE(0x1406cd400, (statics::Allocate_Construct_With_Field<0x60, 0x14072bf90, 0x20>));
REIMPL_REPLACE(0x1406d1ef0, (statics::Scalar_Deleting_Destructor_With_Map<0x1408c0a90, 0x1408c0ae0, 0x14064c540, 0x80, 0x14064c9a0, 0xb0>));
REIMPL_REPLACE(0x1406d25c0, (statics::Dump_Perception_Bindings<0x1406d2040>));
REIMPL_REPLACE(0x1406d2740, (statics::Allocate_Owned_String_Holder<0x1408c0af8>));
// Native whole-owner TacticalObject deletion: game/ai/perceptual_wrappers.cpp.
REIMPL_REPLACE(0x1406d3360, (statics::Create_Three_VTables_Initialized<0x140734730, 0x1408c0b30, 0x1408c0b90, 0x1408c0ba8>));
// Native whole-owner player deletion: game/ai/perceptual_wrappers.cpp.
REIMPL_REPLACE(0x1406d3700, (statics::Scalar_Deleting_Destructor_With_Map<0x1408c0dc8, 0x1408c0e18, 0x14064c540, 0x80, 0x14064c9a0, 0xb0>));
REIMPL_REPLACE(0x1406d3d10, (statics::Dump_Perception_Bindings<0x1406d3790>));
REIMPL_REPLACE(0x1406d3e90, (statics::Allocate_Owned_String_Holder<0x1408c0e30>));
REIMPL_REPLACE(0x1406d4dc0, (statics::Scalar_Deleting_Destructor_With_Map<0x1408c0fa8, 0x1408c0ff8, 0x14064c540, 0x80, 0x14064c9a0, 0xb0>));
REIMPL_REPLACE(0x1406d53d0, (statics::Dump_Perception_Bindings<0x1406d4e50>));
REIMPL_REPLACE(0x1406d5550, (statics::Allocate_Owned_String_Holder<0x1408c1010>));
REIMPL_REPLACE(0x1406d6870, (statics::Scalar_Deleting_Destructor_With_Map<0x1408c10e8, 0x1408c1138, 0x14064c540, 0x80, 0x14064c9a0, 0xb0>));
REIMPL_REPLACE(0x1406d6e80, (statics::Dump_Perception_Bindings<0x1406d6900>));
REIMPL_REPLACE(0x1406d7000, (statics::Allocate_Owned_String_Holder<0x1408c1150>));
REIMPL_REPLACE(0x1406d7dc0, (statics::Create_Three_VTables_Initialized<0x140734730, 0x1408c1188, 0x1408c11e8, 0x1408c1200>));
REIMPL_REPLACE(0x1406d8590, (statics::Scalar_Deleting_Destructor_With_Two_Bases<0x1408c1588, 0x18, 0x1408c15f0, 0x1406d84e0, 0xb0>));
REIMPL_REPLACE(0x1406d8660, (statics::Scalar_Deleting_Destructor<0x1406d84e0, 0xb0>));
REIMPL_REPLACE(0x1406d8c90, (statics::Dump_Perception_Bindings<0x1406d8710>));
REIMPL_REPLACE(0x1406d8e10, (statics::Allocate_Owned_String_Holder<0x1408c16a8>));
REIMPL_REPLACE(0x1406deb40, (statics::Allocate_Owned_String_Holder<0x1408c1748>));
REIMPL_REPLACE(0x1406dfbf0, (statics::Scalar_Deleting_Destructor_With_Map<0x1408c18d0, 0x1408c1920, 0x14064c540, 0x80, 0x14064c9a0, 0xb0>));
REIMPL_REPLACE(0x1406e02c0, (statics::Dump_Perception_Bindings<0x1406dfd40>));
REIMPL_REPLACE(0x1406e0440, (statics::Allocate_Owned_String_Holder<0x1408c1938>));
REIMPL_REPLACE(0x1406e1720, (statics::Scalar_Deleting_Destructor_With_Map<0x1408c1970, 0x1408c19c0, 0x14064c540, 0x80, 0x14064c9a0, 0xb0>));
REIMPL_REPLACE(0x1406e1d30, (statics::Dump_Perception_Bindings<0x1406e17b0>));
REIMPL_REPLACE(0x1406e1eb0, (statics::Allocate_Owned_String_Holder<0x1408c19d8>));
REIMPL_REPLACE(0x1406e2db0, (statics::Scalar_Deleting_Destructor_With_Map<0x1408c1a88, 0x1408c1ad8, 0x14064c540, 0x80, 0x14064c9a0, 0xb0>));
REIMPL_REPLACE(0x1406e2e40, (statics::Scalar_Deleting_Destructor_With_Two_Bases<0x1408c1a10, 0x18, 0x1408c1a70, 0x14064c9a0, 0x90>));
REIMPL_REPLACE(0x1406e3410, (statics::Dump_Perception_Bindings<0x1406e2e90>));
REIMPL_REPLACE(0x1406e3590, (statics::Allocate_Owned_String_Holder<0x1408c1af0>));
REIMPL_REPLACE(0x1406e6640, (statics::Create_With_Id<0x138, 0x1406e4810, 0x816>));
REIMPL_REPLACE(0x1406e67b0, (statics::Allocate_Construct_With_Field<0x80, 0x140738870, 0x20>));
REIMPL_REPLACE(0x1406e67f0, (statics::Allocate_Construct_With_Field<0x138, 0x1406e4810, 0x20>));
REIMPL_REPLACE(0x1406eaa20, (statics::Create_With_Id<0x120, 0x1406e8b80, 0x818>));
REIMPL_REPLACE(0x1406eacb0, (statics::Allocate_Construct_With_Field<0x90, 0x14073baf0, 0x20>));
REIMPL_REPLACE(0x1406eacf0, (statics::Allocate_Construct_With_Field<0x120, 0x1406e8b80, 0x20>));
REIMPL_REPLACE(0x1406ee7e0, engine::abilities::Delete_Absorb_Blaster);
REIMPL_REPLACE(0x1406ee970, (statics::Script_Wrapper<0x140b38c10, 0x140517bd0>));
REIMPL_REPLACE(0x1406eefc0, (statics::Script_Wrapper<0x140b38c10, 0x140517c70>));
REIMPL_REPLACE(0x1406ef9c0, (statics::Script_Wrapper<0x140b38c10, 0x140517d60>));
REIMPL_REPLACE(0x1406efa50, engine::abilities::Construct_Base_Power);
REIMPL_REPLACE(0x1406efaa0, engine::abilities::Delete_Base_Power);
REIMPL_REPLACE(0x1406f1380, (statics::Script_Wrapper<0x140b38c10, 0x140517db0>));
REIMPL_REPLACE(0x1406f1f80, engine::abilities::Bounty_On_Faction_Property);
REIMPL_REPLACE(0x1406f23e0, (engine::abilities::Delete_Cable));
REIMPL_REPLACE(0x1406f2bf0, (statics::Script_Wrapper<0x140b38c10, 0x140518030>));
REIMPL_REPLACE(0x1406f3f20, (statics::Construct_Two_VTables_With_Constants<0x14048c780, 0x1408c5b28, 0x1408c5c38, 0x1, 0x2>));
REIMPL_REPLACE(0x1406f3f70, (statics::Scalar_Deleting_Destructor_With_Two_Bases<0x1408c5b28, 0x8, 0x1408c5c38, 0x14048c8d0, 0x178>));
REIMPL_REPLACE(0x1406f4cc0, (statics::Script_Wrapper<0x140b38c10, 0x140518250>));
REIMPL_REPLACE(0x1406f5320, engine::abilities::Delete_Concentrate_Fire);
REIMPL_REPLACE(0x1406f5c30, engine::abilities::Concentrate_Fire_Property);
REIMPL_REPLACE(0x1406f5c60, engine::abilities::Remove_Concentrate_Fire);
REIMPL_REPLACE(0x1406f60d0, (statics::Scalar_Deleting_Destructor_With_Two_Bases<0x1408c63b0, 0x8, 0x1408c64b8, 0x14048c8d0, 0x180>));
REIMPL_REPLACE(0x1406f6480, (statics::Script_Wrapper<0x140b38c10, 0x140518340>));
REIMPL_REPLACE(0x1406f6830, (statics::Script_Wrapper<0x140b38c10, 0x140518430>));
REIMPL_REPLACE(0x1406f6b10, (statics::Scalar_Deleting_Destructor_Two_VTables_Clear<0x1408c6740, 0x1408c6848, 0x178, 1, 0x188>));
REIMPL_REPLACE(0x1406f6da0, (statics::Script_Wrapper<0x140b38c10, 0x140518480>));
REIMPL_REPLACE(0x1406f7630, (statics::Script_Wrapper<0x140b38c10, 0x140518610>));
REIMPL_REPLACE(0x1406f80a0, (statics::Script_Wrapper<0x140b38c10, 0x140518660>));
REIMPL_REPLACE(0x1406f8b80, (statics::Construct_Two_VTables_With_Constants<0x14048c780, 0x1408c6bf0, 0x1408c6cf8, 0x101, 0x7>));
REIMPL_REPLACE(0x1406f8bd0, (statics::Scalar_Deleting_Destructor_With_Two_Bases<0x1408c6bf0, 0x8, 0x1408c6cf8, 0x14048c8d0, 0x178>));
REIMPL_REPLACE(0x1406f8ec0, engine::abilities::Delete_Enable_Ability);
REIMPL_REPLACE(0x1406f9430, engine::abilities::Enable_Ability_Property);
REIMPL_REPLACE(0x1406f94f0, engine::abilities::Delete_Enable_Radar);
REIMPL_REPLACE(0x1406f9800, engine::abilities::Enable_Radar_Property);
REIMPL_REPLACE(0x1406f9d90, engine::abilities::Energy_Weapon_Property);
REIMPL_REPLACE(0x1406fa8c0, engine::abilities::Delete_Enhance_Defense);
REIMPL_REPLACE(0x1406fadf0, (statics::Script_Wrapper<0x140b38c10, 0x1405187a0>));
REIMPL_REPLACE(0x1406fb130, engine::abilities::Delete_Find_Weakness);
REIMPL_REPLACE(0x1406fb1c0, (statics::Script_Wrapper<0x140b38c10, 0x140518840>));
REIMPL_REPLACE(0x1406fbaf0, (statics::Script_Wrapper<0x140b38c10, 0x140518980>));
REIMPL_REPLACE(0x1406fd6f0, (statics::Script_Wrapper<0x140b38c10, 0x1405189d0>));
REIMPL_REPLACE(0x1406fe540, (statics::Script_Wrapper<0x140b38c10, 0x140518a70>));
REIMPL_REPLACE(0x1406fe810, engine::abilities::Delete_Force_Whirlwind);
REIMPL_REPLACE(0x1406fef50, (statics::Script_Wrapper<0x140b38c10, 0x140518ac0>));
REIMPL_REPLACE(0x1406ff300, (statics::Script_Wrapper<0x140b38c10, 0x140518b60>));
REIMPL_REPLACE(0x1406ff4c0, (engine::abilities::Delete_Galaxy_Upgrade));
REIMPL_REPLACE(0x1406ff7a0, (engine::abilities::Galaxy_Upgrade_Property));
REIMPL_REPLACE(0x1406ffb90, engine::abilities::Delete_Garrison_Upgrade);
REIMPL_REPLACE(0x1406ffe00, engine::abilities::Garrison_Upgrade_Property);
REIMPL_REPLACE(0x1407003a0, (statics::Script_Wrapper<0x140b38c10, 0x140518cf0>));
REIMPL_REPLACE(0x140700cd0, (statics::Script_Wrapper<0x140b38c10, 0x140518de0>));
REIMPL_REPLACE(0x140701be0, engine::abilities::Hack_Property);
REIMPL_REPLACE(0x140702ef0, (statics::Script_Wrapper<0x140b38c10, 0x140518ed0>));
REIMPL_REPLACE(0x1407030e0, engine::abilities::Delete_Hero_Protection);
REIMPL_REPLACE(0x140703520, (statics::Script_Wrapper<0x140b38c10, 0x140518f70>));
REIMPL_REPLACE(0x140703ab0, (statics::Script_Wrapper<0x140b38c10, 0x140518fc0>));
REIMPL_REPLACE(0x140704620, engine::abilities::Income_Mod_Property);
REIMPL_REPLACE(0x1407048e0, engine::abilities::Construct_Ion_Cannon);
REIMPL_REPLACE(0x140704930, engine::abilities::Delete_Ion_Cannon);
REIMPL_REPLACE(0x140704ec0, engine::abilities::Ion_Cannon_Property);
REIMPL_REPLACE(0x140704ef0, engine::abilities::Remove_Ion_Cannon);
REIMPL_REPLACE(0x1407054e0, engine::abilities::Delete_Personal_Flame);
REIMPL_REPLACE(0x140705dc0, (statics::Script_Wrapper<0x140b38c10, 0x140519470>));
REIMPL_REPLACE(0x140705df0, engine::abilities::Remove_Personal_Flame);
REIMPL_REPLACE(0x140706280, engine::abilities::Construct_Lucky_Shot);
REIMPL_REPLACE(0x1407062d0, engine::abilities::Delete_Lucky_Shot);
REIMPL_REPLACE(0x1407067c0, engine::abilities::Lucky_Shot_Property);
REIMPL_REPLACE(0x1407067f0, engine::abilities::Remove_Lucky_Shot);
REIMPL_REPLACE(0x140706b10, engine::abilities::Construct_Maximum_Firepower);
REIMPL_REPLACE(0x140706b60, engine::abilities::Delete_Maximum_Firepower);
REIMPL_REPLACE(0x140706fe0, engine::abilities::Maximum_Firepower_Property);
REIMPL_REPLACE(0x140707130, engine::abilities::Remove_Maximum_Firepower);
REIMPL_REPLACE(0x1407075d0, (engine::abilities::Construct_Planet_Destruction));
REIMPL_REPLACE(0x140707620, (engine::abilities::Delete_Planet_Destruction));
REIMPL_REPLACE(0x140707ff0, engine::abilities::Planet_Bonus_Property);
REIMPL_REPLACE(0x140708280, engine::abilities::Planet_Gambling_Property);
REIMPL_REPLACE(0x140708a20, (statics::Scalar_Deleting_Destructor_Two_VTables_Clear<0x1408c9b18, 0x1408c9c20, 0x178, 0, 0x180>));
REIMPL_REPLACE(0x140708e10, (statics::Script_Wrapper<0x140b38c10, 0x140519560>));
REIMPL_REPLACE(0x1407090a0, engine::abilities::Construct_Control_Protection);
REIMPL_REPLACE(0x1407090f0, engine::abilities::Delete_Control_Protection);
REIMPL_REPLACE(0x1407095e0, engine::abilities::Delete_Transition_Bonus);
REIMPL_REPLACE(0x1407099b0, (statics::Script_Wrapper<0x140b38c10, 0x1405195b0>));
REIMPL_REPLACE(0x14070a0a0, (statics::Script_Wrapper<0x140b38c10, 0x1405196f0>));
REIMPL_REPLACE(0x14070a2e0, engine::abilities::Delete_Reduce_Price);
REIMPL_REPLACE(0x14070a960, (statics::Script_Wrapper<0x140b38c10, 0x140519740>));
REIMPL_REPLACE(0x14070b0a0, (engine::abilities::Delete_Reduce_Time));
REIMPL_REPLACE(0x14070b6b0, (engine::abilities::Reduce_Time_Property));
REIMPL_REPLACE(0x14070c050, (engine::abilities::Tech_Price_Property));
REIMPL_REPLACE(0x14070cb60, engine::abilities::Repair_Property);
REIMPL_REPLACE(0x14070d080, engine::abilities::Construct_Retreat_Prevention);
REIMPL_REPLACE(0x14070d0d0, engine::abilities::Delete_Retreat_Prevention);
REIMPL_REPLACE(0x14070d440, engine::abilities::Set_Retreat_State);
REIMPL_REPLACE(0x14070d5d0, (statics::Scalar_Deleting_Destructor_With_Two_Bases<0x1408ca9b8, 0x8, 0x1408caac0, 0x14048c8d0, 0x180>));
REIMPL_REPLACE(0x14070d960, (statics::Set_Byte_Of_Member<0x100, 0x99, 1>));
REIMPL_REPLACE(0x14070d980, (statics::Script_Wrapper<0x140b38c10, 0x140519920>));
REIMPL_REPLACE(0x14070dc20, (statics::Scalar_Deleting_Destructor_Two_VTables_Clear<0x1408cab28, 0x1408cac30, 0x178, 4, 0x188>));
REIMPL_REPLACE(0x14070e110, (statics::Script_Wrapper<0x140b38c10, 0x140519a10>));
REIMPL_REPLACE(0x14070e3e0, engine::abilities::Delete_Siphon_Credits);
REIMPL_REPLACE(0x14070e910, (statics::Script_Wrapper<0x140b38c10, 0x140519b00>));
REIMPL_REPLACE(0x14070eb50, engine::abilities::Construct_Starbase_Upgrade);
REIMPL_REPLACE(0x14070eba0, engine::abilities::Delete_Starbase_Upgrade);
REIMPL_REPLACE(0x14070f920, (statics::Script_Wrapper<0x140b38c10, 0x140519ec0>));
REIMPL_REPLACE(0x1407100e0, (engine::abilities::Delete_Tractor));
REIMPL_REPLACE(0x140710640, (statics::Script_Wrapper<0x140b38c10, 0x14051a050>));
REIMPL_REPLACE(0x140711620, (statics::Script_Wrapper<0x140b38c10, 0x14051a140>));
REIMPL_REPLACE(0x1407119d0, engine::abilities::Weatherproof_Property);
REIMPL_REPLACE(0x140711be0, engine::abilities::Delete_Stun);
REIMPL_REPLACE(0x1407120c0, engine::abilities::Stun_Property);
REIMPL_REPLACE(0x1407127b0,engine::abilities::Radioactive_Contaminate_Property);
REIMPL_REPLACE(0x140712d70, engine::abilities::Delete_Berserker);
REIMPL_REPLACE(0x140712fa0, engine::abilities::Berserker_Property);
REIMPL_REPLACE(0x140713a40, engine::abilities::Delete_Force_Sight);
REIMPL_REPLACE(0x140713b70, engine::abilities::Force_Sight_Property);
REIMPL_REPLACE(0x140713f40, (engine::abilities::Delete_Saber_Throw));
REIMPL_REPLACE(0x1407141c0, (engine::abilities::Saber_Throw_Property));
REIMPL_REPLACE(0x140714830, (engine::abilities::Delete_Force_Cloak));
REIMPL_REPLACE(0x140714b10, (engine::abilities::Force_Cloak_Property));
REIMPL_REPLACE(0x140715320, (statics::Script_Wrapper<0x140b38c10, 0x140519e70>));
REIMPL_REPLACE(0x140716170, engine::abilities::Delete_Laser_Defense);
REIMPL_REPLACE(0x140716610, engine::abilities::Laser_Defense_Property);
REIMPL_REPLACE(0x140716c10, engine::abilities::Delete_Force_Confuse);
REIMPL_REPLACE(0x140717300, (statics::Script_Wrapper<0x140b38c10, 0x140518930>));
REIMPL_REPLACE(0x140717c40, engine::abilities::Leech_Shields_Property);
REIMPL_REPLACE(0x140718a70, (engine::abilities::Delete_Cluster_Bomb));
REIMPL_REPLACE(0x140718e00, (engine::abilities::Cluster_Bomb_Property));
REIMPL_REPLACE(0x1407195f0, (statics::Script_Wrapper<0x140b38c10, 0x140519a60>));
REIMPL_REPLACE(0x140719eb0, engine::abilities::Remote_Bomb_Property);
REIMPL_REPLACE(0x14071a460, (statics::Scalar_Deleting_Destructor_Two_VTables_Two_Members<0x1408ccee8, 0x1408ccff0, 0x1a0, 0x1404c47c0, 0x188, 0x1404c4770, 0x14048c8d0, 0x1b0>));
REIMPL_REPLACE(0x14071a620, (engine::abilities::Proximity_Mines_Property));
REIMPL_REPLACE(0x14071b560, (statics::Script_Wrapper<0x140b38c10, 0x140518520>));
REIMPL_REPLACE(0x14071c040, engine::abilities::Delete_Blast);
REIMPL_REPLACE(0x14071c160, engine::abilities::Blast_Property);
REIMPL_REPLACE(0x14071c3c0, engine::abilities::Delete_Buzz_Droids);
REIMPL_REPLACE(0x14071c640, engine::abilities::Buzz_Droids_Property);
REIMPL_REPLACE(0x14071c870, (engine::abilities::Delete_Shield_Flare));
REIMPL_REPLACE(0x14071c970, (engine::abilities::Shield_Flare_Property));
REIMPL_REPLACE(0x14071cd70, engine::abilities::Delete_Summon);
REIMPL_REPLACE(0x14071cfc0, engine::abilities::Summon_Property);
REIMPL_REPLACE(0x14071d320,engine::abilities::Delete_Corrupt_Systems);
REIMPL_REPLACE(0x14071d890,engine::abilities::Corrupt_Systems_Property);
REIMPL_REPLACE(0x14071e230, engine::abilities::Spawn_Property);
REIMPL_REPLACE(0x14071e760, engine::abilities::Delete_Permanent_Weapon_Swap);
REIMPL_REPLACE(0x14071e810, engine::abilities::Permanent_Weapon_Swap_Property);
REIMPL_REPLACE(0x14071eec0, (statics::Flag_Unless_Both_Set<0x120>));
REIMPL_REPLACE(0x14071eee0, (statics::Script_Wrapper<0x140b38c10, 0x140517cc0>));
REIMPL_REPLACE(0x14071f550, (statics::Flag_Unless_Both_Set<0xf0>));
REIMPL_REPLACE(0x14071f570, (statics::Script_Wrapper<0x140b38c10, 0x140519bf0>));
REIMPL_REPLACE(0x140724440, (statics::Allocate_Construct_With_Field<0x48, 0x140724120, 0x20>));
REIMPL_REPLACE(0x14072c690, (statics::Scalar_Deleting_Destructor_With_Map<0x1408ce8a8, 0x1408ce8f8, 0x14064c540, 0x80, 0x14064c9a0, 0xb0>));
REIMPL_REPLACE(0x14072cd40, (statics::Dump_Perception_Bindings<0x14072c780>));
REIMPL_REPLACE(0x14072cec0, (statics::Allocate_Owned_String_Holder<0x1408ce930>));
REIMPL_REPLACE(0x1407305e0, (statics::Scalar_Deleting_Destructor_With_Map<0x1408cea00, 0x1408cea50, 0x14064c540, 0x80, 0x14064c9a0, 0xb0>));
REIMPL_REPLACE(0x140730bf0, (statics::Dump_Perception_Bindings<0x140730670>));
REIMPL_REPLACE(0x140730d70, (statics::Allocate_Owned_String_Holder<0x1408cea68>));
// Native TacticalUnit constructor: game/ai/perceptual_wrappers.cpp.
REIMPL_REPLACE(0x140732120, (statics::Scalar_Deleting_Destructor_With_Map<0x1408ceb40, 0x1408ceb90, 0x14064c540, 0x80, 0x14064c9a0, 0xb0>));
REIMPL_REPLACE(0x140732730, (statics::Dump_Perception_Bindings<0x1407321b0>));
REIMPL_REPLACE(0x1407328b0, (statics::Allocate_Owned_String_Holder<0x1408ceba8>));
REIMPL_REPLACE(0x140734730, (statics::Construct_Derived_Three_VTables<0x140730580, 0x1408cebe0, 0x18, 0x1408cec40, 0x88, 0x1408cec58>));
REIMPL_REPLACE(0x140734780, (statics::Construct_Derived_Three_VTables<0x1406dfac0, 0x1408cec80, 0x18, 0x1408ced08, 0x88, 0x1408ced20>));
REIMPL_REPLACE(0x1407347e0, (statics::Scalar_Deleting_Destructor_With_Map<0x1408ced40, 0x1408ced90, 0x14064c540, 0x80, 0x14064c9a0, 0xb0>));
REIMPL_REPLACE(0x140734df0, (statics::Dump_Perception_Bindings<0x140734870>));
REIMPL_REPLACE(0x140734f70, (statics::Allocate_Owned_String_Holder<0x1408ceda8>));
REIMPL_REPLACE(0x140737700, (statics::Scalar_Deleting_Destructor_With_Map<0x1408cede0, 0x1408cee30, 0x14064c540, 0x80, 0x14064c9a0, 0xb0>));
REIMPL_REPLACE(0x140737d10, (statics::Dump_Perception_Bindings<0x140737790>));
REIMPL_REPLACE(0x140737e90, (statics::Allocate_Owned_String_Holder<0x1408cee48>));
REIMPL_REPLACE(0x14073e950, (statics::Allocate_Construct_With_Field<0x48, 0x14073dc80, 0x20>));
REIMPL_REPLACE(0x1407424b0, (statics::Scalar_Deleting_Destructor_Trivial<0x14089a408, 0x10>));
REIMPL_REPLACE(0x140769c2c, (statics::Scalar_Deleting_Destructor_Trivial<0x1408d0b60, 0x18>));
// 0x1407abac0 has one canonical registration in render/lens_flare.cpp (Name).
REIMPL_REPLACE(0x1407b1dc0, (statics::Call_Other_Slot<27>));
REIMPL_REPLACE(0x1407b1de0, (statics::Call_Other_Slot<28>));
REIMPL_REPLACE(0x1407b2d70, (statics::Scalar_Deleting_Destructor_Trivial<0x1407ff8b8, 0xf0>));
REIMPL_REPLACE(0x1407b2da0, (statics::Scalar_Deleting_Destructor_Trivial<0x1407ff8b8, 0x88>));
REIMPL_REPLACE(0x1407b7df0, (statics::Change_Vector_Array<0x28>));
REIMPL_REPLACE(0x1407b80f0, (statics::Allocate<0x3c>));
REIMPL_REPLACE(0x1407b8160, (statics::Deallocate<0x3c>));
REIMPL_REPLACE(0x1407b9460, (statics::Push_Tagged_Value<6>));
REIMPL_REPLACE(0x1407b9480, (statics::Push_Tagged_Value<2>));
REIMPL_REPLACE(0x1407b95e0, (statics::Push_Tagged_Value<8>));
REIMPL_REPLACE(0x1407bf8d0, (statics::One_Based_Element_Or_Null<0x48>));
REIMPL_REPLACE(0x1407bfe90, (statics::One_Based_Element_Or_Null<0x28>));
REIMPL_REPLACE(0x1407bfeb0, (statics::One_Based_Element_Or_Null<0x38>));
REIMPL_REPLACE(0x1407d64f0, (statics::Pointer_Element_Or_Null<0x8>));
// Native owner for 7d66d0: camera/effect_parameters.cpp.
// Native owner for 7d8d50: camera/effect_parameters.cpp.
// Native owner for 7d90f0: camera/effect_parameters.cpp.
// Native owner for 7d9130: camera/effect_parameters.cpp.
// Native owner for 7d91c0: camera/effect_parameters.cpp.
// Native owner for 7d9210: camera/effect_parameters.cpp.
REIMPL_REPLACE(0x1407daea0, (statics::Forward_With_Own_Field<0x790, 0x1407db510>));
REIMPL_REPLACE(0x1407db010, (statics::Forward_With_Own_Field<0xb90, 0x1407db510>));
REIMPL_REPLACE(0x1407db030, (statics::Forward_With_Own_Field<0x390, 0x1407db510>));
REIMPL_REPLACE(0x1407db050, (statics::Forward_With_Own_Field<0xf90, 0x1407db510>));
REIMPL_REPLACE(0x1407dcba0, (statics::String_Text<0x168>));
REIMPL_REPLACE(0x1407dd430, (statics::Set_Min_Max<0x124, 0x128>));
REIMPL_REPLACE(0x1407dd450, (statics::Set_Three_Ints<0xe4>));
REIMPL_REPLACE(0x1407dd5d0, (statics::Set_Min_Max<0xf8, 0xfc>));
REIMPL_REPLACE(0x1407dd600, (statics::Set_Min_Max<0xf0, 0xf4>));
REIMPL_REPLACE(0x1407e0ec0, (statics::Call_Other_Slot<27>));
REIMPL_REPLACE(0x1407e0ee0, (statics::Call_Other_Slot<28>));
REIMPL_REPLACE(0x1407e6470, (statics::Destroy_Global_WString<0x1409cf030>));
REIMPL_REPLACE(0x1407e64e0, (statics::Destroy_Global_WString<0x1409cf010>));
REIMPL_REPLACE(0x1407e65a0, (statics::Destroy_Global_Vector_Class_Array<0x1409cf0c0, 0x140800000, 0x14001f270>));
REIMPL_REPLACE(0x1407e6610, (statics::Destroy_Global_WString<0x1409cf118>));
REIMPL_REPLACE(0x1407e6680, (statics::Destroy_Global_WString<0x1409cf0f8>));
REIMPL_REPLACE(0x1407e66f0, (statics::Destroy_Global_WString<0x1409cf0d8>));
REIMPL_REPLACE(0x1407e6760, (statics::Destroy_Global_String<0x1409cf138>));
REIMPL_REPLACE(0x1407e67d0, (statics::Destroy_Global_WString<0x1409cf198>));
REIMPL_REPLACE(0x1407e6840, (statics::Destroy_Global_WString<0x1409cf178>));
REIMPL_REPLACE(0x1407e68b0, (statics::Destroy_Global_WString<0x1409cf158>));
REIMPL_REPLACE(0x1407e6960, (statics::Destroy_Global_WString<0x1409cf1f8>));
REIMPL_REPLACE(0x1407e69d0, (statics::Destroy_Global_WString<0x1409cf1d8>));
REIMPL_REPLACE(0x1407e6ad0, (statics::Destroy_Global_Vector<0x140a619b0, 12>));
REIMPL_REPLACE(0x1407e6c50, (statics::Destroy_Global_WString<0x140a108c8>));
REIMPL_REPLACE(0x1407e6cc0, (statics::Destroy_Global_WString<0x140a108a8>));
REIMPL_REPLACE(0x1407e6d30, engine::config::Destroy_Game_Constants_Filename);
REIMPL_REPLACE(0x1407e6e10, (+[](){}));
REIMPL_REPLACE(0x1407e6f00, (statics::Destroy_Global_WString<0x140a109e0>));
REIMPL_REPLACE(0x1407e6f70, (statics::Destroy_Global_WString<0x140a10a70>));
REIMPL_REPLACE(0x1407e6fe0, (statics::Destroy_Global_WString<0x140a10a50>));
// Native save-path string cleanup: saves/path_storage.cpp.
// Native save-path string cleanup: saves/path_storage.cpp.
REIMPL_REPLACE(0x1407e7190, (statics::Destroy_Global_WString<0x140a10b78>));
REIMPL_REPLACE(0x1407e7200, (statics::Destroy_Global_WString<0x140a10b58>));
REIMPL_REPLACE(0x1407e7270, (statics::Destroy_Global_String<0x140a10d20>));
REIMPL_REPLACE(0x1407e72f0, (statics::Destroy_Global_String<0x140a10c00>));
// Console filename cleanup is owned by game/console/command_file.cpp.
REIMPL_REPLACE(0x1407e73d0, (statics::Destroy_Global_WString<0x140a10c80>));
REIMPL_REPLACE(0x1407e7440, (statics::Destroy_Global_WString<0x140a10c60>));
REIMPL_REPLACE(0x1407e74b0, (statics::Destroy_Global_WString<0x140a10c40>));
REIMPL_REPLACE(0x1407e7520, (statics::Destroy_Global_String<0x140a10c20>));
REIMPL_REPLACE(0x1407e7590, (statics::Destroy_Global_String<0x140a10bc0>));
REIMPL_REPLACE(0x1407e76f0, (statics::Destroy_Global_String<0x140a10cc0>));
REIMPL_REPLACE(0x1407e77d0, (statics::Destroy_Global_String<0x140a10ce0>));
REIMPL_REPLACE(0x1407e7840, (statics::Destroy_Global_WString<0x140a10db8>));
REIMPL_REPLACE(0x1407e78b0, (statics::Destroy_Global_WString<0x140a10dd8>));
REIMPL_REPLACE(0x1407e7970, (statics::Destroy_Global_WString<0x140a10ed8>));
REIMPL_REPLACE(0x1407e79e0, (statics::Destroy_Global_WString<0x140a10eb8>));
REIMPL_REPLACE(0x1407e7a50, (statics::Destroy_Global_Vector_Class_Array<0x140a10f40, 0x140804140, 0x14007bdf0>));
REIMPL_REPLACE(0x1407e7ac0, (statics::Destroy_Global_Vector_Class_Array<0x140a10f10, 0x140800000, 0x14001f270>));
REIMPL_REPLACE(0x1407e7b30, (statics::Destroy_Global_Vector_Class_Array<0x140a10f28, 0x140800000, 0x14001f270>));
REIMPL_REPLACE(0x1407e7ba0, (statics::Destroy_Global_Vector_Class_Array<0x140a10ef8, 0x140800000, 0x14001f270>));
REIMPL_REPLACE(0x1407e7c10, (statics::Destroy_Global_Vector<0x140a61ba0, 4>));
REIMPL_REPLACE(0x1407e7ca0, (statics::Destroy_Global_WString<0x140a10f80>));
REIMPL_REPLACE(0x1407e7d10, (statics::Destroy_Global_WString<0x140a10f60>));
REIMPL_REPLACE(0x1407e7d80, (statics::Destroy_Global_WString<0x140a10fc8>));
REIMPL_REPLACE(0x1407e7df0, (statics::Destroy_Global_WString<0x140a10fa8>));
REIMPL_REPLACE(0x1407e7e60, (statics::Destroy_Global_Vector_Class<0x140a11018, 0x1407ff900>));
REIMPL_REPLACE(0x1407e7ed0, (statics::Destroy_Global_Vector_Class<0x140a11000, 0x1407ff900>));
REIMPL_REPLACE(0x1407e7f50, (statics::Destroy_Global_Vector<0x140a61ca8, 4>));
REIMPL_REPLACE(0x1407e80a0, engine::ui::Finalize_Battle_Load_Depth);
REIMPL_REPLACE(0x1407e80c0, engine::ui::Finalize_Battle_Load_Target);
REIMPL_REPLACE(0x1407e80e0, engine::ui::Destroy_Battle_Load_Map);
REIMPL_REPLACE(0x1407e8150, engine::ui::Destroy_Battle_Load_Original_Map);
REIMPL_REPLACE(0x1407e81c0, engine::ui::Finalize_Battle_Load_Object);
REIMPL_REPLACE(0x1407e81e0, (statics::Destroy_Global_String<0x140a111d0>));
REIMPL_REPLACE(0x1407e8250, (statics::Destroy_Global_String<0x140a11210>));
REIMPL_REPLACE(0x1407e82c0, (statics::Destroy_Global_String<0x140a111f0>));
REIMPL_REPLACE(0x1407e8330, (statics::Destroy_Global_WString<0x140a11288>));
REIMPL_REPLACE(0x1407e83a0, (statics::Destroy_Global_WString<0x140a11268>));
REIMPL_REPLACE(0x1407e8410, (statics::Destroy_Global_WString<0x140a11248>));
REIMPL_REPLACE(0x1407e8480, (statics::Release_Global_Pointer<0x140a61e50>));
REIMPL_REPLACE(0x1407e84a0, (statics::Release_Global_Pointer<0x140a61e58>));
REIMPL_REPLACE(0x1407e8590, engine::ui::Reset_Gameplay_Speed_History);
REIMPL_REPLACE(0x1407e8600, (statics::Destroy_Global_WString<0x140a11400>));
REIMPL_REPLACE(0x1407e8670, (statics::Destroy_Global_WString<0x140a113e0>));
REIMPL_REPLACE(0x1407e8750, (statics::Destroy_Global_WString<0x140a114f0>));
REIMPL_REPLACE(0x1407e87c0, (statics::Destroy_Global_WString<0x140a114d0>));
REIMPL_REPLACE(0x1407e8830, (statics::Destroy_Global_WString<0x140a114b0>));
REIMPL_REPLACE(0x1407e88a0, (statics::Destroy_Global_WString<0x140a11550>));
REIMPL_REPLACE(0x1407e8910, (statics::Destroy_Global_WString<0x140a11530>));
REIMPL_REPLACE(0x1407e8980, (statics::Destroy_Global_WString<0x140a115a0>));
REIMPL_REPLACE(0x1407e89f0, (statics::Destroy_Global_WString<0x140a11580>));
REIMPL_REPLACE(0x1407e8a60, (statics::Destroy_Global_WString<0x140a115f0>));
REIMPL_REPLACE(0x1407e8ad0, (statics::Destroy_Global_WString<0x140a115d0>));
REIMPL_REPLACE(0x1407e8b40, (statics::Destroy_Global_WString<0x140a11640>));
REIMPL_REPLACE(0x1407e8bb0, (statics::Destroy_Global_WString<0x140a11620>));
REIMPL_REPLACE(0x1407e8c20, (statics::Destroy_Global_WString<0x140a11690>));
REIMPL_REPLACE(0x1407e8c90, (statics::Destroy_Global_WString<0x140a11670>));
REIMPL_REPLACE(0x1407e8d00, (statics::Destroy_Global_Vector_Class_Array<0x140a116b8, 0x140804140, 0x14007bdf0>));
REIMPL_REPLACE(0x1407e8d70, (statics::Destroy_Global_WString<0x140a11710>));
REIMPL_REPLACE(0x1407e8de0, (statics::Destroy_Global_WString<0x140a116f0>));
REIMPL_REPLACE(0x1407e8e50, (statics::Destroy_Global_WString<0x140a116d0>));
REIMPL_REPLACE(0x1407e8ec0, (statics::Destroy_Global_WString<0x140a11730>));
REIMPL_REPLACE(0x1407e8f30, (statics::Destroy_Global_String<0x140a11798>));
REIMPL_REPLACE(0x1407e9010, (statics::Destroy_Global_Vector_Class_Array<0x140a11780, 0x140800000, 0x14001f270>));
REIMPL_REPLACE(0x1407e9080, (statics::Destroy_Global_WString<0x140a117d8>));
REIMPL_REPLACE(0x1407e90f0, (statics::Destroy_Global_WString<0x140a117b8>));
REIMPL_REPLACE(0x1407e9160, (statics::Destroy_Global_Vector<0x140a61f40, 4>));
REIMPL_REPLACE(0x1407e9250, (statics::Destroy_Global_Vector_Class_Array<0x140a11818, 0x140802d68, 0x14001eef0>));
REIMPL_REPLACE(0x1407e92c0, (statics::Destroy_Global_Vector_Class<0x140a11830, 0x1407ff900>));
REIMPL_REPLACE(0x1407e9330, (statics::Destroy_Global_Vector_Class_Array<0x140a11848, 0x140804140, 0x14007bdf0>));
REIMPL_REPLACE(0x1407e93a0, (statics::Destroy_Global_WString<0x140a11860>));
REIMPL_REPLACE(0x1407e9410, (statics::Destroy_Global_String<0x140a11898>));
REIMPL_REPLACE(0x1407e9480, (statics::Destroy_Global_String<0x140a118c0>));
REIMPL_REPLACE(0x1407e94f0, (statics::Destroy_Global_String<0x140a11908>));
REIMPL_REPLACE(0x1407e9620, (statics::Destroy_Global_String<0x140a11928>));
REIMPL_REPLACE(0x1407e9700, (statics::Destroy_Global_Vector_Class_Array<0x140a119a8, 0x140800000, 0x14001f270>));
REIMPL_REPLACE(0x1407e9770, (statics::Destroy_Global_WString<0x140a119c0>));
REIMPL_REPLACE(0x1407e97e0, (statics::Destroy_Global_WString<0x140a11988>));
REIMPL_REPLACE(0x1407e9850, (statics::Destroy_Global_WString<0x140a11968>));
REIMPL_REPLACE(0x1407e98d0, (statics::Destroy_Global_WString<0x140a11b40>));
REIMPL_REPLACE(0x1407e9a00, (statics::Destroy_Global_WString<0x140a11b98>));
REIMPL_REPLACE(0x1407e9a70, (statics::Destroy_Global_WString<0x140a11b78>));
REIMPL_REPLACE(0x1407e9af0, (statics::Release_Global_Pointer<0x140a620f8>));
REIMPL_REPLACE(0x1407e9b10, (statics::Release_Global_Pointer<0x140a62100>));
REIMPL_REPLACE(0x1407e9b30, (statics::Destroy_Global_Vector<0x140a620e0, 8>));
REIMPL_REPLACE(0x1407e9d00, (statics::Destroy_Global_Vector<0x140a62180, 8>));
REIMPL_REPLACE(0x1407e9d70, (statics::Destroy_Global_WString<0x140a11c58>));
REIMPL_REPLACE(0x1407e9de0, (statics::Destroy_Global_WString<0x140a11c38>));
REIMPL_REPLACE(0x1407e9e90, (statics::Destroy_Global_Vector_Class<0x140a11c98, 0x140816b18>));
REIMPL_REPLACE(0x1407e9f00, (statics::Destroy_Global_WString<0x140a11d40>));
REIMPL_REPLACE(0x1407e9f70, (statics::Destroy_Global_WString<0x140a11d20>));
REIMPL_REPLACE(0x1407e9fe0, (statics::Destroy_Global_String<0x140a11d68>));
REIMPL_REPLACE(0x1407ea050, (statics::Destroy_Global_Vector_Class<0x140a11da8, 0x1408159d8>));
REIMPL_REPLACE(0x1407ea0c0, (statics::Destroy_Global_Vector_Class<0x140a11d90, 0x1408159d8>));
REIMPL_REPLACE(0x1407ea130, (statics::Destroy_Global_WString<0x140a11de0>));
REIMPL_REPLACE(0x1407ea1a0, (statics::Destroy_Global_WString<0x140a11dc0>));
REIMPL_REPLACE(0x1407ea210, (statics::Destroy_Global_WString<0x140a11e00>));
REIMPL_REPLACE(0x1407ea280, (statics::Destroy_Global_Vector_Class_Array<0x140a11ea8, 0x140800000, 0x14001f270>));
REIMPL_REPLACE(0x1407ea2f0, (statics::Destroy_Global_WString<0x140a11f00>));
REIMPL_REPLACE(0x1407ea360, (statics::Destroy_Global_WString<0x140a11ee0>));
REIMPL_REPLACE(0x1407ea3d0, (statics::Destroy_Global_WString<0x140a11ec0>));
REIMPL_REPLACE(0x1407ea520, (statics::Destroy_Global_Vector_Class<0x140a12130, 0x140817890>));
REIMPL_REPLACE(0x1407ea590, (statics::Destroy_Global_Vector_Class_Array<0x140a12118, 0x140802d68, 0x14001eef0>));
REIMPL_REPLACE(0x1407ea600, engine::ui::Destroy_Minimap_Marker_Storage);
REIMPL_REPLACE(0x1407ea6e0, (statics::Release_Global_Pointer<0x140a622b0>));
REIMPL_REPLACE(0x1407ea7b0, (statics::Destroy_Global_WString<0x140a121b8>));
REIMPL_REPLACE(0x1407ea820, (statics::Destroy_Global_WString<0x140a12198>));
REIMPL_REPLACE(0x1407ea890, (statics::Destroy_Global_WString<0x140a12178>));
REIMPL_REPLACE(0x1407ea990, (statics::Release_Global_Pointer<0x140a62388>));
REIMPL_REPLACE(0x1407ea9b0, (statics::Release_Global_Pointer<0x140a62550>));
REIMPL_REPLACE(0x1407eaaa0, (statics::Destroy_Global_Vector<0x140a62370, 8>));
REIMPL_REPLACE(0x1407eab10, (statics::Destroy_Global_Vector<0x140a62578, 16>));
REIMPL_REPLACE(0x1407eac50, (statics::Destroy_Global_Vector_Class<0x140a12248, 0x140816b18>));
REIMPL_REPLACE(0x1407eacc0, (statics::Destroy_Global_String<0x140a122d0>));
REIMPL_REPLACE(0x1407ead30, (statics::Destroy_Global_WString<0x140a122f8>));
REIMPL_REPLACE(0x1407eada0, (statics::Destroy_Global_WString<0x140a12348>));
REIMPL_REPLACE(0x1407eae10, (statics::Destroy_Global_WString<0x140a12328>));
REIMPL_REPLACE(0x1407eaef0, engine::graphics::Clear_Blob_Queue);
REIMPL_REPLACE(0x1407eb0e0, (statics::Destroy_Global_Vector<0x140a62708, 48>));
REIMPL_REPLACE(0x1407eb180, (statics::Destroy_Global_Vector<0x140a62768, 12>));
REIMPL_REPLACE(0x1407eb210, (statics::Destroy_Global_Vector<0x140a62748, 12>));
REIMPL_REPLACE(0x1407eb2a0, (statics::Destroy_Global_Vector<0x140a627e8, 12>));
REIMPL_REPLACE(0x1407eb330, (statics::Destroy_Global_Vector<0x140a62808, 12>));
REIMPL_REPLACE(0x1407ec0e0, leaf::Destroy_Last_List_Name_LL);
REIMPL_REPLACE(0x1407ec3c0, foundation::Destroy_Singleton_Registry);
REIMPL_REPLACE(0x1407ec4f0, (statics::Destroy_Global_WString<0x140a13ba8>));
REIMPL_REPLACE(0x1407ec560, (statics::Destroy_Global_WString<0x140a13b88>));
REIMPL_REPLACE(0x1407ec5d0, (statics::Destroy_Global_WString<0x140a13b68>));
REIMPL_REPLACE(0x1407ec640, (statics::Destroy_Global_WString<0x140a13bc8>));
REIMPL_REPLACE(0x1407ec700, foundation::destroy_primary_fixups);
REIMPL_REPLACE(0x1407ec770, foundation::destroy_alternate_fixups);
REIMPL_REPLACE(0x1407ec800, foundation::destroy_alternate_pointer_links);
REIMPL_REPLACE(0x1407ec890, foundation::destroy_alternate_completion_callbacks);
REIMPL_REPLACE(0x1407ec900, foundation::destroy_alternate_notifications);
REIMPL_REPLACE(0x1407ec990, foundation::destroy_primary_pointer_links);
REIMPL_REPLACE(0x1407eca20, foundation::destroy_primary_completion_callbacks);
REIMPL_REPLACE(0x1407eca90, foundation::destroy_primary_notifications);
REIMPL_REPLACE(0x1407ecb00, (statics::Destroy_Global_String<0x140a13e68>));
REIMPL_REPLACE(0x1407ecb70, (statics::Destroy_Global_String<0x140a13e48>));
// Random-history filename now has native lifetime ownership.
REIMPL_REPLACE(0x1407ed500, (statics::Destroy_Global_String<0x140a15130>));
REIMPL_REPLACE(0x1407ed570, (statics::Destroy_Global_Vector<0x140a7d058, 4>));
REIMPL_REPLACE(0x1407ed5e0, (statics::Destroy_Global_String<0x140a15160>));
REIMPL_REPLACE(0x1407ed650, (statics::Destroy_Global_WString<0x140a151c0>));
REIMPL_REPLACE(0x1407ed6c0, (statics::Destroy_Global_WString<0x140a151a0>));
REIMPL_REPLACE(0x1407edc80, (statics::Destroy_Global_String<0x140a15708>));
REIMPL_REPLACE(0x1407edd20, engine::lua::Destroy_Search_Path);
REIMPL_REPLACE(0x1407edea0, (statics::Destroy_Global_String<0x140a15770>));
REIMPL_REPLACE(0x1407edf90,engine::lua::Release_Connection_Debugger);
REIMPL_REPLACE(0x1407edfb0, engine::lua::Release_Script_Debug_Observer);
REIMPL_REPLACE(0x1407ee120, (statics::Destroy_Global_String<0x140a15838>));
REIMPL_REPLACE(0x1407ee200, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407ee2d0, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407ee310, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407ee350, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407ee4d0, (statics::Destroy_Global_WString<0x140a15ae0>));
REIMPL_REPLACE(0x1407ee540, (statics::Destroy_Global_WString<0x140a15ac0>));
REIMPL_REPLACE(0x1407ee610, (statics::Destroy_Global_WString<0x140a15cd8>));
REIMPL_REPLACE(0x1407ee680, (statics::Destroy_Global_WString<0x140a15cb8>));
REIMPL_REPLACE(0x1407ee780, (statics::Destroy_Global_Vector_Class<0x140a16c90, 0x140859978>));
REIMPL_REPLACE(0x1407ee7f0, (statics::Destroy_Global_Vector_Class<0x140a16ca8, 0x140859978>));
// TextRecord registry lifetime is owned by text/text_record.cpp.
// DrawPrimitive queue storage lifetime is owned by render/draw_queue.cpp.
REIMPL_REPLACE(0x1407eeca0,engine::logging::Clear_Stack_Log_Stack);
REIMPL_REPLACE(0x1407eed10,engine::logging::Clear_Stack_Log_Message);
REIMPL_REPLACE(0x1407eedb0, (statics::Destroy_Global_WString<0x140a16db8>));
REIMPL_REPLACE(0x1407eee20, (statics::Destroy_Global_WString<0x140a16d98>));
REIMPL_REPLACE(0x1407eef80, (statics::Destroy_Global_WString<0x140a17090>));
REIMPL_REPLACE(0x1407eeff0, (statics::Destroy_Global_WString<0x140a17070>));
// Native save-path string cleanup: saves/path_storage.cpp.
REIMPL_REPLACE(0x1407ef0e0,engine::ui::Destroy_Empty_Gameplay_Texture_Name);
REIMPL_REPLACE(0x1407ef1d0, engine::config::Destroy_Empty_Splash_Name);
REIMPL_REPLACE(0x1407ef260, (statics::Destroy_Global_WString<0x140a17170>));
REIMPL_REPLACE(0x1407ef2d0, (statics::Destroy_Global_WString<0x140a17150>));
REIMPL_REPLACE(0x1407ef490, (statics::Destroy_Global_WString<0x140a171c0>));
REIMPL_REPLACE(0x1407ef500, (statics::Destroy_Global_WString<0x140a171a0>));
REIMPL_REPLACE(0x1407ef870, events::Clear_Pending_Landing_Unit_Ids);
REIMPL_REPLACE(0x1407ef960, (statics::Destroy_Global_Vector_Class<0x140a17330, 0x14085e898>));
REIMPL_REPLACE(0x1407ef9d0, (statics::Destroy_Global_WString<0x140a17368>));
REIMPL_REPLACE(0x1407efa40, (statics::Destroy_Global_WString<0x140a17348>));
REIMPL_REPLACE(0x1407efc30, (statics::Destroy_Global_WString<0x140a174a0>));
REIMPL_REPLACE(0x1407efca0, (statics::Destroy_Global_WString<0x140a17480>));
REIMPL_REPLACE(0x1407efd10, engine::factions::Clear_Empty_Notice_Text);
// Owned texture-prefix exit adapter: ui/component_texture.cpp.
REIMPL_REPLACE(0x1407efe30, engine::modes::Shutdown_World_Callbacks);
// Native target exit adapter: render/startup_targets.cpp.
// Native target exit adapter: render/startup_targets.cpp.
// Native target exit adapter: render/startup_targets.cpp.
// Native target exit adapter: render/startup_targets.cpp.
// Native target exit adapter: render/startup_targets.cpp.
REIMPL_REPLACE(0x1407eff40, (statics::Destroy_Global_WString<0x140a284e8>));
REIMPL_REPLACE(0x1407effb0, (statics::Destroy_Global_WString<0x140a284c8>));
REIMPL_REPLACE(0x1407f0020, (statics::Destroy_Global_Vector_Class<0x140a28508, 0x140800488>));
REIMPL_REPLACE(0x1407f0270, (statics::Destroy_Global_WString<0x140a285c0>));
REIMPL_REPLACE(0x1407f02e0, (statics::Destroy_Global_WString<0x140a285a0>));
// Type-model variant name now owns its storage in render/type_asset_storage.cpp.
REIMPL_REPLACE(0x1407f0430, (statics::Destroy_Global_WString<0x140a28678>));
REIMPL_REPLACE(0x1407f04a0, (statics::Destroy_Global_WString<0x140a28658>));
REIMPL_REPLACE(0x1407f0510, (statics::Destroy_Global_WString<0x140a28698>));
REIMPL_REPLACE(0x1407f05a0, (statics::Destroy_Global_WString<0x140a286b8>));
REIMPL_REPLACE(0x1407f0630, collision::Shutdown_Overlapping_Mask_Ids);
REIMPL_REPLACE(0x1407f06a0, collision::Shutdown_Ion_Storm_Mask_Ids);
REIMPL_REPLACE(0x1407f0710, (statics::Destroy_Global_Vector<0x140b2ec68, 4>));
REIMPL_REPLACE(0x1407f08f0, (statics::Destroy_Global_Vector<0x140b2edc8, 12>));
REIMPL_REPLACE(0x1407f0980, (statics::Destroy_Global_Vector<0x140b2eda8, 12>));
REIMPL_REPLACE(0x1407f0a10, (statics::Destroy_Global_Vector<0x140b2ed70, 12>));
REIMPL_REPLACE(0x1407f0b20, (statics::Destroy_Global_Vector<0x140b2ede8, 8>));
REIMPL_REPLACE(0x1407f0b90, (statics::Destroy_Global_Vector<0x140b2ee38, 12>));
REIMPL_REPLACE(0x1407f0c50, (statics::Destroy_Global_WString<0x140a28860>));
REIMPL_REPLACE(0x1407f0cc0, (statics::Destroy_Global_WString<0x140a28840>));
REIMPL_REPLACE(0x1407f0e00, (engine::ai::Destroy_Perception_Parameters_Entry<engine::ai::Perception_Parameter_List::Enemy>));
REIMPL_REPLACE(0x1407f0e70, engine::ai::Clear_Perception_Selector_Entry<0x140b2eeb0>);
REIMPL_REPLACE(0x1407f0ee0, engine::ai::Clear_Perception_Selector_Entry<0x140b2ef50>);
REIMPL_REPLACE(0x1407f0f70, (statics::Destroy_Global_String<0x140a28900>));
REIMPL_REPLACE(0x1407f0ff0, leaf::Destroy_Formation_Member_Cache_NX);
REIMPL_REPLACE(0x1407f1330, (statics::Destroy_Global_Vector<0x140b2f2b8, 8>));
REIMPL_REPLACE(0x1407f13a0, (statics::Destroy_Global_Vector<0x140b2f298, 8>));
REIMPL_REPLACE(0x1407f15f0, (statics::Destroy_Global_WString<0x140a28bf0>));
REIMPL_REPLACE(0x1407f1660, (statics::Destroy_Global_WString<0x140a28bd0>));
REIMPL_REPLACE(0x1407f1840, engine::video::Destroy_Name);
REIMPL_REPLACE(0x1407f18b0, engine::video::Release_Texture);
REIMPL_REPLACE(0x1407f18f0, engine::video::Release_Wrapper);
REIMPL_REPLACE(0x1407f1910, (statics::Destroy_Global_WString<0x140a28cf8>));
REIMPL_REPLACE(0x1407f1980, (statics::Destroy_Global_WString<0x140a28cd8>));
REIMPL_REPLACE(0x1407f1a60, (statics::Destroy_Global_WString<0x140a28d48>));
REIMPL_REPLACE(0x1407f1ad0, (statics::Destroy_Global_WString<0x140a28d28>));
REIMPL_REPLACE(0x1407f1e40, (statics::Destroy_Global_WString<0x140a29ff8>));
REIMPL_REPLACE(0x1407f1eb0, (statics::Destroy_Global_WString<0x140a29fd8>));
REIMPL_REPLACE(0x1407f22d0, (statics::Destroy_Global_String<0x140a2a100>));
namespace { void Map_Default_a2a1b0() {engine::maps::Destroy_Empty(0x140a2a1b0);} }
REIMPL_REPLACE(0x1407f2580, Map_Default_a2a1b0);
namespace { void Map_Default_a2a190() {engine::maps::Destroy_Empty(0x140a2a190);} }
REIMPL_REPLACE(0x1407f25f0, Map_Default_a2a190);
namespace { void Map_Default_a2a170() {engine::maps::Destroy_Empty(0x140a2a170);} }
REIMPL_REPLACE(0x1407f2660, Map_Default_a2a170);
REIMPL_REPLACE(0x1407f26d0, engine::story::Clear_Dialog_Records);
REIMPL_REPLACE(0x1407f28d0, engine::camera::Shutdown_Tactical_Database);
REIMPL_REPLACE(0x1407f2a30, engine::modes::Destroy_Hero_Clash_Types);
REIMPL_REPLACE(0x1407f2c30, engine::graphics::Shutdown_Lens_Flares);
REIMPL_REPLACE(0x1407f2ca0, (statics::Destroy_Global_Vector<0x140b312c0, 16>));
REIMPL_REPLACE(0x1407f2d80, engine::graphics::Shutdown_Light_Types);
REIMPL_REPLACE(0x1407f3250, ::players::Shutdown_Deferred_Players);
REIMPL_REPLACE(0x1407f37c0, (statics::Destroy_Global_String<0x140b31a08>));
REIMPL_REPLACE(0x1407f3830, (statics::Destroy_Global_String<0x140b319e0>));
REIMPL_REPLACE(0x1407f38a0, (statics::Destroy_Global_String<0x140b319b8>));
REIMPL_REPLACE(0x1407f3910, (statics::Destroy_Global_String<0x140b31990>));
REIMPL_REPLACE(0x1407f3a20, +[] {engine::ai::Release_Galactic_Vector(false);});
REIMPL_REPLACE(0x1407f3a90, +[] {engine::ai::Release_Galactic_Vector(true);});
REIMPL_REPLACE(0x1407f3b90, (statics::Destroy_Global_String<0x140a2bbc0>));
REIMPL_REPLACE(0x1407f3c00, (statics::Destroy_Global_Vector<0x140b31b20, 8>));
REIMPL_REPLACE(0x1407f3dd0, (statics::Destroy_Global_WString<0x140a2bcd0>));
REIMPL_REPLACE(0x1407f3e40, engine::modes::Shutdown_Formation_Retirement_Indices);
REIMPL_REPLACE(0x1407f3eb0, engine::modes::fighter_cells::Shutdown_Placement_Candidates);
REIMPL_REPLACE(0x1407f4090, (statics::Destroy_Global_Vector<0x140b31c70, 12>));
REIMPL_REPLACE(0x1407f4120, (statics::Destroy_Global_Vector<0x140b31c50, 8>));
REIMPL_REPLACE(0x1407f4190, (statics::Destroy_Global_Vector<0x140b31cb0, 12>));
REIMPL_REPLACE(0x1407f4220, (statics::Destroy_Global_Vector<0x140b31c90, 4>));
REIMPL_REPLACE(0x1407f4290, (statics::Destroy_Global_Vector<0x140b31c30, 8>));
REIMPL_REPLACE(0x1407f43a0, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407f43e0, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407f4460, (statics::Destroy_Global_Member_And_Base<0x140b38130, 0x14001e870, 0x140b38100, 0x1407ff8b8>));
REIMPL_REPLACE(0x1407f4490, (statics::Destroy_Global_Member_And_Base<0x140b36c00, 0x14001e870, 0x140b36bd0, 0x1407ff8b8>));
REIMPL_REPLACE(0x1407f44c0, (statics::Destroy_Global_Member_And_Base<0x140b37fd0, 0x14001e870, 0x140b37fa0, 0x1407ff8b8>));
REIMPL_REPLACE(0x1407f44f0, (statics::Destroy_Global_Member_And_Base<0x140b37b58, 0x14001eb00, 0x140b37b30, 0x1407ff8b8>));
REIMPL_REPLACE(0x1407f4520, (statics::Destroy_Global_Member_And_Base<0x140b37f80, 0x14001e870, 0x140b37f50, 0x1407ff8b8>));
REIMPL_REPLACE(0x1407f4550, (statics::Destroy_Global_Member_And_Base<0x140b38080, 0x14001e870, 0x140b38050, 0x1407ff8b8>));
REIMPL_REPLACE(0x1407f4610, (statics::Destroy_Global_Member_And_Base<0x140b387b0, 0x14001e870, 0x140b38780, 0x1407ff8b8>));
REIMPL_REPLACE(0x1407f4640, (statics::Destroy_Global_Member_And_Base<0x140b37e70, 0x14001e870, 0x140b37e40, 0x1407ff8b8>));
REIMPL_REPLACE(0x1407f4670, (statics::Destroy_Global_Member_And_Base<0x140b37c20, 0x14001e870, 0x140b37bf0, 0x1407ff8b8>));
REIMPL_REPLACE(0x1407f46a0, events::Shutdown_Static_Fleet_Event);
REIMPL_REPLACE(0x1407f46e0, (statics::Destroy_Global_Member_And_Base<0x140b38800, 0x14001e870, 0x140b387d0, 0x1407ff8b8>));
REIMPL_REPLACE(0x1407f4710, (statics::Destroy_Global_Member_And_Base<0x140b38290, 0x14001e870, 0x140b38260, 0x1407ff8b8>));
REIMPL_REPLACE(0x1407f4740, (statics::Destroy_Global_Member_And_Base<0x140b38bf0, 0x14001e870, 0x140b38bc0, 0x1407ff8b8>));
REIMPL_REPLACE(0x1407f4770, (statics::Destroy_Global_Member_And_Base<0x140b36f70, 0x14001e870, 0x140b36f40, 0x1407ff8b8>));
REIMPL_REPLACE(0x1407f47a0, (statics::Destroy_Global_Member_And_Base<0x140b371c0, 0x14001e870, 0x140b37190, 0x1407ff8b8>));
REIMPL_REPLACE(0x1407f47d0, (statics::Destroy_Global_Member_And_Base<0x140b37210, 0x14001e870, 0x140b371e0, 0x1407ff8b8>));
REIMPL_REPLACE(0x1407f4880, (statics::Destroy_Global_Member_And_Base<0x140b372d0, 0x14001e870, 0x140b372a0, 0x1407ff8b8>));
REIMPL_REPLACE(0x1407f48b0, (statics::Destroy_Global_Member_And_Base<0x140b37520, 0x14001e870, 0x140b374f0, 0x1407ff8b8>));
REIMPL_REPLACE(0x1407f48e0, (statics::Destroy_Global_Member_And_Base<0x140b38850, 0x14001e870, 0x140b38820, 0x1407ff8b8>));
REIMPL_REPLACE(0x1407f4910, (statics::Destroy_Global_Member_And_Base<0x140b37aa0, 0x14001e870, 0x140b37a70, 0x1407ff8b8>));
REIMPL_REPLACE(0x1407f4940, (statics::Destroy_Global_Member_And_Base<0x140b37bb0, 0x14001e870, 0x140b37b80, 0x1407ff8b8>));
REIMPL_REPLACE(0x1407f4970, (statics::Destroy_Global_Member_And_Base<0x140b38ab0, 0x14001e870, 0x140b38a80, 0x1407ff8b8>));
REIMPL_REPLACE(0x1407f49a0, (statics::Destroy_Global_Member_And_Base<0x140b37580, 0x14001e870, 0x140b37550, 0x1407ff8b8>));
REIMPL_REPLACE(0x1407f49d0, (statics::Destroy_Global_Member_And_Base<0x140b37b10, 0x14001e870, 0x140b37ae0, 0x1407ff8b8>));
REIMPL_REPLACE(0x1407f4a00, (statics::Destroy_Global_Member_And_Base<0x140b37690, 0x14001e870, 0x140b37660, 0x1407ff8b8>));
REIMPL_REPLACE(0x1407f4a30, (statics::Destroy_Global_Member_And_Base<0x140b38ba0, 0x14001e870, 0x140b38b70, 0x1407ff8b8>));
REIMPL_REPLACE(0x1407f4a60, (statics::Destroy_Global_Member_And_Base<0x140b37ec0, 0x14001e870, 0x140b37e90, 0x1407ff8b8>));
REIMPL_REPLACE(0x1407f4ac0, (statics::Destroy_Global_Member_And_Base<0x140b381f0, 0x14001e870, 0x140b381c0, 0x1407ff8b8>));
REIMPL_REPLACE(0x1407f4af0, (statics::Destroy_Global_Member_And_Base<0x140b376f0, 0x14001e870, 0x140b376c0, 0x1407ff8b8>));
REIMPL_REPLACE(0x1407f4b20, (statics::Destroy_Global_Member_And_Base<0x140b380d0, 0x14001e870, 0x140b380a0, 0x1407ff8b8>));
REIMPL_REPLACE(0x1407f4bc0, (statics::Destroy_Global_Member_And_Base<0x140b37f10, 0x14001e870, 0x140b37ee0, 0x1407ff8b8>));
REIMPL_REPLACE(0x1407f4bf0, (statics::Destroy_Global_Member_And_Base<0x140b38030, 0x14001e870, 0x140b38000, 0x1407ff8b8>));
REIMPL_REPLACE(0x1407f4c20, (statics::Destroy_Global_Member_And_Base<0x140b375e0, 0x14001e870, 0x140b375b0, 0x1407ff8b8>));
REIMPL_REPLACE(0x1407f4c50, (statics::Destroy_Global_Member_And_Base<0x140b37640, 0x14001e870, 0x140b37610, 0x1407ff8b8>));
REIMPL_REPLACE(0x1407f4c80, (statics::Destroy_Global_Member_And_Base<0x140b382e0, 0x14001e870, 0x140b382b0, 0x1407ff8b8>));
REIMPL_REPLACE(0x1407f4cb0, (statics::Destroy_Global_Member_And_Base<0x140b38540, 0x14001e870, 0x140b38510, 0x1407ff8b8>));
REIMPL_REPLACE(0x1407f4ce0, (statics::Destroy_Global_Member_And_Base<0x140b38240, 0x14001e870, 0x140b38210, 0x1407ff8b8>));
REIMPL_REPLACE(0x1407f4d20, (statics::Destroy_Global_Member_And_Base<0x140b38b20, 0x14001e870, 0x140b38af0, 0x1407ff8b8>));
REIMPL_REPLACE(0x1407f4e00, (statics::Destroy_Global_String<0x140a43640>));
REIMPL_REPLACE(0x1407f4e70, (statics::Destroy_Global_String<0x140a43660>));
REIMPL_REPLACE(0x1407f5170, (statics::Destroy_Global_Vector_Class<0x140a43688, 0x140800488>));
REIMPL_REPLACE(0x1407f5200, engine::production::Clear_Pending_Records);
REIMPL_REPLACE(0x1407f5270, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407f52b0, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407f52f0, (statics::Destroy_Global_Vector<0x140b39390, 8>));
REIMPL_REPLACE(0x1407f5360, (statics::Destroy_Global_Vector<0x140b393b0, 8>));
REIMPL_REPLACE(0x1407f53d0, (statics::Destroy_Global_Vector_Class<0x140a43b28, 0x140800488>));
REIMPL_REPLACE(0x1407f5440, (statics::Destroy_Global_Vector_Class<0x140a43b40, 0x140800488>));
REIMPL_REPLACE(0x1407f54c0, gameobject::Clear_Deployment_Objects_Scratch);
REIMPL_REPLACE(0x1407f5660, (statics::Destroy_Global_Vector<0x140b39538, 8>));
// 7f56d0: owned named-state scratch string cleanup in named_state_loading.cpp.
REIMPL_REPLACE(0x1407f5790, (statics::Destroy_Global_WString<0x140a43ff0>));
REIMPL_REPLACE(0x1407f5800, (statics::Destroy_Global_WString<0x140a43fd0>));
REIMPL_REPLACE(0x1407f5970, engine::modes::Shutdown_Moving_Target_Candidates);
REIMPL_REPLACE(0x1407f5a00, (statics::Destroy_Global_WString<0x140a44148>));
REIMPL_REPLACE(0x1407f5a70, (statics::Destroy_Global_WString<0x140a44128>));
REIMPL_REPLACE(0x1407f5ae0, (statics::Destroy_Global_WString<0x140a44188>));
REIMPL_REPLACE(0x1407f5b50, (statics::Destroy_Global_WString<0x140a44168>));
REIMPL_REPLACE(0x1407f5ca0, engine::ai::Clear_Perception_Selector_Entry<0x140b39750>);
REIMPL_REPLACE(0x1407f5d10, (engine::ai::Destroy_Perception_Parameters_Entry<engine::ai::Perception_Parameter_List::Object_Mode>));
REIMPL_REPLACE(0x1407f5d80, (statics::Destroy_Global_Vector<0x140b39790, 8>));
REIMPL_REPLACE(0x1407f5df0, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407f5e30, (statics::Destroy_Global_String<0x140a44220>));
REIMPL_REPLACE(0x1407f5ea0, (statics::Destroy_Global_String<0x140a44200>));
REIMPL_REPLACE(0x1407f5f10, (statics::Destroy_Global_String<0x140a44240>));
REIMPL_REPLACE(0x1407f5f80, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407f5fc0, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407f6000, (statics::Destroy_Global_Vector<0x140b39810, 4>));
REIMPL_REPLACE(0x1407f6080, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407f60c0, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
// Personality scratch-vector cleanup is owned by ai/personality_manager.cpp.
REIMPL_REPLACE(0x1407f61e0, (statics::Destroy_Global_Vector<0x140b39840, 8>));
REIMPL_REPLACE(0x1407f6250, (statics::Destroy_Global_Vector<0x140b39880, 8>));
REIMPL_REPLACE(0x1407f62c0, (statics::Destroy_Global_Vector_Class<0x140a442a8, 0x140800488>));
REIMPL_REPLACE(0x1407f6330, (statics::Destroy_Global_WString<0x140a44358>));
REIMPL_REPLACE(0x1407f63a0, (statics::Destroy_Global_WString<0x140a44338>));
REIMPL_REPLACE(0x1407f6500, (statics::Destroy_Global_Vector<0x140b39b10, 4>));
REIMPL_REPLACE(0x1407f6570, engine::ai::Clear_Perception_Selector_Entry<0x140b39af0>);
REIMPL_REPLACE(0x1407f65e0, engine::ai::Clear_Perception_Selector_Entry<0x140b39ab0>);
REIMPL_REPLACE(0x1407f6650, (statics::Destroy_Global_Vector<0x140b39a70, 4>));
REIMPL_REPLACE(0x1407f66c0, engine::ai::Clear_Perception_Name_Scratch_Entry<0x140b39bd0>);
REIMPL_REPLACE(0x1407f67b0, engine::ai::Clear_Perception_Name_Scratch_Entry<0x140b39bf0>);
REIMPL_REPLACE(0x1407f68a0, (statics::Destroy_Global_Vector<0x140b39b30, 4>));
REIMPL_REPLACE(0x1407f6910, (statics::Destroy_Global_Vector<0x140b39a50, 4>));
REIMPL_REPLACE(0x1407f6980, engine::ai::Clear_Perception_Selector_Entry<0x140b39ad0>);
REIMPL_REPLACE(0x1407f69f0, (statics::Destroy_Global_Vector<0x140b39a90, 4>));
REIMPL_REPLACE(0x1407f6a60, engine::ai::Clear_Perception_Type_Scratch_Entry<0x140b39c30>);
REIMPL_REPLACE(0x1407f6ad0, engine::ai::Clear_Script_Type_Names_Scratch);
REIMPL_REPLACE(0x1407f6bc0, engine::ai::Clear_Perception_Name_Scratch_Entry<0x140b39b70>);
REIMPL_REPLACE(0x1407f6cb0, engine::ai::Clear_Perception_Name_Scratch_Entry<0x140b39bb0>);
REIMPL_REPLACE(0x1407f6da0, (statics::Destroy_Global_Vector<0x140b39b50, 4>));
REIMPL_REPLACE(0x1407f6e10, engine::ai::Clear_Perception_Selector_Entry<0x140b39b90>);
REIMPL_REPLACE(0x1407f6e80, engine::ai::Clear_Perception_Name_Scratch_Entry<0x140b39c10>);
REIMPL_REPLACE(0x1407f6f70, engine::ai::Clear_Script_Type_Values_Scratch);
REIMPL_REPLACE(0x1407f6fe0, engine::ai::Clear_Travel_Distances);
REIMPL_REPLACE(0x1407f7010, engine::ai::Clear_Travel_Hops);
REIMPL_REPLACE(0x1407f7040, engine::ai::Clear_Travel_Costs);
REIMPL_REPLACE(0x1407f7100, engine::ai::Clear_Perception_Refresh_Scratch);
REIMPL_REPLACE(0x1407f7170, engine::ai::Clear_Perception_Selector_Entry<0x140b39d70>);
REIMPL_REPLACE(0x1407f71e0, engine::ai::Clear_Perception_Selector_Entry<0x140b39ff0>);
REIMPL_REPLACE(0x1407f7250, engine::ai::Clear_Perception_Selector_Entry<0x140b39f30>);
REIMPL_REPLACE(0x1407f72c0, engine::ai::Clear_Perception_Selector_Entry<0x140b39f10>);
REIMPL_REPLACE(0x1407f7330, engine::ai::Clear_Perception_Selector_Entry<0x140b39fb0>);
REIMPL_REPLACE(0x1407f73a0, engine::ai::Clear_Perception_Selector_Entry<0x140b39dd0>);
REIMPL_REPLACE(0x1407f7410, engine::ai::Clear_Perception_Selector_Entry<0x140b3a030>);
REIMPL_REPLACE(0x1407f7480, engine::ai::Clear_Perception_Selector_Entry<0x140b39ef0>);
REIMPL_REPLACE(0x1407f74f0, engine::ai::Clear_Perception_Selector_Entry<0x140b39f50>);
REIMPL_REPLACE(0x1407f7560, engine::ai::Clear_Perception_Selector_Entry<0x140b39db0>);
REIMPL_REPLACE(0x1407f75d0, engine::ai::Clear_Perception_Selector_Entry<0x140b3a050>);
REIMPL_REPLACE(0x1407f7640, engine::ai::Clear_Perception_Selector_Entry<0x140b3a090>);
REIMPL_REPLACE(0x1407f76b0, engine::ai::Clear_Perception_Selector_Entry<0x140b39f70>);
REIMPL_REPLACE(0x1407f7720, engine::ai::Clear_Perception_Selector_Entry<0x140b39fd0>);
REIMPL_REPLACE(0x1407f7790, (engine::ai::Destroy_Perception_Parameters_Entry<engine::ai::Perception_Parameter_List::Ratio_Denominator>));
REIMPL_REPLACE(0x1407f7800, engine::ai::Clear_Perception_Selector_Entry<0x140b39e50>);
REIMPL_REPLACE(0x1407f7870, engine::ai::Clear_Perception_Selector_Entry<0x140b39df0>);
REIMPL_REPLACE(0x1407f78e0, engine::ai::Clear_Perception_Selector_Entry<0x140b39e10>);
REIMPL_REPLACE(0x1407f7950, (engine::ai::Destroy_Perception_Parameters_Entry<engine::ai::Perception_Parameter_List::Ratio_Numerator>));
REIMPL_REPLACE(0x1407f79c0, engine::ai::Clear_Perception_Selector_Entry<0x140b39e30>);
REIMPL_REPLACE(0x1407f7a30, engine::ai::Clear_Perception_Selector_Entry<0x140b39e90>);
REIMPL_REPLACE(0x1407f7aa0, engine::ai::Clear_Perception_Selector_Entry<0x140b39f90>);
REIMPL_REPLACE(0x1407f7b10, engine::ai::Clear_Perception_Selector_Entry<0x140b39e70>);
REIMPL_REPLACE(0x1407f7b80, engine::ai::Clear_Perception_Selector_Entry<0x140b3a010>);
REIMPL_REPLACE(0x1407f7bf0, engine::ai::Clear_Perception_Selector_Entry<0x140b39d90>);
REIMPL_REPLACE(0x1407f7c60, engine::ai::Clear_Perception_Selector_Entry<0x140b3a070>);
REIMPL_REPLACE(0x1407f7cd0, engine::ai::Clear_Perception_Name_Scratch_Entry<0x140b3a0b0>);
REIMPL_REPLACE(0x1407f7dc0, engine::ai::Clear_Perception_Name_Scratch_Entry<0x140b3a0d0>);
REIMPL_REPLACE(0x1407f7eb0, engine::ai::Clear_Required_Unit_Types_Scratch);
REIMPL_REPLACE(0x1407f7f40, (statics::Destroy_Global_Vector<0x140b3a1a0, 4>));
REIMPL_REPLACE(0x1407f7fe0, (statics::Destroy_Global_Vector<0x140b3a1c0, 4>));
REIMPL_REPLACE(0x1407f8130, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407f8170, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407f81b0, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407f81f0, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407f8230, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407f8270, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407f82b0, (engine::ai::Destroy_Perception_Parameters_Entry<engine::ai::Perception_Parameter_List::Lua_Bit_Results>));
REIMPL_REPLACE(0x1407f8320, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407f8360, collision::Shutdown_Nearest_Space_Field_Ids);
REIMPL_REPLACE(0x1407f83d0, (statics::Destroy_Global_Vector<0x140b3a2d0, 12>));
REIMPL_REPLACE(0x1407f8460, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407f84a0, (statics::Destroy_Global_Vector<0x140b3a2e8, 8>));
REIMPL_REPLACE(0x1407f8510, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407f8550, collision::Shutdown_Static_Query_Ids);
REIMPL_REPLACE(0x1407f85c0, collision::Shutdown_Asteroid_Field_Objects);
REIMPL_REPLACE(0x1407f8630, collision::Shutdown_Ion_Storm_Objects);
REIMPL_REPLACE(0x1407f86a0, collision::Shutdown_Nebula_Objects);
REIMPL_REPLACE(0x1407f8710, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407f8750, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407f8790, (statics::Destroy_Global_Vector<0x140b3a3d8, 4>));
REIMPL_REPLACE(0x1407f8800, (statics::Destroy_Global_Vector<0x140b3a3b8, 8>));
REIMPL_REPLACE(0x1407f8870, (statics::Destroy_Global_Vector<0x140b3a3f8, 4>));
REIMPL_REPLACE(0x1407f88e0, (statics::Destroy_Global_Vector<0x140b3a398, 8>));
REIMPL_REPLACE(0x1407f8950, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407f8990, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407f89d0, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407f8a10, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407f8a50, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407f8a90, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407f8bc0, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407f8c00, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407f93d0, engine::ai::Clear_Group_Visited_Scratch);
REIMPL_REPLACE(0x1407f9590, engine::ai::Clear_Owner_Unit_Ids_Scratch);
REIMPL_REPLACE(0x1407f9600, engine::ai::Clear_Matching_Group_Pairs_Scratch);
REIMPL_REPLACE(0x1407f9670, engine::ai::Clear_Group_Objects_Scratch);
REIMPL_REPLACE(0x1407f96e0, engine::ai::Clear_Key_Groups_Scratch);
REIMPL_REPLACE(0x1407f9750, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407f9790, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407f97d0, (statics::Destroy_Global_Vector<0x140b3a890, 8>));
REIMPL_REPLACE(0x1407f9840, (statics::Destroy_Global_Vector<0x140b3a8b0, 8>));
REIMPL_REPLACE(0x1407f98b0, (statics::Destroy_Global_Vector<0x140b3a850, 8>));
REIMPL_REPLACE(0x1407f9920, (statics::Destroy_Global_Vector<0x140b3a870, 8>));
REIMPL_REPLACE(0x1407f9990, (statics::Destroy_Global_Vector<0x140b3a810, 4>));
REIMPL_REPLACE(0x1407f9a00, (statics::Destroy_Global_Vector<0x140b3a830, 4>));
REIMPL_REPLACE(0x1407f9a70, engine::ai::Clear_Perception_Name_Scratch_Entry<0x140b3ab40>);
REIMPL_REPLACE(0x1407f9b60, engine::ai::Clear_Perception_Name_Scratch_Entry<0x140b3ab20>);
REIMPL_REPLACE(0x1407f9c50, (engine::ai::Destroy_Perception_Parameters_Entry<engine::ai::Perception_Parameter_List::Weighted_First_Denominator>));
REIMPL_REPLACE(0x1407f9cc0, engine::ai::Clear_Perception_Selector_Entry<0x140b3aa20>);
REIMPL_REPLACE(0x1407f9d30, engine::ai::Clear_Perception_Selector_Entry<0x140b3aa00>);
REIMPL_REPLACE(0x1407f9da0, (engine::ai::Destroy_Perception_Parameters_Entry<engine::ai::Perception_Parameter_List::Weighted_Second_Denominator>));
REIMPL_REPLACE(0x1407f9e10, engine::ai::Clear_Perception_Selector_Entry<0x140b3aa40>);
REIMPL_REPLACE(0x1407f9e80, engine::ai::Clear_Perception_Selector_Entry<0x140b3ab00>);
REIMPL_REPLACE(0x1407f9ef0, engine::ai::Clear_Perception_Selector_Entry<0x140b3a9e0>);
REIMPL_REPLACE(0x1407f9f60, engine::ai::Clear_Perception_Selector_Entry<0x140b3aae0>);
REIMPL_REPLACE(0x1407f9fd0, engine::ai::Clear_Perception_Category_Scratch);
REIMPL_REPLACE(0x1407fa040, engine::ai::Clear_Perception_Mask_Scratch_Entry<0x140b3abc0>);
REIMPL_REPLACE(0x1407fa0b0, engine::ai::Clear_Perception_Name_Scratch_Entry<0x140b3ab60>);
REIMPL_REPLACE(0x1407fa1a0, engine::ai::Clear_Perception_Name_Scratch_Entry<0x140b3aba0>);
REIMPL_REPLACE(0x1407fa290, engine::ai::Clear_Perception_Selector_Entry<0x140b3abe0>);
REIMPL_REPLACE(0x1407fa300, (engine::ai::Destroy_Perception_Parameters_Entry<engine::ai::Perception_Parameter_List::Weighted_Group>));
REIMPL_REPLACE(0x1407fa370, engine::ai::Clear_Perception_Selector_Entry<0x140b3aa60>);
REIMPL_REPLACE(0x1407fa3e0, engine::ai::Clear_Perception_Name_Scratch_Entry<0x140b3ac70>);
REIMPL_REPLACE(0x1407fa4d0, engine::ai::Clear_Perception_Selector_Entry<0x140b3ad30>);
REIMPL_REPLACE(0x1407fa540, (engine::ai::Destroy_Perception_Parameters_Entry<engine::ai::Perception_Parameter_List::Contained_Objects>));
REIMPL_REPLACE(0x1407fa5b0, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407fa5f0, (statics::Destroy_Global_Vector<0x140b3ad98, 4>));
REIMPL_REPLACE(0x1407fa660, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407fa6a0, (statics::Destroy_Global_Vector<0x140b3ae00, 12>));
REIMPL_REPLACE(0x1407fa730, (statics::Destroy_Global_Vector<0x140b3ae40, 12>));
REIMPL_REPLACE(0x1407fa7c0, (statics::Destroy_Global_Vector<0x140b3ade0, 8>));
REIMPL_REPLACE(0x1407fa830, (statics::Destroy_Global_Vector<0x140b3ae20, 8>));
REIMPL_REPLACE(0x1407fa8a0, (statics::Destroy_Global_Vector<0x140b3ae60, 8>));
REIMPL_REPLACE(0x1407fa910, (statics::Destroy_Global_Vector<0x140b3adc0, 8>));
REIMPL_REPLACE(0x1407fa990, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407fa9d0, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407faa10, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407faa50, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407faa90, engine::ai::Clear_Perception_Selector_Entry<0x140b3aee8>);
REIMPL_REPLACE(0x1407fab00, engine::ai::Clear_Perception_Selector_Entry<0x140b3af68>);
REIMPL_REPLACE(0x1407fab70,engine::ai::Destroy_Area_Match_Keys);
REIMPL_REPLACE(0x1407fac50, engine::ai::Clear_Perception_Selector_Entry<0x140b3af28>);
REIMPL_REPLACE(0x1407fad30, engine::ai::Clear_Perception_Selector_Entry<0x140b3af08>);
REIMPL_REPLACE(0x1407fada0, engine::ai::Clear_Perception_Selector_Entry<0x140b3af48>);
REIMPL_REPLACE(0x1407fae10, engine::ai::Clear_Perception_Selector_Entry<0x140b3af88>);
REIMPL_REPLACE(0x1407fae80, engine::ai::Clear_Perception_Name_Scratch_Entry<0x140b3afe8>);
REIMPL_REPLACE(0x1407faf70, engine::ai::Clear_Perception_Type_Scratch_Entry<0x140b3b008>);
REIMPL_REPLACE(0x1407fafe0,engine::ai::Destroy_Area_Match_Strings);
REIMPL_REPLACE(0x1407fb2a0, (engine::ai::Clear_Perception_Dword_Scratch_Entry<0x140b3b0e8>));
REIMPL_REPLACE(0x1407fb310, (engine::ai::Clear_Perception_Dword_Scratch_Entry<0x140b3b108>));
REIMPL_REPLACE(0x1407fb3f0, (statics::Destroy_Global_Vector<0x140b3b148, 4>));
REIMPL_REPLACE(0x1407fb460, (statics::Destroy_Global_Vector<0x140b3b128, 4>));
REIMPL_REPLACE(0x1407fb5c0, engine::ai::Clear_Perception_Name_Scratch_Entry<0x140b3b1a8>);
REIMPL_REPLACE(0x1407fb6b0, engine::ai::Clear_Perception_Selector_Entry<0x140b3b288>);
REIMPL_REPLACE(0x1407fb720, (engine::ai::Clear_Perception_Type_Scratch_Entry<0x140b3b328>));
REIMPL_REPLACE(0x1407fb800, engine::ai::Clear_Perception_Selector_Entry<0x140b3b228>);
REIMPL_REPLACE(0x1407fb8e0, engine::ai::Clear_Perception_Selector_Entry<0x140b3b248>);
REIMPL_REPLACE(0x1407fb950, engine::ai::Clear_Perception_Selector_Entry<0x140b3b268>);
REIMPL_REPLACE(0x1407fb9c0, (engine::ai::Clear_Perception_Type_Scratch_Entry<0x140b3b2e8>));
REIMPL_REPLACE(0x1407fba30, engine::ai::Clear_Perception_Name_Scratch_Entry<0x140b3b368>);
REIMPL_REPLACE(0x1407fbb20, (engine::ai::Clear_Perception_Name_Scratch_Entry<0x140b3b308>));
REIMPL_REPLACE(0x1407fbc10, engine::ai::Clear_Perception_Name_Scratch_Entry<0x140b3b348>);
REIMPL_REPLACE(0x1407fbd00, engine::ai::Clear_Perception_Type_Scratch_Entry<0x140b3b388>);
REIMPL_REPLACE(0x1407fbd70, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407fbdb0, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407fbdf0, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407fbe30, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407fbe70, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407fbeb0, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407fbef0, (statics::Destroy_Global_String_Vector<0x140b3b430>));
REIMPL_REPLACE(0x1407fbfe0, (statics::Destroy_Global_String_Vector<0x140b3b450>));
REIMPL_REPLACE(0x1407fc1c0, (statics::Destroy_Global_Vector<0x140b3cc38, 8>));
REIMPL_REPLACE(0x1407fc230, (statics::Destroy_Global_Vector<0x140b3cc90, 8>));
REIMPL_REPLACE(0x1407fc2a0, engine::graphics::Release_Lens_Flare_Queue);
REIMPL_REPLACE(0x1407fc310, (statics::Destroy_Global_Vector_Class_Array<0x140a45ce8, 0x1408feaa0, 0x140478b80>));
REIMPL_REPLACE(0x1407fc380, (statics::Destroy_Global_Vector_Class_Array<0x140a45d00, 0x1408feaa0, 0x140478b80>));
REIMPL_REPLACE(0x1407fc3f0, (statics::Delete_Global_Pointer<0x140b09e08, 0x14007b260, 0x40>));
REIMPL_REPLACE(0x1407fc430, leaf::Destroy_Plane_Clip_Workspace_ACJ);
REIMPL_REPLACE(0x1407abcd0, (statics::Call_Other_Slot<27>));
REIMPL_REPLACE(0x1407abcf0, (statics::Call_Other_Slot<28>));
REIMPL_REPLACE(0x140012080, (statics::Initialize_Global_Float_Product<0x140a617a0, 0x1408007e4, 0x1408007e8>));
REIMPL_REPLACE(0x1400125e0, (statics::Initialize_Global_From_Constant13<0x140a10bc0, 0x1407e7590>));
REIMPL_REPLACE(0x1400126e0, (statics::Initialize_Global_From_Constant13<0x140a10ce0, 0x1407e77d0>));
REIMPL_REPLACE(0x140013ce0, engine::ui::Initialize_Listbox_Text_Gap);
REIMPL_REPLACE(0x140013ec0, engine::ui::Initialize_Radio_Caption_Gap);
REIMPL_REPLACE(0x1400183f0, engine::pathfinding::Initialize_Path_Sample_Interval);
REIMPL_REPLACE(0x14001b750, (statics::Initialize_Global_Float_Product<0x140b39908, 0x140866870, 0x140816894>));
REIMPL_REPLACE(0x14001b770, (statics::Initialize_Global_Float_Product<0x140b39914, 0x140866870, 0x14080457c>));
REIMPL_REPLACE(0x14001b790, (statics::Initialize_Global_Float_Product<0x140b3990c, 0x140866870, 0x140816894>));
REIMPL_REPLACE(0x14001b7b0, (statics::Initialize_Global_Float_Product<0x140b398fc, 0x140866870, 0x1408007e4>));
REIMPL_REPLACE(0x14001b7d0, (statics::Initialize_Global_Float_Product<0x140b39910, 0x140866870, 0x1408007e4>));
REIMPL_REPLACE(0x14001b7f0, (statics::Initialize_Global_Float_Product<0x140b39904, 0x140866870, 0x1408007e4>));
REIMPL_REPLACE(0x14001b810, (statics::Initialize_Global_Float_Product<0x140b39900, 0x140866870, 0x1408007e0>));
REIMPL_REPLACE(0x14001b840, (statics::Initialize_Global_Float_Product<0x140b3992c, 0x140866870, 0x140816894>));
REIMPL_REPLACE(0x14001b890, (statics::Initialize_Global_Float_Product<0x140b3993c, 0x140866870, 0x140816894>));
REIMPL_REPLACE(0x14001b8b0, (statics::Initialize_Global_Float_Product<0x140b39940, 0x140866870, 0x140816894>));
REIMPL_REPLACE(0x14001b8d0, (statics::Initialize_Global_Float_Product<0x140b39944, 0x140866870, 0x140816894>));
REIMPL_REPLACE(0x14001b8f0, (statics::Initialize_Global_Float_Product<0x140b39938, 0x140866870, 0x140816894>));
REIMPL_REPLACE(0x14001b910, (statics::Initialize_Global_Float_Product<0x140b39948, 0x140866870, 0x1408007e4>));
REIMPL_REPLACE(0x14001b930, (statics::Initialize_Global_Float_Product<0x140b39934, 0x140866870, 0x1408007e0>));
REIMPL_REPLACE(0x14001b950, (statics::Initialize_Global_Float_Product<0x140b39950, 0x140866870, 0x1408007d8>));
REIMPL_REPLACE(0x14001b970, (statics::Initialize_Global_Float_Product<0x140b3994c, 0x140866870, 0x1408007e4>));
REIMPL_REPLACE(0x14001b990, (statics::Initialize_Global_Float_Product<0x140b39954, 0x140866870, 0x1408007e0>));
REIMPL_REPLACE(0x14001b9b0, (statics::Initialize_Global_Float_Product<0x140b39958, 0x140866870, 0x1408007e4>));
REIMPL_REPLACE(0x140037210, (Forward_With_Targeting_HUD< 0x14003a0e0>));
REIMPL_REPLACE(0x140037470, (Forward_With_Targeting_HUD< 0x14003a8a0>));
REIMPL_REPLACE(0x1400381e0, (Forward_With_Targeting_HUD< 0x140038720>));
REIMPL_REPLACE(0x14010c070, (statics::Field_Greater<0x34>));
REIMPL_REPLACE(0x14010c080, (statics::Field_Greater<0x38>));
REIMPL_REPLACE(0x14010c090, (statics::Field_Greater<0x3c>));
REIMPL_REPLACE(0x14010c0d0, (statics::Field_Greater<0x68>));
REIMPL_REPLACE(0x14010c1b0, (statics::Field_Greater<0x110>));
REIMPL_REPLACE(0x14010c1f0, (statics::Field_Less<0x34>));
REIMPL_REPLACE(0x14010c200, (statics::Field_Less<0x38>));
REIMPL_REPLACE(0x14010c210, (statics::Field_Less<0x3c>));
REIMPL_REPLACE(0x14010c250, (statics::Field_Less<0x68>));
REIMPL_REPLACE(0x1407f4310, (statics::Call_With_Global_If_Set<0x140b31d00, 0x140769c94>));
REIMPL_REPLACE(0x1407f4330, (statics::Call_With_Global_If_Set<0x140b31d18, 0x140769c94>));
REIMPL_REPLACE(0x1407f4370, (statics::Call_With_Global_If_Set<0x140b31ce8, 0x140769c94>));

namespace engine::modes {
using Ability_Factory = void*(*)();
Ability_Factory Existing_Ability_Factory(std::uintptr_t identity){switch(identity){
 case 0x14068a020:return engine::abilities::New_Absorb_Blaster;
 case 0x14068a050:return engine::abilities::New_Arc_Sweep;
 case 0x14068a0b0:return statics::Allocate_And_Construct<0x180, 0x1406ef7b0>;
 case 0x14068a0e0:return engine::abilities::New_Base_Power;
 case 0x14068a110:return engine::abilities::New_Battlefield_Modifier;
 case 0x14068a1d0:return engine::abilities::New_Bounty_On_Faction;
 case 0x14068a230:return engine::abilities::New_Cable_Attack;
 case 0x14068a260:return statics::Allocate_And_Construct<0x178, 0x1406f3f20>;
 case 0x14068a2c0:return engine::abilities::New_Combat_Bonus;
 case 0x14068a2f0:return engine::abilities::New_Concentrate_Fire;
 case 0x14068a380:return engine::abilities::New_Corruption;
 case 0x14068a320:return statics::Allocate_And_Construct<0x180, 0x1406f6080>;
 case 0x14068a3b0:return statics::Allocate_And_Construct<0x1b8, 0x1406f6500>;
 case 0x14068a3e0:return statics::Allocate_And_Construct<0x188, 0x1406f6ab0>;
 case 0x14068a440:return engine::abilities::New_Earthquake;
 case 0x14068a470:return engine::abilities::New_Eat_Attack;
 case 0x14068a4a0:return statics::Allocate_And_Construct<0x178, 0x1406f8b80>;
 case 0x14068a500:return engine::abilities::New_Enable_Radar;
 case 0x14068a4d0:return engine::abilities::New_Enable_Ability;
 case 0x14068a530:return engine::abilities::New_Energy_Weapon;
 case 0x14068a560:return engine::abilities::New_Enhance_Defense;
 case 0x14068a590:return engine::abilities::New_Find_Weakness;
 case 0x14068a620:return engine::abilities::New_Force_Healing;
 case 0x14068a650:return engine::abilities::New_Lightning;
 case 0x14068a6b0:return engine::abilities::New_Telekinesis;
 case 0x14068a6e0:return engine::abilities::New_Force_Whirlwind;
 case 0x14068a710:return engine::abilities::New_Galactic_Sabotage;
 case 0x14068a740:return engine::abilities::New_Galactic_Stealth;
 case 0x14068a770:return engine::abilities::New_Galaxy_Upgrade;
 case 0x14068a7a0:return engine::abilities::New_Garrison_Upgrade;
 case 0x14068a7d0:return engine::abilities::New_Generic_Attack;
 case 0x14068a800:return engine::abilities::New_Grenade_Attack;
 case 0x14068a830:return engine::abilities::New_Hack;
 case 0x14068a890:return statics::Allocate_And_Construct<0x188, 0x1407021f0>;
 case 0x14068a8c0:return engine::abilities::New_Hero_Protection;
 case 0x14068a8f0:return engine::abilities::New_Income_Stream;
 case 0x14068a920:return engine::abilities::New_Income_Mod;
 case 0x14068a980:return engine::abilities::New_Ion_Cannon;
 case 0x14068aa10:return engine::abilities::New_Lucky_Shot;
 case 0x14068aa40:return engine::abilities::New_Maximum_Firepower;
 case 0x14068aaa0:return engine::abilities::New_Neutralize;
 case 0x14068ab00:return engine::abilities::New_Personal_Flame;
 case 0x14068ab30:return engine::abilities::New_Planet_Destruction;
 case 0x14068ab60:return engine::abilities::New_Planet_Bonus;
 case 0x14068ab90:return engine::abilities::New_Planet_Gambling;
 case 0x14068abc0:return statics::Allocate_And_Construct<0x180, 0x1407089d0>;
 case 0x14068abf0:return engine::abilities::New_Control_Protection;
 case 0x14068ac20:return engine::abilities::New_Transition_Bonus;
 case 0x14068acb0:return engine::abilities::New_Redirect_Blaster;
 case 0x14068ace0:return engine::abilities::New_Reduce_Price;
 case 0x14068ad10:return engine::abilities::New_Reduce_Time;
 case 0x14068ad40:return engine::abilities::New_Tech_Price;
 case 0x14068ada0:return engine::abilities::New_Remove_Corruption;
 case 0x14068add0:return engine::abilities::New_Repair;
 case 0x14068ae00:return engine::abilities::New_Retreat_Prevention;
 case 0x14068ae30:return statics::Allocate_And_Construct<0x180, 0x14070d580>;
 case 0x14068ae90:return statics::Allocate_And_Construct<0x188, 0x14070dbb0>;
 case 0x14068af20:return engine::abilities::New_Siphon_Credits;
 case 0x14068af50:return engine::abilities::New_Slicer;
 case 0x14068b010:return engine::abilities::New_Starbase_Upgrade;
 case 0x14068b100:return engine::abilities::New_System_Spy;
 case 0x14068b160:return engine::abilities::New_Tractor_Beam;
 case 0x14068b190:return engine::abilities::New_Vehicle_Thief;
 case 0x14068b1c0:return engine::abilities::New_Weatherproof;
 case 0x14068a080:return New_Attack_Action;
 case 0x14068aa70:return New_Move_Action;
 case 0x14068afb0:return New_Special_Action;
 case 0x14068afe0:return engine::abilities::New_Unit_Ability;
 case 0x14068b040:return engine::abilities::New_Stealth;
 case 0x14068a170:return engine::abilities::New_Black_Market;
 case 0x14068b070:return engine::abilities::New_Stun;
 case 0x14068ac80:return engine::abilities::New_Radioactive_Contaminate;
 case 0x14068a140:return engine::abilities::New_Berserker;
 case 0x14068a680:return engine::abilities::New_Force_Sight;
 case 0x14068ae60:return engine::abilities::New_Saber_Throw;
 case 0x14068a5c0:return engine::abilities::New_Force_Cloak;
 case 0x14068b0d0:return engine::abilities::New_Super_Laser;
 case 0x14068a9b0:return engine::abilities::New_Laser_Defense;
 case 0x14068a5f0:return engine::abilities::New_Force_Confuse;
 case 0x14068a9e0:return engine::abilities::New_Leech_Shields;
 case 0x14068b130:return engine::abilities::New_Tactical_Bribe;
 case 0x14068a290:return engine::abilities::New_Cluster_Bomb;
 case 0x14068a860:return engine::abilities::New_Hack_Super_Weapon;
 case 0x14068aec0:return engine::abilities::New_Sensor_Jamming;
 case 0x14068ad70:return engine::abilities::New_Remote_Bomb;
 case 0x14068a950:return engine::abilities::New_Infection;
 case 0x14068ac50:return engine::abilities::New_Proximity_Mines;
 case 0x14068a410:return engine::abilities::New_Drain_Life;
 case 0x14068a1a0:return engine::abilities::New_Blast;
 case 0x14068a200:return engine::abilities::New_Buzz_Droids;
 case 0x14068aef0:return engine::abilities::New_Shield_Flare;
 case 0x14068b0a0:return engine::abilities::New_Summon;
 case 0x14068a350:return engine::abilities::New_Corrupt_Systems;
 case 0x14068af80:return engine::abilities::New_Spawn;
 case 0x14068aad0:return engine::abilities::New_Permanent_Weapon_Swap;
 default:throw std::logic_error("Unknown explicit ability factory identity");
}}
}

namespace engine::abilities {void Set_Retreat_State(void* self,void* object){statics::Set_Byte_Of_Member<0x100,0x9a,1>(self,static_cast<std::uint8_t*>(object));}}

namespace engine::graphics {
std::int32_t Geometry_Triangle_Count(const void* geometry) {
    return statics::Field_Or_Zero<0x24>(static_cast<const std::uint8_t*>(geometry));
}
}

namespace engine::modes {
void* Mode_At(const void* manager, std::int32_t index) {
    return statics::Pointer_Element_Or_Null<0x48>(static_cast<const std::uint8_t*>(manager), index);
}
}
namespace gameobject {
std::int32_t Hardpoint_Count(const void* object) {
    return statics::Field_Of_Member_Or_Zero<0x2d0, 0x10>(static_cast<const std::uint8_t*>(object));
}
}

namespace engine::ai {
bool Galactic_Player_Callback_667f70(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>((statics::Forward_With_Two_Perception_Tokens<0x14066a730, 0x140a43d2c, 0x140a43d4c>)(reinterpret_cast<std::uint64_t>(p),reinterpret_cast<std::uint64_t>(in),reinterpret_cast<std::uint64_t>(out)))!=0;}
bool Galactic_Player_Callback_667f90(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>((statics::Forward_With_Two_Perception_Tokens<0x14066a730, 0x140a43d2c, 0x140a43d50>)(reinterpret_cast<std::uint64_t>(p),reinterpret_cast<std::uint64_t>(in),reinterpret_cast<std::uint64_t>(out)))!=0;}
bool Galactic_Player_Callback_669f40(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>((statics::Forward_With_Two_Perception_Tokens<0x140669f60, 0x140a43c90, 0x140a43cac>)(reinterpret_cast<std::uint64_t>(p),reinterpret_cast<std::uint64_t>(in),reinterpret_cast<std::uint64_t>(out)))!=0;}
bool Galactic_Player_Callback_66a3c0(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>((statics::Forward_With_Two_Perception_Tokens<0x140669f60, 0x140a43c8c, 0x140a43cb0>)(reinterpret_cast<std::uint64_t>(p),reinterpret_cast<std::uint64_t>(in),reinterpret_cast<std::uint64_t>(out)))!=0;}
bool Galactic_Player_Callback_66a3e0(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>((statics::Forward_With_Two_Perception_Tokens<0x14066a730, 0x140a43d30, 0x140a43d4c>)(reinterpret_cast<std::uint64_t>(p),reinterpret_cast<std::uint64_t>(in),reinterpret_cast<std::uint64_t>(out)))!=0;}
bool Galactic_Player_Callback_66a400(void* p,void* in,const double* out,std::uint32_t){return static_cast<std::uint8_t>((statics::Forward_With_Two_Perception_Tokens<0x14066a730, 0x140a43d30, 0x140a43d50>)(reinterpret_cast<std::uint64_t>(p),reinterpret_cast<std::uint64_t>(in),reinterpret_cast<std::uint64_t>(out)))!=0;}
}
