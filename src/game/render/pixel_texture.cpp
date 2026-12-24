#include "pixel_texture.hpp"
#include "texture.hpp"
#include "render_thread.hpp"
#include <stdexcept>
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include <memory>
namespace engine::graphics {
namespace {constexpr D3DFORMAT formats[]={D3DFMT_A8R8G8B8,D3DFMT_R8G8B8};}
alD3dTexture2D* Create_Pixel_Texture(std::int32_t width,std::uint32_t height,const void* pixels,std::uint32_t format) {
 // Original table140a12508, confirmed from the shipped PE. No image access.
 if(format>1 || width<=0 || !height || height>INT_MAX)return nullptr;
 if(!Is_Render_Thread())throw std::logic_error("Pixel textures require the renderer thread");
 std::unique_ptr<void,decltype(&foundation::Deallocate)> memory(foundation::Allocate(sizeof(alD3dTexture2D)),foundation::Deallocate);
 auto* object=static_cast<alD3dTexture2D*>(leaf::Construct_D3d_Texture_2D_OW(memory.get(),width,static_cast<int>(height),pixels,formats[format]));
 memory.release();std::unique_ptr<alD3dTexture2D> owned(object);
 if(!object->Resource)return nullptr;
 return owned.release();
}
alD3dTexture2D* Copy_Pixel_Texture(void* source,std::uint32_t format) {
 if(format>1 || !source || static_cast<alD3dTexture*>(source)->Kind()!=0)return nullptr;
 if(!Is_Render_Thread())throw std::logic_error("Pixel texture copies require the renderer thread");
 std::unique_ptr<void,decltype(&foundation::Deallocate)> memory(foundation::Allocate(sizeof(alD3dTexture2D)),foundation::Deallocate);
 auto* object=static_cast<alD3dTexture2D*>(leaf::Copy_D3d_Texture_PO(memory.get(),source,formats[format],-1,-1));
 memory.release();std::unique_ptr<alD3dTexture2D> owned(object);if(!object->Resource)return nullptr;return owned.release();
}
}
namespace leaf {
void* Create_Texture2D_For_Format_BY(std::int32_t width,std::uint32_t height,const void* pixels,std::uint32_t format) {
 return engine::graphics::Create_Pixel_Texture(width,height,pixels,format);
}
REIMPL_REPLACE(0x14013e1b0,Create_Texture2D_For_Format_BY);
void* Copy_Texture_For_Format_PS(void* source,std::uint32_t format){return engine::graphics::Copy_Pixel_Texture(source,format);}
REIMPL_REPLACE(0x14013e250,Copy_Texture_For_Format_PS);
}
