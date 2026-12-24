#include "game/render/resource_registry.hpp"
#include "game/foundation/memory.hpp"
#include "core/hook.hpp"
namespace engine::graphics {
namespace {
Resource_Node* head=nullptr;
// Both recovered base callback slots are the folded constant true function.
// Derived objects replace them with their actual release/restore operations.
std::uint8_t Base_Check(void*) {return 1;}
bool Base_Restore(void*) {return true;}
const Resource_Methods base_methods={leaf::alD3dResource_Delete_LP,Base_Check,Base_Restore};
}
Resource_Node** Resource_Head_Storage() noexcept {return &head;}
void Unlink_Resource(void* self) {
    auto* node=static_cast<Resource_Node*>(self);
    node->Methods=&base_methods;
    if(node->Previous)node->Previous->Next=node->Next;
    if(node->Next)node->Next->Previous=node->Previous;
    if(head==node)head=node->Next;
}
REIMPL_REPLACE(0x1401aba70,engine::graphics::Unlink_Resource);
}
namespace leaf {
void* Construct_D3dResource_Linked(void* self) {
    auto* node=static_cast<engine::graphics::Resource_Node*>(self);
    auto& head=*engine::graphics::Resource_Head_Storage();
    node->Methods=&engine::graphics::base_methods;
    node->Next=head;node->Previous=nullptr;
    if(head)head->Previous=node;
    head=node;
    return self;
}
REIMPL_REPLACE(0x1401ab9f0,leaf::Construct_D3dResource_Linked);
void* alD3dResource_Delete_LP(void* self,std::uint64_t flags) {
    engine::graphics::Unlink_Resource(self);
    if(flags&1)foundation::Deallocate_Sized(self,0x18);
    return self;
}
REIMPL_REPLACE(0x1401abc20,leaf::alD3dResource_Delete_LP);
std::uint32_t Check_All_D3d_Resources_MM() {
    std::uint8_t result=1;
    auto* node=*engine::graphics::Resource_Head_Storage();
    while(node) {
        const auto current=node->Methods->Check(node);
        node=node->Next;
        result=static_cast<std::uint8_t>(result&current);
    }
    return result;
}
REIMPL_REPLACE(0x1401abac0,leaf::Check_All_D3d_Resources_MM);
std::uint32_t Restore_D3d_Resources_ML() {
    std::uint8_t result=1;
    for(auto* node=*engine::graphics::Resource_Head_Storage();node;node=node->Next)
        result&=static_cast<std::uint8_t>(node->Methods->Restore(node));
    return result;
}
REIMPL_REPLACE(0x1401abb10,leaf::Restore_D3d_Resources_ML);
}
