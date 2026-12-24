#pragma once
namespace foundation {
// Destroy only the bucket storage, nonowning 32-byte nodes and sentinel.
// Other header/context fields retain the recovered destructor state.
void Destroy_Trivial_Hash_Map32(void*);
}
