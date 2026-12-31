#include "shadow_bounds.hpp"
#include <utility>
#include "lens_flare.hpp"
#include "asset_manager_state.hpp"
#include "camera_geometry.hpp"
#include "mesh_queries.hpp"
#include "primitive_buffers.hpp"
#include "render_task.hpp"
#include "task_context.hpp"
#include "transform_state.hpp"
#include "stream_drawing.hpp"
#include "game/leaf/leaf_yi/leaf_api_yi.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_a/slot_flags.hpp"
#include "game/foundation/array_storage.hpp"
#include "game/foundation/radical_inverse.hpp"
#include <bit>
#include <memory>
#include <xmmintrin.h>
#include "game/foundation/memory.hpp"
#include "game/foundation/property_registry.hpp"
#include "game/statics/static_templates.hpp"
#include "game/xml/document.hpp"
#include "game/core/debug.hpp"
#include <cstring>
#include <limits>
#include <stdexcept>
namespace engine::graphics {
namespace {bool resource_operation=false;}
struct Lens_Flare_Operation {
 Lens_Flare* Held=nullptr;
 explicit Lens_Flare_Operation(const Lens_Flare* source){
  if(resource_operation)throw std::logic_error("Reentrant lens flare resource operation");resource_operation=true;
  if(source&&source->RefCount){Held=const_cast<Lens_Flare*>(source);Held->AddRef();}
 }
 ~Lens_Flare_Operation(){if(Held)Held->Release();resource_operation=false;}
};
bool Lens_Flare_Operation_Active()noexcept{return resource_operation;}

void* Lens_Flare::operator new(std::size_t n){return foundation::Allocate(n);}
void Lens_Flare::operator delete(void* p)noexcept{foundation::Deallocate(p);}
Lens_Flare::Lens_Flare(const Lens_Flare& source):Lens_Flare(source,Lens_Flare_Operation(&source)){}
Lens_Flare::Lens_Flare(const Lens_Flare& source,Lens_Flare_Operation&&):Value(source.Value),Target(source.Target),Flare_Name(source.Flare_Name){
 // Original copy/clone resets the Renderable base, then appends each record.
 try{for(auto* record=source.Records.First;record!=source.Records.Last;++record)Append_Unchecked(*record);}
 catch(...){game_stl::Free_Storage(&Records);throw;}
}
Lens_Flare::~Lens_Flare(){game_stl::Free_Storage(&Records);}
const Renderable_Type* Lens_Flare::Runtime_Type()const noexcept{static const Renderable_Type type{0,Base_Renderable_Type()};return &type;}
void* Lens_Flare::Clone(){Lens_Flare_Operation operation(this);return new Lens_Flare(*this,std::move(operation));}
void Lens_Flare::Set_Name(const char* name){Lens_Flare_Operation operation(this);Flare_Name=name;}
const char* Lens_Flare::Name()const noexcept{return Flare_Name.c_str();}
float Lens_Flare::Local_Bounds(float* output){for(int i=0;i<3;++i){output[i]=0;output[i+3]=10000;}return output[4];}
void Lens_Flare::Update(float elapsed){
 if(Value<Target){Value=Target;return;}float step=elapsed+elapsed;
 if(step>0){if(step>=1)step=1;}else step=.001f;
 if(Target<Value){const float next=Value-step;Value=next<=Target?Target:next;}
}
namespace {
struct Flare_Vertex {float Position[3];std::uint32_t Color;float UV[2];};
static_assert(sizeof(Flare_Vertex)==24);
struct Flare_Task {Render_Task Base;float Sort[6];std::int32_t Vertex,Unwritten84;};
static_assert(sizeof(Flare_Task)==0x88&&offsetof(Flare_Task,Vertex)==0x80);
struct Flare_Batch {
 game_stl::Vector<std::uintptr_t> Items{};Flare_Task* Task=nullptr;std::int32_t Vertex=-1;std::uint32_t Prepared_Vertices=0;
 ~Flare_Batch(){if(Items.First)game_stl::Free_Storage(&Items);}
};
Flare_Batch& Flare_State(){static Flare_Batch value;return value;}
void Reset_Lens_Flare_Batch() noexcept {
 auto& s=Flare_State();s.Items.Last=s.Items.First;s.Task=nullptr;s.Vertex=-1;s.Prepared_Vertices=0;
}
void* Delete_Lens_Flare_Task(void* object,std::uint32_t flags){
 // Invalidate only this task's batch; an older task cannot clear a newer batch.
 if(Flare_State().Task==object)Reset_Lens_Flare_Batch();
 return Delete_Render_Task_88(object,flags);
}
float Flare_Sqrt(float value){return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(value)));}
float Flare_Negate(float value){return std::bit_cast<float>(std::bit_cast<std::uint32_t>(value)^0x80000000u);}
std::int32_t Flare_Record_Count(const Lens_Flare& flare){return flare.Records.First?static_cast<std::int32_t>(flare.Records.size()):0;}
std::uint32_t Flare_Total_Records(){
 auto& s=Flare_State();std::uint64_t count=0;
 // Advance and the generated vertex cursor use signed 32-bit counts.
 constexpr auto maximum=static_cast<std::uint64_t>(std::numeric_limits<std::int32_t>::max())/4u;
 for(auto* p=s.Items.First;p!=s.Items.Last;++p){
  const auto& flare=*reinterpret_cast<Lens_Flare*>(*p);
  const auto records=flare.Records.First?static_cast<std::uint64_t>(flare.Records.size()):0;
  if(records>maximum-count)throw std::length_error("Lens flare total exceeds the representable vertex range");
  count+=records;
 }
 return static_cast<std::uint32_t>(count);
}
void Prepare_Lens_Flares(void*);
void Draw_Lens_Flares(void*,std::int32_t);
void Draw_Lens_Flare_Task(void* object,void* context){
 if(Flare_State().Task==object)Draw_Lens_Flares(context,static_cast<Flare_Task*>(object)->Vertex);
}
void Fill_Lens_Flare_Task(void* object,void* context,std::int32_t vertex,std::int32_t,std::int32_t){
 auto& s=Flare_State();if(s.Task!=object)return;
 if(s.Items.First!=s.Items.Last)Prepare_Lens_Flares(context);
 static_cast<Flare_Task*>(object)->Vertex=vertex;
}
const void* Lens_Flare_Task_Type(){static const Render_Task_Type type{0,static_cast<const Render_Task_Type*>(Render_Task_Identity())};return &type;}
void* const flare_task_table[]={reinterpret_cast<void*>(Delete_Lens_Flare_Task),reinterpret_cast<void*>(Lens_Flare_Task_Type),reinterpret_cast<void*>(Draw_Lens_Flare_Task),reinterpret_cast<void*>(Fill_Lens_Flare_Task)};
void Queue_Lens_Flare_Unfiltered(void* object,void* context){
 auto& flare=*static_cast<Lens_Flare*>(object);const auto count=Flare_Record_Count(flare);if(count==0)return;
 auto& s=Flare_State();if(s.Items.First==s.Items.Last){
  std::unique_ptr<Flare_Task,void(*)(Flare_Task*)> task(static_cast<Flare_Task*>(foundation::Allocate(sizeof(Flare_Task))),[](Flare_Task* p){Delete_Lens_Flare_Task(p,1);});
  Construct_Base_Render_Task(task.get(),context,nullptr,nullptr,task->Sort);
  task->Base.VTable=const_cast<void**>(flare_task_table);task->Vertex=task->Unwritten84=-1;
  task->Sort[0]=task->Sort[1]=task->Sort[2]=0;task->Sort[3]=task->Sort[4]=task->Sort[5]=.5f;
  // Retain private task ownership until both append and membership succeed.
  foundation::Append_Qword(&s.Items,reinterpret_cast<std::uintptr_t>(object));
  try {
   if(!leaf::Add_Indexed_Membership_BV(context,task.get(),8))throw std::logic_error("Lens flare task membership was not installed");
  }catch(...){s.Items.Last=s.Items.First;throw;}
  shadow_bounds::Collection::Submit(context,task->Sort,task->Sort+3);
  s.Task=task.release();
 }else {
  // Failed growth leaves the existing batch and Pending unchanged.
  foundation::Append_Qword(&s.Items,reinterpret_cast<std::uintptr_t>(object));
 }
 s.Task->Base.Pending=((s.Task->Base.Pending>>32)+static_cast<std::uint32_t>(count)*4u)<<32;
}

void Flare_Normalize(float* v,bool y_first,bool reciprocal_first_yz=false){
 const float squared=y_first?(v[1]*v[1]+v[0]*v[0])+v[2]*v[2]:(v[0]*v[0]+v[1]*v[1])+v[2]*v[2];
 const float length=Flare_Sqrt(squared);if(length>0){const float inverse=1.0f/length;v[0]=v[0]*inverse;if(reciprocal_first_yz){v[1]=inverse*v[1];v[2]=inverse*v[2];}else{v[1]=v[1]*inverse;v[2]=v[2]*inverse;}}
}
float Flare_Row(const float* row,float x,float y,float z){return (y*row[1]+x*row[0])+(z*row[2]+row[3]);}
void Generate_Lens_Flare(void* object,void* context,void* buffer,std::int32_t* cursor){
 auto& flare=*static_cast<Lens_Flare*>(object);auto& camera=**static_cast<Camera_Geometry**>(context);
 auto* scene=static_cast<Render_Task_Context*>(context)->Target;
 float right[]={camera.Transform[0],camera.Transform[4],camera.Transform[8]};
 float up[]={camera.Transform[1],camera.Transform[5],camera.Transform[9]};
 float forward[]={camera.Transform[2],camera.Transform[6],camera.Transform[10]};
 const float eye[]={camera.Transform[3],camera.Transform[7],camera.Transform[11]};
 const float source[]={flare.Transform[3],flare.Transform[7],flare.Transform[11]};
 Flare_Normalize(right,false);Flare_Normalize(up,false);Flare_Normalize(forward,true);
 float direction[]={source[0]-eye[0],source[1]-eye[1],source[2]-eye[2]};Flare_Normalize(direction,true,true);
 const float cutoff=std::bit_cast<float>(0x3effffffu);
 float facing=Flare_Negate((forward[1]*direction[1]+forward[0]*direction[0])+forward[2]*direction[2]);
 if(!(facing>=cutoff)){facing=0;flare.Value=0;}
 if(!(facing>cutoff))flare.Target=0;
 else {
  if(facing>=1)flare.Target=1;
  else {
   // Preserve the original runtime SUBSS denominator in every admitted MXCSR rounding mode.
   // A volatile operand prevents constant folding; a volatile result alone would not.
   const volatile float denominator_cutoff=cutoff;
   const float t=(facing-cutoff)/(1.0f-denominator_cutoff);
   flare.Target=(3.0f-(t+t))*(t*t);
  }
  if(flare.Target>0){
   foundation::Radical_Inverse_State base2{2,0},base3{3,0};std::int32_t blocked=0;
   for(unsigned sample=0;sample<4;++sample){
    const float sy=1.0f-foundation::Next_Radical_Inverse(&base3),sx=1.0f-foundation::Next_Radical_Inverse(&base2);
    float point[3];for(unsigned i=0;i<3;++i)point[i]=(sx*right[i]+source[i])+sy*up[i];
    Query_Hit hit;Mesh_Query query{};query.Hit=&hit;query.Mask=1;
    for(unsigned i=0;i<3;++i){query.Ray.Start[i]=eye[i];query.Ray.End[i]=point[i];query.Ray.Delta[i]=point[i]-eye[i];}
    const float x=query.Ray.Delta[0],y=query.Ray.Delta[1],z=query.Ray.Delta[2];
    query.Ray.Length_Squared=(y*y+x*x)+z*z;query.Ray.Length=Flare_Sqrt(query.Ray.Length_Squared);
    const float inverse=1.0f/query.Ray.Length;for(unsigned i=0;i<3;++i)query.Ray.Unit[i]=inverse*query.Ray.Delta[i];
    using Ray=std::uint8_t(*)(void*,void*);using Segment=std::uint8_t(*)(void*,const float*,const float*,void*);
    if(reinterpret_cast<Ray>((*static_cast<void***>(scene))[26])(scene,&query)||reinterpret_cast<Segment>((*static_cast<void***>(scene))[25])(scene,eye,point,&hit))++blocked;
   }
   flare.Target=(static_cast<float>(4-blocked)*.25f)*flare.Target;
  }
 }
 // Preserve the original near-plane construction, including its subtraction of the normalized forward column.
 const float zero[]={0,0};float near_center[3],near_source[3];leaf::Camera_Point_On_Near_Plane_BY(&camera,zero,near_center);
 const float x=Flare_Row(camera.Inverse,source[0],source[1],source[2]),y=Flare_Row(camera.Inverse+4,source[0],source[1],source[2]),z=Flare_Row(camera.Inverse+8,source[0],source[1],source[2]);
 const float inverse_w=1.0f/Flare_Row(camera.Projection+12,x,y,z);
 const float screen[]={Flare_Row(camera.Projection,x,y,z)*inverse_w,Flare_Row(camera.Projection+4,x,y,z)*inverse_w};
 leaf::Camera_Point_On_Near_Plane_BY(&camera,screen,near_source);
 float origin[3],delta[3];for(unsigned i=0;i<3;++i){origin[i]=near_source[i]-forward[i];delta[i]=(near_center[i]-forward[i])-origin[i];}
 auto* vertices=static_cast<Flare_Vertex*>(buffer);
 // The original preserves this incoming high byte, then carries it across records; it does not force alpha=255.
 std::uint32_t packed=std::bit_cast<std::uint32_t>(right[2]);const auto records=Flare_Record_Count(flare);
 for(std::int32_t i=0;i<records;++i){
  const auto& r=flare.Records.First[i];const float reciprocal=1.0f/static_cast<float>(r.Num_Slots);float center[3];
  for(unsigned axis=0;axis<3;++axis)center[axis]=r.Fraction*delta[axis]+origin[axis];
  const auto red=static_cast<std::uint32_t>(_mm_cvttss_si32(_mm_set_ss((flare.Value*r.Color[0])*255.0f)));
  const auto green=static_cast<std::uint32_t>(_mm_cvttss_si32(_mm_set_ss((flare.Value*r.Color[1])*255.0f)));
  const auto blue=static_cast<std::uint32_t>(_mm_cvttss_si32(_mm_set_ss((flare.Value*r.Color[2])*255.0f)));
  packed=(packed&0xff000000u)|((red&255u)<<16)|((green&255u)<<8)|(blue&255u);
  const float u=static_cast<float>(r.Slot_X),v=static_cast<float>(r.Slot_Y);
  auto& a=vertices[(*cursor)++];for(unsigned axis=0;axis<3;++axis)a.Position[axis]=(center[axis]-r.Radius*right[axis])+r.Radius*up[axis];a.Color=packed;a.UV[0]=u*reciprocal;a.UV[1]=v*reciprocal;
  auto& b=vertices[(*cursor)++];for(unsigned axis=0;axis<2;++axis)b.Position[axis]=(up[axis]+right[axis])*r.Radius+center[axis];b.Position[2]=(right[2]+up[2])*r.Radius+center[2];b.Color=packed;b.UV[0]=(u+1.0f)*reciprocal;b.UV[1]=v*reciprocal;
  auto& c=vertices[(*cursor)++];for(unsigned axis=0;axis<3;++axis)c.Position[axis]=(r.Radius*right[axis]+center[axis])-r.Radius*up[axis];c.Color=packed;c.UV[0]=(u+1.0f)*reciprocal;c.UV[1]=(v+1.0f)*reciprocal;
  auto& d=vertices[(*cursor)++];for(unsigned axis=0;axis<3;++axis)d.Position[axis]=(center[axis]-r.Radius*right[axis])-r.Radius*up[axis];d.Color=packed;d.UV[0]=u*reciprocal;d.UV[1]=(v+1.0f)*reciprocal;
 }
}
void Prepare_Lens_Flares(void* context){
 auto& s=Flare_State();if(s.Items.First==s.Items.Last)return;Flare_Vertex* vertices=nullptr;
 const auto count=Flare_Total_Records();const auto needed=std::uint64_t{count}*4u;
 auto* pool=Primitive_Vertex_Buffers_24();s.Prepared_Vertices=0;
 // Records may change between queue and fill. Refuse an invalid reservation before advancing or writing.
 if(!s.Task||needed>(s.Task->Base.Pending>>32)||!pool||!pool->Locked||pool->Cursor<0||pool->Count<pool->Cursor||needed>static_cast<std::uint32_t>(pool->Count-pool->Cursor))throw std::length_error("Lens flare records exceed the reserved vertex range");
 Advance_Primitive_Vertex_24(static_cast<std::int32_t>(needed),reinterpret_cast<void**>(&vertices),&s.Vertex);
 std::int32_t cursor=0;for(auto* p=s.Items.First;p!=s.Items.Last;++p)Generate_Lens_Flare(reinterpret_cast<void*>(*p),context,vertices,&cursor);
 s.Prepared_Vertices=static_cast<std::uint32_t>(cursor);
 // The recovered stream-finalization callee is RET-only; the owning pass unlocks the pool.
}
void Draw_Lens_Flares(void*,std::int32_t vertex){
 auto& s=Flare_State();if(s.Items.First==s.Items.Last)return;const auto count=Flare_Total_Records();
 if(vertex>=0&&s.Vertex>=0){
  if(std::uint64_t{count}*4u>s.Prepared_Vertices)throw std::length_error("Lens flare records exceed the prepared vertex range");
  constexpr std::uint32_t identity[]={0x3f800000,0,0,0,0,0x3f800000,0,0,0,0,0x3f800000,0};Set_World_Matrix(identity);
  auto* texture=leaf::Find_Load_Texture_YI(*Asset_Manager_Field<void*>(),"lensflare.tga",1,1,0);Set_Slot_Object_Flags(0,texture,0,0);
  Draw_Pooled_Primitive_Range(vertex,s.Vertex,-1,0,count*4u,count,4,1,1,0,0);
 }
 Reset_Lens_Flare_Batch();
}
}
void Release_Lens_Flare_Queue() noexcept{auto& s=Flare_State();Reset_Lens_Flare_Batch();if(s.Items.First)game_stl::Free_Storage(&s.Items);}
void Lens_Flare::Queue(void* context){
 if(Refresh_Renderable_Parent_Flag(this)||(Flags[0]&0xd)||!(static_cast<Render_Task_Context*>(context)->Mask&0x100))return;
 Queue_Lens_Flare_Unfiltered(this,context);
}
void Lens_Flare::Append(const Flare_Record& source){Lens_Flare_Operation operation(this);Append_Unchecked(source);}
void Lens_Flare::Append_Unchecked(const Flare_Record& source){
 const auto saved=source;auto count=Records.First?Records.size():0;auto capacity=Records.First?Records.capacity():0;
 if(Records.Last==Records.End){
  constexpr auto maximum=std::numeric_limits<std::uint64_t>::max()/sizeof(Flare_Record);
  if(count==maximum)throw std::length_error("Lens flare record limit");
  auto next=capacity>maximum-capacity/2?maximum:capacity+capacity/2;if(next<count+1)next=count+1;
  auto* fresh=static_cast<Flare_Record*>(game_stl::Allocate_Bytes(next*sizeof(Flare_Record)));
  if(count)std::memcpy(fresh,Records.First,count*sizeof(Flare_Record));
  game_stl::Deallocate_Bytes(Records.First,capacity*sizeof(Flare_Record));Records={fresh,fresh+count,fresh+next};
 }
 *Records.Last++=saved;
}
void Parse_Lens_Flare(void* self,void* cursor){
 if(!self)throw std::invalid_argument("Null lens flare definition");Lens_Flare_Operation operation(static_cast<Lens_Flare*>(self));if(!cursor)return;auto& target=*static_cast<Lens_Flare*>(self);auto& doc=*static_cast<engine_xml::Document*>(cursor);
 struct Restore{engine_xml::Document& Doc;engine_xml::Node* Node;~Restore(){Doc.Selected=Node;}}restore{doc,doc.Selected};
 do{auto* node=doc.Selected;if(node&&node->Name&&!std::strcmp(node->Name,"Flare")&&engine_xml::Has_Children(&doc)){
  auto* parent=node;engine_xml::Enter(&doc);Flare_Record record;
  do{std::string key,text;engine_xml::Name(&doc,&key);engine_xml::Text(&doc,&text);
   if(!text.empty()&&(key.size()>=256||!statics::Script_Dispatch_Thunk<0x140a40690,0x238,6>(foundation::Property_Indexes(),reinterpret_cast<std::uint64_t>(&key),reinterpret_cast<std::uint64_t>(&text),reinterpret_cast<std::uint64_t>(&record),reinterpret_cast<std::uint64_t>(&doc),false)))
    Debug_Printf("Warning: Unprocessed lens flare field '%s'.\n",key.c_str());
  }while(engine_xml::Next(&doc)==0);
  target.Append_Unchecked(record);doc.Selected=parent;
 }}while(engine_xml::Next(&doc)==0);
}
}
namespace {
using L=engine::graphics::Lens_Flare;
void* Construct(void* p){return ::new(p)L;}
void* Copy(void* p,const void* source){return ::new(p)L(*static_cast<const L*>(source));}
void Destroy(void* p){static_cast<L*>(p)->~L();}
void* Clone(void* p){return static_cast<L*>(p)->Clone();}
const char* Name(void* p){return static_cast<L*>(p)->Name();}
void Set_Name(void* p,const char* name){static_cast<L*>(p)->Set_Name(name);}
void Bounds(void* p,float* output){static_cast<L*>(p)->Local_Bounds(output);}
void Update(void* p,float elapsed){static_cast<L*>(p)->Update(elapsed);}
void Append(void* p,const void* record){static_cast<L*>(p)->Append(*static_cast<const engine::graphics::Flare_Record*>(record));}
}
REIMPL_REPLACE(0x1407ab650,Construct);
REIMPL_REPLACE(0x1407ab6d0,Copy);
REIMPL_REPLACE(0x1407ab830,Destroy);
REIMPL_REPLACE(0x1407ab930,Clone);
REIMPL_REPLACE(0x1407abac0,Name);
REIMPL_REPLACE(0x1407abae0,Set_Name);
REIMPL_REPLACE(0x1407abb10,Bounds);
REIMPL_REPLACE(0x1407abd10,Update);
REIMPL_REPLACE(0x1407abd70,Append);

namespace {void Submit_Lens_Flare(void* p,void* c){static_cast<engine::graphics::Lens_Flare*>(p)->Queue(c);}}
REIMPL_REPLACE(0x1407abb40,Submit_Lens_Flare);
REIMPL_REPLACE(0x1407ac910,engine::graphics::Queue_Lens_Flare_Unfiltered);
REIMPL_REPLACE(0x1407abdd0,engine::graphics::Generate_Lens_Flare);
REIMPL_REPLACE(0x1407aca60,engine::graphics::Draw_Lens_Flares);
REIMPL_REPLACE(0x1407acc10,engine::graphics::Prepare_Lens_Flares);
REIMPL_REPLACE(0x1407acd40,engine::graphics::Draw_Lens_Flare_Task);
REIMPL_REPLACE(0x1407acd60,engine::graphics::Fill_Lens_Flare_Task);
REIMPL_REPLACE(0x1407ad250,engine::graphics::Lens_Flare_Task_Type);
