#include "texture_budget.hpp"
#include "texture_scratch.hpp"
#include "game/application/development_session.hpp"
#include <chrono>
#include <cstdio>
#include "game/render/texture_pipeline.hpp"
#include "game/render/device_state.hpp"
#include "game/render/memory_usage.hpp"
#include "game/foundation/memory.hpp"
#include "game/io/file_class.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_yi/leaf_api_yi.hpp"
#include "game/leaf/leaf_yk/leaf_api_yk.hpp"
#include "game/leaf/leaf_bn/leaf_api_bn.hpp"
#include "core/hook.hpp"
#include <algorithm>
#include <limits>
#include <memory>
#include <new>

namespace engine::graphics {
namespace {
using Texture_Clock=std::chrono::steady_clock;
Texture_Clock::time_point Texture_Start() noexcept {
    static const bool enabled=[] {
        try {return development::Background() && development::Environment("EAW_FORK_TEXTURE_METRICS")=="1";}
        catch(...) {return false;}
    }();
    return enabled ? Texture_Clock::now() : Texture_Clock::time_point{};
}
void Texture_End(Texture_Clock::time_point start, const char* phase, const Encoded_Texture_Source& source) noexcept {
    if(start==Texture_Clock::time_point{})return;
    const auto ns=std::chrono::duration_cast<std::chrono::nanoseconds>(Texture_Clock::now()-start).count();
    unsigned header[32]{};
    if(source.Bytes>=sizeof header && !std::memcmp(source.Data,"DDS ",4))
        std::memcpy(header,source.Data,sizeof header);
    std::fprintf(stderr,"Fork texture %s bytes=%u width=%u height=%u format=%u levels=%u reduction=%u ns=%lld\n",
        phase,source.Bytes,header[4],header[3],header[21],header[7],source.Mip_Reduction,ns);
}
constexpr HRESULT Invalid_Data=static_cast<HRESULT>(0x88760b59u); // D3DXERR_INVALIDDATA
void Free_Source(Encoded_Texture_Source* source) noexcept {
    if(!source)return;
    Texture_Scratch::Release(source->Data,source->Bytes);
    source->~Encoded_Texture_Source();foundation::Deallocate(source);
}
struct Source_Deleter {void operator()(Encoded_Texture_Source* value) const noexcept {Free_Source(value);}};
using Source_Owner=std::unique_ptr<Encoded_Texture_Source,Source_Deleter>;
struct Close_Stream {FileClass& Stream;bool Active=true;~Close_Stream(){if(Active)Stream.Close();}};
float Base_Level_Estimate(IDirect3DTexture9* texture) noexcept {
    if(!texture)return 0;
    D3DSURFACE_DESC desc{};
    if(FAILED(texture->GetLevelDesc(0,&desc)))return 0;
    return static_cast<float>(static_cast<double>(desc.Width)*desc.Height*4);
}
}
bool Stage_Texture_Source(Texture_Resource_Fields& texture,FileClass& stream,std::uint32_t reduction,bool mipmaps) {
    const auto start=Texture_Start();
    if(!stream.Open(FILE_ACCESS_READ,false))return false;
    Close_Stream close{stream};
    const auto bytes=stream.Size();
    if(!bytes)return false;
    Source_Owner staged(new(foundation::Allocate(sizeof(Encoded_Texture_Source))) Encoded_Texture_Source);
    staged->Mip_Reduction=mipmaps ? reduction : 0;
    staged->Bytes=bytes;staged->Data=Texture_Scratch::Acquire(bytes);
    std::uint32_t remaining=bytes;auto* cursor=static_cast<std::uint8_t*>(staged->Data);
    while(remaining) {
        const auto request=(std::min)(remaining,static_cast<std::uint32_t>((std::numeric_limits<int>::max)()));
        const auto got=stream.Read(cursor,request);
        if(got<=0 || static_cast<std::uint32_t>(got)>remaining)return false;
        remaining-=static_cast<std::uint32_t>(got);cursor+=got;
    }
    const auto date=stream.Get_Date_Time();
    // Close before publication. A failed close cannot replace pending input.
    if(!stream.Close())return false;
    close.Active=false;
    Texture_End(start,"read",*staged);
    Free_Source(texture.Source);texture.Source=staged.release();texture.Mipmaps=static_cast<std::uint8_t>(mipmaps);texture.Date=date;
    return true;
}
void Release_Texture_Source(Texture_Resource_Fields& texture) noexcept {
    auto* old=texture.Source;texture.Source=nullptr;Free_Source(old);
}
HRESULT Create_Texture_2D_Resource(Texture_Resource_Fields& texture) noexcept {
    if(!Device())return D3DERR_INVALIDCALL;
    Source_Owner source(texture.Source);texture.Source=nullptr;
    if(!source || !source->Data || !source->Bytes)return Invalid_Data;
    IDirect3DTexture9* created=nullptr;
    const auto start=Texture_Start();
    auto status=Decode_Asset_Texture_2D(Device(),source->Data,source->Bytes,source->Mip_Reduction,texture.Mipmaps!=0,&created);
    Texture_End(start,"decode",*source);
    if(FAILED(status)){if(created)created->Release();return status;}
    if(!created)return E_FAIL;
    auto* previous=static_cast<IDirect3DTexture9*>(texture.Resource);
    texture_payload+=Texture_Bytes(created)-Texture_Bytes(previous);
    *Memory_Usage_Field()+=Base_Level_Estimate(created)-Base_Level_Estimate(previous);
    texture.Resource=created;if(previous)previous->Release();
    return status;
}
HRESULT Create_Texture_Cube_Resource(Texture_Resource_Fields& texture) noexcept {
    if(!Device())return D3DERR_INVALIDCALL;
    Source_Owner source(texture.Source);texture.Source=nullptr;
    if(!source || !source->Data || !source->Bytes)return Invalid_Data;
    IDirect3DCubeTexture9* created=nullptr;
    const auto status=Decode_Texture_Cube(Device(),source->Data,source->Bytes,&created);
    if(FAILED(status)){if(created)created->Release();return status;}
    if(!created)return E_FAIL;
    auto* previous=static_cast<IDirect3DCubeTexture9*>(texture.Resource);
    texture_payload+=6*(Texture_Bytes(created)-Texture_Bytes(previous));
    texture.Resource=created;if(previous)previous->Release();
    return status;
}
void Release_Texture_2D_Storage(Texture_Resource_Fields& texture) noexcept {
    Release_Texture_Source(texture);
    auto* previous=static_cast<IDirect3DTexture9*>(texture.Resource);texture.Resource=nullptr;
    texture_payload-=Texture_Bytes(previous);
    *Memory_Usage_Field()-=Base_Level_Estimate(previous);
    if(previous)previous->Release();
}
void Release_Texture_Cube_Storage(Texture_Resource_Fields& texture) noexcept {
    Release_Texture_Source(texture);
    auto* previous=static_cast<IDirect3DCubeTexture9*>(texture.Resource);texture.Resource=nullptr;
    texture_payload-=6*Texture_Bytes(previous);
    if(previous)previous->Release();
}

}
namespace leaf {
std::uintptr_t Load_Texture_Stream_PF(void* self,void* stream,std::uint32_t reduction,std::uint8_t mipmaps) {
    if(!self || !stream)return 0;
    return engine::graphics::Stage_Texture_Source(*static_cast<engine::graphics::Texture_Resource_Fields*>(self),*static_cast<FileClass*>(stream),reduction,mipmaps!=0) ? 1u : 0u;
}
REIMPL_REPLACE(0x140186420,leaf::Load_Texture_Stream_PF);
void Load_Texture_File_PF(void* self,const char* name,std::uint32_t reduction,std::uint8_t mipmaps) {
    if(!self || !name)return;
    FileClass file(name);Load_Texture_Stream_PF(self,&file,reduction,mipmaps);
}
REIMPL_REPLACE(0x140186330,leaf::Load_Texture_File_PF);
void Release_Texture_Source_Data(void* self) {
    if(self)engine::graphics::Release_Texture_Source(*static_cast<engine::graphics::Texture_Resource_Fields*>(self));
}
REIMPL_REPLACE(0x1401865b0,leaf::Release_Texture_Source_Data);
std::int32_t Create_Texture2D_Resource_YI(void* self) {
    return self ? engine::graphics::Create_Texture_2D_Resource(*static_cast<engine::graphics::Texture_Resource_Fields*>(self)) : D3DERR_INVALIDCALL;
}
REIMPL_REPLACE(0x14018d9f0,leaf::Create_Texture2D_Resource_YI);
std::int32_t Reload_Cube_Texture_YK(void* self) {
    return self ? engine::graphics::Create_Texture_Cube_Resource(*static_cast<engine::graphics::Texture_Resource_Fields*>(self)) : D3DERR_INVALIDCALL;
}
REIMPL_REPLACE(0x140199320,leaf::Reload_Cube_Texture_YK);
}
