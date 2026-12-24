#pragma once
#include <cstdint>
namespace leaf {
// 0x140549e80: existing signed-byte-count small-vector append owner.
bool Append_Int_To_Small_Vector(void* self, const std::int32_t* value);
}
