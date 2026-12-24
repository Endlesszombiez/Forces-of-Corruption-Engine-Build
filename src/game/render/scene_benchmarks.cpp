#include "scene_benchmarks.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include <bit>
#include <cstring>
#include <stdexcept>
namespace engine::graphics {
namespace {
constexpr float identity[12]={1,0,0,0,0,1,0,0,0,0,1,0};
// These owners always release the local provider hold before the scene, as in
// the recovered success path. Scene membership then performs final provider
// destruction before light/base teardown. Native providers have nonthrowing
// detach/destruction;their scene has no terrain or externally owned objects.
struct Objects {
 Renderable_Mesh* Provider;Scene* Owner=nullptr;
 explicit Objects(Renderable_Mesh* p):Provider(p){if(!p)throw std::runtime_error("Cannot create scene benchmark provider");p->AddRef();}
 ~Objects(){Provider->Release();if(Owner)Owner->Release();}
 void Set_Scene(Simple_Scene_Members* p){Owner=reinterpret_cast<Scene*>(p);Owner->AddRef();}
};
Simple_Scene_Members* Legacy_Scene(Simple_Scene_Frame render){
 auto* memory=foundation::Allocate(sizeof(Simple_Scene_Members));
 try{return static_cast<Simple_Scene_Members*>(Construct_Simple_Scene_With_Frame(memory,render));}
 catch(...){foundation::Deallocate_Sized(memory,sizeof(Simple_Scene_Members));throw;}
}
template<bool Vertex,class Create,class Measure>auto Run(double* output,Renderable_Mesh* provider,Create create,Measure measure){
 Objects objects(provider);if(!output)throw std::invalid_argument("Missing scene benchmark output");
 provider->Set_Transform(identity);auto camera=Make_Scene_Benchmark_Camera(Vertex);
 objects.Set_Scene(create());Add_Simple_Scene_Object(objects.Owner,provider);
 constexpr unsigned count=Vertex?2:4;std::array<std::uint32_t,count> times{};
 std::uint32_t width=0,height=0;if constexpr(!Vertex)leaf::Get_Render_Dimensions_LL(&width,&height,nullptr);
 for(unsigned level=0;level<count;++level){
  const auto elapsed=measure(objects.Owner,&camera,*provider,static_cast<int>(level));times[level]=static_cast<std::uint32_t>(elapsed);
  if(elapsed){if constexpr(Vertex)output[level]=250.0/static_cast<double>(elapsed);
   else output[level]=(static_cast<double>(std::bit_cast<std::int32_t>(width))*static_cast<double>(std::bit_cast<std::int32_t>(height)))*(.15/static_cast<double>(elapsed));}
 }
 // Camera is a value object;original140140500 is RET0,not an external cleanup.
 return times;
}
}
Camera_Geometry Make_Scene_Benchmark_Camera(bool vertex){
 Camera_Geometry camera{};leaf::Construct_Float_Defaults_KJ(&camera);
 std::memcpy(camera.Transform,identity,sizeof identity);camera.Transform[11]=1;
 leaf::Invert_Affine_Matrix_RC(&camera,camera.Inverse);leaf::Update_Camera_Frusta_QP(&camera);
 camera.Orthographic=1;camera.Left=camera.Bottom=vertex?-500.f:-.5f;camera.Right=camera.Top=vertex?500.f:.5f;
 Update_Camera_Projection(camera);leaf::Update_Camera_Frusta_QP(&camera);
 camera.Near=.5f;camera.Far=10;Update_Camera_Projection(camera);leaf::Update_Camera_Frusta_QP(&camera);return camera;
}
std::array<std::uint32_t,4> Measure_Fill_Rates(double* output,alD3dEffectInstance& effect,void* texture,const Scene_Benchmark_Options& options){
 return Run<false>(output,Create_Fill_Benchmark(150,effect,texture),[&]{return Create_Simple_Scene(options.Scene);},[&](void* scene,void* camera,Renderable_Mesh& provider,int level){return Measure_Render_Effect(scene,camera,provider,level,options.Frame);});
}
std::array<std::uint32_t,2> Benchmark_Render_Effects(double* output,alD3dEffectInstance& effect,void* texture,const Scene_Benchmark_Options& options){
 return Run<true>(output,Create_Vertex_Benchmark(10000,25,effect,texture),[&]{return Create_Simple_Scene(options.Scene);},[&](void* scene,void* camera,Renderable_Mesh& provider,int level){return Measure_Render_Effect(scene,camera,provider,level,options.Frame);});
}
std::array<std::uint32_t,4> Measure_Fill_Rates_With_Services(double* output,Renderable_Mesh* provider,const Scene_Benchmark_Services& services){
 return Run<false>(output,provider,[&]{if(!services.Render||!services.Measure)throw std::invalid_argument("Incomplete scene benchmark services");return Legacy_Scene(services.Render);},[&](void* scene,void* camera,Renderable_Mesh& mesh,int level){return services.Precise?services.Precise(scene,camera,&mesh,level):static_cast<double>(services.Measure(scene,camera,&mesh,level));});
}
std::array<std::uint32_t,2> Benchmark_Render_Effects_With_Services(double* output,Renderable_Mesh* provider,const Scene_Benchmark_Services& services){
 return Run<true>(output,provider,[&]{if(!services.Render||!services.Measure)throw std::invalid_argument("Incomplete scene benchmark services");return Legacy_Scene(services.Render);},[&](void* scene,void* camera,Renderable_Mesh& mesh,int level){return services.Precise?services.Precise(scene,camera,&mesh,level):static_cast<double>(services.Measure(scene,camera,&mesh,level));});
}
}
