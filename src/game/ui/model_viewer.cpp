#include "model_viewer.hpp"
#include "game/io/file_class.hpp"
#include "game/render/unit_models.hpp"
#include "game/render/texture_pipeline.hpp"
#include "game/render/device.hpp"
#include "game/render/asset_paths.hpp"
#include "game/render/texture_loading.hpp"
#include "game/anim/clip_loading.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/render/shader_source.hpp"
#include <DirectXMath.h>
#include <bit>
#include <memory>
#include <unordered_map>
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
struct Skin {
    unsigned Joint[4]{};
    float Weight[4]{};
};
struct Surface {
    std::vector<Vertex> Vertices, Bind;
    std::vector<Skin> Weights;
    std::vector<uint32_t> Indices;
    ComPtr<IDirect3DTexture9> Texture, Normal, Gloss;
    bool Colorize=false;
    models::Preview_Blend Blend;
};
std::vector<Surface> surfaces;
ComPtr<IDirect3DSurface9> depth;
ComPtr<IDirect3DVertexShader9> materialVS;
ComPtr<IDirect3DPixelShader9> materialPS;
bool Prepare_Materials(IDirect3DDevice9* d) {
    if (materialVS && materialPS) return true;
    static auto vs=graphics::Compile_Builtin(R"(
        row_major float4x4 world:register(c0);
        row_major float4x4 proj:register(c4);
        void main(float4 p:POSITION,float3 n:NORMAL,float2 uv:TEXCOORD0,
            out float4 pos:POSITION,out float3 v:TEXCOORD0,out float3 normal:TEXCOORD1,out float2 tex:TEXCOORD2) {
            float4 coord=mul(p,world);
            pos=mul(coord,proj); v=coord.xyz; normal=mul(float4(n,0),world).xyz; tex=uv;
        })","vs_3_0");
    static auto ps=graphics::Compile_Builtin(R"(
        sampler2D base:register(s0);
        sampler2D bump:register(s1);
        sampler2D gloss:register(s2);
        float4 flags:register(c0);
        float4 team:register(c1);
        float4 main(float3 v:TEXCOORD0,float3 normal:TEXCOORD1,float2 uv:TEXCOORD2):COLOR0 {
            float4 albedo=tex2D(base,uv);
            float4 detail=tex2D(bump,uv);
            float3 n=normalize(normal);
            float3 dx=ddx(v),dy=ddy(v),a=cross(dy,n),b=cross(n,dx);
            float2 du=ddx(uv),dv=ddy(uv);
            float3 t=a*du.x+b*dv.x, bit=a*du.y+b*dv.y;
            float inv=rsqrt(max(1.e-12,max(dot(t,t),dot(bit,bit))));
            float3 q=detail.xyz*2-1;
            if(flags.x>0) n=normalize(n*max(.2,q.z)+inv*(t*q.x+bit*q.y));
            float3 l=normalize(float3(-.45,.75,-.48));
            float3 fill=normalize(float3(.86,-.3,.41));
            float3 lighting=.33+saturate(dot(n,l))*float3(1,.95,.88)+saturate(dot(n,fill))*float3(.23,.46,.75);
            float shine=flags.y*tex2D(gloss,uv).r+flags.x*albedo.a;
            float spec=pow(saturate(dot(n,normalize(l+float3(0,0,-1)))),24)*shine;
            float mask=flags.z*(flags.x>0 ? detail.a : tex2D(gloss,uv).a);
            return float4(albedo.rgb*lerp(float3(1,1,1),team.rgb,mask)*lighting+spec,1);
        })","ps_3_0");
    if (!vs || !ps) return false;
    if (!materialVS && FAILED(d->CreateVertexShader(static_cast<const DWORD*>(vs->GetBufferPointer()),&materialVS))) return false;
    return SUCCEEDED(d->CreatePixelShader(static_cast<const DWORD*>(ps->GetBufferPointer()),&materialPS));
}
std::vector<models::Joint> rig;
std::unique_ptr<QuantizedAnimation> quant;
std::unique_ptr<RawAnimation> raw;
std::vector<int> tracks;
std::vector<XMMATRIX> inverseBind, pose;
ULONGLONG started=0;
XMFLOAT3 pivot{};
float extent=1;
void Clear_Pose() {
    quant.reset(); raw.reset(); tracks.clear(); pose.clear(); inverseBind.clear();
    viewer.Playing=false;
}
XMMATRIX Matrix(const std::array<float,12>& m) {
    XMFLOAT3X4 f;
    std::memcpy(&f,m.data(),sizeof f);
    return XMLoadFloat3x4(&f);
}
bool Start_Clip(const std::string& name) {
    FileClass file(("Data\\Art\\Models\\"+name+".ala").c_str());
    if (!file.Open(FILE_ACCESS_READ,false) || file.Size()>64u*1024*1024) return false;
    ChunkReaderClass reader(&file);
    if (!reader.Open_Chunk()) return false;
    HRESULT hr=E_FAIL;
    if (reader.Cur_Chunk_Id()==0x1000) {
        quant=std::make_unique<QuantizedAnimation>();
        hr=animation::Load_Quantized_Clip(*quant,reader,name.c_str());
    } else if (reader.Cur_Chunk_Id()==0x300) {
        raw=std::make_unique<RawAnimation>();
        hr=animation::Load_Raw_Clip(*raw,reader,name.c_str());
    }
    reader.Close_Chunk();
    if (FAILED(hr)) return false;
    const AnimationClipBase* clip=quant ? static_cast<AnimationClipBase*>(quant.get()) : raw.get();
    if (clip->FrameCount<2 || !(clip->FrameRate>0 && clip->FrameRate<=1000)) return false;
    int matched=0;
    for (auto& j:rig) {
        const int index=quant?quant->Find_Track(j.Name.c_str()):raw->Find_Track(j.Name.c_str());
        if(index>=0) ++matched;
        tracks.push_back(index);
        auto matrix=Matrix(j.Bind);
        if (!(std::abs(XMVectorGetX(XMMatrixDeterminant(matrix)))>1.e-9f)) return false;
        inverseBind.push_back(XMMatrixInverse(nullptr,matrix));
    }
    pose.resize(rig.size());
    started=GetTickCount64();
    return matched>0;
}
void Animate() {
    const AnimationClipBase* clip=quant ? static_cast<AnimationClipBase*>(quant.get()) : raw.get();
    const float frame=std::fmod(float(GetTickCount64()-started)*.001f*clip->FrameRate,float(clip->FrameCount-1));
    for (size_t i=0;i<rig.size();++i) {
        auto local=rig[i].Local;
        if (tracks[i]>=0) {
            if (quant) quant->Sample_Matrix(tracks[i],frame,local.data());
            else raw->Sample_Matrix(tracks[i],frame,local.data());
        }
        pose[i]=Matrix(local);
        if (i) pose[i]=pose[i]*pose[rig[i].Parent];
    }
    for (size_t i=0;i<pose.size();++i) pose[i]=inverseBind[i]*pose[i];
    auto centre=XMLoadFloat3(&pivot);
    for (auto& s:surfaces) for (size_t i=0;i<s.Weights.size();++i) {
        const auto& skin=s.Weights[i];
        auto p=XMVectorZero(), n=XMVectorZero();
        float total=0;
        for (unsigned k=0;k<4;++k) {
            const float w=skin.Weight[k];
            if (!(w>0 && w<=1) || skin.Joint[k]>=pose.size()) continue;
            const auto& m=pose[skin.Joint[k]];
            p+=XMVector3TransformCoord(XMLoadFloat3(&s.Bind[i].Point),m)*w;
            n+=XMVector3TransformNormal(XMLoadFloat3(&s.Bind[i].Normal),m)*w;
            total+=w;
        }
        if (!(total>0)) continue;
        XMStoreFloat3(&s.Vertices[i].Point,(p/total-centre)/extent);
        XMStoreFloat3(&s.Vertices[i].Normal,XMVector3Normalize(n));
    }
}
struct PreviewTextures {
    std::unordered_map<std::string,ComPtr<IDirect3DTexture9>> Loaded;
    ComPtr<IDirect3DTexture9> Load(const std::string& name) {
        if (name.empty()) return {};
        const auto key=graphics::Asset_Basename(name.c_str());
        auto [entry,inserted]=Loaded.try_emplace(key);
        auto& texture=entry->second;
        if (!inserted) return texture;
        std::string path=name,normalized;
        if (!graphics::Resolve_Asset_Path(name.c_str(),path,normalized)) {
            auto dds=graphics::Texture_DDS_Path(name.c_str());
            path=dds;
            if (!graphics::Resolve_Asset_Path(dds.c_str(),path,normalized)) {
                viewer.Report="Missing texture: "+name;
                return {};
            }
        }
        FileClass file(path.c_str());
        if (!file.Open(FILE_ACCESS_READ,false)) return {};
        const auto size=file.Size();
        if (!size || size>320u*1024*1024) {viewer.Report="Texture size limit: "+name;return {};}
        std::vector<unsigned char> data(size);
        if (file.Read(data.data(),size)!=int(size)) return {};
        if (FAILED(graphics::Decode_Asset_Texture_2D(graphics::Device(),data.data(),size,
                graphics::Texture_Quality(),true,&texture))) viewer.Report="Texture decode failed: "+name;
        return texture;
    }
};
void Build(models::Model& parts) {
    PreviewTextures textures;
    XMVECTOR low=XMVectorReplicate(FLT_MAX), high=XMVectorReplicate(-FLT_MAX);
    for (auto& part:parts) {
        if (part.Hidden) continue;
        auto& surface=surfaces.emplace_back();
        surface.Texture=textures.Load(part.Texture);
        if (viewer.Materials && part.Blend==models::Preview_Blend::Opaque) {
            surface.Normal=textures.Load(part.Normal);
            surface.Gloss=textures.Load(part.Gloss);
            surface.Colorize=part.Colorize;
        }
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
            if (viewer.Playing && (part.JointIndex>=0 || !part.Bones.empty())) {
                auto& skin=surface.Weights.emplace_back();
                if (part.Bones.empty()) {
                    skin.Joint[0]=unsigned(part.JointIndex);
                    skin.Weight[0]=1;
                } else for (unsigned k=0;k<4;++k) {
                    auto j=std::bit_cast<unsigned>(v[28+k]);
                    if (j<part.Bones.size()) {skin.Joint[k]=part.Bones[j];skin.Weight[k]=v[32+k];}
                }
                surface.Bind.push_back(vertex);
            }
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
    XMStoreFloat3(&pivot,centre);
    extent=radius;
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
void Viewer::Release() {
    Drop_Depth(); Clear_Pose(); rig.clear(); surfaces.clear();
    materialVS.Reset(); materialPS.Reset(); *this={};
}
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
    Animations.clear(); Clip=Level=Highest=-1; Report.clear(); Attached=0; Clear_Pose();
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
        surfaces.clear(); Clear_Pose(); Report.clear(); Triangles=Attached=0; HD=Drawn=false;
        auto parts=models::Read_Stock(name,&rig,Level,&Highest);
        if (Animations.empty()) Animations=models::Clips(name);
        if (Clip>=0 && Clip<int(Animations.size())) {
            if (Start_Clip(Animations[Clip])) Playing=true;
            else {Clear_Pose(); Report="Incompatible animation";}
        }
        if (AllowHD && settings::Enabled(settings::Feature::HD_Art)) {
            try {
                std::vector<std::string_view> slots;
                for (const auto& part:parts) slots.emplace_back(part.Name);
                auto replacements=models::Read_HD(name,slots,&Report);
                for (const auto& part:replacements)
                    if (part.Bones!=parts[part.Target].Bones) throw std::runtime_error("Bone palette mismatch");
                unsigned visible=0;
                for (auto& part:replacements) {
                    auto& original=parts[part.Target];
                    if ((!original.Hidden && !visible) || Report.empty()) {
                        Report=(_stricmp(part.Name.c_str(),original.Name.c_str())?"Fallback: ":"Slot: ")+original.Name;
                        if (original.Detail>=0) Report+=" / LOD "+std::to_string(original.Detail);
                    }
                    if (!original.Hidden) ++visible;
                    original.Vertices.swap(part.Vertices);
                    original.Indices.swap(part.Indices);
                }
                HD=visible!=0;
                if (HD) Report+=" / "+std::to_string(visible)+" visible";
                else if (!replacements.empty()) Report="Hidden at this LOD: "+Report;
                if (!Report.empty()) std::fprintf(stderr,"Viewer binding: %s %s\n",name.c_str(),Report.c_str());
            } catch (...) { HD=false; Report="Incompatible HD bone palette"; }
        }
        // Sibling meshes are local to their matching hardpoint. Only assemble
        // known sockets. Leave unmatched parts and particle emitters alone.
        if (Assemble && name.find("_hp")==name.npos) {
            size_t vertices=0;
            for (auto& item:Names) if (item.starts_with(name+"_hp00_") && Attached<64) {
                try {
                    const auto socket="HP_"+item.substr(name.size()+6);
                    const auto bone=socket+"_Bone";
                    auto anchor=std::find_if(rig.begin(),rig.end(),[&](const auto& joint) {
                        return !_stricmp(joint.Name.c_str(),bone.c_str());
                    });
                    if (anchor==rig.end()) continue;
                    auto extra=models::Read_Stock(item);
                    bool used=false;
                    for (auto& p:extra) if (!p.Hidden && p.Bones.empty()) {
                        vertices+=p.Vertices.size();
                        if (vertices>1000000) break;
                        XMFLOAT3X4 attached;
                        XMStoreFloat3x4(&attached,Matrix(p.Transform)*Matrix(anchor->Bind));
                        std::memcpy(p.Transform.data(),&attached,sizeof attached);
                        p.JointIndex=int(anchor-rig.begin());
                        parts.push_back(std::move(p)); used=true;
                    }
                    if (used) {
                        const auto damage=socket+"_Blast";
                        for (auto& p:parts) if (!_stricmp(p.Name.c_str(),damage.c_str())) p.Hidden=true;
                        ++Attached;
                    }
                } catch (...) {Report="Skipped incompatible hardpoint";}
                if (vertices>1000000) break;
            }
        }
        Build(parts);
        std::fprintf(stderr,"Preview: %s LOD=%d max=%d HD=%d materials=%d clip=%d playing=%d hardpoints=%u surfaces=%zu\n",
            name.c_str(),Level,Highest,int(HD),int(Materials),Clip,int(Playing),Attached,surfaces.size());
    } catch (...) { Clear_Pose(); surfaces.clear(); Triangles=0; HD=false; Report="Model could not be loaded"; }
}
void Viewer::Option(int i) {
    if (Results.empty()) return;
    switch(i) {
    case 0: AllowHD=!AllowHD; break;
    case 1: Level=Level>=Highest?-1:Level+1;break;
    case 2: Materials=!Materials;break;
    case 3: Team=(Team+1)%4; panel.Dirty=true; return;
    case 4: Clip=Clip+1>=int(Animations.size())?-1:Clip+1;break;
    case 5: Assemble=!Assemble;break;
    default:return;
    }
    panel.Dirty=Pending=true;
}
void Viewer::Input(UINT message, WPARAM key, float x, float y) {
    if (message==WM_CHAR) {
        if (key==VK_BACK && !Query.empty()) Query.pop_back();
        else if (key>=32 && key<127 && Query.size()<40) Query+=char(std::tolower(int(key)));
        else return;
        Filter();
    } else if (message==WM_KEYDOWN) {
        if (key>=VK_F2 && key<=VK_F7) {Option(int(key-VK_F2));return;}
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
        for (int i=0;i<6;++i) if (ViewerControl(i).Contains(x,y)) {Option(i);return;}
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
    if (Playing) Animate();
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
    const auto world=XMMatrixRotationZ(Yaw)*XMMatrixRotationX(Pitch-XM_PIDIV2)*
        XMMatrixScaling(Zoom,Zoom,Zoom)*XMMatrixTranslation(PanX*unit,-PanY*unit,16.f);
    Transform(d,D3DTS_WORLD,world);
    Transform(d,D3DTS_VIEW,XMMatrixIdentity());
    const auto projection=XMMatrixOrthographicLH(StageBox.W*unit,StageBox.H*unit,.1f,32.f);
    Transform(d,D3DTS_PROJECTION,projection);
    const bool shaders=Materials && Prepare_Materials(d);
    if (Materials && !shaders) {
        Report="Material shader unavailable. Using studio lighting.";
        Materials=false;
        panel.Dirty=true;
    }
    if (shaders) {
        XMFLOAT4X4 matrix;
        XMStoreFloat4x4(&matrix,world); d->SetVertexShaderConstantF(0,&matrix._11,4);
        XMStoreFloat4x4(&matrix,projection); d->SetVertexShaderConstantF(4,&matrix._11,4);
        constexpr float colors[][4]={{1,1,1,1},{1.35f,.35f,.21f,1},{.23f,.67f,1.4f,1},{.35f,1.2f,.45f,1}};
        d->SetPixelShaderConstantF(1,colors[Team],1);
    }
    for (int i=0;i<3;++i) {
        d->SetSamplerState(i,D3DSAMP_MAGFILTER,D3DTEXF_LINEAR);
        d->SetSamplerState(i,D3DSAMP_MINFILTER,D3DTEXF_LINEAR);
        d->SetSamplerState(i,D3DSAMP_MIPFILTER,D3DTEXF_LINEAR);
        d->SetSamplerState(i,D3DSAMP_SRGBTEXTURE,0);
        d->SetSamplerState(i,D3DSAMP_ADDRESSU,D3DTADDRESS_WRAP);
        d->SetSamplerState(i,D3DSAMP_ADDRESSV,D3DTADDRESS_WRAP);
    }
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
        const bool material=shaders && s.Texture && !blend && (s.Normal || s.Gloss || s.Colorize);
        d->SetVertexShader(material?materialVS.Get():nullptr);
        d->SetPixelShader(material?materialPS.Get():nullptr);
        if (material) {
            const float flags[]={float(bool(s.Normal)),float(bool(s.Gloss)),float(s.Colorize && Team!=0),0};
            d->SetPixelShaderConstantF(0,flags,1);
            d->SetTexture(1,s.Normal.Get());
            d->SetTexture(2,s.Gloss.Get());
        }
        d->SetTexture(0,s.Texture.Get());
        d->SetTextureStageState(0,D3DTSS_COLOROP,s.Texture ? D3DTOP_MODULATE : D3DTOP_SELECTARG1);
        if (FAILED(d->DrawIndexedPrimitiveUP(D3DPT_TRIANGLELIST,0,UINT(s.Vertices.size()),UINT(s.Indices.size()/3),
            s.Indices.data(),D3DFMT_INDEX32,s.Vertices.data(),sizeof(Vertex)))) ok=false;
    }
    Drawn=ok;
    d->SetDepthStencilSurface(previous.Get());
}
}
