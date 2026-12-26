#include "model_viewer.hpp"
#include "game/io/file_class.hpp"
#include "game/render/unit_models.hpp"
#include "game/render/texture_pipeline.hpp"
#include "game/render/device.hpp"
#include <DirectXMath.h>
#include <wrl/client.h>
#include <cmath>
#include <cctype>
#include <stdexcept>
#include <cstdio>

namespace engine::ui::enhancements {
Viewer viewer;
namespace {
using namespace DirectX;
using Microsoft::WRL::ComPtr;
namespace models = graphics::units;
struct Vertex { XMFLOAT3 Point, Normal; XMFLOAT2 UV; };
struct Surface {
    std::vector<Vertex> Vertices;
    std::vector<uint32_t> Indices;
    ComPtr<IDirect3DTexture9> Texture;
    models::Preview_Blend Blend;
};
std::vector<Surface> surfaces;
ComPtr<IDirect3DSurface9> depth;
ComPtr<IDirect3DTexture9> Texture(const std::string& name) {
    ComPtr<IDirect3DTexture9> texture;
    if (name.empty()) return texture;
    for (const auto* suffix:{".dds",".tga"}) {
        FileClass file(("Data\\Art\\Textures\\"+name+suffix).c_str());
        if (!file.Open(FILE_ACCESS_READ,false)) continue;
        const auto size=file.Size();
        if (!size || size>128u*1024*1024) continue;
        std::vector<unsigned char> data(size);
        if (file.Read(data.data(),size)!=static_cast<int>(size)) continue;
        if (SUCCEEDED(graphics::Decode_Texture_2D(graphics::Device(),data.data(),size,UINT_MAX,UINT_MAX,1,0,
            D3DFMT_UNKNOWN,D3DPOOL_MANAGED,UINT_MAX,UINT_MAX,0,nullptr,nullptr,&texture))) break;
    }
    return texture;
}
void Build(models::Model& parts) {
    XMVECTOR low=XMVectorReplicate(FLT_MAX), high=XMVectorReplicate(-FLT_MAX);
    for (auto& part:parts) {
        if (part.Hidden) continue;
        auto& surface=surfaces.emplace_back();
        surface.Texture=Texture(part.Texture);
        surface.Blend=part.Blend;
        surface.Indices=std::move(part.Indices);
        surface.Vertices.reserve(part.Vertices.size());
        XMFLOAT3X4 m;
        std::memcpy(&m,part.Transform.data(),sizeof(m));
        const auto transform=XMLoadFloat3x4(&m);
        for (const auto& v:part.Vertices) {
            auto p=XMVector3TransformCoord(XMVectorSet(v[0],v[1],v[2],1),transform);
            auto n=XMVector3TransformNormal(XMVectorSet(v[3],v[4],v[5],0),transform);
            Vertex vertex{};
            XMStoreFloat3(&vertex.Point,p);
            XMStoreFloat3(&vertex.Normal,XMVector3Normalize(n));
            vertex.UV={v[6],v[7]};
            surface.Vertices.push_back(vertex);
            low=XMVectorMin(low,p);
            high=XMVectorMax(high,p);
        }
        viewer.Triangles+=static_cast<unsigned>(surface.Indices.size()/3);
    }
    if (surfaces.empty()) return;
    std::stable_sort(surfaces.begin(),surfaces.end(),[](const Surface& a, const Surface& b) {
        return a.Blend<b.Blend;
    });
    auto centre=XMVectorScale(XMVectorAdd(low,high),.5f);
    const float radius=XMVectorGetX(XMVector3Length(XMVectorSubtract(high,low)))*.5f;
    if (!std::isfinite(radius) || radius<1e-6f) throw std::runtime_error("Invalid model bounds");
    for (auto& s:surfaces) for (auto& v:s.Vertices)
        XMStoreFloat3(&v.Point,XMVectorScale(XMVectorSubtract(XMLoadFloat3(&v.Point),centre),1.f/radius));
}
void Transform(IDirect3DDevice9* d, D3DTRANSFORMSTATETYPE id, FXMMATRIX matrix) {
    D3DMATRIX m;
    XMFLOAT4X4 values;
    XMStoreFloat4x4(&values,matrix);
    std::memcpy(&m,&values,sizeof(m));
    d->SetTransform(id,&m);
}
}

void Viewer::Drop_Depth() { depth.Reset(); }
void Viewer::Release() { Drop_Depth(); surfaces.clear(); *this={}; }
void Viewer::Open() {
    Release();
    try {
        Names=models::Catalog();
        Results=Names;
        auto it=std::find(Names.begin(),Names.end(),"ev_tartancruiser");
        Select(it==Names.end() ? 0 : int(it-Names.begin()));
    } catch (...) { Release(); }
}
void Viewer::Reset() {
    Yaw=1.02f; Pitch=-.48f; Zoom=1; PanX=PanY=0; Drag=0;
}
void Viewer::Filter() {
    Results.clear();
    for (auto& name:Names) if (name.find(Query)!=name.npos) Results.push_back(name);
    Top=0;
    Select(0);
}
void Viewer::Select(int index) {
    panel.Dirty=true;
    surfaces.clear();
    Reset();
    HD=Drawn=false;
    Triangles=0;
    Pending=!Results.empty();
    if (!Pending) return;
    Index=std::clamp(index,0,int(Results.size())-1);
    Top=std::clamp(Top,Index-Rows+1,Index);
}

// Coalesce typing and key repeats before reading the model or decoding textures.
void Viewer::Load() {
    if (!Pending) return;
    Pending=false;
    const auto& name=Results[Index];
    try {
        auto parts=models::Read_Stock(name);
        if (settings::Enabled(settings::Feature::HD_Art)) {
            try {
                std::vector<std::string_view> slots;
                for (const auto& part:parts) slots.emplace_back(part.Name);
                auto replacements=models::Read_HD(name,slots);
                for (const auto& part:replacements)
                    if (part.Bones!=parts[part.Target].Bones) throw std::runtime_error("Bone palette mismatch");
                for (auto& part:replacements) {
                    auto& original=parts[part.Target];
                    original.Vertices.swap(part.Vertices);
                    original.Indices.swap(part.Indices);
                }
                HD=!replacements.empty();
            } catch (...) { HD=false; }
        }
        Build(parts);
    } catch (...) { surfaces.clear(); Triangles=0; }
}
void Viewer::Input(UINT message, WPARAM key, float x, float y) {
    if (message==WM_CHAR) {
        if (key==VK_BACK && !Query.empty()) Query.pop_back();
        else if (key>=32 && key<127 && Query.size()<40) Query+=char(std::tolower(int(key)));
        else return;
        Filter();
    } else if (message==WM_KEYDOWN) {
        switch (key) {
        case VK_UP: Select(Index-1); break;
        case VK_DOWN: Select(Index+1); break;
        case VK_PRIOR: Select(Index-Rows); break;
        case VK_NEXT: Select(Index+Rows); break;
        case VK_LEFT: Yaw-=.12f; break;
        case VK_RIGHT: Yaw+=.12f; break;
        case VK_HOME: Reset(); break;
        case VK_DELETE: Query.clear(); Filter(); break;
        }
    } else if (message==WM_MOUSEWHEEL) {
        const auto ticks=GET_WHEEL_DELTA_WPARAM(key)/120.f;
        if (x<StageBox.X) {
            Top=std::clamp(Top-int(ticks*3),0,std::max(0,int(Results.size())-Rows));
            panel.Dirty=true;
        } else Zoom=std::clamp(Zoom*std::pow(1.15f,ticks),.15f,12.f);
    } else if (message==WM_LBUTTONDOWN || message==WM_RBUTTONDOWN || message==WM_MBUTTONDOWN) {
        if (StageBox.Contains(x,y)) { Drag=message==WM_LBUTTONDOWN ? 1 : 2; X=x; Y=y; }
        else if (FitBox.Contains(x,y)) Reset();
        else if (Box{26,155,241,Rows*35}.Contains(x,y)) {
            int row=Top+int(y-155)/35;
            if (row<int(Results.size())) Select(row);
        }
    } else if (message==WM_MOUSEMOVE && Drag) {
        if (!(key&(MK_LBUTTON|MK_MBUTTON|MK_RBUTTON))) { Drag=0; return; }
        if (Drag==1) { Yaw+=(x-X)*.012f; Pitch+=(y-Y)*.012f; }
        else {
            PanX=std::clamp(PanX+x-X,-290.f,290.f);
            PanY=std::clamp(PanY+y-Y,-220.f,220.f);
        }
        X=x; Y=y;
    } else if (message==WM_LBUTTONUP || message==WM_RBUTTONUP || message==WM_MBUTTONUP) Drag=0;
    else if (message==WM_LBUTTONDBLCLK && StageBox.Contains(x,y)) Reset();
}

// The surrounding panel restores all device state. Bind a private depth
// surface here so the viewer never clears the game's scene depth.
void Viewer::Draw(const Layout& layout, float left, float top) {
    if (surfaces.empty()) return;
    auto* d=graphics::Device();
    ComPtr<IDirect3DSurface9> previous, target;
    d->GetDepthStencilSurface(&previous);
    D3DSURFACE_DESC desc{};
    if (!depth && (FAILED(d->GetRenderTarget(0,&target)) || FAILED(target->GetDesc(&desc)) ||
        FAILED(d->CreateDepthStencilSurface(desc.Width,desc.Height,D3DFMT_D16,desc.MultiSampleType,
            desc.MultiSampleQuality,TRUE,&depth,nullptr)))) return;
    if (FAILED(d->SetDepthStencilSurface(depth.Get()))) return;
    const float scale=layout.Scale;
    D3DVIEWPORT9 vp{DWORD(left+layout.X+StageBox.X*scale),DWORD(top+layout.Y+StageBox.Y*scale),
                    DWORD(StageBox.W*scale),DWORD(StageBox.H*scale),0,1};
    d->SetViewport(&vp);
    d->Clear(0,nullptr,D3DCLEAR_ZBUFFER,0,1,0);
    d->SetRenderState(D3DRS_ZENABLE,D3DZB_TRUE);
    d->SetRenderState(D3DRS_ZFUNC,D3DCMP_LESSEQUAL);
    d->SetRenderState(D3DRS_ZWRITEENABLE,TRUE);
    d->SetRenderState(D3DRS_ALPHABLENDENABLE,FALSE);
    d->SetRenderState(D3DRS_LIGHTING,TRUE);
    d->SetRenderState(D3DRS_COLORVERTEX,FALSE);
    d->SetRenderState(D3DRS_NORMALIZENORMALS,TRUE);
    d->SetRenderState(D3DRS_SPECULARENABLE,FALSE);
    d->SetRenderState(D3DRS_AMBIENT,0xff636b7f);
    d->SetFVF(D3DFVF_XYZ|D3DFVF_NORMAL|D3DFVF_TEX1);
    D3DMATERIAL9 material{};
    material.Ambient=material.Diffuse={1,1,1,1};
    d->SetMaterial(&material);
    D3DLIGHT9 light{};
    light.Type=D3DLIGHT_DIRECTIONAL;
    light.Diffuse={1.f,.95f,.88f,1};
    light.Direction={.45f,-.75f,.48f};
    d->SetLight(0,&light);
    light.Diffuse={.23f,.46f,.75f,1};
    light.Direction={-.86f,.3f,-.41f};
    d->SetLight(1,&light);
    for (unsigned i=0;i<8;++i) d->LightEnable(i,i<2);
    const float unit=2.15f/StageBox.H;
    Transform(d,D3DTS_WORLD,XMMatrixRotationZ(Yaw)*XMMatrixRotationX(Pitch-XM_PIDIV2)*
        XMMatrixScaling(Zoom,Zoom,Zoom)*XMMatrixTranslation(PanX*unit,-PanY*unit,16.f));
    Transform(d,D3DTS_VIEW,XMMatrixIdentity());
    Transform(d,D3DTS_PROJECTION,XMMatrixOrthographicLH(StageBox.W*unit,StageBox.H*unit,.1f,32.f));
    d->SetSamplerState(0,D3DSAMP_ADDRESSU,D3DTADDRESS_WRAP);
    d->SetSamplerState(0,D3DSAMP_ADDRESSV,D3DTADDRESS_WRAP);
    d->SetTextureStageState(0,D3DTSS_COLORARG1,D3DTA_DIFFUSE);
    d->SetTextureStageState(0,D3DTSS_COLORARG2,D3DTA_TEXTURE);
    d->SetTextureStageState(0,D3DTSS_ALPHAARG1,D3DTA_TEXTURE);
    bool ok=true;
    for (auto& s:surfaces) {
        // Damage decals, exposed girders and lights overlay opaque hulls.
        const bool blend=s.Texture && s.Blend!=models::Preview_Blend::Opaque;
        const bool add=s.Blend==models::Preview_Blend::Additive;
        d->SetRenderState(D3DRS_ZWRITEENABLE,!blend);
        d->SetRenderState(D3DRS_ALPHABLENDENABLE,blend);
        d->SetRenderState(D3DRS_SRCBLEND,add ? D3DBLEND_ONE : D3DBLEND_SRCALPHA);
        d->SetRenderState(D3DRS_DESTBLEND,add ? D3DBLEND_ONE : D3DBLEND_INVSRCALPHA);
        d->SetTextureStageState(0,D3DTSS_ALPHAOP,blend ? D3DTOP_SELECTARG1 : D3DTOP_DISABLE);
        d->SetTexture(0,s.Texture.Get());
        d->SetTextureStageState(0,D3DTSS_COLOROP,s.Texture ? D3DTOP_MODULATE : D3DTOP_SELECTARG1);
        if (FAILED(d->DrawIndexedPrimitiveUP(D3DPT_TRIANGLELIST,0,UINT(s.Vertices.size()),UINT(s.Indices.size()/3),
            s.Indices.data(),D3DFMT_INDEX32,s.Vertices.data(),sizeof(Vertex)))) ok=false;
    }
    Drawn=ok;
    d->SetDepthStencilSurface(previous.Get());
}
}
