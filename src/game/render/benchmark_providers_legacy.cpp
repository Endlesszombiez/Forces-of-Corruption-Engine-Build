#include "benchmark_providers.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_yi/leaf_api_yi.hpp"
#include "game/leaf/leaf_yz/leaf_api_yz.hpp"
#include "game/leaf/leaf_za/leaf_api_za.hpp"
#include "game/render/asset_manager_state.hpp"
#include "core/hook.hpp"
#include <memory>
namespace {
struct Release {void operator()(alD3dEffectInstance* p)const noexcept{p->Release();}};
std::unique_ptr<alD3dEffectInstance,Release> Material(){
 auto* p=static_cast<alD3dEffectInstance*>(leaf::Create_Named_Effect_Instance("FillRateTest"));if(p)p->AddRef();return std::unique_ptr<alD3dEffectInstance,Release>(p);
}
void* White(){return leaf::Find_Load_Texture_YI(*engine::graphics::Asset_Manager_Field<void*>(),"W_Generic_White.tga",1,1,0);}
}
namespace leaf {
void* Create_Fill_Rate_Test_YZ(std::int32_t quads){auto effect=Material();return effect?engine::graphics::Create_Fill_Benchmark(quads,*effect,White()):nullptr;}
void* Create_Fill_Rate_Test_ZA(std::int32_t triangles,std::int32_t layers){auto effect=Material();return effect?engine::graphics::Create_Vertex_Benchmark(triangles,layers,*effect,White()):nullptr;}
}
REIMPL_REPLACE(0x1401841d0,leaf::Create_Fill_Rate_Test_YZ);
REIMPL_REPLACE(0x140184580,leaf::Create_Fill_Rate_Test_ZA);
