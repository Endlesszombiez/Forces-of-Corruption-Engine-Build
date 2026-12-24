#include "game/render/texture.hpp"
#include "game/leaf/leaf_ns/leaf_api_ns.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "core/hook.hpp"
namespace {
template<class Fn> Fn Slot(void* object,std::size_t slot) {return (*static_cast<Fn**>(object))[slot];}
template<class T> struct TextureResource {std::uint8_t Padding[0x78];T* Resource;};
static_assert(offsetof(TextureResource<IDirect3DTexture9>,Resource)==0x78);
static_assert(offsetof(TextureResource<IDirect3DCubeTexture9>,Resource)==0x78);
using Word=std::uintptr_t;
}
namespace leaf {
std::uint32_t alD3dTexture2D_Get_Size_NS(void* self, std::uint32_t* width, std::uint32_t* height) {
    if (width) *width = 0;
    if (height) *height = 0;
    auto* texture = static_cast<TextureResource<IDirect3DTexture9>*>(self)->Resource;
    if (!texture) return 0;
    D3DSURFACE_DESC desc;
    // IDirect3DTexture9 slot 17: GetLevelDesc; source 14018d9f0 uses D3DXCreateTexture.
    auto result = static_cast<std::uint32_t>(texture->GetLevelDesc(0, &desc));
    if (result == 0) {
        if (width) result = *width = desc.Width;
        if (height) result = *height = desc.Height;
    }
    return result;
}
REIMPL_REPLACE(0x14018db50, leaf::alD3dTexture2D_Get_Size_NS);
std::uint32_t alD3dTextureCube_Get_Size_NS(void* self, std::uint32_t* width, std::uint32_t* height) {
    if (width) *width = 0;
    if (height) *height = 0;
    auto* texture = static_cast<TextureResource<IDirect3DCubeTexture9>*>(self)->Resource;
    if (!texture) return 0;
    D3DSURFACE_DESC desc;
    // IDirect3DCubeTexture9 slot 17: GetLevelDesc; created by 140199320.
    auto result = static_cast<std::uint32_t>(texture->GetLevelDesc(0, &desc));
    if (result == 0) {
        if (width) result = *width = desc.Width;
        if (height) result = *height = desc.Height;
    }
    return result;
}
REIMPL_REPLACE(0x140199290, leaf::alD3dTextureCube_Get_Size_NS);
Word Texture_Get_Size_OS(void* self,void* width_raw,void* height_raw) {
    auto* width=static_cast<std::uint32_t*>(width_raw); auto* height=static_cast<std::uint32_t*>(height_raw);
    if(!self) return 0;
    // alD3dTexture slot 6: 2D 14018d9d0 returns 0; cube 140199300 returns 1.
    using Kind=std::uint32_t (*)(void*);
    auto kind=Slot<Kind>(self,6)(self);
    if(kind==0) return alD3dTexture2D_Get_Size_NS(self,width,height);
    kind=Slot<Kind>(self,6)(self);
    if(kind==1) return alD3dTextureCube_Get_Size_NS(self,width,height);
    return kind;
}
REIMPL_REPLACE(0x14013e360,leaf::Texture_Get_Size_OS);
}
namespace leaf_f {
std::int32_t Get_Cached_Value_1C(CachedPairOwner* self) {
    if (self->Cache_1c >= 0) {
        return self->Cache_1c;
    }
    std::int32_t result = 0;
    if (self->Source_10 != nullptr) {
        std::int32_t first = 0;
        std::int32_t second = 0;
        leaf::Texture_Get_Size_OS(self->Source_10, &first, &second);
        self->Cache_1c = second;
        self->Cache_18 = first;
        result = second;
    }
    return result;
}
REIMPL_REPLACE(0x140271c80, Get_Cached_Value_1C);
std::int32_t Get_Cached_Value_18(CachedPairOwner* self) {
    if (self->Cache_18 >= 0) {
        return self->Cache_18;
    }
    std::int32_t result = 0;
    if (self->Source_10 != nullptr) {
        std::int32_t first = 0;
        std::int32_t second = 0;
        leaf::Texture_Get_Size_OS(self->Source_10, &first, &second);
        self->Cache_1c = second;
        self->Cache_18 = first;
        result = first;
    }
    return result;
}
REIMPL_REPLACE(0x140271cd0, Get_Cached_Value_18);
}
