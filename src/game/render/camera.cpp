#include "core/hook.hpp"
#include "game/render/camera.hpp"
#include "game/anim/matrix_math.hpp"
#include "game/leaf/leaf_kp/leaf_api_kp.hpp"
#include <cstdint>
#include <cstring>
namespace {
using Camera=engine::graphics::Camera_State;
using Vec3=engine::graphics::Camera_Vector;
void Update_Camera(Camera* c) {
    Vec3 difference{c->Target.X-c->Eye.X, c->Target.Y-c->Eye.Y, c->Target.Z-c->Eye.Z};
    engine::math::Vector3_Normalize(&c->Forward, &difference);
    const float fx=c->Forward.X, uz=c->Up.Z, uy=c->Up.Y, ux=c->Up.X;
    const float ry=ux*c->Forward.Z-fx*uz;
    const float rz=fx*uy-ux*c->Forward.Y;
    const float rx=uz*c->Forward.Y-uy*c->Forward.Z;
    c->Right={rx,ry,rz};
    engine::math::Matrix_Look_At_LH(&c->View,&c->Eye,&c->Target,&c->Up);
    engine::math::Matrix_Inverse(&c->Inverse,nullptr,&c->View);
    c->Inverse.M[3][0]=0; c->Inverse.M[3][1]=0; c->Inverse.M[3][2]=0;
}
}
namespace leaf {
std::uint32_t Set_Camera_Look_At_KP(void* self,const void* eye,const void* target,const void* up) {
    auto* c=static_cast<Camera*>(self);
    std::memcpy(&c->Eye,eye,12); std::memcpy(&c->Target,target,12); std::memcpy(&c->Up,up,12);
    Update_Camera(c); return 0;
}
REIMPL_REPLACE(0x1401ab5e0,leaf::Set_Camera_Look_At_KP);
void* Construct_Camera_KP(void* self) {
    auto* c=static_cast<Camera*>(self);
    c->Eye={0,0,0}; c->Target={0,0,1}; c->Up={0,1,0}; Update_Camera(c);
    c->Fov=0.7853981852531433f; c->Aspect=1; c->Near=1; c->Far=1000;
    engine::math::Matrix_Perspective_Fov_LH(&c->Projection,0.7853981852531433f,1.0f,1.0f,1000.0f);
    return self;
}
REIMPL_REPLACE(0x1401ab760,leaf::Construct_Camera_KP);
}
