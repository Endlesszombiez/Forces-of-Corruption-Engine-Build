#include "benchmark_timing.hpp"
#include "renderable_mesh.hpp"
#include "effect_instance.hpp"
#include "effect_techniques.hpp"
#include "render_features.hpp"
#include "device.hpp"
#include "scene_end.hpp"
#include "frame_time.hpp"
#include "game/timing/clock.hpp"
#include <memory>
#include <chrono>
#include <type_traits>
#include "game/application/development_session.hpp"
#include <cstdio>
#include <stdexcept>
#include <system_error>
namespace engine::graphics {
namespace {
void Check(HRESULT status){if(FAILED(status))throw std::system_error(static_cast<int>(status),std::system_category(),"Scene benchmark GPU event");}
struct Release_Query {void operator()(IDirect3DQuery9* p)const noexcept{if(p)p->Release();}};
void Synchronize(IDirect3DQuery9* query){
 Check(query->Issue(D3DISSUE_END));HRESULT status;
 do{status=query->GetData(nullptr,0,D3DGETDATA_FLUSH);}while(status==S_FALSE);
 Check(status);
}
struct Scene_End {bool Active=false;~Scene_End(){if(Active){try{End_Render_Scene();}catch(...){}}}void Finish(){Active=false;End_Render_Scene();}};
template<bool Precise,class Begin>std::conditional_t<Precise,double,std::uint32_t> Measure(void* scene,void* camera,Renderable_Mesh& provider,int index,int water,Begin begin){
 if(!provider.Submeshes.Data||provider.Submeshes.Count<1)return 0;
 auto* instance=static_cast<alD3dEffectInstance*>(provider.Submeshes.Data[0].Effect);auto* effect=instance?instance->Effect:nullptr;
 if(!effect||Select_Effect_Technique(effect,index,water)!=S_OK||!effect->Technique||effect->Lod!=index)return 0;
 auto* device=Device();if(!device)return 0;IDirect3DQuery9* raw=nullptr;
 const auto created=device->CreateQuery(D3DQUERYTYPE_EVENT,&raw);std::unique_ptr<IDirect3DQuery9,Release_Query> query(raw);if(FAILED(created)||!query)return 0;
 Render_Features().Clear_Color=0;Scene_End end;if(!begin())return 0;end.Active=true;
 Check(Clear_Render_Rectangle(D3DCLEAR_TARGET|D3DCLEAR_ZBUFFER|D3DCLEAR_STENCIL,nullptr,nullptr));
 Synchronize(query.get());
 const auto precise_start=std::chrono::steady_clock::now();const auto start=timing::Clock_Ticks();
 using Set_Camera=void(*)(void*,void*);using Render=void(*)(void*,std::uint32_t);
 reinterpret_cast<Set_Camera>((*static_cast<void***>(scene))[18])(scene,camera);
 reinterpret_cast<Render>((*static_cast<void***>(scene))[20])(scene,1);
 Synchronize(query.get());const auto elapsed=timing::Clock_Ticks()-start;
 const auto precise_elapsed=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-precise_start).count();
 end.Finish();Advance_Render_Frame_Time();
 if constexpr(Precise){
  if(engine::development::Background()&&!engine::development::Environment("EAW_FORK_CAPTURE_FRAME").empty()){std::fprintf(stderr,"Fork graphics benchmark: level=%d milliseconds=%.9f coarse_ms=%u\n",index,precise_elapsed,elapsed);std::fflush(stderr);}
  return precise_elapsed;
 }else return elapsed;
}
}
std::uint32_t Measure_Render_Effect(void* scene,void* camera,Renderable_Mesh& provider,int index,const Benchmark_Frame_Options& options){
 if(!options.Policy||!options.Recovery)throw std::invalid_argument("Scene benchmark needs frame policy and recovery");
 return Measure<false>(scene,camera,provider,index,options.Water_Level,[&]{return Begin_Render_Frame(nullptr,nullptr,1,1,1,0,options.Policy,options.Recovery);});
}
std::uint32_t Measure_Render_Effect_With_Frame(void* scene,void* camera,Renderable_Mesh& provider,int index,int water,bool(*begin)()){
 if(!begin)throw std::invalid_argument("Scene benchmark needs frame start");return Measure<false>(scene,camera,provider,index,water,begin);
}
}

namespace engine::graphics {
double Measure_Render_Effect_Milliseconds_With_Frame(void* scene,void* camera,Renderable_Mesh& provider,int index,int water,bool(*begin)()){
 if(!begin)throw std::invalid_argument("Scene benchmark needs frame start");
 return Measure<true>(scene,camera,provider,index,water,begin);
}
}
