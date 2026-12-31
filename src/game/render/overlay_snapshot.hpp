#pragma once
#include <cstddef>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <type_traits>
#include <xmmintrin.h>

namespace engine::graphics {
struct Primitive_Vertex_Pool;
struct Dynamic_Vertex_Buffer;
struct Dynamic_Index_Buffer;
namespace overlay {
// Freeze callback outputs in queue order. No font, primitive, texture
// wrapper, queue position or UI object is reachable from the upload.
struct Input {
    float xy[8],left,right,top,bottom;
    float upper[4],lower[4],opacity;
    unsigned additive;

    std::uint32_t Color(const float* source) const noexcept {
        auto byte=[](float value) {
            return static_cast<std::uint8_t>(_mm_cvtt_ss2si(_mm_set_ss(value)));
        };
        // Native colors truncate twice, including the 8-bit wrap before opacity.
        std::uint8_t c[4];
        for (unsigned i=0;i<4;++i) {
            c[i]=byte(source[i]*255.f);
            if (additive || i==3) c[i]=byte(c[i]*opacity);
        }
        return (std::uint32_t(c[3])<<24)|(std::uint32_t(c[0])<<16)|(std::uint32_t(c[1])<<8)|c[2];
    }
    void Expand(void* destination) const noexcept {
        struct Vertex { float x,y,z; std::uint32_t color; float u,v; };
        static_assert(sizeof(Vertex)==24);
        const auto a=Color(upper),b=Color(lower);
        const Vertex output[]={
            {xy[0],1-xy[1],0,b,left,bottom}, {xy[2],1-xy[3],0,b,right,bottom},
            {xy[4],1-xy[5],0,a,right,top}, {xy[6],1-xy[7],0,a,left,top}
        };
        std::memcpy(destination,output,sizeof output);
    }
};
static_assert(sizeof(Input)==88 && std::is_trivially_copyable_v<Input>);
inline void Expand(const Input* inputs,unsigned count,void* destination) noexcept {
    for (unsigned i=0;i<count;++i) inputs[i].Expand(static_cast<std::byte*>(destination)+96*i);
}
bool Publish(Primitive_Vertex_Pool* pool,const Input* inputs,unsigned count) noexcept;

// The command bar uses independent VB24/IB16 rings and a different vertex
// ordering. local restarts at zero for each native indexed draw.
struct Tile {
    float x,y,z,width,height,u0,v0,u1,v1,scale;
    unsigned alpha;
    std::uint8_t a,r,g,b,snap,modulate;
    std::uint16_t local;
    void Vertices(void* target) const noexcept {
        const auto hx=(width/2.f)*scale,hy=(height/2.f)*scale;
        const auto cx=snap ? (std::floor(x-hx)+.5f)+hx : x;
        const auto cy=snap ? (std::floor(y+hy)-.5f)-hy : y;
        const auto channel=[&](std::uint8_t c) {
            if (!modulate || alpha>255) return c;
            return static_cast<std::uint8_t>(_mm_cvtt_ss2si(_mm_set_ss(c*(float(alpha)/255.f))));
        };
        const unsigned opacity=!modulate && alpha<a ? alpha : a;
        const auto color=(opacity<<24)|(unsigned(channel(r))<<16)|(unsigned(channel(g))<<8)|channel(b);
        struct Vertex { float x,y,z; unsigned color; float u,v; };
        const Vertex data[]={{cx-hx,cy+hy,z+0.f,color,u0,v0},{cx+hx,cy+hy,z+0.f,color,u1,v0},
                             {cx-hx,cy-hy,z+0.f,color,u0,v1},{cx+hx,cy-hy,z+0.f,color,u1,v1}};
        static_assert(sizeof data==96);
        std::memcpy(target,data,sizeof data);
    }
    void Indices(void* target) const noexcept {
        const unsigned base=local*4;
        const std::uint16_t data[]={std::uint16_t(base),std::uint16_t(base+1),std::uint16_t(base+2),
                                   std::uint16_t(base+1),std::uint16_t(base+2),std::uint16_t(base+3)};
        std::memcpy(target,data,sizeof data);
    }
};
static_assert(sizeof(Tile)==52 && std::is_trivially_copyable_v<Tile>);
bool Publish_Stream(Dynamic_Vertex_Buffer&,Dynamic_Index_Buffer&,const Tile*,unsigned count) noexcept;
}
}
