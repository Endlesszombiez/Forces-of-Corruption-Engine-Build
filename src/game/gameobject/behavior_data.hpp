#pragma once
// Lazy creators for the behavior data blocks owned by GameObjectClass. Each runs
// from a behavior's Initialize_Object slot (or a similar owner method) and
// allocates its block on first use. The object is raw memory; GameObjectClass
// is not declared yet. behavior_data.cpp holds the full offset table.
class GameObjectClass;

namespace gameobject {

void* Create_Unit_AI_Data(GameObjectClass* object);
void* Create_Ability_Countdown_Data(GameObjectClass* object);
void* Create_Affected_By_Shield_Data(GameObjectClass* object);
void* Create_Ambient_SFX_Data(GameObjectClass* object);
void* Create_Barrage_Area_Data(GameObjectClass* object);
void* Create_Base_Shield_Data(GameObjectClass* object);
void* Create_Bomb_Data(GameObjectClass* object);
void* Create_Buzz_Droids_Data(GameObjectClass* object);
void* Create_Capture_Point_Data(GameObjectClass* object);
void* Create_Cash_Point_Data(GameObjectClass* object);
void* Create_Corrupt_Systems_Data(GameObjectClass* object);
void* Create_Damage_Tracking_Data(GameObjectClass* object);
void* Create_Death_Data(GameObjectClass* object);
void* Create_Debris_Data(GameObjectClass* object);
void* Create_Demolition_Data(GameObjectClass* object);
void* Create_Deploy_Troopers_Data(GameObjectClass* object);
void* Create_Dynamic_Transform_Data(GameObjectClass* object);
void* Create_Earthquake_Target_Data(GameObjectClass* object);
void* Create_Fleet_Data(GameObjectClass* object);
void* Create_Set_GUI_Index_Event_Data(GameObjectClass* object);
void* Create_Garrison_Data(GameObjectClass* object);
void* Create_Hint_Data(GameObjectClass* object);
void* Create_Idle_Data(GameObjectClass* object);
void* Create_Infection_Data(GameObjectClass* object);
void* Create_Invulnerable_Data(GameObjectClass* object);
void* Create_Land_Obstacle_Data(GameObjectClass* object);
void* Create_Lure_Data(GameObjectClass* object);
void* Create_Marker_Data(GameObjectClass* object);
void* Create_Production_Data(GameObjectClass* object);
void* Create_Projectile_Data(GameObjectClass* object);
void* Create_Proximity_Mine_Data(GameObjectClass* object);
void* Create_Select_Data(GameObjectClass* object);
void* Create_Spawn_Indigenous_Units_Data(GameObjectClass* object);
void* Create_Spawn_Squadron_Data(GameObjectClass* object);
void* Create_Special_Weapon_Data(GameObjectClass* object);
void* Create_Squad_Leader_Data(GameObjectClass* object);
void* Create_Tactical_Build_Objects_Data(GameObjectClass* object);
void* Create_Tactical_Sell_Data(GameObjectClass* object);
void* Create_Tactical_Super_Weapon_Data(GameObjectClass* object);
void* Create_Tactical_Under_Construction_Data(GameObjectClass* object);
void* Create_Team_Data(GameObjectClass* object);
void* Create_Telekinesis_Target_Data(GameObjectClass* object);
void* Create_Transport_Data(GameObjectClass* object);
void* Create_Vehicle_Thief_Data(GameObjectClass* object);
void* Create_Boardable_Data(GameObjectClass* object);
void* Create_Hard_Point_Vector_Data(GameObjectClass* object);

}  // namespace gameobject
