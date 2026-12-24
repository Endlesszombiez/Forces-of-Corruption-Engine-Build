#include "game/render/render_target.hpp"
#include "game/render/texture.hpp"
#include "game/render/callback_queue.hpp"
#include "game/render/render_thread.hpp"
#include "game/foundation/allocator.hpp"
#include "core/hook.hpp"
#include <algorithm>
#include <array>
#include <new>
#include <stdexcept>
#include <vector>
#include <wrl/client.h>
#include <xmmintrin.h>
using Microsoft::WRL::ComPtr;
namespace g=engine::graphics;
namespace {
template<class T> using Stack=std::vector<T*,foundation::Allocator<T*>>;
struct Binding_Owner {void* Targets[4]{};void* Depth=nullptr;std::array<Stack<alD3dRenderTarget>,4> TargetStacks;Stack<alD3dDepthBuffer> DepthStack;};
Binding_Owner& Bindings(){static Binding_Owner owner;return owner;}
template<class T,class Apply> HRESULT Unbind_From(Stack<T>& stack,T* self,void*& active,Apply apply,bool force=false) {
    auto it=std::find(stack.begin(),stack.end(),self);
    if(it==stack.end())return S_OK;
    HRESULT status=S_OK;
    if(it+1==stack.end()) {
        status=apply(self->Saved);
        if(FAILED(status) && !force)return status;
        if(self->Saved)self->Saved->Release();self->Saved=nullptr;
    } else {
        // Remove a lower binding without disturbing the currently bound surface.
        auto* next=*(it+1);if(next->Saved)next->Saved->Release();next->Saved=self->Saved;self->Saved=nullptr;
    }
    stack.erase(it);active=stack.empty()?nullptr:stack.back();
    if(stack.empty())Stack<T>().swap(stack);
    return status;
}
HRESULT Target_Unbind(alD3dRenderTarget* self,bool force=false) {
    if(self->Index<0 || self->Index>=4)return D3DERR_INVALIDCALL;
    return Unbind_From(Bindings().TargetStacks[self->Index],self,Bindings().Targets[self->Index],
        [self](IDirect3DSurface9* saved){return g::Device()?g::Device()->SetRenderTarget(self->Index,saved):D3DERR_INVALIDCALL;},force);
}
HRESULT Depth_Unbind(alD3dDepthBuffer* self,bool force=false) {
    return Unbind_From(Bindings().DepthStack,self,Bindings().Depth,
        [](IDirect3DSurface9* saved){return g::Device()?g::Device()->SetDepthStencilSurface(saved):D3DERR_INVALIDCALL;},force);
}
template<class T> T* Complete(void* resource){return reinterpret_cast<T*>(static_cast<unsigned char*>(resource)-0x20);}
template<class T> void* Resource_Delete(void* resource,std::uint64_t flags){auto* object=Complete<T>(resource);object->Release_GPU();object->T::~T();if(flags&1)foundation::Deallocate(object);return object;}
template<class T> std::uint8_t Resource_Check(void* resource){return SUCCEEDED(Complete<T>(resource)->Release_GPU());}
template<class T> bool Resource_Restore(void* resource){return SUCCEEDED(Complete<T>(resource)->Recreate());}
const g::Resource_Methods target_methods={Resource_Delete<alD3dRenderTarget>,Resource_Check<alD3dRenderTarget>,Resource_Restore<alD3dRenderTarget>};
const g::Resource_Methods depth_methods={Resource_Delete<alD3dDepthBuffer>,Resource_Check<alD3dDepthBuffer>,Resource_Restore<alD3dDepthBuffer>};
HRESULT Relative_Size(float x,float y,std::int32_t& width,std::int32_t& height) {
    if(!g::Device())return D3DERR_INVALIDCALL;
    ComPtr<IDirect3DSurface9> back;D3DSURFACE_DESC desc{};
    auto status=g::Device()->GetBackBuffer(0,0,D3DBACKBUFFER_TYPE_MONO,&back);if(FAILED(status))return status;
    status=back->GetDesc(&desc);if(FAILED(status))return status;
    width=_mm_cvttss_si32(_mm_set_ss(static_cast<float>(desc.Width)*x));
    height=_mm_cvttss_si32(_mm_set_ss(static_cast<float>(desc.Height)*y));return S_OK;
}
}
void* alRenderTarget::operator new(std::size_t n){return foundation::Allocate(n);}
void alRenderTarget::operator delete(void* p) noexcept{foundation::Deallocate(p);}
void* alDepthBuffer::operator new(std::size_t n){return foundation::Allocate(n);}
void alDepthBuffer::operator delete(void* p) noexcept{foundation::Deallocate(p);}
alD3dRenderTarget::alD3dRenderTarget():Texture(nullptr),Saved(nullptr),Index(0),Mode(1),Width(0),Height(0),ScaleX(0),ScaleY(0),Format(D3DFMT_A8R8G8B8),Generation(0) {
    leaf::Construct_D3dResource_Linked(&Resource);Resource.Methods=&target_methods;
}
alD3dDepthBuffer::alD3dDepthBuffer():Surface(nullptr),Saved(nullptr),Absolute(1),Width(0),Height(0),ScaleX(1),ScaleY(1),Format(D3DFMT_D24S8) {
    leaf::Construct_D3dResource_Linked(&Resource);Resource.Methods=&depth_methods;
}
alD3dRenderTarget::~alD3dRenderTarget(){Target_Unbind(this,true);if(Texture){Texture->Release();Texture=nullptr;}g::Unlink_Resource(&Resource);}
alD3dDepthBuffer::~alD3dDepthBuffer(){Depth_Unbind(this,true);if(Surface){Surface->Release();Surface=nullptr;}g::Unlink_Resource(&Resource);}
void alD3dRenderTarget::Destroy(){try{if(g::Render_Thread_Id()!=0 && !g::Is_Render_Thread()){g::Enqueue_After(+[](void* self){static_cast<alD3dRenderTarget*>(self)->Destroy();},this);return;}if(FAILED(Release_GPU()))throw std::runtime_error("Cannot restore render target before destruction");}catch(...){if(!RefCount)RefCount=1;throw;}delete this;}
void alD3dDepthBuffer::Destroy(){try{if(g::Render_Thread_Id()!=0 && !g::Is_Render_Thread()){g::Enqueue_After(+[](void* self){static_cast<alD3dDepthBuffer*>(self)->Destroy();},this);return;}if(FAILED(Release_GPU()))throw std::runtime_error("Cannot restore depth surface before destruction");}catch(...){if(!RefCount)RefCount=1;throw;}delete this;}
HRESULT alD3dRenderTarget::Unbind(){return Target_Unbind(this);}
HRESULT alD3dDepthBuffer::Unbind(){return Depth_Unbind(this);}
HRESULT alD3dRenderTarget::Release_GPU(){auto status=Unbind();if(FAILED(status))return status;if(Texture){try{Texture->Release();}catch(...){Texture->AddRef();throw;}Texture=nullptr;}return S_OK;}
HRESULT alD3dDepthBuffer::Release_GPU(){auto status=Unbind();if(FAILED(status))return status;if(Surface){Surface->Release();Surface=nullptr;}return S_OK;}
HRESULT alD3dRenderTarget::Recreate(){
    auto status=Release_GPU();if(FAILED(status))return status;if(!g::Device())return D3DERR_INVALIDCALL;
    if(Mode==0){status=Relative_Size(ScaleX,ScaleY,Width,Height);if(FAILED(status))return status;}
    if(Width<=0 || Height<=0)return D3DERR_INVALIDCALL;
    try {
        if(Mode==2){ComPtr<IDirect3DCubeTexture9> raw;status=g::Device()->CreateCubeTexture(Width,1,D3DUSAGE_RENDERTARGET,static_cast<D3DFORMAT>(Format),D3DPOOL_DEFAULT,&raw,nullptr);if(FAILED(status))return E_FAIL;Texture=new alD3dTextureCube(raw.Get());}
        else {ComPtr<IDirect3DTexture9> raw;status=g::Device()->CreateTexture(Width,Height,1,D3DUSAGE_RENDERTARGET,static_cast<D3DFORMAT>(Format),D3DPOOL_DEFAULT,&raw,nullptr);if(FAILED(status))return E_FAIL;Texture=new alD3dTexture2D(raw.Get());}
    }catch(const std::bad_alloc&){return E_OUTOFMEMORY;}
    Texture->AddRef();++Generation;return S_OK;
}
HRESULT alD3dDepthBuffer::Recreate(){
    auto status=Release_GPU();if(FAILED(status))return status;if(!g::Device())return D3DERR_INVALIDCALL;
    if(!Absolute){status=Relative_Size(ScaleX,ScaleY,Width,Height);if(FAILED(status))return status;}
    if(Width<=0 || Height<=0)return D3DERR_INVALIDCALL;
    status=g::Device()->CreateDepthStencilSurface(Width,Height,static_cast<D3DFORMAT>(Format),D3DMULTISAMPLE_NONE,0,FALSE,&Surface,nullptr);
    if(FAILED(status)){if(Surface)Surface->Release();Surface=nullptr;return E_FAIL;}return S_OK;
}
IDirect3DSurface9* alD3dRenderTarget::Get_Surface(std::uint32_t face) const {
    if(!Texture)return nullptr;auto* native=Texture->Native_Texture();if(!native)return nullptr;
    IDirect3DSurface9* surface=nullptr;
    if(Mode==2)static_cast<IDirect3DCubeTexture9*>(native)->GetCubeMapSurface(static_cast<D3DCUBEMAP_FACES>(face),0,&surface);
    else static_cast<IDirect3DTexture9*>(native)->GetSurfaceLevel(0,&surface);
    return surface;
}
HRESULT alD3dRenderTarget::Bind(std::int32_t index,std::uint32_t face){
    if(!g::Device() || index<0 || index>=4)return D3DERR_INVALIDCALL;
    for(unsigned i=0;i<4;++i){auto& stack=Bindings().TargetStacks[i];if(std::find(stack.begin(),stack.end(),this)!=stack.end()){
        if(i!=static_cast<unsigned>(index)){auto status=Unbind();return FAILED(status)?status:Bind(index,face);}
        ComPtr<IDirect3DSurface9> surface,saved;surface.Attach(Get_Surface(face));if(!surface)return E_FAIL;
        if(stack.back()==this)return g::Device()->SetRenderTarget(index,surface.Get());
        auto status=g::Device()->GetRenderTarget(index,&saved);if(FAILED(status))return status;
        status=g::Device()->SetRenderTarget(index,surface.Get());if(FAILED(status))return status;
        // Promote the existing lower binding. Erase then append cannot allocate.
        Target_Unbind(this);stack.push_back(this);Saved=saved.Detach();Bindings().Targets[index]=this;return status;
    }}
    ComPtr<IDirect3DSurface9> surface,saved;surface.Attach(Get_Surface(face));if(!surface)return E_FAIL;
    auto status=g::Device()->GetRenderTarget(index,&saved);if(FAILED(status) && status!=D3DERR_NOTFOUND)return E_FAIL;
    auto& stack=Bindings().TargetStacks[index];try{stack.push_back(this);}catch(const std::bad_alloc&){return E_OUTOFMEMORY;}
    status=g::Device()->SetRenderTarget(index,surface.Get());if(FAILED(status)){stack.pop_back();if(stack.empty())Stack<alD3dRenderTarget>().swap(stack);return status;}
    Saved=saved.Detach();Index=index;Bindings().Targets[index]=this;return status;
}
HRESULT alD3dDepthBuffer::Bind(){
    if(!g::Device() || !Surface)return D3DERR_INVALIDCALL;
    auto it=std::find(Bindings().DepthStack.begin(),Bindings().DepthStack.end(),this);
    if(it!=Bindings().DepthStack.end()){
        if(Bindings().DepthStack.back()==this)return S_OK;
        ComPtr<IDirect3DSurface9> saved;auto status=g::Device()->GetDepthStencilSurface(&saved);if(FAILED(status))return status;
        status=g::Device()->SetDepthStencilSurface(Surface);if(FAILED(status))return E_FAIL;
        Depth_Unbind(this);Bindings().DepthStack.push_back(this);Saved=saved.Detach();Bindings().Depth=this;return S_OK;
    }
    ComPtr<IDirect3DSurface9> saved;auto status=g::Device()->GetDepthStencilSurface(&saved);if(FAILED(status) && status!=D3DERR_NOTFOUND)return E_FAIL;
    try{Bindings().DepthStack.push_back(this);}catch(const std::bad_alloc&){return E_OUTOFMEMORY;}
    status=g::Device()->SetDepthStencilSurface(Surface);if(FAILED(status)){Bindings().DepthStack.pop_back();if(Bindings().DepthStack.empty())Stack<alD3dDepthBuffer>().swap(Bindings().DepthStack);return E_FAIL;}
    Saved=saved.Detach();Bindings().Depth=this;return S_OK;
}
namespace engine::graphics {
void** Active_Target_Storage() noexcept{return Bindings().Targets;}
void** Active_Depth_Storage() noexcept{return &Bindings().Depth;}
bool Render_Target_Ready(void* self) noexcept{return self && static_cast<alD3dRenderTarget*>(self)->Texture;}
}

namespace engine::graphics {
std::int32_t Set_Window_Surface(IDirect3DSurface9* surface){
    if(!Device() || !surface)return D3DERR_INVALIDCALL;
    auto& stack=Bindings().TargetStacks[0];
    if(stack.empty())return Device()->SetRenderTarget(0,surface);
    surface->AddRef();auto* old=stack.front()->Saved;stack.front()->Saved=surface;
    if(old)old->Release();return S_OK;
}
}

namespace engine::graphics {void Prime_Target_Bindings(){(void)Bindings();}}
