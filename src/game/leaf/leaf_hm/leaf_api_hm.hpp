#pragma once

// Entry points of leaf group hm that other leaf groups call directly.
namespace leaf {

void* Find_Named_Entry(void* self, const void* key);  // 0x1401ce690

}  // namespace leaf
