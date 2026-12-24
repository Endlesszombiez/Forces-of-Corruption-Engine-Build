#include "core/hook.hpp"
#include "game/render/transform_state.hpp"
#include "game/render/device_cache.hpp"
#include "game/render/window_state.hpp"
#include "game/render/device.hpp"
#include "game/anim/matrix_math.hpp"
#include "game/leaf/leaf_gd/leaf_api_gd.hpp"
#include "game/leaf/leaf_kp/leaf_api_kp.hpp"
#include "game/leaf/leaf_ct/leaf_api_ct.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include <cmath>
#include <cstdint>
#include <cstddef>
#include <xmmintrin.h>
namespace {
struct CameraState {
    std::uint8_t Dirty0,Pad01,Dirty2,Pad03[2],Dirty5[5]; std::uint8_t Pad0A[2];
    std::uint8_t Pad0C[0x0c]; float EyeX; std::uint8_t Pad1C[0x0c]; float EyeY;
    std::uint8_t Pad2C[0x0c]; float EyeZ,Near,Far,NearScale; std::uint8_t Pad48[8];
    std::int32_t Projection; float Fov,Aspect,Left,Right,Bottom,Top;
    std::uint8_t Clip; std::uint8_t Pad6D[0x23]; float Basis[12];
};
static_assert(offsetof(CameraState,Dirty0)==0); static_assert(offsetof(CameraState,Dirty2)==2); static_assert(offsetof(CameraState,Dirty5)==5);
static_assert(offsetof(CameraState,EyeX)==0x18); static_assert(offsetof(CameraState,EyeY)==0x28); static_assert(offsetof(CameraState,EyeZ)==0x38);
static_assert(offsetof(CameraState,Near)==0x3c); static_assert(offsetof(CameraState,Far)==0x40); static_assert(offsetof(CameraState,NearScale)==0x44);
static_assert(offsetof(CameraState,Projection)==0x50); static_assert(offsetof(CameraState,Fov)==0x54); static_assert(offsetof(CameraState,Aspect)==0x58);
static_assert(offsetof(CameraState,Left)==0x5c); static_assert(offsetof(CameraState,Right)==0x60); static_assert(offsetof(CameraState,Bottom)==0x64);
static_assert(offsetof(CameraState,Top)==0x68); static_assert(offsetof(CameraState,Clip)==0x6c); static_assert(offsetof(CameraState,Basis)==0x90);
struct CameraViewport { std::uint8_t Pad[0x74]; float Left,Top,Right,Bottom; };
static_assert(offsetof(CameraViewport,Left)==0x74); static_assert(offsetof(CameraViewport,Top)==0x78); static_assert(offsetof(CameraViewport,Right)==0x7c); static_assert(offsetof(CameraViewport,Bottom)==0x80);

struct ViewCopy {
    std::uint32_t First[24];
    std::uint8_t Enabled;
    std::uint8_t Pad_61[0x3];
    std::uint32_t Second[36];
    std::uint32_t PlanesA[66];
    std::uint32_t PlanesB[66];
};
static_assert(offsetof(ViewCopy,First)==0x0);
static_assert(offsetof(ViewCopy,Enabled)==0x60);
static_assert(offsetof(ViewCopy,Second)==0x64);
static_assert(offsetof(ViewCopy,PlanesA)==0xf4);
static_assert(offsetof(ViewCopy,PlanesB)==0x1fc);
struct DwordRecord {std::uint32_t Values[66];};
struct BasisRow {float X,Y,Z,Translation;};
struct BasisTransform {BasisRow Rows[3];};
struct RenderTarget {std::uint8_t Prefix[0x50];std::uint32_t Width,Height;};
struct WindowState {std::uintptr_t Window;std::uint8_t Gap08[0x18];std::uint32_t Left,Top,Right,Bottom;};
using Render_Window_LL=WindowState;
using Word=std::uint64_t;
}
namespace leaf {
void* Assign_Dword_Record_KU(void* destination, const void* source) {
    auto* dst = static_cast<DwordRecord*>(destination);
    auto* src = static_cast<const DwordRecord*>(source);
    // Forward element assignment preserves the original's overlapping-copy behavior.
    for (unsigned i = 0; i != 66; ++i) dst->Values[i] = src->Values[i];
    return destination;
}
REIMPL_REPLACE(0x140130720, leaf::Assign_Dword_Record_KU);
void* Copy_View_State_QI(void* destination,const void* source) {
    auto* out=static_cast<ViewCopy*>(destination); auto* in=static_cast<const ViewCopy*>(source);
    for(int i=0;i<24;++i) out->First[i]=in->First[i]; out->Enabled=in->Enabled;
    for(int i=0;i<36;++i) out->Second[i]=in->Second[i];
    Assign_Dword_Record_KU(out->PlanesA,in->PlanesA); Assign_Dword_Record_KU(out->PlanesB,in->PlanesB); return destination;
}
REIMPL_REPLACE(0x140140510,leaf::Copy_View_State_QI);
bool Has_Negative_Basis_Determinant(void* self) {
    const auto* transform = static_cast<const BasisTransform*>(self);
    const auto& a = transform->Rows[0];
    const auto& b = transform->Rows[1];
    const auto& c = transform->Rows[2];
    const float first = ((b.Y * c.Z - c.Y * b.Z) * a.X) + 0.0f;
    const float second = (b.X * c.Z - c.X * b.Z) * a.Y;
    const float third = (b.X * c.Y - c.X * b.Y) * a.Z;
    // The positive zero addition and subtraction order mirror SSE rounding.
    return (third + (first - second)) < 0.0f;
}
REIMPL_REPLACE(0x14022dd30, leaf::Has_Negative_Basis_Determinant);
Word Apply_Camera_State_QN(void* object) {
    auto* state=engine::graphics::Transform_Field<CameraState,0x0>();
    Copy_View_State_QI(engine::graphics::Transform_Field<void,0xc>(),object);
    const auto handedness=Has_Negative_Basis_Determinant(object);
    float* matrix=engine::graphics::Transform_Field<float,0x384>();
    // Transpose the four rows of the camera's 3x4 basis.
    matrix[0]=state->Basis[0]; matrix[2]=state->Basis[8]; matrix[1]=state->Basis[4];
    matrix[5]=state->Basis[5]; matrix[4]=state->Basis[1]; matrix[8]=state->Basis[2];
    matrix[6]=state->Basis[9]; matrix[10]=state->Basis[10]; matrix[9]=state->Basis[6];
    matrix[13]=state->Basis[7]; matrix[12]=state->Basis[3];
    float* eye=engine::graphics::Transform_Field<float,0x97c>(); eye[1]=state->EyeY;
    float nearPlane=state->Near; float farPlane=state->Far;
    const float shift=nearPlane*state->NearScale;
    *engine::graphics::Transform_Field<std::uint8_t,0x7b8>()=static_cast<std::uint8_t>(handedness);
    matrix[14]=state->Basis[11]; eye[0]=state->EyeX; nearPlane-=shift; farPlane-=shift; eye[2]=state->EyeZ;
    matrix[3]=0; matrix[7]=0; matrix[11]=0; matrix[15]=1; eye[3]=1;
    if(state->Projection==0) {
        const float tangent=std::tan(state->Fov*0.5f); // 1408007c0
        const float aspect=state->Aspect;
        const float angle=std::atan(((tangent+tangent)/aspect)*0.5f);
        engine::math::Matrix_Perspective_Fov_RH(engine::graphics::Transform_Field<void,0x3c4>(),angle+angle,aspect,nearPlane,farPlane);
        if(state->Clip) Apply_Oblique_Clip_Plane_KP(state);
    } else if(state->Projection==1) {
        engine::math::Matrix_Ortho_RH(engine::graphics::Transform_Field<void,0x3c4>(),state->Right-state->Left,state->Top-state->Bottom,nearPlane,farPlane);
    }
    state->Dirty0=1; state->Dirty2=1; for(auto& dirty:state->Dirty5) dirty=1;
    const auto* viewport=static_cast<CameraViewport*>(object);
    const float left=viewport->Left,top=viewport->Top,right=viewport->Right,bottom=viewport->Bottom;
    std::uint32_t width,height; Query_Render_Dimensions_CT(&width,&height);
    // CVTTSS2SI is 64-bit in the original, followed by low-dword stores.
    auto convert=[](float f) { return static_cast<DWORD>(_mm_cvttss_si64(_mm_set_ss(f))); };
    const float w=static_cast<float>(static_cast<std::int32_t>(width));
    const float h=static_cast<float>(static_cast<std::int32_t>(height));
    D3DVIEWPORT9 out; out.X=convert(w*left); out.Y=convert(h*top);
    out.Width=convert(w*right)-out.X; out.Height=convert(h*bottom)-out.Y; out.MinZ=0; out.MaxZ=1;
    // IDirect3DDevice9 slot 47 (+178) is SetViewport; getter 1401771a0.
    auto* device=engine::graphics::Device(); device->SetViewport(&out);
    // This helper returns either the AL getter value or SetRenderState's RAX.
    return leaf::Set_Mode_And_Notify_Global();
}
REIMPL_REPLACE(0x14017f1d0,leaf::Apply_Camera_State_QN);
void Query_Render_Dimensions_CT(std::uint32_t* width,std::uint32_t* height) {
    if(leaf::Get_Pointer_Table_Entry_140a70560(0)) {
        auto* target=static_cast<RenderTarget*>(leaf::Get_Pointer_Table_Entry_140a70560(0));
        if(width) *width=target->Width;
        if(height) *height=target->Height;
        return;
    }
    auto* window=*engine::graphics::Current_Window_Field<WindowState*>();
    if(*engine::graphics::Window_Main_Field<std::uintptr_t,0x0>()==window->Window) {
        if(width) *width=*engine::graphics::Presentation_Field<std::uint32_t,0x0>();
        if(height) *height=*engine::graphics::Presentation_Field<std::uint32_t,0x4>();
    } else if(*engine::graphics::Windowed_Field<std::uint8_t>()) {
        if(width) *width=window->Right-window->Left;
        if(height) *height=window->Bottom-window->Top;
    } else {
        if(width) *width=*engine::graphics::Fullscreen_Field<std::uint32_t,0x0>();
        if(height) *height=*engine::graphics::Fullscreen_Field<std::uint32_t,0x4>();
    }
}
REIMPL_REPLACE(0x1401784f0,Query_Render_Dimensions_CT);
void Get_Render_Dimensions_LL(std::uint32_t* width, std::uint32_t* height, std::uint32_t* depth) {
    if (*engine::graphics::Windowed_Field<std::uint8_t>()) {
        auto* window = *engine::graphics::Current_Window_Field<Render_Window_LL*>();
        if (width) *width = window->Right - window->Left;
        if (height) *height = window->Bottom - window->Top;
    } else {
        if (width) *width = *engine::graphics::Fullscreen_Field<std::uint32_t,0x0>();
        if (height) *height = *engine::graphics::Fullscreen_Field<std::uint32_t,0x4>();
        if (depth) *depth = *engine::graphics::Fullscreen_Field<std::uint32_t,0x8>();
    }
}
REIMPL_REPLACE(0x140178490, leaf::Get_Render_Dimensions_LL);
}

REIMPL_REPLACE(0x14013cf20,leaf::Get_Render_Dimensions_LL);
REIMPL_REPLACE(0x14013cf30,leaf::Query_Render_Dimensions_CT);
