#pragma once
#include <cstdint>

namespace leaf {
// Registered 0x1403f75a0: erase one 32-byte entry from the 24-byte descriptor.
bool Erase_Entry_At_Index_GW(void* descriptor,std::int32_t index);
}
