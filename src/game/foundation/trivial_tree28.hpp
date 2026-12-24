#pragma once

namespace foundation {
// Original066530: ignored tree/allocator arguments retain caller evaluation.
// Erases non-nil 0x28-byte nodes only; payloads and nil sentinel are borrowed.
void Erase_Trivial_Tree28(void* tree, void* allocator, void* node) noexcept;
}
