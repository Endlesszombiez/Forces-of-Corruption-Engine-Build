#pragma once
#include <cstdint>
namespace gameobject {
void Install_Registry_Table(void*) noexcept;
void* Delete_Registry(void*,std::uint32_t);
void* Construct_Registry_Reference_List(void*) noexcept;
void Install_Registry_Reference_List_Table(void*) noexcept;
void* First_Registry_List_Object(void*) noexcept;
enum class Registry_Vector { Pointers,References,Conflicts,Creation };
void Install_Registry_Vector_Table(void*,Registry_Vector) noexcept;
void Destroy_Registry_Vector(void*,Registry_Vector);
// Reused deployment buffer; elements are borrowed game-object pointers.
void* Deployment_Objects_Scratch();
void Clear_Deployment_Objects_Scratch();
}
