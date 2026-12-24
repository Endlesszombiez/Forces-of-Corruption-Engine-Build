#pragma once
#include <cstdint>
#include <cstddef>
// Native compatibility tables preserve the recovered ModelClass13+1 slot ABI.
// Layout remains150 bytes, with RefCountClass at0 and membership at10.
namespace engine::graphics {
// Consumes an unreferenced renderable clone; releases it on construction failure.
void* Construct_Model_From_Renderable(void*);
// Reserves rollback ownership before the factory creates its renderable clone.
void* Construct_Configured_Model(void* context,void*(*create)(void*),void(*configure)(void*,void*,void*));
void Install_Model_Class_Tables(void*) noexcept;
// Unpublished clone construction can itself encounter throwing final cleanup.
void Drain_Pending_Model_Construction();
std::size_t Pending_Model_Construction_Count() noexcept;
const float* Model_Identity_Transform() noexcept;
}
namespace leaf {
void* ModelClass_Construct_RO(void*);
void* Model_Copy_Construct_RG(void*,void*,void*);
void* Model_Delete_RP(void*,std::uint32_t);
void* Model_Clone_RP(void*,void*);
void* Delete_Model_From_Subobject_SD(void*,std::uint32_t);
const float* ModelClass_Get_Transform_LX(void*);
std::uintptr_t ModelClass_Set_Transform_LZ(void*,void*);
std::uintptr_t ModelClass_Get_Render_Bounds_LY(void*,void*);
std::uintptr_t Query_Gated_Renderable_RD(void*,void*);
}
