#include "light_context.hpp"
#include "game/foundation/memory.hpp"
#include <bit>
#include <cmath>
#include <cstring>
#include <new>
namespace engine::graphics {
namespace {
std::uint32_t Exponent(float v){return std::bit_cast<std::uint32_t>(v)&0x7f800000u;}
float Sine(float v){return Exponent(v)>0x1d000000u?std::sin(v):v;}
float Cosine(float v){return Exponent(v)>0x1d000000u?std::cos(v):1.f;}
}
float* Light_Direction_From_Degrees(float* out,float azimuth,float elevation){
 const float a=azimuth*0.017453292f,b=1.5707964f-elevation*0.017453292f;
 const float sa=Sine(a),ca=Cosine(a),sb=Sine(b),cb=Cosine(b);
 out[0]=sa*sb;out[1]=-(sb*ca);out[2]=cb;return out;
}
void Add_Ambient_SH(float* dst,const float* source){
 const float scale=1.f/0.2820949852466583f;
 const float r=source[0]*scale,g=source[1]*scale,b=source[2]*scale;
 dst[0]=r+dst[0];dst[1]=g+dst[1];dst[2]=b+dst[2];
}
void Rebuild_Light_Context_SH(void* pointer){
 auto& l=*static_cast<Light_Context*>(pointer);std::memset(l.Coefficients,0,sizeof l.Coefficients);Add_Ambient_SH(l.Coefficients,&l.Ambient.X);
 for(unsigned i=1;i<3;++i)Accumulate_SH_Irradiance(l.Coefficients,&l.Directions[i].X,&l.Colors[i].X,l.Weights[i]);
}
Light_Context_Object::Light_Context_Object(){
 Ambient={.05f,.05f,.05f};Weights[0]=.5f;Weights[1]=Weights[2]=.1f;
 Colors[0]=Specular[0]={1,1,1};Colors[1]=Colors[2]={.3f,.3f,.3f};Specular[1]=Specular[2]={0,0,0};
 Light_Direction_From_Degrees(&Directions[0].X,0,45);Light_Direction_From_Degrees(&Directions[1].X,120,-15);Light_Direction_From_Degrees(&Directions[2].X,210,-15);Rebuild_Light_Context_SH(this);
}
Light_Context_Object::Light_Context_Object(Legacy_Copy,const void* source){Assign_Light_Context_Values(this,source);}
void* Light_Context_Object::operator new(std::size_t size){return foundation::Allocate(size);}
void Light_Context_Object::operator delete(void* p) noexcept{foundation::Deallocate(p);}
void* Assign_Light_Context_Values(void* to,const void* from){
 // Scalar loads/stores intentionally preserve original order for overlaps.
 auto* dst=static_cast<std::byte*>(to);const auto* src=static_cast<const std::byte*>(from);
 const auto copy=[&](unsigned offset){std::uint32_t value;std::memcpy(&value,src+offset,4);std::memcpy(dst+offset,&value,4);};
 for(unsigned i=0;i<3;++i)copy(0x10+i*4);for(unsigned i=0;i<27;++i)copy(0x94+i*4);
 for(unsigned row:{0,3,6,1,4,7,2,5,8})for(unsigned i=0;i<3;++i)copy(0x28+row*12+i*4);
 return to;
}
void* Construct_Light_Context(void* p){return ::new(p)Light_Context_Object;}
void* Construct_Light_Context_Copy(void* p,const void* source){return ::new(p)Light_Context_Object(Light_Context_Object::Legacy_Copy{},source);}
}
#include "core/hook.hpp"
REIMPL_REPLACE(0x1401ba6f0,engine::graphics::Construct_Light_Context);
REIMPL_REPLACE(0x1401ba900,engine::graphics::Construct_Light_Context_Copy);
REIMPL_REPLACE(0x1401ba950,engine::graphics::Assign_Light_Context_Values);
REIMPL_REPLACE(0x1401bb050,engine::graphics::Light_Direction_From_Degrees);
REIMPL_REPLACE(0x140236500,engine::graphics::Add_Ambient_SH);
REIMPL_DELETING_DESTRUCTOR(0x1401bb020,engine::graphics::Light_Context_Object);
