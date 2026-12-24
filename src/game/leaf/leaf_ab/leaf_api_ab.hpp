#pragma once
// Leaf routines in group leaf_ab that other recovered code calls directly.
// Object parameters are untyped; the definitions cast to their own partial
// layout structs (see leaf_ab.cpp). Original names are unknown unless noted.
#include <cstdint>

namespace leaf {

// Data-pack constructor of TacticalBuildObjectsDataPackClass (vtable
// 0x1408999c0). Stores the vtable, zeroes the fields, returns `self`.
void* Construct_TacticalBuildObjectsDataPack(void* self);  // 0x140561270

// Data-pack constructor of ProximityMineDataPackClass (vtable 0x140899b50).
// Stores the vtable, initializes the sub-object at +0x10 through 0x1404c3ee0,
// returns `self`.
void* Construct_ProximityMineDataPack(void* self);  // 0x140564230

void* Construct_Collision_Listener_Object(void* self, std::int32_t value);  // 0x1405c5f70
void Signal_Add_Item_And_Connect(void* self, void* item);  // 0x1405c6240
void* Construct_GameObjectPerceptualEvaluator(void* self, void* owner);  // 0x1406d7e50

}  // namespace leaf
