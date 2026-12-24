#pragma once
#include <cstddef>
#include <cstdint>
namespace engine::graphics {
struct Camera_Frustum {
 float Transform[3][4],Planes[6][4],Corners[8][3],Center[3],Extent[3];
};
static_assert(sizeof(Camera_Frustum)==0x108&&offsetof(Camera_Frustum,Planes)==0x30&&offsetof(Camera_Frustum,Corners)==0x90);
struct Camera_Geometry {
 float Transform[12];float Near,Far,NearScale,FarOverride,Reserved40;std::int32_t Orthographic;
 float Fov,Aspect,Left,Right,Bottom,Top;std::uint8_t HasClip,Reserved61[3];std::int32_t Clip[4];
 float Viewport[4],Inverse[12],Projection[16];std::uint8_t Frustum[0x108],FullFrustum[0x108],TailFlag,Reserved305[3];
};
static_assert(offsetof(Camera_Geometry,Near)==0x30&&offsetof(Camera_Geometry,Orthographic)==0x44&&offsetof(Camera_Geometry,Clip)==0x64);
static_assert(offsetof(Camera_Geometry,Inverse)==0x84&&offsetof(Camera_Geometry,Projection)==0xb4&&offsetof(Camera_Geometry,Frustum)==0xf4&&offsetof(Camera_Geometry,FullFrustum)==0x1fc&&sizeof(Camera_Geometry)==0x308);
// Input is a whole Camera_Frustum, whose planes begin at +0x30.
std::uint32_t Classify_Frustum_Box(const void* frustum,const void* box,std::uint32_t* mask) noexcept;
void Update_Camera_Projection(Camera_Geometry& camera);
void Initialize_Default_View(Camera_Geometry& camera);
}
