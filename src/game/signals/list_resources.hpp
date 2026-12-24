#pragma once
#include "game/render/scene_object_lists.hpp"
#include "game/render/ref_count.hpp"
namespace engine::signals {
// Type descriptor chain, as read by the typed membership removal path.
using List_Type=graphics::List_Type;
const List_Type* Signal_List_Type_Identity() noexcept;
class Signal_List final:public graphics::Generic_Object_List,public RefCountClass {
public:
    explicit Signal_List(void* generator) noexcept;
    const void* Type_Identity() const noexcept override;
    ~Signal_List() override;
    void* Owner;
};
static_assert(sizeof(Signal_List)==0x60 && offsetof(Signal_List,Owner)==0x58);
void* Construct_Signal_List(void* storage,void* generator) noexcept;
void* Delete_Signal_List(void* list,std::uint32_t flags) noexcept;
void* Delete_Signal_List_Reference(void* reference,std::uint32_t flags) noexcept;
void Detach_Typed_Memberships(std::uintptr_t unused,void* listener);
}
