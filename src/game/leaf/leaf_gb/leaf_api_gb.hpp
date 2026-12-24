#pragma once
#include <cstdint>
namespace leaf { std::int32_t Value_Minus_Child_Totals_GB(void*); }

namespace leaf {
// Existing native56be20: charge the authored energy cost of shield regeneration.
bool Consume_Shield_Regeneration_Energy_GB(std::uintptr_t behavior,void* object,float amount);
}

namespace leaf {
// 0x140559f70: borrowed address of the value field for a full-width key.
void* Lookup_Value_Address_By_U64_GB(void* self,std::uint64_t key);
}
