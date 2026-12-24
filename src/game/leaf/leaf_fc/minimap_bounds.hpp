#pragma once

namespace leaf_fc {
// Copies raw dwords in the existing owner's order. Sources remain borrowed.
void Store_Two_Six_Dword_Blocks_Entry(void* self, const void* a, const void* b); // 0x14026a640
}
