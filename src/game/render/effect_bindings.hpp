#pragma once
#include <windows.h>
#include <cstddef>
#include <cstdint>
namespace engine::graphics {
// Exact two-method ABI: deleting destructor, then parameter application.
class Effect_Binding {
public:
    static void* operator new(std::size_t);
    static void operator delete(void*) noexcept;
    virtual ~Effect_Binding();
    virtual HRESULT Apply(void* effect)=0;
};
static_assert(sizeof(Effect_Binding)==8);
enum class Engine_Parameter_Kind {
    Eye_Position,Eye_Object_Position,Cloud_Texture,Cloud_U,Cloud_V,
    Spherical_All,Spherical_Fill,Time,Fog,Distance_Fade,Fow_Texture,Fow_U,Fow_V,
    Resolution,Shadow_Distance,Light_Scale,Wind_Bend,Wind_Grass,Sky_Texture,
    World,View,Projection,View_Inverse,View_Projection,World_Inverse,
    World_Inverse_Transpose,World_View,World_View_Projection,World_View_Inverse
};
Effect_Binding* Create_Engine_Parameter(const char* semantic,void* handle);
HRESULT Apply_Engine_Parameter(Engine_Parameter_Kind,void* handle,void* effect);
HRESULT Discover_Effect_Bindings(void* effect) noexcept;
HRESULT Apply_Effect_Bindings(void* effect,void* context_a,void* context_b);
std::uint8_t* Alternate_Effect_Bindings_Storage() noexcept;
void* Transform_Pointers(void* state);
std::uint8_t* Copy_Indexed_Transforms(void* state,std::int32_t* count);
}
