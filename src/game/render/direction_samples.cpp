#include "direction_samples.hpp"
#include "game/foundation/radical_inverse.hpp"
#include "core/hook.hpp"
#include <array>
#include <bit>
#include <cmath>
#include <limits>
namespace engine::graphics {
namespace {
struct Direction_Tables {std::array<Direction_Vector,256> Sphere,Hemisphere,Cosine;};
Direction_Tables& Tables(){
 static Direction_Tables tables=[](){
  Direction_Tables out{};foundation::Radical_Inverse_State base2{2,0},base3{3,0};
  constexpr float tau=3.1415927410125732f*2.f;
  auto cosine=[](float a){return (std::bit_cast<std::uint32_t>(a)&0x7f800000)>0x1d000000?std::cos(a):1.f;};
  auto sine=[](float a){return (std::bit_cast<std::uint32_t>(a)&0x7f800000)>0x1d000000?std::sin(a):a;};
  for(int i=0;i<255;++i){
   const float u=foundation::Next_Radical_Inverse(&base2),v=foundation::Next_Radical_Inverse(&base3),angle=tau*u;
   float c=cosine(angle),radius=std::sqrt((1.f-v)*v);out.Sphere[i].X=radius*(c*2.f);
   float sn=sine(angle);radius=std::sqrt((1.f-v)*v);out.Sphere[i].Y=radius*(sn*2.f);out.Sphere[i].Z=1.f-v*2.f;
   c=cosine(angle);radius=std::sqrt(1.f-v*v);out.Hemisphere[i].X=radius*c;
   sn=sine(angle);radius=std::sqrt(1.f-v*v);out.Hemisphere[i].Z=v;out.Hemisphere[i].Y=radius*sn;
   c=cosine(angle);radius=std::sqrt(1.f-v);out.Cosine[i].X=radius*c;
   sn=sine(angle);radius=std::sqrt(1.f-v);out.Cosine[i].Y=radius*sn;out.Cosine[i].Z=std::sqrt(v);
  }
  out.Sphere[255]=out.Hemisphere[255]=out.Cosine[255]={0,0,1};return out;
 }();return tables;
}
}
void Initialize_Direction_Samples(){(void)Tables();}
Direction_Vector* Direction_Sample(Direction_Distribution kind,std::uint8_t index){
 auto& t=Tables();switch(kind){case Direction_Distribution::Sphere:return &t.Sphere[index];case Direction_Distribution::Hemisphere:return &t.Hemisphere[index];default:return &t.Cosine[index];}
}
std::uint32_t Argmax_Direction(const float* vec, const float* table) {
    float best_dot = std::numeric_limits<float>::lowest();
    std::uint32_t best = 0;  // movzx eax: the index is zero-extended
    for (std::int32_t i = 0; i < 0x100; ++i) {
        const float* entry = table + 3 * i;
        const float dot = vec[0] * entry[0] + vec[1] * entry[1] + vec[2] * entry[2];
        if (dot > best_dot) {
            best_dot = dot;
            best = static_cast<std::uint32_t>(i);
        }
    }
    return best;
}
std::uint32_t Encode_Direction(Direction_Distribution kind,const float* v){return Argmax_Direction(v,&Direction_Sample(kind,0)->X);}
std::uint64_t Encode_Sphere(void* v){return Encode_Direction(Direction_Distribution::Sphere,static_cast<float*>(v));}
std::uint64_t Encode_Hemisphere(void* v){return Encode_Direction(Direction_Distribution::Hemisphere,static_cast<float*>(v));}
std::uint64_t Encode_Cosine(void* v){return Encode_Direction(Direction_Distribution::Cosine,static_cast<float*>(v));}
void* Decode_Sphere(std::uint8_t i){return Direction_Sample(Direction_Distribution::Sphere,i);}
void* Decode_Hemisphere(std::uint8_t i){return Direction_Sample(Direction_Distribution::Hemisphere,i);}
void* Decode_Cosine(std::uint8_t i){return Direction_Sample(Direction_Distribution::Cosine,i);}
}
REIMPL_REPLACE(0x140231e70,engine::graphics::Initialize_Direction_Samples);
REIMPL_REPLACE(0x140231de0,engine::graphics::Argmax_Direction);
REIMPL_REPLACE(0x140231c60,engine::graphics::Encode_Sphere);
REIMPL_REPLACE(0x140231ca0,engine::graphics::Decode_Sphere);
REIMPL_REPLACE(0x140231ce0,engine::graphics::Encode_Hemisphere);
REIMPL_REPLACE(0x140231d20,engine::graphics::Decode_Hemisphere);
REIMPL_REPLACE(0x140231d60,engine::graphics::Encode_Cosine);
REIMPL_REPLACE(0x140231da0,engine::graphics::Decode_Cosine);
