#pragma once
class GameObjectClass;
class GameObjectTypeClass;
namespace engine::gameobject {
// Native tactical minimap shapes; consumes real visibility and selection state.
void Queue_Radar_Overlay(GameObjectClass*);
// Consumes one caller-owned render reference on every exit; holder remains borrowed.
void Queue_Type_Radar_Overlay(GameObjectTypeClass*,int player_id,void* render_object_ref);
}
