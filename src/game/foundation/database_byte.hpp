#pragma once
#include <cstdint>
namespace foundation {
struct Database_Byte_Holder {void** Table;void* Instance;};
Database_Byte_Holder& Database_Byte_Record() noexcept;
void* Database_Byte();
void Shutdown_Database_Byte() noexcept;
void Restore_Database_Byte_Table() noexcept;
std::int32_t Register_Database_Byte_Restore();
void* Delete_Database_Byte_Holder(void*,std::uint32_t);
}
