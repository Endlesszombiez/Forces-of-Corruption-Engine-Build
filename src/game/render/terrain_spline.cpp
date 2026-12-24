#include "terrain_spline.hpp"
#include "terrain_queries.hpp"
#include "terrain_normals.hpp"
#include "camera_geometry.hpp"
#include "transform_state.hpp"
#include "task_context.hpp"
#include "primitive_buffers.hpp"
#include "stream_drawing.hpp"
#include "texture.hpp"
#include "device_cache.hpp"
#include "game/foundation/memory.hpp"
#include "game/net/packet_pool.hpp"
#include "game/threading/thread_identity.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_mf/leaf_api_mf.hpp"
#include <Windows.h>
#include <cmath>
#include <cstring>
#include <stdexcept>
#include <system_error>
#include <immintrin.h>
namespace engine::graphics {
namespace {
template<class T>std::size_t Size(const game_stl::Vector<T>& v){return v.First?std::size_t(v.Last-v.First):0;}
void Require(HRESULT hr){if(FAILED(hr))throw std::system_error(int(hr),std::system_category(),"Terrain spline draw");}
struct Counts{std::uint32_t Narrow=0,Wide=0,Indices=0;};
Counts Validate(const Terrain_Spline& s,bool surface){Counts c;const auto points=Size(s.Curve.Points),rows=Size(s.Curve.Samples);if(!points)return c;
 const auto crosses=!surface&&(s.Flags&1)?points*6:0;std::size_t lines=0;
 if(points>=3){if(surface||(s.Flags&4)){c.Wide=s.Vertex_Count;c.Indices=s.Index_Count;if((c.Wide&&!s.Vertices)||(c.Indices&&!s.Indices)||c.Indices%3||c.Wide>65535)throw std::invalid_argument("Invalid spline surface geometry");for(unsigned i=0;i<c.Indices;++i)if(s.Indices[i]>=c.Wide)throw std::invalid_argument("Invalid spline index");}
  if(!surface&&(s.Flags&2)&&rows){if(Size(s.Widths)<rows)throw std::invalid_argument("Missing spline widths");lines=rows*6-2;}}
 if(crosses+lines>65535)throw std::length_error("Spline debug geometry exceeds primitive limits");c.Narrow=static_cast<std::uint32_t>(crosses+lines);
 if(c.Narrow&&(s.Height_Mode>=0&&s.Height_Mode<=2)&&!s.Terrain)throw std::invalid_argument("Missing spline terrain");return c;
}
float Height(const Terrain_Spline& s,float x,float y){if(s.Height_Mode==0)return static_cast<const Terrain_Query_Data*>(s.Terrain)->Water_Height+1;if(s.Height_Mode==1||s.Height_Mode==2){float p[3];Sample_Terrain_Surface(s.Terrain,x,y,p,nullptr);return p[2]+(s.Height_Mode==2?s.Height_Offset:0);}return 0;}
void Bind(alD3dTexture* texture,std::uint8_t u=0,std::uint8_t v=0){Require(leaf::Set_Cached_Texture_LY(0,texture?texture->Native_Texture():nullptr));for(int axis=1;axis<=2;++axis){const auto value=2u*(axis==1?u:v)+1u;const bool same=Device_Cache_Field<std::uint32_t,0x4e0>()[axis]==value;const auto result=leaf::Cache_Sampler_State_MF(0,axis,value);if(!same)Require(HRESULT(result));}}
void Stage(std::uint32_t mode,const float* matrix){engine::graphics::Set_Texture_Stage_Transform(&Transforms(),0,mode,matrix);}
struct Texture_Scope{~Texture_Scope(){Stage(0,nullptr);}};
net::MembershipListLayout& List(void* terrain){if(!terrain)throw std::invalid_argument("Missing spline terrain");return *reinterpret_cast<net::MembershipListLayout*>(static_cast<std::byte*>(terrain)+0x170);}
void* Source(void* renderer){if(!renderer)throw std::invalid_argument("Missing spline renderer");return *reinterpret_cast<void**>(static_cast<std::byte*>(renderer)+8);}
template<class F>void Each(void* renderer,int mode,F action){auto& list=List(Source(renderer));auto* node=list.Sentinel.RingNext;for(unsigned i=0;i<list.Count;++i){if(!node||node==&list.Sentinel||!node->Reserved18)throw std::invalid_argument("Invalid terrain spline membership");auto& s=*reinterpret_cast<Terrain_Spline*>(static_cast<std::byte*>(node->Reserved18)-0x10);node=node->RingNext;if((s.Height_Mode!=0)==(mode==3))action(s);}}
template<class P>bool Fits(P* pool,int id,std::uint64_t count){return !count||(pool&&pool->Locked&&pool->Current==id&&pool->Cursor>=0&&pool->Cursor<=pool->Count&&count<=std::uint64_t(pool->Count-pool->Cursor));}
void Preflight(std::uint64_t n,std::uint64_t w,std::uint64_t i,int nb,int wb,int ib){if(!Fits(Primitive_Vertex_Buffers_24(),nb,n)||!Fits(Primitive_Vertex_Buffers_36(),wb,w)||!Fits(Primitive_Index_Buffers(),ib,i))throw std::invalid_argument("Spline exceeds locked primitive ranges");}
void* const Table[]={reinterpret_cast<void*>(Delete_Render_Task_78),reinterpret_cast<void*>(Render_Task_Identity),reinterpret_cast<void*>(Draw_Terrain_Spline_Task),reinterpret_cast<void*>(Fill_Terrain_Spline_Task)};
void Initialize(void* memory,const void* context,void* renderer,void* bounds,int mode,bool surface){if(!memory||!context||!renderer||!*static_cast<void* const*>(context)||(mode!=3&&mode!=5))throw std::invalid_argument("Invalid spline task input");Construct_Base_Render_Task(memory,context,nullptr,nullptr,bounds);auto& t=*static_cast<Terrain_Spline_Task*>(memory);t.Renderer=renderer;t.Mode=mode;t.Surface_Only=surface;std::memset(t.Reserved,0,sizeof t.Reserved);t.Base.VTable=const_cast<void**>(Table);}
void Select(Terrain_Spline_Task& t){std::uint64_t n=0,w=0,i=0;Each(t.Renderer,t.Mode,[&](Terrain_Spline& s){Update_Terrain_Spline_UV(&s);const auto c=Validate(s,t.Surface_Only);n+=c.Narrow;w+=c.Wide;i+=c.Indices;});if(n>INT32_MAX||w>INT32_MAX||i>INT32_MAX)throw std::length_error("Spline task exceeds pool capacity");Each(t.Renderer,t.Mode,[&](Terrain_Spline& s){const auto c=Validate(s,t.Surface_Only);s.Narrow_Count=c.Narrow;s.Wide_Count=c.Wide;s.Element_Count=c.Indices;});t.Base.Pending=w|(n<<32);t.Base.Status=static_cast<std::uint32_t>(i);}
class Camera_Scope{Camera_Geometry& Camera;Camera_Geometry Saved;bool Active=true;public:explicit Camera_Scope(Camera_Geometry& c):Camera(c),Saved(c){try{c.Near+=.3f;c.Far+=.3f;Update_Camera_Projection(c);leaf::Update_Camera_Frusta_QP(&c);leaf::Apply_Camera_Range_TD(&c);}catch(...){try{Restore();}catch(...){}throw;}}void Restore(){leaf::Apply_Camera_Range_TD(&Saved);Camera=Saved;Active=false;}~Camera_Scope(){if(Active){try{Restore();}catch(...){Camera=Saved;}}}};
}
void* Terrain_Spline::operator new(std::size_t n){return foundation::Allocate(n);}void Terrain_Spline::operator delete(void* p)noexcept{foundation::Deallocate(p);}void Terrain_Spline::Destroy(){delete this;}
void Terrain_Spline::Set_Texture(alD3dTexture* t){if(t==Texture)return;if(t)t->AddRef();auto* old=Texture;Texture=t;if(old)old->Release();}
std::uint8_t& Terrain_Spline_Surface_Only()noexcept{static std::uint8_t value=1;return value;}
void Update_Terrain_Spline_UV(void* object){if(::GetCurrentThreadId()==*threading::Main_Id_Field<DWORD>()&&*Render_Pass_Active_Field<std::uint8_t>())return;auto& s=*static_cast<Terrain_Spline*>(object);if(!s.Terrain)return;const float elapsed=*reinterpret_cast<const float*>(static_cast<const std::byte*>(s.Terrain)+0x2e0)-s.Start;auto fraction=[&](float speed){if(speed==0||std::isnan(speed))return 0.f;const float x=speed*elapsed;const auto i=_mm_cvttss_si32(_mm_set_ss(x));float integral=x;if(i!=INT32_MIN&&float(i)!=x)integral=float(i-(std::signbit(x)?1:0));return x-integral;};const float u=fraction(s.U_Speed),v=fraction(s.V_Speed);std::memset(s.Matrix,0,sizeof s.Matrix);s.Matrix[0]=s.Matrix[5]=s.Matrix[10]=1;s.Matrix[3]=u;s.Matrix[7]=(u*s.Matrix[4]+v*s.Matrix[5])+s.Matrix[7];s.Matrix[11]=(u*s.Matrix[8]+v*s.Matrix[9])+s.Matrix[11];}
void Count_Terrain_Spline(void* object,std::uint32_t* narrow,std::uint32_t* wide,std::uint32_t* indices,bool surface){auto& s=*static_cast<Terrain_Spline*>(object);const auto c=Validate(s,surface);*narrow=c.Narrow;*wide=c.Wide;*indices=c.Indices;s.Narrow_Count=c.Narrow;s.Wide_Count=c.Wide;s.Element_Count=c.Indices;}
void Fill_Terrain_Spline(void* object,int nb,int wb,int ib,bool surface){auto& s=*static_cast<Terrain_Spline*>(object);const auto c=Validate(s,surface);Preflight(c.Narrow,c.Wide,c.Indices,nb,wb,ib);void *n=nullptr,*w=nullptr,*i=nullptr;int ns=-1,ws=-1,is=-1;if(c.Narrow)Advance_Primitive_Vertex_24(c.Narrow,&n,&ns);if(c.Wide)Advance_Primitive_Vertex_36(c.Wide,&w,&ws);if(c.Indices)Advance_Primitive_Indices(c.Indices,&i,&is);if(c.Wide)std::memcpy(w,s.Vertices,c.Wide*36);if(c.Indices)std::memcpy(i,s.Indices,c.Indices*2);auto* out=static_cast<Shadow_Vertex*>(n);const auto put=[&](float x,float y,float z,std::uint32_t color){*out++={{x,y,z},color,{0,0}};};
 if(!surface&&(s.Flags&1))for(std::size_t k=0;k<Size(s.Curve.Points);++k){const auto p=s.Curve.Points.First[k];const float z=Height(s,p.X,p.Y);const auto color=int(k)==s.Selected?0xffffff00u:0xffff00ffu;put(p.X,p.Y-4,z,color);put(p.X,p.Y+4,z,color);put(p.X-4,p.Y,z,color);put(p.X+4,p.Y,z,color);put(p.X,p.Y,z-4,color);put(p.X,p.Y,z+4,color);}
 if(!surface&&Size(s.Curve.Points)>=3&&(s.Flags&2)&&Size(s.Curve.Samples)){for(std::size_t k=0;k<Size(s.Curve.Samples);++k){const auto& p=s.Curve.Samples.First[k];const float length=std::hypot(p.Tangent.X,p.Tangent.Y);const float direction=length?p.Tangent.Y/length:1,slope=length?-p.Tangent.X/length:0;float dx=s.Widths.First[k]*.5f*direction,dy=s.Widths.First[k]*.5f*slope;put(p.Position.X+dx,p.Position.Y+dy,Height(s,p.Position.X+dx,p.Position.Y+dy),0xffff0000);put(p.Position.X,p.Position.Y,Height(s,p.Position.X,p.Position.Y),0xffff0000);put(p.Position.X,p.Position.Y,Height(s,p.Position.X,p.Position.Y),0xff0000ff);put(p.Position.X-dx,p.Position.Y-dy,Height(s,p.Position.X-dx,p.Position.Y-dy),0xff0000ff);}for(std::size_t k=0;k+1<Size(s.Curve.Samples);++k){const auto a=s.Curve.Samples.First[k].Position,b=s.Curve.Samples.First[k+1].Position;put(a.X,a.Y,Height(s,a.X,a.Y),0xff00ff00);put(b.X,b.Y,Height(s,b.X,b.Y),0xff00ff00);}}
 s.Narrow_Start=ns;s.Wide_Start=ws;s.Index_Start=is;s.Narrow_Buffer=nb;s.Wide_Buffer=wb;s.Index_Buffer=ib;
}
void Draw_Terrain_Spline(void* object,bool surface){auto& s=*static_cast<Terrain_Spline*>(object);const auto c=Validate(s,surface);const auto crosses=!surface&&(s.Flags&1)?static_cast<std::uint32_t>(Size(s.Curve.Points)*6):0;if(crosses){Bind(nullptr);Require(HRESULT(Draw_Pooled_Primitive_Range(s.Narrow_Buffer,s.Narrow_Start,-1,0,crosses,crosses/2,3,0,0,0,0)));}if(c.Wide||c.Indices){Texture_Scope restore;Stage(1,s.Matrix);Bind(s.Texture,s.Sampler_U,s.Sampler_V);Require(HRESULT(Draw_Pooled_Lit_Primitive_Range(s.Wide_Buffer,s.Wide_Start,s.Index_Buffer,s.Index_Start,c.Wide,c.Indices/3,0,7,0,0,0)));}if(c.Narrow>crosses){Bind(nullptr);const auto count=c.Narrow-crosses;Require(HRESULT(Draw_Pooled_Primitive_Range(s.Narrow_Buffer,s.Narrow_Start+crosses,-1,0,count,count/2,3,0,0,0,0)));}}
void Initialize_Terrain_Spline_List(void* terrain){::new(&List(terrain))net::PacketReferenceList;}
void Destroy_Terrain_Spline_List(void* terrain){auto& list=List(terrain);while(list.Count){auto* node=list.Sentinel.RingNext;auto* s=reinterpret_cast<Terrain_Spline*>(static_cast<std::byte*>(node->Reserved18)-0x10);net::Detach_Membership(&list,static_cast<MultiLinkedListMember*>(s));s->Release();}reinterpret_cast<net::PacketReferenceList*>(&list)->~PacketReferenceList();}
void Attach_Terrain_Spline(void* terrain,Terrain_Spline* s){if(!s)throw std::invalid_argument("Null terrain spline");if(net::Attach_Membership(&List(terrain),static_cast<MultiLinkedListMember*>(s),true)){s->Terrain=terrain;s->AddRef();}}
void* Construct_Terrain_Spline_Task(void* memory,const void* context,void* renderer,void* bounds,int mode,bool surface){Initialize(memory,context,renderer,bounds,mode,surface);Select(*static_cast<Terrain_Spline_Task*>(memory));return memory;}
Terrain_Spline_Task* Queue_Terrain_Spline_Task(void* context,void* renderer,void* bounds,int mode,bool surface){auto* t=static_cast<Terrain_Spline_Task*>(foundation::Allocate(sizeof(Terrain_Spline_Task)));bool initialized=false;try{Initialize(t,context,renderer,bounds,mode,surface);initialized=true;net::Attach_Membership(&static_cast<Render_Task_Context*>(context)->Lists[mode==5?7:0],t,true);Select(*t);}catch(...){if(initialized)Delete_Render_Task_78(t,1);else foundation::Deallocate_Sized(t,sizeof(*t));throw;}return t;}
void Fill_Terrain_Spline_Task(void* object,void*,int nb,int wb,int ib){auto& t=*static_cast<Terrain_Spline_Task*>(object);std::uint64_t n=0,w=0,i=0;Each(t.Renderer,t.Mode,[&](Terrain_Spline& s){const auto c=Validate(s,t.Surface_Only);n+=c.Narrow;w+=c.Wide;i+=c.Indices;});Preflight(n,w,i,nb,wb,ib);Each(t.Renderer,t.Mode,[&](Terrain_Spline& s){Fill_Terrain_Spline(&s,nb,wb,ib,t.Surface_Only);});}
void Draw_Terrain_Spline_Task(void* object,void* context){if(!object||!context||!*static_cast<void**>(context))throw std::invalid_argument("Missing spline draw camera");auto& t=*static_cast<Terrain_Spline_Task*>(object);if(*reinterpret_cast<const std::uint32_t*>(static_cast<const std::byte*>(context)+0x1c)&6)return;const std::uint32_t identity[]={0x3f800000,0,0,0,0,0x3f800000,0,0,0,0,0x3f800000,0};Set_World_Matrix(identity);*Inverse_Basis_Dirty_Field()=1;try{if(t.Mode==3){Camera_Scope restore(**static_cast<Camera_Geometry**>(context));Each(t.Renderer,t.Mode,[&](Terrain_Spline& s){Draw_Terrain_Spline(&s,t.Surface_Only);});restore.Restore();}else Each(t.Renderer,t.Mode,[&](Terrain_Spline& s){Draw_Terrain_Spline(&s,t.Surface_Only);});}catch(...){Invalidate_Device_Bindings();throw;}}
}
