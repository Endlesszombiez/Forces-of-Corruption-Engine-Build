#include "game/gameobject/hardpoint_vector.hpp"
#include "game/foundation/dynamic_vector_destructors.hpp"
namespace gameobject {
namespace {
using Delete = void*(*)(void*, std::uint32_t);
const Delete Table[]{Delete_Hardpoint_Vector};
}
void Install_Hardpoint_Vector_Table(void* vector) noexcept {
    static_cast<foundation::AnyDynamicVector*>(vector)->VTable = const_cast<Delete*>(Table);
}
void* Delete_Hardpoint_Vector(void* vector, std::uint32_t flags) {
    Install_Hardpoint_Vector_Table(vector);
    foundation::Free_Dynamic_Vector_Storage(static_cast<foundation::AnyDynamicVector*>(vector), nullptr);
    if (flags & 1) foundation::Deallocate_Sized(vector, 0x18);
    return vector;
}
REIMPL_REPLACE(0x14038a280, Delete_Hardpoint_Vector);
}
