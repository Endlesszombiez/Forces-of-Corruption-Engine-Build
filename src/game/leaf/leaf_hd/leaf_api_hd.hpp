#pragma once
// Leaf entry points of other groups' recovered routines that group leaf_hd
// calls. Each one is defined at the end of the owning .cpp as a one-line
// forwarder to the original definition.
#include <cstdint>

namespace leaf {

std::uint32_t Sum_Motion_Checksums_HD(void* self); // 0x1402ab650

std::uint32_t Increment_Capped_Counter_80(void* self);  // 0x14028a9e0 (leaf_fd)
void Store_Record_0x48_To_0x5c(void* self, std::int32_t a, std::int32_t b, std::int32_t c, std::uint8_t d, std::int32_t e, std::int32_t f);  // 0x1405244e0 (leaf_s)
void String_DynamicVector_Destroy_Body(void* self);  // 0x140066590 (leaf_m)
std::uint32_t Game_Object_Motion_Checksum(void* object);  // 0x1404ee890 (datapack/dp_f/locomotor_checksum.cpp)

}  // namespace leaf
