#include "game/render/render_target.hpp"
#include "game/render/texture.hpp"
#include "game/foundation/memory.hpp"
#include "core/hook.hpp"
#include <new>
#include <memory>
#include <wrl/client.h>
namespace g=engine::graphics;
namespace {
template<class T> T* Complete(void* resource){return reinterpret_cast<T*>(static_cast<unsigned char*>(resource)-0x20);}
template<class T> void* Delete(void* self,std::uint32_t flags){auto* p=static_cast<T*>(self);p->T::~T();if(flags&1)foundation::Deallocate(self);return self;}
template<class T,std::size_t Offset> void* Delete_Secondary(void* self,std::uint32_t flags){return Delete<T>(static_cast<unsigned char*>(self)-Offset,flags);}
void* Delete_Base(void* self,std::uint32_t flags){reinterpret_cast<MultiLinkedListMember*>(static_cast<unsigned char*>(self)+0x10)->~MultiLinkedListMember();static_cast<RefCountClass*>(self)->~RefCountClass();if(flags&1)foundation::Deallocate(self);return self;}
void* Delete_Base_Secondary(void* self,std::uint32_t flags){return Delete_Base(static_cast<unsigned char*>(self)-0x10,flags);}
bool Restore_Target(void* self){return SUCCEEDED(Complete<alD3dRenderTarget>(self)->Recreate());}
void Release_Target(void* self){static_cast<alD3dRenderTarget*>(self)->Release_GPU();}
std::uint64_t Ready_Forward(void* self,std::uint64_t,std::uint64_t,std::uint64_t){return g::Render_Target_Ready(self);}
}
REIMPL_REPLACE(0x140198760,(Delete_Secondary<alD3dRenderTarget,0x10>));
REIMPL_REPLACE(0x14019876c,(Delete_Secondary<alD3dRenderTarget,0x20>));
REIMPL_REPLACE(0x140198d28,(Delete_Secondary<alD3dDepthBuffer,0x10>));
REIMPL_REPLACE(0x140198d34,(Delete_Secondary<alD3dDepthBuffer,0x20>));
REIMPL_REPLACE(0x140198778,Delete_Base_Secondary);
REIMPL_REPLACE(0x140198840,Delete_Base);
REIMPL_REPLACE(0x140198400,g::Render_Target_Ready);
REIMPL_REPLACE(0x14013d2c0,Ready_Forward);
REIMPL_REPLACE(0x140198210,Release_Target);
REIMPL_REPLACE(0x140198430,Restore_Target);
namespace engine::graphics {
template<class T> void* Create_Sized(std::int32_t width,std::int32_t height,std::uint32_t format){
    T* object=nullptr;try{object=new T;}catch(const std::bad_alloc&){return nullptr;}
    std::unique_ptr<T> owned(object);object->Width=width;object->Height=height;object->ScaleX=object->ScaleY=1;object->Format=format;
    if(FAILED(object->Recreate()))return nullptr;return owned.release();
}
void* Create_Render_Target(std::int32_t width,std::int32_t height){return Create_Sized<alD3dRenderTarget>(width,height,D3DFMT_A8R8G8B8);}
void* Create_Depth_Buffer(std::int32_t width,std::int32_t height){return Create_Sized<alD3dDepthBuffer>(width,height,D3DFMT_D24S8);}
}
REIMPL_REPLACE(0x14013d060,g::Create_Render_Target);
REIMPL_REPLACE(0x14013d180,g::Create_Depth_Buffer);
namespace leaf {
void* Construct_D3dRenderTarget(void* self){return ::new(self) alD3dRenderTarget;}
REIMPL_REPLACE(0x140197f80,leaf::Construct_D3dRenderTarget);
void* Construct_D3dDepthBuffer(void* self){return ::new(self) alD3dDepthBuffer;}
REIMPL_REPLACE(0x140198890,leaf::Construct_D3dDepthBuffer);
void* alD3dRenderTarget_Delete_MN(void* self,std::uint32_t flags){return Delete<alD3dRenderTarget>(self,flags);}
REIMPL_REPLACE(0x140198790,leaf::alD3dRenderTarget_Delete_MN);
void* alD3dDepthBuffer_Delete_ME(void* self,std::uint32_t flags){return Delete<alD3dDepthBuffer>(self,flags);}
REIMPL_REPLACE(0x140198d40,leaf::alD3dDepthBuffer_Delete_ME);
void* alD3dRenderTarget_Destroy_OS(void* self){static_cast<alD3dRenderTarget*>(self)->~alD3dRenderTarget();return *static_cast<void**>(self);}
REIMPL_REPLACE(0x140198020,leaf::alD3dRenderTarget_Destroy_OS);
void* alD3dDepthBuffer_Destroy_NA(void* self){static_cast<alD3dDepthBuffer*>(self)->~alD3dDepthBuffer();return *static_cast<void**>(self);}
REIMPL_REPLACE(0x140198930,leaf::alD3dDepthBuffer_Destroy_NA);
std::uint32_t Recreate_Render_Target_PU(void* self){return static_cast<alD3dRenderTarget*>(self)->Recreate();}
REIMPL_REPLACE(0x140198540,leaf::Recreate_Render_Target_PU);
std::uint32_t Create_Depth_Surface_PS(void* self){return static_cast<alD3dDepthBuffer*>(self)->Recreate();}
REIMPL_REPLACE(0x140198c00,leaf::Create_Depth_Surface_PS);
std::uint64_t Set_Params_A_Tail_Call(void* self,std::uint64_t w,std::uint64_t h,std::uint64_t format){auto* p=static_cast<alD3dRenderTarget*>(self);p->Mode=1;p->ScaleX=p->ScaleY=1;p->Width=static_cast<std::int32_t>(w);p->Height=static_cast<std::int32_t>(h);p->Format=static_cast<std::uint32_t>(format);return static_cast<std::uint32_t>(p->Recreate());}
REIMPL_REPLACE(0x1401981b0,leaf::Set_Params_A_Tail_Call);
std::uint64_t Set_Params_B_Tail_Call(void* self,std::uint64_t w,std::uint64_t h,std::uint64_t format){auto* p=static_cast<alD3dDepthBuffer*>(self);p->Absolute=1;p->ScaleX=p->ScaleY=1;p->Width=static_cast<std::int32_t>(w);p->Height=static_cast<std::int32_t>(h);p->Format=static_cast<std::uint32_t>(format);return static_cast<std::uint32_t>(p->Recreate());}
REIMPL_REPLACE(0x140198aa0,leaf::Set_Params_B_Tail_Call);
std::uint32_t Set_Square_Render_Target_QP(void* self,std::uint32_t size,std::uint32_t format){auto* p=static_cast<alD3dRenderTarget*>(self);p->Mode=2;p->ScaleX=p->ScaleY=1;p->Width=p->Height=static_cast<std::int32_t>(size);p->Format=format;return p->Recreate();}
REIMPL_REPLACE(0x1401981e0,leaf::Set_Square_Render_Target_QP);
std::uint32_t Set_Render_Target_Scale_PY(void* self,float x,float y,std::uint32_t format){auto* p=static_cast<alD3dRenderTarget*>(self);p->Mode=0;p->ScaleX=x;p->ScaleY=y;p->Format=format;return p->Recreate();}
REIMPL_REPLACE(0x1401980c0,leaf::Set_Render_Target_Scale_PY);
std::uint32_t Set_Depth_Buffer_Scale_PY(void* self,float x,float y,std::uint32_t format){auto* p=static_cast<alD3dDepthBuffer*>(self);p->Absolute=0;p->ScaleX=x;p->ScaleY=y;p->Format=format;return p->Recreate();}
REIMPL_REPLACE(0x1401989b0,leaf::Set_Depth_Buffer_Scale_PY);
std::uint32_t Bind_Render_Target_PY(void* self,std::int32_t index,std::uint32_t face){return static_cast<alD3dRenderTarget*>(self)->Bind(index,face);}
REIMPL_REPLACE(0x140198260,leaf::Bind_Render_Target_PY);
std::int32_t Release_Render_Target_OP(void* self){return static_cast<alD3dRenderTarget*>(self)->Unbind();}
REIMPL_REPLACE(0x140198320,leaf::Release_Render_Target_OP);
std::uint32_t Bind_Depth_Buffer_OS(void* self){return static_cast<alD3dDepthBuffer*>(self)->Bind();}
REIMPL_REPLACE(0x140198b00,leaf::Bind_Depth_Buffer_OS);
std::int32_t Release_Depth_Surface_OP(void* self){return static_cast<alD3dDepthBuffer*>(self)->Unbind();}
REIMPL_REPLACE(0x140198b60,leaf::Release_Depth_Surface_OP);
std::uint32_t Release_Depth_Surface_LZ(void* self){return static_cast<alD3dDepthBuffer*>(self)->Release_GPU();}
REIMPL_REPLACE(0x140198ad0,leaf::Release_Depth_Surface_LZ);
void* Get_Render_Target_Surface_PS(void* self,std::uint32_t face){return static_cast<alD3dRenderTarget*>(self)->Get_Surface(face);}
REIMPL_REPLACE(0x1401984c0,leaf::Get_Render_Target_Surface_PS);
void* Get_Pointer_Table_Entry_140a70560(std::int32_t index){return index>=0 && index<4?g::Active_Target_Storage()[index]:nullptr;}
REIMPL_REPLACE(0x1401984a0,leaf::Get_Pointer_Table_Entry_140a70560);
bool DepthBuffer_Create_Secondary_QW(void* self){return SUCCEEDED(Complete<alD3dDepthBuffer>(self)->Recreate());}
REIMPL_REPLACE(0x140198bb0,leaf::DepthBuffer_Create_Secondary_QW);
std::uintptr_t Get_Render_Interface_RV(void* self,std::uintptr_t,std::uintptr_t,std::uintptr_t){auto* p=static_cast<alD3dRenderTarget*>(self);return reinterpret_cast<std::uintptr_t>(p->Texture?p->Texture->Native_Texture():nullptr);}
REIMPL_REPLACE(0x140198410,leaf::Get_Render_Interface_RV);
std::uint32_t Copy_Render_Target_To_Back_Buffer_PY(void* self,std::uint32_t face){
    // Recovered direction is back buffer -> target, despite this historical name.
    if(!g::Device())return static_cast<std::uint32_t>(D3DERR_INVALIDCALL);Microsoft::WRL::ComPtr<IDirect3DSurface9> back,surface;surface.Attach(static_cast<alD3dRenderTarget*>(self)->Get_Surface(face));if(!surface)return static_cast<std::uint32_t>(E_FAIL);
    auto status=g::Device()->GetBackBuffer(0,0,D3DBACKBUFFER_TYPE_MONO,&back);if(FAILED(status))return status;return g::Device()->StretchRect(back.Get(),nullptr,surface.Get(),nullptr,D3DTEXF_POINT);
}
REIMPL_REPLACE(0x140198380,leaf::Copy_Render_Target_To_Back_Buffer_PY);
void* Create_Render_Target_QD(float x,float y){alD3dRenderTarget* p=nullptr;try{p=new alD3dRenderTarget;}catch(const std::bad_alloc&){return nullptr;}std::unique_ptr<alD3dRenderTarget> owned(p);if(FAILED(Set_Render_Target_Scale_PY(p,x,y,D3DFMT_A8R8G8B8)))return nullptr;return owned.release();}
REIMPL_REPLACE(0x14013d0c0,leaf::Create_Render_Target_QD);
void* Create_Depth_Buffer_QD(float x,float y){alD3dDepthBuffer* p=nullptr;try{p=new alD3dDepthBuffer;}catch(const std::bad_alloc&){return nullptr;}std::unique_ptr<alD3dDepthBuffer> owned(p);if(FAILED(Set_Depth_Buffer_Scale_PY(p,x,y,D3DFMT_D24S8)))return nullptr;return owned.release();}
REIMPL_REPLACE(0x14013d1e0,leaf::Create_Depth_Buffer_QD);
}
namespace leaf_dw {
bool alD3dRenderTarget_Release_Objects_Return_True(void* self){return SUCCEEDED(Complete<alD3dRenderTarget>(self)->Release_GPU());}
REIMPL_REPLACE(0x140198450,leaf_dw::alD3dRenderTarget_Release_Objects_Return_True);
bool alD3dDepthBuffer_Release_Object_18_Return_True(void* self){return SUCCEEDED(Complete<alD3dDepthBuffer>(self)->Release_GPU());}
REIMPL_REPLACE(0x140198bd0,leaf_dw::alD3dDepthBuffer_Release_Object_18_Return_True);
}
namespace engine::graphics {
void* Create_Depth_Buffer_Format(std::int32_t width,std::int32_t height,std::uint32_t format){return Create_Sized<alD3dDepthBuffer>(width,height,format);}
void* Create_Relative_Render_Target(float x,float y){return leaf::Create_Render_Target_QD(x,y);}
void* Create_Cube_Render_Target(std::int32_t size){alD3dRenderTarget* p=nullptr;try{p=new alD3dRenderTarget;}catch(const std::bad_alloc&){return nullptr;}std::unique_ptr<alD3dRenderTarget> owned(p);if(FAILED(leaf::Set_Square_Render_Target_QP(p,size,D3DFMT_A8R8G8B8)))return nullptr;return owned.release();}
}
REIMPL_REPLACE(0x14013d130,g::Create_Cube_Render_Target);
