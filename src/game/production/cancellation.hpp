#pragma once
#include <cstdint>

namespace engine::production {
enum class Cancel_Target { First, Last_Of_Type, Slot };

// Returns the borrowed type for speech and sound, or null if no order matched.
void* Cancel_Order(void* behavior, void* planet, std::int32_t category, void* player,
                   bool refund, Cancel_Target target, void* type = nullptr, std::int32_t slot = -1);
}
