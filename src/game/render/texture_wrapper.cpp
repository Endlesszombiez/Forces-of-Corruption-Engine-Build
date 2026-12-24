#include "game/render/texture_wrapper.hpp"
#include "game/render/texture.hpp"
#include "game/render/asset_manager_state.hpp"
#include "game/threading/thread_identity.hpp"
#include "game/foundation/memory.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_yi/leaf_api_yi.hpp"
#include "core/hook.hpp"
#include <windows.h>
#include <new>
void* TextureClass::operator new(std::size_t bytes) {return foundation::Allocate(bytes);}
void TextureClass::operator delete(void* block) noexcept {foundation::Deallocate(block);}
TextureClass::TextureClass(alD3dTexture* resource):Resource(resource),Width(0),Height(0) {
    if(Resource)Resource->AddRef();
    if(GetCurrentThreadId()==*engine::threading::Main_Id_Field<std::uint32_t>())
        leaf::Texture_Get_Size_OS(Resource,&Width,&Height);
    else Width=Height=-1;
}
void TextureClass::Release_Resource() {
    if(!Resource)return;
    try {Resource->Release();}
    catch(...) {Resource->AddRef();throw;}
    Resource=nullptr;
}
TextureClass::~TextureClass() {Release_Resource();}
void TextureClass::Destroy() {
    // Release outside the noexcept C++ destructor. Native GPU deletion may need
    // to allocate a worker-to-renderer queue entry; failure leaves both handles
    // alive and owned, so Release can be retried after the allocation failure.
    try {Release_Resource();}
    catch(...) {if(!RefCount)RefCount=1;throw;}
    delete this;
}
namespace leaf {
void* TextureClass_Construct_OZ(void* self,void* resource) {
    return ::new(self) TextureClass(static_cast<alD3dTexture*>(resource));
}
REIMPL_REPLACE(0x140271bb0,leaf::TextureClass_Construct_OZ);
void* Texture_Delete_MS(void* self,std::uint32_t flags) {
    auto* texture=static_cast<TextureClass*>(self);texture->Release_Resource();
    texture->~TextureClass();if(flags&1)foundation::Deallocate(texture);return self;
}
REIMPL_REPLACE(0x140271c20,leaf::Texture_Delete_MS);
void* Load_Texture_Wrapper_BT(const char* name,std::uint8_t allow_default,std::uint8_t option) {
    if(!name || !*name)return nullptr;
    auto* resource=static_cast<alD3dTexture*>(Find_Load_Texture_YI(
        *engine::graphics::Asset_Manager_Field<void*>(),name,allow_default,option,0));
    if(!resource) {
        Debug_Printf("Error: PGRender::Get_Texture can't Load_Texture() '%s' (allow_default = %d)\n",name,allow_default);
        return nullptr;
    }
    return new TextureClass(resource);
}
REIMPL_REPLACE(0x14025e990,leaf::Load_Texture_Wrapper_BT);
}
