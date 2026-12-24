#include "factory.hpp"
#include "factory_definitions.hpp"
#include "game/leaf/leaf_le/leaf_api_le.hpp"
#include <cstdlib>
#include <stdexcept>
#include "game/events/ev_a/select_event.hpp"
#include "game/events/ev_c/move_to_position_event.hpp"
#include "game/events/ev_a/move_to_garrison_event.hpp"
#include "game/events/ev_d/move_to_position_facing_event.hpp"
#include "game/events/ev_a/move_to_ray_event.hpp"
#include "game/events/ev_b/move_to_ray_facing_event.hpp"
#include "game/events/ev_b/move_to_object_event.hpp"
#include "game/events/ev_c/move_object_to_object_event.hpp"
#include "game/events/ev_b/attack_event.hpp"
#include "game/events/ev_a/escort_event.hpp"
#include "game/events/ev_d/move_through_objects_event.hpp"
#include "game/events/ev_c/reinforce_event.hpp"
#include "game/events/ev_b/facing_event.hpp"
#include "game/events/ev_a/special_weapon_fire_event.hpp"
#include "game/events/ev_b/stop_movement_event.hpp"
#include "game/events/ev_a/tactical_special_ability_event.hpp"
#include "game/events/ev_b/tactical_special_ability_with_dummy_target_event.hpp"
#include "game/events/ev_a/set_unit_ability_mode_event.hpp"
#include "game/events/ev_d/repair_hardpoint_event.hpp"
#include "game/events/ev_b/control_group_event.hpp"
#include "game/events/ev_d/place_beacon_event.hpp"
#include "game/events/ev_d/select_all_event.hpp"
#include "game/events/ev_d/garrison_event.hpp"
#include "game/events/ev_d/chat_event.hpp"
#include "game/events/ev_c/game_options_event.hpp"
#include "game/events/ev_c/save_game_event.hpp"
#include "game/events/ev_a/invade_event.hpp"
#include "game/events/ev_d/distribute_money_event.hpp"
#include "game/events/quit_game_event.hpp"
#include "game/events/ev_c/debug_event.hpp"
#include "game/events/ev_a/withdrawl_event.hpp"
#include "game/events/ev_a/resume_game_event.hpp"
#include "game/events/ev_b/set_ability_autofire_event.hpp"
#include "game/events/ev_d/frame_info_event.hpp"
#include "game/events/ev_a/frame_sync_event.hpp"
#include "game/events/ev_c/performance_metrics_event.hpp"
#include "game/events/ev_d/taunt_event.hpp"
#include "game/events/ev_b/production_event.hpp"
#include "game/events/ev_c/bombing_run_event.hpp"
#include "game/events/ev_a/planetary_bombard_event.hpp"
#include "game/events/ev_b/retreat_event.hpp"
#include "game/events/ev_b/galactic_sell_event.hpp"
#include "game/events/ev_b/setup_phase_move_event.hpp"
#include "game/events/ev_c/setup_phase_trigger_end_event.hpp"
#include "game/events/ev_c/fleet_management_event.hpp"
#include "game/events/ev_d/set_marker_id_event.hpp"
#include "game/events/ev_c/set_gui_index_event.hpp"
#include "game/events/ev_c/tactical_super_weapon_event.hpp"
#include "game/events/ev_c/tactical_build_event.hpp"
#include "game/events/ev_b/look_event.hpp"
#include "game/events/ev_d/tactical_sell_event.hpp"
#include "game/events/ev_a/cinematic_animation_event.hpp"
#include "game/events/ev_a/ally_event.hpp"
namespace events {
namespace {
void* Create_Special_Ability() { return leaf::SpecialAbilityEventFactoryClass_Create(nullptr); }
template<auto Create,int Type> struct Provider {
    static void* Make(void*) { return Create(); }
    static std::int32_t Id(void*) { return Type; }
    static constexpr Factory_Table Table{Make,Id};
};
struct Definition {
    std::uintptr_t Identity;
    Factory Instance;
    const Factory_Table* Table;
    void (*Cleanup)();
};
Definition definitions[]={
    {0x140b2ecc8,{},&Provider<Create_Select_Event,5>::Table,Destroy_Static_Factory_Entry<0x140b2ecc8>},
    {0x140b2ecd0,{},&Provider<Create_Move_To_Position_Event,1>::Table,Destroy_Static_Factory_Entry<0x140b2ecd0>},
    {0x140b2ecd8,{},&Provider<Create_Move_To_Garrison_Event,55>::Table,Destroy_Static_Factory_Entry<0x140b2ecd8>},
    {0x140b2ece0,{},&Provider<Create_Move_To_Position_Facing_Event,47>::Table,Destroy_Static_Factory_Entry<0x140b2ece0>},
    {0x140b2ece8,{},&Provider<Create_Move_To_Ray_Event,14>::Table,Destroy_Static_Factory_Entry<0x140b2ece8>},
    {0x140b2ecf0,{},&Provider<Create_Move_To_Ray_Facing_Event,19>::Table,Destroy_Static_Factory_Entry<0x140b2ecf0>},
    {0x140b2ecf8,{},&Provider<Create_Move_To_Object_Event,2>::Table,Destroy_Static_Factory_Entry<0x140b2ecf8>},
    {0x140b2ed00,{},&Provider<Create_Move_Object_To_Object_Event,3>::Table,Destroy_Static_Factory_Entry<0x140b2ed00>},
    {0x140b2ed08,{},&Provider<Create_Attack_Event,6>::Table,Destroy_Static_Factory_Entry<0x140b2ed08>},
    {0x140b2ed10,{},&Provider<Create_Escort_Event,21>::Table,Destroy_Static_Factory_Entry<0x140b2ed10>},
    {0x140b2eea8,{},&Provider<Create_Move_Through_Objects_Event,10>::Table,Destroy_Static_Factory_Entry<0x140b2eea8>},
    {0x140b2efc8,{},&Provider<Create_Reinforce_Event,12>::Table,Destroy_Static_Factory_Entry<0x140b2efc8>},
    {0x140b2f0d8,{},&Provider<Create_Facing_Event,20>::Table,Destroy_Static_Factory_Entry<0x140b2f0d8>},
    {0x140b2f0e0,{},&Provider<Create_Special_Weapon_Fire_Event,25>::Table,Destroy_Static_Factory_Entry<0x140b2f0e0>},
    {0x140b2f160,{},&Provider<Create_Stop_Movement_Event,29>::Table,Destroy_Static_Factory_Entry<0x140b2f160>},
    {0x140b2f1c8,{},&Provider<Create_Tactical_Special_Ability_Event,40>::Table,Destroy_Static_Factory_Entry<0x140b2f1c8>},
    {0x140b2f1d0,{},&Provider<Create_Tactical_Special_Ability_With_Dummy_Target_Event,57>::Table,Destroy_Static_Factory_Entry<0x140b2f1d0>},
    {0x140b2f230,{},&Provider<Create_Set_Unit_Ability_Mode_Event,43>::Table,Destroy_Static_Factory_Entry<0x140b2f230>},
    {0x140b2f238,{},&Provider<Create_Repair_Hardpoint_Event,45>::Table,Destroy_Static_Factory_Entry<0x140b2f238>},
    {0x140b2f250,{},&Provider<Create_Control_Group_Event,30>::Table,Destroy_Static_Factory_Entry<0x140b2f250>},
    {0x140b2f258,{},&Provider<Create_Place_Beacon_Event,48>::Table,Destroy_Static_Factory_Entry<0x140b2f258>},
    {0x140b2f260,{},&Provider<Create_Select_All_Event,37>::Table,Destroy_Static_Factory_Entry<0x140b2f260>},
    {0x140b30150,{},&Provider<Create_Garrison_Event,52>::Table,Destroy_Static_Factory_Entry<0x140b30150>},
    {0x140b30670,{},&Provider<Create_Chat_Event,16>::Table,Destroy_Static_Factory_Entry<0x140b30670>},
    {0x140b30680,{},&Provider<Create_Game_Options_Event,39>::Table,Destroy_Static_Factory_Entry<0x140b30680>},
    {0x140b313e0,{},&Provider<Create_Save_Game_Event,36>::Table,Destroy_Static_Factory_Entry<0x140b313e0>},
    {0x140b313f8,{},&Provider<Create_Invade_Event,9>::Table,Destroy_Static_Factory_Entry<0x140b313f8>},
    {0x140b31428,{},&Provider<Create_Distribute_Money_Event,42>::Table,Destroy_Static_Factory_Entry<0x140b31428>},
    {0x140b31430,{},&Provider<Create_Quit_Game_Event,15>::Table,Destroy_Static_Factory_Entry<0x140b31430>},
    {0x140b316a0,{},&Provider<Create_Debug_Event,11>::Table,Destroy_Static_Factory_Entry<0x140b316a0>},
    {0x140b316a8,{},&Provider<Create_Withdrawl_Event,49>::Table,Destroy_Static_Factory_Entry<0x140b316a8>},
    {0x140b316b0,{},&Provider<Create_Resume_Game_Event,51>::Table,Destroy_Static_Factory_Entry<0x140b316b0>},
    {0x140b31720,{},&Provider<Create_Set_Ability_Autofire_Event,58>::Table,Destroy_Static_Factory_Entry<0x140b31720>},
    {0x140b317a8,{},&Provider<Create_Special_Ability,13>::Table,Destroy_Static_Factory_Entry<0x140b317a8>},
    {0x140b318c0,{},&Provider<Create_Frame_Info_Event,0>::Table,Destroy_Static_Factory_Entry<0x140b318c0>},
    {0x140b318d0,{},&Provider<Create_Frame_Sync_Event,17>::Table,Destroy_Static_Factory_Entry<0x140b318d0>},
    {0x140b318e0,{},&Provider<Create_Performance_Metrics_Event,18>::Table,Destroy_Static_Factory_Entry<0x140b318e0>},
    {0x140b318f8,{},&Provider<Create_Taunt_Event,50>::Table,Destroy_Static_Factory_Entry<0x140b318f8>},
    {0x140b39050,{},&Provider<Create_Production_Event,7>::Table,Destroy_Static_Factory_Entry<0x140b39050>},
    {0x140b39058,{},&Provider<Create_Bombing_Run_Event,28>::Table,Destroy_Static_Factory_Entry<0x140b39058>},
    {0x140b39068,{},&Provider<Create_Planetary_Bombard_Event,54>::Table,Destroy_Static_Factory_Entry<0x140b39068>},
    {0x140b39320,{},&Provider<Create_Retreat_Event,22>::Table,Destroy_Static_Factory_Entry<0x140b39320>},
    {0x140b39328,{},&Provider<Create_Galactic_Sell_Event,46>::Table,Destroy_Static_Factory_Entry<0x140b39328>},
    {0x140b39570,{},&Provider<Create_Setup_Phase_Move_Event,31>::Table,Destroy_Static_Factory_Entry<0x140b39570>},
    {0x140b39578,{},&Provider<Create_Setup_Phase_Trigger_End_Event,32>::Table,Destroy_Static_Factory_Entry<0x140b39578>},
    {0x140b39588,{},&Provider<Create_Fleet_Management_Event,8>::Table,Destroy_Static_Factory_Entry<0x140b39588>},
    {0x140b39598,{},&Provider<Create_Set_Marker_ID_Event,53>::Table,Destroy_Static_Factory_Entry<0x140b39598>},
    {0x140b395a0,{},&Provider<Create_Set_GUI_Index_Event,56>::Table,Destroy_Static_Factory_Entry<0x140b395a0>},
    {0x140b39668,{},&Provider<Create_Tactical_Super_Weapon_Event,38>::Table,Destroy_Static_Factory_Entry<0x140b39668>},
    {0x140b39670,{},&Provider<Create_Tactical_Build_Event,33>::Table,Destroy_Static_Factory_Entry<0x140b39670>},
    {0x140b3a218,{},&Provider<Create_Look_Event,4>::Table,Destroy_Static_Factory_Entry<0x140b3a218>},
    {0x140b3a220,{},&Provider<Create_Tactical_Sell_Event,34>::Table,Destroy_Static_Factory_Entry<0x140b3a220>},
    {0x140b3a228,{},&Provider<Create_Cinematic_Animation_Event,26>::Table,Destroy_Static_Factory_Entry<0x140b3a228>},
    {0x140b3a230,{},&Provider<Create_Ally_Event,35>::Table,Destroy_Static_Factory_Entry<0x140b3a230>},
};
static_assert(sizeof(definitions)/sizeof(definitions[0])==54);
static_assert(SelectEventClass::kEventType==5);
static_assert(MoveToPositionEventClass::kEventType==1);
static_assert(MoveToGarrisonEventClass::kEventType==55);
static_assert(MoveToPositionFacingEventClass::kEventType==47);
static_assert(MoveToRayEventClass::kEventType==14);
static_assert(MoveToRayFacingEventClass::kEventType==19);
static_assert(MoveToObjectEventClass::kEventType==2);
static_assert(MoveObjectToObjectEventClass::kEventType==3);
static_assert(AttackEventClass::kEventType==6);
static_assert(EscortEventClass::kEventType==21);
static_assert(MoveThroughObjectsEventClass::kEventType==10);
static_assert(ReinforceEventClass::kEventType==12);
static_assert(FacingEventClass::kEventType==20);
static_assert(SpecialWeaponFireEventClass::kEventType==25);
static_assert(StopMovementEventClass::kEventType==29);
static_assert(TacticalSpecialAbilityEventClass::kEventType==40);
static_assert(TacticalSpecialAbilityWithDummyTargetEventClass::kEventType==57);
static_assert(SetUnitAbilityModeEventClass::kEventType==43);
static_assert(RepairHardpointEventClass::kEventType==45);
static_assert(ControlGroupEventClass::kEventType==30);
static_assert(PlaceBeaconEventClass::kEventType==48);
static_assert(SelectAllEventClass::kEventType==37);
static_assert(GarrisonEventClass::kEventType==52);
static_assert(ChatEventClass::kEventType==16);
static_assert(GameOptionsEventClass::kEventType==39);
static_assert(SaveGameEventClass::kEventType==36);
static_assert(InvadeEventClass::kEventType==9);
static_assert(DistributeMoneyEventClass::kEventType==42);
static_assert(QuitGameEventClass::kEventType==15);
static_assert(DebugEventClass::kEventType==11);
static_assert(WithdrawlEventClass::kEventType==49);
static_assert(ResumeGameEventClass::kEventType==51);
static_assert(SetAbilityAutofireEventClass::kEventType==58);
static_assert(FrameInfoEventClass::kEventType==0);
static_assert(FrameSyncEventClass::kEventType==17);
static_assert(PerformanceMetricsEventClass::kEventType==18);
static_assert(TauntEventClass::kEventType==50);
static_assert(ProductionEventClass::kEventType==7);
static_assert(BombingRunEventClass::kEventType==28);
static_assert(PlanetaryBombardEventClass::kEventType==54);
static_assert(RetreatEventClass::kEventType==22);
static_assert(GalacticSellEventClass::kEventType==46);
static_assert(SetupPhaseMoveEventClass::kEventType==31);
static_assert(SetupPhaseTriggerEndEventClass::kEventType==32);
static_assert(FleetManagementEventClass::kEventType==8);
static_assert(SetMarkerIDEventClass::kEventType==53);
static_assert(SetGUIIndexEventClass::kEventType==56);
static_assert(TacticalSuperWeaponEventClass::kEventType==38);
static_assert(TacticalBuildEventClass::kEventType==33);
static_assert(LookEventClass::kEventType==4);
static_assert(TacticalSellEventClass::kEventType==34);
static_assert(CinematicAnimationEventClass::kEventType==26);
static_assert(AllyEventClass::kEventType==35);
Definition& Find(std::uintptr_t identity) {
    for(auto& d:definitions) if(d.Identity==identity) return d;
    throw std::out_of_range("Unknown static event factory identity");
}
}
void Initialize_Static_Factory(std::uintptr_t identity) {
    auto& d=Find(identity);Initialize_Factory(d.Instance,*d.Table,d.Cleanup,std::atexit);
}
void Destroy_Static_Factory(std::uintptr_t identity) {
    Destroy_Base_Factory(&Find(identity).Instance);
}
}
