#include "game/render/model_link.hpp"
#include "game/render/renderable.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "core/hook.hpp"
namespace leaf_f {
void Set_Owned_Object_Linked(LinkedOwner* self, LinkedObject* object) {
    const bool replacing = self->Object_48 != object;
    const bool relinking = replacing || (object && object->Back_b8 != self);
    if (self->Object_48 != nullptr) {
        if (replacing) engine::graphics::Invalidate_Renderable_Motion(self->Object_48);
        self->Object_48->Back_b8 = nullptr;
    }
    LinkedObject* current = self->Object_48;
    if (current != object) {
        if (current != nullptr) {
            Call_Vslot_Void(current, 1);
        }
        self->Object_48 = object;
        if (object == nullptr) {
            leaf::Refresh_Model_Bounds_PC(self);
            return;
        }
        Call_Vslot_Void(object, 0);
        current = self->Object_48;
    }
    if (current != nullptr) {
        if (relinking) engine::graphics::Invalidate_Renderable_Motion(current);
        current->Back_b8 = self;
    }
    leaf::Refresh_Model_Bounds_PC(self);
}
REIMPL_REPLACE(0x140265d10, Set_Owned_Object_Linked);
}

#include "game/render/model_class.hpp"
#include "game/foundation/memory.hpp"
#include <memory>
namespace engine::graphics {
void* Construct_Model_From_Renderable(void* renderable) {
    const auto destroy=[](void* p){leaf_f::Call_Vslot_Void(p,3);};
    std::unique_ptr<void,decltype(destroy)> clone(renderable,destroy);
    const auto free=[](void* p){foundation::Deallocate(p);};
    std::unique_ptr<void,decltype(free)> memory(foundation::Allocate(0x150),free);
    leaf::ModelClass_Construct_RO(memory.get());
    const auto deleteModel=[](void* p){leaf::Model_Delete_RP(p,1);};
    std::unique_ptr<void,decltype(deleteModel)> model(memory.release(),deleteModel);
    // Link installs Object_48 before callbacks/bounds refresh; the wrapper owns
    // the clone on those exception paths as well as on successful return.
    leaf_f::Set_Owned_Object_Linked(static_cast<leaf_f::LinkedOwner*>(model.get()),static_cast<leaf_f::LinkedObject*>(clone.release()));
    return model.release();
}
}

namespace engine::graphics {
void Set_Model_Renderable(void* model, void* renderable) {
    leaf_f::Set_Owned_Object_Linked(static_cast<leaf_f::LinkedOwner*>(model),
        static_cast<leaf_f::LinkedObject*>(renderable));
}
}
