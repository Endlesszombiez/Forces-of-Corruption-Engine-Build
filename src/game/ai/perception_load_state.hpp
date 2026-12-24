#pragma once
#include <cstdint>
namespace engine::ai {
// Cursor for the 10008/10007 perception-record sequence, owned per loader target.
void Begin_Perception_Records(void*,std::uint32_t);
std::uint32_t Perception_Record_Index(void*);
void Advance_Perception_Record(void*);
void Forget_Perception_Records(void*) noexcept;
}
