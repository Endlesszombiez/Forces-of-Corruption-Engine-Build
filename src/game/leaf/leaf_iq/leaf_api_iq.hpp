#pragma once

// Entry points used by other leaf groups (leaf_iq, STL round).

namespace leaf {
void Move_Record_B8(void* unused, void* destination, void* source);  // 0x1406be780
}  // namespace leaf

#include <cstdint>
namespace leaf {void* Delete_Campaign_Name_Record(void*,std::uint32_t);}
