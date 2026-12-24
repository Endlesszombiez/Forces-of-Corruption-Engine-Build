#pragma once
// Lifetime helpers for quantized track records (0x88 bytes each).
#include "game/anim/animation_clip.hpp"

// 1401a1a10. Copy-constructs *self from *source over raw storage. The name is
// copied with std::string; bytes 0x20..0x67 are copied verbatim; both bit
// blocks (+0x68, +0x78) are copy-constructed.
QuantizedAnimationRecord* copy_construct_quantized_record(QuantizedAnimationRecord* self,
                                                          const QuantizedAnimationRecord* source);

// 1401a1e90. Copy-constructs records [first, last) into raw storage at
// `destination`. The first argument is unused by the original.
void copy_quantized_record_range(void* unused, const QuantizedAnimationRecord* first,
                                 const QuantizedAnimationRecord* last,
                                 QuantizedAnimationRecord* destination);

// 1401a1460. Destroys records [first, last): both bit blocks are released
// (+0x78, then +0x68; the bit counts are kept), then the name is destroyed and
// reset to an empty std::string.
void destroy_quantized_animation_range(QuantizedAnimationRecord* first,
                                       QuantizedAnimationRecord* last);
