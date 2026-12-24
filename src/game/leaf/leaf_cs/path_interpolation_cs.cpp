#include "game/leaf/leaf_cs/leaf_api_cs.hpp"
#include "core/hook.hpp"
#include <bit>
#include <cstddef>
#include <xmmintrin.h>
namespace {
struct PathPointCS { float Position[3];std::uint8_t Padc[0x34-0xc]; };
struct PathPointsCS { PathPointCS* Begin;PathPointCS* End;PathPointCS* Capacity; };
static_assert(sizeof(PathPointCS)==0x34);
static_assert(offsetof(PathPointsCS,End)==8);
// Preserve native SSE operand order when both arithmetic operands are NaNs.
__declspec(noinline) float SubCS(float a,float b) {return _mm_cvtss_f32(_mm_sub_ss(_mm_set_ss(a),_mm_set_ss(b)));}
__declspec(noinline) float MulCS(float a,float b) {return _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(a),_mm_set_ss(b)));}
__declspec(noinline) float AddCS(float a,float b) {return _mm_cvtss_f32(_mm_add_ss(_mm_set_ss(a),_mm_set_ss(b)));}
}
namespace leaf {
float* Interpolate_Path_Position_CS(void* object,float* output,std::uint32_t index,float amount) {
    auto* self=static_cast<PathPointsCS*>(object);
    auto* begin=self->Begin;
    const auto bytes=reinterpret_cast<std::uintptr_t>(self->End)-reinterpret_cast<std::uintptr_t>(begin);
    const auto count=std::bit_cast<std::int64_t>(bytes)/0x34;
    if (count==0) {output[0]=0.0f;output[1]=0.0f;output[2]=0.0f;return output;}
    if (static_cast<std::uint64_t>(index)>=static_cast<std::uint64_t>(count)-1u) {
        auto* last=begin+count-1;
        output[0]=last->Position[0];output[1]=last->Position[1];output[2]=last->Position[2];
        return output;
    }
    auto* current=begin+index;
    auto* next=begin+static_cast<std::uint32_t>(index+1u);
    const float dz=SubCS(next->Position[2],current->Position[2]);
    const float dy=SubCS(next->Position[1],current->Position[1]);
    const float dx=SubCS(next->Position[0],current->Position[0]);
    const float z=AddCS(MulCS(dz,amount),current->Position[2]);
    const float y=AddCS(MulCS(dy,amount),current->Position[1]);
    const float x=AddCS(MulCS(dx,amount),current->Position[0]);
    output[2]=z;output[1]=y;output[0]=x;
    return output;
}
REIMPL_REPLACE(0x14054fd70,Interpolate_Path_Position_CS);
}
