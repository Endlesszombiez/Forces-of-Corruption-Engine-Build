#include "terrain_overlay.hpp"
#include "terrain_patch.hpp"
#include "terrain_renderer_patches.hpp"
#include "terrain_renderer_resources.hpp"
#include "terrain_visibility.hpp"
#include "camera_geometry.hpp"
#include "effect_object.hpp"
#include "transform_state.hpp"
#include "task_context.hpp"
#include "render_statistics.hpp"
#include "device_cache.hpp"
#include "game/foundation/memory.hpp"
#include "game/net/packet_pool.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include <stdexcept>
#include <system_error>
namespace engine::graphics {
namespace {
void Require(std::uintptr_t result){const auto hr=static_cast<HRESULT>(result);if(FAILED(hr))throw std::system_error(int(hr),std::system_category(),"Terrain overlay drawing");}
class Camera_Scope {
 Camera_Geometry& Camera;Camera_Geometry Saved;bool Active=true;
public:
 explicit Camera_Scope(Camera_Geometry& c):Camera(c),Saved(c){try{c.Near+=.3f;c.Far+=.3f;Update_Camera_Projection(c);leaf::Update_Camera_Frusta_QP(&c);leaf::Apply_Camera_Range_TD(&c);}catch(...){try{Restore();}catch(...){}throw;}}
 void Restore(){leaf::Apply_Camera_Range_TD(&Saved);Camera=Saved;Active=false;}
 ~Camera_Scope()noexcept{if(Active){try{Restore();}catch(...){Camera=Saved;}}}
};
class Overlay_Effect {
 alD3dEffect& Effect;bool Active=true,Pass=false;
public:
 Overlay_Effect(alD3dEffect& effect,void* context,void* task):Effect(effect){try{if(!Effect.Begin(context,task))throw std::runtime_error("Terrain overlay has no visible shader pass");Pass=true;const auto hr=Effect.Begin_Pass(0);if(FAILED(hr))Pass=false;Require(static_cast<std::uint32_t>(hr));}catch(...){Cleanup();throw;}}
 void Cleanup()noexcept{if(Pass){Pass=false;try{Effect.End_Pass();}catch(...){}}if(Active){Active=false;try{Effect.End();}catch(...){}}}
 void Finish(){Pass=false;Require(static_cast<std::uint32_t>(Effect.End_Pass()));Active=false;Require(Effect.End());}
 ~Overlay_Effect()noexcept{Cleanup();}
};
void* const Table[]={reinterpret_cast<void*>(Delete_Render_Task_78),reinterpret_cast<void*>(Render_Task_Identity),reinterpret_cast<void*>(Draw_Terrain_Overlay_Task),reinterpret_cast<void*>(Existing_Render_Task_Geometry_Fill)};
}
void Draw_Terrain_Overlay_Patch(void* object){
 if(!object)throw std::invalid_argument("Null terrain overlay patch");auto& patch=*static_cast<Terrain_Patch*>(object);if(!patch.Vertices||patch.Stride<=0)throw std::invalid_argument("Missing terrain overlay vertices");
 IUnknown* indices=nullptr;std::uint32_t triangles=1922;int vertices=1024;
 if(patch.Base){if(patch.Base->Triangle_Count<0||patch.Base->Vertex_Count<0)throw std::invalid_argument("Invalid terrain overlay base counts");indices=patch.Base->Vertices;triangles=static_cast<std::uint32_t>(patch.Base->Triangle_Count);vertices=patch.Base->Vertex_Count;}
 else{if(!patch.Owner)throw std::invalid_argument("Missing terrain overlay patch owner");indices=static_cast<Terrain_Renderer_Patches*>(patch.Owner)->Indices;}
 if(!indices)throw std::invalid_argument("Missing terrain overlay indices");D3DVERTEXBUFFER_DESC vd{};D3DINDEXBUFFER_DESC id{};Require(static_cast<IDirect3DVertexBuffer9*>(patch.Vertices)->GetDesc(&vd));Require(static_cast<IDirect3DIndexBuffer9*>(indices)->GetDesc(&id));
 if(std::uint64_t(patch.Stride)*1024>vd.Size||id.Format!=D3DFMT_INDEX16||std::uint64_t(triangles)*6>id.Size)throw std::invalid_argument("Terrain overlay range exceeds buffers");
 Require(leaf::Set_Stream_Source_MS(0,patch.Vertices,0,unsigned(patch.Stride)));Require(leaf::Set_Global_FVF_RX(patch.Format));Require(leaf::Set_Cached_Indices_LY(indices));Require(leaf::Draw_Indexed_Primitive_NA(D3DPT_TRIANGLELIST,0,0,1024,0,triangles));
 auto& stats=Statistics();auto& sample=stats.Samples[stats.Index];sample.Values[0]+=float(vertices);sample.Values[1]+=1;
}
void* Construct_Terrain_Overlay_Task(void* memory,const void* context,void* renderer,void* bounds){if(!memory||!context||!renderer||!*static_cast<void* const*>(context))throw std::invalid_argument("Missing terrain overlay task input");Construct_Base_Render_Task(memory,context,nullptr,nullptr,bounds);auto& task=*static_cast<Terrain_Overlay_Task*>(memory);task.Renderer=renderer;task.Mode=4;task.Reserved=0;task.Base.VTable=const_cast<void**>(Table);return memory;}
Terrain_Overlay_Task* Queue_Terrain_Overlay_Task(void* context,void* renderer,void* bounds){auto* task=static_cast<Terrain_Overlay_Task*>(foundation::Allocate(sizeof(Terrain_Overlay_Task)));bool initialized=false;try{Construct_Terrain_Overlay_Task(task,context,renderer,bounds);initialized=true;net::Attach_Membership(&static_cast<Render_Task_Context*>(context)->Lists[0],task,true);}catch(...){if(initialized)Delete_Render_Task_78(task,1);else foundation::Deallocate_Sized(task,sizeof(*task));throw;}return task;}
void Draw_Terrain_Overlay_Task(void* object,void* context){if(!object||!context||!*static_cast<void**>(context))throw std::invalid_argument("Missing terrain overlay draw input");auto& task=*static_cast<Terrain_Overlay_Task*>(object);if(task.Mode!=4||!task.Renderer)throw std::invalid_argument("Invalid terrain overlay task");if(*reinterpret_cast<const std::uint32_t*>(static_cast<const std::byte*>(context)+0x1c)&6)return;
 const std::uint32_t identity[]={0x3f800000,0,0,0,0,0x3f800000,0,0,0,0,0x3f800000,0};Set_World_Matrix(identity);*Inverse_Basis_Dirty_Field()=1;Camera_Scope restore(**static_cast<Camera_Geometry**>(context));try{if(Fog_Of_War_Rendering()){auto* effect=static_cast<Terrain_Renderer_Effects*>(task.Renderer)->Fog;if(!effect)throw std::invalid_argument("Missing terrain fog-of-war effect");Overlay_Effect draw(*effect,context,object);auto& visible=static_cast<Terrain_Renderer_Visibility*>(task.Renderer)->Visible;for(auto* p=visible.First;p!=visible.Last;++p)Draw_Terrain_Overlay_Patch(*p);draw.Finish();}restore.Restore();}catch(...){Invalidate_Device_Bindings();throw;}}
}
