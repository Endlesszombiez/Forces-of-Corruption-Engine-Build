#include "terrain_water_effects.hpp"
#include "terrain_tasks.hpp"
#include "terrain_rendering.hpp"
#include "terrain_renderer_patches.hpp"
#include "transform_state.hpp"
#include "task_context.hpp"
#include "game/net/packet_pool.hpp"
#include "game/foundation/memory.hpp"
#include "core/hook.hpp"
#include <stdexcept>
namespace engine::graphics {
namespace {
void* const Table[]={reinterpret_cast<void*>(Delete_Render_Task_70),reinterpret_cast<void*>(Render_Task_Identity),reinterpret_cast<void*>(Draw_Terrain_Render_Task),reinterpret_cast<void*>(Existing_Render_Task_Geometry_Fill)};
void* const Water_Table[]={reinterpret_cast<void*>(Delete_Render_Task_70),reinterpret_cast<void*>(Render_Task_Identity),reinterpret_cast<void*>(Draw_Terrain_Water_Task),reinterpret_cast<void*>(Existing_Render_Task_Geometry_Fill)};
}
void* Construct_Terrain_Render_Task(void* memory,const void* context,void* renderer,void* bounds){
 if(!memory||!context||!renderer)throw std::invalid_argument("Missing terrain task construction input");
 Construct_Base_Render_Task(memory,context,nullptr,nullptr,bounds);auto* task=static_cast<Terrain_Render_Task*>(memory);task->Renderer=renderer;task->Base.VTable=const_cast<void**>(Table);return task;
}
Terrain_Render_Task* Queue_Terrain_Render_Task(void* context,void* renderer,void* bounds){
 auto* task=static_cast<Terrain_Render_Task*>(foundation::Allocate(sizeof(Terrain_Render_Task)));
 try{Construct_Terrain_Render_Task(task,context,renderer,bounds);net::Attach_Membership(&static_cast<Render_Task_Context*>(context)->Lists[0],task,true);}
 catch(...){foundation::Deallocate_Sized(task,sizeof(*task));throw;}
 return task;
}
void* Construct_Terrain_Water_Task(void* memory,const void* context,void* renderer,void* bounds){
 Construct_Terrain_Render_Task(memory,context,renderer,bounds);static_cast<Terrain_Render_Task*>(memory)->Base.VTable=const_cast<void**>(Water_Table);return memory;
}
Terrain_Render_Task* Queue_Terrain_Water_Task(void* context,void* renderer,void* bounds){
 auto* task=static_cast<Terrain_Render_Task*>(foundation::Allocate(sizeof(Terrain_Render_Task)));
 try{Construct_Terrain_Water_Task(task,context,renderer,bounds);net::Attach_Membership(&static_cast<Render_Task_Context*>(context)->Lists[7],task,true);}
 catch(...){foundation::Deallocate_Sized(task,sizeof(*task));throw;}return task;
}
std::uintptr_t Draw_Terrain_Water_Task(void* object,void* context){
 const std::uint32_t identity[]={0x3f800000,0,0,0,0,0x3f800000,0,0,0,0,0x3f800000,0};Set_World_Matrix(identity);*Inverse_Basis_Dirty_Field()=1;
 return Render_Terrain_Surface(static_cast<Terrain_Render_Task*>(object)->Renderer,context);
}
std::uintptr_t Draw_Terrain_Render_Task(void* object,void* context){
 auto* renderer=static_cast<Terrain_Render_Task*>(object)->Renderer;if(!renderer)throw std::invalid_argument("Missing terrain task renderer");
 const std::uint32_t identity[]={0x3f800000,0,0,0,0,0x3f800000,0,0,0,0,0x3f800000,0};Set_World_Matrix(identity);*Inverse_Basis_Dirty_Field()=1;
 const auto* terrain=static_cast<Terrain_Renderer_Patches*>(renderer)->Terrain;if(!terrain)throw std::invalid_argument("Missing terrain task source");
 const auto* flags=reinterpret_cast<const std::uint8_t*>(terrain);
 return flags[0xb9]||flags[0xba]?Render_Terrain_Stored_Color_Passes(renderer,context,object):Render_Terrain_Passes(renderer,context,object);
}
}
REIMPL_REPLACE(0x140194ca0,engine::graphics::Draw_Terrain_Render_Task);

REIMPL_REPLACE(0x140194e90,engine::graphics::Draw_Terrain_Water_Task);

#include "terrain_shadow_resources.hpp"
#include "camera_geometry.hpp"
namespace engine::graphics {
namespace {
void* const Shadow_Table[]={reinterpret_cast<void*>(Delete_Render_Task_78),reinterpret_cast<void*>(Render_Task_Identity),reinterpret_cast<void*>(Draw_Terrain_Shadow_Task),reinterpret_cast<void*>(Fill_Terrain_Shadow_Task)};
void Initialize_Shadow_Task(void* memory,const void* context,void* renderer,void* bounds,int quality){
 if(!memory||!context||!renderer||!*static_cast<Camera_Geometry* const*>(context))throw std::invalid_argument("Missing terrain shadow task input");
 Construct_Base_Render_Task(memory,context,nullptr,nullptr,bounds);
 auto& task=*static_cast<Terrain_Shadow_Task*>(memory);task.Renderer=renderer;task.Mode=0;task.Quality=quality;task.Base.VTable=const_cast<void**>(Shadow_Table);
}
void Select_Shadow_Task(Terrain_Shadow_Task& task,const void* context){
 std::int32_t totals[3]{};
 Collect_Terrain_Shadow_Batches(task.Renderer,**static_cast<Camera_Geometry* const*>(context),totals,task.Quality);
 // Queue ABI: line vertices+58, polygon vertices+5c, indices+60.
 task.Base.Pending=std::uint32_t(totals[1])|(std::uint64_t(std::uint32_t(totals[0]))<<32);task.Base.Status=std::uint32_t(totals[2]);
}
}
void* Construct_Terrain_Shadow_Task(void* memory,const void* context,void* renderer,void* bounds,int quality){
 Initialize_Shadow_Task(memory,context,renderer,bounds,quality);Select_Shadow_Task(*static_cast<Terrain_Shadow_Task*>(memory),context);return memory;
}
Terrain_Shadow_Task* Queue_Terrain_Shadow_Task(void* context,void* renderer,void* bounds,int quality){
 auto* task=static_cast<Terrain_Shadow_Task*>(foundation::Allocate(sizeof(Terrain_Shadow_Task)));
 bool initialized=false;
 try{
  Initialize_Shadow_Task(task,context,renderer,bounds,quality);initialized=true;
  // Attach before publishing selection: membership allocation failure cannot
  // replace an earlier frame's valid shadow selection.
  net::Attach_Membership(&static_cast<Render_Task_Context*>(context)->Lists[0],task,true);
  Select_Shadow_Task(*task,context);
 }catch(...){if(initialized)Delete_Render_Task_78(task,1);else foundation::Deallocate_Sized(task,sizeof(*task));throw;}
 return task;
}
void Fill_Terrain_Shadow_Task(void* object,void*,std::int32_t narrow,std::int32_t,std::int32_t indices){
 Fill_Terrain_Shadow_Batches(narrow,indices,static_cast<Terrain_Shadow_Task*>(object)->Quality);
}
void Draw_Terrain_Shadow_Task(void* object,void* context){
 if(!object||!context||!*static_cast<Camera_Geometry**>(context))throw std::invalid_argument("Missing terrain shadow draw camera");
 const std::uint32_t identity[]={0x3f800000,0,0,0,0,0x3f800000,0,0,0,0,0x3f800000,0};Set_World_Matrix(identity);*Inverse_Basis_Dirty_Field()=1;
 Draw_Terrain_Shadow_Batches(**static_cast<Camera_Geometry**>(context),static_cast<Terrain_Shadow_Task*>(object)->Quality);
}
}
