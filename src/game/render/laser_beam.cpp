#include "shadow_bounds.hpp"
#include "laser_beam.hpp"
#include "rigid_scene.hpp"
#include "asset_manager_state.hpp"
#include "primitive_buffers.hpp"
#include "render_task.hpp"
#include "task_context.hpp"
#include "transform_state.hpp"
#include "stream_drawing.hpp"
#include "game/leaf/leaf_yi/leaf_api_yi.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_a/slot_flags.hpp"
#include "game/leaf/leaf_jg/leaf_api_jg.hpp"
#include "game/leaf/leaf_u/leaf_api_u.hpp"
#include "game/foundation/memory.hpp"
#include "game/foundation/array_storage.hpp"
#include "game/statics/msvc_stl.hpp"
#include "core/hook.hpp"
#include <cmath>
#include <cstring>
#include <memory>
namespace leaf {bool Add_Int_To_Current_Float_Then_Forward_KY_Entry(std::int32_t,void*,std::int32_t,void*);}
namespace engine::graphics {
namespace {
constexpr float identity[]={1,0,0,0,0,1,0,0,0,0,1,0};
constexpr float uv[][2]={{.25f,0},{.125f,0},{.25f,.125f},{0,.125f},{.125f,.25f},{0,.25f}};
constexpr std::uint16_t indices[]={0,1,2,1,2,3,2,3,4,3,4,5};
struct Beam_Task {Render_Task Base;float Sort[6];int Vertex,Index;};
static_assert(sizeof(Beam_Task)==0x88);
struct Batch {
 game_stl::Vector<std::uintptr_t> Items{};Beam_Task* Task=nullptr;int Vertex=-1,Index=-1;std::uint8_t Alternate=0;float Attenuation=0;float AtlasUV[6][2]={{.25f,0},{.125f,0},{.25f,.125f},{0,.125f},{.125f,.25f},{0,.25f}};
 ~Batch(){if(Items.First)game_stl::Free_Storage(&Items);}
};
Batch& State(){static Batch value;return value;}
void Clear(){auto& s=State();s.Items.Last=s.Items.First;}
void Fill_Task(void* object,void* context,int first,int,int last){
 auto& s=State();auto* t=static_cast<Beam_Task*>(object);const auto count=s.Items.size();
 if(count)Prepare_Laser_Beams(context);t->Vertex=first;t->Index=last;
}
void Draw_Task(void* object,void* context){auto* t=static_cast<Beam_Task*>(object);Draw_Laser_Beams(context,t->Vertex,t->Index);}
const void* Task_Type(){static const Render_Task_Type type{0,static_cast<const Render_Task_Type*>(Render_Task_Identity())};return &type;}
void* const task_table[]={reinterpret_cast<void*>(Delete_Render_Task_88),reinterpret_cast<void*>(Task_Type),reinterpret_cast<void*>(Draw_Task),reinterpret_cast<void*>(Fill_Task)};
void Point(const float* m,const float* p,float* out){for(int row=0;row<3;++row)out[row]=(m[row*4+1]*p[1]+m[row*4]*p[0])+m[row*4+2]*p[2]+m[row*4+3];}
void Normalize(float* v){const float length=std::sqrt(v[1]*v[1]+v[0]*v[0]+v[2]*v[2]);if(length>0){const float inverse=1.0f/length;for(int i=0;i<3;++i)v[i]*=inverse;}}
void Release_Texture(void* p){if(p)reinterpret_cast<void(*)(void*)>((*static_cast<void***>(p))[1])(p);}
void Retain(void* p){if(p)reinterpret_cast<void(*)(void*)>((*static_cast<void***>(p))[0])(p);}
}
std::uint8_t& Laser_Beam_Alternate() noexcept{return State().Alternate;}
float& Laser_Beam_Attenuation() noexcept{return State().Attenuation;}
void Reset_Laser_Beam_UV() noexcept{std::memcpy(State().AtlasUV,uv,sizeof uv);}
void* Laser_Beam::operator new(std::size_t n){return foundation::Allocate(n);}
void Laser_Beam::operator delete(void* p) noexcept{foundation::Deallocate(p);}
Laser_Beam::Laser_Beam(float width,float length,const float* offset):Width(width),Length(length),Texture(nullptr){
 const float half=length*.5f;Start[0]=Start[2]=End[0]=End[2]=0;Start[1]=-half;End[1]=half;
 Difference[0]=Difference[2]=0;Difference[1]=half-(-half);UV[0]=UV[1]=0;
 Texture=leaf::Find_Load_Texture_YI(*Asset_Manager_Field<void*>(),"W_Laser_Pill.tga",1,1,0);Retain(Texture);UV[0]=offset[0]*.25f;UV[1]=offset[1]*.25f;
 // Name_Storage and generated vertices remain unwritten until their actual producers.
}
Laser_Beam::~Laser_Beam(){Release_Texture(Texture);Texture=nullptr;Clear();}
const Renderable_Type* Laser_Beam_Runtime_Type(){static const Renderable_Type type{0,Base_Renderable_Type()};return &type;}
const Renderable_Type* Laser_Beam::Runtime_Type() const noexcept{return Laser_Beam_Runtime_Type();}
void* Laser_Beam::Clone(){const float offsets[]={0,0};auto* copy=new Laser_Beam(Width,Length,offsets);copy->UV[0]=UV[0];copy->UV[1]=UV[1];return copy;}
const char* Laser_Beam::Name() const noexcept{return Name_Storage;}
float Laser_Beam::Local_Bounds(float* out){for(int i=0;i<3;++i){out[i]=(Start[i]+End[i])*.5f;out[i+3]=Length*.5f;}return out[5];}
void Laser_Beam::Queue(void* context){if(!Refresh_Renderable_Parent_Flag(this)&&!(Flags[0]&0xd)&&(static_cast<Render_Task_Context*>(context)->Mask&0x100))Queue_Laser_Beam_Unfiltered(this,context);}
void Laser_Beam::Reserved_9(void* context){
 Generate_Laser_Beam(*this,**static_cast<Camera_Geometry**>(context));Laser_Vertex* vertices=nullptr;std::uint16_t* target=nullptr;
 leaf::Add_Int_To_Current_Float_Then_Forward_KY_Entry(6,&vertices,12,&target);Write_Laser_Beam(*this,vertices,target,0);
 Set_Slot_Object_Flags(0,Texture,0,0);leaf::Bump_Slot_B_Then_Tail_14017fc70(0,1,0,0);
}
void Generate_Laser_Beam(Laser_Beam& beam,const Camera_Geometry& camera){
 const auto* current=static_cast<const float*>(beam.Get_Transform());
 auto generate=[&](const float* matrix){
 float a[3],b[3];Point(matrix,beam.Start,a);Point(matrix,beam.End,b);
 float projectedA[3],projectedB[3];leaf::Project_Position_CB(const_cast<Camera_Geometry*>(&camera),b,projectedB);leaf::Project_Position_CB(const_cast<Camera_Geometry*>(&camera),a,projectedA);
 float nearA[3],nearB[3],nearSide[3];leaf::Camera_Point_On_Near_Plane_BY(&camera,projectedA,nearA);leaf::Camera_Point_On_Near_Plane_BY(&camera,projectedB,nearB);
 const float side[]={-(projectedB[1]-projectedA[1])+projectedA[0],(projectedB[0]-projectedA[0])+projectedA[1]};leaf::Camera_Point_On_Near_Plane_BY(&camera,side,nearSide);
 float direction[3],perpendicular[3];for(int i=0;i<3;++i){direction[i]=-(nearA[i]-nearB[i]);perpendicular[i]=-(nearA[i]-nearSide[i]);}Normalize(direction);Normalize(perpendicular);
 const float depth=(((b[0]+a[0])*camera.Inverse[8]+(b[1]+a[1])*camera.Inverse[9]+(b[2]+a[2])*camera.Inverse[10])*.5f+camera.Inverse[11]+camera.Near)/(camera.Far-camera.Near);
 const float factor=1.0f-depth*Laser_Beam_Attenuation();
 for(int i=0;i<3;++i){const float along=direction[i]*beam.Width*factor,across=perpendicular[i]*beam.Width*factor;beam.Vertices[0][i]=a[i]-along;beam.Vertices[1][i]=a[i]+across;beam.Vertices[2][i]=a[i]-across;beam.Vertices[3][i]=b[i]+across;beam.Vertices[4][i]=b[i]-across;beam.Vertices[5][i]=b[i]+along;}
 };
 if(rigid::active && rigid::laser_mode)
  rigid::active->Draw_Laser(beam,false,Laser_Beam_Attenuation(),camera,current,generate);
 else generate(current);
}
void Write_Laser_Beam(const Laser_Beam& beam,Laser_Vertex*& vertex,std::uint16_t*& index,std::uint16_t first){
 for(int i=0;i<6;++i){std::memcpy(vertex[i].Position,beam.Vertices[i],12);vertex[i].Color=0xffffffff;vertex[i].UV[0]=State().AtlasUV[i][0]+beam.UV[0];vertex[i].UV[1]=State().AtlasUV[i][1]+beam.UV[1];}
 for(int i=0;i<12;++i)index[i]=static_cast<std::uint16_t>(first+indices[i]);vertex+=6;index+=12;
}
void Queue_Laser_Beam_Unfiltered(void* object,void* context){
 if(rigid::active && rigid::laser_mode)
  rigid::active->Capture_Laser(context,*static_cast<Laser_Beam*>(object),false,Laser_Beam_Attenuation());
 auto& s=State();if(s.Items.First==s.Items.Last){
  std::unique_ptr<Beam_Task,void(*)(Beam_Task*)> task(static_cast<Beam_Task*>(foundation::Allocate(sizeof(Beam_Task))),[](Beam_Task* p){Delete_Render_Task_88(p,1);});
  Construct_Base_Render_Task(task.get(),context,nullptr,nullptr,task->Sort);task->Base.VTable=const_cast<void**>(task_table);task->Vertex=task->Index=-1;task->Sort[0]=task->Sort[1]=task->Sort[2]=0;task->Sort[3]=task->Sort[4]=task->Sort[5]=.5f;
  if(leaf::Add_Indexed_Membership_BV(context,task.get(),8))
   shadow_bounds::Collection::Submit(context,task->Sort,task->Sort+3);
  s.Task=task.release();
 }
 foundation::Append_Qword(&s.Items,reinterpret_cast<std::uintptr_t>(object));s.Task->Base.Pending+=std::uint64_t{6}<<32;s.Task->Base.Status+=12;
}
void Prepare_Laser_Beams(void* context){
 auto& s=State();const auto count=s.Items.size();if(!count)return;Laser_Vertex* vertices=nullptr;std::uint16_t* indices_out=nullptr;
 Advance_Primitive_Vertex_24(static_cast<int>(count*6),reinterpret_cast<void**>(&vertices),&s.Vertex);Advance_Primitive_Indices(static_cast<int>(count*12),reinterpret_cast<void**>(&indices_out),&s.Index);
 std::uint16_t first=0;for(auto* it=s.Items.First;it!=s.Items.Last;++it){auto& beam=*reinterpret_cast<Laser_Beam*>(*it);Generate_Laser_Beam(beam,**static_cast<Camera_Geometry**>(context));Write_Laser_Beam(beam,vertices,indices_out,first);first=static_cast<std::uint16_t>(first+6);}
}
void Draw_Laser_Beams(void* context,int vertex,int index){
 auto& s=State();const auto count=s.Items.size();if(!count)return;
 if(vertex>=0&&index>=0&&s.Vertex>=0&&s.Index>=0){Set_World_Matrix(reinterpret_cast<const std::uint32_t*>(identity));Set_Slot_Object_Flags(0,reinterpret_cast<Laser_Beam*>(s.Items.First[0])->Texture,0,0);const bool alternate=s.Alternate&&!(std::fabs((*static_cast<Camera_Geometry**>(context))->Transform[10])<.5f);Draw_Pooled_Primitive_Range(vertex,s.Vertex,index,s.Index,static_cast<std::uint32_t>(count*6),static_cast<std::uint32_t>(count*4),0,1,alternate,0,0);}
 Clear();s.Task=nullptr;s.Vertex=s.Index=-1;
}
void Release_Laser_Beam_Queue() noexcept{auto& s=State();if(s.Items.First)game_stl::Free_Storage(&s.Items);s.Task=nullptr;s.Vertex=s.Index=-1;}
}
namespace {
void* Construct_Beam(void* p,float w,float l,const float* uv){return ::new(p)engine::graphics::Laser_Beam(w,l,uv);}
void* Delete_Beam(void* p,unsigned flags){auto* b=static_cast<engine::graphics::Laser_Beam*>(p);b->~Laser_Beam();if(flags&1)foundation::Deallocate(p);return p;}
}
REIMPL_REPLACE(0x1407a8860,Construct_Beam);
REIMPL_REPLACE(0x1407a9ef0,Delete_Beam);
REIMPL_REPLACE(0x1407a9040,engine::graphics::Queue_Laser_Beam_Unfiltered);
REIMPL_REPLACE(0x1407a9320,engine::graphics::Prepare_Laser_Beams);
REIMPL_REPLACE(0x1407a9190,engine::graphics::Draw_Laser_Beams);

namespace {
void Destroy_Beam(void* p){static_cast<engine::graphics::Laser_Beam*>(p)->~Laser_Beam();}
void* Delete_Beam_Member(void* p,unsigned flags){return Delete_Beam(static_cast<char*>(p)-0x10,flags);}
void* Delete_Beam_Cull(void* p,unsigned flags){return Delete_Beam(static_cast<char*>(p)-0x20,flags);}
const void* Beam_Type(){return engine::graphics::Laser_Beam_Runtime_Type();}
void* Clone_Beam(void* p){return static_cast<engine::graphics::Laser_Beam*>(p)->Clone();}
const char* Beam_Name(void* p){return static_cast<engine::graphics::Laser_Beam*>(p)->Name();}
void Submit_Beam(void* p,void* c){static_cast<engine::graphics::Laser_Beam*>(p)->Queue(c);}
void Draw_Beam(void* p,void* c){static_cast<engine::graphics::Laser_Beam*>(p)->Reserved_9(c);}
void Bounds_Beam(void* p,float* b){static_cast<engine::graphics::Laser_Beam*>(p)->Local_Bounds(b);}
void Geometry_Beam(void* p,void* c){engine::graphics::Generate_Laser_Beam(*static_cast<engine::graphics::Laser_Beam*>(p),**static_cast<engine::graphics::Camera_Geometry**>(c));}
void Write_Beam(void* p,engine::graphics::Laser_Vertex** v,std::uint16_t** i,std::uint16_t first){engine::graphics::Write_Laser_Beam(*static_cast<engine::graphics::Laser_Beam*>(p),*v,*i,first);}
}
REIMPL_REPLACE(0x1407a89b0,Destroy_Beam);
REIMPL_REPLACE(0x1407a9ed8,Delete_Beam_Member);
REIMPL_REPLACE(0x1407a9ee4,Delete_Beam_Cull);
REIMPL_REPLACE(0x1407a9fa0,Beam_Type);
REIMPL_REPLACE(0x1407a8eb0,Clone_Beam);
REIMPL_REPLACE(0x1407a9f90,Beam_Name);
REIMPL_REPLACE(0x1407a8a50,Submit_Beam);
REIMPL_REPLACE(0x1407a8bc0,Draw_Beam);
REIMPL_REPLACE(0x1407a8e30,Bounds_Beam);
REIMPL_REPLACE(0x1407a93f0,Geometry_Beam);
REIMPL_REPLACE(0x1407a9980,Write_Beam);
REIMPL_REPLACE(0x1407a9fb0,engine::graphics::Task_Type);
REIMPL_REPLACE(0x1407a9c40,engine::graphics::Draw_Task);
REIMPL_REPLACE(0x1407a9de0,engine::graphics::Fill_Task);
