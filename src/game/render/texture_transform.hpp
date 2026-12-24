#pragma once
namespace engine::graphics {
// Animated texture parameters: scale, rotation, translation speed, direction.
// Recovered texture mapping is triangular: V.x is negative zero, not -U.y.
// Both output rows are optional. Inputs are cached before either is written;
// overlapping outputs follow U-then-V publication, as in the original helper.
void Texture_Transform_Rows(const float* parameters,float time,float* u,float* v);
// Row-major local texture mapping multiplied by a row-major 4x4 input matrix.
// Staging permits the output to alias the parameters or input matrix.
void Build_Texture_Matrix(const float* parameters,float time,const float* matrix,float* output);
}
