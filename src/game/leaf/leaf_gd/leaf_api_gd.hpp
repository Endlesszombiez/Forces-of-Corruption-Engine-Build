#pragma once
#include <cstdint>

namespace leaf {
// Table lookup (0x1401984a0): returns the 64-bit entry `index` of the table at 0x140a70560.
void* Get_Pointer_Table_Entry_140a70560(std::int32_t index);
}  // namespace leaf
