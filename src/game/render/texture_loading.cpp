#include "game/render/texture_loading.hpp"
#include "game/render/asset_paths.hpp"
#include "game/render/texture.hpp"
#include "game/foundation/memory.hpp"
#include "game/io/file_class.hpp"
#include "game/leaf/leaf_yi/leaf_api_yi.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_za/leaf_api_za.hpp"
#include "game/leaf/leaf_yt/leaf_api_yt.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include <string>
#include <new>
#include "game/core/debug.hpp"
namespace engine::graphics {
namespace {
std::uint32_t quality=0;
struct Fallback {alD3dTexture2D* Texture=nullptr;~Fallback(){if(Texture)Texture->Release();}};
Fallback& Storage(){static Fallback storage;return storage;}
template<class T,class Construct> T* New_Texture(Construct construct){void* storage=foundation::Allocate(sizeof(T));try{return static_cast<T*>(construct(storage));}catch(...){foundation::Deallocate(storage);throw;}}
}
std::uint32_t* Texture_Quality_Field() noexcept {return &quality;}
std::uint32_t Texture_Quality() noexcept {return quality;}
alD3dTexture2D* Fallback_Texture(){auto& storage=Storage();if(!storage.Texture){auto* texture=static_cast<alD3dTexture2D*>(leaf::Create_Embedded_Texture_PB());if(texture){texture->AddRef();storage.Texture=texture;}}return storage.Texture;}
void Release_Fallback_Texture(){auto& storage=Storage();auto* texture=storage.Texture;storage.Texture=nullptr;if(texture)texture->Release();}
alD3dTexture2D* Load_Texture_2D(const char* name,bool fallback,bool mipmaps){
    std::string path(name),normalized(name);
    if(!Resolve_Asset_Path(name,path,normalized)){const auto candidate=Texture_DDS_Path(name);path=candidate;normalized=candidate;if(!Resolve_Asset_Path(candidate.c_str(),path,normalized)){
        verbose::Log("texture", "missing %s fallback=%d", name, fallback);
        Debug_Printf("*** WARNING *** alGraphicsDriver::Load_Texture - Failed to find texture (tga/dds) %s\n",name);return fallback?Fallback_Texture():nullptr;}}
    return New_Texture<alD3dTexture2D>([&](void* storage){return leaf::Construct_Texture2D_YI(storage,normalized.c_str(),path.c_str(),quality,mipmaps);});
}
alD3dTextureCube* Load_Texture_Cube(const char* name){const auto candidate=Texture_DDS_Path(name);std::string path(candidate),normalized(candidate);if(!Resolve_Asset_Path(candidate.c_str(),path,normalized))return nullptr;
    return New_Texture<alD3dTextureCube>([&](void* storage){auto* texture=::new(storage) alD3dTextureCube;try{texture->Name=normalized;texture->Label=Texture_Path_Base(path.c_str())+".tga";FileClass file(path);Stage_Texture_Source(texture->Resource_Fields(),file,0,true);texture->Schedule_Create();}catch(...){texture->~alD3dTextureCube();throw;}return texture;});
}
alD3dTexture2D* Load_Texture_Stream(FileClass& stream,bool fallback,bool mipmaps){if(!stream.Open(FILE_ACCESS_READ,false)){Debug_Printf("*** WARNING *** alGraphicsDriver::Load_Texture - Failed to find texture %s\n",stream.Get_Filename());return fallback?Fallback_Texture():nullptr;}stream.Close();return New_Texture<alD3dTexture2D>([&](void* storage){return leaf::Construct_Texture_From_Stream_YT(storage,&stream,quality,mipmaps);});}
}
namespace leaf {
void* Load_Texture2D_YI(const char* name,std::uint8_t fallback,std::uint8_t mipmaps){return engine::graphics::Load_Texture_2D(name,fallback!=0,mipmaps!=0);}
REIMPL_REPLACE(0x14013db20,leaf::Load_Texture2D_YI);
void* Load_Cube_Texture_TX(const char* name){return engine::graphics::Load_Texture_Cube(name);}
REIMPL_REPLACE(0x14013de10,leaf::Load_Cube_Texture_TX);
void* Load_Texture_With_Fallback_ZA(void* stream,std::uint8_t fallback,std::uint8_t mipmaps){return engine::graphics::Load_Texture_Stream(*static_cast<FileClass*>(stream),fallback!=0,mipmaps!=0);}
REIMPL_REPLACE(0x14013dd10,leaf::Load_Texture_With_Fallback_ZA);
}
REIMPL_REPLACE(0x14013ec30,engine::graphics::Texture_Quality);
REIMPL_REPLACE(0x1407eb0b0,engine::graphics::Release_Fallback_Texture);
