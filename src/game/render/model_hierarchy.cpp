#include "game/render/model_access.hpp"
#include "model_hierarchy.hpp"
#include "core/hook.hpp"
namespace game {
// Original name unknown. Slot4 of alHModel (RTTI table818d90) returns the
// custom descriptor a12370; subclasses reach it through descriptor.Parent.
void* Get_Hierarchy_Model(void* self) {
    auto* model=static_cast<ModelHierarchyOwner*>(self)->Model;
    if(model) {
        auto* type=model->VTable->Get_Type(model);
        const auto* hierarchyType=engine::graphics::Hierarchy_Type<RenderTypeDescriptor>();
        while(type) {
            if(type==hierarchyType) return model;
            type=type->Parent;
        }
    }
    return nullptr;
}
REIMPL_REPLACE(0x1402648b0,Get_Hierarchy_Model);
}
