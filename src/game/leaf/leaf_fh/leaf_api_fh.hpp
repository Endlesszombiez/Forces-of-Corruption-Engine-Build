#pragma once
#include <cstdint>
namespace leaf_fh {
// 0x1403268c0. Posts the era dword as story event 9; result is unused.
void Send_Era_Story_Message(void* self, std::uint32_t era);
// 0x140326400. Native synchronous/queued story message 14 adapter.
std::uint64_t Send_Credit_Story_Message(void* self, std::uintptr_t player, std::uint32_t credits);
}

namespace leaf_fh {
// 0x140326820/0x140326870: start battle story events; caller ignores result.
void Start_Land_Battle_Story(void* self, void* story);
void Start_Space_Battle_Story(void* self, void* story);
}
