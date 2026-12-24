#include "render_references.hpp"
#include "texture.hpp"
#include "ref_count.hpp"
#include "core/hook.hpp"
#include <cstdlib>
namespace engine::graphics {
namespace {
using Slot=Render_Reference;
constexpr unsigned Index(Slot slot) noexcept {return static_cast<unsigned>(slot);}
struct Owner {
    RefCountClass* Values[5]{};
    bool Exit_Registered[5]{};
    ~Owner() {
        // Reverse order of the original five startup registrations. Explicit
        // callbacks clear their slots first,so this also covers native callers
        // that use the service without running the legacy startup table.
        for(auto slot:{Slot::Sky_Cube,Slot::Refraction,Slot::Reflection,Slot::Fog_Of_War,Slot::Cloud}) {
            auto& object=Values[Index(slot)];if(object)object->Release();object=nullptr;
        }
    }
};
Owner& Storage() noexcept {static Owner owner;return owner;}
template<Slot S> void Exit() {Release_Render_Reference_On_Exit(S);}
template<Slot S> int Initialize() noexcept {return Initialize_Render_Reference_On_Exit(S);}
}
void* Render_Reference_Value(Render_Reference slot) noexcept {return Storage().Values[Index(slot)];}
std::uintptr_t Assign_Render_Reference(Render_Reference slot,void* object) {
    auto& current=Storage().Values[Index(slot)];auto* next=static_cast<RefCountClass*>(object);
    if(current==next) return 0;
    std::uintptr_t result=0;if(current)result=current->Release();
    current=next;if(next)result=next->AddRef();return result;
}
void Clear_Render_References() {
    // Original clear order;each callback still observes its old slot until the
    // Release returns. Preserve this order even when several slots share an object.
    for(auto slot:{Slot::Cloud,Slot::Fog_Of_War,Slot::Sky_Cube,Slot::Reflection,Slot::Refraction}) {
        auto& object=Storage().Values[Index(slot)];if(object)object->Release();object=nullptr;
    }
}
void Release_Render_Reference_On_Exit(Render_Reference slot) {
    auto& object=Storage().Values[Index(slot)];if(object)object->Release();
    // Original exit helpers left a dangling pointer. Owned engine cleanup clears
    // it so explicit callbacks and the storage destructor cannot release twice.
    object=nullptr;
}
int Initialize_Render_Reference_On_Exit(Render_Reference slot) noexcept {
    auto& owner=Storage();if(owner.Exit_Registered[Index(slot)])return 0;
    void(*callback)()=nullptr;
    switch(slot) {
    case Slot::Cloud:callback=Exit<Slot::Cloud>;break;
    case Slot::Fog_Of_War:callback=Exit<Slot::Fog_Of_War>;break;
    case Slot::Sky_Cube:callback=Exit<Slot::Sky_Cube>;break;
    case Slot::Reflection:callback=Exit<Slot::Reflection>;break;
    case Slot::Refraction:callback=Exit<Slot::Refraction>;break;
    }
    const auto result=std::atexit(callback);if(result==0)owner.Exit_Registered[Index(slot)]=true;return result;
}
std::uintptr_t Set_Cloud_Texture(void* object) {return Assign_Render_Reference(Slot::Cloud,object);}
std::uintptr_t Set_Fog_Of_War_Texture(void* object) {return Assign_Render_Reference(Slot::Fog_Of_War,object);}
std::uintptr_t Set_Sky_Cube_Texture(void* object) {return Assign_Render_Reference(Slot::Sky_Cube,object);}
std::uintptr_t Set_Reflection_Texture(void* object) {return Assign_Render_Reference(Slot::Reflection,object);}
std::uintptr_t Set_Refraction_Texture(void* object) {return Assign_Render_Reference(Slot::Refraction,object);}
std::uintptr_t Set_Sky_Cube_If_Compatible(void* object) {
    void* accepted=nullptr;
    if(object)for(auto* type=static_cast<alD3dTexture*>(object)->Runtime_Type();type;type=type->Base) {
        if(type==Texture_Cube_Type()) {accepted=object;break;}
    }
    return Set_Sky_Cube_Texture(accepted);
}
void* Cloud_Texture() noexcept {return Render_Reference_Value(Slot::Cloud);}
void* Fog_Of_War_Texture() noexcept {return Render_Reference_Value(Slot::Fog_Of_War);}
void* Sky_Cube_Texture() noexcept {return Render_Reference_Value(Slot::Sky_Cube);}
void* Reflection_Texture() noexcept {return Render_Reference_Value(Slot::Reflection);}
void* Refraction_Texture() noexcept {return Render_Reference_Value(Slot::Refraction);}
REIMPL_REPLACE(0x140195a70,engine::graphics::Clear_Render_References);
REIMPL_REPLACE(0x140195b10,engine::graphics::Clear_Render_References);
REIMPL_REPLACE(0x140196c10,engine::graphics::Set_Cloud_Texture);
REIMPL_REPLACE(0x140196d50,engine::graphics::Set_Fog_Of_War_Texture);
REIMPL_REPLACE(0x140196e90,engine::graphics::Set_Sky_Cube_Texture);
REIMPL_REPLACE(0x140196ef0,engine::graphics::Set_Reflection_Texture);
REIMPL_REPLACE(0x140196f40,engine::graphics::Set_Refraction_Texture);
REIMPL_REPLACE(0x140196c60,engine::graphics::Cloud_Texture);
REIMPL_REPLACE(0x140196da0,engine::graphics::Fog_Of_War_Texture);
REIMPL_REPLACE(0x140196ee0,engine::graphics::Sky_Cube_Texture);
REIMPL_REPLACE(0x140196f90,engine::graphics::Reflection_Texture);
REIMPL_REPLACE(0x140196fa0,engine::graphics::Refraction_Texture);
REIMPL_REPLACE(0x14013d9c0,engine::graphics::Set_Reflection_Texture);
REIMPL_REPLACE(0x14013d9d0,engine::graphics::Set_Refraction_Texture);
REIMPL_REPLACE(0x14013da60,engine::graphics::Set_Fog_Of_War_Texture);
REIMPL_REPLACE(0x14013da00,engine::graphics::Set_Sky_Cube_If_Compatible);
REIMPL_REPLACE(0x1407ebca0,(Exit<Slot::Cloud>));
REIMPL_REPLACE(0x1407ebcc0,(Exit<Slot::Fog_Of_War>));
REIMPL_REPLACE(0x1407ebce0,(Exit<Slot::Reflection>));
REIMPL_REPLACE(0x1407ebd00,(Exit<Slot::Refraction>));
REIMPL_REPLACE(0x1407ebd20,(Exit<Slot::Sky_Cube>));
REIMPL_REPLACE(0x140013c10,(Initialize<Slot::Cloud>));
REIMPL_REPLACE(0x140013c20,(Initialize<Slot::Fog_Of_War>));
REIMPL_REPLACE(0x140013c30,(Initialize<Slot::Reflection>));
REIMPL_REPLACE(0x140013c40,(Initialize<Slot::Refraction>));
REIMPL_REPLACE(0x140013c50,(Initialize<Slot::Sky_Cube>));
}
