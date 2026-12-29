#include "frame_tape.hpp"
#include "material_frame.hpp"
#include "texture_budget.hpp"
#include "game/render/texture.hpp"
#include "game/render/render_thread.hpp"
#include "game/render/callback_queue.hpp"
#include "game/render/memory_usage.hpp"
#include "game/foundation/memory.hpp"
#include "game/io/file_class.hpp"
#include <new>
namespace g=engine::graphics;
namespace engine::graphics {
namespace {
constexpr Texture_Runtime_Type base_type{0,nullptr};
constexpr Texture_Runtime_Type texture_2d_type{0,&base_type};
constexpr Texture_Runtime_Type texture_cube_type{0,&base_type};
}
const Texture_Runtime_Type* Texture_Base_Type() noexcept {return &base_type;}
const Texture_Runtime_Type* Texture_2D_Type() noexcept {return &texture_2d_type;}
const Texture_Runtime_Type* Texture_Cube_Type() noexcept {return &texture_cube_type;}
std::string Texture_Path_Base(const char* path) {
    std::string result(path);
    if(auto dot=result.find_last_of('.');dot!=std::string::npos)result.resize(dot);
    for(auto& ch:result)if(ch>='A' && ch<='Z')ch=static_cast<char>(ch-'A'+'a');
    return result;
}
void* Construct_Texture_2D(void* storage) {return ::new(storage) alD3dTexture2D;}
}
void* alTexture::operator new(std::size_t bytes) {return foundation::Allocate(bytes);}
void alTexture::operator delete(void* block) noexcept {foundation::Deallocate(block);}
alD3dTexture::alD3dTexture():Name("unnamed"),Date(0),Label(),Mipmaps(1),Source(nullptr) {}
alD3dTexture::~alD3dTexture() {g::Release_Texture_Source(Resource_Fields());}
const g::Texture_Runtime_Type* alD3dTexture::Runtime_Type() const noexcept {return g::Texture_Base_Type();}
g::Texture_Resource_Fields& alD3dTexture::Resource_Fields() noexcept {
    // MSVC field view shared with recovered source adapters; offsets asserted
    // above. This function does not construct another texture object.
    return *reinterpret_cast<g::Texture_Resource_Fields*>(this);
}
void alD3dTexture::Schedule_Create() {
    if(g::Is_Render_Thread())(void)Create_GPU();
    else g::Enqueue_Before(+[](void* object) {(void)static_cast<alD3dTexture*>(object)->Create_GPU();},this);
}
void alD3dTexture::Reload_File(std::uint32_t quality) {
    ++g::frames::resource_revision;
    auto path=g::Texture_Path_Base(Label.c_str());
    for(const char* suffix:{".tga",".dds"}) {
        FileClass file(path+suffix);
        if(!file.Open(FILE_ACCESS_READ,false))continue;
        file.Close();
        if(g::Stage_Texture_Source(Resource_Fields(),file,quality,Mipmaps!=0))(void)Create_GPU();
        return;
    }
}
bool alD3dTexture::Save_DDS(const char* filename) const noexcept {return g::Save_Texture_DDS(Native_Texture(),filename);}
alD3dTexture2D::alD3dTexture2D():Resource(nullptr),Flag80(0) {g::materials::texture2d.Register(this);}
alD3dTexture2D::alD3dTexture2D(IDirect3DTexture9* texture):alD3dTexture2D() {
    Resource=texture;
    if(Resource) {
        Resource->AddRef();g::texture_payload+=g::Texture_Bytes(Resource);D3DSURFACE_DESC desc{};
        if(SUCCEEDED(Resource->GetLevelDesc(0,&desc)))*g::Memory_Usage_Field()+=static_cast<float>(double(desc.Width)*desc.Height*4);
    }
}
alD3dTexture2D::~alD3dTexture2D() {g::Release_Texture_2D_Storage(Resource_Fields());}
void alD3dTexture2D::Destroy() {(void)g::Destroy_Render_Object(this);}
const g::Texture_Runtime_Type* alD3dTexture2D::Runtime_Type() const noexcept {return g::Texture_2D_Type();}
std::uint32_t alD3dTexture2D::Kind() const noexcept {return 0;}
IDirect3DBaseTexture9* alD3dTexture2D::Native_Texture() const noexcept {return Resource;}
HRESULT alD3dTexture2D::Create_GPU() noexcept {return g::Create_Texture_2D_Resource(Resource_Fields());}
alD3dTextureCube::alD3dTextureCube():Resource(nullptr) {g::materials::cube.Register(this);}
alD3dTextureCube::alD3dTextureCube(IDirect3DCubeTexture9* texture):alD3dTextureCube() {
    Resource=texture;if(Resource){Resource->AddRef();g::texture_payload+=6*g::Texture_Bytes(Resource);}
}
alD3dTextureCube::~alD3dTextureCube() {g::Release_Texture_Cube_Storage(Resource_Fields());}
const g::Texture_Runtime_Type* alD3dTextureCube::Runtime_Type() const noexcept {return g::Texture_Cube_Type();}
std::uint32_t alD3dTextureCube::Kind() const noexcept {return 1;}
IDirect3DBaseTexture9* alD3dTextureCube::Native_Texture() const noexcept {return Resource;}
HRESULT alD3dTextureCube::Create_GPU() noexcept {return g::Create_Texture_Cube_Resource(Resource_Fields());}
