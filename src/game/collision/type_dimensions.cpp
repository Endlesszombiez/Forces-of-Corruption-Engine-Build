#include "core/hook.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/leaf/leaf_yx/leaf_api_yx.hpp"
#include "game/leaf/leaf_ch/leaf_api_ch.hpp"
#include "game/leaf/leaf_yp/leaf_api_yp.hpp"
#include <cstddef>
#include <cstdint>
#include <cmath>
namespace {
struct Type_YX { std::uint8_t Unknown[0x658]; float Scale; std::uint8_t Unknown65c[0xfd8]; float Height; std::uint8_t Unknown1638[0x84]; float Width; float Length; };
static_assert(offsetof(Type_YX,Scale)==0x658);
static_assert(offsetof(Type_YX,Height)==0x1634);
static_assert(offsetof(Type_YX,Width)==0x16bc);
static_assert(offsetof(Type_YX,Length)==0x16c0);
struct Bounds_YX { float Center[3]; float Extents[3]; };
static_assert(sizeof(Bounds_YX)==0x18);
// Signature from call sites 0x140371c5f and 0x140372e57: rcx receiver,
// eax result; other volatile registers have no defined argument values.
std::int32_t Current_Mode_YX() {
 void* mode=*engine::modes::Manager_Field<void*,0x38>();
 if(!mode) return *engine::modes::Manager_Field<std::int32_t,0x1c>();
 return (*static_cast<std::int32_t(***)(void*)>(mode))[28](mode);
}
// Signature from call sites 0x140371c8d / 0x140372e8b: rcx receiver, rdx
// output bounds. The stack reserves 0x20 bytes before saved XMM registers.
void Model_Bounds_YX(void* model, Bounds_YX* bounds) {
 (*static_cast<void(***)(void*,Bounds_YX*)>(model))[11](model,bounds);
}
struct DimensionOwner {
    std::uint8_t Prefix[0x658]; float Scale;
    std::uint8_t Gap65c[0x16bc-0x65c]; float Width,Height;
    std::uint8_t Gap16c4[8]; float AlternateWidth,AlternateHeight;
};
static_assert(offsetof(DimensionOwner,Scale)==0x658);
static_assert(offsetof(DimensionOwner,Width)==0x16bc);
static_assert(offsetof(DimensionOwner,Height)==0x16c0);
static_assert(offsetof(DimensionOwner,AlternateWidth)==0x16cc);
static_assert(offsetof(DimensionOwner,AlternateHeight)==0x16d0);
struct ModelBounds { float Center[3],Extent[3]; std::uint8_t Tail[8]; };
static_assert(sizeof(ModelBounds)==0x20);
float Lookup_Extent(DimensionOwner* owner, float scale, std::size_t axis) {
    void* manager = *engine::modes::Manager_Field<void*,0x38>();
    std::uint32_t id;
    if (manager) {
        using IdFn = std::uint32_t (*)(void*);
        id = reinterpret_cast<IdFn>((*static_cast<void***>(manager))[28])(manager);
    } else {
        id = *engine::modes::Manager_Field<std::uint32_t,0x1c>();
    }
    void* model = static_cast<void*>(leaf::Get_Type_Model_YP(owner, static_cast<std::int32_t>(id), nullptr));
    if (!model) return 0.0f;
    ModelBounds bounds;
    using BoundsFn = void (*)(void*, ModelBounds*);
    reinterpret_cast<BoundsFn>((*static_cast<void***>(model))[11])(model, &bounds);
    // Original converts float to double, calls CRT fabs, then converts back.
    double magnitude = foundation::Absolute(static_cast<double>(bounds.Extent[axis]));
    return static_cast<float>(magnitude) * scale;
}
}
namespace leaf {
void Get_Type_Dimensions_YX(void* self,float* width,float* length) {
 auto* type=static_cast<Type_YX*>(self); const float scale=type->Scale;
 if(type->Width>0.0f && type->Length>0.0f) { *width=scale*type->Width; *length=scale*type->Length; return; }
 auto* model=Get_Type_Model_YP(self,Current_Mode_YX(),nullptr);
 if(!model) { *width=0.0f; *length=0.0f; return; }
 // Reserve the full 0x20 bytes available at rsp+0x20 in the original.
 struct { Bounds_YX Bounds; std::uint8_t Tail[8]; } bounds;
 Model_Bounds_YX(model,&bounds.Bounds);
 *width=type->Width>0.0f ? scale*type->Width : static_cast<float>(std::fabs(static_cast<double>(bounds.Bounds.Extents[0])))*scale;
 *length=type->Length>0.0f ? scale*type->Length : static_cast<float>(std::fabs(static_cast<double>(bounds.Bounds.Extents[1])))*scale;
}
REIMPL_REPLACE(0x140371be0,leaf::Get_Type_Dimensions_YX);
float Get_Type_Height_YX(void* self) {
 auto* type=static_cast<Type_YX*>(self);
 if(type->Height!=0.0f) return type->Height;
 auto* model=Get_Type_Model_YP(self,Current_Mode_YX(),nullptr);
 if(!model) return 0.0f;
 struct { Bounds_YX Bounds; std::uint8_t Tail[8]; } bounds;
 Model_Bounds_YX(model,&bounds.Bounds);
 // XOR with the checked sign mask at 0x140800860 negates fabs' result.
 return -static_cast<float>(std::fabs(static_cast<double>(bounds.Bounds.Extents[1])))*type->Scale;
}
REIMPL_REPLACE(0x140372e20,leaf::Get_Type_Height_YX);
// Original name unknown. The height selection intentionally tests WIDTH.
// Ordered comparisons reproduce COMISS branches for NaNs; width may alias self.
void Alternate_Dimensions_CH(void* self, float* width, float* height) {
    auto* owner = static_cast<DimensionOwner*>(self);
    float baseWidth = 0.0f, baseHeight = 0.0f;
    if (owner->AlternateWidth <= 0.0f || owner->AlternateHeight <= 0.0f)
        leaf::Get_Type_Dimensions_YX(self, &baseWidth, &baseHeight);
    *width = owner->AlternateWidth > 0.0f ? owner->Scale * owner->AlternateWidth : baseWidth;
    *height = owner->AlternateWidth > 0.0f ? owner->AlternateHeight * owner->Scale : baseHeight;
}
REIMPL_REPLACE(0x140371d20, Alternate_Dimensions_CH);
// Original names unknown. Scale is cached before lookup and virtual callbacks.
float Scaled_Width_CH(void* self) {
    auto* owner = static_cast<DimensionOwner*>(self);
    const float scale = owner->Scale;
    if (owner->Width > 0.0f) return scale * owner->Width;
    return Lookup_Extent(owner, scale, 1);
}
REIMPL_REPLACE(0x140371e70, Scaled_Width_CH);
float Alternate_Scaled_Width_CH(void* self) {
    auto* owner = static_cast<DimensionOwner*>(self);
    if (owner->AlternateWidth > 0.0f) return owner->Scale * owner->AlternateWidth;
    const float scale = owner->Scale;
    if (owner->Width > 0.0f) return scale * owner->Width;
    return Lookup_Extent(owner, scale, 1);
}
REIMPL_REPLACE(0x140371f30, Alternate_Scaled_Width_CH);
float Scaled_Height_CH(void* self) {
    auto* owner = static_cast<DimensionOwner*>(self);
    const float scale = owner->Scale;
    if (owner->Height > 0.0f) return scale * owner->Height;
    return Lookup_Extent(owner, scale, 0);
}
REIMPL_REPLACE(0x140372040, Scaled_Height_CH);
}
