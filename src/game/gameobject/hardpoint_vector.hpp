#pragma once
#include <cstdint>
namespace gameobject {
// DynamicVectorClass<HardPointClass*>: one scalar deleting slot. Pointees are
// owned by GameObjectClass and released separately, never by this vector.
void Install_Hardpoint_Vector_Table(void* vector) noexcept;
void* Delete_Hardpoint_Vector(void* vector, std::uint32_t flags);
}
