#include "core/hook.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <xmmintrin.h>
namespace {
struct ViewportCoordinatesCU {
    std::uint8_t Gap00[0x60];float Left,Top,Right,Bottom;
    std::uint8_t Gap70[0x30];float Scale,X0,Y0,X1,Y1;
    std::uint8_t GapB4[0x3c];float Corners[8];
    std::uint8_t Gap110[0x3b0];std::uint8_t Rotate;
};
static_assert(offsetof(ViewportCoordinatesCU,Left)==0x60 && offsetof(ViewportCoordinatesCU,Scale)==0xa0 && offsetof(ViewportCoordinatesCU,Corners)==0xf0 && offsetof(ViewportCoordinatesCU,Rotate)==0x4c0);
float Min(float a,float b){return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a),_mm_set_ss(b)));}
float Max(float a,float b){return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a),_mm_set_ss(b)));}
}
namespace leaf {
float* Convert_Viewport_Coordinates_CU(const void* object,float* output,float x,float y) {
    const auto* self=static_cast<const ViewportCoordinatesCU*>(object);
    const auto minX=Min(self->X0,self->X1),maxX=Max(self->X0,self->X1);
    const auto minY=Min(self->Y0,self->Y1),maxY=Max(self->Y0,self->Y1);
    auto u=(x-minX)/(maxX-minX);auto v=(y-minY)/(maxY-minY);
    const auto scale=self->Scale;
    // Native UCOMISS + JE also skips this branch when Scale is unordered.
    if(!std::isnan(scale) && scale!=1.0f) {
        const auto* c=self->Corners;
        const auto offsetX=Min(Min(c[6],c[4]),Min(c[2],c[0]));
        const auto offsetY=Min(Min(1.0f-c[7],1.0f-c[5]),Min(1.0f-c[3],1.0f-c[1]));
        u=offsetX+scale*u;v=offsetY+scale*v;
    }
    const auto rotate=self->Rotate;
    const auto left=self->Left,top=self->Top,right=self->Right,bottom=self->Bottom;
    output[0]=(right-left)*u+left;output[1]=(bottom-top)*v+top;
    if(rotate) {
        float matrix[12]={1,0,0,0,0,1,0,0,0,0,1,0};
        Rotate_Matrix_Z_BP(matrix,std::bit_cast<float>(std::uint32_t{0x40490fdb}));
        const auto centerX=(right+left)*0.5f,centerY=(top+bottom)*0.5f;
        const auto deltaX=output[0]-centerX,deltaY=output[1]-centerY;
        const auto rotatedX=(matrix[1]*deltaY+matrix[0]*deltaX)+centerX;
        const auto rotatedY=(matrix[5]*deltaY+matrix[4]*deltaX)+centerY;
        output[0]=rotatedX;output[1]=rotatedY;
    }
    return output;
}
REIMPL_REPLACE(0x140269b30,Convert_Viewport_Coordinates_CU);
}
