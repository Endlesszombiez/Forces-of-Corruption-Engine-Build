#include "game/render/ref_count.hpp"
#include <atomic>

// The base vtable 0x1407ff8b8 is shared by 473 AddRef, 473 Release and 598
// Destroy slots. Every one of those classes records RefCountClass as a base
// in the RTTI, so the base methods are recovered once.

RefCountClass::~RefCountClass() {
    // C++ installs the owned base vtable during destruction.
}
REIMPL_DELETING_DESTRUCTOR(0x14001f7e0, RefCountClass);

std::uint32_t RefCountClass::AddRef() {
    return std::atomic_ref<std::uint32_t>(RefCount).fetch_add(1,std::memory_order_relaxed)+1;
}
REIMPL_METHOD(0x1401f92b0, RefCountClass, AddRef);

std::uint32_t RefCountClass::Release() {
    // The original decrements, then calls vtable slot 3 only when the count is
    // zero. It returns 0 after destruction, else the new count.
    const std::uint32_t count = std::atomic_ref<std::uint32_t>(RefCount).fetch_sub(1,std::memory_order_acq_rel)-1;
    if (count == 0) {
        Destroy();
        return 0;
    }
    return count;
}
REIMPL_METHOD(0x1401f92c0, RefCountClass, Release);

// 14001f9d0: deletes the object through slot 2 with the delete flag set. A
// null pointer is ignored, as in the original.
void RefCountClass::Destroy() {
    if (this != nullptr) delete this;
}
REIMPL_METHOD(0x14001f9d0, RefCountClass, Destroy);
