#include <cmath>
#include "game/text/mutable_text.hpp"
#include "game/render/terrain_frame.hpp"
#include "game/render/terrain_normals.hpp"
#include "game/render/mesh_queries.hpp"
#include "game/render/dynamic_buffers.hpp"
#include "leaf_api_by.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <d3d9.h>
#include "core/hook.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_li/leaf_api_li.hpp"
#include "game/leaf/leaf_ch/leaf_api_ch.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"

namespace {
// Original names unknown. Only observed fields are named.
struct Terrain {
    std::uint8_t Pad00[0x10];
    std::int32_t Width, Height;
    std::uint8_t Pad18[0x30];
    DynamicVectorClass<std::uint8_t> NormalIndices;
};
static_assert(offsetof(Terrain, Width)==0x10);
static_assert(offsetof(Terrain, Height)==0x14);
static_assert(offsetof(Terrain, NormalIndices)==0x48);
struct Spline {
    std::uint8_t Pad00[0x98];
    std::uintptr_t PointsBegin, PointsEnd, PointsCapacity;
    std::uint8_t Padb0[0x48];
    std::uintptr_t Segments[3];
};
static_assert(offsetof(Spline, PointsBegin)==0x98);
static_assert(offsetof(Spline, PointsEnd)==0xa0);
static_assert(offsetof(Spline, Segments)==0xf8);
struct RenderData {
    std::uint8_t Pad00[0x864];
    std::uint32_t Property23;
    std::uint8_t Property35, Property48;
    std::uint8_t Pad86a[0x14];
    std::uint8_t Property3b, Property3d;
    std::uint32_t Property3e, Property3f, Property40, Property47;
    std::uint8_t Property41;
    std::uint8_t Pad891[3];
    std::uint32_t Property42;
    std::uint8_t Pad898[0x18];
    std::uint32_t Property34;
};
static_assert(offsetof(RenderData,Property23)==0x864);
static_assert(offsetof(RenderData,Property35)==0x868);
static_assert(offsetof(RenderData,Property48)==0x869);
static_assert(offsetof(RenderData,Property3b)==0x87e);
static_assert(offsetof(RenderData,Property3d)==0x87f);
static_assert(offsetof(RenderData,Property3e)==0x880);
static_assert(offsetof(RenderData,Property3f)==0x884);
static_assert(offsetof(RenderData,Property40)==0x888);
static_assert(offsetof(RenderData,Property47)==0x88c);
static_assert(offsetof(RenderData,Property41)==0x890);
static_assert(offsetof(RenderData,Property42)==0x894);
static_assert(offsetof(RenderData,Property34)==0x8b0);
struct RenderObject { std::uint8_t Pad00[0x118]; RenderData* Data; };
static_assert(offsetof(RenderObject,Data)==0x118);
struct Camera {
    float Transform[3][4];
    float NearDistance;
    std::uint8_t Pad34[0x10];
    std::int32_t Projection;
    float FieldOfView, Aspect, Left, Right, Bottom, Top;
};
static_assert(offsetof(Camera,NearDistance)==0x30);
static_assert(offsetof(Camera,Projection)==0x44);
static_assert(offsetof(Camera,FieldOfView)==0x48);
static_assert(offsetof(Camera,Aspect)==0x4c);
static_assert(offsetof(Camera,Left)==0x50);
static_assert(offsetof(Camera,Top)==0x5c);
struct VertexStream {
    IDirect3DVertexBuffer9* Buffer;
    std::int32_t Capacity, Position, Pending;
    std::uint8_t Discard;
};
static_assert(offsetof(VertexStream,Position)==0xc);
static_assert(offsetof(VertexStream,Pending)==0x10);
static_assert(offsetof(VertexStream,Discard)==0x14);
struct FrameStats { float LockCount; std::uint8_t Rest[0x2c]; };
static_assert(sizeof(FrameStats)==0x30);
struct MutableWideBuffer {
    wchar_t* Data;
    std::int32_t Capacity, Length;
    std::uint8_t Pad10[8];
    std::uint8_t Dirty;
};
static_assert(offsetof(MutableWideBuffer,Capacity)==8);
static_assert(offsetof(MutableWideBuffer,Length)==0xc);
static_assert(offsetof(MutableWideBuffer,Dirty)==0x18);
struct RawArray {
    std::uint32_t PointerMode, Unknown04;
    std::uint8_t* Data;
    std::uint32_t ElementSize, Count, Capacity;
};
static_assert(offsetof(RawArray,Data)==8);
static_assert(offsetof(RawArray,ElementSize)==0x10);
static_assert(offsetof(RawArray,Count)==0x14);
static_assert(offsetof(RawArray,Capacity)==0x18);
struct RayBoxWork {
    float Min[3], Max[3], Origin[3], Direction[3], Fraction;
    std::uint8_t Inside;
    std::uint8_t Pad35[3];
    std::int32_t Axis, Side;
};
static_assert(offsetof(RayBoxWork,Fraction)==0x30);
static_assert(offsetof(RayBoxWork,Inside)==0x34);
static_assert(offsetof(RayBoxWork,Axis)==0x38);
static_assert(offsetof(RayBoxWork,Side)==0x3c);
struct RayResult {
    std::uint8_t ComputePoint, Inside;
    std::uint8_t Pad02[2];
    float Fraction;
    std::uint32_t Unknown08;
    float Normal[3], Point[3];
};
static_assert(offsetof(RayResult,Fraction)==4);
static_assert(offsetof(RayResult,Normal)==0xc);
static_assert(offsetof(RayResult,Point)==0x18);
float Clear_Sign(float value) { std::uint32_t bits; std::memcpy(&bits,&value,4); bits &= 0x7fffffff; std::memcpy(&value,&bits,4); return value; }
std::int32_t Add32(std::int32_t a, std::int32_t b) { return static_cast<std::int32_t>(static_cast<std::uint32_t>(a)+static_cast<std::uint32_t>(b)); }

}
namespace leaf {
// Pixel texture creation is owned by render/pixel_texture.cpp.
void Rebuild_Terrain_Normal_Indices_BY(void* object,std::int32_t x_begin,std::int32_t x_end,std::int32_t y_begin,std::int32_t y_end) {engine::graphics::Rebuild_Terrain_Normal_Indices(object,x_begin,x_end,y_begin,y_end);}

void Rebuild_Spline_Segments_BY(void* self) {engine::graphics::Rebuild_Spline_Path(self);}
REIMPL_REPLACE(0x14015b020,Rebuild_Spline_Segments_BY);
bool Get_Render_Property_BY(const void* object,std::int32_t property,void* output) {
    if(!output) return false;
    const auto* self=static_cast<const RenderObject*>(object);
    switch(property) {
    case 0x17: std::memcpy(output,&self->Data->Property23,4); return true;
    case 0x23: std::memcpy(output,&self->Data->Property35,1); return true;
    case 0x34: std::memcpy(output,&self->Data->Property34,4); return true;
    case 0x3b: std::memcpy(output,&self->Data->Property3b,1); return true;
    case 0x3d: std::memcpy(output,&self->Data->Property3d,1); return true;
    case 0x3e: std::memcpy(output,&self->Data->Property3e,4); return true;
    case 0x3f: std::memcpy(output,&self->Data->Property3f,4); return true;
    case 0x40: std::memcpy(output,&self->Data->Property40,4); return true;
    case 0x41: std::memcpy(output,&self->Data->Property41,1); return true;
    case 0x42: std::memcpy(output,&self->Data->Property42,4); return true;
    case 0x47: std::memcpy(output,&self->Data->Property47,4); return true;
    case 0x48: std::memcpy(output,&self->Data->Property48,1); return true;
    default: return false;
    }
}
REIMPL_REPLACE(0x140161560,Get_Render_Property_BY);


void Camera_Point_On_Near_Plane_BY(const void* object,const float* screen,float* world) {
    const auto* self=static_cast<const Camera*>(object);
    float left=-1.0f,right=1.0f,bottom=-1.0f,top=1.0f; // .rdata 0x14080080c/0x1407ffaf8
    if(self->Projection==0) {
        right=std::tan(self->FieldOfView*0.5f);
        top=right/self->Aspect; left=-right; bottom=-top;
    } else if(self->Projection==1) { left=self->Left;right=self->Right;bottom=self->Bottom;top=self->Top; }
    float x=(screen[0]*0.5f+0.5f)*(right-left)+left;
    float y=(screen[1]*0.5f+0.5f)*(top-bottom)+bottom;
    float z=self->NearDistance;
    if(self->Projection==0) {x=x*z;y=y*z;}
    z=-z;
    // Parentheses retain original SSE association: (y*m1+x*m0)+(z*m2+m3).
    for(int row=0;row<3;++row) world[row]=(y*self->Transform[row][1]+x*self->Transform[row][0])+(z*self->Transform[row][2]+self->Transform[row][3]);
}
REIMPL_REPLACE(0x140170630,Camera_Point_On_Near_Plane_BY);
void* Lock_Vertex_Stream36_BY(void* self,std::int32_t count) {return engine::graphics::Lock_Dynamic_Vertex_36(self,count);}
void* Lock_Vertex_Stream24_BY(void* self,std::int32_t count) {return engine::graphics::Lock_Dynamic_Vertex_24(self,count);}

bool Assign_Mutable_Wide_Buffer_BY(void* object,const wchar_t* text) {
    return engine::text::Assign(object,text);
}
bool Intersect_Ray_Box_BY(const float* ray,const float* box,void* output){return engine::graphics::Query_Ray_Box(ray,box,output);}
}
