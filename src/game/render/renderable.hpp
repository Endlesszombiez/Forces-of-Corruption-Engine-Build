#pragma once
#include "game/render/ref_count.hpp"
#include "game/render/motion_samples.hpp"
#include "game/render/mesh_lifetime.hpp"
#include "game/render/multi_linked_list_member.hpp"
namespace engine::graphics {
struct Renderable_Type {std::uintptr_t Opaque;const Renderable_Type* Parent;};
const Renderable_Type* Base_Renderable_Type() noexcept;
const Renderable_Type* Scene_Renderable_Type() noexcept;
class Renderable;
Renderable* Find_Renderable_Scene(Renderable*) noexcept;
// Refresh can update this object through its parent callback; read flags afterwards.
bool Refresh_Renderable_Parent_Flag(void*);
template<class T=void> T* Find_Renderable_Scene_As(void* object) noexcept {
    return reinterpret_cast<T*>(Find_Renderable_Scene(static_cast<Renderable*>(object)));
}
const Renderable_Type* Particle_Runtime_Type() noexcept;
void* Emitter_Type_Identity() noexcept;
void* Particle_Group_Type_Identity() noexcept;
template<class T=Renderable_Type> const T* Emitter_Type() noexcept {return static_cast<const T*>(Emitter_Type_Identity());}
template<class T=Renderable_Type> const T* Particle_Group_Type() noexcept {return static_cast<const T*>(Particle_Group_Type_Identity());}
struct Renderable_Bounds {float Center[3],Extent[3];};
class Cull_Interface {
public:
    virtual ~Cull_Interface()=default;
    virtual Renderable_Bounds* Cull_Bounds()=0;
    void* Cull_Link;
};
class Renderable : public RefCountClass, public MultiLinkedListMember, public Cull_Interface {
public:
    Renderable();
    ~Renderable() override {
        mesh_lifetime::End_Object(this,true);
        motion::Invalidate(Transform);
    }
    void Set_Attachment_Parent(Renderable* parent) noexcept {
        // Reattaching to a different bone can keep the same parent pointer.
        motion::Invalidate(Transform);
        Parent=parent;
    }
    virtual const Renderable_Type* Runtime_Type() const noexcept;
    virtual void* Clone()=0;
    virtual const char* Name() const noexcept=0;
    // These five inherited entries are RET-only14001fa90 in the recovered table.
    virtual void Update(float) {} virtual void Queue(void*) {} virtual void Reserved_9(void*) {}
    virtual float Local_Bounds(float* output)=0;
    virtual std::uintptr_t Set_Transform(const float* input);
    virtual void* Get_Transform();
    virtual void Attach_Scene(void*) {} virtual void Detach_Scene(void*) {}
    virtual void Update_Parent();
    virtual std::uint32_t Intersect(void*) {return 0;} // original13b7d0
    virtual void Set_Render_Flag(std::uint8_t enabled);
    Renderable_Bounds* Cull_Bounds() override;
    std::uint8_t Flags[3],Padding33;
    std::uint32_t State;
    float Transform[12],Relative[12];
    Renderable_Bounds World_Bounds;
    Renderable* Parent;
    void* Owner;
    std::uint32_t Enabled;
    std::int32_t Index;
};
static_assert(sizeof(Cull_Interface)==0x10);
static_assert(sizeof(Renderable)==0xc8);
static_assert(offsetof(Renderable,Flags)==0x30);
static_assert(offsetof(Renderable,Transform)==0x38);
static_assert(offsetof(Renderable,Relative)==0x68);
static_assert(offsetof(Renderable,World_Bounds)==0x98);
static_assert(offsetof(Renderable,Parent)==0xb0);
// Legacy attachment and model links expose only partial renderable layouts.
inline void Invalidate_Renderable_Motion(const void* object) noexcept {
    if(object)motion::Invalidate(static_cast<const std::byte*>(object)+offsetof(Renderable,Transform));
}
void Initialize_Renderable_Fields(Renderable* object,bool preserve_flags);
void** Base_Renderable_Table();
void** Base_Renderable_Member_Table();
void** Base_Renderable_Cull_Table();
}
