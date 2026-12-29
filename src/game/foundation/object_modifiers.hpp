#pragma once

namespace leaf {
// Indices in the eleven modifier groups used for tactical stat reads.
enum class Tactical_Stat { Health = 2, Shields = 3, Energy_Capacity = 4, Fire_Rate = 6, Sight = 7, Range = 8 };
float Apply_Tactical_Stat(void* object, Tactical_Stat stat, float base);
}
