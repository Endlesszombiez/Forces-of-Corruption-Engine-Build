#include "primitive_fill_benchmark.hpp"
#include "texture_cache.hpp"
#include "texture.hpp"
#include "draw_scope.hpp"
#include "primitive_buffers.hpp"
#include "postprocess_resources.hpp"
#include "stream_drawing.hpp"
#include "primitive_topology.hpp"
#include "render_statistics.hpp"
#include "device.hpp"
#include "frame_time.hpp"
#include "scene_end.hpp"
#include "game/timing/clock.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_mf/leaf_api_mf.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include <bit>
#include <cstring>
#include <memory>
#include <stdexcept>
#include <system_error>
namespace engine::graphics {
namespace {
void Check(HRESULT status){if(FAILED(status))throw std::system_error(static_cast<int>(status),std::system_category(),"Primitive fill benchmark");}
constexpr float identity[12]={1,0,0,0,0,1,0,0,0,0,1,0};
struct Texture_Release {void operator()(alD3dTexture* p)const{if(p)p->Release();}};
class Priority {
 HANDLE Process=GetCurrentProcess();bool Active=false;
public:
 DWORD Before=0,During=0;bool Applied=false;
 Priority(){Before=GetPriorityClass(Process);if(!Before)throw std::system_error(GetLastError(),std::system_category(),"Benchmark process priority");Applied=SetPriorityClass(Process,REALTIME_PRIORITY_CLASS)!=FALSE;Active=true;During=GetPriorityClass(Process);}
 void Restore(){if(!Active)return;if(!SetPriorityClass(Process,Before))throw std::system_error(GetLastError(),std::system_category(),"Restore benchmark process priority");Active=false;}
 ~Priority(){if(Active&&!SetPriorityClass(Process,Before))OutputDebugStringA("Cannot restore benchmark process priority\n");}
};
struct Scene_End {
 bool Active=false;
 ~Scene_End(){if(Active){try{End_Render_Scene();}catch(...){}}}
 void Finish(){Active=false;End_Render_Scene();}
};
struct Vertex {float X,Y,Z;std::uint32_t Color;float U,V;};
static_assert(sizeof(Vertex)==24);
struct Vertex_Lock {
 Dynamic_Vertex_Buffer& Buffer;int Pending;bool Locked=false,Complete=false;
 explicit Vertex_Lock(Dynamic_Vertex_Buffer& buffer):Buffer(buffer),Pending(buffer.Pending){}
 ~Vertex_Lock(){if(Locked)Unlock_Dynamic_Vertex_Buffer(&Buffer);if(!Complete)Buffer.Pending=Pending;}
 void Unlock(){Locked=false;Check(Unlock_Dynamic_Vertex_Buffer(&Buffer));}
};
void Draw_Quad(alD3dTexture* texture){
 auto* buffer=Primitive_Vertex_24();auto* indices=Primitive_Indices();if(!buffer||!indices)throw std::logic_error("Primitive buffers are not initialized");
 Vertex_Lock lock(*buffer);std::uint64_t address=0;Lock_Stream_Vertices(4,&address);if(!address)throw std::runtime_error("Primitive benchmark vertex lock failed");lock.Locked=true;
 constexpr Vertex quad[]={{-20,20,0,0xff,0,1},{20,20,0,0xff,1,1},{20,-20,0,0xff,1,0},{-20,-20,0,0xff,0,0}};
 std::memcpy(reinterpret_cast<void*>(address),quad,sizeof quad);
 // Cached hits return residual pointers rather than HRESULTs in these ABIs.
 leaf::Set_Texture_Cached_OV(0,texture);leaf::Cache_Sampler_State_MF(0,1,1);leaf::Cache_Sampler_State_MF(0,2,1);
 Statistics().Samples[Statistics().Index].Values[1]+=1;
 // Alpha mode2 never reads the stencil-only quality setting;quality0 is exact.
 detail::Primitive_Draw_Scope mode(2,0,0,0);Check(mode.Status);lock.Unlock();
 if(indices->Pending>0){Check(Unlock_Dynamic_Index_Buffer(indices));Draw_Indexed_Stream_Range(*buffer,4,*indices,1);}
 else{
  auto* quad_indices=Postprocess().Resources.Indices;if(!quad_indices)throw std::logic_error("Primitive quad indices are not initialized");
  Check(static_cast<HRESULT>(leaf::Set_Cached_Indices_LY(quad_indices)));Check(static_cast<HRESULT>(leaf::Set_Global_FVF_RX(buffer->Format)));Check(static_cast<HRESULT>(leaf::Set_Stream_Source_MS(0,buffer->Buffer,0,24)));
  Check(static_cast<HRESULT>(leaf::Draw_Indexed_Primitive_NA(Primitive_Types[0],buffer->Position,0,buffer->Pending,0,(buffer->Pending>>2)*2)));
  buffer->Position=std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(buffer->Position)+static_cast<std::uint32_t>(buffer->Pending));buffer->Pending=0;
 }
 lock.Complete=true;Check(mode.Finish(S_OK));
}
template<class Begin>Primitive_Fill_Result Run(Texture_Cache& cache,Begin begin){
 auto* borrowed=cache.Find_Load("missing_texture_xxx.tga",true,true,0);if(borrowed)borrowed->AddRef();std::unique_ptr<alD3dTexture,Texture_Release> texture(borrowed);
 auto camera=Make_Primitive_Fill_Camera();leaf::Apply_Camera_Range_TD(&camera);
 constexpr std::uint32_t world[]={0x3f800000,0,0,0,0,0x3f800000,0,0,0,0,0x3f800000,0xc1200000};leaf::Set_Matrix_And_Enable_SQ(world);
 auto frame=[&](bool draw){Scene_End end;if(!begin())throw std::runtime_error("Primitive benchmark frame start rejected");end.Active=true;if(draw)for(unsigned i=0;i<600;++i)Draw_Quad(texture.get());end.Finish();Advance_Render_Frame_Time();};
 for(unsigned i=0;i<5;++i)frame(false);
 Priority priority;const auto start=timing::Clock_Ticks();frame(true);for(unsigned i=0;i<5;++i)frame(false);const auto elapsed=timing::Clock_Ticks()-start;priority.Restore();
 std::uint32_t width=0,height=0;leaf::Get_Render_Dimensions_LL(&width,&height,nullptr);
 return {Primitive_Fill_Rate(width,height,elapsed),elapsed,priority.Before,priority.During,priority.Applied};
}
}
Camera_Geometry Make_Primitive_Fill_Camera(){
 Camera_Geometry camera{};leaf::Construct_Float_Defaults_KJ(&camera);std::memcpy(camera.Transform,identity,sizeof identity);leaf::Invert_Affine_Matrix_RC(&camera,camera.Inverse);leaf::Update_Camera_Frusta_QP(&camera);
 camera.Orthographic=1;camera.Left=camera.Bottom=-20;camera.Right=camera.Top=20;Update_Camera_Projection(camera);leaf::Update_Camera_Frusta_QP(&camera);
 camera.Near=1;camera.Far=100;Update_Camera_Projection(camera);leaf::Update_Camera_Frusta_QP(&camera);return camera;
}
double Primitive_Fill_Rate(std::uint32_t width,std::uint32_t height,std::uint32_t ms) noexcept {const auto pixels=std::bit_cast<std::int32_t>(width*height*600u);return static_cast<double>(pixels)/static_cast<double>(static_cast<float>(ms)*1000.f);}
Primitive_Fill_Result Benchmark_Primitive_Fill_Rate(Texture_Cache& cache,Frame_Start_Policy policy,Frame_Start_Recovery recovery){if(!policy||!recovery)throw std::invalid_argument("Primitive benchmark needs frame policy and recovery");return Run(cache,[&]{return Begin_Render_Frame(nullptr,nullptr,1,1,1,0,policy,recovery);});}
Primitive_Fill_Result Benchmark_Primitive_Fill_Rate_With_Frame(Texture_Cache& cache,bool(*begin)()){if(!begin)throw std::invalid_argument("Primitive benchmark needs frame start");return Run(cache,begin);}
}
