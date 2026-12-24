#pragma once
#include "game/foundation/modifier_reduction.hpp"
namespace engine::production {
struct Owner_Default_Record {
 float Weight;
 std::int32_t Id;
 std::uint32_t State;
 std::int32_t Original_Owner;
 engine::modifiers::Reduction<float> Modifiers;
};
static_assert(sizeof(Owner_Default_Record)==0x30);
static_assert(offsetof(Owner_Default_Record,Modifiers)==0x10);
Owner_Default_Record& Cached_Owner_Default(bool valid);
Owner_Default_Record* Peek_Cached_Owner_Default(bool valid) noexcept;
void Destroy_Cached_Owner_Default(bool valid) noexcept;
}
