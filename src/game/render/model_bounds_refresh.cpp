#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/render/model_class.hpp"
#include "game/leaf/leaf_api.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include <cstdint>
#include "game/render/model_hierarchy.hpp"
#include "game/render/model_access.hpp"
#include "game/foundation/string_case.hpp"
#include <vector>
namespace {
template<class F> F Slot(void* p,std::size_t n){return reinterpret_cast<F>((*static_cast<void***>(p))[n]);}
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
struct Matrix { float Values[12]; };
static_assert(sizeof(Matrix)==0x30);
struct Bounds { float Center[3], Extent[3]; };
FIELD(Bounds,Center,0); FIELD(Bounds,Extent,0xc); static_assert(sizeof(Bounds)==0x18);
struct ModelOwner {
    std::uint8_t Pad0[0x48]; game::RenderTypeObject* Model;
    std::uint8_t Pad50[0x34]; std::int32_t State;
    std::uint8_t Pad88[4]; std::uint8_t HasBounds;
    std::uint8_t Pad8d[3]; Bounds Box; std::int32_t Shield, Surface;
};
FIELD(ModelOwner,Model,0x48); FIELD(ModelOwner,State,0x84);
FIELD(ModelOwner,HasBounds,0x8c); FIELD(ModelOwner,Box,0x90);
FIELD(ModelOwner,Shield,0xa8); FIELD(ModelOwner,Surface,0xac);
struct ResourceNameInterface {
    virtual void Slot00() = 0; virtual void Slot01() = 0;
    virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0;
    virtual const char* Get_Name() = 0;
};
struct ResourcePair { void* Instance; ResourceNameInterface* Resource; };
struct ResourceOwner { std::uint8_t Unknown00[0xf0]; std::vector<ResourcePair> Resources; };
static_assert(sizeof(ResourcePair) == 0x10);
static_assert(offsetof(ResourcePair, Resource) == 8);
static_assert(offsetof(ResourceOwner, Resources) == 0xf0);
#undef FIELD
}
namespace leaf {
std::uint32_t Find_Resource_Name_Index_BS(void* object, const char* name) {
    auto* self = static_cast<ResourceOwner*>(object);
    if (name != nullptr) {
        for (std::uint32_t index = 0; index < self->Resources.size(); ++index) {
            const char* candidate = self->Resources[index].Resource->Get_Name();
            if (foundation::Compare_Case_Insensitive(candidate, name) == 0) return index;
        }
    }
    return 0xffffffffu;
}
REIMPL_REPLACE(0x14012d520, Find_Resource_Name_Index_BS);

std::uintptr_t Refresh_Model_Bounds_PC(void* self) {
    auto* o=static_cast<ModelOwner*>(self);
    o->HasBounds=0; o->Box.Extent[1]=2.0f; o->Box.Extent[2]=2.0f; o->Box.Extent[0]=2.0f;
    o->Box.Center[0]=0; o->Box.Center[1]=0; o->Box.Center[2]=0; o->State=0;
    o->Box.Extent[0]*=0.5f; o->Box.Extent[2]*=0.5f; o->Box.Extent[1]*=0.5f;
    auto* model=o->Model; o->Shield=-1; o->Surface=-1;
    if (!model) return 0;
    auto* descriptor=model->VTable->Get_Type(model); // alRenderable slot 4, alHModel 14012ef90.
    while (descriptor && descriptor!=engine::graphics::Hierarchy_Type<game::RenderTypeDescriptor>()) descriptor=descriptor->Parent;
    if (!descriptor) return 0;
    o->Shield=static_cast<std::int32_t>(Find_Resource_Name_Index_BS(model,"SHIELD"));
    o->Surface=static_cast<std::int32_t>(Find_Resource_Name_Index_BS(model,"SURFACEFX"));
    const auto index=static_cast<std::int32_t>(Find_Resource_Name_Index_BS(model,"COLLISIONBOX"));
    if (index==-1) return UINT32_MAX;
    void* collision=Pair16_Value_At(model,index);
    // alRenderable slot 12, common 14013f890: matrix pointer, RCX only.
    const Matrix saved=*Slot<const Matrix* (*)(void*)>(model,12)(model);
    Matrix identity{{1,0,0,0,0,1,0,0,0,0,1,0}};
    // alRenderable slot 11: (self,matrix*). alHModel 14012c6a0 ->
    // 14013f7c0, all others use 14013f7c0 except alLightSource 14014acd0.
    // Rule 5: the final call passes the setter's residual RAX through unchanged.
    using SetTransform=std::uintptr_t (*)(void*,const Matrix*);
    Slot<SetTransform>(model,11)(model,&identity);
    o->HasBounds=1;
    Update_Renderable_Bounds_OW(collision,&o->Box);
    return Slot<SetTransform>(model,11)(model,&saved);
}
REIMPL_REPLACE(0x1402660f0,leaf::Refresh_Model_Bounds_PC);
}
