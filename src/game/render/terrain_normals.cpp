#include "terrain_normals.hpp"
#include "game/foundation/trivial_vector_storage.hpp"
#include "game/anim/animation_math.hpp"
#include <algorithm>
#include <bit>
#include <cmath>
#include <stdexcept>
#include <immintrin.h>
namespace engine::graphics {
namespace {
int Clamp_Grid(int value,int last){return std::clamp(value,0,last);}
float Interpolate(float a,float b,float c,float d,float u,float v){const float left=(b-a)*v+a,right=(d-c)*v+c;return (right-left)*u+left;}
int Floor(float v){auto i=_mm_cvttss_si32(_mm_set_ss(v));if(i!=INT32_MIN&&float(i)!=v)i-=std::signbit(v)?1:0;return i;}
void Validate(const Terrain_Query_Data& t){if(t.Width<=0||t.Height<=0||!t.Cells||!std::isfinite(t.Spacing)||t.Spacing<=0||!std::isfinite(t.Height_Scale))throw std::invalid_argument("Invalid terrain normal heightfield");}
}
DynamicVectorClass<std::uint8_t>* Terrain_Normal_Indices(void* p)noexcept{return reinterpret_cast<DynamicVectorClass<std::uint8_t>*>(static_cast<std::byte*>(p)+0x48);}
float Terrain_Smoothed_Normal(void* object, std::int32_t x, std::int32_t y, float* out) {
    const auto* self = static_cast<Terrain_Query_Data*>(object);
    const float scale = self->Spacing;
    const auto width = self->Width;
    const auto xmax = static_cast<std::int32_t>(static_cast<std::uint32_t>(width) - 1);
    const auto ymax = static_cast<std::int32_t>(static_cast<std::uint32_t>(self->Height) - 1);
    auto* cells = self->Cells;
    const float height_scale = self->Height_Scale;
    const auto xm = static_cast<std::int32_t>(static_cast<std::uint32_t>(x) - 1);
    const auto xp = static_cast<std::int32_t>(static_cast<std::uint32_t>(x) + 1);
    const auto ym = static_cast<std::int32_t>(static_cast<std::uint32_t>(y) - 1);
    const auto yp = static_cast<std::int32_t>(static_cast<std::uint32_t>(y) + 1);
    auto height = [&](std::int32_t column, std::int32_t row) {
        const auto index = static_cast<std::int32_t>(static_cast<std::uint32_t>(width) *
            static_cast<std::uint32_t>(Clamp_Grid(row, ymax)) +
            static_cast<std::uint32_t>(Clamp_Grid(column, xmax)));
        return static_cast<float>(cells[index].Height) * height_scale;
    };
    const float left_bottom = height(xm, ym);
    const float right_bottom = height(xp, ym);
    const float right_middle = height(xp, y);
    const float left_top = height(xm, yp);
    float vertical = right_middle - right_bottom;
    float dy = static_cast<float>(y) * scale - static_cast<float>(ym) * scale;
    float dx = static_cast<float>(xp) * scale - static_cast<float>(xm) * scale;
    vertical = vertical + vertical;
    dy = dy + dy;
    dx = dx + dx;
    vertical = vertical + (right_bottom - left_bottom);
    vertical = vertical + (height(xp, yp) - left_top);
    const float bottom_left = height(xm, ym);
    const float top_left = height(xm, yp);
    const float top_middle = height(x, yp);
    const float bottom_right = height(xp, ym);
    float horizontal = top_middle - top_left;
    float ax = static_cast<float>(x) * scale - static_cast<float>(xm) * scale;
    float ay = static_cast<float>(yp) * scale - static_cast<float>(ym) * scale;
    horizontal = horizontal + horizontal;
    ax = ax + ax;
    ay = ay + ay;
    horizontal = horizontal + (top_left - bottom_left);
    horizontal = horizontal + (height(xp, yp) - bottom_right);
    out[2] = ay * dx - ax * dy;
    out[1] = ax * vertical - horizontal * dx;
    out[0] = horizontal * dy - ay * vertical;
    // The original tail-jumps to the float-returning normalization helper.
    return normalize_constraint_vector(out);
}
void Rebuild_Terrain_Normal_Indices(void* p,int x0,int x1,int y0,int y1){
 auto& t=*static_cast<Terrain_Query_Data*>(p);Validate(t);auto* indices=Terrain_Normal_Indices(p);
 const auto area=std::uint64_t(t.Width)*std::uint64_t(t.Height);if(area>0x3fffffffu)throw std::length_error("Terrain normal grid too large");
 if(area!=static_cast<unsigned>(indices->ActiveCount)){foundation::resize_trivial_vector(indices,static_cast<unsigned>(area),true,true);x0=y0=0;x1=t.Width;y1=t.Height;}
 if(x0<0||y0<0||x1>t.Width||y1>t.Height||x1<x0||y1<y0)throw std::out_of_range("Terrain normal update rectangle");
 for(int y=y0;y<y1;++y)for(int x=x0;x<x1;++x){float n[3];Terrain_Smoothed_Normal(p,x,y,n);indices->Vector[std::size_t(y)*t.Width+x]=static_cast<std::uint8_t>(Encode_Direction(Direction_Distribution::Cosine,n));}
}
void Terrain_Palette_Normal(void* p,int x,int y,void* out){
 if(!out)return;auto& t=*static_cast<Terrain_Query_Data*>(p);if(t.Width<=0||t.Height<=0)throw std::invalid_argument("Invalid terrain normal dimensions");auto* indices=Terrain_Normal_Indices(p);
 if(!indices->Vector)throw std::invalid_argument("Missing terrain normal indices");
 const auto index=std::size_t(std::clamp(y,0,t.Height-1))*t.Width+std::clamp(x,0,t.Width-1);
 *static_cast<Direction_Vector*>(out)=*Direction_Sample(Direction_Distribution::Cosine,indices->Vector[index]);
}
void Sample_Terrain_Surface(void* p,float x,float y,float* position,float* normal){
 auto& t=*static_cast<Terrain_Query_Data*>(p);if(position)Validate(t);
 if(t.Width<=0||t.Height<=0||!std::isfinite(t.Spacing)||t.Spacing<=0||!std::isfinite(t.Inverse_Spacing))throw std::invalid_argument("Invalid terrain normal sampling grid");
 const float inv=t.Inverse_Spacing;const int ix=Floor(inv*x),iy=Floor(inv*y);const float u=(x-float(ix)*t.Spacing)*inv,v=(y-float(iy)*t.Spacing)*inv;
 if(position){auto sample=[&](int a,int b){return float(t.Cells[std::size_t(std::clamp(b,0,t.Height-1))*t.Width+std::clamp(a,0,t.Width-1)].Height)*t.Height_Scale;};
  position[0]=x;position[1]=y;position[2]=Interpolate(sample(ix,iy),sample(ix,iy+1),sample(ix+1,iy),sample(ix+1,iy+1),u,v);
 }
 if(normal){Direction_Vector a,b,c,d;Terrain_Palette_Normal(p,ix,iy,&a);Terrain_Palette_Normal(p,ix,iy+1,&b);Terrain_Palette_Normal(p,ix+1,iy,&c);Terrain_Palette_Normal(p,ix+1,iy+1,&d);
  normal[0]=Interpolate(a.X,b.X,c.X,d.X,u,v);normal[1]=Interpolate(a.Y,b.Y,c.Y,d.Y,u,v);normal[2]=Interpolate(a.Z,b.Z,c.Z,d.Z,u,v);normalize_constraint_vector(normal);
 }
}
}
REIMPL_REPLACE(0x140135b80,engine::graphics::Terrain_Smoothed_Normal);
REIMPL_REPLACE(0x140137bf0,engine::graphics::Rebuild_Terrain_Normal_Indices);
REIMPL_REPLACE(0x140135b10,engine::graphics::Terrain_Palette_Normal);
REIMPL_REPLACE(0x140135350,engine::graphics::Sample_Terrain_Surface);
