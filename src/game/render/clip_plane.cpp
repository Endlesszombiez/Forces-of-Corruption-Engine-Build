#include "core/hook.hpp"
#include "game/anim/matrix_math.hpp"
#include "game/leaf/leaf_kp/leaf_api_kp.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
namespace {
struct Matrix {float M[4][4];};
struct ClipOwner {std::uint8_t Unknown[0x70];float Plane[4];std::uint8_t Unknown_80[0x304];Matrix View,Projection;};
static_assert(offsetof(ClipOwner,Plane)==0x70);
static_assert(offsetof(ClipOwner,View)==0x384);
static_assert(offsetof(ClipOwner,Projection)==0x3c4);
float Flip_Sign(float v){return std::bit_cast<float>(std::bit_cast<std::uint32_t>(v)^0x80000000u);}
}
namespace leaf {
void Apply_Oblique_Clip_Plane_KP(void* self) {
    auto* o=static_cast<ClipOwner*>(self);
    Matrix product;
    engine::math::Matrix_Multiply(&product,&o->View,&o->Projection);
    float plane[4]={o->Plane[0],o->Plane[1],o->Plane[2],Flip_Sign(o->Plane[3])};
    Matrix inverse=product;
    engine::math::Matrix_Inverse(&inverse,nullptr,&inverse);
    engine::math::Matrix_Transpose(&inverse,&inverse);
    float transformed[4]; engine::math::Vector4_Transform(transformed,plane,&inverse);
    Matrix correction{}; correction.M[0][0]=1; correction.M[1][1]=1; correction.M[3][3]=1;
    if(transformed[3]>0) { for(float& v:plane) v=Flip_Sign(v); engine::math::Vector4_Transform(transformed,plane,&inverse); }
    for(int i=0;i<4;++i) correction.M[i][2]=transformed[i];
    engine::math::Matrix_Multiply(&product,&o->Projection,&correction);
    o->Projection=product;
}
REIMPL_REPLACE(0x1401acb60,leaf::Apply_Oblique_Clip_Plane_KP);
}
