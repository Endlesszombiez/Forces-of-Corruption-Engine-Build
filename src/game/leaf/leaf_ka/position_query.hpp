#pragma once
#include <cstdint>

namespace leaf {
// Preserve all ID bits while reusing the cached-triple/current-position query.
bool Find_Triple_By_Id_KA_Entry(void* map, std::uint32_t id, std::int32_t index, void* output);
}
