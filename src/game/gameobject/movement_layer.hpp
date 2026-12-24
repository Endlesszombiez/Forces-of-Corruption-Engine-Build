#pragma once
#include <cstdint>

class GameObjectClass;

// 0x140397900: existing native query; moving is consumed as an unsigned byte.
std::int32_t Get_Object_Movement_Layer(GameObjectClass* object, std::uint8_t moving);
