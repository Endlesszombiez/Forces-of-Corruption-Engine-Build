#include "game/leaf/leaf_c/leaf_c.hpp"
#include "core/hook.hpp"

void* leaf_c::Current_Pointer(PointerList* self) {
    if (!self || !self->Begin || self->Begin==self->End || self->Index<0) return nullptr;
    const auto count = (reinterpret_cast<std::uintptr_t>(self->End)-reinterpret_cast<std::uintptr_t>(self->Begin))/sizeof(void*);
    if (static_cast<std::uint32_t>(self->Index)>=count) return nullptr;
    return self->Begin[self->Index];
}
std::int32_t leaf_c::Current_Pointer_Field_4C(PointerList* self) {
    const auto* element = static_cast<const IntAt4cObject*>(Current_Pointer(self));
    return element ? element->Field_4c : -1;
}
namespace leaf {
void* Current_Pointer(void* list) { return leaf_c::Current_Pointer(static_cast<leaf_c::PointerList*>(list)); }
std::int32_t Current_Pointer_Field_4C(void* list) { return leaf_c::Current_Pointer_Field_4C(static_cast<leaf_c::PointerList*>(list)); }
}
REIMPL_REPLACE(0x140294a40, leaf_c::Current_Pointer);
REIMPL_REPLACE(0x140294a70, leaf_c::Current_Pointer_Field_4C);
