#include "game/anim/matrix_math.hpp"
#include <cmath>
#include <cstdint>
#include <cstring>
#include <limits>
namespace engine::math {
void* Matrix_Multiply(void* output,const void* left,const void* right) noexcept {
    float a[16],b[16],result[16];std::memcpy(a,left,sizeof a);std::memcpy(b,right,sizeof b);
    for(unsigned r=0;r<4;++r)for(unsigned c=0;c<4;++c)
        result[4*r+c]=((a[4*r]*b[c]+a[4*r+1]*b[4+c])+a[4*r+2]*b[8+c])+a[4*r+3]*b[12+c];
    std::memcpy(output,result,sizeof result);return output;
}
void* Matrix_Transpose(void* output,const void* input) noexcept {
    std::uint32_t source[16],result[16];std::memcpy(source,input,sizeof source);
    for(unsigned r=0;r<4;++r)for(unsigned c=0;c<4;++c)result[4*r+c]=source[4*c+r];
    std::memcpy(output,result,sizeof result);return output;
}
void* Vector4_Transform(void* output,const void* vector,const void* matrix) noexcept {
    float v[4],m[16],result[4];std::memcpy(v,vector,sizeof v);std::memcpy(m,matrix,sizeof m);
    for(unsigned c=0;c<4;++c)result[c]=((v[0]*m[c]+v[1]*m[4+c])+v[2]*m[8+c])+v[3]*m[12+c];
    std::memcpy(output,result,sizeof result);return output;
}
void* Matrix_Inverse(void* output,float* determinant,const void* input) noexcept {
    float m[16],cofactor[16],result[16];std::memcpy(m,input,sizeof m);
    for(unsigned row=0;row<4;++row)for(unsigned col=0;col<4;++col){
        float minor[9];unsigned n=0;
        for(unsigned r=0;r<4;++r)if(r!=row)for(unsigned c=0;c<4;++c)if(c!=col)minor[n++]=m[4*r+c];
        const float value=(minor[0]*(minor[4]*minor[8]-minor[5]*minor[7])-minor[1]*(minor[3]*minor[8]-minor[5]*minor[6]))+minor[2]*(minor[3]*minor[7]-minor[4]*minor[6]);
        cofactor[4*row+col]=((row+col)&1)?-value:value;
    }
    const float det=((m[0]*cofactor[0]+m[1]*cofactor[1])+m[2]*cofactor[2])+m[3]*cofactor[3];
    if(determinant)*determinant=det;
    if(det==0.0f || std::isnan(det))return nullptr;
    const float reciprocal=1.0f/det;
    for(unsigned row=0;row<4;++row)for(unsigned col=0;col<4;++col)result[4*row+col]=cofactor[4*col+row]*reciprocal;
    std::memcpy(output,result,sizeof result);return output;
}
void* Vector3_Normalize(void* output,const void* input) noexcept {
    float v[3];std::memcpy(v,input,sizeof v);
    const float length=std::sqrt((v[0]*v[0]+v[1]*v[1])+v[2]*v[2]);
    // The SDK normalizer saturates the reciprocal for zero/unordered lengths.
    // This retains signed zero and its finite tiny-vector/NaN component behavior.
    const float reciprocal=length>0.0f?1.0f/length:(std::numeric_limits<float>::max)();
    for(float& value:v)value*=reciprocal;
    std::memcpy(output,v,sizeof v);return output;
}
void* Matrix_Look_At_LH(void* output,const void* eye,const void* target,const void* up) noexcept {
    float e[3],t[3],u[3];std::memcpy(e,eye,sizeof e);std::memcpy(t,target,sizeof t);std::memcpy(u,up,sizeof u);
    float z[3]={t[0]-e[0],t[1]-e[1],t[2]-e[2]};Vector3_Normalize(z,z);
    float x[3]={u[1]*z[2]-u[2]*z[1],u[2]*z[0]-u[0]*z[2],u[0]*z[1]-u[1]*z[0]};Vector3_Normalize(x,x);
    float y[3]={z[1]*x[2]-z[2]*x[1],z[2]*x[0]-z[0]*x[2],z[0]*x[1]-z[1]*x[0]};
    float result[16]={x[0],y[0],z[0],0,x[1],y[1],z[1],0,x[2],y[2],z[2],0,
        -((x[0]*e[0]+x[1]*e[1])+x[2]*e[2]),-((y[0]*e[0]+y[1]*e[1])+y[2]*e[2]),-((z[0]*e[0]+z[1]*e[1])+z[2]*e[2]),1};
    std::memcpy(output,result,sizeof result);return output;
}
void* Matrix_Perspective_Fov_LH(void* output,float fov,float aspect,float near_plane,float far_plane) noexcept {
    const float y=1.0f/std::tan(fov*0.5f),x=y/aspect,z=far_plane/(far_plane-near_plane);
    float result[16]={x,0,0,0,0,y,0,0,0,0,z,1,0,0,-near_plane*z,0};
    std::memcpy(output,result,sizeof result);return output;
}
void* Matrix_Translation(void* output,float x,float y,float z) noexcept {
    const float result[16]={1,0,0,0,0,1,0,0,0,0,1,0,x,y,z,1};std::memcpy(output,result,sizeof result);return output;
}
}
namespace engine::math {
void* Matrix_Perspective_Fov_RH(void* output,float fov,float aspect,float near_plane,float far_plane) noexcept {
    const float y=1.0f/std::tan(fov*0.5f),x=y/aspect,z=far_plane/(near_plane-far_plane);
    const float result[16]={x,0,0,0,0,y,0,0,0,0,z,-1,0,0,near_plane*z,0};
    std::memcpy(output,result,sizeof result);return output;
}
void* Matrix_Ortho_RH(void* output,float width,float height,float near_plane,float far_plane) noexcept {
    const float z=1.0f/(near_plane-far_plane);
    const float result[16]={2.0f/width,0,0,0,0,2.0f/height,0,0,0,0,z,0,0,0,near_plane*z,1};
    std::memcpy(output,result,sizeof result);return output;
}
}
