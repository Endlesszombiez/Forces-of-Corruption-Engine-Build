#include "game/lua/script/space_ambush_status.hpp"
#include "game/lua/script/invasion_status.hpp"
#include "game/lua/script/desire_status.hpp"
#include "game/lua/script/movement_status.hpp"
#include "game/signals/invasion_result.hpp"
#include "game/ui/land_auto_resolve.hpp"
#include "game/lua/script/markup_status.hpp"
#include "game/lua/script/produce_force_status.hpp"
#include "game/ai/task_force.hpp"
#include "game/ai/plan_behavior.hpp"
#include "game/ai/free_store.hpp"
#include "game/ai/planet_target.hpp"
#include "game/production/pending_records.hpp"
#include "game/signals/visibility_data.hpp"
#include "game/production/opportunity_target.hpp"
#include "game/modes/mode_dispatch.hpp"
#include "game/render/draw_primitive_registry.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/foundation/scalar_one.hpp"
#include "game/foundation/modifier_reduction.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/saves/path_storage.hpp"
#include "game/modes/indexed_access.hpp"
#include "game/statics/planetary_type.hpp"
#include "game/render/skeleton_count.hpp"
#include "game/modes/setup_phase.hpp"
#include "game/players/ship_names.hpp"
#include "game/players/deferred_players.hpp"
#include "game/foundation/story_flags.hpp"
#include "game/ui/dialog_activity.hpp"
#include "game/ui/diagnostic_overlays.hpp"
#include "game/ui/notifications.hpp"
#include "game/resources/black_market_items.hpp"
#include "game/audio/weather_audio.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/ai/perception_runtime.hpp"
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
#include "game/production/construction_record.hpp"
#include "game/render/occlusion_cache.hpp"
#include "game/events/fleet_runtime.hpp"
#include "game/lua/script/fog_reveal.hpp"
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
#include "game/ability/generic_runtime.hpp"
#include "game/ability/cable_runtime.hpp"
#include "game/ability/redirect_runtime.hpp"
#include "game/modes/hero_clash_types.hpp"
#include "game/modes/ability_factories.hpp"
#include "game/render/line_sub.hpp"
#include "game/render/game_scene.hpp"
#include "game/audio/speech_database.hpp"
#include "game/audio/music_database.hpp"
#include "game/render/radar_database.hpp"
#include "game/camera/tactical_runtime.hpp"
#include "game/render/surface_fx_database.hpp"
#include "game/ui/tooltip.hpp"
#include "game/ui/control_images.hpp"
#include "game/render/startup_targets.hpp"
#include "game/render/startup_window.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/config/game_constants.hpp"
#include "game/application/debug_window_manager.hpp"
#include "game/foundation/database_byte.hpp"
#include "game/ui/targeting_hud.hpp"
#include "game/lua/script/debugger_state.hpp"
#include "game/ai/data_manager.hpp"
#include "game/io/story_log.hpp"
#include "game/lua/script/discrete_distribution.hpp"
#include "game/players/player_lifetime.hpp"
#include "game/lua/script/story_event_wrapper.hpp"
#include "game/lua/script/story_plot_wrapper.hpp"
#include "game/lua/script/space_reinforcement_status.hpp"
#include "game/lua/script/target_wrapper.hpp"
#include "game/lua/script/weighted_type_list.hpp"
#include "game/lua/script/game_commands.hpp"
#include "game/lua/script/player_wrapper.hpp"
#include "game/lua/script/type_wrapper.hpp"
#include "game/lua/script/production_command.hpp"
#include "game/lua/script/game_object_wrapper.hpp"
#include "game/lua/script/position_value.hpp"
#include "game/lua/script/find_commands.hpp"
#include "game/lua/script/blocking_status.hpp"
#include "game/lua/script/map_value.hpp"
#include "game/lua/script/script_proxy.hpp"
#include "game/lua/script/script_lifetime.hpp"
#include "game/lua/script/thread_command.hpp"
#include "game/lua/script/thread_value.hpp"
#include "game/lua/script/event_value.hpp"
#include "game/lua/script/startup_builtins.hpp"
#include "game/lua/script/user_value.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/lua/script/instance_registry.hpp"
#include "game/lua/script/search_paths.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/foundation/property_registry.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/foundation/saved_pointer_diagnostics.hpp"
#include "game/foundation/reference_identity_maps.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/foundation/completion_callbacks.hpp"
#include "game/signals/singleton.hpp"
#include "game/events/factory.hpp"
#include "game/events/factory_definitions.hpp"
#include "game/render/fill_rect.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/text/mode_fonts.hpp"
#include "game/render/teletype_text.hpp"
#include "game/render/draw_text.hpp"
#include "game/render/texture_rect.hpp"
#include "game/input/ime_state.hpp"
#include "game/render/scene.hpp"
#include "game/render/dynamic_terrain_track.hpp"
#include "game/render/terrain_track.hpp"
#include "game/render/renderable.hpp"
#include "game/render/hierarchy_model.hpp"
#include "game/render/render_state.hpp"
#include "game/render/transform_state.hpp"
#include "game/render/device_state.hpp"
// GENERATED by tools/tiny_families.py: one- to six-instruction functions
// (accessors, constants, predicates, at-exit forwarders; see tiny_templates.hpp).
#include "game/statics/tiny_templates.hpp"

namespace engine::graphics {
std::uint32_t Skeleton_Count(const void* skeleton) {
    return tiny::Get_Dword_Field<0x8>(skeleton);
}
std::uint32_t Model_Skeleton_Count(const void* model) {
    return Skeleton_Count(tiny::Field<void*>(model,0xe8));
}
}


// Lobby cleanup is armed after successful native construction, before publication.
// Console holder lifetime is owned by game/console/storage.cpp.
namespace tiny { template <std::uintptr_t Identity>
std::uint32_t Get_Perception_Token(){return static_cast<std::uint32_t>(engine::ai::Perception_Token_Slot(Identity));} }
REIMPL_REPLACE(0x140011cf0, (tiny::Register_At_Exit<0x1407e6570>));
REIMPL_REPLACE(0x140011d00, (tiny::Register_At_Exit<0x1407e6580>));
REIMPL_REPLACE(0x140011d10, (tiny::Register_At_Exit<0x1407e6590>));
REIMPL_REPLACE(0x140011d20, (tiny::Register_At_Exit<0x1407e65a0>));
REIMPL_REPLACE(0x140011e50, (tiny::Register_At_Exit<0x1407e6920>));
REIMPL_REPLACE(0x140011e60, (tiny::Register_At_Exit<0x1407e6930>));
REIMPL_REPLACE(0x140012180, engine::ai::Initialize_Diagnostics_Holder);
REIMPL_REPLACE(0x140012190, foundation::Register_Database_Byte_Restore);
REIMPL_REPLACE(0x1400121a0, engine::ai::Register_Data_Manager_Holder_Exit);
REIMPL_REPLACE(0x1400121b0, engine::application::Initialize_Debug_Window_Holder);
REIMPL_REPLACE(0x1400121c0, (tiny::Register_At_Exit<0x1407e6bc0>));
REIMPL_REPLACE(0x1400121d0, (tiny::Register_At_Exit<0x1407e6bd0>));
REIMPL_REPLACE(0x140012340, (+[]()->int {engine::ui::Network_Diagnostic_Overlay();return 0;}));
REIMPL_REPLACE(0x140012420, (+[]()->int {engine::ui::Profile_Diagnostic_Overlay();return 0;}));
REIMPL_REPLACE(0x140012430, engine::saves::Initialize_Save_Component);
REIMPL_REPLACE(0x140012440, engine::saves::Initialize_Save_Directory);
REIMPL_REPLACE(0x140012450, engine::signals::Register_Dispatcher_Holder_Exit);
REIMPL_REPLACE(0x140012490, (tiny::Register_At_Exit<0x1407e7270>));
REIMPL_REPLACE(0x1400124d0, (tiny::Register_At_Exit<0x1407e72f0>));
REIMPL_REPLACE(0x1400125d0, (tiny::Register_At_Exit<0x1407e7520>));
// Base-path override now has native Startup_Settings lifetime.
REIMPL_REPLACE(0x140012670, (tiny::Register_At_Exit<0x1407e76e0>));
// Launch-save path now has native Startup_Settings lifetime.
REIMPL_REPLACE(0x1400128e0, (tiny::Register_At_Exit<0x1407e7e60>));
REIMPL_REPLACE(0x1400128f0, (tiny::Register_At_Exit<0x1407e7ed0>));
REIMPL_REPLACE(0x140012920, (tiny::Register_At_Exit<0x1407e7f50>));
REIMPL_REPLACE(0x1400129b0, (tiny::Register_At_Exit<0x1407e80a0>));
REIMPL_REPLACE(0x1400129c0, (tiny::Register_At_Exit<0x1407e80c0>));
REIMPL_REPLACE(0x1400129d0, (tiny::Register_At_Exit<0x1407e80e0>));
REIMPL_REPLACE(0x1400129e0, (tiny::Register_At_Exit<0x1407e8150>));
REIMPL_REPLACE(0x1400129f0, (tiny::Register_At_Exit<0x1407e81c0>));
REIMPL_REPLACE(0x140012a00, (tiny::Register_At_Exit<0x1407e81e0>));
REIMPL_REPLACE(0x140012a10, (tiny::Register_At_Exit<0x1407e8250>));
REIMPL_REPLACE(0x140012a20, (tiny::Register_At_Exit<0x1407e82c0>));
REIMPL_REPLACE(0x140012a30, (tiny::Destroy_Global<0x140a61e20, 0x1404acc60>));
REIMPL_REPLACE(0x140012ad0, (tiny::Register_At_Exit<0x1407e8480>));
REIMPL_REPLACE(0x140012ae0, (tiny::Register_At_Exit<0x1407e84a0>));
REIMPL_REPLACE(0x140012af0, (tiny::Register_At_Exit<0x1407e84c0>));
REIMPL_REPLACE(0x140012b00, (tiny::Register_At_Exit<0x1407e8590>));
REIMPL_REPLACE(0x140012b70, (tiny::Register_At_Exit<0x1407e86e0>));
REIMPL_REPLACE(0x140012df0, (tiny::Register_At_Exit<0x1407e8d00>));
REIMPL_REPLACE(0x140012e90, (tiny::Register_At_Exit<0x1407e8ec0>));
REIMPL_REPLACE(0x140012ea0, (tiny::Register_At_Exit<0x1407e8f30>));
REIMPL_REPLACE(0x140012ee0, (tiny::Register_At_Exit<0x1407e9010>));
REIMPL_REPLACE(0x140012f50, (tiny::Register_At_Exit<0x1407e91d0>));
REIMPL_REPLACE(0x140012f60, (tiny::Register_At_Exit<0x1407e9250>));
REIMPL_REPLACE(0x140012f70, (tiny::Register_At_Exit<0x1407e92c0>));
REIMPL_REPLACE(0x140012f80, (tiny::Register_At_Exit<0x1407e9330>));
REIMPL_REPLACE(0x140013030, (tiny::Register_At_Exit<0x1407e94f0>));
REIMPL_REPLACE(0x140013060, (tiny::Register_At_Exit<0x1407e9620>));
REIMPL_REPLACE(0x140013070, (tiny::Register_At_Exit<0x1407e9690>));
REIMPL_REPLACE(0x140013080, (tiny::Register_At_Exit<0x1407e9700>));
REIMPL_REPLACE(0x140013090, (tiny::Register_At_Exit<0x1407e9770>));
REIMPL_REPLACE(0x140013130, (tiny::Register_At_Exit<0x1407e9940>));
REIMPL_REPLACE(0x140013230, (tiny::Register_At_Exit<0x1407e9af0>));
REIMPL_REPLACE(0x140013240, (tiny::Register_At_Exit<0x1407e9b10>));
REIMPL_REPLACE(0x140013250, (tiny::Register_At_Exit<0x1407e9b30>));
REIMPL_REPLACE(0x140013260, (tiny::Register_At_Exit<0x1407e9ba0>));
REIMPL_REPLACE(0x140013270, (tiny::Register_At_Exit<0x1407e9c10>));
REIMPL_REPLACE(0x140013280, (tiny::Register_At_Exit<0x1407e9c90>));
REIMPL_REPLACE(0x140013290, (tiny::Register_At_Exit<0x1407e9d00>));
REIMPL_REPLACE(0x140013340, (tiny::Register_At_Exit<0x1407e9e90>));
REIMPL_REPLACE(0x1400133b0, (tiny::Destroy_Global<0x140a621e8, 0x1404acc60>));
REIMPL_REPLACE(0x1400133c0, (tiny::Register_At_Exit<0x1407ea050>));
REIMPL_REPLACE(0x1400133d0, (tiny::Register_At_Exit<0x1407ea0c0>));
REIMPL_REPLACE(0x140013440, (tiny::Register_At_Exit<0x1407ea280>));
REIMPL_REPLACE(0x1400134e0, (tiny::Register_At_Exit<0x1407ea440>));
REIMPL_REPLACE(0x140013530, (tiny::Register_At_Exit<0x1407ea520>));
REIMPL_REPLACE(0x140013540, (tiny::Register_At_Exit<0x1407ea590>));
REIMPL_REPLACE(0x140013550, (tiny::Register_At_Exit<0x1407ea600>));
REIMPL_REPLACE(0x140013560, (tiny::Register_At_Exit<0x1407ea670>));
REIMPL_REPLACE(0x140013570, (tiny::Destroy_Global<0x140a622b8, 0x1404acc60>));
REIMPL_REPLACE(0x140013580, (tiny::Register_At_Exit<0x1407ea6e0>));
REIMPL_REPLACE(0x140013590,engine::ui::Initialize_Control_Images);
REIMPL_REPLACE(0x140013650, (tiny::Register_At_Exit<0x1407ea910>));
REIMPL_REPLACE(0x1400136b0, (tiny::Register_At_Exit<0x1407ea9b0>));
REIMPL_REPLACE(0x1400136c0, (tiny::Register_At_Exit<0x1407ea9d0>));
REIMPL_REPLACE(0x1400136f0, (tiny::Register_At_Exit<0x1407eaaa0>));
REIMPL_REPLACE(0x140013700, (tiny::Register_At_Exit<0x1407eab10>));
REIMPL_REPLACE(0x1400137e0, (tiny::Register_At_Exit<0x1407eac50>));
REIMPL_REPLACE(0x1400137f0, (tiny::Register_At_Exit<0x1407eacc0>));
REIMPL_REPLACE(0x140013890, (tiny::Register_At_Exit<0x1407eae80>));
REIMPL_REPLACE(0x1400138a0, (tiny::Register_At_Exit<0x1407eaef0>));
REIMPL_REPLACE(0x1400138b0, (tiny::Register_At_Exit<0x1407eaf60>));
REIMPL_REPLACE(0x1400138c0, (tiny::Register_At_Exit<0x1407eafd0>));
REIMPL_REPLACE(0x1400138e0, (tiny::Register_At_Exit<0x1407eb0b0>));
REIMPL_REPLACE(0x1400138f0, (tiny::Register_At_Exit<0x1407eb170>));
REIMPL_REPLACE(0x1400139d0, (tiny::Register_At_Exit<0x1407eb5b0>));
REIMPL_REPLACE(0x1400139e0, (tiny::Register_At_Exit<0x1407eb620>));
REIMPL_REPLACE(0x1400139f0, (tiny::Register_At_Exit<0x1407eb640>));
REIMPL_REPLACE(0x140013a10, (tiny::Register_At_Exit<0x1407eb6b0>));
REIMPL_REPLACE(0x140013a20, (tiny::Register_At_Exit<0x1407eb6d0>));
REIMPL_REPLACE(0x140013a30, (tiny::Register_At_Exit<0x1407eb6f0>));
REIMPL_REPLACE(0x140013a40, (tiny::Register_At_Exit<0x1407eb710>));
REIMPL_REPLACE(0x140013a50, (tiny::Register_At_Exit<0x1407eb730>));
REIMPL_REPLACE(0x140013a60, (tiny::Register_At_Exit<0x1407eb750>));
REIMPL_REPLACE(0x140013a70, (tiny::Register_At_Exit<0x1407eb770>));
REIMPL_REPLACE(0x140013a80, (tiny::Register_At_Exit<0x1407eb790>));
REIMPL_REPLACE(0x140013a90, (tiny::Register_At_Exit<0x1407eb7b0>));
REIMPL_REPLACE(0x140013aa0, (tiny::Register_At_Exit<0x1407eb7d0>));
REIMPL_REPLACE(0x140013ab0, (tiny::Register_At_Exit<0x1407eb7f0>));
REIMPL_REPLACE(0x140013ac0, (tiny::Register_At_Exit<0x1407eb810>));
REIMPL_REPLACE(0x140013ad0, (tiny::Register_At_Exit<0x1407eb830>));
REIMPL_REPLACE(0x140013ae0, (tiny::Register_At_Exit<0x1407eb850>));
REIMPL_REPLACE(0x140013af0, (tiny::Register_At_Exit<0x1407eb870>));
REIMPL_REPLACE(0x140013b00, (tiny::Register_At_Exit<0x1407eb890>));
REIMPL_REPLACE(0x140013b10, (tiny::Register_At_Exit<0x1407eb8b0>));
REIMPL_REPLACE(0x140013b20, (tiny::Register_At_Exit<0x1407eb8d0>));
REIMPL_REPLACE(0x140013b30, (tiny::Register_At_Exit<0x1407eb8f0>));
REIMPL_REPLACE(0x140013b40, (tiny::Register_At_Exit<0x1407eb910>));
REIMPL_REPLACE(0x140013b50, (tiny::Register_At_Exit<0x1407eb960>));
REIMPL_REPLACE(0x140013b60, (tiny::Register_At_Exit<0x1407eb9d0>));
REIMPL_REPLACE(0x140013b70, (tiny::Register_At_Exit<0x1407eb9f0>));
REIMPL_REPLACE(0x140013b80, (tiny::Register_At_Exit<0x1407eba10>));
REIMPL_REPLACE(0x140013bb0, (tiny::Register_At_Exit<0x1407eba40>));
REIMPL_REPLACE(0x140013bc0, (tiny::Register_At_Exit<0x1407ebab0>));
REIMPL_REPLACE(0x140013bd0, (tiny::Register_At_Exit<0x1407ebad0>));
REIMPL_REPLACE(0x140013be0, (tiny::Register_At_Exit<0x1407ebaf0>));
REIMPL_REPLACE(0x140013bf0, (tiny::Register_At_Exit<0x1407ebb70>));
REIMPL_REPLACE(0x140013c00, (tiny::Register_At_Exit<0x1407ebc20>));
REIMPL_REPLACE(0x140013c60, (tiny::Register_At_Exit<0x1407ebd40>));
REIMPL_REPLACE(0x140013c70, (tiny::Register_At_Exit<0x1407ebd50>));
REIMPL_REPLACE(0x140013c80, (tiny::Register_At_Exit<0x1407ebd60>));
REIMPL_REPLACE(0x140013c90, (tiny::Register_At_Exit<0x1407ebe00>));
REIMPL_REPLACE(0x140013ca0, (tiny::Register_At_Exit<0x1407ebeb0>));
REIMPL_REPLACE(0x140013cb0, (tiny::Register_At_Exit<0x1407ec040>));
// Native primary GUI initialization registration lives in ui/gui_manager.cpp.
REIMPL_REPLACE(0x1400141a0, foundation::Register_Singleton_Registry_Exit);
REIMPL_REPLACE(0x1400142c0, foundation::register_primary_fixups_exit);
REIMPL_REPLACE(0x1400142d0, foundation::register_alternate_fixups_exit);
REIMPL_REPLACE(0x140014400, foundation::register_alternate_pointer_links_exit);
REIMPL_REPLACE(0x140014410, foundation::register_alternate_completion_exit);
REIMPL_REPLACE(0x140014420, foundation::register_alternate_notifications_exit);
REIMPL_REPLACE(0x140014550, foundation::register_primary_pointer_links_exit);
REIMPL_REPLACE(0x140014560, foundation::register_primary_completion_exit);
REIMPL_REPLACE(0x140014570, foundation::register_primary_notifications_exit);
// Primary connection global lifetime is owned by game/net/primary_network.cpp.
REIMPL_REPLACE(0x140014b50, (tiny::Register_At_Exit<0x1407ed200>));
REIMPL_REPLACE(0x140014c00, (tiny::Register_At_Exit<0x1407ed330>));
REIMPL_REPLACE(0x140014c10, (tiny::Register_At_Exit<0x1407ed3a0>));
REIMPL_REPLACE(0x140014ce0, (tiny::Register_At_Exit<0x1407ed500>));
REIMPL_REPLACE(0x140014cf0, (tiny::Register_At_Exit<0x1407ed570>));
REIMPL_REPLACE(0x140014e40, (tiny::Register_At_Exit<0x1407ed880>));
REIMPL_REPLACE(0x140014f90, (tiny::Register_At_Exit<0x1407edb50>));
REIMPL_REPLACE(0x140015280, engine::lua::Initialize_Search_Directories);
REIMPL_REPLACE(0x140015320, (tiny::Register_At_Exit<0x1407edf10>));
REIMPL_REPLACE(0x140015360, (tiny::Register_At_Exit<0x1407edf90>));
REIMPL_REPLACE(0x140015370, (tiny::Register_At_Exit<0x1407edfb0>));
REIMPL_REPLACE(0x140015380, (tiny::Register_At_Exit<0x1407edfd0>));
REIMPL_REPLACE(0x140015390, (tiny::Register_At_Exit<0x1407ee080>));
REIMPL_REPLACE(0x140015890, (tiny::Register_At_Exit<0x1407ee390>));
REIMPL_REPLACE(0x1400158e0, (tiny::Register_At_Exit<0x1407ee410>));
// TextRecord registry lifetime is owned by text/text_record.cpp.
REIMPL_REPLACE(0x140016e60, (tiny::Register_At_Exit<0x1407ee8d0>));
// DrawPrimitive queue storage lifetime is owned by render/draw_queue.cpp.
REIMPL_REPLACE(0x140016f10, (tiny::Register_At_Exit<0x1407eed80>));
REIMPL_REPLACE(0x140016f20, (tiny::Register_At_Exit<0x1407eed90>));
REIMPL_REPLACE(0x140016f30, ::players::ship_names::Initialize_Holder);
// Player color native owner supplies its own static lifetime.
REIMPL_REPLACE(0x140017180, tiny::Do_Nothing);
// Native default player registry owns017190 initialization.
REIMPL_REPLACE(0x1400171c0, (tiny::Register_At_Exit<0x1407eef70>));
REIMPL_REPLACE(0x1400173d0, (tiny::Register_At_Exit<0x1407ef0e0>));
REIMPL_REPLACE(0x1400173e0, engine::config::Initialize_Game_Constants);
REIMPL_REPLACE(0x140017500, audio::Initialize_Music_Database);
REIMPL_REPLACE(0x1400178f0, audio::Initialize_Speech_Database);
REIMPL_REPLACE(0x140017940, audio::Initialize_Weather_Audio);
REIMPL_REPLACE(0x1400179f0, (tiny::Register_At_Exit<0x1407ef870>));
// Owned faction primary initializer: factions/database_runtime.cpp.
REIMPL_REPLACE(0x140017a10, (tiny::Register_At_Exit<0x1407ef960>));
// Owned texture-prefix initializer: ui/component_texture.cpp.
REIMPL_REPLACE(0x140017b60, (tiny::Register_At_Exit<0x1407efe30>));
REIMPL_REPLACE(0x140017b70,engine::graphics::Register_Startup_Target_Cleanup);
REIMPL_REPLACE(0x140017b80,engine::graphics::Register_Startup_Target_Cleanup);
REIMPL_REPLACE(0x140017b90,engine::graphics::Register_Startup_Target_Cleanup);
REIMPL_REPLACE(0x140017ba0,engine::graphics::Register_Startup_Target_Cleanup);
REIMPL_REPLACE(0x140017bb0,engine::graphics::Register_Startup_Target_Cleanup);
REIMPL_REPLACE(0x140017c20, (tiny::Register_At_Exit<0x1407f0020>));
REIMPL_REPLACE(0x140018110,engine::ui::Initialize_Tooltip);
REIMPL_REPLACE(0x140018120, (tiny::Register_At_Exit<0x1407f08c0>));
REIMPL_REPLACE(0x140018130, (tiny::Register_At_Exit<0x1407f08d0>));
REIMPL_REPLACE(0x140018140, (tiny::Register_At_Exit<0x1407f08e0>));
REIMPL_REPLACE(0x140018870, (tiny::Register_At_Exit<0x1407f16e0>));
REIMPL_REPLACE(0x1400188e0, (tiny::Register_At_Exit<0x1407f1710>));
REIMPL_REPLACE(0x140018950, (tiny::Register_At_Exit<0x1407f1840>));
REIMPL_REPLACE(0x140018960, (tiny::Register_At_Exit<0x1407f18b0>));
REIMPL_REPLACE(0x140018970, (tiny::Register_At_Exit<0x1407f18d0>));
REIMPL_REPLACE(0x140018980, (tiny::Register_At_Exit<0x1407f18f0>));
REIMPL_REPLACE(0x140018dc0, engine::graphics::Initialize_Surface_FX_Database);
REIMPL_REPLACE(0x1400192f0, (tiny::Register_At_Exit<0x1407f2540>));
REIMPL_REPLACE(0x140019300, (tiny::Register_At_Exit<0x1407f26d0>));
REIMPL_REPLACE(0x140019350, (tiny::Register_At_Exit<0x1407f27b0>));
REIMPL_REPLACE(0x140019360, (tiny::Register_At_Exit<0x1407f2810>));
REIMPL_REPLACE(0x140019370, (tiny::Register_At_Exit<0x1407f2870>));
REIMPL_REPLACE(0x140019380, engine::camera::Initialize_Tactical_Database);
REIMPL_REPLACE(0x1400193e0, engine::modes::Initialize_Hero_Clash_Types);
REIMPL_REPLACE(0x140019540, (tiny::Register_At_Exit<0x1407f2c30>));
REIMPL_REPLACE(0x1400195e0, (tiny::Register_At_Exit<0x1407f2d80>));
REIMPL_REPLACE(0x140019710, (tiny::Register_At_Exit<0x1407f2fe0>));
REIMPL_REPLACE(0x140019720, (tiny::Register_At_Exit<0x1407f3000>));
REIMPL_REPLACE(0x140019750, (tiny::Register_At_Exit<0x1407f3180>));
REIMPL_REPLACE(0x140019830, ::players::Initialize_Deferred_Players);
REIMPL_REPLACE(0x140019ae0, (tiny::Register_At_Exit<0x1407f3410>));
REIMPL_REPLACE(0x140019dc0, (tiny::Register_At_Exit<0x1407f36a0>));
REIMPL_REPLACE(0x140019f20, (tiny::Register_At_Exit<0x1407f3980>));
REIMPL_REPLACE(0x140019f30, (tiny::Register_At_Exit<0x1407f3a20>));
REIMPL_REPLACE(0x140019f40, (tiny::Register_At_Exit<0x1407f3a90>));
REIMPL_REPLACE(0x140019f50, (tiny::Register_At_Exit<0x1407f3b00>));
REIMPL_REPLACE(0x140019f60, (tiny::Register_At_Exit<0x1407f3f50>));
REIMPL_REPLACE(0x140019f70, (tiny::Register_At_Exit<0x1407f4010>));
REIMPL_REPLACE(0x140019f80, (tiny::Register_At_Exit<0x1407f4080>));
REIMPL_REPLACE(0x140019f90, (tiny::Register_At_Exit<0x1407f4300>));
REIMPL_REPLACE(0x14001a350, events::Register_Factory_Shutdown_Entry);
REIMPL_REPLACE(0x14001a360, (tiny::Initialize_Global<0x140b38100, 0x140689ad0, 0x1407f4460>));
REIMPL_REPLACE(0x14001a380, (tiny::Initialize_Global<0x140b36bd0, 0x1403af4c0, 0x1407f4490>));
REIMPL_REPLACE(0x14001a3a0, (tiny::Initialize_Global<0x140b37fa0, 0x140524560, 0x1407f44c0>));
REIMPL_REPLACE(0x14001a3c0, (tiny::Initialize_Global<0x140b37b30, 0x14044d1d0, 0x1407f44f0>));
REIMPL_REPLACE(0x14001a3e0, (tiny::Initialize_Global<0x140b37f50, 0x1406899c0, 0x1407f4520>));
REIMPL_REPLACE(0x14001a400, (tiny::Initialize_Global<0x140b38050, 0x140436060, 0x1407f4550>));
REIMPL_REPLACE(0x14001a420, (tiny::Initialize_Global<0x140b36e60, 0x1404ad0f0, 0x1407f4580>));
REIMPL_REPLACE(0x14001a440, (tiny::Initialize_Global<0x140b38780, 0x140498ca0, 0x1407f4610>));
REIMPL_REPLACE(0x14001a460, (tiny::Initialize_Global<0x140b37e40, 0x1403b0010, 0x1407f4640>));
REIMPL_REPLACE(0x14001a480, (tiny::Initialize_Global<0x140b37bf0, 0x140409b40, 0x1407f4670>));
REIMPL_REPLACE(0x14001a4a0, events::Initialize_Static_Fleet_Event);
REIMPL_REPLACE(0x14001a4c0, (tiny::Initialize_Global<0x140b36e28, 0x1404c1b00, 0x1407f46d0>));
REIMPL_REPLACE(0x14001a4e0, (tiny::Initialize_Global<0x140b387d0, 0x140532690, 0x1407f46e0>));
REIMPL_REPLACE(0x14001a500, (tiny::Initialize_Global<0x140b38260, 0x14044d530, 0x1407f4710>));
REIMPL_REPLACE(0x14001a520, (tiny::Initialize_Global<0x140b38bc0, 0x140440ad0, 0x1407f4740>));
REIMPL_REPLACE(0x14001a540, (tiny::Initialize_Global<0x140b36f40, 0x14048fce0, 0x1407f4770>));
REIMPL_REPLACE(0x14001a560, (tiny::Initialize_Global<0x140b37190, 0x140689670, 0x1407f47a0>));
REIMPL_REPLACE(0x14001a580, (tiny::Initialize_Global<0x140b371e0, 0x1403af290, 0x1407f47d0>));
REIMPL_REPLACE(0x14001a5a0, (tiny::Initialize_Global<0x140b37230, 0x1403c41c0, 0x1407f4800>));
REIMPL_REPLACE(0x14001a5c0, (tiny::Initialize_Global<0x140b372a0, 0x1403aee50, 0x1407f4880>));
REIMPL_REPLACE(0x14001a5e0, (tiny::Initialize_Global<0x140b374f0, 0x1403acee0, 0x1407f48b0>));
REIMPL_REPLACE(0x14001a600, (tiny::Initialize_Global<0x140b38820, 0x1403add90, 0x1407f48e0>));
REIMPL_REPLACE(0x14001a620, (tiny::Initialize_Global<0x140b37a70, 0x1403ae4a0, 0x1407f4910>));
REIMPL_REPLACE(0x14001a640, (tiny::Initialize_Global<0x140b37b80, 0x1403ae950, 0x1407f4940>));
REIMPL_REPLACE(0x14001a660, (tiny::Initialize_Global<0x140b38a80, 0x1404362c0, 0x1407f4970>));
REIMPL_REPLACE(0x14001a680, (tiny::Initialize_Global<0x140b37550, 0x140523f50, 0x1407f49a0>));
REIMPL_REPLACE(0x14001a6a0, (tiny::Initialize_Global<0x140b37ae0, 0x1404993f0, 0x1407f49d0>));
REIMPL_REPLACE(0x14001a6c0, (tiny::Initialize_Global<0x140b37660, 0x140403ab0, 0x1407f4a00>));
REIMPL_REPLACE(0x14001a6e0, (tiny::Initialize_Global<0x140b38b70, 0x1404adfd0, 0x1407f4a30>));
REIMPL_REPLACE(0x14001a700, (tiny::Initialize_Global<0x140b37e90, 0x140532570, 0x1407f4a60>));
REIMPL_REPLACE(0x14001a720, (tiny::Initialize_Global<0x140b38150, 0x14048fa80, 0x1407f4a90>));
REIMPL_REPLACE(0x14001a740, (tiny::Initialize_Global<0x140b381c0, 0x140437f40, 0x1407f4ac0>));
REIMPL_REPLACE(0x14001a760, (tiny::Initialize_Global<0x140b376c0, 0x1403ac9d0, 0x1407f4af0>));
REIMPL_REPLACE(0x14001a780, (tiny::Initialize_Global<0x140b380a0, 0x1405aea90, 0x1407f4b20>));
REIMPL_REPLACE(0x14001a7a0, (tiny::Initialize_Global<0x140b37910, 0x1404b4210, 0x1407f4b50>));
REIMPL_REPLACE(0x14001a7c0, (tiny::Initialize_Global<0x140b37ee0, 0x14040a130, 0x1407f4bc0>));
REIMPL_REPLACE(0x14001a7e0, (tiny::Initialize_Global<0x140b38000, 0x140427110, 0x1407f4bf0>));
REIMPL_REPLACE(0x14001a800, (tiny::Initialize_Global<0x140b375b0, 0x1405d7740, 0x1407f4c20>));
REIMPL_REPLACE(0x14001a820, (tiny::Initialize_Global<0x140b37610, 0x140689810, 0x1407f4c50>));
REIMPL_REPLACE(0x14001a840, (tiny::Initialize_Global<0x140b382b0, 0x1404292e0, 0x1407f4c80>));
REIMPL_REPLACE(0x14001a860, (tiny::Initialize_Global<0x140b38510, 0x140429320, 0x1407f4cb0>));
REIMPL_REPLACE(0x14001a880, (tiny::Initialize_Global<0x140b38210, 0x1405d6ba0, 0x1407f4ce0>));
REIMPL_REPLACE(0x14001a8a0, (tiny::Initialize_Global<0x140b38b38, 0x1404d6a60, 0x1407f4d10>));
REIMPL_REPLACE(0x14001a8c0, (tiny::Initialize_Global<0x140b38af0, 0x1404aded0, 0x1407f4d20>));
REIMPL_REPLACE(0x14001aba0, (tiny::Register_At_Exit<0x1407f5170>));
REIMPL_REPLACE(0x14001ac10, engine::production::Register_Pending_Record_Cleanup);
REIMPL_REPLACE(0x14001adc0, (tiny::Register_At_Exit<0x1407f5540>));
REIMPL_REPLACE(0x14001add0, (tiny::Register_At_Exit<0x1407f5550>));
REIMPL_REPLACE(0x14001ade0, (tiny::Register_At_Exit<0x1407f5580>));
REIMPL_REPLACE(0x14001b830, (tiny::Register_At_Exit<0x1407f62c0>));
REIMPL_REPLACE(0x14001ba30, (tiny::Register_At_Exit<0x1407f7f20>));
REIMPL_REPLACE(0x14001ba40, (tiny::Register_At_Exit<0x1407f7f30>));
REIMPL_REPLACE(0x14001ba50, (tiny::Register_At_Exit<0x1407f7f40>));
REIMPL_REPLACE(0x14001ba60, (tiny::Register_At_Exit<0x1407f8050>));
REIMPL_REPLACE(0x14001c030, (tiny::Register_At_Exit<0x1407f83d0>));
REIMPL_REPLACE(0x14001d768, (tiny::Initialize_Global<0x140b3b470, 0x140740ac8, 0x1407fc0c8>));
REIMPL_REPLACE(0x14001d788, (tiny::Register_At_Exit<0x1407fc130>));
REIMPL_REPLACE(0x14001d794, (tiny::Register_At_Exit<0x1407fc0d4>));
REIMPL_REPLACE(0x14001d7c0, (tiny::Register_At_Exit<0x1407fc170>));
REIMPL_REPLACE(0x14001d7d0, (tiny::Register_At_Exit<0x1407fc1c0>));
REIMPL_REPLACE(0x14001d810, (tiny::Register_At_Exit<0x1407fc230>));
REIMPL_REPLACE(0x14001d840, (tiny::Register_At_Exit<0x1407fc2a0>));
REIMPL_REPLACE(0x14001d850, (tiny::Register_At_Exit<0x1407fc310>));
REIMPL_REPLACE(0x14001d860, (tiny::Register_At_Exit<0x1407fc380>));
REIMPL_REPLACE(0x14001fc20, engine::lua::Number_Type);

REIMPL_REPLACE(0x140037ce0, (engine::ui::HUD_Field<void,0xb8>));
REIMPL_REPLACE(0x1400477f0, (tiny::Get_Qword_Field<0x38>));
REIMPL_REPLACE(0x140047800, (tiny::Get_Qword_Field<0x2ed8>));
REIMPL_REPLACE(0x140047810, (tiny::Get_Byte_Field<0x10b>));
REIMPL_REPLACE(0x140047820, (tiny::Get_Qword_Field<0x18>));
REIMPL_REPLACE(0x140047830, (tiny::Get_Qword_Field<0x90>));
REIMPL_REPLACE(0x140047840, (tiny::Get_Dword_Field<0x10>));
REIMPL_REPLACE(0x140047850, (tiny::Get_Qword_Field<0x68>));
REIMPL_REPLACE(0x140047860, (tiny::Get_Dword_Field<0x50>));
REIMPL_REPLACE(0x140047870, (tiny::Get_Dword_Field<0x4c>));
REIMPL_REPLACE(0x140047880, (tiny::Get_Dword_Field<0x18>));
REIMPL_REPLACE(0x140047890, (tiny::Field_Address<0xf8>));
REIMPL_REPLACE(0x1400478a0, (tiny::Get_Qword_Field<0x20>));
REIMPL_REPLACE(0x1400478b0, (tiny::Get_Dword_Through_Field<0x20, 0x20>));
REIMPL_REPLACE(0x1400478d0, (tiny::Field_Address<0x78>));
REIMPL_REPLACE(0x1400478e0, (tiny::Get_Qword_Field<0x148>));
REIMPL_REPLACE(0x1400478f0, (tiny::Get_Qword_Field<0x24a8>));
REIMPL_REPLACE(0x140047900, (tiny::Get_Qword_Field<0x158>));
REIMPL_REPLACE(0x140047910, (tiny::Field_Address<0xa0>));
REIMPL_REPLACE(0x140047940, (tiny::Get_Qword_Field<0x298>));
REIMPL_REPLACE(0x1400479d0, (tiny::Get_Byte_Field<0x6e>));
REIMPL_REPLACE(0x1400479e0, (tiny::Get_Byte_Field<0x2a33>));
REIMPL_REPLACE(0x1400479f0, (tiny::Get_Byte_Field<0x28>));
REIMPL_REPLACE(0x140048200, (tiny::Set_Byte_Field<0x2061>));
REIMPL_REPLACE(0x140048230, (tiny::Set_Byte_Field<0x2062>));
REIMPL_REPLACE(0x140048240, (tiny::Set_Byte_Field<0x28>));
REIMPL_REPLACE(0x14004fe70, (tiny::Get_Global_Byte<0x140a62152>));

REIMPL_REPLACE(0x14006dd50, (tiny::Field_Address<0x298>));
REIMPL_REPLACE(0x1400726c0, (tiny::Store_Byte_Field<0x347, 0x1>));
REIMPL_REPLACE(0x140084f80,engine::ui::Land_Auto_Resolve_Activity);
REIMPL_REPLACE(0x140087700, (tiny::Get_Global_Byte<0x140a61c38>));
REIMPL_REPLACE(0x140092930, (engine::ui::Battle_Load_Activity));
REIMPL_REPLACE(0x1400a98c0, (tiny::Get_Global_Byte<0x140a61f00>));
REIMPL_REPLACE(0x140101ea0, (tiny::Do_Nothing));
REIMPL_REPLACE(0x140107270, (tiny::Get_Global_Byte<0x140a622e0>));
REIMPL_REPLACE(0x14010a220, (tiny::Get_Global_Byte<0x140a62320>));
REIMPL_REPLACE(0x14012d410, engine::graphics::Model_Skeleton_Count);


// Terrain shadow secondary deletion registered by terrain_shadow.cpp.
REIMPL_REPLACE(0x140131fe0, (tiny::Get_Dword_Field<0x10>));
REIMPL_REPLACE(0x140131ff0, (tiny::Get_Dword_Field<0x14>));
REIMPL_REPLACE(0x140136650, (tiny::Get_Float_Field<0x200>));
// Terrain rendering gate registered by render_features.cpp.
REIMPL_REPLACE(0x14013b680, (tiny::Deleting_Destructor_Thunk<0x10, 0x14013b6a0>));
REIMPL_REPLACE(0x14013b68c, (tiny::Deleting_Destructor_Thunk<0x20, 0x14013b6a0>));
REIMPL_REPLACE(0x14013b7e0, (tiny::Global_Address<0x1408191f8>));
// Native blob task descriptor is registered by render/blob.cpp.
// Render-task identity is owned by render/render_task.cpp.
REIMPL_REPLACE(0x14013c860, (tiny::Get_Qword_Field<0xd0>));



REIMPL_REPLACE(0x14013d3d0, (tiny::Forward<0x1401785d0>));
REIMPL_REPLACE(0x14013d690, (tiny::Forward<0x1401802b0>));
REIMPL_REPLACE(0x14013d6d0, (tiny::Forward<0x1401803f0>));
REIMPL_REPLACE(0x14013d6e0, (tiny::Forward<0x140180420>));
REIMPL_REPLACE(0x14013d710, (tiny::Forward<0x140180540>));
REIMPL_REPLACE(0x14013d870, (tiny::Forward<0x14017f6b0>));
REIMPL_REPLACE(0x14013d8b0, (tiny::Forward<0x140196940>));
REIMPL_REPLACE(0x14013e7c0, (tiny::Get_Qword_Field<0x40>));
REIMPL_REPLACE(0x14013eb70, (tiny::Forward<0x140181af0>));
REIMPL_REPLACE(0x14013ece0, engine::graphics::Set_Hierarchy_Local_Lights);
REIMPL_REPLACE(0x14013ecf0, engine::graphics::Get_Hierarchy_Local_Lights);


REIMPL_REPLACE(0x14013efa0, (tiny::Forward<0x1401775f0>));

// Snapshot mode getter is owned by render/mesh_snapshot.cpp.
REIMPL_REPLACE(0x14013f420, (tiny::Forward<0x14018acb0>));
REIMPL_REPLACE(0x14013faa0, (tiny::Field_Address<0x68>));
REIMPL_REPLACE(0x14013ff58, (tiny::Deleting_Destructor_Thunk<0x10, 0x14013ffa0>));
REIMPL_REPLACE(0x14013ff64, (tiny::Deleting_Destructor_Thunk<0x20, 0x14013ffa0>));
REIMPL_REPLACE(0x140140500, (tiny::Do_Nothing));
REIMPL_REPLACE(0x140145fa0, (tiny::Get_Dword_Field<0x8>));
// Asset load-context entry owned by render/asset_loading.cpp.
// Asset load-context entry owned by render/asset_loading.cpp.
// Asset load-context entry owned by render/asset_loading.cpp.
// Asset load-context entry owned by render/asset_loading.cpp.
// Asset load-context entry owned by render/asset_loading.cpp.
REIMPL_REPLACE(0x14014bb40, engine::graphics::Light_Renderable_Type);
// Renderable mesh interface owned by render/renderable_mesh.cpp.
// Renderable mesh interface owned by render/renderable_mesh.cpp.
// Renderable mesh interface owned by render/renderable_mesh.cpp.
REIMPL_REPLACE(0x140153f10, (tiny::Get_Dword_Field<0x1a8>));
REIMPL_REPLACE(0x140158490, engine::graphics::Delete_Terrain_Track_Secondary);
REIMPL_REPLACE(0x140158990, (tiny::Set_Qword_Field<0x50>));
REIMPL_REPLACE(0x14015d2c8, engine::graphics::Delete_Dynamic_Terrain_Track_Secondary);
REIMPL_REPLACE(0x14015d870, (tiny::Do_Nothing));




REIMPL_REPLACE(0x14017d080, (tiny::Return_Constant<0x12>));
REIMPL_REPLACE(0x14017d2a0, (tiny::Return_Constant<0x34>));
REIMPL_REPLACE(0x14017d2b0, (tiny::Return_Constant<0x38>));
REIMPL_REPLACE(0x14017d2e0, (tiny::Return_Constant<0x24>));
std::uint8_t Get_Transform_Enabled();
REIMPL_REPLACE(0x14017f780,Get_Transform_Enabled);
void* Get_Transform_Vector(){return engine::graphics::Transform_Field<void,0x97c>();}
REIMPL_REPLACE(0x14017fa60,Get_Transform_Vector);
REIMPL_REPLACE(0x140180420, (tiny::Do_Nothing));
REIMPL_REPLACE(0x140180d80, (tiny::Do_Nothing));
REIMPL_REPLACE(0x140186320, (tiny::Do_Nothing));
REIMPL_REPLACE(0x1401865fc, (tiny::Deleting_Destructor_Thunk<0x10, 0x140186610>));
REIMPL_REPLACE(0x14018a3a0, (tiny::Do_Nothing));
REIMPL_REPLACE(0x14018a6a0, (tiny::Do_Nothing));
REIMPL_REPLACE(0x14018a6b0, (tiny::Do_Nothing));
REIMPL_REPLACE(0x14018cea0, (tiny::Return_Constant<0xffffffff>));
REIMPL_REPLACE(0x14018ceb0, (tiny::Return_Constant<0x1>));
REIMPL_REPLACE(0x14018cec0, (tiny::Return_Constant<0x2>));
REIMPL_REPLACE(0x14018ced0, (tiny::Return_Constant<0x3>));
REIMPL_REPLACE(0x14018cee0, (tiny::Return_Constant<0x6>));
REIMPL_REPLACE(0x14018d9e0, (tiny::Get_Qword_Field<0x78>));
REIMPL_REPLACE(0x140193e60, (tiny::Get_Dword_Field<0x3f0>));
REIMPL_REPLACE(0x140195798, engine::graphics::Delete_Draw_Primitive_Membership);
REIMPL_REPLACE(0x140195810, (tiny::Get_Dword_Field<0x20>));
// Shadow distance getter registered by render/irradiance.cpp.
REIMPL_REPLACE(0x140196fd0, (engine::graphics::Lighting_Float<0x140a704d8>));
REIMPL_REPLACE(0x140196fe0, (engine::graphics::Lighting_Address<0x140a70080>));
REIMPL_REPLACE(0x140197190, (engine::graphics::Lighting_Address<0x140a70128>));
REIMPL_REPLACE(0x1401971a0, (engine::graphics::Lighting_Address<0x140a70138>));
REIMPL_REPLACE(0x140199300, (tiny::Return_Constant<0x1>));
REIMPL_REPLACE(0x140199310, (tiny::Get_Qword_Field<0x78>));
REIMPL_REPLACE(0x1401993ec, (tiny::Deleting_Destructor_Thunk<0x10, 0x140199400>));
REIMPL_REPLACE(0x140199c20, (tiny::Get_Qword_Field<0x208>));
REIMPL_REPLACE(0x14019a5b0, engine::graphics::Scene_Renderable_Type);
REIMPL_REPLACE(0x1401a20b0, (tiny::Do_Nothing));
REIMPL_REPLACE(0x1401a4ec0, (tiny::Do_Nothing));
REIMPL_REPLACE(0x1401ace00, (tiny::Store_Byte_Field<0x14, 0x1>));
REIMPL_REPLACE(0x1401af050, (tiny::Do_Nothing));
REIMPL_REPLACE(0x1401b15a0, (tiny::Get_Dword_Field<0x1b0>));
REIMPL_REPLACE(0x1401b15b0, (tiny::Dword_Field_Equals<0x8c, 1>));
// Snapshot cleanup thunk is owned by render/mesh_snapshot.cpp.
REIMPL_REPLACE(0x1401b56c0, (tiny::Do_Nothing));
REIMPL_REPLACE(0x1401b56d0, (tiny::Do_Nothing));
REIMPL_REPLACE(0x1401b56e0, (tiny::Do_Nothing));
REIMPL_REPLACE(0x1401b56f0, (tiny::Do_Nothing));
REIMPL_REPLACE(0x1401b5700, (tiny::Do_Nothing));
REIMPL_REPLACE(0x1401cb350, engine::graphics::Delete_Texture_Rect_Reference);
REIMPL_REPLACE(0x1401ce750, (tiny::Field_Address<0x8>));
REIMPL_REPLACE(0x1401ce8c0, (tiny::Get_Dword_Field<0x198>));
REIMPL_REPLACE(0x1401cec40, (tiny::Get_Float_Field<0x28>));
REIMPL_REPLACE(0x1401cec50, (tiny::Get_Qword_Field<0x78>));
REIMPL_REPLACE(0x1401cec60, (tiny::Get_Dword_Field<0x98>));
REIMPL_REPLACE(0x1401cec70, (tiny::Get_Float_Field<0x24>));
REIMPL_REPLACE(0x1401cec80, (tiny::Get_Float_Field<0x1c>));
REIMPL_REPLACE(0x1401cec90, (tiny::Get_Float_Field<0x20>));
REIMPL_REPLACE(0x1401d00a0, (tiny::Get_Byte_Field<0x79>));
REIMPL_REPLACE(0x1401d14a0, (tiny::Set_Float_Field<0x2c>));
REIMPL_REPLACE(0x1401d1680, (tiny::Set_Dword_Field<0x18>));
REIMPL_REPLACE(0x1401d2170, (tiny::Return_Constant<0x80004001>));
REIMPL_REPLACE(0x1401d2b30, (tiny::Return_Constant<0xfffffffe>));
REIMPL_REPLACE(0x1401d6280, (tiny::Return_Constant<0x5>));
REIMPL_REPLACE(0x1401e03e0, (tiny::Return_Constant<0xe>));
REIMPL_REPLACE(0x1401e5e70, (tiny::Field_Address<0xf0>));
REIMPL_REPLACE(0x1401e5e80, (tiny::Return_Constant<0x7>));
REIMPL_REPLACE(0x1401e73c0, (tiny::Set_Byte_Field<0x12b>));
REIMPL_REPLACE(0x1401e74a0, (tiny::Set_Byte_Field<0x12c>));
REIMPL_REPLACE(0x1401e8510, (tiny::Return_Constant<0xa>));
REIMPL_REPLACE(0x1401eaa70, (tiny::Return_Constant<0xb>));
REIMPL_REPLACE(0x1401f44b0, (tiny::Return_Constant<0xc>));
REIMPL_REPLACE(0x1401f8420, (tiny::Return_Constant<0xd>));
REIMPL_REPLACE(0x1401f9440, (tiny::Do_Nothing));
// Text database row count is registered by game/localization/database.cpp.
REIMPL_REPLACE(0x1401fed10, (tiny::Do_Nothing));
// Random-history name accessor is registered by io/random_history.cpp.
REIMPL_REPLACE(0x140209ab0, (tiny::Do_Nothing));
REIMPL_REPLACE(0x140214a00, (tiny::Do_Nothing));
// Owned audio provider-reset request: game/audio/miles_drivers.cpp.
REIMPL_REPLACE(0x140227b80, (tiny::Forward<0x140228d40>));
REIMPL_REPLACE(0x140242b38, (tiny::Deleting_Destructor_Thunk<0x28, 0x140242c90>));
REIMPL_REPLACE(0x140245690, (tiny::Field_Address<0x88>));
REIMPL_REPLACE(0x140245700, engine::lua::Function_Int_Type);
REIMPL_REPLACE(0x140245710, engine::lua::Function_Type);
REIMPL_REPLACE(0x140245720, engine::lua::Pointer_Type);
REIMPL_REPLACE(0x140245730, engine::lua::Void_Pointer_Type);
REIMPL_REPLACE(0x140245740, engine::lua::String_Type);
REIMPL_REPLACE(0x140245750, engine::lua::Map_Type);
REIMPL_REPLACE(0x140245760, engine::lua::Bool_Type);
namespace { const void* Owned_Script_Type(void*) {return engine::lua::Script_Type();} }
REIMPL_REPLACE(0x140245770, Owned_Script_Type);
REIMPL_REPLACE(0x140245780, engine::lua::User_Type);
REIMPL_REPLACE(0x1402457e0, (tiny::Get_Byte_Field<0x40>));
REIMPL_REPLACE(0x14024a860, engine::lua::Table_Type);
REIMPL_REPLACE(0x14024a870, (tiny::Get_Byte_Field<0x38>));
REIMPL_REPLACE(0x140255bd0, (engine::lua::Startup_Builtin_Descriptor<engine::lua::Startup_Builtin::GlobalValue>));
REIMPL_REPLACE(0x140255be0, (engine::lua::Startup_Builtin_Descriptor<engine::lua::Startup_Builtin::ConsolePrint>));
REIMPL_REPLACE(0x140255bf0, engine::lua::Thread_Command_Type);
REIMPL_REPLACE(0x140255c00, (engine::lua::Startup_Builtin_Descriptor<engine::lua::Startup_Builtin::CustomMessage>));
REIMPL_REPLACE(0x140255c10, (engine::lua::Startup_Builtin_Descriptor<engine::lua::Startup_Builtin::DebugBreak>));
REIMPL_REPLACE(0x140255c20, (engine::lua::Startup_Builtin_Descriptor<engine::lua::Startup_Builtin::DebugPrint>));
REIMPL_REPLACE(0x140255c30, (engine::lua::Startup_Builtin_Descriptor<engine::lua::Startup_Builtin::GetThreadID>));
REIMPL_REPLACE(0x140255c40, (engine::lua::Startup_Builtin_Descriptor<engine::lua::Startup_Builtin::MessagePopup>));
REIMPL_REPLACE(0x140255c50, (engine::lua::Startup_Builtin_Descriptor<engine::lua::Startup_Builtin::Exit>));
REIMPL_REPLACE(0x140255c60, (engine::lua::Startup_Builtin_Descriptor<engine::lua::Startup_Builtin::Message>));
REIMPL_REPLACE(0x140255c70, (engine::lua::Startup_Builtin_Descriptor<engine::lua::Startup_Builtin::StringCompare>));
REIMPL_REPLACE(0x140255c80, engine::lua::Thread_Value_Type);
REIMPL_REPLACE(0x140257f74, (tiny::Deleting_Destructor_Thunk<0x28, 0x140257f80>));
REIMPL_REPLACE(0x1402583f0, (tiny::Get_Byte_Field<0x20>));
namespace { const void* Owned_Script_Proxy_Type(void*) {return engine::lua::Script_Proxy_Type();} }
REIMPL_REPLACE(0x140258440, Owned_Script_Proxy_Type);
REIMPL_REPLACE(0x1402592a4, (tiny::Deleting_Destructor_Thunk<0x28, 0x1402592b0>));
REIMPL_REPLACE(0x140259490, (tiny::Global_Address<0x140a15928>));
REIMPL_REPLACE(0x14025a240, engine::lua::Event_Type);
REIMPL_REPLACE(0x14025b4d4, engine::graphics::Delete_Draw_Text_Reference);
REIMPL_REPLACE(0x14025b660, (tiny::Field_Address<0xb0>));
REIMPL_REPLACE(0x14025b990, (tiny::Get_Qword_Field<0x50>));
REIMPL_REPLACE(0x14025ea40, engine::graphics::Startup_Display_Window);
REIMPL_REPLACE(0x140262970, (tiny::Get_Byte_Field<0x10ba>));
REIMPL_REPLACE(0x140264770, (tiny::Get_Qword_Field<0xb8>));
REIMPL_REPLACE(0x140264a30, (tiny::Get_Qword_Field<0x48>));
REIMPL_REPLACE(0x140265550, (tiny::Set_Float_Field<0xd4>));
REIMPL_REPLACE(0x1402660e0, (tiny::Set_Qword_Field<0x50>));
REIMPL_REPLACE(0x140266cf0, (tiny::Set_Byte_Field<0x74>));
REIMPL_REPLACE(0x140266d00, (tiny::Get_Qword_Field<0x10>));
REIMPL_REPLACE(0x140267a40,engine::graphics::Game_Scene_Descriptor);
REIMPL_REPLACE(0x140267ae0, (tiny::Get_Byte_Field<0x74>));
REIMPL_REPLACE(0x1402682ac, engine::graphics::Delete_Fill_Rect_Reference);
REIMPL_REPLACE(0x140268ef0, (tiny::Set_Byte_Field<0x4c0>));
REIMPL_REPLACE(0x14026c704, (tiny::Deleting_Destructor_Thunk<0x40, 0x14026c710>));
REIMPL_REPLACE(0x14026ca60, (tiny::Set_Float_Field<0x70>));
REIMPL_REPLACE(0x1402733d0,engine::graphics::Rts_Scene_Descriptor);
REIMPL_REPLACE(0x1402734b0, (tiny::Get_Qword_Field<0x80>));
REIMPL_REPLACE(0x140277dbc, (tiny::Deleting_Destructor_Thunk<0x40, 0x140277dd0>));
REIMPL_REPLACE(0x140278350, engine::graphics::Delete_Teletype_Text_Reference);
REIMPL_REPLACE(0x14027f1fc,engine::players::Delete_Player_Reference);
REIMPL_REPLACE(0x1402814d0, (tiny::Qword_Field_Nonzero<0x360>));
REIMPL_REPLACE(0x140281600, (tiny::Get_Dword_Field<0x328>));
REIMPL_REPLACE(0x140281610, (tiny::Get_Dword_Field<0x310>));
REIMPL_REPLACE(0x14028d3f0, (tiny::Set_Dword_Field<0x1f0>));
REIMPL_REPLACE(0x1402ab640, (tiny::Get_Qword_Field<0xd8>));
namespace {const void* Fleet_Result_Type(){return events::Fleet_Result_Type();}}
REIMPL_REPLACE(0x1402acf60, Fleet_Result_Type);
REIMPL_REPLACE(0x1402acf70, engine::signals::Invasion_Result_Descriptor);
REIMPL_REPLACE(0x1402acf80, (+[]()->const void* {return engine::production::Reinforcements_Unloaded_Type();}));
// 1402acf90: native SignalData root descriptor.
REIMPL_REPLACE(0x1402acfa0, engine::signals::Visibility_Data_Descriptor);
REIMPL_REPLACE(0x1402cd0c0, (tiny::Get_Byte_Field<0x34a>));
REIMPL_REPLACE(0x1402cf150, (tiny::Store_Byte_Field<0x10c, 0x1>));
REIMPL_REPLACE(0x1402cf160, (tiny::Store_Byte_Field<0x10c, 0x0>));
REIMPL_REPLACE(0x1402cf170, (tiny::Store_Byte_Field<0x10d, 0x1>));
REIMPL_REPLACE(0x1402cf180, (tiny::Store_Byte_Field<0x10d, 0x0>));
REIMPL_REPLACE(0x1403364b0, (tiny::Set_Qword_Field<0x1b0>));
REIMPL_REPLACE(0x1403364c0, (tiny::Set_Qword_Field<0x1e0>));
REIMPL_REPLACE(0x1403364d0, (tiny::Set_Qword_Field<0x1f8>));
REIMPL_REPLACE(0x1403364e0, (tiny::Set_Qword_Field<0x1f0>));
REIMPL_REPLACE(0x140336550, (tiny::Set_Qword_Field<0x1d0>));
REIMPL_REPLACE(0x140336560, (tiny::Set_Qword_Field<0x1c8>));
REIMPL_REPLACE(0x140336570, (tiny::Set_Qword_Field<0x1b8>));
REIMPL_REPLACE(0x140336580, (tiny::Set_Qword_Field<0x1e8>));
REIMPL_REPLACE(0x140336590, (tiny::Set_Qword_Field<0x1c0>));
REIMPL_REPLACE(0x1403365a0, (tiny::Set_Qword_Field<0x1a8>));
REIMPL_REPLACE(0x1403365b0, (tiny::Set_Qword_Field<0x1d8>));
// 0x14033fa8c: native retreat_coordinator.cpp; shared 0x18 owner keeps its own deleting alias.
REIMPL_REPLACE(0x14033fa98, (tiny::Forward_Adjusted<0x8, 0x14033fb20>));
// 0x14033fb50: native retreat_coordinator.cpp; shared 0x18 owner keeps its own deleting alias.
// 0x14033fb5c: native retreat_coordinator.cpp; shared 0x18 owner keeps its own deleting alias.
REIMPL_REPLACE(0x14034bd50, (tiny::Field_Address<0x2d0>));
REIMPL_REPLACE(0x14034bee0, (tiny::Get_Dword_Field<0x5f0>));
REIMPL_REPLACE(0x14034bf80, (tiny::Field_Address<0xc8>));
REIMPL_REPLACE(0x14034c100, (tiny::Field_Address<0x608>));
REIMPL_REPLACE(0x14034c110, (tiny::Get_Qword_Field<0x7a8>));
REIMPL_REPLACE(0x14034c120, (tiny::Get_Qword_Field<0x168>));
REIMPL_REPLACE(0x14034c1c0, (tiny::Get_Qword_Field<0x600>));
REIMPL_REPLACE(0x14034c290, (tiny::Field_Address<0x148>));
REIMPL_REPLACE(0x14034c380, (tiny::Get_Byte_Field<0x7df>));
REIMPL_REPLACE(0x14034c390, (tiny::Get_Byte_Field<0x17d>));
REIMPL_REPLACE(0x14034c3a0, (tiny::Field_Address<0x4b0>));
REIMPL_REPLACE(0x14034c5a0, (tiny::Field_Address<0x320>));
REIMPL_REPLACE(0x14034c680, (tiny::Field_Address<0x5a0>));
REIMPL_REPLACE(0x14034c6d0, (tiny::Field_Address<0x550>));
REIMPL_REPLACE(0x14034c8b0, (tiny::Field_Address<0x278>));
REIMPL_REPLACE(0x14034c8c0, (tiny::Get_Byte_Field<0x7e0>));
REIMPL_REPLACE(0x14034c8d0, (tiny::Get_Byte_Field<0x17e>));
REIMPL_REPLACE(0x14034c9b0, (tiny::Get_Dword_Field<0x7d8>));
REIMPL_REPLACE(0x14034ca70, (tiny::Field_Address<0x500>));
REIMPL_REPLACE(0x14034cac0, (tiny::Get_Dword_Field<0x8>));
REIMPL_REPLACE(0x140350ec0, (tiny::Set_Dword_Field<0xb8>));
REIMPL_REPLACE(0x1403511b0, (tiny::Set_Float_Field<0x300>));
REIMPL_REPLACE(0x1403515f0, (tiny::Set_Dword_Field<0x5f0>));
REIMPL_REPLACE(0x140353340, (tiny::Set_Float_Field<0x178>));
REIMPL_REPLACE(0x140353480, (tiny::Set_Byte_Field<0x7df>));
REIMPL_REPLACE(0x140353490, (tiny::Set_Byte_Field<0x17d>));
REIMPL_REPLACE(0x1403535c0, (tiny::Set_Float_Field<0x4e0>));
REIMPL_REPLACE(0x140353f30, (tiny::Set_Qword_Field<0x88>));
REIMPL_REPLACE(0x140354510, (tiny::Set_Dword_Field<0x6ac>));
REIMPL_REPLACE(0x140354520, (tiny::Set_Dword_Field<0x10c>));
REIMPL_REPLACE(0x140354550, (tiny::Set_Byte_Field<0x7e0>));
REIMPL_REPLACE(0x140354560, (tiny::Set_Byte_Field<0x17e>));
REIMPL_REPLACE(0x1403547b0, (tiny::Set_Dword_Field<0x7d8>));
REIMPL_REPLACE(0x1403549f0, (tiny::Set_Dword_Field<0x17c>));
REIMPL_REPLACE(0x140354a50, (tiny::Set_Dword_Field<0xf4>));
REIMPL_REPLACE(0x140354ab0, (tiny::Set_Qword_Field<0x7a8>));
REIMPL_REPLACE(0x140354ac0, (tiny::Set_Qword_Field<0x168>));
REIMPL_REPLACE(0x140354ad0, (tiny::Set_Dword_Field<0x7b0>));
REIMPL_REPLACE(0x140354ae0, (tiny::Set_Dword_Field<0x170>));
REIMPL_REPLACE(0x140354b60, (tiny::Set_Float_Field<0x6a8>));
REIMPL_REPLACE(0x140354b70, (tiny::Set_Float_Field<0x108>));
REIMPL_REPLACE(0x140354e40, (tiny::Get_Byte_Field<0x7dd>));
REIMPL_REPLACE(0x14035b2e0, (tiny::Store_Byte_Field<0x9a, 0x1>));
REIMPL_REPLACE(0x14035e440, engine::text::Current_Mode_Context_Font);
REIMPL_REPLACE(0x14035e4c0, (tiny::Get_Qword_Field<0x1f0>));
REIMPL_REPLACE(0x140371b10, (tiny::Get_Float_Field<0x16d4>));
REIMPL_REPLACE(0x140372020, (tiny::Float_Field_Product<0x658, 0x16c4>));
REIMPL_REPLACE(0x1403721f0, (tiny::Float_Field_Product<0x658, 0x16c8>));
REIMPL_REPLACE(0x140372b90, (tiny::Float_Field_Product<0x658, 0x370>));
REIMPL_REPLACE(0x14037e540, engine::graphics::Delete_Line_Sub_Member);
REIMPL_REPLACE(0x14037e54c, engine::graphics::Delete_Line_Sub_Cull);
REIMPL_REPLACE(0x14037f5c0, engine::graphics::Line_Sub_Name);
REIMPL_REPLACE(0x14037f6e0, engine::graphics::Line_Sub_Type);
REIMPL_REPLACE(0x1403801c0, (tiny::Store_Byte_Field<0x114, 0x0>));
REIMPL_REPLACE(0x140380ac0, (tiny::Get_Float_Field<0x11c>));
REIMPL_REPLACE(0x140385bf0, engine::production::Opportunity_Target_Descriptor);
REIMPL_REPLACE(0x140397520, (tiny::Global_Address<0x140a2bf40>));
REIMPL_REPLACE(0x140397530, engine::production::Object_Owner_Change_Descriptor);
REIMPL_REPLACE(0x1403a89c0, (tiny::Store_Byte_Field<0x3ca, 0x0>));
REIMPL_REPLACE(0x1403b7f10, (engine::config::Game_Constants_Float<0x11724>));
REIMPL_REPLACE(0x1403b7f20, (tiny::Get_Qword_Field<0x390>));
REIMPL_REPLACE(0x1403b7f30, (tiny::Field_Address<0x3f8>));
REIMPL_REPLACE(0x1403b8060, engine::modes::Land_Mode_Name);
REIMPL_REPLACE(0x1403b8070, (tiny::Get_Qword_Field<0x388>));
REIMPL_REPLACE(0x1403b8080, (tiny::Get_Qword_Field<0x398>));
REIMPL_REPLACE(0x1403b8190, (tiny::Get_Qword_Field<0x330>));
REIMPL_REPLACE(0x1403b81a0, (tiny::Get_Qword_Field<0x328>));
REIMPL_REPLACE(0x1403b8780, (tiny::Forward_Field<0x338, 0x140137870>));
REIMPL_REPLACE(0x1403b8940, (tiny::Get_Byte_Field<0x99>));
REIMPL_REPLACE(0x1403bd2dc, engine::modes::Delete_Setup_Phase_Reference);
REIMPL_REPLACE(0x1403c1944, (tiny::Deleting_Destructor_Thunk<0x8, 0x1403c1960>));
REIMPL_REPLACE(0x1403c1950, (tiny::Deleting_Destructor_Thunk<0x18, 0x1403c1960>));
REIMPL_REPLACE(0x1403c3570, (tiny::Store_Byte_Field<0x48, 0x1>));
REIMPL_REPLACE(0x1403c3580, (tiny::Store_Byte_Field<0x48, 0x0>));
REIMPL_REPLACE(0x1403c3ec0, (tiny::Set_Float_Field<0x50>));
REIMPL_REPLACE(0x1403c3ed0, (tiny::Set_Float_Field<0x4c>));
REIMPL_REPLACE(0x1403f37a0, (tiny::Deleting_Destructor_Thunk<0x8, 0x1403f37f0>));
REIMPL_REPLACE(0x1403f37ac, (tiny::Deleting_Destructor_Thunk<0x18, 0x1403f37f0>));
REIMPL_REPLACE(0x1403f8aa0, (tiny::Get_Dword_Through_Second<0xb8, 0x130>));
REIMPL_REPLACE(0x1403f8ab0, (tiny::Get_Qword_Through_Second<0xb8, 0x128>));
REIMPL_REPLACE(0x1403f8b30, (tiny::Get_Dword_Through_Second<0xb8, 0x148>));
REIMPL_REPLACE(0x1403f8b40, (tiny::Get_Qword_Through_Second<0xb8, 0x140>));
REIMPL_REPLACE(0x1403f8b50, (tiny::Get_Dword_Through_Second<0xb8, 0x124>));
REIMPL_REPLACE(0x1403f9460, engine::production::Ownership_Change_Descriptor);
REIMPL_REPLACE(0x1403f9520, (tiny::Get_Dword_Through_Second<0xb8, 0x13c>));
REIMPL_REPLACE(0x1403ffec8, (tiny::Deleting_Destructor_Thunk<0x8, 0x1403fff10>));
REIMPL_REPLACE(0x1403ffed4, (tiny::Deleting_Destructor_Thunk<0x18, 0x1403fff10>));
// 140401c40: native production construction-record descriptor.
REIMPL_REPLACE(0x140404118, (tiny::Deleting_Destructor_Thunk<0x8, 0x140404130>));
REIMPL_REPLACE(0x140404124, (tiny::Deleting_Destructor_Thunk<0x18, 0x140404130>));
REIMPL_REPLACE(0x140408150, (tiny::Get_Dword_Field<0x38>));
REIMPL_REPLACE(0x14040a0b0, (tiny::Set_Float_Field<0x48>));
REIMPL_REPLACE(0x14041a2d0, (tiny::Get_Dword_Field<0x23c>));
REIMPL_REPLACE(0x14041aeb0, (tiny::Get_Qword_Field<0x220>));
REIMPL_REPLACE(0x14041b440, (tiny::Get_Float_Field<0x21c>));
REIMPL_REPLACE(0x14041b6a0, (tiny::Field_Address<0x68>));
REIMPL_REPLACE(0x14041b6b0, (tiny::Get_Dword_Field<0x228>));
REIMPL_REPLACE(0x14041cf30, (tiny::Dword_Field_Equals<0x1d0, 1>));
REIMPL_REPLACE(0x14041cf40, (tiny::Dword_Field_Equals<0x1d0, 0>));
REIMPL_REPLACE(0x1404205a0, (tiny::Set_Float_Field<0x21c>));
REIMPL_REPLACE(0x140423ad0, (tiny::Set_Dword_Field<0x23c>));
REIMPL_REPLACE(0x140423c00, (tiny::Set_Qword_Field<0x220>));
REIMPL_REPLACE(0x1404241a0, (tiny::Set_Dword_Field<0x228>));
REIMPL_REPLACE(0x1404286f0, (tiny::Deleting_Destructor_Thunk<0x10, 0x140428710>));
REIMPL_REPLACE(0x1404286fc, (tiny::Deleting_Destructor_Thunk<0x20, 0x140428710>));
REIMPL_REPLACE(0x140428870, (tiny::Global_Address<0x140869c38>));
REIMPL_REPLACE(0x140428990, (tiny::Global_Address<0x140a28b90>));
REIMPL_REPLACE(0x140429f30, (tiny::Deleting_Destructor_Thunk<0x8, 0x140429f50>));
REIMPL_REPLACE(0x140429f3c, (tiny::Deleting_Destructor_Thunk<0x18, 0x140429f50>));
REIMPL_REPLACE(0x14042bac8, (tiny::Deleting_Destructor_Thunk<0x8, 0x14042bae0>));
REIMPL_REPLACE(0x14042bad4, (tiny::Deleting_Destructor_Thunk<0x18, 0x14042bae0>));
REIMPL_REPLACE(0x14042d834, (tiny::Deleting_Destructor_Thunk<0x8, 0x14042d850>));
REIMPL_REPLACE(0x14042d840, (tiny::Deleting_Destructor_Thunk<0x18, 0x14042d850>));
REIMPL_REPLACE(0x14042f2a4, (tiny::Deleting_Destructor_Thunk<0x8, 0x14042f2c0>));
REIMPL_REPLACE(0x14042f2b0, (tiny::Deleting_Destructor_Thunk<0x18, 0x14042f2c0>));
REIMPL_REPLACE(0x14043091c, (tiny::Deleting_Destructor_Thunk<0x8, 0x140430940>));
REIMPL_REPLACE(0x140430928, (tiny::Deleting_Destructor_Thunk<0x18, 0x140430940>));
REIMPL_REPLACE(0x140432730, (tiny::Get_Dword_Through_Second<0xc0, 0x18>));
REIMPL_REPLACE(0x140432780, (tiny::Get_Qword_Through_Second<0xc0, 0x70>));
REIMPL_REPLACE(0x1404327b0, (tiny::Get_Dword_Through_Second<0xc0, 0x48>));
REIMPL_REPLACE(0x140432c30, gameobject::Fleet_Target);
REIMPL_REPLACE(0x140432c40, (tiny::Get_Qword_Through_Second<0xc0, 0x40>));
REIMPL_REPLACE(0x1404368a8, (tiny::Deleting_Destructor_Thunk<0x8, 0x1404368c0>));
REIMPL_REPLACE(0x1404368b4, (tiny::Deleting_Destructor_Thunk<0x18, 0x1404368c0>));
REIMPL_REPLACE(0x140437628, (tiny::Deleting_Destructor_Thunk<0x8, 0x140437640>));
REIMPL_REPLACE(0x140437634, (tiny::Deleting_Destructor_Thunk<0x18, 0x140437640>));
REIMPL_REPLACE(0x140443254, (tiny::Deleting_Destructor_Thunk<0x8, 0x140443270>));
REIMPL_REPLACE(0x140443260, (tiny::Deleting_Destructor_Thunk<0x18, 0x140443270>));
REIMPL_REPLACE(0x14044cb50, (tiny::Set_Byte_Field<0xf>));
REIMPL_REPLACE(0x14045e660, (tiny::Store_Dword_Field<0x360, 0x0>));
REIMPL_REPLACE(0x140476690, (tiny::Global_Address<0x140b39780>));
REIMPL_REPLACE(0x14047fcf0, engine::application::Set_Debug_Command);
REIMPL_REPLACE(0x14047fe50, engine::camera::Tactical_Database_Loaded);
REIMPL_REPLACE(0x14048a240, (+[](void* p,std::uint32_t flags)->void* {return engine::graphics::Delete_Occlusion_Pass(static_cast<unsigned char*>(p)-0x10,flags);}));
REIMPL_REPLACE(0x14048a670, (tiny::Dword_Field_Equals<0x30, 1>));
REIMPL_REPLACE(0x14048a680, engine::graphics::Occlusion_Enabled);
REIMPL_REPLACE(0x14048a9b0, (tiny::Get_Byte_Field<0x34>));
REIMPL_REPLACE(0x14048ca48, (tiny::Deleting_Destructor_Thunk<0x8, 0x14048ca90>));
REIMPL_REPLACE(0x140490470, (tiny::Store_Dword_Field<0x0, 0xffffffff>));
REIMPL_REPLACE(0x140490480, (tiny::Get_Dword_Field<0x0>));
REIMPL_REPLACE(0x1404908b0, (tiny::Store_Byte_Field<0x44, 0x0>));
REIMPL_REPLACE(0x140491390, (tiny::Get_Dword_Field<0x1f0>));
REIMPL_REPLACE(0x140491ac0, (tiny::Deleting_Destructor_Thunk<0x8, 0x140491ae0>));
REIMPL_REPLACE(0x140491acc, (tiny::Deleting_Destructor_Thunk<0x18, 0x140491ae0>));
REIMPL_REPLACE(0x1404ae100, (tiny::Set_Byte_Field<0x48>));
REIMPL_REPLACE(0x1404b2010, (engine::config::Game_Constants_Float<0x180>));
REIMPL_REPLACE(0x1404b2050, (tiny::Get_Qword_Field<0x338>));
REIMPL_REPLACE(0x1404b2060, engine::modes::Galactic_Mode_Name);
REIMPL_REPLACE(0x1404b2070, (tiny::Get_Qword_Field<0x320>));
REIMPL_REPLACE(0x1404c2060, (tiny::Equals_Constant<58>));
REIMPL_REPLACE(0x1404c2070, (tiny::Equals_Constant<59>));
REIMPL_REPLACE(0x1404c2080, (tiny::Equals_Constant<1>));
REIMPL_REPLACE(0x1404c2090, (tiny::Equals_Constant<60>));
REIMPL_REPLACE(0x1404c20a0, (tiny::Equals_Constant<27>));
REIMPL_REPLACE(0x1404c20b0, (tiny::Equals_Constant<24>));
REIMPL_REPLACE(0x1404c20c0, (tiny::Equals_Constant<32>));
REIMPL_REPLACE(0x1404c20d0, (tiny::Equals_Constant<62>));
REIMPL_REPLACE(0x1404c20e0, (tiny::Equals_Constant<25>));
REIMPL_REPLACE(0x1404c20f0, (tiny::Equals_Constant<41>));
REIMPL_REPLACE(0x1404c2100, (tiny::Equals_Constant<18>));
REIMPL_REPLACE(0x1404c2110, (tiny::Equals_Constant<42>));
REIMPL_REPLACE(0x1404c2120, (tiny::Equals_Constant<43>));
REIMPL_REPLACE(0x1404c2130, (tiny::Equals_Constant<2>));
REIMPL_REPLACE(0x1404c2140, (tiny::Equals_Constant<45>));
REIMPL_REPLACE(0x1404c2150, (tiny::Equals_Constant<22>));
REIMPL_REPLACE(0x1404c2160, (tiny::Equals_Constant<3>));
REIMPL_REPLACE(0x1404c2170, (tiny::Equals_Constant<44>));
REIMPL_REPLACE(0x1404c2180, (tiny::Equals_Constant<26>));
REIMPL_REPLACE(0x1404c21a0, (tiny::Equals_Constant<100>));
REIMPL_REPLACE(0x1404c2220, (tiny::Equals_Constant<63>));
REIMPL_REPLACE(0x1404c2230, (tiny::Equals_Constant<14>));
REIMPL_REPLACE(0x1404c2240, (tiny::Equals_Constant<64>));
REIMPL_REPLACE(0x1404c2250, (tiny::Equals_Constant<33>));
REIMPL_REPLACE(0x1404c2270, (tiny::Equals_Constant<17>));
REIMPL_REPLACE(0x1404c22f0, (tiny::Equals_Constant<29>));
REIMPL_REPLACE(0x1404c2300, (tiny::Equals_Constant<4>));
REIMPL_REPLACE(0x1404c2310, (tiny::Equals_Constant<23>));
REIMPL_REPLACE(0x1404c2320, (tiny::Equals_Constant<37>));
REIMPL_REPLACE(0x1404c2330, (tiny::Equals_Constant<65>));
REIMPL_REPLACE(0x1404c2340, (tiny::Equals_Constant<38>));
REIMPL_REPLACE(0x1404c2360, (tiny::Equals_Constant<101>));
REIMPL_REPLACE(0x1404c23f0, (tiny::Equals_Constant<105>));
REIMPL_REPLACE(0x1404c2470, (tiny::Equals_Constant<39>));
REIMPL_REPLACE(0x1404c2480, (tiny::Equals_Constant<61>));
REIMPL_REPLACE(0x1404c2490, (tiny::Equals_Constant<40>));
REIMPL_REPLACE(0x1404c24a0, (tiny::Equals_Constant<35>));
REIMPL_REPLACE(0x1404c24b0, (tiny::Equals_Constant<66>));
REIMPL_REPLACE(0x1404c2530, (tiny::Equals_Constant<69>));
REIMPL_REPLACE(0x1404c2550, (tiny::Equals_Constant<5>));
REIMPL_REPLACE(0x1404c2560, (tiny::Equals_Constant<6>));
REIMPL_REPLACE(0x1404c2570, (tiny::Equals_Constant<7>));
REIMPL_REPLACE(0x1404c2580, (tiny::Equals_Constant<9>));
REIMPL_REPLACE(0x1404c25a0, (tiny::Equals_Constant<91>));
REIMPL_REPLACE(0x1404c2630, (tiny::Equals_Constant<92>));
REIMPL_REPLACE(0x1404c26b0, (tiny::Equals_Constant<70>));
REIMPL_REPLACE(0x1404c26d0, (tiny::Equals_Constant<94>));
REIMPL_REPLACE(0x1404c2750, (tiny::Equals_Constant<71>));
REIMPL_REPLACE(0x1404c2770, (tiny::Equals_Constant<93>));
REIMPL_REPLACE(0x1404c2800, (tiny::Equals_Constant<96>));
REIMPL_REPLACE(0x1404c2890, (tiny::Equals_Constant<102>));
REIMPL_REPLACE(0x1404c2920, (tiny::Equals_Constant<95>));
REIMPL_REPLACE(0x1404c29b0, (tiny::Equals_Constant<103>));
REIMPL_REPLACE(0x1404c2a40, (tiny::Equals_Constant<98>));
REIMPL_REPLACE(0x1404c2ac0, (tiny::Equals_Constant<72>));
REIMPL_REPLACE(0x1404c2ad0, (tiny::Equals_Constant<20>));
REIMPL_REPLACE(0x1404c2b50, (tiny::Equals_Constant<73>));
REIMPL_REPLACE(0x1404c2b70, (tiny::Equals_Constant<21>));
REIMPL_REPLACE(0x1404c2b80, (tiny::Equals_Constant<77>));
REIMPL_REPLACE(0x1404c2bc0, (tiny::Equals_Constant<8>));
REIMPL_REPLACE(0x1404c2bd0, (tiny::Equals_Constant<67>));
REIMPL_REPLACE(0x1404c2bf0, (tiny::Equals_Constant<74>));
REIMPL_REPLACE(0x1404c2c70, (tiny::Equals_Constant<28>));
REIMPL_REPLACE(0x1404c2c80, (tiny::Equals_Constant<10>));
REIMPL_REPLACE(0x1404c2c90, (tiny::Equals_Constant<75>));
REIMPL_REPLACE(0x1404c2ca0, (tiny::Equals_Constant<30>));
REIMPL_REPLACE(0x1404c2cb0, (tiny::Equals_Constant<11>));
REIMPL_REPLACE(0x1404c2cc0, (tiny::Equals_Constant<76>));
REIMPL_REPLACE(0x1404c2ce0, (tiny::Equals_Constant<104>));
REIMPL_REPLACE(0x1404c2d60, (tiny::Equals_Constant<34>));
REIMPL_REPLACE(0x1404c2d70, (tiny::Equals_Constant<49>));
REIMPL_REPLACE(0x1404c2d80, (tiny::Equals_Constant<78>));
REIMPL_REPLACE(0x1404c2d90, (tiny::Equals_Constant<12>));
REIMPL_REPLACE(0x1404c2da0, (tiny::Equals_Constant<68>));
REIMPL_REPLACE(0x1404c2db0, (tiny::Equals_Constant<15>));
REIMPL_REPLACE(0x1404c2dc0, (tiny::Equals_Constant<79>));
REIMPL_REPLACE(0x1404c2dd0, (tiny::Equals_Constant<86>));
REIMPL_REPLACE(0x1404c2de0, (tiny::Equals_Constant<16>));
REIMPL_REPLACE(0x1404c2df0, (tiny::Equals_Constant<80>));
REIMPL_REPLACE(0x1404c2e10, (tiny::Equals_Constant<97>));
REIMPL_REPLACE(0x1404c2e90, (tiny::Equals_Constant<81>));
REIMPL_REPLACE(0x1404c2ea0, (tiny::Equals_Constant<82>));
REIMPL_REPLACE(0x1404c2eb0, (tiny::Equals_Constant<83>));
REIMPL_REPLACE(0x1404c2ec0, (tiny::Equals_Constant<84>));
REIMPL_REPLACE(0x1404c2ed0, (tiny::Equals_Constant<85>));
REIMPL_REPLACE(0x1404c2f80, (tiny::Equals_Constant<87>));
REIMPL_REPLACE(0x1404c3070, (tiny::Deleting_Destructor_Thunk<0x8, 0x1404c3360>));
REIMPL_REPLACE(0x1404c307c, (tiny::Deleting_Destructor_Thunk<0x18, 0x1404c3360>));
REIMPL_REPLACE(0x1404c3120, (tiny::Equals_Constant<88>));
REIMPL_REPLACE(0x1404c3130, (tiny::Equals_Constant<89>));
REIMPL_REPLACE(0x1404c3140, (tiny::Equals_Constant<90>));
REIMPL_REPLACE(0x1404c3150, (tiny::Equals_Constant<19>));
REIMPL_REPLACE(0x1404c3190, (tiny::Equals_Constant<46>));
REIMPL_REPLACE(0x1404c31a0, (tiny::Equals_Constant<47>));
REIMPL_REPLACE(0x1404c31c0, (tiny::Equals_Constant<99>));
REIMPL_REPLACE(0x1404c3240, (tiny::Equals_Constant<48>));
REIMPL_REPLACE(0x1404c3250, (tiny::Equals_Constant<50>));
REIMPL_REPLACE(0x1404c3260, (tiny::Equals_Constant<51>));
REIMPL_REPLACE(0x1404c3270, (tiny::Equals_Constant<52>));
REIMPL_REPLACE(0x1404c3280, (tiny::Equals_Constant<54>));
REIMPL_REPLACE(0x1404c3290, (tiny::Equals_Constant<13>));
REIMPL_REPLACE(0x1404c32a0, (tiny::Equals_Constant<55>));
REIMPL_REPLACE(0x1404c32b0, (tiny::Equals_Constant<56>));
REIMPL_REPLACE(0x1404c32c0, (tiny::Equals_Constant<57>));
REIMPL_REPLACE(0x1404c3700, (tiny::Dword_Field_Equals<0x3c, 0>));
REIMPL_REPLACE(0x1404c68d0, (tiny::Deleting_Destructor_Thunk<0x8, 0x1404c68f0>));
REIMPL_REPLACE(0x1404c68dc, (tiny::Deleting_Destructor_Thunk<0x18, 0x1404c68f0>));
REIMPL_REPLACE(0x1404d6b90, (tiny::Set_Dword_Field<0x28>));
REIMPL_REPLACE(0x1404d7730, (engine::config::Game_Constants_Float<0x11720>));
REIMPL_REPLACE(0x1404d7740, (engine::config::Game_Constants_Float<0x11728>));
REIMPL_REPLACE(0x1404d77c0, engine::modes::Space_Mode_Name);
REIMPL_REPLACE(0x1404d77d0, (tiny::Get_Qword_Field<0x380>));
REIMPL_REPLACE(0x1404d9d40, (tiny::Store_Dword_Field<0x8, 0x1010101>));
REIMPL_REPLACE(0x1404e1e00, (tiny::Field_Address<0xd0>));
REIMPL_REPLACE(0x1404ea370, (tiny::Deleting_Destructor_Thunk<0x8, 0x1404ea390>));
REIMPL_REPLACE(0x1404ea37c, (tiny::Deleting_Destructor_Thunk<0x18, 0x1404ea390>));
REIMPL_REPLACE(0x1404f3324, (tiny::Deleting_Destructor_Thunk<0x8, 0x1404f3340>));
REIMPL_REPLACE(0x1404f3330, (tiny::Deleting_Destructor_Thunk<0x18, 0x1404f3340>));
REIMPL_REPLACE(0x1404f3ba0, (tiny::Get_Dword_Through_Second<0xc8, 0x18>));
REIMPL_REPLACE(0x1404f3bb0, (tiny::Get_Qword_Through_Second<0xc8, 0x48>));
REIMPL_REPLACE(0x1404f47a8, (tiny::Deleting_Destructor_Thunk<0x8, 0x1404f47c0>));
REIMPL_REPLACE(0x1404f47b4, (tiny::Deleting_Destructor_Thunk<0x18, 0x1404f47c0>));
REIMPL_REPLACE(0x1404f5930, engine::production::Unit_Damaged_Descriptor);
REIMPL_REPLACE(0x1404f8720, (tiny::Deleting_Destructor_Thunk<0x8, 0x1404f8740>));
REIMPL_REPLACE(0x1404f872c, (tiny::Deleting_Destructor_Thunk<0x18, 0x1404f8740>));
REIMPL_REPLACE(0x140500918, (tiny::Deleting_Destructor_Thunk<0x8, 0x140500930>));
REIMPL_REPLACE(0x140500924, (tiny::Deleting_Destructor_Thunk<0x18, 0x140500930>));
REIMPL_REPLACE(0x14050257c, (tiny::Deleting_Destructor_Thunk<0x8, 0x1405025a0>));
REIMPL_REPLACE(0x140502588, (tiny::Deleting_Destructor_Thunk<0x18, 0x1405025a0>));
REIMPL_REPLACE(0x140504794, (tiny::Deleting_Destructor_Thunk<0x10, 0x1405047a0>));
REIMPL_REPLACE(0x14051185c, (tiny::Deleting_Destructor_Thunk<0x30, 0x140511870>));
REIMPL_REPLACE(0x140511940, engine::lua::Invasion_Status_Type);
REIMPL_REPLACE(0x140511f04, (tiny::Deleting_Destructor_Thunk<0x30, 0x140511f10>));
REIMPL_REPLACE(0x140512080, (tiny::Global_Address<0x140a2bf80>));
REIMPL_REPLACE(0x1405177d0, (leaf::crc32_bytes_Entry));
REIMPL_REPLACE(0x1405247b4, (tiny::Deleting_Destructor_Thunk<0x8, 0x1405247d0>));
REIMPL_REPLACE(0x1405247c0, (tiny::Deleting_Destructor_Thunk<0x18, 0x1405247d0>));
REIMPL_REPLACE(0x14052b0fc, engine::abilities::Delete_Corruption_Adjusted);
REIMPL_REPLACE(0x14052bde0, engine::abilities::Corruption_Name);
REIMPL_REPLACE(0x140530f20, engine::story_log::Type_Descriptor);
REIMPL_REPLACE(0x140530f80, (tiny::Store_Byte_Field<0x58, 0x1>));
REIMPL_REPLACE(0x140530f88, (tiny::Deleting_Destructor_Thunk<0x8, 0x140530fa0>));
REIMPL_REPLACE(0x140530f94, (tiny::Deleting_Destructor_Thunk<0x18, 0x140530fa0>));
// 0x140532b9c: native retreat_coordinator.cpp; shared 0x18 owner keeps its own deleting alias.
REIMPL_REPLACE(0x140533490, (engine::config::Game_Constants_Float<0x1170c>));
// 0x140534bfc: native retreat_coordinator.cpp; shared 0x18 owner keeps its own deleting alias.
REIMPL_REPLACE(0x140536ed0, (tiny::Deleting_Destructor_Thunk<0x8, 0x140536ef0>));
REIMPL_REPLACE(0x140536edc, (tiny::Deleting_Destructor_Thunk<0x18, 0x140536ef0>));
REIMPL_REPLACE(0x1405370c0, (tiny::Global_Address<0x140891658>));
REIMPL_REPLACE(0x14053d988, (tiny::Deleting_Destructor_Thunk<0x8, 0x14053d9a0>));
REIMPL_REPLACE(0x14053d994, (tiny::Deleting_Destructor_Thunk<0x18, 0x14053d9a0>));
REIMPL_REPLACE(0x14053e2f0, (tiny::Store_Dword_Field<0x18, 0x3fffff>));
REIMPL_REPLACE(0x140540540, (+[]()->const void* {return engine::lua::Bink_Movie_Status_Type();}));
REIMPL_REPLACE(0x140546580, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::RetryDialog);}));
REIMPL_REPLACE(0x140546920, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::GameMessage);}));
REIMPL_REPLACE(0x140546590, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::AddPlanetHighlight);}));
REIMPL_REPLACE(0x1405465a0, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::AddRadarBlip);}));
namespace {const void* Game_Type_ApplyMarkup(){return engine::lua::Game_Command_Type(engine::lua::Game_Command::ApplyMarkup);}}
REIMPL_REPLACE(0x1405465b0, Game_Type_ApplyMarkup);
namespace {const void* Assemble_Fleet_Type(){return engine::lua::Game_Command_Type(engine::lua::Game_Command::AssembleFleet);}}
REIMPL_REPLACE(0x1405465c0, Assemble_Fleet_Type);
REIMPL_REPLACE(0x1405465d0, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::CancelFastForward);}));
REIMPL_REPLACE(0x1405465e0, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::StoryFlag);}));
REIMPL_REPLACE(0x1405465f0, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::EnableDistanceFog);}));
namespace {const void* Game_Type_EvaluateGalactic(){return engine::lua::Game_Command_Type(engine::lua::Game_Command::EvaluateGalactic);}}
REIMPL_REPLACE(0x140546600, Game_Type_EvaluateGalactic);
namespace {const void* Game_Type_EvaluatePerception(){return engine::lua::Game_Command_Type(engine::lua::Game_Command::EvaluatePerception);}}
REIMPL_REPLACE(0x140546610, Game_Type_EvaluatePerception);
namespace {const void* Game_Type_EvaluateTypeList(){return engine::lua::Game_Command_Type(engine::lua::Game_Command::EvaluateTypeList);}}
REIMPL_REPLACE(0x140546620, Game_Type_EvaluateTypeList);
REIMPL_REPLACE(0x140546630, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::FindAllObjects);}));
REIMPL_REPLACE(0x140546640, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::BestLocalThreatCenter);}));
namespace {const void* Game_Type_FindDeadlyEnemy(){return engine::lua::Game_Command_Type(engine::lua::Game_Command::FindDeadlyEnemy);}}
REIMPL_REPLACE(0x140546650, Game_Type_FindDeadlyEnemy);
namespace {const void* Game_Type_FindNearest(){return engine::lua::Game_Command_Type(engine::lua::Game_Command::FindNearest);}}
REIMPL_REPLACE(0x140546660, Game_Type_FindNearest);
REIMPL_REPLACE(0x140546670, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::NearestSpaceField);}));
REIMPL_REPLACE(0x140546680, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::FindPlayer);}));
namespace {const void* Find_Stage_Area_Type(){return engine::lua::Find_Command_Type(engine::lua::Find_Command::StageArea);}}
REIMPL_REPLACE(0x140546690, Find_Stage_Area_Type);
REIMPL_REPLACE(0x1405466a0, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::GUIButtonIcon);}));
REIMPL_REPLACE(0x1405466b0, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::GUIBlink);}));
REIMPL_REPLACE(0x1405466c0, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::GUIColor);}));
REIMPL_REPLACE(0x1405466d0, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::GUIEnable);}));
REIMPL_REPLACE(0x1405466e0, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::GUIFlash);}));
REIMPL_REPLACE(0x1405466f0, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::GUIPlayAnim);}));
REIMPL_REPLACE(0x140546700, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::GUIStopAnim);}));
REIMPL_REPLACE(0x140546710, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::GUIStopFlash);}));
REIMPL_REPLACE(0x140546720, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::GUIText);}));
REIMPL_REPLACE(0x140546730, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::GUIVisibility);}));
REIMPL_REPLACE(0x140546740, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::GUITextColor);}));
REIMPL_REPLACE(0x140546750, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::MostDefended);}));
namespace {const void* Game_Type_NextGroundbase(){return engine::lua::Game_Command_Type(engine::lua::Game_Command::NextGroundbase);}}
REIMPL_REPLACE(0x140546760, Game_Type_NextGroundbase);
namespace {const void* Game_Type_NextStarbase(){return engine::lua::Game_Command_Type(engine::lua::Game_Command::NextStarbase);}}
REIMPL_REPLACE(0x140546770, Game_Type_NextStarbase);
REIMPL_REPLACE(0x140546780, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::StoryPlot);}));
namespace {const void* Game_Type_GiveDesireBonus(){return engine::lua::Game_Command_Type(engine::lua::Game_Command::GiveDesireBonus);}}
REIMPL_REPLACE(0x140546790, Game_Type_GiveDesireBonus);
namespace {const void* Game_Type_IsCampaign(){return engine::lua::Game_Command_Type(engine::lua::Game_Command::IsCampaign);}}
REIMPL_REPLACE(0x1405467a0, Game_Type_IsCampaign);
REIMPL_REPLACE(0x1405467b0, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::AsteroidField);}));
REIMPL_REPLACE(0x1405467c0, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::IonStorm);}));
REIMPL_REPLACE(0x1405467d0, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::Nebula);}));
REIMPL_REPLACE(0x1405467e0, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::AddObjective);}));
REIMPL_REPLACE(0x1405467f0, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::AllowLocalizedSFX);}));
REIMPL_REPLACE(0x140546800, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::CameraToFollow);}));
REIMPL_REPLACE(0x140546810, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::CinematicZoom);}));
REIMPL_REPLACE(0x140546820, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::CinematicTransport);}));
REIMPL_REPLACE(0x140546960, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::HideObject);}));
REIMPL_REPLACE(0x140546830, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::CreateGenericObject);}));
REIMPL_REPLACE(0x140546840, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::CreatePosition);}));
REIMPL_REPLACE(0x140546850, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::EndCinematicCleanup);}));
REIMPL_REPLACE(0x140546860, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::EnableFog);}));
REIMPL_REPLACE(0x140546870, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::EndCinematicCamera);}));
REIMPL_REPLACE(0x140546880, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::EndCinematicMode);}));
REIMPL_REPLACE(0x140546890, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::FadeOff);}));
REIMPL_REPLACE(0x1405468a0, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::FadeOn);}));
REIMPL_REPLACE(0x1405468b0, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::FadeScreenIn);}));
REIMPL_REPLACE(0x1405468c0, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::FadeScreenOut);}));
REIMPL_REPLACE(0x1405468d0, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::FindAllHints);}));
REIMPL_REPLACE(0x1405468e0, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::FindHint);}));
namespace {const void* Game_Type_FindObjectType(){return engine::lua::Game_Command_Type(engine::lua::Game_Command::FindObjectType);}}
REIMPL_REPLACE(0x1405468f0, Game_Type_FindObjectType);
namespace {const void* Game_Type_FindPath(){return engine::lua::Game_Command_Type(engine::lua::Game_Command::FindPath);}}
REIMPL_REPLACE(0x140546900, Game_Type_FindPath);
REIMPL_REPLACE(0x140546910, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::ForceWeather);}));
REIMPL_REPLACE(0x140546930, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::GameRandom);}));
REIMPL_REPLACE(0x140546940, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::GetGameMode);}));
REIMPL_REPLACE(0x140546950, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::CurrentTime);}));
// Hide_Object descriptor uses the complete shared command owner above.
REIMPL_REPLACE(0x140546970, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::HideSubObject);}));
REIMPL_REPLACE(0x140546980, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::IsMultiplayerMode);}));
REIMPL_REPLACE(0x140546990, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::LetterBoxIn);}));
REIMPL_REPLACE(0x1405469a0, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::LetterBoxOff);}));
REIMPL_REPLACE(0x1405469b0, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::LetterBoxOn);}));
REIMPL_REPLACE(0x1405469c0, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::LetterBoxOut);}));
REIMPL_REPLACE(0x1405469d0, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::LockControls);}));
REIMPL_REPLACE(0x1405469e0, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::MasterVolumeRestore);}));
REIMPL_REPLACE(0x1405469f0, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::PlayBinkMovie);}));
REIMPL_REPLACE(0x140546a00, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::PlayMusic);}));
REIMPL_REPLACE(0x140546a10, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::PointCamera);}));
REIMPL_REPLACE(0x140546a20, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::PromoteSpaceLayer);}));
REIMPL_REPLACE(0x140546a30, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::Reinforce);}));
REIMPL_REPLACE(0x140546a40, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::RemoveAllText);}));
REIMPL_REPLACE(0x140546a50, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::ResumeHyperspaceIn);}));
REIMPL_REPLACE(0x140546a60, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::ResumeModeMusic);}));
REIMPL_REPLACE(0x140546a70, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::RotateCameraBy);}));
REIMPL_REPLACE(0x140546a80, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::RotateCameraTo);}));
REIMPL_REPLACE(0x140546a90, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::ScrollCameraTo);}));
REIMPL_REPLACE(0x140546aa0, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::SetCinematicCameraKey);}));
REIMPL_REPLACE(0x140546ab0, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::SetCinematicEnvironment);}));
REIMPL_REPLACE(0x140546ac0, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::SetCinematicTargetKey);}));
REIMPL_REPLACE(0x140546ad0, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::SetNewEnvironment);}));
REIMPL_REPLACE(0x140546ae0, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::Spawn);}));
REIMPL_REPLACE(0x140546af0, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::StartCinematicCamera);}));
REIMPL_REPLACE(0x140546b00, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::StartCinematicMode);}));
REIMPL_REPLACE(0x140546b10, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::StartCinematicSpaceRetreat);}));
REIMPL_REPLACE(0x140546b20, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::StopAllMusic);}));
REIMPL_REPLACE(0x140546b30, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::StopAllSpeech);}));
REIMPL_REPLACE(0x140546b40, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::StopBinkMovie);}));
namespace {const void* Game_Type_StoryEvent(){return engine::lua::Game_Command_Type(engine::lua::Game_Command::StoryEvent);}}
REIMPL_REPLACE(0x140546b50, Game_Type_StoryEvent);
REIMPL_REPLACE(0x140546b60, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::SuspendAI);}));
REIMPL_REPLACE(0x140546b70, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::TransitionCinematicCameraKey);}));
REIMPL_REPLACE(0x140546b80, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::TransitionCinematicTargetKey);}));
REIMPL_REPLACE(0x140546b90, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::TransitionToTacticalCamera);}));
REIMPL_REPLACE(0x140546ba0, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::WeatherAudioPause);}));
REIMPL_REPLACE(0x140546bb0, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::ZoomCamera);}));
REIMPL_REPLACE(0x140546bc0, (+[](){return engine::lua::Game_Command_Type(engine::lua::Game_Command::OppositeShield);}));
namespace {const void* Play_Lightning_Type(){return engine::lua::Game_Command_Type(engine::lua::Game_Command::PlayLightning);}}
REIMPL_REPLACE(0x140546bd0, Play_Lightning_Type);
REIMPL_REPLACE(0x140546be0, engine::lua::Produce_Command_Type);
REIMPL_REPLACE(0x140546bf0, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::ProjectRange);}));
namespace {const void* Game_Type_PurgeGoals(){return engine::lua::Game_Command_Type(engine::lua::Game_Command::PurgeGoals);}}
REIMPL_REPLACE(0x140546c00, Game_Type_PurgeGoals);
REIMPL_REPLACE(0x140546c10, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::RemovePlanetHighlight);}));
REIMPL_REPLACE(0x140546c20, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::RemoveRadarBlip);}));
REIMPL_REPLACE(0x140546c30, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::SpawnReinforcementPool);}));
REIMPL_REPLACE(0x140546c40, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::SpawnSpecialWeapon);}));
namespace {const void* Game_Type_WaitGroundbase(){return engine::lua::Game_Command_Type(engine::lua::Game_Command::WaitGroundbase);}}
REIMPL_REPLACE(0x140546c50, Game_Type_WaitGroundbase);
namespace {const void* Game_Type_WaitStarbase(){return engine::lua::Game_Command_Type(engine::lua::Game_Command::WaitStarbase);}}
REIMPL_REPLACE(0x140546c60, Game_Type_WaitStarbase);
REIMPL_REPLACE(0x140549114, (tiny::Deleting_Destructor_Thunk<0x8, 0x140549130>));
REIMPL_REPLACE(0x140549120, (tiny::Deleting_Destructor_Thunk<0x18, 0x140549130>));
REIMPL_REPLACE(0x140549dfc, (tiny::Deleting_Destructor_Thunk<0x8, 0x140549e20>));
REIMPL_REPLACE(0x140549e08, (tiny::Deleting_Destructor_Thunk<0x18, 0x140549e20>));
REIMPL_REPLACE(0x140559250, (tiny::Set_Dword_Field<0x48>));
REIMPL_REPLACE(0x140562060, (tiny::Get_Dword_Field<0x14>));
REIMPL_REPLACE(0x14056591c, (tiny::Deleting_Destructor_Thunk<0x8, 0x140565930>));
REIMPL_REPLACE(0x1405659b0, (tiny::Global_Address<0x140899c18>));
REIMPL_REPLACE(0x140569688, (tiny::Deleting_Destructor_Thunk<0x8, 0x1405696a0>));
REIMPL_REPLACE(0x140569694, (tiny::Deleting_Destructor_Thunk<0x18, 0x1405696a0>));
REIMPL_REPLACE(0x140569f40, (tiny::Global_Address<0x140899fa8>));
REIMPL_REPLACE(0x14056ab20, (tiny::Deleting_Destructor_Thunk<0x8, 0x14056ab40>));
REIMPL_REPLACE(0x14056ab2c, (tiny::Deleting_Destructor_Thunk<0x18, 0x14056ab40>));
REIMPL_REPLACE(0x14056bcec, (tiny::Deleting_Destructor_Thunk<0x8, 0x14056bd10>));
REIMPL_REPLACE(0x14056bcf8, (tiny::Deleting_Destructor_Thunk<0x18, 0x14056bd10>));
REIMPL_REPLACE(0x1405703dc, (tiny::Deleting_Destructor_Thunk<0x28, 0x140570460>));
REIMPL_REPLACE(0x1405759a0, (tiny::Get_Byte_Field<0x48>));
REIMPL_REPLACE(0x1405791e0, (tiny::Get_Qword_Field<0x60>));
REIMPL_REPLACE(0x1405797e0, engine::lua::Ability_Status_Descriptor);
REIMPL_REPLACE(0x1405797f0, engine::lua::Game_Object_Wrapper_Type);
REIMPL_REPLACE(0x140579800, (tiny::Global_Address<0x140a44950>));
REIMPL_REPLACE(0x140579810, (tiny::Global_Address<0x140a44930>));
REIMPL_REPLACE(0x14057f290, (tiny::Store_Byte_Field<0x10, 0x1>));
REIMPL_REPLACE(0x14058b840, (tiny::Deleting_Destructor_Thunk<0x8, 0x14058b860>));
REIMPL_REPLACE(0x14058b84c, (tiny::Deleting_Destructor_Thunk<0x18, 0x14058b860>));
REIMPL_REPLACE(0x14058c6bc, (tiny::Deleting_Destructor_Thunk<0x8, 0x14058c6e0>));
REIMPL_REPLACE(0x14058c6c8, (tiny::Deleting_Destructor_Thunk<0x18, 0x14058c6e0>));
REIMPL_REPLACE(0x14058d840, (tiny::Deleting_Destructor_Thunk<0x8, 0x14058d860>));
REIMPL_REPLACE(0x14058d84c, (tiny::Deleting_Destructor_Thunk<0x18, 0x14058d860>));
REIMPL_REPLACE(0x14058e280, (tiny::Deleting_Destructor_Thunk<0x8, 0x14058e2a0>));
REIMPL_REPLACE(0x14058e28c, (tiny::Deleting_Destructor_Thunk<0x18, 0x14058e2a0>));
REIMPL_REPLACE(0x14058efb8, (tiny::Deleting_Destructor_Thunk<0x8, 0x14058efd0>));
REIMPL_REPLACE(0x14058efc4, (tiny::Deleting_Destructor_Thunk<0x18, 0x14058efd0>));
REIMPL_REPLACE(0x14058f468, (tiny::Deleting_Destructor_Thunk<0x8, 0x14058f480>));
REIMPL_REPLACE(0x14058f474, (tiny::Deleting_Destructor_Thunk<0x18, 0x14058f480>));
REIMPL_REPLACE(0x140591ecc, (tiny::Deleting_Destructor_Thunk<0x8, 0x140591ef0>));
REIMPL_REPLACE(0x140591ed8, (tiny::Deleting_Destructor_Thunk<0x18, 0x140591ef0>));
REIMPL_REPLACE(0x140592644, engine::abilities::Delete_Stealth_Adjusted);
REIMPL_REPLACE(0x140592e20, engine::abilities::Stealth_Name);
REIMPL_REPLACE(0x1405932d4, (tiny::Deleting_Destructor_Thunk<0x8, 0x1405932f0>));
REIMPL_REPLACE(0x1405932e0, (tiny::Deleting_Destructor_Thunk<0x18, 0x1405932f0>));
REIMPL_REPLACE(0x1405ab630, (tiny::Global_Address<0x1408a3980>));
REIMPL_REPLACE(0x1405b0734,engine::abilities::Delete_Tactical_Bribe_Adjusted);
REIMPL_REPLACE(0x1405b0ea0, (tiny::Get_Float_Field<0x17c>));
REIMPL_REPLACE(0x1405b0eb0, (tiny::Get_Float_Field<0x178>));
REIMPL_REPLACE(0x1405b0f60,engine::abilities::Tactical_Bribe_Name);
REIMPL_REPLACE(0x1405b135c, engine::abilities::Delete_Remove_Corruption_Adjusted);
REIMPL_REPLACE(0x1405b1760, (tiny::Global_Address<0x1408a3f58>));
REIMPL_REPLACE(0x1405b18a0, engine::abilities::Delete_Galactic_Sabotage_Adjusted);
REIMPL_REPLACE(0x1405b20b0, engine::abilities::Galactic_Sabotage_Name);
REIMPL_REPLACE(0x1405c3bc0, (tiny::Deleting_Destructor_Thunk<0x8, 0x1405c3be0>));
REIMPL_REPLACE(0x1405c3bcc, (tiny::Deleting_Destructor_Thunk<0x18, 0x1405c3be0>));
REIMPL_REPLACE(0x1405c8a64, (tiny::Deleting_Destructor_Thunk<0x8, 0x1405c8a80>));
REIMPL_REPLACE(0x1405c8a70, (tiny::Deleting_Destructor_Thunk<0x18, 0x1405c8a80>));
REIMPL_REPLACE(0x1405ca380, (tiny::Global_Address<0x1408a64e8>));
REIMPL_REPLACE(0x1405d6d3c, (tiny::Deleting_Destructor_Thunk<0x8, 0x1405d6d60>));
REIMPL_REPLACE(0x1405d6d48, (tiny::Deleting_Destructor_Thunk<0x18, 0x1405d6d60>));
REIMPL_REPLACE(0x1405ea810, (tiny::Forward<0x1405e98a0>));
REIMPL_REPLACE(0x1405ea8e0, (tiny::Global_Address<0x1408a84c8>));
REIMPL_REPLACE(0x1405f6220, (tiny::Global_Address<0x140a441b0>));
REIMPL_REPLACE(0x1405f6924, (tiny::Deleting_Destructor_Thunk<0x10, 0x1405f6940>));
REIMPL_REPLACE(0x1405f6930, (tiny::Deleting_Destructor_Thunk<0x20, 0x1405f6940>));
REIMPL_REPLACE(0x1405f6fa0, (tiny::Get_Qword_Field_Plus<0x60, 64>));
REIMPL_REPLACE(0x1405f7020, (tiny::Forward_Field<0x58, 0x1406021a0>));
REIMPL_REPLACE(0x1405f7030, engine::ai::Plan_Behavior_Diagnostic_Type);
REIMPL_REPLACE(0x1405f7650, (tiny::Get_Byte_Field<0x98>));
REIMPL_REPLACE(0x1405f8360, (tiny::Set_Byte_Field<0x98>));
REIMPL_REPLACE(0x1405fcd80, (tiny::Global_Address<0x140a441f0>));
REIMPL_REPLACE(0x1405fcd90, engine::ai::Task_Force_Descriptor);
REIMPL_REPLACE(0x1406021a0, (tiny::Get_Qword_Field<0x28>));
REIMPL_REPLACE(0x1406021b0, (engine::lua::Player_Wrapper_Type));
REIMPL_REPLACE(0x1406058d0, engine::lua::Type_Wrapper_Type);
REIMPL_REPLACE(0x14060c650, (tiny::Get_Byte_Field<0x8>));
REIMPL_REPLACE(0x14060c6c0, (tiny::Get_Dword_Field<0x80>));
REIMPL_REPLACE(0x14060c6d0, (tiny::Get_Dword_Field<0xc>));
REIMPL_REPLACE(0x14060c6e0, (tiny::Get_Dword_Field<0x138>));
REIMPL_REPLACE(0x14060e014, (+[](void* p,std::uint32_t flags)->void* {return engine::lua::Delete_Target_Wrapper(static_cast<char*>(p)-0x28,flags);}));
REIMPL_REPLACE(0x14060e630, engine::lua::Target_Wrapper_Type);
REIMPL_REPLACE(0x14060ed30, engine::lua::Position_Type);
REIMPL_REPLACE(0x140615c44, engine::abilities::Delete_Neutralize_Adjusted);
REIMPL_REPLACE(0x1406166c0, (tiny::Global_Address<0x1408ac6d0>));
REIMPL_REPLACE(0x140618750, engine::abilities::Delete_Slicer_Adjusted);
REIMPL_REPLACE(0x140618e20, (tiny::Global_Address<0x1408acd10>));
REIMPL_REPLACE(0x14061aac0,engine::abilities::Black_Market_Name);
REIMPL_REPLACE(0x14061b4bc,engine::abilities::Delete_Hack_Super_Weapon_Adjusted);
REIMPL_REPLACE(0x14061b780,engine::abilities::Hack_Super_Weapon_Name);
REIMPL_REPLACE(0x14061bcd0, (tiny::Deleting_Destructor_Thunk<0x8, 0x14061bcf0>));
REIMPL_REPLACE(0x14061bcdc, (tiny::Deleting_Destructor_Thunk<0x18, 0x14061bcf0>));
REIMPL_REPLACE(0x14061c8e4, (tiny::Deleting_Destructor_Thunk<0x8, 0x14061c900>));
REIMPL_REPLACE(0x14061c8f0, (tiny::Deleting_Destructor_Thunk<0x18, 0x14061c900>));
REIMPL_REPLACE(0x14061d510, (tiny::Global_Address<0x1408adae8>));
REIMPL_REPLACE(0x140621260, (tiny::Deleting_Destructor_Thunk<0x8, 0x140621280>));
REIMPL_REPLACE(0x14062126c, (tiny::Deleting_Destructor_Thunk<0x18, 0x140621280>));
REIMPL_REPLACE(0x14062175c, (tiny::Deleting_Destructor_Thunk<0x8, 0x140621780>));
REIMPL_REPLACE(0x140621768, (tiny::Deleting_Destructor_Thunk<0x18, 0x140621780>));
REIMPL_REPLACE(0x140622360, (tiny::Global_Address<0x1408ae0f8>));
REIMPL_REPLACE(0x140622368, (tiny::Deleting_Destructor_Thunk<0x8, 0x140622380>));
REIMPL_REPLACE(0x140622374, (tiny::Deleting_Destructor_Thunk<0x18, 0x140622380>));
REIMPL_REPLACE(0x140623330, (tiny::Global_Address<0x1408ae5b0>));
REIMPL_REPLACE(0x1406240bc, (tiny::Deleting_Destructor_Thunk<0x8, 0x1406240e0>));
REIMPL_REPLACE(0x1406240c8, (tiny::Deleting_Destructor_Thunk<0x18, 0x1406240e0>));
REIMPL_REPLACE(0x140624220, (tiny::Deleting_Destructor_Thunk<0x8, 0x140624240>));
REIMPL_REPLACE(0x14062422c, (tiny::Deleting_Destructor_Thunk<0x18, 0x140624240>));
REIMPL_REPLACE(0x1406246f4, (tiny::Deleting_Destructor_Thunk<0x8, 0x140624710>));
REIMPL_REPLACE(0x140624700, (tiny::Deleting_Destructor_Thunk<0x18, 0x140624710>));
REIMPL_REPLACE(0x1406249c0, (tiny::Deleting_Destructor_Thunk<0x8, 0x1406249e0>));
REIMPL_REPLACE(0x1406249cc, (tiny::Deleting_Destructor_Thunk<0x18, 0x1406249e0>));
// Native SimpleSpace locomotor owner: game/behaviors/locomotor_runtime.cpp.
REIMPL_REPLACE(0x140627c5c, (tiny::Deleting_Destructor_Thunk<0x8, 0x140627c80>));
REIMPL_REPLACE(0x140627c68, (tiny::Deleting_Destructor_Thunk<0x18, 0x140627c80>));
REIMPL_REPLACE(0x140628d40, (tiny::Deleting_Destructor_Thunk<0x8, 0x140628d60>));
REIMPL_REPLACE(0x140628d4c, (tiny::Deleting_Destructor_Thunk<0x18, 0x140628d60>));
REIMPL_REPLACE(0x140629648, (tiny::Deleting_Destructor_Thunk<0x8, 0x140629660>));
REIMPL_REPLACE(0x140629654, (tiny::Deleting_Destructor_Thunk<0x18, 0x140629660>));
REIMPL_REPLACE(0x140629eac, (tiny::Deleting_Destructor_Thunk<0x8, 0x140629ed0>));
REIMPL_REPLACE(0x140629eb8, (tiny::Deleting_Destructor_Thunk<0x18, 0x140629ed0>));
REIMPL_REPLACE(0x14062a904, (tiny::Deleting_Destructor_Thunk<0x8, 0x14062a920>));
REIMPL_REPLACE(0x14062a910, (tiny::Deleting_Destructor_Thunk<0x18, 0x14062a920>));
REIMPL_REPLACE(0x14062ab80, (tiny::Deleting_Destructor_Thunk<0x8, 0x14062aba0>));
REIMPL_REPLACE(0x14062ab8c, (tiny::Deleting_Destructor_Thunk<0x18, 0x14062aba0>));
REIMPL_REPLACE(0x14062af00, (tiny::Deleting_Destructor_Thunk<0x8, 0x14062af20>));
REIMPL_REPLACE(0x14062af0c, (tiny::Deleting_Destructor_Thunk<0x18, 0x14062af20>));
REIMPL_REPLACE(0x14062c170, (tiny::Global_Address<0x1408afc20>));
REIMPL_REPLACE(0x14062dcc8, (tiny::Deleting_Destructor_Thunk<0x8, 0x14062dce0>));
REIMPL_REPLACE(0x14062dcd4, (tiny::Deleting_Destructor_Thunk<0x18, 0x14062dce0>));
REIMPL_REPLACE(0x14062ebe4, (tiny::Deleting_Destructor_Thunk<0x8, 0x14062ec00>));
REIMPL_REPLACE(0x14062ebf0, (tiny::Deleting_Destructor_Thunk<0x18, 0x14062ec00>));
REIMPL_REPLACE(0x14062ecb0, (tiny::Global_Address<0x1408aff60>));
REIMPL_REPLACE(0x14062f65c, (tiny::Deleting_Destructor_Thunk<0x8, 0x14062f680>));
REIMPL_REPLACE(0x14062f668, (tiny::Deleting_Destructor_Thunk<0x18, 0x14062f680>));
// Native TeamLocomotor name is registered in behaviors/locomotor_runtime.cpp.
REIMPL_REPLACE(0x140630678, (tiny::Deleting_Destructor_Thunk<0x8, 0x140630690>));
REIMPL_REPLACE(0x140630684, (tiny::Deleting_Destructor_Thunk<0x18, 0x140630690>));
REIMPL_REPLACE(0x140630ce0, (tiny::Deleting_Destructor_Thunk<0x8, 0x140630d00>));
REIMPL_REPLACE(0x140630cec, (tiny::Deleting_Destructor_Thunk<0x18, 0x140630d00>));
REIMPL_REPLACE(0x140630ebc, (tiny::Deleting_Destructor_Thunk<0x8, 0x140630ee0>));
REIMPL_REPLACE(0x140630ec8, (tiny::Deleting_Destructor_Thunk<0x18, 0x140630ee0>));
REIMPL_REPLACE(0x140631194, (tiny::Deleting_Destructor_Thunk<0x8, 0x1406311b0>));
REIMPL_REPLACE(0x1406311a0, (tiny::Deleting_Destructor_Thunk<0x18, 0x1406311b0>));
REIMPL_REPLACE(0x14063253c, (tiny::Deleting_Destructor_Thunk<0x8, 0x140632560>));
REIMPL_REPLACE(0x140632548, (tiny::Deleting_Destructor_Thunk<0x18, 0x140632560>));
REIMPL_REPLACE(0x1406326e4, (tiny::Deleting_Destructor_Thunk<0x8, 0x140632700>));
REIMPL_REPLACE(0x1406326f0, (tiny::Deleting_Destructor_Thunk<0x18, 0x140632700>));
REIMPL_REPLACE(0x140632e34, (tiny::Deleting_Destructor_Thunk<0x8, 0x140632e50>));
REIMPL_REPLACE(0x140632e40, (tiny::Deleting_Destructor_Thunk<0x18, 0x140632e50>));
REIMPL_REPLACE(0x140633954, (tiny::Deleting_Destructor_Thunk<0x8, 0x140633970>));
REIMPL_REPLACE(0x140633960, (tiny::Deleting_Destructor_Thunk<0x18, 0x140633970>));
REIMPL_REPLACE(0x140633a20, (tiny::Global_Address<0x1408b0f58>));
REIMPL_REPLACE(0x140635098, (tiny::Deleting_Destructor_Thunk<0x8, 0x1406350b0>));
REIMPL_REPLACE(0x1406350a4, (tiny::Deleting_Destructor_Thunk<0x18, 0x1406350b0>));
REIMPL_REPLACE(0x140635bac, (tiny::Deleting_Destructor_Thunk<0x8, 0x140635bd0>));
REIMPL_REPLACE(0x140635bb8, (tiny::Deleting_Destructor_Thunk<0x18, 0x140635bd0>));
REIMPL_REPLACE(0x140635d2c, (tiny::Deleting_Destructor_Thunk<0x8, 0x140635d50>));
REIMPL_REPLACE(0x140635d38, (tiny::Deleting_Destructor_Thunk<0x18, 0x140635d50>));
REIMPL_REPLACE(0x140635e50, (tiny::Global_Address<0x1408b1618>));
REIMPL_REPLACE(0x140635e60, (tiny::Global_Address<0x1408b14a8>));
REIMPL_REPLACE(0x140635e70, (tiny::Global_Address<0x1408b1338>));
REIMPL_REPLACE(0x140636110, (tiny::Global_Address<0x1408b1790>));
REIMPL_REPLACE(0x14063616c, (tiny::Deleting_Destructor_Thunk<0x8, 0x140636190>));
REIMPL_REPLACE(0x140636178, (tiny::Deleting_Destructor_Thunk<0x18, 0x140636190>));
REIMPL_REPLACE(0x140636460, (tiny::Deleting_Destructor_Thunk<0x8, 0x140636480>));
REIMPL_REPLACE(0x14063646c, (tiny::Deleting_Destructor_Thunk<0x18, 0x140636480>));
REIMPL_REPLACE(0x1406369e4, (tiny::Deleting_Destructor_Thunk<0x8, 0x140636a00>));
REIMPL_REPLACE(0x1406369f0, (tiny::Deleting_Destructor_Thunk<0x18, 0x140636a00>));
REIMPL_REPLACE(0x140637090, (tiny::Deleting_Destructor_Thunk<0x8, 0x1406370b0>));
REIMPL_REPLACE(0x14063709c, (tiny::Deleting_Destructor_Thunk<0x18, 0x1406370b0>));
REIMPL_REPLACE(0x140637458, (tiny::Deleting_Destructor_Thunk<0x8, 0x140637470>));
REIMPL_REPLACE(0x140637464, (tiny::Deleting_Destructor_Thunk<0x18, 0x140637470>));
REIMPL_REPLACE(0x140637be8, (tiny::Deleting_Destructor_Thunk<0x8, 0x140637c00>));
REIMPL_REPLACE(0x140637bf4, (tiny::Deleting_Destructor_Thunk<0x18, 0x140637c00>));
REIMPL_REPLACE(0x140637e6c, (tiny::Deleting_Destructor_Thunk<0x8, 0x140637e90>));
REIMPL_REPLACE(0x140637e78, (tiny::Deleting_Destructor_Thunk<0x18, 0x140637e90>));
REIMPL_REPLACE(0x140637f4c, (tiny::Deleting_Destructor_Thunk<0x8, 0x140637f70>));
REIMPL_REPLACE(0x140637f58, (tiny::Deleting_Destructor_Thunk<0x18, 0x140637f70>));
REIMPL_REPLACE(0x140638740, (tiny::Global_Address<0x1408b2398>));
REIMPL_REPLACE(0x140638940, (tiny::Get_Dword_Through_Field<0x28, 0x58>));
REIMPL_REPLACE(0x140639540, (tiny::Global_Address<0x1408b2710>));
REIMPL_REPLACE(0x14063be80, (tiny::Global_Address<0x14085c2e0>));
REIMPL_REPLACE(0x14063eb28, (tiny::Deleting_Destructor_Thunk<0x8, 0x14063eb40>));
REIMPL_REPLACE(0x14063eb34, (tiny::Deleting_Destructor_Thunk<0x18, 0x14063eb40>));
REIMPL_REPLACE(0x14063fa60, (tiny::Deleting_Destructor_Thunk<0x8, 0x14063fa80>));
REIMPL_REPLACE(0x14063fa6c, (tiny::Deleting_Destructor_Thunk<0x18, 0x14063fa80>));
REIMPL_REPLACE(0x14063fdcc, (tiny::Deleting_Destructor_Thunk<0x8, 0x14063fdf0>));
REIMPL_REPLACE(0x14063fdd8, (tiny::Deleting_Destructor_Thunk<0x18, 0x14063fdf0>));
REIMPL_REPLACE(0x140640ae0, (tiny::Global_Address<0x1408b31d0>));
REIMPL_REPLACE(0x140642bf0, (tiny::Deleting_Destructor_Thunk<0x8, 0x140642c10>));
REIMPL_REPLACE(0x140642bfc, (tiny::Deleting_Destructor_Thunk<0x18, 0x140642c10>));
REIMPL_REPLACE(0x140644e78, (tiny::Deleting_Destructor_Thunk<0x8, 0x140644e90>));
REIMPL_REPLACE(0x140644e84, (tiny::Deleting_Destructor_Thunk<0x18, 0x140644e90>));
REIMPL_REPLACE(0x140645680, (tiny::Global_Address<0x1408b38c0>));
REIMPL_REPLACE(0x140647080, (tiny::Deleting_Destructor_Thunk<0x8, 0x1406470a0>));
REIMPL_REPLACE(0x14064708c, (tiny::Deleting_Destructor_Thunk<0x18, 0x1406470a0>));
REIMPL_REPLACE(0x1406473c0, (tiny::Deleting_Destructor_Thunk<0x8, 0x1406473e0>));
REIMPL_REPLACE(0x1406473cc, (tiny::Deleting_Destructor_Thunk<0x18, 0x1406473e0>));
REIMPL_REPLACE(0x140647c08, (tiny::Deleting_Destructor_Thunk<0x30, 0x140647ce0>));
REIMPL_REPLACE(0x140647c14, (tiny::Deleting_Destructor_Thunk<0x40, 0x140647ce0>));
REIMPL_REPLACE(0x140647c20, (tiny::Deleting_Destructor_Thunk<0x50, 0x140647ce0>));
// Native evaluator owner: ai/perceptual_wrappers.cpp.
// Native evaluator lifetime registration: game/ai/perceptual_wrappers.cpp.
// Native evaluator lifetime registration: game/ai/perceptual_wrappers.cpp.
// Native evaluator owner: ai/perceptual_wrappers.cpp.
// Native evaluator owner: ai/perceptual_wrappers.cpp.
// Native evaluator owner: ai/perceptual_wrappers.cpp.
// Native evaluator owner: ai/perceptual_wrappers.cpp.
// Native script evaluator lifetime/getter: ai/perceptual_wrappers.cpp.
// Native script evaluator getter: ai/perceptual_wrappers.cpp.
REIMPL_REPLACE(0x140659e64, (tiny::Deleting_Destructor_Thunk<0x18, 0x140659eb0>));
REIMPL_REPLACE(0x140659e70, (tiny::Deleting_Destructor_Thunk<0x18, 0x140659f00>));
REIMPL_REPLACE(0x140659e7c, (tiny::Deleting_Destructor_Thunk<0xb0, 0x140659f00>));
REIMPL_REPLACE(0x140659e88, (tiny::Deleting_Destructor_Thunk<0x18, 0x140659f80>));
REIMPL_REPLACE(0x140659e94, (tiny::Deleting_Destructor_Thunk<0x18, 0x140659fc0>));
REIMPL_REPLACE(0x140659ea0, (tiny::Deleting_Destructor_Thunk<0x88, 0x140659fc0>));
REIMPL_REPLACE(0x140664440, (tiny::Global_Address<0x140a44378>));
REIMPL_REPLACE(0x1406654a0, engine::ai::Delete_Planet_Target_Listener);
REIMPL_REPLACE(0x140665740, (tiny::Return_Constant<0x3fffff>));
REIMPL_REPLACE(0x140665750, (tiny::Get_Qword_Field_Plus<0x28, 120>));
REIMPL_REPLACE(0x140665760, (tiny::Get_Qword_Field<0x30>));
REIMPL_REPLACE(0x140665f50, (tiny::Deleting_Destructor_Thunk<0x18, 0x140665f80>));
REIMPL_REPLACE(0x140665f5c, (tiny::Deleting_Destructor_Thunk<0x18, 0x140666010>));
REIMPL_REPLACE(0x140665f68, (tiny::Deleting_Destructor_Thunk<0x88, 0x140666010>));
REIMPL_REPLACE(0x14066d9d8, (tiny::Deleting_Destructor_Thunk<0x18, 0x14066d9f0>));
REIMPL_REPLACE(0x14067e204, (tiny::Deleting_Destructor_Thunk<0x10, 0x14067e210>));
REIMPL_REPLACE(0x140680c90, (tiny::Get_Qword_Field<0x8>));
REIMPL_REPLACE(0x140680ce0, (::engine::constants::Read_Scalar_One));
REIMPL_REPLACE(0x140680cf0, (tiny::Global_Address<0x140a44108>));
REIMPL_REPLACE(0x140683560, (tiny::Deleting_Destructor_Thunk<0x10, 0x140683570>));
REIMPL_REPLACE(0x140684650, (tiny::Get_Global_Float<0x1408007d4>));
REIMPL_REPLACE(0x1406864a4, (tiny::Deleting_Destructor_Thunk<0x10, 0x1406864b0>));
REIMPL_REPLACE(0x1406873e0, (tiny::Get_Global_Float<0x1408007d8>));
REIMPL_REPLACE(0x140687a84, (tiny::Deleting_Destructor_Thunk<0x10, 0x140687a90>));
REIMPL_REPLACE(0x140687e80, (tiny::Get_Global_Float<0x1408007e0>));
REIMPL_REPLACE(0x140687e90, (tiny::Dword_Field_Equals<0x78, 0>));
REIMPL_REPLACE(0x14068dba0, engine::lua::Weighted_Type_List_Type);
REIMPL_REPLACE(0x14068ec68, (tiny::Deleting_Destructor_Thunk<0x28, 0x14068ec80>));
REIMPL_REPLACE(0x14068ed90, engine::ai::Galactic_Free_Store_Type);
REIMPL_REPLACE(0x140692d20, (tiny::Dword_Field_Equals<0x74, 3>));
REIMPL_REPLACE(0x140693720, (tiny::Set_Qword_Field<0x80>));
REIMPL_REPLACE(0x140695780, (tiny::Forward_Adjusted<-0x4c, 0x1404ad350>));
REIMPL_REPLACE(0x140696700, engine::lua::Delete_Production_Status_Listener);
REIMPL_REPLACE(0x1406968c0, engine::lua::Production_Status_Type);
namespace {const void* Find_Planet_Type(){return engine::lua::Find_Command_Type(engine::lua::Find_Command::Planet);}}
REIMPL_REPLACE(0x140697360, Find_Planet_Type);
namespace {const void* Find_Target_Type(){return engine::lua::Find_Command_Type(engine::lua::Find_Command::Target);}}
REIMPL_REPLACE(0x140698350, Find_Target_Type);
namespace {const void* Forever_Status_Type(){return engine::lua::Blocking_Status_Type(true);}}
REIMPL_REPLACE(0x140699000, Forever_Status_Type);
REIMPL_REPLACE(0x140699ea0, engine::lua::Desire_Status_Type);
REIMPL_REPLACE(0x14069aa70, engine::lua::Base_Level_Status_Type);
REIMPL_REPLACE(0x14069c920, (tiny::Deleting_Destructor_Thunk<0x30, 0x14069c930>));
REIMPL_REPLACE(0x14069d620, engine::lua::Markup_Status_Descriptor);
REIMPL_REPLACE(0x14069fb0c, (tiny::Deleting_Destructor_Thunk<0x30, 0x14069fb20>));
REIMPL_REPLACE(0x1406a1110, engine::lua::Land_Reinforcement_Descriptor);
REIMPL_REPLACE(0x1406a3bd0, engine::lua::Distribution_Type);
REIMPL_REPLACE(0x1406a5590, (+[]()->const void*{return engine::lua::Fog_Cells_Type();}));
REIMPL_REPLACE(0x1406a55a0, (+[]()->const void*{return engine::lua::Game_Command_Type(engine::lua::Game_Command::FogOfWar);}));
namespace {const void* Lightning_Status_Type(){return engine::lua::Lightning_Status_Type();}}
REIMPL_REPLACE(0x1406a6200, Lightning_Status_Type);
REIMPL_REPLACE(0x1406aa1d0, (+[]()->const void* {return engine::lua::Game_Command_Type(engine::lua::Game_Command::SFXManager);}));
REIMPL_REPLACE(0x1406ad894, (tiny::Deleting_Destructor_Thunk<0x30, 0x1406ad8a0>));
// Native unit movement status descriptor lives in movement_status.cpp.
REIMPL_REPLACE(0x1406aeb60, (tiny::Deleting_Destructor_Thunk<0x30, 0x1406aeb70>));
REIMPL_REPLACE(0x1406af220, (tiny::Global_Address<0x140a44940>));
REIMPL_REPLACE(0x1406aff04, (tiny::Deleting_Destructor_Thunk<0x30, 0x1406aff10>));
// Native explore status descriptor is registered in blocking_status.cpp.
REIMPL_REPLACE(0x1406b8a4c, (tiny::Deleting_Destructor_Thunk<0xd0, 0x1406b8a60>));
REIMPL_REPLACE(0x1406b9130, (tiny::Field_Address<0xe0>));
REIMPL_REPLACE(0x1406bd000, (tiny::Global_Address<0x140a44980>));
REIMPL_REPLACE(0x1406bd010, (tiny::Global_Address<0x140a44970>));
REIMPL_REPLACE(0x1406c6540, (tiny::Deleting_Destructor_Thunk<0x30, 0x1406c6550>));
REIMPL_REPLACE(0x1406c6710, engine::lua::Produce_Force_Status_Descriptor);
REIMPL_REPLACE(0x1406cb848, (tiny::Deleting_Destructor_Thunk<0x8, 0x1406cb860>));
REIMPL_REPLACE(0x1406cb854, (tiny::Deleting_Destructor_Thunk<0x18, 0x1406cb860>));
REIMPL_REPLACE(0x1406cb8b0, (tiny::Get_Float_Field<0x58>));
REIMPL_REPLACE(0x1406cb900, (tiny::Get_Dword_Field<0x44>));
REIMPL_REPLACE(0x1406cb920, (tiny::Store_Dword_Field<0x48, 0x0>));
REIMPL_REPLACE(0x1406cbaac, (tiny::Deleting_Destructor_Thunk<0x8, 0x1406cbad0>));
REIMPL_REPLACE(0x1406cbab8, (tiny::Deleting_Destructor_Thunk<0x18, 0x1406cbad0>));
REIMPL_REPLACE(0x1406cbb80, (tiny::Get_Dword_Through_Field<0x50, 0x654>));
REIMPL_REPLACE(0x1406cbf4c, (tiny::Deleting_Destructor_Thunk<0x8, 0x1406cbf70>));
REIMPL_REPLACE(0x1406cbf58, (tiny::Deleting_Destructor_Thunk<0x18, 0x1406cbf70>));
REIMPL_REPLACE(0x1406cc090, (tiny::Get_Dword_Through_Field<0x50, 0x650>));
REIMPL_REPLACE(0x1406cc0c0, (tiny::Get_Dword_Through_Field<0x40, 0x58>));
REIMPL_REPLACE(0x1406cc55c,engine::abilities::Delete_Infection_Adjusted);
REIMPL_REPLACE(0x1406cc780,engine::abilities::Infection_Name);
REIMPL_REPLACE(0x1406cd0f8, (tiny::Deleting_Destructor_Thunk<0x28, 0x1406cd110>));
REIMPL_REPLACE(0x1406cd104, (tiny::Deleting_Destructor_Thunk<0x38, 0x1406cd110>));
REIMPL_REPLACE(0x1406cd930, (tiny::Get_Qword_Field<0x120>));
REIMPL_REPLACE(0x1406cd940, engine::ai::Galactic_Task_Force_Descriptor);
REIMPL_REPLACE(0x1406d1ec0, (tiny::Deleting_Destructor_Thunk<0x18, 0x1406d1ef0>));
// Native TacticalObject secondary/listener deletion: game/ai/perceptual_wrappers.cpp.
// Native tactical player secondary/listener deletion: game/ai/perceptual_wrappers.cpp.
REIMPL_REPLACE(0x1406d36ec, (tiny::Deleting_Destructor_Thunk<0x18, 0x1406d3700>));
REIMPL_REPLACE(0x1406d4dac, (tiny::Deleting_Destructor_Thunk<0x18, 0x1406d4dc0>));
REIMPL_REPLACE(0x1406d6860, (tiny::Deleting_Destructor_Thunk<0x18, 0x1406d6870>));
REIMPL_REPLACE(0x1406d8544, (tiny::Deleting_Destructor_Thunk<0x18, 0x1406d8590>));
REIMPL_REPLACE(0x1406d8550, (tiny::Deleting_Destructor_Thunk<0x18, 0x1406d85e0>));
REIMPL_REPLACE(0x1406d855c, (tiny::Deleting_Destructor_Thunk<0xb0, 0x1406d85e0>));
REIMPL_REPLACE(0x1406d8568, (tiny::Deleting_Destructor_Thunk<0x18, 0x1406d8660>));
REIMPL_REPLACE(0x1406d8574, (tiny::Deleting_Destructor_Thunk<0x18, 0x1406d86a0>));
REIMPL_REPLACE(0x1406d8580, (tiny::Deleting_Destructor_Thunk<0x88, 0x1406d86a0>));
REIMPL_REPLACE(0x1406d9450, (tiny::Get_Perception_Token<0x140a43c7c>));
REIMPL_REPLACE(0x1406d9460, (tiny::Get_Perception_Token<0x140a43c78>));
REIMPL_REPLACE(0x1406dbcc0, (tiny::Get_Perception_Token<0x140a43c50>));
REIMPL_REPLACE(0x1406dbcd0, (tiny::Get_Perception_Token<0x140a43c4c>));
REIMPL_REPLACE(0x1406de6b4, (tiny::Deleting_Destructor_Thunk<0x18, 0x1406de6c0>));
REIMPL_REPLACE(0x1406dfbc0, (tiny::Deleting_Destructor_Thunk<0x18, 0x1406dfbf0>));
REIMPL_REPLACE(0x1406e1710, (tiny::Deleting_Destructor_Thunk<0x18, 0x1406e1720>));
REIMPL_REPLACE(0x1406e2d94, (tiny::Deleting_Destructor_Thunk<0x18, 0x1406e2db0>));
REIMPL_REPLACE(0x1406e2da0, (tiny::Deleting_Destructor_Thunk<0x18, 0x1406e2e40>));
REIMPL_REPLACE(0x1406e3670, (tiny::Get_Dword_Field<0x88>));
REIMPL_REPLACE(0x1406e3690, (tiny::Get_Dword_Field<0x8c>));
REIMPL_REPLACE(0x1406e4d50, (tiny::Deleting_Destructor_Thunk<0x28, 0x1406e4d70>));
REIMPL_REPLACE(0x1406e4d5c, (tiny::Deleting_Destructor_Thunk<0x38, 0x1406e4d70>));
REIMPL_REPLACE(0x1406e7100, engine::ai::Space_Task_Force_Descriptor);
REIMPL_REPLACE(0x1406e7110, engine::lua::Tactical_Build_Status_Descriptor);
REIMPL_REPLACE(0x1406e915c, (tiny::Deleting_Destructor_Thunk<0x30, 0x1406e9180>));
REIMPL_REPLACE(0x1406e9168, (tiny::Deleting_Destructor_Thunk<0x28, 0x1406e91e0>));
REIMPL_REPLACE(0x1406e9174, (tiny::Deleting_Destructor_Thunk<0x38, 0x1406e91e0>));
REIMPL_REPLACE(0x1406ebda0, (tiny::Global_Address<0x140a44b18>));
REIMPL_REPLACE(0x1406ebdb0, engine::ai::Land_Task_Force_Descriptor);
REIMPL_REPLACE(0x1406ee7c8, engine::abilities::Delete_Absorb_Blaster_Adjusted);
REIMPL_REPLACE(0x1406ee940, (tiny::Global_Address<0x1408b5870>));
REIMPL_REPLACE(0x1406eeb8c, (engine::abilities::Delete_Arc_Adjusted));
REIMPL_REPLACE(0x1406eeee0, (tiny::Get_Float_Field<0x180>));
REIMPL_REPLACE(0x1406eeef0, (tiny::Global_Address<0x1408b5888>));
REIMPL_REPLACE(0x1406ef7f4, (tiny::Deleting_Destructor_Thunk<0x8, 0x1406ef800>));
REIMPL_REPLACE(0x1406ef940, (tiny::Global_Address<0x1408b58a8>));
REIMPL_REPLACE(0x1406efa8c, engine::abilities::Delete_Base_Power_Adjusted);
REIMPL_REPLACE(0x1406eff10, engine::abilities::Base_Power_Name);
REIMPL_REPLACE(0x1406f0228, engine::abilities::Delete_Battlefield_Modifier_Adjusted);
REIMPL_REPLACE(0x1406f1350, (tiny::Global_Address<0x1408b58e0>));
REIMPL_REPLACE(0x1406f1a10, engine::abilities::Delete_Bounty_On_Faction_Adjusted);
REIMPL_REPLACE(0x1406f1f70, engine::abilities::Bounty_On_Faction_Name);
REIMPL_REPLACE(0x1406f23d0, (engine::abilities::Delete_Cable_Adjusted));
REIMPL_REPLACE(0x1406f2b30, (tiny::Global_Address<0x1408b5920>));
REIMPL_REPLACE(0x1406f3f5c, (tiny::Deleting_Destructor_Thunk<0x8, 0x1406f3f70>));
REIMPL_REPLACE(0x1406f4050, (tiny::Global_Address<0x1408b5930>));
REIMPL_REPLACE(0x1406f4be0, (tiny::Global_Address<0x1408b5948>));
REIMPL_REPLACE(0x1406f5308, engine::abilities::Delete_Concentrate_Fire_Adjusted);
REIMPL_REPLACE(0x1406f5540, engine::abilities::Concentrate_Fire_Name);
REIMPL_REPLACE(0x1406f60c0, (tiny::Deleting_Destructor_Thunk<0x8, 0x1406f60d0>));
REIMPL_REPLACE(0x1406f6400, (tiny::Global_Address<0x1408b5980>));
REIMPL_REPLACE(0x1406f6580, (tiny::Deleting_Destructor_Thunk<0x8, 0x1406f6590>));
REIMPL_REPLACE(0x1406f67c0, (tiny::Global_Address<0x1408b5998>));
REIMPL_REPLACE(0x1406f6af8, (tiny::Deleting_Destructor_Thunk<0x8, 0x1406f6b10>));
REIMPL_REPLACE(0x1406f6d90, (tiny::Global_Address<0x1408b59b0>));
REIMPL_REPLACE(0x1406f71c0, engine::abilities::Delete_Earthquake_Adjusted);
REIMPL_REPLACE(0x1406f7500, (tiny::Global_Address<0x1408b59c8>));
REIMPL_REPLACE(0x1406f7eb0, (tiny::Global_Address<0x1408b59e8>));
REIMPL_REPLACE(0x1406f8bbc, (tiny::Deleting_Destructor_Thunk<0x8, 0x1406f8bd0>));
REIMPL_REPLACE(0x1406f8d00, (tiny::Global_Address<0x1408b5a00>));
REIMPL_REPLACE(0x1406f8eac, engine::abilities::Delete_Enable_Ability_Adjusted);
REIMPL_REPLACE(0x1406f9420, engine::abilities::Enable_Ability_Name);
REIMPL_REPLACE(0x1406f94e0, engine::abilities::Delete_Enable_Radar_Adjusted);
REIMPL_REPLACE(0x1406f97f0, engine::abilities::Enable_Radar_Name);
REIMPL_REPLACE(0x1406f9a04, engine::abilities::Delete_Energy_Weapon_Adjusted);
REIMPL_REPLACE(0x1406f9c90, engine::abilities::Energy_Weapon_Name);
REIMPL_REPLACE(0x1406fa8a8, engine::abilities::Delete_Enhance_Defense_Adjusted);
REIMPL_REPLACE(0x1406fad80, (tiny::Global_Address<0x1408b5a60>));
REIMPL_REPLACE(0x1406fb124, engine::abilities::Delete_Find_Weakness_Adjusted);
REIMPL_REPLACE(0x1406fb1b0, (tiny::Global_Address<0x1408b5a78>));
REIMPL_REPLACE(0x1406fb930, (tiny::Global_Address<0x1408b5a90>));
REIMPL_REPLACE(0x1406fd600, (tiny::Global_Address<0x1408b5aa8>));
REIMPL_REPLACE(0x1406fe130, engine::abilities::Delete_Telekinesis_Adjusted);
REIMPL_REPLACE(0x1406fe3f0, (tiny::Global_Address<0x1408b5ac0>));
REIMPL_REPLACE(0x1406fe7fc, engine::abilities::Delete_Force_Whirlwind_Adjusted);
REIMPL_REPLACE(0x1406fed20, (tiny::Get_Float_Field<0x1a4>));
REIMPL_REPLACE(0x1406fed30, (tiny::Get_Float_Field<0x1a0>));
REIMPL_REPLACE(0x1406fef40, (tiny::Global_Address<0x1408b5ae0>));
REIMPL_REPLACE(0x1406ff1f4, (engine::abilities::Delete_Galactic_Stealth_Adjusted));
REIMPL_REPLACE(0x1406ff2f0, (tiny::Global_Address<0x1408b5af8>));
REIMPL_REPLACE(0x1406ff4b4, (engine::abilities::Delete_Galaxy_Upgrade_Adjusted));
REIMPL_REPLACE(0x1406ff750, (engine::abilities::Galaxy_Upgrade_Name));
REIMPL_REPLACE(0x1406ffb80, engine::abilities::Delete_Garrison_Upgrade_Adjusted);
REIMPL_REPLACE(0x1406ffda0, engine::abilities::Garrison_Upgrade_Name);
REIMPL_REPLACE(0x140700070, (engine::abilities::Delete_Generic_Adjusted));
REIMPL_REPLACE(0x140700330, (tiny::Global_Address<0x1408b5b58>));
REIMPL_REPLACE(0x140700c00, (tiny::Global_Address<0x1408b5b70>));
REIMPL_REPLACE(0x140701b50, engine::abilities::Hack_Name);
REIMPL_REPLACE(0x140702244, (tiny::Deleting_Destructor_Thunk<0x8, 0x140702250>));
REIMPL_REPLACE(0x140702750, (tiny::Global_Address<0x1408b5b98>));
REIMPL_REPLACE(0x1407030d4, engine::abilities::Delete_Hero_Protection_Adjusted);
REIMPL_REPLACE(0x140703460, (tiny::Global_Address<0x1408b5bb0>));
REIMPL_REPLACE(0x140703828, (engine::abilities::Delete_Income_Stream_Adjusted));
REIMPL_REPLACE(0x140703aa0, (tiny::Global_Address<0x1408b5bc8>));
REIMPL_REPLACE(0x140703ed4, engine::abilities::Delete_Income_Mod_Adjusted);
REIMPL_REPLACE(0x140704610, engine::abilities::Income_Mod_Name);
REIMPL_REPLACE(0x14070491c, engine::abilities::Delete_Ion_Cannon_Adjusted);
REIMPL_REPLACE(0x140704a70, engine::abilities::Ion_Cannon_Name);
REIMPL_REPLACE(0x1407054d0, engine::abilities::Delete_Personal_Flame_Adjusted);
REIMPL_REPLACE(0x140705cc0, (tiny::Global_Address<0x1408b5c20>));
REIMPL_REPLACE(0x1407062bc, engine::abilities::Delete_Lucky_Shot_Adjusted);
REIMPL_REPLACE(0x140706400, engine::abilities::Lucky_Shot_Name);
REIMPL_REPLACE(0x140706b4c, engine::abilities::Delete_Maximum_Firepower_Adjusted);
REIMPL_REPLACE(0x140706d80, engine::abilities::Maximum_Firepower_Name);
REIMPL_REPLACE(0x14070760c, (engine::abilities::Delete_Planet_Destruction_Adjusted));
REIMPL_REPLACE(0x1407079b0, (tiny::Global_Address<0x1408b5c88>));
REIMPL_REPLACE(0x140707aa8, engine::abilities::Delete_Planet_Bonus_Adjusted);
REIMPL_REPLACE(0x140707fb0, engine::abilities::Planet_Bonus_Name);
REIMPL_REPLACE(0x1407081fc, engine::abilities::Delete_Planet_Gambling_Adjusted);
REIMPL_REPLACE(0x140708270, engine::abilities::Planet_Gambling_Name);
REIMPL_REPLACE(0x140708a14, (tiny::Deleting_Destructor_Thunk<0x8, 0x140708a20>));
REIMPL_REPLACE(0x140708dc0, (tiny::Global_Address<0x1408b5ce8>));
REIMPL_REPLACE(0x1407090dc, engine::abilities::Delete_Control_Protection_Adjusted);
REIMPL_REPLACE(0x140709440, (tiny::Global_Address<0x1408b5d08>));
REIMPL_REPLACE(0x1407095d4, engine::abilities::Delete_Transition_Bonus_Adjusted);
REIMPL_REPLACE(0x140709970, (tiny::Global_Address<0x1408b5d30>));
REIMPL_REPLACE(0x140709c18, (engine::abilities::Delete_Redirect_Adjusted));
REIMPL_REPLACE(0x14070a090, (tiny::Global_Address<0x1408b5d58>));
REIMPL_REPLACE(0x14070a2c8, engine::abilities::Delete_Reduce_Price_Adjusted);
REIMPL_REPLACE(0x14070a900, (tiny::Global_Address<0x1408b5d78>));
REIMPL_REPLACE(0x14070b088, (engine::abilities::Delete_Reduce_Time_Adjusted));
REIMPL_REPLACE(0x14070b6a0, (engine::abilities::Reduce_Time_Name));
REIMPL_REPLACE(0x14070bd44, (engine::abilities::Delete_Tech_Price_Adjusted));
REIMPL_REPLACE(0x14070c040, (engine::abilities::Tech_Price_Name));
REIMPL_REPLACE(0x14070ca30, engine::abilities::Repair_Name);
REIMPL_REPLACE(0x14070d0bc, engine::abilities::Delete_Retreat_Prevention_Adjusted);
REIMPL_REPLACE(0x14070d430, (tiny::Global_Address<0x1408b5de8>));
REIMPL_REPLACE(0x14070d5c4, (tiny::Deleting_Destructor_Thunk<0x8, 0x14070d5d0>));
REIMPL_REPLACE(0x14070d950, (tiny::Global_Address<0x1408b5e08>));
REIMPL_REPLACE(0x14070dc08, (tiny::Deleting_Destructor_Thunk<0x8, 0x14070dc20>));
REIMPL_REPLACE(0x14070e0a0, (tiny::Global_Address<0x1408b5e28>));
REIMPL_REPLACE(0x14070e3cc, engine::abilities::Delete_Siphon_Credits_Adjusted);
REIMPL_REPLACE(0x14070e8b0, (tiny::Global_Address<0x1408b5e50>));
REIMPL_REPLACE(0x14070eb8c, engine::abilities::Delete_Starbase_Upgrade_Adjusted);
REIMPL_REPLACE(0x14070ec10, engine::abilities::Starbase_Upgrade_Name);
REIMPL_REPLACE(0x14070f42c, engine::abilities::Delete_System_Spy_Adjusted);
REIMPL_REPLACE(0x14070f8d0, (tiny::Global_Address<0x1408b5e88>));
REIMPL_REPLACE(0x1407100cc, (engine::abilities::Delete_Tractor_Adjusted));
REIMPL_REPLACE(0x140710520, (tiny::Get_Float_Field<0x184>));
REIMPL_REPLACE(0x140710530, (tiny::Global_Address<0x1408b5ea0>));
REIMPL_REPLACE(0x140711278, engine::abilities::Delete_Vehicle_Thief_Adjusted);
REIMPL_REPLACE(0x140711580, (tiny::Global_Address<0x1408b5ec0>));
REIMPL_REPLACE(0x1407116c0, engine::abilities::Delete_Weatherproof_Adjusted);
REIMPL_REPLACE(0x1407119c0, engine::abilities::Weatherproof_Name);
REIMPL_REPLACE(0x140711bcc, engine::abilities::Delete_Stun_Adjusted);
REIMPL_REPLACE(0x1407120b0, engine::abilities::Stun_Name);
REIMPL_REPLACE(0x1407124d0,engine::abilities::Delete_Radioactive_Contaminate_Adjusted);
REIMPL_REPLACE(0x140712760,engine::abilities::Radioactive_Contaminate_Name);
REIMPL_REPLACE(0x140712d64, engine::abilities::Delete_Berserker_Adjusted);
REIMPL_REPLACE(0x140712ee0, engine::abilities::Berserker_Name);
REIMPL_REPLACE(0x140713a28, engine::abilities::Delete_Force_Sight_Adjusted);
REIMPL_REPLACE(0x140713b60, engine::abilities::Force_Sight_Name);
REIMPL_REPLACE(0x140713f34, (engine::abilities::Delete_Saber_Throw_Adjusted));
REIMPL_REPLACE(0x140714160, (engine::abilities::Saber_Throw_Name));
REIMPL_REPLACE(0x140714824, (engine::abilities::Delete_Force_Cloak_Adjusted));
REIMPL_REPLACE(0x140714af0, (engine::abilities::Force_Cloak_Name));
REIMPL_REPLACE(0x140714ed0, (engine::abilities::Delete_Super_Laser_Adjusted));
REIMPL_REPLACE(0x140715240, (tiny::Global_Address<0x1408b5f80>));
REIMPL_REPLACE(0x140716164, engine::abilities::Delete_Laser_Defense_Adjusted);
REIMPL_REPLACE(0x140716220, engine::abilities::Laser_Defense_Name);
REIMPL_REPLACE(0x140716bfc, engine::abilities::Delete_Force_Confuse_Adjusted);
REIMPL_REPLACE(0x1407172f0, (tiny::Global_Address<0x1408b5fb0>));
REIMPL_REPLACE(0x140717604, engine::abilities::Delete_Leech_Shields_Adjusted);
REIMPL_REPLACE(0x140717b40, engine::abilities::Leech_Shields_Name);
REIMPL_REPLACE(0x140718a5c, (engine::abilities::Delete_Cluster_Bomb_Adjusted));
REIMPL_REPLACE(0x140718df0, (engine::abilities::Cluster_Bomb_Name));
REIMPL_REPLACE(0x140718f30, (tiny::Deleting_Destructor_Thunk<0x8, 0x140718f40>));
REIMPL_REPLACE(0x1407195e0, (tiny::Global_Address<0x1408b5ff8>));
REIMPL_REPLACE(0x140719bc4, engine::abilities::Delete_Remote_Bomb_Adjusted);
REIMPL_REPLACE(0x140719e40, engine::abilities::Remote_Bomb_Name);
REIMPL_REPLACE(0x14071a454, (engine::abilities::Delete_Proximity_Mines_Adjusted));
REIMPL_REPLACE(0x14071a610, (engine::abilities::Proximity_Mines_Name));
REIMPL_REPLACE(0x14071abcc, (tiny::Deleting_Destructor_Thunk<0x8, 0x14071abe0>));
REIMPL_REPLACE(0x14071b4a0, (tiny::Global_Address<0x1408b6058>));
REIMPL_REPLACE(0x14071c028, engine::abilities::Delete_Blast_Adjusted);
REIMPL_REPLACE(0x14071c150, engine::abilities::Blast_Name);
REIMPL_REPLACE(0x14071c3b4, engine::abilities::Delete_Buzz_Droids_Adjusted);
REIMPL_REPLACE(0x14071c630, engine::abilities::Buzz_Droids_Name);
REIMPL_REPLACE(0x14071c85c, (engine::abilities::Delete_Shield_Flare_Adjusted));
REIMPL_REPLACE(0x14071c960, (engine::abilities::Shield_Flare_Name));
REIMPL_REPLACE(0x14071cd5c, engine::abilities::Delete_Summon_Adjusted);
REIMPL_REPLACE(0x14071cfb0, engine::abilities::Summon_Name);
REIMPL_REPLACE(0x14071d314,engine::abilities::Delete_Corrupt_Systems_Adjusted);
REIMPL_REPLACE(0x14071d880,engine::abilities::Corrupt_Systems_Name);
REIMPL_REPLACE(0x14071da6c, engine::abilities::Delete_Spawn_Adjusted);
REIMPL_REPLACE(0x14071e1c0, engine::abilities::Spawn_Name);
REIMPL_REPLACE(0x14071e748, engine::abilities::Delete_Permanent_Weapon_Swap_Adjusted);
REIMPL_REPLACE(0x14071e800, engine::abilities::Permanent_Weapon_Swap_Name);
REIMPL_REPLACE(0x14071eeb0, (tiny::Global_Address<0x1408b6108>));
REIMPL_REPLACE(0x14071f540, (tiny::Global_Address<0x1408b6118>));
REIMPL_REPLACE(0x14071f678, (tiny::Deleting_Destructor_Thunk<0x30, 0x14071f690>));
REIMPL_REPLACE(0x14071f990, (tiny::Global_Address<0x140a44a98>));
static void* Delete_Space_Reinforcement_Listener(void* p,std::uint32_t flags){return engine::lua::Delete_Space_Reinforcement_Status(static_cast<char*>(p)-0x30,flags);}
REIMPL_REPLACE(0x140722db4, Delete_Space_Reinforcement_Listener);
REIMPL_REPLACE(0x1407235b0, engine::lua::Space_Reinforcement_Status_Type);
REIMPL_REPLACE(0x140724344, (+[](void* p,std::uint32_t f)->void* {return engine::lua::Delete_Story_Plot_Value(static_cast<char*>(p)-0x28,f);}));
REIMPL_REPLACE(0x1407245e0, (+[]()->const void* {return engine::lua::Story_Plot_Wrapper_Type();}));
// 724bcc registration is owned by the native TargetLocation reference.
REIMPL_REPLACE(0x1407254e0, (tiny::Field_Address<0x1c>));
REIMPL_REPLACE(0x14072c080, (tiny::Global_Address<0x140a44ac8>));
REIMPL_REPLACE(0x14072c66c, (tiny::Deleting_Destructor_Thunk<0x18, 0x14072c690>));
REIMPL_REPLACE(0x1407305cc, (tiny::Deleting_Destructor_Thunk<0x18, 0x1407305e0>));
REIMPL_REPLACE(0x14073210c, (tiny::Deleting_Destructor_Thunk<0x18, 0x140732120>));
REIMPL_REPLACE(0x1407347cc, (tiny::Deleting_Destructor_Thunk<0x18, 0x1407347e0>));
REIMPL_REPLACE(0x1407376f4, (tiny::Deleting_Destructor_Thunk<0x18, 0x140737700>));
REIMPL_REPLACE(0x1407388cc, (tiny::Deleting_Destructor_Thunk<0x30, 0x1407388e0>));
REIMPL_REPLACE(0x140738ed0, engine::lua::Space_Movement_Status_Descriptor);
REIMPL_REPLACE(0x140739fe8, (tiny::Deleting_Destructor_Thunk<0x30, 0x14073a000>));
REIMPL_REPLACE(0x14073a590, engine::lua::Space_Ambush_Status_Type);
REIMPL_REPLACE(0x14073bb58, (tiny::Deleting_Destructor_Thunk<0x30, 0x14073bb70>));
REIMPL_REPLACE(0x14073c350, engine::lua::Land_Movement_Status_Descriptor);
REIMPL_REPLACE(0x14073e990, engine::lua::Story_Event_Wrapper_Type);
REIMPL_REPLACE(0x14073f700, (tiny::Global_Address<0x140a44b38>));

REIMPL_REPLACE(0x1407e6570, (tiny::Do_Nothing));
namespace {void Destroy_Notification_Status(){engine::ui::Destroy_Notifications(engine::ui::Notification_Kind::Status);}}
REIMPL_REPLACE(0x1407e6b60,Destroy_Notification_Status);
namespace {void Destroy_Notification_Chat(){engine::ui::Destroy_Notifications(engine::ui::Notification_Kind::Chat);}}
REIMPL_REPLACE(0x1407e6b70,Destroy_Notification_Chat);
REIMPL_REPLACE(0x1407e6e80, (+[](){engine::ui::Release_Diagnostic_Overlay_Storage(engine::ui::Diagnostic_Overlay_Kind::Network);}));
REIMPL_REPLACE(0x1407e7050, (+[](){engine::ui::Release_Diagnostic_Overlay_Storage(engine::ui::Diagnostic_Overlay_Kind::Profile);}));
REIMPL_REPLACE(0x1407e76e0, (tiny::Destroy_Global<0x140a10da0, 0x140066600>));
REIMPL_REPLACE(0x1407e7f40, (tiny::Destroy_Global<0x140a61ce0, 0x140490670>));
REIMPL_REPLACE(0x1407e98c0, (tiny::Destroy_Global<0x140a119e0, 0x1400ccae0>));
REIMPL_REPLACE(0x1407e9ae0, (tiny::Destroy_Global<0x140a62110, 0x14007b260>));
REIMPL_REPLACE(0x1407eaa90, (tiny::Destroy_Global<0x140a62390, 0x14010ed20>));
REIMPL_REPLACE(0x1407ebd40, (tiny::Do_Nothing));
REIMPL_REPLACE(0x1407ebd50, (tiny::Do_Nothing));
REIMPL_REPLACE(0x1407ebd60, (tiny::Do_Nothing));
// Native primary GUI destruction registration lives in ui/gui_manager.cpp.
REIMPL_REPLACE(0x1407ec7e0, foundation::destroy_alternate_saved_identity_map);
REIMPL_REPLACE(0x1407ec7f0, foundation::destroy_alternate_live_identity_map);
REIMPL_REPLACE(0x1407ec970, foundation::destroy_primary_saved_identity_map);
REIMPL_REPLACE(0x1407ec980, foundation::destroy_primary_live_identity_map);
// Primary connection global destruction is owned by game/net/primary_network.cpp.
REIMPL_REPLACE(0x1407edd10, engine::lua::Destroy_Instance_Registry);
REIMPL_REPLACE(0x1407ee080, engine::lua::Destroy_Debug_Frames);
// Native default player registry owns7eeec0 destruction.
REIMPL_REPLACE(0x1407ef150, engine::config::Shutdown_Game_Constants);
REIMPL_REPLACE(0x1407ef340, audio::Shutdown_Music_Database);
REIMPL_REPLACE(0x1407ef860, story::Shutdown);
REIMPL_REPLACE(0x1407efe20, engine::graphics::Shutdown_Radar_Database);
// 1407f0580: native cached-owner default lifetime.
// 1407f0590: native cached-owner valid-default lifetime.
REIMPL_REPLACE(0x1407f0790, (events::Destroy_Static_Factory_Entry<0x140b2ecc8>));
REIMPL_REPLACE(0x1407f07a0, (events::Destroy_Static_Factory_Entry<0x140b2ecd0>));
REIMPL_REPLACE(0x1407f07b0, (events::Destroy_Static_Factory_Entry<0x140b2ecd8>));
REIMPL_REPLACE(0x1407f07c0, (events::Destroy_Static_Factory_Entry<0x140b2ece0>));
REIMPL_REPLACE(0x1407f07d0, (events::Destroy_Static_Factory_Entry<0x140b2ece8>));
REIMPL_REPLACE(0x1407f07e0, (events::Destroy_Static_Factory_Entry<0x140b2ecf0>));
REIMPL_REPLACE(0x1407f07f0, (events::Destroy_Static_Factory_Entry<0x140b2ecf8>));
REIMPL_REPLACE(0x1407f0800, (events::Destroy_Static_Factory_Entry<0x140b2ed00>));
REIMPL_REPLACE(0x1407f0810, (events::Destroy_Static_Factory_Entry<0x140b2ed08>));
REIMPL_REPLACE(0x1407f0820, (events::Destroy_Static_Factory_Entry<0x140b2ed10>));
// Outgoing queue shutdown registration lives in events/queue.cpp.
// 1407f08c0 is owned by ui/object_diagnostics.cpp.
REIMPL_REPLACE(0x1407f0aa0, (tiny::Destroy_Global<0x140b2ed90, 0x14020b8b0>));
REIMPL_REPLACE(0x1407f0c20, (tiny::Destroy_Global<0x140b2ee58, 0x14020b8b0>));
REIMPL_REPLACE(0x1407f0c40, (events::Destroy_Static_Factory_Entry<0x140b2eea8>));
REIMPL_REPLACE(0x1407f0f60, engine::modifiers::Destroy_Default_Modifier_State);
REIMPL_REPLACE(0x1407f0fe0, (events::Destroy_Static_Factory_Entry<0x140b2efc8>));
REIMPL_REPLACE(0x1407f1150, (events::Destroy_Static_Factory_Entry<0x140b2f0d8>));
REIMPL_REPLACE(0x1407f1160, (events::Destroy_Static_Factory_Entry<0x140b2f0e0>));
REIMPL_REPLACE(0x1407f1170, (events::Destroy_Static_Factory_Entry<0x140b2f160>));
REIMPL_REPLACE(0x1407f12b0, (events::Destroy_Static_Factory_Entry<0x140b2f1c8>));
REIMPL_REPLACE(0x1407f12c0, (events::Destroy_Static_Factory_Entry<0x140b2f1d0>));
REIMPL_REPLACE(0x1407f12d0, (events::Destroy_Static_Factory_Entry<0x140b2f230>));
REIMPL_REPLACE(0x1407f12e0, (events::Destroy_Static_Factory_Entry<0x140b2f238>));
REIMPL_REPLACE(0x1407f1300, (events::Destroy_Static_Factory_Entry<0x140b2f250>));
REIMPL_REPLACE(0x1407f1310, (events::Destroy_Static_Factory_Entry<0x140b2f258>));
REIMPL_REPLACE(0x1407f1320, (events::Destroy_Static_Factory_Entry<0x140b2f260>));
REIMPL_REPLACE(0x1407f14a0, (events::Destroy_Static_Factory_Entry<0x140b30150>));
REIMPL_REPLACE(0x1407f16d0,engine::tutorial::Shutdown_Owned);
// Native modal destruction registration lives in ui/modal_state.cpp.
REIMPL_REPLACE(0x1407f16f0, (events::Destroy_Static_Factory_Entry<0x140b30670>));
REIMPL_REPLACE(0x1407f1700, (events::Destroy_Static_Factory_Entry<0x140b30680>));
REIMPL_REPLACE(0x1407f3180, engine::resources::Shutdown_Black_Market_Items);
REIMPL_REPLACE(0x1407f3190, (events::Destroy_Static_Factory_Entry<0x140b313e0>));
REIMPL_REPLACE(0x1407f31a0, (events::Destroy_Static_Factory_Entry<0x140b313f8>));
REIMPL_REPLACE(0x1407f3240, (events::Destroy_Static_Factory_Entry<0x140b31428>));
REIMPL_REPLACE(0x1407f32c0, (events::Destroy_Static_Factory_Entry<0x140b31430>));
REIMPL_REPLACE(0x1407f32d0, (events::Destroy_Static_Factory_Entry<0x140b316a0>));
REIMPL_REPLACE(0x1407f32e0, (events::Destroy_Static_Factory_Entry<0x140b316a8>));
REIMPL_REPLACE(0x1407f32f0, (events::Destroy_Static_Factory_Entry<0x140b316b0>));
REIMPL_REPLACE(0x1407f3370, (events::Destroy_Static_Factory_Entry<0x140b31720>));
REIMPL_REPLACE(0x1407f3400, (events::Destroy_Static_Factory_Entry<0x140b317a8>));
REIMPL_REPLACE(0x1407f34b0, (events::Destroy_Static_Factory_Entry<0x140b318c0>));
REIMPL_REPLACE(0x1407f34c0, (events::Destroy_Static_Factory_Entry<0x140b318d0>));
REIMPL_REPLACE(0x1407f34d0, (events::Destroy_Static_Factory_Entry<0x140b318e0>));
REIMPL_REPLACE(0x1407f3710, (events::Destroy_Static_Factory_Entry<0x140b318f8>));
REIMPL_REPLACE(0x1407f37b0, engine::ai::Shutdown_Perception_Evaluators);
REIMPL_REPLACE(0x1407f3b80, (tiny::Destroy_Global<0x140b31b60, 0x14007b260>));
REIMPL_REPLACE(0x1407f4300, (tiny::Destroy_Global<0x140a2be20, 0x14050cbd0>));
REIMPL_REPLACE(0x1407f4390, (tiny::Destroy_Global<0x140b36b50, 0x1402da8d0>));
REIMPL_REPLACE(0x1407f4de0, (events::Destroy_Static_Factory_Entry<0x140b39050>));
REIMPL_REPLACE(0x1407f4df0, (events::Destroy_Static_Factory_Entry<0x140b39058>));
REIMPL_REPLACE(0x1407f4ee0, (events::Destroy_Static_Factory_Entry<0x140b39068>));
REIMPL_REPLACE(0x1407f51e0, (events::Destroy_Static_Factory_Entry<0x140b39320>));
REIMPL_REPLACE(0x1407f51f0, (events::Destroy_Static_Factory_Entry<0x140b39328>));
REIMPL_REPLACE(0x1407f5540, (tiny::Do_Nothing));
REIMPL_REPLACE(0x1407f5550, (tiny::Do_Nothing));
REIMPL_REPLACE(0x1407f5580, (tiny::Do_Nothing));
REIMPL_REPLACE(0x1407f5740, (events::Destroy_Static_Factory_Entry<0x140b39570>));
REIMPL_REPLACE(0x1407f5750, (events::Destroy_Static_Factory_Entry<0x140b39578>));
REIMPL_REPLACE(0x1407f5760, (events::Destroy_Static_Factory_Entry<0x140b39588>));
REIMPL_REPLACE(0x1407f5770, (events::Destroy_Static_Factory_Entry<0x140b39598>));
REIMPL_REPLACE(0x1407f5780, (events::Destroy_Static_Factory_Entry<0x140b395a0>));
REIMPL_REPLACE(0x1407f59e0, (events::Destroy_Static_Factory_Entry<0x140b39668>));
REIMPL_REPLACE(0x1407f59f0, (events::Destroy_Static_Factory_Entry<0x140b39670>));
REIMPL_REPLACE(0x1407f6070, (tiny::Destroy_Global<0x140b397f0, 0x140491010>));
REIMPL_REPLACE(0x1407f7f20, (tiny::Do_Nothing));
REIMPL_REPLACE(0x1407f7f30, (tiny::Do_Nothing));
REIMPL_REPLACE(0x1407f80e0, (events::Destroy_Static_Factory_Entry<0x140b3a218>));
REIMPL_REPLACE(0x1407f80f0, (events::Destroy_Static_Factory_Entry<0x140b3a220>));
REIMPL_REPLACE(0x1407f8100, (events::Destroy_Static_Factory_Entry<0x140b3a228>));
REIMPL_REPLACE(0x1407f8110, (events::Destroy_Static_Factory_Entry<0x140b3a230>));
REIMPL_REPLACE(0x1407f8120, engine::modes::Destroy_Ability_Factories);
REIMPL_REPLACE(0x1407fc0c8, (tiny::Destroy_Global<0x140b3b470, 0x140740b48>));
REIMPL_REPLACE(0x1407fc1b0, (tiny::Destroy_Global<0x140b3b6b0, 0x140740b48>));

std::uint8_t Get_Transform_Enabled(){return engine::graphics::Transforms().Enabled;}

namespace tiny {
void* Planetary_Type_Through_Object(const void* self, const void* object) {
    return reinterpret_cast<void*>(Get_Qword_Through_Second<0xb8, 0x140>(self, object));
}
}

namespace engine::modes {
std::int32_t Mode_Count(const void* manager) {
    return static_cast<std::int32_t>(tiny::Get_Dword_Field<0x50>(manager));
}
}
