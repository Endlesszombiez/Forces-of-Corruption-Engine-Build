#pragma once
#include <cmath>

// Numeric routines shared by the native ABI and graphics commands.
// No scene, global lighting state or animation callback is accessible here.
namespace engine::animation::billboard {
// Divides a 3-vector by its length when that length is positive, as the original does.
inline void normalize_if_positive(float& x, float& y, float& z, float length) {
    if (0.0f < length) {
        const float inverse = 1.0f / length;
        x = x * inverse;
        y = y * inverse;
        z = z * inverse;
    }
}

inline float Normalize(float* vector) noexcept {
    const float length = std::sqrt(vector[0] * vector[0] + vector[1] * vector[1] + vector[2] * vector[2]);
    if (0.0f < length) {
        const float inverse = 1.0f / length;
        vector[0] = vector[0] * inverse;
        vector[1] = vector[1] * inverse;
        vector[2] = vector[2] * inverse;
    }
    return length;
}

inline void Basis(float* basis,const float* p,const float* q) noexcept {
    // Length of the basis column (elements 2, 6, 10), taken before any write.
    const float scale = std::sqrt(basis[6] * basis[6] + basis[2] * basis[2] + basis[10] * basis[10]);

    float p0 = p[0];
    float p1 = p[1];
    float p2 = p[2];
    // Cross product q x p.
    float c0 = q[1] * p2 - q[2] * p1;
    float c1 = q[2] * p0 - q[0] * p2;
    float c2 = q[0] * p1 - q[1] * p0;
    // Cross product of c with p, as the third axis.
    float d0 = c2 * p1 - c1 * p2;
    float d1 = c0 * p2 - c2 * p0;
    float d2 = c1 * p0 - c0 * p1;

    normalize_if_positive(p0, p1, p2, std::sqrt(p1 * p1 + p0 * p0 + p2 * p2));
    normalize_if_positive(c0, c1, c2, std::sqrt(c1 * c1 + c0 * c0 + c2 * c2));
    normalize_if_positive(d0, d1, d2, std::sqrt(d1 * d1 + d0 * d0 + d2 * d2));

    basis[0] = c0 * scale;
    basis[1] = p0 * scale;
    basis[2] = d0 * scale;
    basis[4] = c1 * scale;
    basis[5] = scale * p1;
    basis[6] = scale * d1;
    basis[8] = c2 * scale;
    basis[9] = scale * p2;
    basis[10] = scale * d2;
}

inline void Toward(float* basis,const float* view) noexcept {
    // Direction to the view and the view's second column.
    const float direction[3] = {view[3] - basis[3], view[7] - basis[7], view[11] - basis[11]};
    const float column[3] = {view[1], view[5], view[9]};
    Basis(basis, direction, column);
}
}
