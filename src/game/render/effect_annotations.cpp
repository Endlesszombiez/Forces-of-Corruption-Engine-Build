#include "game/render/effect_annotations.hpp"
#include "game/render/effect_parameters.hpp"
#include "game/model/vertex_types.hpp"
#include "game/leaf/leaf_og/leaf_api_og.hpp"
#include "core/hook.hpp"
#include <d3d9.h>
#include <cstring>
namespace engine::graphics {
namespace {
template<class T> T& Field(void* owner,std::size_t offset) { return *reinterpret_cast<T*>(static_cast<std::byte*>(owner)+offset); }
template<class Fn> Fn Slot(void* object,unsigned index) { return reinterpret_cast<Fn>((*static_cast<void***>(object))[index]); }
struct Effect_Description { const char* Creator;unsigned Parameters,Techniques,Functions; };
static_assert(sizeof(Effect_Description)==0x18);
struct Mapping { const char* Name;int Value; };
constexpr Mapping Phases[]={{"Opaque",3},{"TerrainMesh",1},{"Occluded",4},{"Transparent",8},{"Shadow",6},{"Fissure",2},{"Water",7},{"Heat",11}};
constexpr Mapping Processing[]={{"Mesh",1},{"RSkin",2},{"Tree",3},{"Grass",4},{"ShadowVolume",5},{"RSkinShadowVolume",6}};
template<std::size_t Count> void Map(const Mapping (&table)[Count],const char* text,int& value) noexcept {
    for(const auto& item:table)if(_stricmp(text,item.Name)==0) { value=item.Value;return; }
}
}
HRESULT Read_Effect_Annotations(void* owner) noexcept {
    if(!owner)return E_POINTER;auto* effect=Field<void*>(owner,0x68);if(!effect)return E_POINTER;
    int phase=3,processing=Field<int>(owner,0x24),vertex=Field<int>(owner,0x94);
    Effect_Description info{};auto status=Slot<HRESULT(*)(void*,Effect_Description*)>(effect,3)(effect,&info);if(FAILED(status))return status;
    for(unsigned index=0;index<info.Parameters;++index) {
        auto* parameter=Slot<void*(*)(void*,void*,unsigned)>(effect,8)(effect,nullptr,index);if(!parameter)return D3DERR_INVALIDCALL;
        Effect_Parameter_Description desc{};status=Slot<HRESULT(*)(void*,void*,Effect_Parameter_Description*)>(effect,4)(effect,parameter,&desc);if(FAILED(status))return status;
        if(desc.Type!=4)continue;if(!desc.Name)return D3DERR_INVALIDCALL;
        enum class Kind { Phase,Processing,Vertex };Kind kind;
        if(_stricmp(desc.Name,"_ALAMO_RENDER_PHASE")==0)kind=Kind::Phase;
        else if(_stricmp(desc.Name,"_ALAMO_VERTEX_PROC")==0)kind=Kind::Processing;
        else if(_stricmp(desc.Name,"_ALAMO_VERTEX_TYPE")==0)kind=Kind::Vertex;
        else continue;
        const char* value=nullptr;status=Slot<HRESULT(*)(void*,void*,const char**)>(effect,51)(effect,parameter,&value);if(FAILED(status))return status;
        if(!value)return D3DERR_INVALIDCALL;
        switch(kind) {
        case Kind::Phase:Map(Phases,value,phase);break;
        case Kind::Processing:Map(Processing,value,processing);break;
        case Kind::Vertex:vertex=model::Find_Vertex_Type(value);break;
        }
    }
    Field<int>(owner,0x20)=phase;Field<int>(owner,0x24)=processing;Field<int>(owner,0x94)=vertex;return S_OK;
}
}
namespace leaf {
void alD3dEffect_Read_Annotations_OG(void* owner) { (void)engine::graphics::Read_Effect_Annotations(owner); }
REIMPL_REPLACE(0x1401b0690,leaf::alD3dEffect_Read_Annotations_OG);
}
