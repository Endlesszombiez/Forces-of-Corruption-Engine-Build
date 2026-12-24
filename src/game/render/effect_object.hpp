#pragma once
#include <unknwn.h>
#include "game/render/ref_count.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/render/resource_registry.hpp"
#include "game/render/effect_records.hpp"
#include "game/render/effect_parameters.hpp"
namespace engine::graphics {
// Recovered two-word identity records, with an opaque zero word and parent.
struct Effect_Runtime_Type { std::uintptr_t Opaque; const Effect_Runtime_Type* Base; };
const Effect_Runtime_Type* Effect_Type() noexcept;
const Effect_Runtime_Type* Shader_Instance_Type() noexcept;
extern const Resource_Methods Effect_Resource_Methods;
void* Delete_Effect_Object(void* owner,std::uint64_t flags);
void* Delete_Effect_Membership(void* member,std::uint32_t flags);
void* Delete_Effect_Resource(void* resource,std::uint64_t flags);
}
// Complete recovered24-method primary interface, membership base at10 and
// three-method resource subobject at30. Quality remains at the legacy boundary.
class alD3dEffect : public RefCountClass, public MultiLinkedListMember {
public:
    static void* operator new(std::size_t bytes);
    static void operator delete(void* block) noexcept;
    alD3dEffect();
    ~alD3dEffect() override;
    virtual const engine::graphics::Effect_Runtime_Type* Runtime_Type() const noexcept;
    virtual std::uintptr_t Reserved_Result() const noexcept;
    virtual const char* Name_Text() const noexcept;
    virtual bool Uses_CPU_Skinning() const noexcept;
    virtual std::uint32_t Begin(void* a,void* b);
    virtual std::int32_t Begin_Pass(std::uint32_t pass);
    virtual std::int32_t End_Pass();
    virtual std::uintptr_t End();
    virtual void Set_Context(void* context) noexcept;
    virtual std::uint32_t Generation() const noexcept;
    virtual std::int32_t Parameter_Count() const noexcept;
    virtual std::int32_t Instance_Index() const noexcept;
    virtual const char* Parameter_Name(std::int32_t index) const noexcept;
    virtual std::int32_t Find_Parameter(const char* name);
    // These six original methods are actual RET instructions, not substitutes
    // for missing functionality. Concrete effect instances override them.
    virtual void Set_Parameter();
    virtual void Set_Texture_Parameter();
    virtual void Set_Vector_Parameter();
    virtual void Set_Matrix_Parameter();
    virtual void Apply_Parameters();
    virtual void Restore_Parameters();
    std::uint32_t Phase; //20
    std::uint32_t Processing; //24
    void* Context; //28
    engine::graphics::Resource_Node Resource; //30
    game_stl::String Name; //48
    IUnknown* Effect; //68
    void* Technique; //70
    std::byte Technique_Description[0x10]; //78
    std::int32_t Software_Processing,CPU_Skinning,Lod,Index; //88
    std::uint32_t Passes,Visible_Passes; //98
    std::int32_t Cleanup_Pass; //a0
    std::uint32_t State; //a4
    void* Cache; //a8
    std::uint8_t Saved_Fog; //b0
    std::byte ReservedB1[7];
    void* BindingB8;
    std::byte Semantics[0x78]; //c0
    game_stl::Vector<void*> Bindings; //138
    engine::graphics::Effect_Texture_Vector Textures; //150
    std::int64_t Invalid; //168
    engine::graphics::Effect_Parameter_Vector Parameters; //170
    game_stl::String Filename; //188
    void* File_Context; //1a8
    std::uint32_t File_Generation; //1b0
    std::byte Reserved1B4[4];
    void* Source; //1b8
    game_stl::Vector<void*> Cached; //1c0
    std::uint64_t Tail[2]; //1d8
};
static_assert(sizeof(alD3dEffect)==0x1e8);
static_assert(offsetof(alD3dEffect,Phase)==0x20);
static_assert(offsetof(alD3dEffect,Resource)==0x30);
static_assert(offsetof(alD3dEffect,Name)==0x48);
static_assert(offsetof(alD3dEffect,Effect)==0x68);
static_assert(offsetof(alD3dEffect,Software_Processing)==0x88);
static_assert(offsetof(alD3dEffect,Passes)==0x98);
static_assert(offsetof(alD3dEffect,Saved_Fog)==0xb0);
static_assert(offsetof(alD3dEffect,Bindings)==0x138);
static_assert(offsetof(alD3dEffect,Textures)==0x150);
static_assert(offsetof(alD3dEffect,Parameters)==0x170);
static_assert(offsetof(alD3dEffect,Filename)==0x188);
static_assert(offsetof(alD3dEffect,File_Generation)==0x1b0);
static_assert(offsetof(alD3dEffect,Source)==0x1b8);
static_assert(offsetof(alD3dEffect,Tail)==0x1d8);
