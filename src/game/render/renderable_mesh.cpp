#include "shadow_bounds.hpp"
#include "segment_box.hpp"
#include "collision_children.hpp"
#include "renderable_mesh.hpp"
#include "mesh_render.hpp"
#include "mesh_links.hpp"
#include "game/modes/threat_cells.hpp"
#include "game/simulation/type_index.hpp"
#include "tick_attachments.hpp"
#include "material_frame.hpp"
#include "hierarchy_model.hpp"
#include "callback_queue.hpp"
#include "task_context.hpp"
#include "render_features.hpp"
#include "render_statistics.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/foundation/memory.hpp"
#include <cstring>
#include <memory>
#include <cfloat>
#include <cmath>
#include <xmmintrin.h>
#include <stdexcept>
namespace engine::graphics {
namespace {
bool Disabled(Renderable_Mesh& mesh){mesh.Update_Parent();return (mesh.Flags[0]&2)!=0;}
struct Extra_Pass {std::byte Prefix[0x20];std::uint32_t Mask,Padding24;alD3dEffectInstance* Effect;};
static_assert(offsetof(Extra_Pass,Effect)==0x28);
struct Free_Task {void operator()(void* p)const noexcept{if(!mesh_batch::Arena::Retire(p))foundation::Deallocate(p);}};
void Submit(Renderable_Mesh& model,Render_Task_Context& context,alD3dMesh* mesh,alD3dEffectInstance* effect,int phase,bool counters,unsigned ordinal,const mesh_batch::Part* route){
 if(phase<0||phase>=12)throw std::out_of_range("Mesh render phase");
 auto* row=mesh_batch::Arena::Allocate(&context,model.Transform,ordinal,unsigned(model.Submeshes.Count),counters,route,phase!=8 && phase!=11);
 std::unique_ptr<void,Free_Task> task(row?row:foundation::Allocate(0x80));
 Construct_Mesh_Task_With_Rows(task.get(),&context,&model,reinterpret_cast<std::uintptr_t>(mesh),effect,
                               &model.World_Bounds,route ? model.Transform : nullptr);
 if(counters)std::memcpy(static_cast<std::byte*>(task.get())+0x3c,context.Counters+1,16);
 auto& list=context.Lists[phase];
 bool attached;
 if(row && phase!=8 && phase!=11) {
  const bool reused=mesh_batch::free_links.Attach(list,*static_cast<Mesh_Render_Task*>(row),[](void* owner) noexcept {
   modes::Threat_Cells::Invalidate(owner);
   simulation::Membership_Changed(owner);
  });
  attached=reused || leaf::Prepend_Intrusive_Membership_BS(&list,row,1);
  if(attached)
   mesh_batch::Arena::Track(context,unsigned(phase),row,reused);
 } else attached=leaf::Prepend_Intrusive_Membership_BS(&list,task.get(),1);
 if(attached) shadow_bounds::Collection::Submit(&context,model.World_Bounds.Center,model.World_Bounds.Extent);
 task.release();
}
}
const Renderable_Type* Mesh_Renderable_Type() noexcept{static const Renderable_Type type{0,Base_Renderable_Type()};return &type;}
Renderable_Mesh::Renderable_Mesh(){collision_children::Register_Mesh(this);}
Renderable_Mesh::Renderable_Mesh(const Renderable_Mesh& from):Renderable(),Mesh_Name(from.Mesh_Name),First_Bone(from.First_Bone),LOD(from.LOD){
 collision_children::Register_Mesh(this);
 // The recovered base copy resets links and reference count. Copy both valid
 // transforms so a relative transform remains usable on a native clone.
 std::memcpy(Flags,from.Flags,sizeof Flags);Flags[0]|=0x10;State=from.State;
 std::memcpy(Transform,from.Transform,sizeof Transform);std::memcpy(Relative,from.Relative,sizeof Relative);World_Bounds=from.World_Bounds;Enabled=from.Enabled;Index=from.Index;
 std::memcpy(Centre,from.Centre,sizeof Centre);std::memcpy(Half_Extent,from.Half_Extent,sizeof Half_Extent);
 Resize_Submeshes(&Submeshes,from.Submeshes.Count,1,0);for(int i=0;i<Submeshes.Count;++i)Assign_Submesh(Submeshes.Data+i,from.Submeshes.Data+i);
}
void* Renderable_Mesh::operator new(std::size_t bytes){return foundation::Allocate(bytes);}
void Renderable_Mesh::operator delete(void* p) noexcept{foundation::Deallocate(p);}
void Renderable_Mesh::Destroy(){Destroy_Render_Object(this);}
const Renderable_Type* Renderable_Mesh::Runtime_Type() const noexcept{return Mesh_Renderable_Type();}
void* Renderable_Mesh::Clone(){return new Renderable_Mesh(*this);}
const char* Renderable_Mesh::Name() const noexcept{return Mesh_Name.c_str();}
float Renderable_Mesh::Local_Bounds(float* output){std::memcpy(output,Centre,12);std::memcpy(output+3,Half_Extent,12);return Half_Extent[2];}
void Renderable_Mesh::Queue(void* context){Queue_Renderable_Mesh(this,context);}
std::uint32_t Renderable_Mesh::Intersect(void* query){return Intersect_Renderable_Mesh(this,query);}
void Renderable_Mesh::Set_Render_Flag(std::uint8_t value){Set_Renderable_Mesh_Mode(this,value);}
void Aggregate_Renderable_Mesh_Bounds(void* pointer){
 auto& owner=*static_cast<Renderable_Mesh*>(pointer);float minimum[3]={FLT_MAX,FLT_MAX,FLT_MAX},maximum[3]={-FLT_MAX,-FLT_MAX,-FLT_MAX};
 for(int i=0;i<owner.Submeshes.Count;++i){auto* mesh=static_cast<alD3dMesh*>(owner.Submeshes.Data[i].Mesh);if(!mesh)continue;
  for(unsigned axis=0;axis<3;++axis){minimum[axis]=_mm_cvtss_f32(_mm_min_ss(_mm_set_ss(mesh->Centre[axis]-mesh->Half_Extent[axis]),_mm_set_ss(minimum[axis])));maximum[axis]=_mm_cvtss_f32(_mm_max_ss(_mm_set_ss(mesh->Centre[axis]+mesh->Half_Extent[axis]),_mm_set_ss(maximum[axis])));}}
 for(unsigned axis=0;axis<3;++axis){owner.Centre[axis]=(maximum[axis]+minimum[axis])*.5f;owner.Half_Extent[axis]=std::fabs(maximum[axis]-minimum[axis])*.5f;}owner.Flags[0]|=0x10;
}
std::uintptr_t Append_Renderable_Submesh(Renderable_Mesh& owner,RefCountClass* mesh,RefCountClass* material){
 struct Hold {RefCountClass* Value;explicit Hold(RefCountClass* p):Value(p){if(p)p->AddRef();}~Hold(){if(Value)Value->Release();}};
 Hold mesh_reference(mesh),material_reference(material);auto& parts=owner.Submeshes;const auto capacity=parts.Capacity&0x7fffffffu;
 if(parts.Count<0||parts.Count==INT_MAX)throw std::length_error("Invalid renderable submesh count");
 if(capacity<=static_cast<unsigned>(parts.Count)){const auto growth=capacity/10<10?10:capacity/10;if(capacity>static_cast<unsigned>(INT_MAX)-growth)throw std::length_error("Renderable submesh capacity");Resize_Submeshes(&parts,int(capacity+growth),0,1);}
 Mesh_Submesh value{mesh,material};Assign_Submesh(parts.Data+parts.Count,&value);++parts.Count;Aggregate_Renderable_Mesh_Bounds(&owner);
 return mesh?mesh->RefCount-1:material?material->RefCount-1:0;
}
void* Construct_Renderable_Mesh(void* p){return ::new(p)Renderable_Mesh;}
void* Copy_Renderable_Mesh(void* p,const void* source){return ::new(p)Renderable_Mesh(*static_cast<const Renderable_Mesh*>(source));}
void* Destroy_Renderable_Mesh(void* p){static_cast<Renderable_Mesh*>(p)->~Renderable_Mesh();return *static_cast<void**>(p);}
void* Delete_Renderable_Mesh(void* p,std::uint32_t flags){Destroy_Renderable_Mesh(p);if(flags&1)foundation::Deallocate(p);return p;}
namespace {
void Queue_Parts(Renderable_Mesh& mesh,void* input,const mesh_batch::Part* route) {
 if(!input)throw std::invalid_argument("Null mesh render context");
 auto& context=*static_cast<Render_Task_Context*>(input);
 if(context.QueueA_Count>16)throw std::out_of_range("Mesh additional pass count");
 for(int i=0;i<mesh.Submeshes.Count;++i){
  auto& part=mesh.Submeshes.Data[i];
  auto* geometry=static_cast<alD3dMesh*>(part.Mesh);
  auto* effect=static_cast<alD3dEffectInstance*>(part.Effect);
  if(!geometry||!effect)throw std::invalid_argument("Incomplete renderable submesh");
  const auto* part_route=route ? route+i : nullptr;
  auto phase=part_route ? int(part_route->phase) : static_cast<std::int32_t>(effect->Phase);
  auto mask=part_route ? unsigned(part_route->mask) : 1u<<(unsigned(phase)&31);
  if(phase==11 && Render_Features().Bypass_Distortion){phase=8;mask=1u<<8;}
  if((context.Mask&mask)!=mask)continue;
  // Bounds refresh stays lazy at the first selected part. A clean parent
  // cannot change the exact native mesh during this callback-free loop.
  if(!route || (mesh.Flags[0]&0x10))leaf::Update_Renderable_Bounds_OW(&mesh,nullptr);
  Submit(mesh,context,geometry,effect,phase,true,unsigned(i),part_route);
  if(static_cast<std::int8_t>(mesh.Flags[1])<0){auto& statistics=Statistics();if(statistics.Index<0||statistics.Index>=20)throw std::out_of_range("Mesh statistics frame");statistics.Samples[statistics.Index].Values[2]+=1.0f;}
  for(std::uint32_t n=0;n<context.QueueA_Count;++n){auto* extra=static_cast<Extra_Pass*>(context.QueueA[n]);if(!extra||!extra->Effect)throw std::invalid_argument("Incomplete mesh additional pass");if((extra->Mask&mask)&&effect->Processing&&extra->Effect->Processing==effect->Processing)Submit(mesh,context,geometry,extra->Effect,static_cast<int>(extra->Effect->Phase),false,unsigned(i),part_route);}
 }
}
}
void Queue_Renderable_Mesh(void* pointer,void* input){
 auto& mesh=*static_cast<Renderable_Mesh*>(pointer);
 if(Disabled(mesh)||(mesh.Flags[0]&0xd))return;
 Queue_Parts(mesh,input,nullptr);
}
bool Queue_Published_Mesh(Renderable_Mesh& mesh,void* input,Hierarchy_Model& model,unsigned ordinal) {
 // Both vtables were verified by the hierarchy owner. Recheck the actual
 // attachment after every preceding child callback. A scene's inherited
 // slot 15 has no work only at the root. Nested models keep native refresh.
 auto* parent=model.Parent;
 const bool clean=mesh.Parent==&model && !(model.Flags[0]&0x20) &&
     (!parent || ((*reinterpret_cast<void***>(parent))[15]==Base_Renderable_Table()[15] && !parent->Parent));
 if(clean && (mesh.Flags[0]&0xf))return true;
 const auto children=tick_attachments::Count(model.Children);
 if(ordinal>=children || children>512 || model.Children.First[ordinal].Object!=&mesh)return false;
 const int bone=model.Children.First[ordinal].Bone;
 const auto& parts=mesh.Submeshes;
 const bool valid=clean && model.Skeleton && bone>=0 && bone<model.Skeleton->Count &&
     parts.Data && parts.Count>0 && unsigned(parts.Count)<=(parts.Capacity&0x7fffffffu);
 const auto* route=mesh_batch::Arena::Route(input,mesh.Transform,unsigned(parts.Count),
     {ordinal,unsigned(children),bone},valid,[&](unsigned n,const mesh_batch::Part& part){
         const auto& item=parts.Data[n];
         return materials::mesh_asset.Matches(item.Mesh) && materials::instance.Matches(item.Effect) &&
             part.Matches(static_cast<const alD3dEffectInstance*>(item.Effect)->Phase);
     });
 if(!route)return false;
 Queue_Parts(mesh,input,route);
 return true;
}
void Set_Renderable_Mesh_Mode(void* pointer,std::uint8_t enabled){
 auto& mesh=*static_cast<Renderable_Mesh*>(pointer);mesh.Renderable::Set_Render_Flag(enabled);
 for(int i=0;i<mesh.Submeshes.Count;++i){auto* effect=static_cast<alD3dEffectInstance*>(mesh.Submeshes.Data[i].Effect);if(!effect)continue;if(!enabled){if(effect->Phase==5)effect->Phase=3;}else if(effect->Phase==3)effect->Phase=5;}
}
std::uint32_t Intersect_Renderable_Mesh(void* pointer,void* input){
 auto& mesh=*static_cast<Renderable_Mesh*>(pointer);auto& query=*static_cast<Mesh_Query*>(input);if(Disabled(mesh))return 0;
 if(static_cast<std::int8_t>(mesh.Flags[0])>=0&&!query.Flag)return 0;if(!(mesh.Enabled&query.Mask))return 0;
 auto* bounds=mesh.Cull_Bounds();
 if(!Segment_Box_Test(reinterpret_cast<const float*>(&query.Ray)).Intersects(reinterpret_cast<const float*>(bounds)))return 0;
 auto* world=static_cast<float*>(mesh.Get_Transform());float inverse[12];Invert_Query_Transform(world,inverse);Mesh_Query local{};local.Hit=query.Hit;local.Object=query.Object;local.Flag=query.Flag;local.Mask=query.Flag;
 float start[3],end[3];for(unsigned i=0;i<3;++i){const auto* row=inverse+i*4;start[i]=((row[0]*query.Ray.Start[0]+row[1]*query.Ray.Start[1])+row[2]*query.Ray.Start[2])+row[3];end[i]=((query.Ray.End[0]*row[0]+query.Ray.End[1]*row[1])+query.Ray.End[2]*row[2])+row[3];}Set_Query_Segment(&local.Ray,start,end);
 std::uint32_t hit=0;for(int i=0;i<mesh.Submeshes.Count;++i){if(!Query_Mesh_If_Present(mesh.Submeshes.Data[i].Mesh,&local))continue;hit=1;auto& result=*query.Hit;
  if(result.Want_Normal){const float p[3]={result.Point[0],result.Point[1],result.Point[2]};for(unsigned k=0;k<3;++k){const auto* row=world+k*4;result.Point[k]=(p[1]*row[1]+p[0]*row[0])+(p[2]*row[2]+row[3]);}}
  const float normal[3]={result.Normal[0],result.Normal[1],result.Normal[2]};for(unsigned k=0;k<3;++k){const auto* row=world+k*4;result.Normal[k]=(k==0?normal[1]*row[1]+normal[0]*row[0]:normal[0]*row[0]+normal[1]*row[1])+normal[2]*row[2];}
 }
 if(hit)query.Object=&mesh;return hit;
}
}
namespace {
void* Delete_Member(void* p,std::uint32_t flags){return engine::graphics::Delete_Renderable_Mesh(static_cast<std::byte*>(p)-0x10,flags);}
void* Delete_Cull(void* p,std::uint32_t flags){return engine::graphics::Delete_Renderable_Mesh(static_cast<std::byte*>(p)-0x20,flags);}
void* Delete_Submeshes(void* p,std::uint32_t flags){engine::graphics::Clear_Submeshes(p);static_cast<engine::graphics::Mesh_Submeshes*>(p)->~Mesh_Submeshes();if(flags&1)foundation::Deallocate(p);return p;}
void* Clone_Mesh(void* p){return static_cast<engine::graphics::Renderable_Mesh*>(p)->Clone();}
const char* Mesh_Name(void* p){return static_cast<engine::graphics::Renderable_Mesh*>(p)->Name();}
void Mesh_Bounds(void* p,float* output){static_cast<engine::graphics::Renderable_Mesh*>(p)->Local_Bounds(output);}
const void* Mesh_Type(){return engine::graphics::Mesh_Renderable_Type();}
}
REIMPL_REPLACE(0x14014bb50,engine::graphics::Construct_Renderable_Mesh);
REIMPL_REPLACE(0x14014bc80,engine::graphics::Copy_Renderable_Mesh);
REIMPL_REPLACE(0x14014c0e0,engine::graphics::Destroy_Renderable_Mesh);
REIMPL_REPLACE(0x14014dee0,engine::graphics::Delete_Renderable_Mesh);
REIMPL_REPLACE(0x14014de84,Delete_Member);
REIMPL_REPLACE(0x14014de90,Delete_Cull);
REIMPL_REPLACE(0x14014c210,Clone_Mesh);
REIMPL_REPLACE(0x14014c250,Mesh_Name);
REIMPL_REPLACE(0x14014c4e0,Mesh_Bounds);
REIMPL_REPLACE(0x14014e0f0,Mesh_Type);
REIMPL_REPLACE(0x14014c270,engine::graphics::Queue_Renderable_Mesh);
REIMPL_REPLACE(0x14014c520,engine::graphics::Intersect_Renderable_Mesh);
REIMPL_REPLACE(0x14014c8f0,engine::graphics::Set_Renderable_Mesh_Mode);
REIMPL_REPLACE(0x14014dea0,Delete_Submeshes);

REIMPL_REPLACE(0x14014d8a0,engine::graphics::Aggregate_Renderable_Mesh_Bounds);

REIMPL_REPLACE(0x14014d370,engine::graphics::Append_Renderable_Submesh);
