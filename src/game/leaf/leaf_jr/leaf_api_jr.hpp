#pragma once

// Leaf group jr: entry points that other groups reach through reimpl::call (the orchestrator
// rewrites those callers). Each takes untyped object pointers; leaf_jr.cpp casts them.

#include <cstdint>

namespace leaf {
std::uint64_t Find_Named_Value_By_Crc_JR(void* self, const void* name);  // 0x140328370
void* Copy_Record_64_JR(void* dst, const void* src);                      // 0x14040d880
}  // namespace leaf

namespace leaf {
std::int32_t Movement_Mask_Intersection_JR(void*,std::uint32_t,std::uint32_t);
std::uint32_t Movement_Best_Selected_Mask_JR(void*,void*);
}

namespace leaf {
// 0x14040ade0: copies only each 0x64-byte body at 0x68 stride; returns destination end.
void* Copy_Record_Bodies104_Range_JR(const void* first, const void* last, void* destination);
}
namespace leaf {void* Copy_Line_Segment116_JR(void* dst,const void* src);} // 0x14037e2e0, ascending DWORD transfers
