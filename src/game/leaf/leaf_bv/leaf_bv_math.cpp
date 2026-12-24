#include "game/foundation/math_runtime.hpp"
#include "game/render/cull_tree.hpp"
#include "game/render/camera_geometry.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "core/hook.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include <xmmintrin.h>
namespace leaf {
namespace {
// Original type and method names unknown. These are packed mathematical values.
struct ColorBV { float Channels[4]; };
struct PointBV { float X, Y, Z; };
struct OrientedRectBV { float AxisX[2], AxisY[2], Center[2], Extent[2]; };
struct BoxBV { float Center[3], Extent[3]; };
struct PlaneBV { float Normal[3], Distance; };
struct PlaneSetBV { std::uint8_t Prefix[0x30]; PlaneBV Planes[6]; };
static_assert(sizeof(ColorBV)==0x10);
static_assert(offsetof(OrientedRectBV,Center)==0x10 && offsetof(OrientedRectBV,Extent)==0x18);
static_assert(sizeof(OrientedRectBV)==0x20 && sizeof(BoxBV)==0x18);
static_assert(offsetof(PlaneSetBV,Planes)==0x30 && sizeof(PlaneBV)==0x10);
float Magnitude(float v) { return std::bit_cast<float>(std::bit_cast<std::uint32_t>(v)&0x7fffffffU); }
float Negate(float v) { return std::bit_cast<float>(std::bit_cast<std::uint32_t>(v)^0x80000000U); }
float Clamp_Color(float v) {
    if (v < 0.0f) return 0.0f;
    // MINSS uses its second operand for unordered/equal inputs, preserving NaNs and -0.
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(1.0f),_mm_set_ss(v)));
}
}
void* Scale_And_Clamp_Color_BV(const void* color, void* result, float scale) {
    auto* out=static_cast<ColorBV*>(result);
    const auto* in=static_cast<const ColorBV*>(color);
    for (auto& channel:out->Channels) channel=1.0f;
    for (unsigned i=0;i<4;++i) out->Channels[i]=Clamp_Color(scale*in->Channels[i]);
    return result;
}
REIMPL_REPLACE(0x1401f9860,Scale_And_Clamp_Color_BV);
void* Copy_Oriented_Rect_BV(void* result,const void* source) {
    auto* out=static_cast<OrientedRectBV*>(result);
    const auto* in=static_cast<const OrientedRectBV*>(source);
    out->AxisX[0]=out->AxisX[1]=out->AxisY[0]=out->AxisY[1]=0.0f;
    // The original clears both axes before checking self-copy.
    if (out!=in) { out->AxisX[0]=in->AxisX[0];out->AxisX[1]=in->AxisX[1];out->AxisY[0]=in->AxisY[0];out->AxisY[1]=in->AxisY[1]; }
    out->Center[0]=in->Center[0];out->Center[1]=in->Center[1];
    out->Extent[0]=in->Extent[0];out->Extent[1]=in->Extent[1];
    return result;
}
REIMPL_REPLACE(0x14020cfe0,Copy_Oriented_Rect_BV);
bool Oriented_Rect_Contains_Point_BV(const void* rectangle,const void* point) {
    const auto* rect=static_cast<const OrientedRectBV*>(rectangle);
    const auto* p=static_cast<const PointBV*>(point);
    const float y=p->Y-rect->Center[1],x=p->X-rect->Center[0];
    const float axis_x=static_cast<float>(foundation::Absolute(static_cast<double>(y*rect->AxisX[1]+x*rect->AxisX[0])));
    if (axis_x>rect->Extent[0]) return false;
    const float axis_y=static_cast<float>(foundation::Absolute(static_cast<double>(y*rect->AxisY[1]+x*rect->AxisY[0])));
    return !(axis_y>rect->Extent[1]); // Both JA branches accept unordered values.
}
REIMPL_REPLACE(0x14020da80,Oriented_Rect_Contains_Point_BV);
std::uint32_t Classify_Box_Against_Box_BV(const void* outer,const void* inner) {return engine::graphics::Classify_Cull_Box(outer,inner);}
std::uint32_t Classify_Box_Against_Planes_BV(const void* planes,const void* box,std::uint32_t* mask) {
    return engine::graphics::Classify_Frustum_Box(planes,box,mask);
}


}
