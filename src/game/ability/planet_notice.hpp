#pragma once
#include <cstdint>

namespace engine::abilities {
enum class Planet_Notice { Remove_Corruption, Corruption, Credit_Siphon };

// Only the player issuing the order sees the notice. The target supplies
// the displayed planet name and faction color, even for hostile orders.
bool Notify_Planet_Order(Planet_Notice kind, std::int32_t issuer, void* target);
}
