#pragma once
#include <cstddef>
namespace engine::graphics {
struct Camera_Vector {float X,Y,Z;};
struct Camera_Matrix {float M[4][4];};
struct Camera_State {
    Camera_Vector Eye,Target,Up,Forward,Right;
    Camera_Matrix View,Inverse;
    float Fov,Aspect,Near,Far;
    Camera_Matrix Projection;
};
static_assert(offsetof(Camera_State,View)==0x3c);
static_assert(offsetof(Camera_State,Inverse)==0x7c);
static_assert(offsetof(Camera_State,Fov)==0xbc);
static_assert(offsetof(Camera_State,Projection)==0xcc);
static_assert(sizeof(Camera_State)==0x10c);
}
