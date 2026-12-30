#include "texture_budget.hpp"
#include "pixel_texture.hpp"
#include "game/render/texture.hpp"
#include "game/render/device.hpp"
#include "game/render/memory_usage.hpp"
#include "game/foundation/memory.hpp"
#include "game/io/file_class.hpp"
#include "core/hook.hpp"
#include <cstring>
#include <algorithm>
#include <memory>
#include <new>
#include <wrl/client.h>
namespace g=engine::graphics;
using Microsoft::WRL::ComPtr;
namespace {
constexpr std::uint8_t fallback_rgb[]={
#include "game/render/texture_fallback_rgb.inc"
};
static_assert(sizeof(fallback_rgb)==256*256*3);
void Set_File(alD3dTexture& texture,const char* name,const char* path,std::uint32_t quality,bool mipmaps) {
    texture.Name=name;texture.Label=g::Texture_Path_Base(path)+".tga";
    FileClass file(path);g::Stage_Texture_Source(texture.Resource_Fields(),file,quality,mipmaps);
    texture.Schedule_Create();
}
template<class T> void* Delete(void* storage,std::uint32_t flags) {
    auto* object=static_cast<T*>(storage);object->T::~T();
    if(flags&1)foundation::Deallocate(object);return storage;
}
void Free_Source(g::Encoded_Texture_Source* source) noexcept {
    if(source){foundation::Deallocate(source->Data);foundation::Deallocate(source);}
}
HMODULE Resource_Module() noexcept {
    HMODULE module=nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<LPCWSTR>(&Resource_Module),&module);
    return module;
}
}
namespace leaf {
void* Construct_D3dTextureCube(void* self) {return ::new(self) alD3dTextureCube;}
REIMPL_REPLACE(0x140198de0,leaf::Construct_D3dTextureCube);
void* alD3dTexture2D_Construct_ML(void* self,void* texture) {return ::new(self) alD3dTexture2D(static_cast<IDirect3DTexture9*>(texture));}
REIMPL_REPLACE(0x14018d4c0,leaf::alD3dTexture2D_Construct_ML);
void* alD3dTextureCube_Construct_ML(void* self,void* texture) {return ::new(self) alD3dTextureCube(static_cast<IDirect3DCubeTexture9*>(texture));}
REIMPL_REPLACE(0x140198e20,leaf::alD3dTextureCube_Construct_ML);
void* Construct_Texture2D_YI(void* self,const char* name,const char* path,std::uint32_t quality,std::uint8_t managed) {
    auto* object=::new(self) alD3dTexture2D;
    try {Set_File(*object,name,path,quality,managed!=0);}catch(...){object->~alD3dTexture2D();throw;}
    return object;
}
REIMPL_REPLACE(0x14018d090,leaf::Construct_Texture2D_YI);
void* Construct_Texture_From_Stream_YT(void* self,void* input,std::uint32_t quality,std::uint8_t managed) {
    auto* object=::new(self) alD3dTexture2D;
    try {
        auto& file=*static_cast<FileClass*>(input);object->Name=file.Get_Filename();object->Label=file.Get_Filename();
        g::Stage_Texture_Source(object->Resource_Fields(),file,quality,managed!=0);object->Schedule_Create();
    }catch(...){object->~alD3dTexture2D();throw;}
    return object;
}
REIMPL_REPLACE(0x14018d3c0,leaf::Construct_Texture_From_Stream_YT);
void Configure_Texture_Request_TM(void* self,const char* name,const char* source,std::uint32_t kind,std::uint8_t managed) {
    auto& texture=*static_cast<alD3dTextureCube*>(self);
    g::Release_Texture_Cube_Storage(texture.Resource_Fields());Set_File(texture,name,source,kind,managed!=0);
}
REIMPL_REPLACE(0x140198ec0,leaf::Configure_Texture_Request_TM);
void Reload_Texture_File_TK(void* self,std::uint32_t quality) {static_cast<alD3dTexture*>(self)->Reload_File(quality);}
REIMPL_REPLACE(0x140185f40,leaf::Reload_Texture_File_TK);
bool alD3dTexture_Save_DDS_ME(void* self,const char* filename) {return static_cast<alD3dTexture*>(self)->Save_DDS(filename);}
REIMPL_REPLACE(0x1401861b0,leaf::alD3dTexture_Save_DDS_ME);
void* Construct_D3d_Texture_2D_OW(void* self,std::int32_t width,std::int32_t height,const void* pixels,std::int32_t format) {
    auto* object=::new(self) alD3dTexture2D;
    ComPtr<IDirect3DTexture9> created;
    {
        g::Pixel_Allocation allocation(pixels!=nullptr);
        if(FAILED(g::Create_Empty_Texture(static_cast<UINT>(width),static_cast<UINT>(height),1,static_cast<D3DFORMAT>(format),&created)))return object;
    }
    D3DSURFACE_DESC desc{};if(FAILED(created->GetLevelDesc(0,&desc)))return object;
    D3DLOCKED_RECT locked{};if(FAILED(created->LockRect(0,&locked,nullptr,0)))return object;
    const auto bytes_per_pixel=desc.Format==D3DFMT_R8G8B8?3u:4u;
    if(width<=0 || height<=0 || locked.Pitch<=0 || static_cast<std::uint64_t>(desc.Width)*bytes_per_pixel>static_cast<unsigned>(locked.Pitch)) {created->UnlockRect(0);return object;}
    auto* to=static_cast<std::uint8_t*>(locked.pBits);
    for(UINT row=0;row<desc.Height;++row) {
        std::memset(to,0,static_cast<std::size_t>(desc.Width)*bytes_per_pixel);
        if(pixels && row<static_cast<UINT>(height)) {
            const auto* from=static_cast<const std::uint8_t*>(pixels)+static_cast<std::size_t>(row)*width*4;
            const auto count=std::min(desc.Width,static_cast<UINT>(width));
            if(bytes_per_pixel==4)std::memmove(to,from,static_cast<std::size_t>(count)*4);
            else for(UINT x=0;x<count;++x)std::memcpy(to+x*3,from+x*4,3);
        }
        to+=locked.Pitch;
    }
    if(FAILED(created->UnlockRect(0)))return object;
    g::texture_payload+=g::Texture_Bytes(created.Get());
    object->Resource=created.Detach();*g::Memory_Usage_Field()+=static_cast<float>(double(desc.Width)*desc.Height*4);return object;
}
REIMPL_REPLACE(0x14018d520,leaf::Construct_D3d_Texture_2D_OW);
void* Copy_D3d_Texture_PO(void* self,void* source,std::uint32_t format,std::int32_t width,std::int32_t height) {
    auto* out=::new(self) alD3dTexture2D;auto* input=static_cast<alD3dTexture2D*>(source)->Resource;
    D3DSURFACE_DESC desc{};if(!input || FAILED(input->GetLevelDesc(0,&desc)))return out;
    ComPtr<IDirect3DTexture9> created;
    if(FAILED(g::Create_Empty_Texture(width==-1?desc.Width:static_cast<UINT>(width),height==-1?desc.Height:static_cast<UINT>(height),input->GetLevelCount(),static_cast<D3DFORMAT>(format),&created)))return out;
    ComPtr<IDirect3DSurface9> from,to;
    if(FAILED(input->GetSurfaceLevel(0,&from)) || FAILED(created->GetSurfaceLevel(0,&to)) || FAILED(g::Copy_Texture_Surface(to.Get(),from.Get())) || FAILED(g::Filter_Texture(created.Get())) || FAILED(created->GetLevelDesc(0,&desc)))return out;
    g::texture_payload+=g::Texture_Bytes(created.Get());
    out->Resource=created.Detach();*g::Memory_Usage_Field()+=static_cast<float>(double(desc.Width)*desc.Height*4);return out;
}
REIMPL_REPLACE(0x14018d6f0,leaf::Copy_D3d_Texture_PO);
void* Create_Embedded_Texture_PB() {
    if(!g::Device())return nullptr;
    ComPtr<IDirect3DTexture9> texture;
    if(FAILED(g::Create_Empty_Texture(256,256,1,D3DFMT_A8B8G8R8,&texture)))return nullptr;
    D3DLOCKED_RECT locked{};if(FAILED(texture->LockRect(0,&locked,nullptr,0)))return nullptr;
    const auto* source=fallback_rgb;auto* row=static_cast<std::uint8_t*>(locked.pBits);
    for(unsigned y=0;y<256;++y) {
        for(unsigned x=0;x<256;++x){auto* pixel=row+x*4;pixel[3]=255;pixel[2]=source[0];pixel[1]=source[1];pixel[0]=source[2];source+=3;}
        row+=locked.Pitch;
    }
    if(FAILED(texture->UnlockRect(0)))return nullptr;
    return new alD3dTexture2D(texture.Get());
}
REIMPL_REPLACE(0x140186210,leaf::Create_Embedded_Texture_PB);
bool Load_Texture_Resource_PB(void* self,const char* name,std::int32_t kind,std::uint8_t option) {
    const auto module=Resource_Module();if(!module)return false;
    const auto resource=FindResourceA(module,name,"TEXTURE");if(!resource)return false;
    const auto count=SizeofResource(module,resource);const auto loaded=LoadResource(module,resource);
    const void* bytes=loaded?LockResource(loaded):nullptr;if(!bytes || !count)return false;
    std::unique_ptr<g::Encoded_Texture_Source,decltype(&Free_Source)> staged(new(foundation::Allocate(sizeof(g::Encoded_Texture_Source))) g::Encoded_Texture_Source,&Free_Source);
    staged->Data=foundation::Allocate(count);staged->Bytes=count;staged->Mip_Reduction=static_cast<std::uint32_t>(kind);
    std::memcpy(staged->Data,bytes,count);auto& object=*static_cast<alD3dTexture*>(self);
    g::Release_Texture_Source(object.Resource_Fields());object.Source=staged.release();object.Mipmaps=option;return true;
}
REIMPL_REPLACE(0x1401864f0,leaf::Load_Texture_Resource_PB);
void* alD3dTexture2D_Destroy_MH(void* self) {static_cast<alD3dTexture2D*>(self)->~alD3dTexture2D();return self;}
REIMPL_REPLACE(0x14018d890,leaf::alD3dTexture2D_Destroy_MH);
void* alD3dTextureCube_Destroy_MG(void* self) {static_cast<alD3dTextureCube*>(self)->~alD3dTextureCube();return self;}
REIMPL_REPLACE(0x140198e70,leaf::alD3dTextureCube_Destroy_MG);
void* Destroy_D3d_Texture_KJ(void* self) {static_cast<alD3dTexture*>(self)->alD3dTexture::~alD3dTexture();return self;}
REIMPL_REPLACE(0x140185e50,leaf::Destroy_D3d_Texture_KJ);
void* alD3dTexture_Delete_LP(void* self,std::uint32_t flags) {return Delete<alD3dTexture>(self,flags);}
REIMPL_REPLACE(0x140186610,leaf::alD3dTexture_Delete_LP);
void* alD3dTexture2D_Delete_MN(void* self,std::uint32_t flags) {return Delete<alD3dTexture2D>(self,flags);}
REIMPL_REPLACE(0x14018df80,leaf::alD3dTexture2D_Delete_MN);
void* alD3dTextureCube_Delete_NA(void* self,std::uint32_t flags) {return Delete<alD3dTextureCube>(self,flags);}
REIMPL_REPLACE(0x140199400,leaf::alD3dTextureCube_Delete_NA);
}
REIMPL_REPLACE(0x14018d040,g::Construct_Texture_2D);
REIMPL_REPLACE(0x140186720,g::Texture_Base_Type);
REIMPL_REPLACE(0x14018e050,g::Texture_2D_Type);
REIMPL_REPLACE(0x140199470,g::Texture_Cube_Type);
