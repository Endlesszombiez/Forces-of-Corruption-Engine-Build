#include "game/render/model_class.hpp"
#include "game/leaf/leaf_api.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include <cstdint>
#include "game/render/model_access.hpp"
#include "game/render/ref_count.hpp"
#include "game/leaf/leaf_mt/leaf_api_mt.hpp"
namespace {
template<class F> F Slot(void* p,std::size_t n){return reinterpret_cast<F>((*static_cast<void***>(p))[n]);}
struct Model {std::uint8_t Pad[0x48];union {void* Renderable;void* RenderObject;void* Render_Model;};};
using RenderHolder=Model;
struct Descriptor {void* Unknown00;Descriptor* Base;};
}
namespace leaf {
const float* ModelClass_Get_Transform_LX(void* self) {
    void* renderable = static_cast<Model*>(self)->Renderable;
    if (renderable == nullptr) return engine::graphics::Model_Identity_Transform();
    // alRenderable slot 12, 0x14013f890 in base/alHModel/alEmitter/
    // alRenderableMesh/alRenderablePlane/alScene/alSimpleScene: pointer(this).
    return Slot<const float* (*)(void*)>(renderable, 12)(renderable);
}
REIMPL_REPLACE(0x140264a60, leaf::ModelClass_Get_Transform_LX);
std::uintptr_t ModelClass_Set_Transform_LZ(void* self, void* transform) {
    void* object = static_cast<Model*>(self)->RenderObject;
    if (!object) return 0;
    // alRenderable slot 11 implementations: 14013f7c0, 14012c6a0,
    // 14014acd0, 14019a5d0. First three consume rdx; scene ignores it.
    // All return residual integer/call rax, never an xmm0 result.
    using Fn = std::uintptr_t (*)(void*, void*);
    return Slot<Fn>(object, 11)(object, transform);
}
REIMPL_REPLACE(0x140265fb0, leaf::ModelClass_Set_Transform_LZ);
std::uintptr_t ModelClass_Get_Render_Bounds_LY(void* self, void* bounds) {
    void* model = static_cast<Model*>(self)->Render_Model;
    if (!model) return 0;
    // alRenderable slot 10 writes six floats to RDX. Checked implementations:
    // 0x14012c660, 0x14013b1d0, 0x14013c610, 0x14014aab0, 0x14014c4e0,
    // 0x140163510, 0x140172710, 0x140199e10, 0x14037f5d0, 0x140428880,
    // 0x1407a8e30, 0x1407aa400, 0x1407abb10, 0x1407adea0, 0x1407b1e00,
    // 0x1407dcbc0, 0x1407de490, 0x1407e0f00 (purecall in the base).
    // Preserve residual RAX under indirect rule 5; these are output-buffer methods.
    using Get_Bounds = std::uintptr_t (*)(void*, void*);
    return (*reinterpret_cast<Get_Bounds* const*>(model))[10](model, bounds);
}
REIMPL_REPLACE(0x140264a10, leaf::ModelClass_Get_Render_Bounds_LY);
std::uintptr_t Query_Gated_Renderable_RD(void* self,void* argument) {
    void* renderable=static_cast<RenderHolder*>(self)->Renderable;
    if(!renderable) return 0;
    // signature from call site 0x140265fec: rcx receiver, rdx is untouched
    // incoming argument; rax is a descriptor pointer.
    auto* descriptor=Slot<Descriptor*(*)(void*,void*)>(renderable,4)(renderable,argument);
    while(descriptor) {
        if(descriptor==engine::graphics::Model_Gate_Type<Descriptor>()) {
            // signature from call site 0x140266022: rcx receiver and rdx
            // restored argument, call's rax passes through (rule 5).
            return Slot<std::uintptr_t(*)(void*,void*)>(renderable,18)(renderable,argument);
        }
        descriptor=descriptor->Base;
    }
    return 0;
}
void* Delete_Model_From_Subobject_SD(void* self, std::uint32_t flags) {
    return Model_Delete_RP(static_cast<std::uint8_t*>(self) - 0x10, flags);
}
REIMPL_REPLACE(0x140263cc4, leaf::Delete_Model_From_Subobject_SD);
}
namespace leaf_dn {
struct Dword3 {
    std::uint32_t A;
    std::uint32_t B;
    std::uint32_t C;
};
static_assert(sizeof(Dword3) == 0xc);

struct ModelSourceDn {
    std::uint8_t Pad0[0xc];
    std::uint32_t Dword_c;
    std::uint8_t Pad10[0x1c - 0x10];
    std::uint32_t Dword_1c;
    std::uint8_t Pad20[0x2c - 0x20];
    std::uint32_t Dword_2c;
};
template<class F>F Vtable_Slot(void* p,std::size_t n){return reinterpret_cast<F>((*static_cast<void***>(p))[n]);}
Dword3* ModelClass_Copy_Triple_From_Slot7(void* self, Dword3* out) {
    auto* source = static_cast<ModelSourceDn*>(
        Vtable_Slot<void* (*)(void*, void*)>(self, 0x38 / 8)(self, out));
    out->A = source->Dword_c;
    out->B = source->Dword_1c;
    out->C = source->Dword_2c;
    return out;
}
REIMPL_REPLACE(0x140264a80, ModelClass_Copy_Triple_From_Slot7);
}
namespace engine::graphics {
namespace {
std::uint32_t Add(void* p){return static_cast<RefCountClass*>(p)->RefCountClass::AddRef();}
std::uint32_t Release(void* p){return static_cast<RefCountClass*>(p)->RefCountClass::Release();}
void Destroy(void* p){if(p)Slot<void(*)(void*,std::uint32_t)>(p,2)(p,1); }
void Context(void* p,std::uint64_t v){*reinterpret_cast<std::uint64_t*>(static_cast<char*>(p)+0x50)=v;}
std::uint64_t Context(void* p){return *reinterpret_cast<std::uint64_t*>(static_cast<char*>(p)+0x50);}
}
const float* Model_Identity_Transform() noexcept {static constexpr float matrix[]={1,0,0,0,0,1,0,0,0,0,1,0};return matrix;}
void Install_Model_Class_Tables(void* p) noexcept {
#define ENTRY(fn) reinterpret_cast<void*>(&fn)
 static void* primary[]={ENTRY(Add),ENTRY(Release),ENTRY(leaf::Model_Delete_RP),ENTRY(Destroy),ENTRY(leaf::Model_Clone_RP),ENTRY(leaf::ModelClass_Set_Transform_LZ),ENTRY(leaf::Query_Gated_Renderable_RD),ENTRY(leaf::ModelClass_Get_Transform_LX),ENTRY(leaf_dn::ModelClass_Copy_Triple_From_Slot7),reinterpret_cast<void*>(static_cast<void(*)(void*,std::uint64_t)>(&Context)),reinterpret_cast<void*>(static_cast<std::uint64_t(*)(void*)>(&Context)),ENTRY(leaf::ModelClass_Get_Bounds_MT),ENTRY(leaf::ModelClass_Get_Render_Bounds_LY)};
 static void* secondary[]={ENTRY(leaf::Delete_Model_From_Subobject_SD)};
 *static_cast<void***>(p)=primary;*reinterpret_cast<void***>(static_cast<char*>(p)+0x10)=secondary;
#undef ENTRY
}
}
