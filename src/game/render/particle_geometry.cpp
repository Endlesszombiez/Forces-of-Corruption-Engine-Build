#include "game/render/particle_geometry.hpp"
#include "game/leaf/leaf_li/leaf_api_li.hpp"
#include "core/hook.hpp"
#include <array>
#include <bit>
#include <cmath>
#include <mutex>
namespace engine::graphics {
std::uint8_t* Particle_Submission_Mode_Field() noexcept {static std::uint8_t flag=1;return &flag;}
std::uint8_t* Particle_Override_Field() noexcept {static std::uint8_t flag=1;return &flag;}

namespace {
float detail=1.0f;
constexpr Particle_Point triangle[]={{0,-1,0},{-1,1,0},{1,1,0}};
constexpr Particle_Point quad[]={{-1,-1,0},{-1,1,0},{1,1,0},{1,-1,0}};
struct Tables {std::array<Particle_Point,768> Triangles;std::array<Particle_Point,1024> Quads;std::array<std::uint8_t,768> Colors;};
Tables& Storage(){static Tables t{};return t;}
std::once_flag initialized;
}
const float* Particle_Triangle_UVs() noexcept {static constexpr float uv[]={.5f,0,1,1,0,1};return uv;}
const float* Particle_Quad_UVs() noexcept {static constexpr float uv[]={0,1,0,0,1,0,1,1};return uv;}
float* Particle_Detail_Field() noexcept {return &detail;}
const void* Particle_Base_Triangle() noexcept{return triangle;}
const void* Particle_Base_Quad() noexcept{return quad;}
void Initialize_Particle_Geometry(){
    std::call_once(initialized,[]{
        auto& t=Storage();
        for(int i=0;i<256;++i){
            const float angle=static_cast<float>(i)*0.024543693f;
            const auto bits=std::bit_cast<std::uint32_t>(angle);
            const float sine=(bits&0x7f800000)>0x1d000000?std::sin(angle):angle;
            const float cosine=(bits&0x7f800000)>0x1d000000?std::cos(angle):1.0f;
            for(int j=0;j<3;++j)t.Triangles[i*3+j]={triangle[j].X*cosine-triangle[j].Y*sine,triangle[j].Y*cosine+triangle[j].X*sine,triangle[j].Z};
            for(int j=0;j<4;++j)t.Quads[i*4+j]={quad[j].X*cosine-sine*quad[j].Y,quad[j].Y*cosine+quad[j].X*sine,quad[j].Z};
            t.Colors[i*3]=static_cast<std::uint8_t>(static_cast<std::int32_t>((cosine+1.0f)*127.5f));
            t.Colors[i*3+1]=static_cast<std::uint8_t>(static_cast<std::int32_t>((sine+1.0f)*127.5f));t.Colors[i*3+2]=0x7f;
        }
    });
}
const void* Particle_Rotated_Triangles(){Initialize_Particle_Geometry();return Storage().Triangles.data();}
const void* Particle_Rotated_Quads(){Initialize_Particle_Geometry();return Storage().Quads.data();}
const void* Particle_Colors(){Initialize_Particle_Geometry();return Storage().Colors.data();}
}
namespace leaf {void Initialize_Rotated_Debug_Tables_LI(){engine::graphics::Initialize_Particle_Geometry();}}
REIMPL_REPLACE(0x14016b3d0,leaf::Initialize_Rotated_Debug_Tables_LI);
