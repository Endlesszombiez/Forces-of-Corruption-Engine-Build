#pragma once
#include <cstdint>
namespace engine::lua {
// Game request identity: persisted as four bytes; low seven bits tag status signals.
std::uint32_t& Next_Production_Request() noexcept;
const void* Produce_Command_Type() noexcept;
const void* Production_Status_Type() noexcept;
void* New_Produce_Command(std::int32_t type);
void Publish_Produce_Command(void* script);
void* New_Production_Status(std::uint32_t type);
void* Delete_Production_Status(void*,std::uint32_t flags);
void* Delete_Production_Status_Listener(void*,std::uint32_t flags);
}
