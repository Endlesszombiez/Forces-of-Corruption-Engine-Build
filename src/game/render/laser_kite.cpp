#include "shadow_bounds.hpp"
#include "laser_kite.hpp"
#include "rigid_scene.hpp"
#include "asset_manager_state.hpp"
#include "color_conversion.hpp"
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
#include "game/foundation/memory.hpp"
#include "game/foundation/array_storage.hpp"
#include "game/statics/msvc_stl.hpp"
#include "core/hook.hpp"
#include <cmath>
#include <cstring>
#include <memory>
namespace engine::graphics {
namespace {
constexpr float identity[]={1,0,0,0,0,1,0,0,0,0,1,0};
constexpr float initial_uv[][2]={{0,.125f},{0,0},{.125f,0},{.125f,.125f}};
struct Kite_Task {Render_Task Base;float Sort[6];int Vertex,Unwritten84;};
static_assert(sizeof(Kite_Task)==0x88&&offsetof(Kite_Task,Vertex)==0x80);
struct Batch {
 game_stl::Vector<std::uintptr_t> Items{};Kite_Task* Task=nullptr;int Vertex=-1;float Attenuation=0;float UV[4][2]={{0,.125f},{0,0},{.125f,0},{.125f,.125f}};
 ~Batch(){if(Items.First)game_stl::Free_Storage(&Items);}
};
Batch& State(){static Batch value;return value;}
void Clear(){auto& s=State();s.Items.Last=s.Items.First;}
void Fill_Task(void* object,void* context,int vertex){Prepare_Laser_Kites(context);static_cast<Kite_Task*>(object)->Vertex=vertex;}
void Draw_Task(void* object){auto* t=static_cast<Kite_Task*>(object);Draw_Laser_Kites(nullptr,t->Vertex);}
const void* Task_Type(){static const Render_Task_Type type{0,static_cast<const Render_Task_Type*>(Render_Task_Identity())};return &type;}
void* const task_table[]={reinterpret_cast<void*>(Delete_Render_Task_88),reinterpret_cast<void*>(Task_Type),reinterpret_cast<void*>(Draw_Task),reinterpret_cast<void*>(Fill_Task)};
void Point(const float* m,const float* p,float* out){for(int row=0;row<3;++row)out[row]=(m[row*4+1]*p[1]+m[row*4]*p[0])+m[row*4+2]*p[2]+m[row*4+3];}
void Normalize(float* v,bool perpendicular){const float length=perpendicular?std::sqrt(v[1]*v[1]+v[0]*v[0]+v[2]*v[2]):std::sqrt(v[0]*v[0]+v[1]*v[1]+v[2]*v[2]);if(length>0){const float inverse=1.0f/length;for(int i=0;i<3;++i)v[i]*=inverse;}}
void Release_Texture(void* p){if(p)reinterpret_cast<void(*)(void*)>((*static_cast<void***>(p))[1])(p);}
void Retain(void* p){if(p)reinterpret_cast<void(*)(void*)>((*static_cast<void***>(p))[0])(p);}
}
float& Laser_Kite_Attenuation() noexcept{return State().Attenuation;}
void Reset_Laser_Kite_UV() noexcept{std::memcpy(State().UV,initial_uv,sizeof initial_uv);}
void* Laser_Kite::operator new(std::size_t n){return foundation::Allocate(n);}
void Laser_Kite::operator delete(void* p) noexcept{foundation::Deallocate(p);}
Laser_Kite::Laser_Kite(float width,float length,const float* offset):Width(width),Length(length),Color(0x00ffffff),Texture(nullptr){
 const float half=length*.5f;Start[0]=Start[2]=End[0]=End[2]=0;Start[1]=-half;End[1]=half;
 Difference[0]=Difference[2]=0;Difference[1]=half-(-half);UV[0]=UV[1]=0;
 Texture=leaf::Find_Load_Texture_YI(*Asset_Manager_Field<void*>(),"p_particle_master.tga",1,1,0);Retain(Texture);UV[0]=offset[0]*.125f;UV[1]=offset[1]*.125f;
 // The original name buffer and generated vertices are not initialized here.
}
Laser_Kite::~Laser_Kite(){Release_Texture(Texture);Texture=nullptr;Clear();}
const Renderable_Type* Laser_Kite_Runtime_Type(){static const Renderable_Type type{0,Base_Renderable_Type()};return &type;}
const Renderable_Type* Laser_Kite::Runtime_Type() const noexcept{return Laser_Kite_Runtime_Type();}
void* Laser_Kite::Clone(){const float offsets[]={0,0};auto* copy=new Laser_Kite(Width,Length,offsets);copy->UV[0]=UV[0];copy->UV[1]=UV[1];copy->Color=Color;return copy;}
const char* Laser_Kite::Name() const noexcept{return Name_Storage;}
float Laser_Kite::Local_Bounds(float* out){for(int i=0;i<3;++i){out[i]=(Start[i]+End[i])*.5f;out[i+3]=Length*.5f;}return out[5];}
void Laser_Kite::Set_Color(const float* color){std::uint8_t r,g,b,a;Float_Color_To_Bytes(color,&r,&g,&b,&a);Color=(std::uint32_t(a)<<24)|(std::uint32_t(r)<<16)|(std::uint32_t(g)<<8)|b;}
void Laser_Kite::Queue(void* context){if(!Refresh_Renderable_Parent_Flag(this)&&!(Flags[0]&0xd)&&(static_cast<Render_Task_Context*>(context)->Mask&0x100))Queue_Laser_Kite_Unfiltered(this,context);}
void Generate_Laser_Kite(Laser_Kite& kite,const Camera_Geometry& camera){
 constexpr float square[][3]={{-1,-1,0},{-1,1,0},{1,1,0},{1,-1,0}};std::memcpy(kite.Vertices,square,sizeof square);
 const auto* current=static_cast<const float*>(kite.Get_Transform());
 auto generate=[&](const float* matrix){
 float a[3],b[3];Point(matrix,kite.Start,a);Point(matrix,kite.End,b);
 if(kite.Length==0)return;
 float projectedA[3],projectedB[3];leaf::Project_Position_CB(const_cast<Camera_Geometry*>(&camera),a,projectedA);leaf::Project_Position_CB(const_cast<Camera_Geometry*>(&camera),b,projectedB);
 float nearA[3],nearB[3],nearSide[3];leaf::Camera_Point_On_Near_Plane_BY(&camera,projectedB,nearB);leaf::Camera_Point_On_Near_Plane_BY(&camera,projectedA,nearA);
 const float side[]={-(projectedA[1]-projectedB[1])+projectedB[0],(projectedA[0]-projectedB[0])+projectedB[1]};leaf::Camera_Point_On_Near_Plane_BY(&camera,side,nearSide);
 float direction[3],perpendicular[3];for(int i=0;i<3;++i){direction[i]=-(nearA[i]-nearB[i]);perpendicular[i]=-(nearSide[i]-nearB[i]);}
 const float dx=a[0]-b[0],dy=a[1]-b[1],dz=a[2]-b[2];const auto* view=camera.Inverse;
 const float y=(dy*view[5]+dx*view[4])+dz*view[6],x=(dy*view[1]+dx*view[0])+dz*view[2];float ratio=std::sqrt(y*y+x*x);if(ratio<=1)ratio=1;
 Normalize(perpendicular,true);Normalize(direction,false);
 const float depth=(((a[0]+b[0])*view[8]+(a[1]+b[1])*view[9]+(a[2]+b[2])*view[10])*.5f+view[11]+camera.Near)/(camera.Far-camera.Near);
 const float scale=(1.0f-depth*Laser_Kite_Attenuation())*kite.Width,negative=-scale;
 for(int i=0;i<3;++i){const float center=matrix[i*4+3];kite.Vertices[0][i]=perpendicular[i]*scale+center;kite.Vertices[1][i]=scale*direction[i]*ratio+center;kite.Vertices[2][i]=perpendicular[i]*negative+center;kite.Vertices[3][i]=negative*direction[i]+center;}
 };
 if(rigid::active && rigid::laser_mode)
  rigid::active->Draw_Laser(kite,true,Laser_Kite_Attenuation(),camera,current,generate);
 else generate(current);
}
void Write_Laser_Kite(const Laser_Kite& kite,Laser_Vertex*& vertex){
 for(int i=0;i<4;++i){std::memcpy(vertex[i].Position,kite.Vertices[i],12);vertex[i].Color=kite.Color;vertex[i].UV[0]=State().UV[i][0]+kite.UV[0];vertex[i].UV[1]=State().UV[i][1]+kite.UV[1];}vertex+=4;
}
void Queue_Laser_Kite_Unfiltered(void* object,void* context){
 if(rigid::active && rigid::laser_mode)
  rigid::active->Capture_Laser(context,*static_cast<Laser_Kite*>(object),true,Laser_Kite_Attenuation());
 auto& s=State();if(s.Items.First==s.Items.Last){
  std::unique_ptr<Kite_Task,void(*)(Kite_Task*)> task(static_cast<Kite_Task*>(foundation::Allocate(sizeof(Kite_Task))),[](Kite_Task* p){Delete_Render_Task_88(p,1);});
  Construct_Base_Render_Task(task.get(),context,nullptr,nullptr,task->Sort);task->Base.VTable=const_cast<void**>(task_table);task->Vertex=-1;task->Sort[0]=task->Sort[1]=task->Sort[2]=0;task->Sort[3]=task->Sort[4]=task->Sort[5]=.5f;
  if(leaf::Add_Indexed_Membership_BV(context,task.get(),8))
   shadow_bounds::Collection::Submit(context,task->Sort,task->Sort+3);
  s.Task=task.release();
 }
 foundation::Append_Qword(&s.Items,reinterpret_cast<std::uintptr_t>(object));s.Task->Base.Pending+=std::uint64_t{4}<<32;
}
void Prepare_Laser_Kites(void* context){
 auto& s=State();const auto count=s.Items.size();if(!count)return;Laser_Vertex* vertices=nullptr;
 Advance_Primitive_Vertex_24(static_cast<int>(count*4),reinterpret_cast<void**>(&vertices),&s.Vertex);
 for(auto* it=s.Items.First;it!=s.Items.Last;++it){auto& kite=*reinterpret_cast<Laser_Kite*>(*it);Generate_Laser_Kite(kite,**static_cast<Camera_Geometry**>(context));Write_Laser_Kite(kite,vertices);}
}
void Draw_Laser_Kites(void*,int vertex){
 auto& s=State();const auto count=s.Items.size();if(!count)return;
 if(vertex>=0&&s.Vertex>=0){Set_World_Matrix(reinterpret_cast<const std::uint32_t*>(identity));Set_Slot_Object_Flags(0,reinterpret_cast<Laser_Kite*>(s.Items.First[0])->Texture,0,0);Draw_Pooled_Primitive_Range(vertex,s.Vertex,-1,0,static_cast<std::uint32_t>(count*4),static_cast<std::uint32_t>(count),4,1,0,0,0);}
 Clear();s.Task=nullptr;s.Vertex=-1;
}
void Release_Laser_Kite_Queue() noexcept{auto& s=State();if(s.Items.First)game_stl::Free_Storage(&s.Items);s.Task=nullptr;s.Vertex=-1;}
}
namespace {
void* Construct_Kite(void* p,float w,float l,const float* uv){return ::new(p)engine::graphics::Laser_Kite(w,l,uv);}
void* Delete_Kite(void* p,unsigned flags){auto* k=static_cast<engine::graphics::Laser_Kite*>(p);k->~Laser_Kite();if(flags&1)foundation::Deallocate(p);return p;}
void Destroy_Kite(void* p){static_cast<engine::graphics::Laser_Kite*>(p)->~Laser_Kite();}
void* Delete_Kite_Member(void* p,unsigned flags){return Delete_Kite(static_cast<char*>(p)-0x10,flags);}
void* Delete_Kite_Cull(void* p,unsigned flags){return Delete_Kite(static_cast<char*>(p)-0x20,flags);}
const void* Kite_Type(){return engine::graphics::Laser_Kite_Runtime_Type();}
void* Clone_Kite(void* p){return static_cast<engine::graphics::Laser_Kite*>(p)->Clone();}
const char* Kite_Name(void* p){return static_cast<engine::graphics::Laser_Kite*>(p)->Name();}
void Submit_Kite(void* p,void* c){static_cast<engine::graphics::Laser_Kite*>(p)->Queue(c);}
void Bounds_Kite(void* p,float* b){static_cast<engine::graphics::Laser_Kite*>(p)->Local_Bounds(b);}
void Color_Kite(void* p,const float* c){static_cast<engine::graphics::Laser_Kite*>(p)->Set_Color(c);}
void Geometry_Kite(void* p,void* c){engine::graphics::Generate_Laser_Kite(*static_cast<engine::graphics::Laser_Kite*>(p),**static_cast<engine::graphics::Camera_Geometry**>(c));}
}
REIMPL_REPLACE(0x1407a9fc0,Construct_Kite);
REIMPL_REPLACE(0x1407ab580,Delete_Kite);
REIMPL_REPLACE(0x1407aa190,Destroy_Kite);
REIMPL_REPLACE(0x1407ab560,Delete_Kite_Member);
REIMPL_REPLACE(0x1407ab56c,Delete_Kite_Cull);
REIMPL_REPLACE(0x1407ab630,Kite_Type);
REIMPL_REPLACE(0x1407aa480,Clone_Kite);
REIMPL_REPLACE(0x1407ab620,Kite_Name);
REIMPL_REPLACE(0x1407aa2b0,Submit_Kite);
REIMPL_REPLACE(0x1407aa400,Bounds_Kite);
REIMPL_REPLACE(0x1407aa210,Color_Kite);
REIMPL_REPLACE(0x1407aaab0,Geometry_Kite);
REIMPL_REPLACE(0x1407aa6a0,engine::graphics::Queue_Laser_Kite_Unfiltered);
REIMPL_REPLACE(0x1407aa8e0,engine::graphics::Prepare_Laser_Kites);
REIMPL_REPLACE(0x1407aa7d0,engine::graphics::Draw_Laser_Kites);
REIMPL_REPLACE(0x1407ab640,engine::graphics::Task_Type);
REIMPL_REPLACE(0x1407ab260,engine::graphics::Draw_Task);
REIMPL_REPLACE(0x1407ab370,engine::graphics::Fill_Task);
