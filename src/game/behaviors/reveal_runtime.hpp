#pragma once
namespace behaviors {
void Prepare_Reveal_Dispatch();
void Install_Reveal_Dispatch(void* object);
// Constructs into caller-owned 0x70-byte storage, preserving recovered padding.
void* Construct_Reveal_Behavior(void* object);
}
