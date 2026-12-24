#pragma once

namespace foundation {
// Native one-slot vector of borrowed cluster pointers; storage only is owned.
void Install_Cluster_Pointer_Vector_Table(void* vector) noexcept;
void Destroy_Cluster_Pointer_Vector(void* vector);
}
