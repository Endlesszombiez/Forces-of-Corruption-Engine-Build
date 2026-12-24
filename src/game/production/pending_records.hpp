#pragma once
#include <cstdint>
namespace engine::production {
// Shared3-pointer vector of borrowed pending production records.
void* Pending_Records() noexcept;
void Clear_Pending_Records() noexcept;
std::int32_t Register_Pending_Record_Cleanup();
}
