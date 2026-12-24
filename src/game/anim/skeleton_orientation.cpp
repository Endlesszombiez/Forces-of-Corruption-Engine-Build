#include "game/anim/skeleton_orientation.hpp"

#include <cmath>

#include "core/hook.hpp"

namespace {

// Divides a 3-vector by its length when that length is positive, as the original does.
void normalize_if_positive(float& x, float& y, float& z, float length) {
    if (0.0f < length) {
        const float inverse = 1.0f / length;
        x = x * inverse;
        y = y * inverse;
        z = z * inverse;
    }
}

}  // namespace

void orient_resource_basis(float* basis, const float* p, const float* q) {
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
REIMPL_REPLACE(0x1401483e0, orient_resource_basis);

void orient_resource_toward_view(float* basis, const float* view) {
    // Direction to the view and the view's second column.
    const float direction[3] = {view[3] - basis[3], view[7] - basis[7], view[11] - basis[11]};
    const float column[3] = {view[1], view[5], view[9]};
    orient_resource_basis(basis, direction, column);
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
