#pragma once
// Basis orientation of a skeleton resource transform. A basis is a 4x3 block
// of floats stored as three rows of four (x, y, z, w) with the translation in
// the last column: the 3x3 part is basis[0,1,2 | 4,5,6 | 8,9,10]; elements 3, 7
// and 11 are never written here.

// 1401483e0. Rebuilds the basis from `p` and `q`: the normalized `p` becomes
// column 1 (elements 1, 5, 9), the normalized cross product q x p becomes
// column 0 and the third axis is the cross of that with p. Columns are scaled
// by the old column 2 length (elements 2, 6, 10).
void orient_resource_basis(float* basis, const float* p, const float* q);

// 140148690. Orients the basis toward the view: the direction is the view
// translation minus the basis translation, and the reference is the view's
// second column (elements 1, 5, 9).
void orient_resource_toward_view(float* basis, const float* view);

// 140148700. Aligns the basis's column with `direction`, keeping the column
// lengths. Writes the same nine elements as orient_resource_basis.
void align_resource_basis(float* basis, const float* direction);
