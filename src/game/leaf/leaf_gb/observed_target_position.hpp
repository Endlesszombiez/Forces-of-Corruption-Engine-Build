#pragma once
#include <cstdint>

namespace leaf {
// Update the cached observed-target position and emit its masked diagnostic.
void Update_Last_Observed_Target_Position_GB(void* self,std::uint32_t fid,void* oid_source);
}
