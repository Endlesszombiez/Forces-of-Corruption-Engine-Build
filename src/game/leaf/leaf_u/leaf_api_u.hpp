#pragma once
// Leaf routines in group leaf_u that other recovered code calls directly.
// Object parameters are untyped; the definitions cast them to their own
// layout structs (see leaf_u.cpp). The original names are unknown.
#include <cstdint>

namespace leaf {
// Existing native statistics/allocation facade for original 0x14013d4a0.
bool Add_Int_To_Current_Float_Then_Forward_KY_Entry(std::int32_t delta,void* vertices,std::int32_t indices,void* index_output);

// Constructors that take the block already allocated by the caller and return
// it. They set the vtable pointers of the render-system class they build.
void* Construct_D3dEffectInstance(void* self);  // 0x14018b120
void* Construct_D3dRenderTarget(void* self);    // 0x140197f80
void* Construct_D3dDepthBuffer(void* self);     // 0x140198890

// Returns |a| + |b| of two float results (see leaf_u.cpp), used as a radius.
float Abs_Weighted_Pair_Sum(const void* first, const void* second);  // 0x14020d140
std::uint64_t Read_Qword_Global_140a7d078();  // 0x140216870

}  // namespace leaf

namespace leaf {bool Point_In_Rect_Inclusive_U(void*,const float*,const float*);}
