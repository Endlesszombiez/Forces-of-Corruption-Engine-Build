#include "effect_state_manager.hpp"
#include "primitive_program.hpp"
#include "mesh_submission.hpp"
#include "device_cache.hpp"
#include "render_state.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_mf/leaf_api_mf.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_lz/leaf_api_lz.hpp"
#include <new>
#include <utility>
namespace engine::graphics {
namespace {
constexpr GUID Manager_Iid{0x79aab587,0x6dbc,0x4fa7,{0x82,0xde,0x37,0xfa,0x17,0x81,0xc5,0xce}};
struct Owner {
    Effect_State_Manager* Value=nullptr;
    ~Owner(){if(Value)Value->Release();}
};
Owner& State(){static Owner owner;return owner;}
}
HRESULT Effect_State_Manager::QueryInterface(REFIID iid,void** output) noexcept {
    if(!output)return E_POINTER;*output=nullptr;
    if(iid!=IID_IUnknown && iid!=Manager_Iid)return E_NOINTERFACE;
    *output=this;AddRef();return S_OK;
}
ULONG Effect_State_Manager::AddRef() noexcept {return ++References;}
ULONG Effect_State_Manager::Release() noexcept {
    const auto remaining=--References;
    if(!remaining){this->~Effect_State_Manager();foundation::Deallocate_Sized(this,sizeof(*this));}
    return remaining;
}
HRESULT Effect_State_Manager::SetTransform(D3DTRANSFORMSTATETYPE state,const D3DMATRIX* value) noexcept {
    if (auto* program=programs::recording) program->Reject();
    return Device()?Device()->SetTransform(state,value):D3DERR_INVALIDCALL;}
HRESULT Effect_State_Manager::SetMaterial(const D3DMATERIAL9* value) noexcept {
    if (auto* program=programs::recording) program->Reject();
    return Device()?Device()->SetMaterial(value):D3DERR_INVALIDCALL;}
HRESULT Effect_State_Manager::SetLight(DWORD index,const D3DLIGHT9* value) noexcept {
    if (auto* program=programs::recording) program->Reject();
    return Device()?Device()->SetLight(index,value):D3DERR_INVALIDCALL;}
HRESULT Effect_State_Manager::LightEnable(DWORD index,BOOL enabled) noexcept {
    if (auto* program=programs::recording) program->Reject();
    return Device()?Device()->LightEnable(index,enabled):D3DERR_INVALIDCALL;}
// Preserve engine caches/counters and deferred vertex-float upload. Successful
// cached calls can return a pointer/residual register, so retain the recovered
// S_OK adapter contract after invoking those services.
HRESULT Effect_State_Manager::SetRenderState(D3DRENDERSTATETYPE state,DWORD value) noexcept {
    if (auto* program=programs::recording) program->Record(programs::Code::Render,state,value);
    if(!Device() || state<0 || state>255)return D3DERR_INVALIDCALL;engine::graphics::Set_Render_State(state,value);return S_OK;}
HRESULT Effect_State_Manager::SetTexture(DWORD stage,IDirect3DBaseTexture9* texture) noexcept {
    if (auto* program=programs::recording) program->Record(programs::Code::Texture,stage,0,0,texture);
    if((!submission::active && !Device()) || (stage>=16 && (stage<D3DDMAPSAMPLER || stage>D3DVERTEXTEXTURESAMPLER3)))return D3DERR_INVALIDCALL;if(stage>=16)return Device()->SetTexture(stage,texture);leaf::Set_Cached_Texture_LY(stage,texture);return S_OK;}
HRESULT Effect_State_Manager::SetTextureStageState(DWORD stage,D3DTEXTURESTAGESTATETYPE state,DWORD value) noexcept {
    if (auto* program=programs::recording) program->Record(programs::Code::Stage,stage,state,value);
    if(!Device())return D3DERR_INVALIDCALL;leaf::Count_And_Forward_Three_To_Global_Slot67(stage,state,value);return S_OK;}
HRESULT Effect_State_Manager::SetSamplerState(DWORD sampler,D3DSAMPLERSTATETYPE state,DWORD value) noexcept {
    if (auto* program=programs::recording) program->Record(programs::Code::Sampler,sampler,state,value);
    if(!Device() || (sampler>=16 && (sampler<D3DDMAPSAMPLER || sampler>D3DVERTEXTEXTURESAMPLER3)) || state<1 || state>13)return D3DERR_INVALIDCALL;if(sampler>=16)return Device()->SetSamplerState(sampler,state,value);leaf::Cache_Sampler_State_MF(sampler,state,value);return S_OK;}
HRESULT Effect_State_Manager::SetNPatchMode(float segments) noexcept {
    if (auto* program=programs::recording) program->Reject();
    return Device()?Device()->SetNPatchMode(segments):D3DERR_INVALIDCALL;}
HRESULT Effect_State_Manager::SetFVF(DWORD value) noexcept {
    if (auto* program=programs::recording) program->Record(programs::Code::Fvf,value);
    if(!Device())return D3DERR_INVALIDCALL;leaf::Set_Global_FVF_RX(value);return S_OK;}
HRESULT Effect_State_Manager::SetVertexShader(IDirect3DVertexShader9* shader) noexcept {
    if (auto* program=programs::recording) program->Record(programs::Code::Vertex,0,0,0,shader);
    if(!Device())return D3DERR_INVALIDCALL;leaf::Set_Current_And_Notify(shader);return S_OK;}
HRESULT Effect_State_Manager::SetVertexShaderConstantF(UINT first,const float* values,UINT count) noexcept {
    if (auto* program=programs::recording) program->Upload(programs::Code::VertexF,first,values,count);
    if((!submission::active && !Device()) || first>256 || count>256-first || (!values && count))return D3DERR_INVALIDCALL;// The recovered CPU cache has room for registers0..254; register255
    // aliases statistics in that layout. Upload that final valid D3D register
    // directly rather than overwriting engine counters.
    if(!count)return S_OK;
    const auto cached_count=first<255?(count<255-first?count:255-first):0;
    if(cached_count)leaf::Cache_Vertex_Shader_Constants(first,values,cached_count);
    return count>cached_count?Device()->SetVertexShaderConstantF(first+cached_count,values+cached_count*4,count-cached_count):S_OK;}
HRESULT Effect_State_Manager::SetVertexShaderConstantI(UINT first,const int* values,UINT count) noexcept {
    if (auto* program=programs::recording) program->Reject();
    return Set_Vertex_Constants_I(first,values,count);}
HRESULT Effect_State_Manager::SetVertexShaderConstantB(UINT first,const BOOL* values,UINT count) noexcept {
    if (auto* program=programs::recording) program->Reject();
    return Set_Vertex_Constants_B(first,values,count);}
HRESULT Effect_State_Manager::SetPixelShader(IDirect3DPixelShader9* shader) noexcept {
    if (auto* program=programs::recording) program->Record(programs::Code::Pixel,0,0,0,shader);
    if(!Device())return D3DERR_INVALIDCALL;leaf::Set_Cached_Pixel_Shader_LZ(shader);return S_OK;}
HRESULT Effect_State_Manager::SetPixelShaderConstantF(UINT first,const float* values,UINT count) noexcept {
    if (auto* program=programs::recording) program->Upload(programs::Code::PixelF,first,values,count);
    return Set_Pixel_Constants_F(first,values,count);}
HRESULT Effect_State_Manager::SetPixelShaderConstantI(UINT first,const int* values,UINT count) noexcept {
    if (auto* program=programs::recording) program->Reject();
    return Set_Pixel_Constants_I(first,values,count);}
HRESULT Effect_State_Manager::SetPixelShaderConstantB(UINT first,const BOOL* values,UINT count) noexcept {
    if (auto* program=programs::recording) program->Reject();
    return Set_Pixel_Constants_B(first,values,count);}
HRESULT Initialize_Effect_State_Manager() noexcept {
    auto& s=State();if(s.Value)return S_OK;
    try{s.Value=::new(foundation::Allocate(sizeof(Effect_State_Manager))) Effect_State_Manager;return S_OK;}
    catch(const std::bad_alloc&){return E_OUTOFMEMORY;}catch(...){return E_FAIL;}
}
Effect_State_Manager* Effect_Manager() noexcept {return State().Value;}
ULONG Release_Effect_State_Manager() noexcept {auto* value=std::exchange(State().Value,nullptr);return value?value->Release():0;}
}
