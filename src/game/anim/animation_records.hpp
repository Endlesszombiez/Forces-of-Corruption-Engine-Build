#pragma once
// Raw record vector lifetime. RawRecordVector is declared in animation_clip.hpp.
#include "game/anim/animation_clip.hpp"

// 14019f2f0. Destroys the records and releases the block. An operator new[]
// block is destroyed in reverse order and freed with its count cookie; a
// HeapAlloc block is freed without destroying its records (as in the original).
// Count and Data are cleared afterwards, Flags keeps only the HeapAlloc bit.
void clear_raw_animation_records(RawRecordVector* self);
