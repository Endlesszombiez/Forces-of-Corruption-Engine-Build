#include "game/anim/quantized_record.hpp"

#include <cstring>
#include <new>
#include <string>

#include "core/hook.hpp"
#include "game/anim/animation_bits.hpp"

QuantizedAnimationRecord* copy_construct_quantized_record(QuantizedAnimationRecord* self,
                                                          const QuantizedAnimationRecord* source) {
    ::new (static_cast<void*>(&self->Name)) std::string(source->Name);
    // Fields from +0x20 through +0x67 are plain data; the original copies them
    // as individual words, which is the same bytes as one block copy.
    std::memcpy(reinterpret_cast<char*>(self) + 0x20,
                reinterpret_cast<const char*>(source) + 0x20, 0x68 - 0x20);
    copy_construct_animation_bits(&self->Aux68, &source->Aux68);
    copy_construct_animation_bits(&self->Aux78, &source->Aux78);
    return self;
}
REIMPL_REPLACE(0x1401a1a10, copy_construct_quantized_record);

void copy_quantized_record_range(void*, const QuantizedAnimationRecord* first,
                                 const QuantizedAnimationRecord* last,
                                 QuantizedAnimationRecord* destination) {
    for (; first != last; ++first, ++destination) copy_construct_quantized_record(destination, first);
}
REIMPL_REPLACE(0x1401a1e90, copy_quantized_record_range);

void destroy_quantized_animation_range(QuantizedAnimationRecord* first,
                                       QuantizedAnimationRecord* last) {
    for (; first != last; ++first) {
        clear_animation_auxiliary_storage(&first->Aux78);
        clear_animation_auxiliary_storage(&first->Aux68);
        first->Name.~basic_string();
        ::new (static_cast<void*>(&first->Name)) std::string();
    }
}
REIMPL_REPLACE(0x1401a1460, destroy_quantized_animation_range);
