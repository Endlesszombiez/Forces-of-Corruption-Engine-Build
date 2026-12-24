#pragma once
#include "device.hpp"
namespace engine::graphics {
// ID3DXEffectStateManager ABI: IUnknown followed by eighteen state callbacks.
// There is no virtual destructor in this interface.
class Effect_State_Manager {
public:
    virtual HRESULT QueryInterface(REFIID iid,void** output) noexcept;
    virtual ULONG AddRef() noexcept;
    virtual ULONG Release() noexcept;
    virtual HRESULT SetTransform(D3DTRANSFORMSTATETYPE state,const D3DMATRIX* value) noexcept;
    virtual HRESULT SetMaterial(const D3DMATERIAL9* value) noexcept;
    virtual HRESULT SetLight(DWORD index,const D3DLIGHT9* value) noexcept;
    virtual HRESULT LightEnable(DWORD index,BOOL enabled) noexcept;
    virtual HRESULT SetRenderState(D3DRENDERSTATETYPE state,DWORD value) noexcept;
    virtual HRESULT SetTexture(DWORD stage,IDirect3DBaseTexture9* texture) noexcept;
    virtual HRESULT SetTextureStageState(DWORD stage,D3DTEXTURESTAGESTATETYPE state,DWORD value) noexcept;
    virtual HRESULT SetSamplerState(DWORD sampler,D3DSAMPLERSTATETYPE state,DWORD value) noexcept;
    virtual HRESULT SetNPatchMode(float segments) noexcept;
    virtual HRESULT SetFVF(DWORD value) noexcept;
    virtual HRESULT SetVertexShader(IDirect3DVertexShader9* shader) noexcept;
    virtual HRESULT SetVertexShaderConstantF(UINT first,const float* values,UINT count) noexcept;
    virtual HRESULT SetVertexShaderConstantI(UINT first,const int* values,UINT count) noexcept;
    virtual HRESULT SetVertexShaderConstantB(UINT first,const BOOL* values,UINT count) noexcept;
    virtual HRESULT SetPixelShader(IDirect3DPixelShader9* shader) noexcept;
    virtual HRESULT SetPixelShaderConstantF(UINT first,const float* values,UINT count) noexcept;
    virtual HRESULT SetPixelShaderConstantI(UINT first,const int* values,UINT count) noexcept;
    virtual HRESULT SetPixelShaderConstantB(UINT first,const BOOL* values,UINT count) noexcept;
    ULONG References=1;
};
static_assert(sizeof(Effect_State_Manager)==16);
HRESULT Initialize_Effect_State_Manager() noexcept;
Effect_State_Manager* Effect_Manager() noexcept; // borrowed; render-thread lifecycle
ULONG Release_Effect_State_Manager() noexcept;
}
