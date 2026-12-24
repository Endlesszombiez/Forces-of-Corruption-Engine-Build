#pragma once

namespace leaf {
void Dispatch_Story_Reward_ABJ(void* self, void* planet); // 0x140456970
void Dispatch_Chained_Reward_ABJ(void* self, void* planet, void*& pendingVictory);
void Flush_Story_Victory_ABJ(void* pendingVictory);
}
