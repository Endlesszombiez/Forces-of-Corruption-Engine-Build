#include "game/render/model_hierarchy.hpp"
#include "game/leaf/leaf_cl/leaf_api_cl.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
namespace {
struct NamedBoneControllerCL {
    void** VTable;
    std::uint8_t Unknown08[0x80-8];
    std::string* BoneName;
    std::uint8_t Unknown88[0xa0-0x88];
    std::int32_t BoneIndex;
};
static_assert(offsetof(NamedBoneControllerCL, BoneName)==0x80);
static_assert(offsetof(NamedBoneControllerCL, BoneIndex)==0xa0);
struct BoneTargetCL { std::uint8_t Unknown00[0xc8];void* RenderLink; };
static_assert(offsetof(BoneTargetCL, RenderLink)==0xc8);
struct FocusTypeCL { std::uint8_t Unknown00[0x658];float Scale; };
static_assert(offsetof(FocusTypeCL, Scale)==0x658);
struct FocusObjectCL {
    std::uint8_t Unknown00[0x78];float Position[3];
    std::uint8_t Unknown84[0x298-0x84];FocusTypeCL* Type;void* RenderLink;
};
static_assert(offsetof(FocusObjectCL, Position)==0x78);
static_assert(offsetof(FocusObjectCL, Type)==0x298);
static_assert(offsetof(FocusObjectCL, RenderLink)==0x2a0);
struct FocusModelCL { std::uint8_t Unknown00[0xc4];std::uint32_t Focused; };
static_assert(offsetof(FocusModelCL, Focused)==0xc4);
struct FocusStateCL {
    std::uint8_t Unknown00[0x20];FocusObjectCL* Object;
    float Position[3];float Scale;
    std::uint8_t Unknown38[4];float Fraction;
    std::uint8_t Unknown40[4];std::int32_t Phase;
};
static_assert(offsetof(FocusStateCL, Object)==0x20);
static_assert(offsetof(FocusStateCL, Position)==0x28);
static_assert(offsetof(FocusStateCL, Scale)==0x34);
static_assert(offsetof(FocusStateCL, Fraction)==0x3c);
static_assert(offsetof(FocusStateCL, Phase)==0x44);
}
namespace leaf {
// Original name unknown. The original requires a nonempty bone-name property.
bool Attach_To_Named_Bone_CL(void* controller,void* object) {
    if (!object) return false;
    auto* self=static_cast<NamedBoneControllerCL*>(controller);
    auto* name=self->BoneName;
    void* render_link=static_cast<BoneTargetCL*>(object)->RenderLink;
    const char* text=name && !name->empty()?name->c_str():nullptr;
    // Preserve the original invalid-property failure rather than accepting it.
    if (*text=='\0' || !render_link) return false;
    if (!game::Get_Hierarchy_Model(render_link)) return false;
    void* render=game::Get_Hierarchy_Model(render_link);
    const auto index=static_cast<std::int32_t>(leaf::Find_Owner_String_Index_RW(render,text));
    if (index==-1) return false;
    self->BoneIndex=index;
    reinterpret_cast<void(*)(void*,void*)>(self->VTable[1])(controller,object);
    return true;
}
REIMPL_REPLACE(0x14034d3b0, Attach_To_Named_Bone_CL);

// Original name unknown. Render focus is a 32-bit model field, not a byte flag.
void Set_Focused_Model_CL(void* state,void* object) {
    auto* self=static_cast<FocusStateCL*>(state);
    auto* target=static_cast<FocusObjectCL*>(object);
    if (self->Object) static_cast<FocusModelCL*>(game::Get_Hierarchy_Model(self->Object->RenderLink))->Focused=0;
    self->Object=target;
    static_cast<FocusModelCL*>(game::Get_Hierarchy_Model(target->RenderLink))->Focused=1;
    const float x=target->Position[0],y=target->Position[1],z=target->Position[2];
    auto* current=self->Object;
    self->Position[0]=x;self->Position[1]=y;self->Position[2]=z;
    float scale=0.0f;
    if (current && current->RenderLink && reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(current->RenderLink))) scale=current->Type->Scale*4.92f;
    self->Scale=scale;
    self->Phase=3;
    self->Fraction=1.0f;
}
REIMPL_REPLACE(0x1403c3ae0, Set_Focused_Model_CL);
}
