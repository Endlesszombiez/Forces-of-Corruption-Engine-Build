#include "core/hook.hpp"
#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_api.hpp"
namespace leaf_c {
void* Vector_Element_Or_Null(DynamicVectorOwner* self, std::int32_t index) {
    DynamicVectorClass<void*>* list = self->List;
    if (list == nullptr || index < 0 || index >= list->Count()) {
        return nullptr;
    }
    return (*list)[index];
}
}
void* leaf::Vector_Element_Or_Null(void* owner, std::int32_t index) {
    return leaf_c::Vector_Element_Or_Null(static_cast<leaf_c::DynamicVectorOwner*>(owner), index);
}
REIMPL_REPLACE(0x140396cb0,leaf_c::Vector_Element_Or_Null);
