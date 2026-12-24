#pragma once
#include <cstdint>

namespace leaf {
// Reuse the synchronous configuration reader and its existing returned-byte test.
void Set_Flag_If_Ok_V_Entry(void* self, const void* name, std::uint8_t flag);
}
