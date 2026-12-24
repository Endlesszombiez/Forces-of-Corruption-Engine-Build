#include "leaf_api_ct.hpp"
#include "core/hook.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include <xmmintrin.h>
namespace {
struct RibbonPointCT {float X,Y;std::uint8_t Gap8[0x24];};
static_assert(sizeof(RibbonPointCT)==0x2c);
struct RibbonDirectionOwnerCT {std::uint8_t Gap0[0x98];RibbonPointCT* Points;void* End;void* Capacity;std::uint32_t* EncodedDirections;};
static_assert(offsetof(RibbonDirectionOwnerCT,Points)==0x98 && offsetof(RibbonDirectionOwnerCT,EncodedDirections)==0xb0);
__declspec(noinline) float MulRD(float a,float b) {return _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(a),_mm_set_ss(b)));}
__declspec(noinline) float AddRD(float a,float b) {return _mm_cvtss_f32(_mm_add_ss(_mm_set_ss(a),_mm_set_ss(b)));}
__declspec(noinline) float SubRD(float a,float b) {return _mm_cvtss_f32(_mm_sub_ss(_mm_set_ss(a),_mm_set_ss(b)));}
}
namespace leaf {
// Original name unknown. Native two-step fast inverse square root and bytepack.
void Encode_Ribbon_Segment_Direction_CT(void* self,std::int32_t index) {
    auto* owner=static_cast<RibbonDirectionOwnerCT*>(self);const auto i=std::int64_t(index);auto* points=owner->Points;
    float dy=SubRD(points[i].Y,points[i+1].Y),dx=SubRD(points[i+1].X,points[i].X);
    const float magnitude=AddRD(MulRD(dx,dx),MulRD(dy,dy));
    if(magnitude>0.0f) {
        // 1.5@1408007d0,0.5@1408007c0. SAR applies to float bits.
        const auto bits=std::bit_cast<std::int32_t>(magnitude);
        float inverse=std::bit_cast<float>(0x5f375a86U-std::uint32_t(bits>>1));
        const float half=MulRD(magnitude,0.5f);
        inverse=MulRD(SubRD(1.5f,MulRD(MulRD(half,inverse),inverse)),inverse);
        inverse=MulRD(SubRD(1.5f,MulRD(MulRD(inverse,half),inverse)),inverse);
        dy=MulRD(dy,inverse);dx=MulRD(dx,inverse);
    }
    // CVTTSS2SI64 supplies native sentinel for NaN/infinite/out-of-range.
    const auto y=std::uint32_t(_mm_cvttss_si64(_mm_set_ss(MulRD(AddRD(dy,1.0f),127.5f))))&0xffU;
    const auto x=std::uint32_t(_mm_cvttss_si64(_mm_set_ss(MulRD(AddRD(dx,1.0f),127.5f))))&0xffU;
    owner->EncodedDirections[i]=((y<<8)|x)<<8|0x7f;
}
REIMPL_REPLACE(0x14015caa0,Encode_Ribbon_Segment_Direction_CT);
}
