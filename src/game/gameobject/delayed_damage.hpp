#pragma once
#include "game/statics/msvc_stl.hpp"
namespace gameobject {
struct Delayed_Damage {
 std::uint32_t Cause;float Amount;std::uint32_t Variant;std::int32_t Frames,Group;
 std::uint32_t Unwritten14;game_stl::String Target;
};
static_assert(sizeof(Delayed_Damage)==0x38&&offsetof(Delayed_Damage,Target)==0x18);
void Destroy_Delayed_Damage(void* record);
void Destroy_Delayed_Damage_Range(void* first,void* last);
void Clear_Delayed_Damage(void* vector);
void Tidy_Delayed_Damage(void* vector);
}
