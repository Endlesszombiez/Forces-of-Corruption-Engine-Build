#include "game/anim/skeleton_pose.hpp"

#include "core/hook.hpp"

namespace {

// Calls a virtual method of a refcounted object by its vtable slot.
void call_virtual_void(void* object, int slot) {
    void** vtable = *static_cast<void***>(object);
    reinterpret_cast<void (*)(void*)>(vtable[slot])(object);
}

}  // namespace

void attach_skeleton_animation(SkeletonAttachment* self, void* animation, float rate) {
    void* previous = self->Animation;
    if (previous != animation) {
        if (previous != nullptr) call_virtual_void(previous, 1);  // Release
        self->Animation = animation;
        if (animation != nullptr) call_virtual_void(animation, 0);  // AddRef
    }
    self->Rate = rate;
}
REIMPL_REPLACE(0x140147330, attach_skeleton_animation);
