#pragma once
#include <cstdint>

namespace leaf {
// Existing JC facade for original3fa420; preserve raw byte and first-argument evaluation.
std::uint8_t Global_Kind_Or_Owner_Flag_Entry(std::uintptr_t ignored, void* object);
}
