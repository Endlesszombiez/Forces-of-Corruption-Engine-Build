#include "texture_transform.hpp"
#include "core/hook.hpp"
#include <bit>
#include <cmath>
#include <cstring>
#include <xmmintrin.h>
namespace engine::graphics {
namespace {
bool Needs_Trig(float angle) noexcept {
 return (std::bit_cast<unsigned>(angle)&0x7f800000u)>0x1d000000u;
}
// Preserve SSE multiplication order, including selection of a NaN operand.
__declspec(noinline) float Multiply(float a,float b) noexcept {
 return _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(a),_mm_set_ss(b)));
}
struct Texture_Rows {float U[4],V[4];};
Texture_Rows Rows(const float* parameters,float time) {
 const float inverse=1.f/parameters[0],rotation=parameters[1];
 const float cosine=Needs_Trig(rotation)?std::cos(rotation):1.f;
 const float sine=Needs_Trig(rotation)?std::sin(rotation):rotation;
 const float phase=parameters[3],speed=parameters[2];
 const float direction_cosine=Needs_Trig(phase)?std::cos(phase):1.f;
 const float direction_sine=Needs_Trig(phase)?std::sin(phase):phase;
 const float scale_cosine=Multiply(inverse,cosine);
 return {{scale_cosine,Multiply(inverse,sine),0.f,Multiply(Multiply(speed,direction_cosine),time)},
         {-0.f,scale_cosine,0.f,Multiply(Multiply(speed,direction_sine),time)}};
}
}
void Texture_Transform_Rows(const float* parameters,float time,float* u,float* v) {
 const auto rows=Rows(parameters,time);
 if(u)std::memcpy(u,rows.U,sizeof rows.U);
 if(v)std::memcpy(v,rows.V,sizeof rows.V);
}
void Build_Texture_Matrix(const float* parameters,float time,const float* matrix,float* output) {
 const auto rows=Rows(parameters,time);
 const float local[4][4]={{rows.U[0],rows.U[1],rows.U[2],rows.U[3]},
                         {rows.V[0],rows.V[1],rows.V[2],rows.V[3]},
                         {0.f,0.f,1.f,0.f},{0.f,0.f,0.f,1.f}};
 float result[16];
 for(int row=0;row<4;++row){
  const float a=local[row][0],b=local[row][1],c=local[row][2],d=local[row][3];
  // Retain the original association: column zero accumulates (a+b)+(c+d),
  // while the other columns accumulate (d+c)+(a+b).
  result[row*4]=(a*matrix[0]+b*matrix[4])+(c*matrix[8]+d*matrix[12]);
  for(int column=1;column<4;++column)
   result[row*4+column]=(d*matrix[12+column]+c*matrix[8+column])+(a*matrix[column]+b*matrix[4+column]);
 }
 std::memcpy(output,result,sizeof result);
}
}
REIMPL_REPLACE(0x14015d880,engine::graphics::Texture_Transform_Rows);
REIMPL_REPLACE(0x14015dbc0,engine::graphics::Build_Texture_Matrix);
