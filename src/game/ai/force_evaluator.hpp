#pragma once
#include <cstdint>
namespace engine::ai {
void* Construct_Force_Evaluator_Header(void*,void* borrowed_owner,bool friendly);
void* Delete_Planet_Force_Evaluator(void*,std::uint32_t);
std::uint64_t& Capital_Category_Mask() noexcept;
void Resolve_Capital_Category();
}
