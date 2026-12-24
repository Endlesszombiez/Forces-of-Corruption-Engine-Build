#pragma once
// RefCountClass: the reference-counted base of the render classes (alD3d*,
// alTexture, ...) and of many game classes. Vtable 0x1407ff8b8, 0x10 bytes:
// the vptr at +0 and the count at +8. Slot order is taken from the vtable:
// AddRef, Release, the scalar deleting destructor, Destroy.
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"

class RefCountClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1407ff8b8;

    RefCountClass() noexcept : RefCount(0) {}

    // Declaration order is vtable order.
    // Slot 0: increments the count and returns the new value.
    virtual std::uint32_t AddRef();
    // Slot 1: decrements the count. At zero it calls Destroy and returns 0.
    virtual std::uint32_t Release();
    // Slot 2: native scalar deleting destructor.
    virtual ~RefCountClass();
    // Slot 3: deletes the object through its deleting destructor (flag 1).
    virtual void Destroy();

    std::uint32_t RefCount;   // +0x08
};

namespace engine::graphics {
// Retain an owned reference when a throwing Destroy leaves its decrement in
// place. Some native resources restore themselves; do not increment twice.
inline std::uint32_t Release_Owned_Render_Reference(RefCountClass* resource) {
    const auto before=resource->RefCount;
    try {return resource->Release();}
    catch(...) {if(before && resource->RefCount==before-1)resource->AddRef();throw;}
}
}
static_assert(sizeof(RefCountClass) == 0x10);
static_assert(offsetof(RefCountClass, RefCount) == 0x08);
