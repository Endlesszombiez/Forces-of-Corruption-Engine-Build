#include "game/anim/skeleton_orientation.hpp"

#include <cmath>

#include "core/hook.hpp"

#include "billboard_math.hpp"

using engine::animation::billboard::normalize_if_positive;

void orient_resource_basis(float* basis, const float* p, const float* q) {
    engine::animation::billboard::Basis(basis,p,q);
}
REIMPL_REPLACE(0x1401483e0, orient_resource_basis);

void orient_resource_toward_view(float* basis, const float* view) {
    engine::animation::billboard::Toward(basis,view);
}
REIMPL_REPLACE(0x140148690, orient_resource_toward_view);

void align_resource_basis(float* basis, const float* direction) {
    // Basis column elements, taken before any write.
    const float b1 = basis[2];
    float b3 = basis[6];
    float b4 = basis[10];
    const float d0 = direction[0];
    const float d1 = direction[1];
    const float d2 = direction[2];

    const float c0 = b3 * d2 - b4 * d1;
    const float c1 = b4 * d0 - b1 * d2;
    const float c2 = b1 * d1 - b3 * d0;
    const float scale = std::sqrt(b3 * b3 + b1 * b1 + b4 * b4);

    float e1 = c2 * b3 - c1 * b4;
    float e0 = c0 * b4 - c2 * b1;
    float e2 = c1 * b1 - c0 * b3;

    float c0n = c0;
    float c1n = c1;
    float c2n = c2;
    normalize_if_positive(e0, e1, e2, std::sqrt(e0 * e0 + e1 * e1 + e2 * e2));
    normalize_if_positive(c0n, c1n, c2n, std::sqrt(c1n * c1n + c0n * c0n + c2n * c2n));

    float b1n = b1;
    if (0.0f < scale) {
        const float inverse = 1.0f / scale;
        b1n = inverse * b1n;
        b3 = inverse * b3;
        b4 = inverse * b4;
    }

    basis[0] = c0n * scale;
    basis[2] = b1n * scale;
    basis[1] = e1 * scale;
    basis[4] = c1n * scale;
    basis[8] = c2n * scale;
    basis[5] = scale * e0;
    basis[6] = scale * b3;
    basis[9] = scale * e2;
    basis[10] = scale * b4;
}
REIMPL_REPLACE(0x140148700, align_resource_basis);
