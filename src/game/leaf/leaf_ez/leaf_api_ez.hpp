#include <cstdint>
#pragma once
namespace leaf {
void Visit_Listed_Objects_Slot22_EZ(void* owner); // 0x14037ca30
}

namespace leaf {
bool Any_Listed_Object_Accepts_Slot8_EZ(void* owner,std::uintptr_t argument);
bool Any_Listed_Object_Accepts_Slot9_EZ(void* owner,std::uintptr_t argument);
}

namespace leaf {
// Original373610; exact raw dword at type+1a10 with signed index/count bounds.
std::uint32_t Projectile_Timeout_Dword_EZ(void* owner,std::int32_t index);
}

namespace leaf { void Visit_Listed_Objects_Slot23_EZ(void*,void*,void*); }
