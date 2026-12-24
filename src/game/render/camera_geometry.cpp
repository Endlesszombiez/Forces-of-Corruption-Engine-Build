#include "game/render/camera_geometry.hpp"
#include "game/render/transform_state.hpp"
#include "game/render/render_state.hpp"
#include "game/render/irradiance.hpp"
#include "game/anim/animation_math.hpp"
#include "game/leaf/leaf_e/leaf_e.hpp"
#include "core/hook.hpp"
#include <bit>
#include <cmath>
#include <cstring>
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/leaf/leaf_cn/leaf_api_cn.hpp"
#include "game/leaf/leaf_lq/leaf_api_lq.hpp"
#include "game/leaf/leaf_nh/leaf_api_nh.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_bi/leaf_api_bi.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_qn/leaf_api_qn.hpp"
#include "game/leaf/leaf_bk/leaf_api_bk.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
namespace leaf_fj {void Store_Float_Pair_And_Update(float,float);}
namespace {using Camera=engine::graphics::Camera_Geometry;using Frustum=engine::graphics::Camera_Frustum;struct Matrix{float Rows[4][4];};struct Transform{float Components[12];};float Sse_Min(float a,float b){return a<b?a:b;}float Sse_Max(float a,float b){return a>b?a:b;}}
namespace leaf {
void Make_Perspective_Matrix_CB(float* m,float fov,float aspect,float near_z,float far_z){
    for(int i=0;i<16;++i)m[i]=(i%5==0)?1.0f:0.0f;
    const float range=1.0f/(far_z-near_z);
    m[0]=1.0f/std::tan(fov*0.5f);
    const float tangent=std::tan(fov*0.5f);
    m[14]=-1.0f;m[15]=0.0f;
    m[5]=aspect/tangent;m[11]=-((far_z*2.0f)*near_z)*range;m[10]=-(near_z+far_z)*range;
}
}
REIMPL_REPLACE(0x140232220,leaf::Make_Perspective_Matrix_CB);
namespace leaf {
void Make_Orthographic_Matrix_CB(float* m,float left,float right,float bottom,float top,float near_z,float far_z){
    for(int i=0;i<16;++i)m[i]=(i%5==0)?1.0f:0.0f;
    const float x=1.0f/(right-left);m[3]=-(left+right)*x;
    const float y=1.0f/(top-bottom),z=1.0f/(far_z-near_z);
    m[0]=x*2.0f;m[7]=-(bottom+top)*y;m[5]=y*2.0f;m[11]=-(near_z+far_z)*z;m[10]=z*-2.0f;
}
}
REIMPL_REPLACE(0x140232370,leaf::Make_Orthographic_Matrix_CB);
namespace leaf {
void Plane_From_Three_Points_CN(float* result,const float* a,const float* b,const float* c) {
    const float by=b[1]-a[1], bz=b[2]-a[2], cy=c[1]-a[1], cz=c[2]-a[2], cx=c[0]-a[0], bx=b[0]-a[0];
    const float nx=by*cz-bz*cy, ny=bz*cx-bx*cz, nz=bx*cy-by*cx;
    result[0]=nx; result[1]=ny; result[2]=nz;
    const float squared=(ny*ny+nx*nx)+nz*nz;
    if(!(squared>0.0f)) { result[2]=1.0f; result[0]=0.0f; result[1]=0.0f; result[3]=a[2]; return; }
    normalize_constraint_vector(result);
    result[3]=(result[1]*a[1]+result[0]*a[0])+result[2]*a[2];
}
}
REIMPL_REPLACE(0x140153730,leaf::Plane_From_Three_Points_CN);
namespace leaf {
std::uint32_t Transform_Frustum_LQ(void* self,const float* corners) {
    auto* f=static_cast<Frustum*>(self);
    for(int i=0;i<8;++i) {
        const auto* p=corners+3*i;
        // The unrolled original reverses the first two products for selected
        // rows. Preserve the additions and reload inputs after each store.
        const auto& x=f->Transform[0]; const auto& y=f->Transform[1]; const auto& z=f->Transform[2];
        f->Corners[i][0]=((i%4==0 ? x[1]*p[1]+p[0]*x[0] : p[0]*x[0]+x[1]*p[1])+x[2]*p[2])+x[3];
        f->Corners[i][1]=((i%4==1 ? p[1]*y[1]+y[0]*p[0] : p[0]*y[0]+y[1]*p[1])+y[2]*p[2])+y[3];
        f->Corners[i][2]=((i%4==2 ? z[0]*p[0]+z[1]*p[1] : z[1]*p[1]+p[0]*z[0])+z[2]*p[2])+z[3];
    }
    const int indices[6][3]={{0,3,1},{4,7,6},{1,7,5},{0,6,2},{0,5,4},{2,7,3}};
    for(int i=0;i<6;++i) Plane_From_Three_Points_CN(f->Planes[i],f->Corners[indices[i][0]],f->Corners[indices[i][1]],f->Corners[indices[i][2]]);
    if(Has_Negative_Basis_Determinant(self)) for(auto& plane:f->Planes) for(auto& v:plane) v=-v;
    float minimum[3],maximum[3];
    for(int axis=0;axis<3;++axis) {
        minimum[axis]=Sse_Min(f->Corners[1][axis],f->Corners[0][axis]);
        maximum[axis]=Sse_Max(f->Corners[1][axis],f->Corners[0][axis]);
        for(int i=2;i<8;++i) {
            minimum[axis]=Sse_Min(f->Corners[i][axis],minimum[axis]);
            maximum[axis]=Sse_Max(f->Corners[i][axis],maximum[axis]);
        }
    }
    f->Center[0]=(maximum[0]+minimum[0])*0.5f;
    f->Extent[0]=std::fabs(maximum[0]-minimum[0]);
    f->Center[1]=(maximum[1]+minimum[1])*0.5f;
    f->Extent[1]=std::fabs(maximum[1]-minimum[1]);
    f->Center[2]=(maximum[2]+minimum[2])*0.5f;
    f->Extent[0]=f->Extent[0]*0.5f;
    const float zExtent=std::fabs(maximum[2]-minimum[2]); f->Extent[2]=zExtent;
    f->Extent[1]=f->Extent[1]*0.5f; f->Extent[2]=f->Extent[2]*0.5f;
    return std::bit_cast<std::uint32_t>(zExtent);
}
}
REIMPL_REPLACE(0x140233720,leaf::Transform_Frustum_LQ);
namespace leaf {
std::uint32_t Construct_Perspective_Frustum_NH(void* self, const void* transform, const float* first, const float* second, float near_distance, float far_distance) {
    auto* destination = static_cast<Transform*>(self); const auto* source = static_cast<const Transform*>(transform);
    for (unsigned i = 0; i != 12; ++i) destination->Components[i] = source->Components[i];
    if (near_distance > 0 && far_distance > 0) {
        near_distance = std::bit_cast<float>(std::bit_cast<std::uint32_t>(near_distance)^0x80000000u);
        far_distance = std::bit_cast<float>(std::bit_cast<std::uint32_t>(far_distance)^0x80000000u);
    }
    // Eight Vec3s fill the original stack interval rbp-0x29 .. rbp+0x37.
    const float corners[24] = {
        first[0]*near_distance, second[1]*near_distance, near_distance,
        second[0]*near_distance, second[1]*near_distance, near_distance,
        first[0]*near_distance, first[1]*near_distance, near_distance,
        second[0]*near_distance, first[1]*near_distance, near_distance,
        first[0]*far_distance, second[1]*far_distance, far_distance,
        second[0]*far_distance, second[1]*far_distance, far_distance,
        first[0]*far_distance, first[1]*far_distance, far_distance,
        second[0]*far_distance, first[1]*far_distance, far_distance
    };
    return Transform_Frustum_LQ(self, corners);
}
}
REIMPL_REPLACE(0x140232c50,leaf::Construct_Perspective_Frustum_NH);
namespace leaf {
std::uint32_t Build_Frustum_QJ(void* self,const std::uint32_t* matrix,const float* minimum,const float* maximum,float nearZ,float farZ) {
    auto* out=static_cast<std::uint32_t*>(self); for(int i=0;i<12;++i) out[i]=matrix[i];
    if(nearZ>0.0f && farZ>0.0f) { nearZ=-nearZ; farZ=-farZ; }
    float corners[24];
    corners[0]=minimum[0]; corners[12]=minimum[0]; corners[3]=maximum[0]; corners[15]=maximum[0];
    corners[6]=minimum[0]; corners[18]=minimum[0]; corners[9]=maximum[0]; corners[21]=maximum[0];
    corners[1]=maximum[1]; corners[13]=maximum[1]; corners[4]=maximum[1]; corners[16]=maximum[1];
    corners[7]=minimum[1]; corners[19]=minimum[1]; corners[10]=minimum[1]; corners[22]=minimum[1];
    for(int i=0;i<4;++i) { corners[3*i+2]=nearZ; corners[3*(i+4)+2]=farZ; }
    return Transform_Frustum_LQ(self,corners);
}
}
REIMPL_REPLACE(0x140232df0,leaf::Build_Frustum_QJ);
namespace leaf {
std::uint32_t Update_Camera_Frusta_QP(void* self) {
    auto* c=static_cast<Camera*>(self); float far=c->Far;
    // UCOMISS/JE also chooses the ordinary far plane for NaN.
    if(!std::isnan(c->FarOverride) && c->FarOverride!=-1.0f) far=c->FarOverride;
    float minimum[2],maximum[2];
    if(c->Orthographic==0) {
        const float tangent=std::tan(c->Fov*0.5f); // 0x1408007c0
        const float vertical=tangent/c->Aspect;
        minimum[0]=-tangent; minimum[1]=-vertical; maximum[0]=tangent; maximum[1]=vertical;
        Construct_Perspective_Frustum_NH(c->Frustum,c->Transform,minimum,maximum,c->Near,far);
        minimum[0]=-tangent; minimum[1]=-vertical; maximum[0]=tangent; maximum[1]=vertical;
        const auto result=Construct_Perspective_Frustum_NH(c->FullFrustum,c->Transform,minimum,maximum,c->Near,c->Far);
        if(c->HasClip) {
            for(unsigned i=0;i<4;++i)reinterpret_cast<std::int32_t*>(c->Frustum+0x30)[i]=c->Clip[i];
            for(unsigned i=0;i<4;++i)reinterpret_cast<std::int32_t*>(c->FullFrustum+0x30)[i]=c->Clip[i];
            // The original helper leaves its final copied dword in EAX.
            return static_cast<std::uint32_t>(c->Clip[3]);
        }
        return result;
    } else {
        minimum[0]=c->Left; minimum[1]=c->Bottom; maximum[0]=c->Right; maximum[1]=c->Top;
        Build_Frustum_QJ(c->Frustum,reinterpret_cast<const std::uint32_t*>(c->Transform),minimum,maximum,c->Near,far);
        minimum[0]=c->Left; minimum[1]=c->Bottom; maximum[0]=c->Right; maximum[1]=c->Top;
        return Build_Frustum_QJ(c->FullFrustum,reinterpret_cast<const std::uint32_t*>(c->Transform),minimum,maximum,c->Near,c->Far);
    }
}
}
REIMPL_REPLACE(0x1401417c0,leaf::Update_Camera_Frusta_QP);
namespace leaf {
void Invert_Matrix_QP(const void* input,void* output) {
    Matrix a; std::memcpy(&a,input,sizeof a); auto* inverse=static_cast<Matrix*>(output);
    const auto identity=[&] { for(int r=0;r<4;++r) for(int col=0;col<4;++col) inverse->Rows[r][col]=r==col?1.0f:0.0f; };
    identity();
    for(int pivot=0;pivot<4;++pivot) {
        int best=pivot;
        for(int r=pivot+1;r<4;++r) if(std::fabs(a.Rows[r][pivot])>std::fabs(a.Rows[best][pivot])) best=r;
        if(best!=pivot) {
            for(int col=0;col<4;++col) { const auto temp=a.Rows[pivot][col]; a.Rows[pivot][col]=a.Rows[best][col]; a.Rows[best][col]=temp; }
            for(int col=0;col<4;++col) { const auto temp=inverse->Rows[pivot][col]; inverse->Rows[pivot][col]=inverse->Rows[best][col]; inverse->Rows[best][col]=temp; }
        }
        if(a.Rows[pivot][pivot]==0.0f) { identity(); return; }
        const float reciprocal=1.0f/a.Rows[pivot][pivot];
        for(int col=0;col<4;++col) a.Rows[pivot][col]=reciprocal*a.Rows[pivot][col];
        for(int col=0;col<4;++col) inverse->Rows[pivot][col]=reciprocal*inverse->Rows[pivot][col];
        for(int r=0;r<4;++r) if(r!=pivot) {
            const float factor=a.Rows[r][pivot];
            // Keep multiplication and subtraction separate (the original uses MULSS/SUBSS).
            for(int col=0;col<4;++col) inverse->Rows[r][col]=inverse->Rows[r][col]-factor*inverse->Rows[pivot][col];
            for(int col=0;col<4;++col) a.Rows[r][col]=a.Rows[r][col]-factor*a.Rows[pivot][col];
        }
    }
}
}
REIMPL_REPLACE(0x1402324a0,leaf::Invert_Matrix_QP);
namespace leaf {
void Invert_Affine_Matrix_RC(const void* input, void* output) {
    // Rule 7: direct callers ignore RAX (e.g. 0x14012f8dd, 0x14013f9db, 0x140145c3c); no vtable/callback references.
    // Frame: input at rbp-0x29, output at rbp+0x17; both are full 4x4 matrices.
    alignas(16) float matrix[16]; alignas(16) float inverse[16];
    std::memcpy(matrix,input,0x30); matrix[12]=0; matrix[13]=0; matrix[14]=0; matrix[15]=1;
    Invert_Matrix_QP(matrix,inverse); std::memcpy(output,inverse,0x30);
}
}
REIMPL_REPLACE(0x14022d390,leaf::Invert_Affine_Matrix_RC);
namespace leaf {
void Apply_Camera_Range_TD(void* self) {
    auto* s=static_cast<Camera*>(self);
    Apply_Camera_State_QN(self);
    leaf_fj::Store_Float_Pair_And_Update(s->Near,s->Far);
    *engine::graphics::Basis_Dirty_Storage()=1;
}
}
REIMPL_REPLACE(0x14013d820,leaf::Apply_Camera_Range_TD);
namespace leaf {
void Update_Depth_Range_Coefficients() {
    const float far_depth = *engine::graphics::Lighting_Field<float,0x140a7032c>();
    const float near_depth = *engine::graphics::Lighting_Field<float,0x140a7036c>();
    // COMISS/JBE rejects unordered operands too. Constants verified in .rdata:
    // 0x14080080c=-1, 0x1407ffaf8=1, 0x14081b9ec=-2e-5, 0x1408007d8=3.
    if (far_depth > -1.0f && near_depth > -1.0f) {
        const float scale = 1.0f / (far_depth - near_depth);
        *engine::graphics::Lighting_Field<float,0x140a70138>() = scale;
        const float product = scale * near_depth;
        // XORPS flips the sign bit, including for zero and NaN.
        *engine::graphics::Lighting_Field<float,0x140a7013c>() = std::bit_cast<float>(std::bit_cast<std::uint32_t>(product) ^ 0x80000000u);
    } else {
        *engine::graphics::Lighting_Field<float,0x140a70138>() = -2.0e-5f;
        *engine::graphics::Lighting_Field<float,0x140a7013c>() = 3.0f;
    }
}
}
REIMPL_REPLACE(0x140197f10,leaf::Update_Depth_Range_Coefficients);
namespace leaf {
void Set_Default_View_TZ(){engine::graphics::Camera_Geometry camera{};engine::graphics::Initialize_Default_View(camera);Apply_Camera_Range_TD(&camera);constexpr std::uint32_t identity[12]={0x3f800000,0,0,0,0,0x3f800000,0,0,0,0,0x3f800000,0};Set_Matrix_And_Enable_SQ(identity);}
}
REIMPL_REPLACE(0x1401b1a00,leaf::Set_Default_View_TZ);
namespace leaf_fj {
void Store_Float_Pair_And_Update(float first, float second) {
    *engine::graphics::Lighting_Field<float,0x140a7032c>() = first;
    *engine::graphics::Lighting_Field<float,0x140a7036c>() = second;
    leaf::Update_Depth_Range_Coefficients();
}
}
REIMPL_REPLACE(0x140196bc0,leaf_fj::Store_Float_Pair_And_Update);
namespace engine::graphics {
void Update_Camera_Projection(Camera_Geometry& camera){
 const float span=camera.Near*camera.NearScale;
 if(camera.Orthographic==0)leaf::Make_Perspective_Matrix_CB(camera.Projection,camera.Fov,camera.Aspect,camera.Near-span,camera.Far-span);
 else if(camera.Orthographic==1)leaf::Make_Orthographic_Matrix_CB(camera.Projection,camera.Left,camera.Right,camera.Bottom,camera.Top,camera.Near-span,camera.Far-span);
}
void Initialize_Default_View(Camera_Geometry& camera){
 leaf::Construct_Float_Defaults_KJ(&camera);camera.Near=0.1f;camera.Far=1.1f;
 Update_Camera_Projection(camera);leaf::Update_Camera_Frusta_QP(&camera);
 constexpr float transform[12]={1,0,0,0,0,1,0,0,0,0,1,1};
 std::memcpy(camera.Transform,transform,sizeof transform);leaf::Invert_Affine_Matrix_RC(&camera,camera.Inverse);leaf::Update_Camera_Frusta_QP(&camera);
 camera.Left=-1;camera.Right=1;camera.Bottom=-1;camera.Top=1;camera.Orthographic=1;
 Update_Camera_Projection(camera);leaf::Update_Camera_Frusta_QP(&camera);
}
}
namespace leaf_e {void Dispatch_Box_Layout_By_Mode(ModeBox* p){engine::graphics::Update_Camera_Projection(*reinterpret_cast<engine::graphics::Camera_Geometry*>(p));}}
namespace leaf {void Dispatch_Box_Layout_By_Mode(void* p){engine::graphics::Update_Camera_Projection(*static_cast<engine::graphics::Camera_Geometry*>(p));}}
REIMPL_REPLACE(0x140141260,leaf::Dispatch_Box_Layout_By_Mode);

namespace engine::graphics {
std::uint32_t Classify_Frustum_Box(const void* planes,const void* box,std::uint32_t* mask) noexcept {
    struct BoxBV {float Center[3],Extent[3];};
    const auto Negate=[](float v){return std::bit_cast<float>(std::bit_cast<std::uint32_t>(v)^0x80000000U);};
    const auto* set=static_cast<const Camera_Frustum*>(planes);const auto* b=static_cast<const BoxBV*>(box);
    std::uint32_t combined=0;
    for(unsigned i=0;i<6;++i){
        const auto bit=1U<<i;
        if(*mask&bit){combined|=1;continue;} // Original cached-plane quirk.
        const auto& p=set->Planes[i];float e[3];
        for(unsigned j=0;j<3;++j)e[j]=std::bit_cast<float>((std::bit_cast<std::uint32_t>(p[j])&0x80000000U)|std::bit_cast<std::uint32_t>(b->Extent[j]));
        const float near_distance=((Negate(e[0])+b->Center[0])*p[0]+(Negate(e[1])+b->Center[1])*p[1])+(Negate(e[2])+b->Center[2])*p[2]-p[3];
        if(near_distance>1.0e-5f)return 1;
        const float far_distance=((e[0]+b->Center[0])*p[0]+(e[1]+b->Center[1])*p[1])+(e[2]+b->Center[2])*p[2]-p[3];
        if(far_distance < -1.0e-5f){*mask|=bit;combined|=2;}else combined|=8;
    }
    return combined==2 ? 2U:8U;
}
}
REIMPL_REPLACE(0x14020be80,engine::graphics::Classify_Frustum_Box);
