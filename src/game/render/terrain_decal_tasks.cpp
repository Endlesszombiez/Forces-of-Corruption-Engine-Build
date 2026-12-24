#include "terrain_decal_tasks.hpp"
#include "terrain_decal_projection.hpp"
#include "terrain_shadow_resources.hpp"
#include "camera_geometry.hpp"
#include "stream_drawing.hpp"
#include "transform_state.hpp"
#include "task_context.hpp"
#include "render_features.hpp"
#include "asset_manager.hpp"
#include "asset_manager_state.hpp"
#include "texture.hpp"
#include "device_cache.hpp"
#include "game/foundation/memory.hpp"
#include "game/foundation/array_storage.hpp"
#include "game/net/packet_pool.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_mf/leaf_api_mf.hpp"
#include <cstring>
#include <stdexcept>
#include <system_error>
#include <utility>
#include <span>
namespace engine::graphics {
namespace {
Terrain_Decal_Source* Source(void* renderer) noexcept {return renderer?*reinterpret_cast<Terrain_Decal_Source**>(static_cast<std::byte*>(renderer)+8):nullptr;}
void Validate_Source(const Terrain_Decal_Source* source){if(!source||source->Decals.ActiveCount<0||(source->Decals.ActiveCount&&!source->Decals.Vector))throw std::invalid_argument("Invalid terrain decal source");}
void Require(HRESULT result){if(FAILED(result))throw std::system_error(static_cast<int>(result),std::system_category(),"Terrain decal drawing");}
class Draw_Camera {
 Camera_Geometry& Current;Camera_Geometry Saved;bool Active=true;
public:
 explicit Draw_Camera(Camera_Geometry& camera):Current(camera),Saved(camera){
  (void)Transforms();
  try{Current.Near+=.3f;Current.Far+=.3f;Update_Camera_Projection(Current);leaf::Update_Camera_Frusta_QP(&Current);leaf::Apply_Camera_Range_TD(&Current);}
  catch(...){try{Restore();}catch(...){}throw;}
 }
 void Restore(){leaf::Apply_Camera_Range_TD(&Saved);Current=Saved;Active=false;}
 ~Draw_Camera()noexcept{if(Active){try{Restore();}catch(...){Current=Saved;}}}
};
void* const Table[]={reinterpret_cast<void*>(Delete_Render_Task_78),reinterpret_cast<void*>(Render_Task_Identity),reinterpret_cast<void*>(Draw_Terrain_Decal_Task),reinterpret_cast<void*>(Fill_Terrain_Decal_Task)};
void Initialize_Task(void* memory,const void* context,void* renderer,void* bounds,int quality){
 if(!memory||!context||!renderer||!*static_cast<Camera_Geometry* const*>(context))throw std::invalid_argument("Missing terrain decal task input");
 Construct_Base_Render_Task(memory,context,nullptr,nullptr,bounds);auto& task=*static_cast<Terrain_Decal_Task*>(memory);task.Renderer=renderer;task.Mode=1;task.Quality=quality;task.Base.VTable=const_cast<void**>(Table);
}
void Select(Terrain_Decal_Task& task,const void* context){std::uint32_t vertices=0,indices=0;Collect_Terrain_Decal_Buckets(task.Renderer,**static_cast<Camera_Geometry* const*>(context),&vertices,&indices,task.Quality);task.Base.Pending=vertices;task.Base.Status=indices;}
}
bool Terrain_Decal_Source_Projection_Requires_Quality(void* terrain) noexcept {const auto* s=static_cast<const Terrain_Decal_Source*>(terrain);if(!s||!s->Decals.Vector)return false;for(int i=0;i<s->Decals.ActiveCount;++i)if(s->Decals.Vector[i]&&Terrain_Decal_Projection_Requires_Quality(*s->Decals.Vector[i]))return true;return false;}
void Update_Terrain_Decals(void* terrain,int quality){
 auto* source=static_cast<Terrain_Decal_Source*>(terrain);Validate_Source(source);auto& v=source->Decals;int count=v.ActiveCount;
 for(int index=0;index<count;++index){auto* decal=v.Vector[index];if(!decal)throw std::invalid_argument("Null terrain decal reference");Set_Terrain_Decal_Source(*decal,source,quality);Update_Terrain_Decal_Age(decal);
  if(decal->State){std::memmove(v.Vector+index,v.Vector+index+1,std::size_t(v.ActiveCount-index-1)*sizeof(*v.Vector));--v.ActiveCount;decal->Release();
   // Original137242 exits after one removal if any entries remain.
   if(--count!=0)return;--index;
  }
 }
}
bool Decal_Source_Requires_Quality(void* renderer)noexcept{const auto* s=Source(renderer);if(!s||!s->Decals.Vector)return false;for(int i=0;i<s->Decals.ActiveCount;++i)if(s->Decals.Vector[i]&&(Terrain_Decal_Projection_Requires_Quality(*s->Decals.Vector[i])||s->Decals.Vector[i]->Mode==12||(s->Decals.Vector[i]->Mode==8&&Render_Features().Stencil)))return true;return false;}
void Collect_Terrain_Decal_Buckets(void* renderer,const Camera_Geometry& camera,std::uint32_t* vertices,std::uint32_t* indices,int quality){
 if(!renderer||!vertices||!indices)throw std::invalid_argument("Missing decal selection input");auto* source=Source(renderer);Validate_Source(source);Update_Terrain_Decals(source,quality);
 struct Selection{Terrain_Decal_Bucket Buckets[14]{};~Selection(){for(auto& b:Buckets)foundation::Deallocate(b.Items.First);}} staged;
 for(int i=0;i<source->Decals.ActiveCount;++i){auto* decal=source->Decals.Vector[i];if(!decal)throw std::invalid_argument("Null terrain decal reference");Set_Terrain_Decal_Source(*decal,source,quality);
  if(!Terrain_Shadow_Visible(decal,camera))continue;if(decal->Mode<0||decal->Mode>=14)throw std::out_of_range("Terrain decal mode");foundation::Append_Qword(&staged.Buckets[decal->Mode].Items,reinterpret_cast<std::uintptr_t>(decal));
 }
 std::uint32_t total_vertices=0,total_indices=0;
 for(auto& b:staged.Buckets){std::uint32_t v=0,i=0;for(auto* p=b.Items.First;p!=b.Items.Last;++p)Update_Terrain_Decal_Fade(*p,&v,&i,quality);b.Vertices=static_cast<std::int32_t>(v);b.Indices=static_cast<std::int32_t>(i);total_vertices+=v;total_indices+=i;}
 auto* destination=Terrain_Decal_Buckets(renderer);for(int i=0;i<14;++i){std::swap(destination[i].Items,staged.Buckets[i].Items);destination[i].Vertices=staged.Buckets[i].Vertices;destination[i].Indices=staged.Buckets[i].Indices;}
 *vertices+=total_vertices;*indices+=total_indices;
 // Selection is transactional for buckets/counters, not for source expiry,
 // source geometry reassignment or per-object age/fade updates above.
}
void* Construct_Terrain_Decal_Task(void* memory,const void* context,void* renderer,void* bounds,int quality){Initialize_Task(memory,context,renderer,bounds,quality);Select(*static_cast<Terrain_Decal_Task*>(memory),context);return memory;}
Terrain_Decal_Task* Queue_Terrain_Decal_Task(void* context,void* renderer,void* bounds,int quality){
 auto* task=static_cast<Terrain_Decal_Task*>(foundation::Allocate(sizeof(Terrain_Decal_Task)));bool initialized=false;
 try{Initialize_Task(task,context,renderer,bounds,quality);initialized=true;net::Attach_Membership(&static_cast<Render_Task_Context*>(context)->Lists[0],task,true);Select(*task,context);}
 catch(...){if(initialized)Delete_Render_Task_78(task,1);else foundation::Deallocate_Sized(task,sizeof(*task));throw;}return task;
}
void Fill_Terrain_Decal_Task(void* object,void*,std::int32_t,std::int32_t wide,std::int32_t indices){auto& task=*static_cast<Terrain_Decal_Task*>(object);Fill_Terrain_Decal_Buckets(task.Renderer,wide,indices,task.Quality);}
void Draw_Terrain_Decal_Buckets(void* renderer,Camera_Geometry& camera,int quality){
 if(!renderer)throw std::invalid_argument("Missing terrain decal renderer");Draw_Camera restore(camera);auto* buckets=Terrain_Decal_Buckets(renderer);
 try{auto* manager=*Asset_Manager_Field<Asset_Manager*>();if(!manager)throw std::logic_error("Terrain decals require asset manager");auto* texture=manager->Textures.Find_Load("D_master_decal.tga",true,true,0);
  Require(leaf::Set_Cached_Texture_LY(0,texture?texture->Native_Texture():nullptr));
  for(int state:{1,2}){const bool unchanged=Device_Cache_Field<std::uint32_t,0x4e0>()[state]==1;const auto result=leaf::Cache_Sampler_State_MF(0,state,1);if(!unchanged)Require(static_cast<HRESULT>(result));}
  for(int i=0;i<14;++i){auto& b=buckets[i];if(b.Items.First!=b.Items.Last&&b.Vertices>0)Require(static_cast<HRESULT>(Draw_Pooled_Lit_Primitive_Range(b.Vertex_Buffer,b.Vertex_Start,b.Index_Buffer,b.Index_Start,b.Vertices,b.Indices/3,0,i,0,0,quality)));}
  restore.Restore();
 }catch(...){Invalidate_Device_Bindings();throw;}
 for(auto& b:std::span<Terrain_Decal_Bucket,14>(buckets,14)){if(b.Items.First!=b.Items.Last&&b.Vertices>0){b.Vertices=b.Indices=0;b.Vertex_Buffer=b.Index_Buffer=-1;}b.Items.Last=b.Items.First;}
}
void Draw_Terrain_Decal_Task(void* object,void* context){if(!object||!context||!*static_cast<Camera_Geometry**>(context))throw std::invalid_argument("Missing terrain decal draw camera");const std::uint32_t identity[]={0x3f800000,0,0,0,0,0x3f800000,0,0,0,0,0x3f800000,0};Set_World_Matrix(identity);*Inverse_Basis_Dirty_Field()=1;auto& task=*static_cast<Terrain_Decal_Task*>(object);Draw_Terrain_Decal_Buckets(task.Renderer,**static_cast<Camera_Geometry**>(context),task.Quality);}
}
