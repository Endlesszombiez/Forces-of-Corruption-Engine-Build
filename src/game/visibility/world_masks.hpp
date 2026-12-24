#pragma once
#include <cstdint>
namespace engine::visibility {
struct Mask_Player { bool Present; bool Local; std::int32_t Index; };
using Mask_Player_Lookup = Mask_Player(*)(void* context,std::int32_t slot);
// Frees the three owned buffers and each 0x58 record. Shared masks are borrowed.
// A null array preserves the descriptor, matching the recovered base cleanup.
void Release_World_Masks(std::int32_t& count,void**& masks) noexcept;
// Prepares every mask before replacing the old descriptor; failures preserve
// it and the output dimensions. Saved indices are borrowed and never consumed.
// This transaction ends before perception-grid and renderer initialization.
void Prepare_World_Masks(std::int32_t& count,void**& masks,std::int32_t requested,
    Mask_Player_Lookup lookup,void* context,const float* top_left,const float* bottom_right,
    const std::int32_t* saved,std::int32_t saved_count,std::int32_t& width,std::int32_t& height);
}
