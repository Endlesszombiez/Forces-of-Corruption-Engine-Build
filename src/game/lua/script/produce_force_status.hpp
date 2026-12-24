#pragma once
#include <cstdint>
namespace engine::lua {
const void* Produce_Force_Status_Type() noexcept;
const void* Produce_Force_Status_Descriptor(void*);
void Install_Produce_Force_Status_Tables(void*);
void* Construct_Produce_Force_Status(void*);
void* Delete_Produce_Force_Status(void*,std::uint32_t);
}
namespace leaf {void* Destroy_Produce_Force_Status_Contents_UV(void*);}
