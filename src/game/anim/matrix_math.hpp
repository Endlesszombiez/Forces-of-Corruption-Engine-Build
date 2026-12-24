#pragma once
namespace engine::math {
// Row-major 4x4 matrices and row vectors, matching the renderer's D3D9 layout.
// Inputs and outputs may alias. Storage is copied through byte views so the
// recovered float/word/struct matrix views share the same implementation.
void* Matrix_Multiply(void* output,const void* left,const void* right) noexcept;
void* Matrix_Transpose(void* output,const void* input) noexcept;
// Writes determinant even on failure. Zero/unordered determinant returns null
// and leaves output untouched (except an explicitly overlapping determinant).
void* Matrix_Inverse(void* output,float* determinant,const void* input) noexcept;
void* Matrix_Look_At_LH(void* output,const void* eye,const void* target,const void* up) noexcept;
void* Matrix_Perspective_Fov_LH(void* output,float fov,float aspect,float near_plane,float far_plane) noexcept;
void* Matrix_Translation(void* output,float x,float y,float z) noexcept;
void* Vector3_Normalize(void* output,const void* input) noexcept;
void* Vector4_Transform(void* output,const void* vector,const void* matrix) noexcept;
}
namespace engine::math {
void* Matrix_Perspective_Fov_RH(void* output,float fov,float aspect,float near_plane,float far_plane) noexcept;
void* Matrix_Ortho_RH(void* output,float width,float height,float near_plane,float far_plane) noexcept;
}
