#pragma once
#include <cstdint>
namespace engine::lua {
const void* Distribution_Type() noexcept;
void* Construct_Distribution(void*);
void* New_Distribution(std::uint32_t kind=0x823);
void Publish_Distribution(void* script);
}
