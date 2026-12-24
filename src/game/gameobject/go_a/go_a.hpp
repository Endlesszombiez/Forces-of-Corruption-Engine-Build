#pragma once
// GameObjectClass free functions recovered in the go_a round. Each takes the
// object as its first argument, like the original.
#include <cstdint>

#include "game/datapack/dp_b/game_object_vector.hpp"

class GameObjectClass;

namespace gameobject {

void Clear_Unknown3B9(GameObjectClass* object);
GameObjectVectorClass* Get_Transport_Objects(GameObjectClass* object);
void Reset_Locomotor_29C_2A0(GameObjectClass* object);
void Reset_Locomotor_State(GameObjectClass* object);
void Set_Locomotor_State(GameObjectClass* object, std::int32_t value_290, std::uint32_t value_294, float float_298);
void Get_Locomotor_State(GameObjectClass* object, std::int32_t* value_290, std::uint32_t* value_294, float* float_298);
float Get_Special_Ability_Float_90(GameObjectClass* object);
float Distance_To_Point(GameObjectClass* object, const float* point);
bool Has_Selection_Flag(GameObjectClass* object);
bool Is_Owned_By_Local_Player(GameObjectClass* object);
void Set_Light_Effect_Chunk1(GameObjectClass* object, const std::int32_t* values);

}  // namespace gameobject
