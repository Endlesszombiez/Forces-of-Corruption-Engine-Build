#pragma once
namespace engine::modes {
enum class Collision_Kind { Base, Moving_Pair, Moving_Stopped, Stopped_Pair, Terrain };
void Install_Collision_Tables(void* object,Collision_Kind kind);
}
