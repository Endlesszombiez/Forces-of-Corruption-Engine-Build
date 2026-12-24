#include "terrain_ribbon.hpp"
#include "camera_geometry.hpp"
#include "terrain_queries.hpp"
#include "terrain_tasks.hpp"
#include "primitive_buffers.hpp"
#include "primitive_effects.hpp"
#include "stream_drawing.hpp"
#include "asset_manager.hpp"
#include "asset_manager_state.hpp"
#include "texture.hpp"
#include "transform_state.hpp"
#include "device_cache.hpp"
#include "render_features.hpp"
#include "task_context.hpp"
#include "game/foundation/memory.hpp"
#include "game/net/packet_pool.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_mf/leaf_api_mf.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include <cmath>
#include <cstring>
#include <stdexcept>
#include <system_error>
#include <immintrin.h>
namespace engine::graphics {
namespace {
template<class T>std::size_t Size(const game_stl::Vector<T>& v){return v.First?std::size_t(v.Last-v.First):0;}
bool Available(const Terrain_Ribbon& r){return r.Mode!=12||Primitive_Mode_Available(12,0);}
std::uint32_t Segments(const Terrain_Ribbon& r){std::uint64_t n=0;for(std::size_t i=0;i+1<Size(r.Points);++i)n+=r.Points.First[i].Segments;if(n>16383)throw std::length_error("Ribbon segments exceed primitive limits");return static_cast<std::uint32_t>(n);}
struct Counts {int Wide=0,Narrow=0;};
Counts Validate(const Terrain_Ribbon& r,bool debug){
 if(Size(r.Points)<=2||!Available(r))return {};
 const auto p=Size(r.Points),v=Size(r.Positions);const auto segments=Segments(r);
 if(v!=2*(std::size_t(segments)+1)||Size(r.Normals)<v||Size(r.Colors)<p||Size(r.Times)<p||Size(r.Hidden)<p||!(r.Width>0))throw std::invalid_argument("Invalid terrain ribbon geometry");
 const auto narrow=debug?4*std::uint64_t(segments)+8*p-2:0;if(narrow>65535)throw std::length_error("Ribbon debug geometry exceeds primitive limits");
 if(debug&&!r.Terrain)throw std::invalid_argument("Ribbon debug geometry requires terrain");return {int(segments*4),int(narrow)};
}
std::uint32_t Alpha(float value){return static_cast<std::uint32_t>(_mm_cvttss_si64(_mm_set_ss(value*255.f)))<<24;}
float Distance(const Decal_Position& a,const Decal_Position& b){const float x=a.X-b.X,y=a.Y-b.Y,z=a.Z-b.Z;return std::sqrt((y*y+x*x)+z*z);}
void Require(HRESULT status){if(FAILED(status))throw std::system_error(static_cast<int>(status),std::system_category(),"Terrain ribbon draw");}
void Bind(alD3dTexture* texture){Require(leaf::Set_Cached_Texture_LY(0,texture?texture->Native_Texture():nullptr));for(int state:{1,2}){const bool same=Device_Cache_Field<std::uint32_t,0x4e0>()[state]==1;const auto result=leaf::Cache_Sampler_State_MF(0,state,1);if(!same)Require(static_cast<HRESULT>(result));}}
net::MembershipListLayout& List(void* terrain){if(!terrain)throw std::invalid_argument("Missing ribbon terrain");return *reinterpret_cast<net::MembershipListLayout*>(static_cast<std::byte*>(terrain)+0x1b8);}
void* Terrain(void* renderer){if(!renderer)throw std::invalid_argument("Missing ribbon renderer");return *reinterpret_cast<void**>(static_cast<std::byte*>(renderer)+8);}
template<class F>void Each(void* terrain,F action){auto& list=List(terrain);auto* node=list.Sentinel.RingNext;const auto count=list.Count;for(std::uint32_t i=0;i<count;++i){if(!node||node==&list.Sentinel)throw std::invalid_argument("Truncated terrain ribbon list");auto* next=node->RingNext;auto* r=node->Reserved18?reinterpret_cast<Terrain_Ribbon*>(static_cast<std::byte*>(node->Reserved18)-0x10):nullptr;if(!r)throw std::invalid_argument("Null terrain ribbon member");action(*r);node=next;}}
class Camera_Scope {
 Camera_Geometry& Camera;Camera_Geometry Saved;bool Active=true;
public:
 explicit Camera_Scope(Camera_Geometry& c):Camera(c),Saved(c){(void)Transforms();try{c.Near+=.3f;c.Far+=.3f;Update_Camera_Projection(c);leaf::Update_Camera_Frusta_QP(&c);leaf::Apply_Camera_Range_TD(&c);}catch(...){try{Restore();}catch(...){}throw;}}
 void Restore(){leaf::Apply_Camera_Range_TD(&Saved);Camera=Saved;Active=false;}
 ~Camera_Scope()noexcept{if(Active){try{Restore();}catch(...){Camera=Saved;}}}
};
void* const Table[]={reinterpret_cast<void*>(Delete_Render_Task_78),reinterpret_cast<void*>(Render_Task_Identity),reinterpret_cast<void*>(Draw_Terrain_Ribbon_Task),reinterpret_cast<void*>(Fill_Terrain_Ribbon_Task)};
void Initialize(void* memory,const void* context,void* renderer,void* bounds,bool debug,int quality){if(!memory||!context||!renderer||!*static_cast<Camera_Geometry* const*>(context))throw std::invalid_argument("Missing ribbon task input");Construct_Base_Render_Task(memory,context,nullptr,nullptr,bounds);auto& t=*static_cast<Terrain_Ribbon_Task*>(memory);t.Renderer=renderer;t.Mode=2;t.Debug=debug;t.Quality=quality>0;t.Reserved[0]=t.Reserved[1]=0;t.Base.VTable=const_cast<void**>(Table);}
void Select(Terrain_Ribbon_Task& task,const void* context){std::uint32_t wide=0,narrow=0;auto* source=Terrain(task.Renderer);const auto& camera=**static_cast<Camera_Geometry* const*>(context);
 Each(source,[&](Terrain_Ribbon& r){if(r.Dead){net::Detach_Membership(&List(source),static_cast<MultiLinkedListMember*>(&r));r.Release();return;}if(Terrain_Ribbon_Visible(&r,camera)){const auto n=Validate(r,task.Debug);wide+=n.Wide;narrow+=n.Narrow;}});task.Base.Pending=wide|(std::uint64_t(narrow)<<32);task.Base.Status=0;
}
}
Terrain_Ribbon::Terrain_Ribbon(){Texture_Name.Capacity=15;Texture_Name.Buffer[0]=0;}
Terrain_Ribbon::~Terrain_Ribbon(){if(Texture)Texture->Release();game_stl::Tidy(&Texture_Name);game_stl::Free_Storage(&Points);game_stl::Free_Storage(&Colors);game_stl::Free_Storage(&Times);game_stl::Free_Storage(&Hidden);game_stl::Free_Storage(&Positions);game_stl::Free_Storage(&Normals);}
void* Terrain_Ribbon::operator new(std::size_t n){return foundation::Allocate(n);}void Terrain_Ribbon::operator delete(void* p)noexcept{foundation::Deallocate(p);}void Terrain_Ribbon::Destroy(){delete this;}
void Terrain_Ribbon::Set_Texture(alD3dTexture* p){if(p==Texture)return;if(p)p->AddRef();auto* old=Texture;Texture=p;if(old)old->Release();}
void Terrain_Ribbon::Set_Texture_Name(const char* name){if(!name)throw std::invalid_argument("Missing ribbon texture name");const auto n=std::strlen(name);game_stl::String fresh{};fresh.Capacity=n>15?n:15;fresh.Size=n;if(n>15)fresh.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(n+1));std::memcpy(n>15?fresh.Pointer:fresh.Buffer,name,n+1);game_stl::Tidy(&Texture_Name);Texture_Name=fresh;}
std::int32_t& Terrain_Ribbon_Debug()noexcept{static std::int32_t value=0;return value;}
float Terrain_Ribbon_Point_Opacity(void* object,std::int32_t index){const auto& r=*static_cast<const Terrain_Ribbon*>(object);if(index<0||std::size_t(index)+1>=Size(r.Points)||r.Hidden.First[index])return 0;const float elapsed=r.Time-r.Times.First[index];float fade=0;if(elapsed>r.Fade_Start){if(!(elapsed>=r.Fade_End)){const float t=(elapsed-r.Fade_Start)/(r.Fade_End-r.Fade_Start);fade=(3.f-(t+t))*(t*t);}else fade=1;}return (1.f-fade)*r.Opacity;}
void Count_Terrain_Ribbon(void* object,std::uint32_t* wide,std::uint32_t* narrow,std::uint32_t* indices,bool debug){*wide=*narrow=*indices=0;const auto& r=*static_cast<const Terrain_Ribbon*>(object);const auto n=Validate(r,debug);*wide=n.Wide;*narrow=n.Narrow;}
void Fill_Terrain_Ribbon_Debug(void* object,bool debug){if(!debug)return;auto& r=*static_cast<Terrain_Ribbon*>(object);const auto count=Validate(r,true);if(!count.Narrow)return;void* storage=nullptr;int start=-1;Advance_Primitive_Vertex_24(count.Narrow,&storage,&start);auto* out=static_cast<Shadow_Vertex*>(storage);const auto put=[&](Decal_Position p,std::uint32_t color){*out++={{p.X,p.Y,p.Z},color,{0,0}};};
 std::size_t segment=0;for(auto* p=r.Points.First;p+1!=r.Points.Last;++p)for(std::uint32_t j=0;j<p->Segments;++j){const auto a=r.Positions.First[segment],b=r.Positions.First[segment+1];const Decal_Position middle{(a.X+b.X)*.5f,(a.Y+b.Y)*.5f,(a.Z+b.Z)*.5f};put(a,0xffff0000);put(middle,0xffff0000);put(middle,0xff0000ff);put(b,0xff0000ff);segment+=2;}
 for(auto* p=r.Points.First;p+1!=r.Points.Last;++p){put(p->Position,0xff00ff00);put(p[1].Position,0xff00ff00);}for(auto* p=r.Points.First;p!=r.Points.Last;++p){const auto x=p->Position.X,y=p->Position.Y,z=Terrain_Height(r.Terrain,x,y)+.1f;put({x,y-2,z},0xff7f7fff);put({x,y+2,z},0xff7f7fff);put({x-2,y,z},0xff7f7fff);put({x+2,y,z},0xff7f7fff);put({x,y,z-2},0xff7f7fff);put({x,y,z+2},0xff7f7fff);}r.Debug_Start=start;
}
void Emit_Terrain_Ribbon(void* object,std::int32_t narrow,std::int32_t wide,std::int32_t indices,bool debug){auto& r=*static_cast<Terrain_Ribbon*>(object);const auto count=Validate(r,debug);if(!count.Wide&&!count.Narrow)return;
 auto* vp=Primitive_Vertex_Buffers_36();auto* np=Primitive_Vertex_Buffers_24();if((count.Wide&&(!vp||!vp->Locked||vp->Current!=wide||vp->Cursor<0||vp->Cursor>vp->Count||count.Wide>vp->Count-vp->Cursor))||(count.Narrow&&(!np||!np->Locked||np->Current!=narrow||np->Cursor<0||count.Narrow>np->Count-np->Cursor)))throw std::invalid_argument("Ribbon exceeds locked primitive ranges");
 void* storage=nullptr;int start=-1;if(count.Wide)Advance_Primitive_Vertex_36(count.Wide,&storage,&start);auto* out=static_cast<Lit_Decal_Vertex*>(storage);float previous=Terrain_Ribbon_Point_Opacity(&r,0);const float scale=1.f/r.Width;std::size_t point_vertex=0,segment=0;
 for(std::size_t point=0;point+1<Size(r.Points);++point){const float next=Terrain_Ribbon_Point_Opacity(&r,static_cast<int>(point+1));for(std::uint32_t local=0;local<r.Points.First[point].Segments;++local){const bool flip=(segment++&1)==0;const auto i=point_vertex;const std::size_t ix[]={flip?i:i+1,flip?i+1:i,flip?i+3:i+2,flip?i+2:i+3};point_vertex+=2;const float a=(Distance(r.Positions.First[ix[3]],r.Positions.First[ix[0]])*scale)*.5f,b=(Distance(r.Positions.First[ix[2]],r.Positions.First[ix[1]])*scale)*.5f;const float u[]={flip?0.f:1.f,flip?1.f:0.f,flip?1.f:0.f,flip?0.f:1.f},v[]={.5f-a,.5f-b,b+.5f,a+.5f};for(int k=0;k<4;++k)*out++={r.Positions.First[ix[k]],r.Normals.First[ix[k]],(r.Colors.First[point]&0xffffff)|Alpha(k<2?previous:next),{u[k],v[k]}};}previous=next;}
 Fill_Terrain_Ribbon_Debug(&r,debug);r.Vertex_Start=start;r.Debug_Buffer=narrow;r.Vertex_Buffer=wide;r.Index_Buffer=indices;
}
bool Terrain_Ribbon_Visible(void* object,const Camera_Geometry& camera){auto& r=*static_cast<Terrain_Ribbon*>(object);r.Visible=0;if(Size(r.Points)<=2||!r.Terrain)return false;std::uint32_t mask=0;r.Visible=Classify_Frustum_Box(camera.Frustum,r.Bounds,&mask)!=1;return r.Visible!=0;}
void Draw_Terrain_Ribbon(void* object,bool debug,int quality){auto& r=*static_cast<Terrain_Ribbon*>(object);if(Size(r.Points)<=2||!Available(r))return;const auto count=Validate(r,debug);if(!count.Wide&&!count.Narrow)return;if(count.Wide){if(!r.Texture){auto* manager=*Asset_Manager_Field<Asset_Manager*>();if(!manager)throw std::logic_error("Ribbon requires asset manager");r.Set_Texture(manager->Textures.Find_Load(r.Texture_Name.c_str(),true,true,0));}Bind(r.Texture);Require(static_cast<HRESULT>(Draw_Pooled_Lit_Primitive_Range(r.Vertex_Buffer,r.Vertex_Start,-1,0,count.Wide,count.Wide/4,4,r.Mode,0,0,quality)));}if(count.Narrow){Bind(nullptr);Require(static_cast<HRESULT>(Draw_Pooled_Primitive_Range(r.Debug_Buffer,r.Debug_Start,-1,0,count.Narrow,count.Narrow/2,3,0,0,0,quality)));}}
void Initialize_Terrain_Ribbon_List(void* terrain){::new(&List(terrain))net::PacketReferenceList;}
void Destroy_Terrain_Ribbon_List(void* terrain){auto& list=List(terrain);while(list.Count){auto* node=list.Sentinel.RingNext;auto* r=reinterpret_cast<Terrain_Ribbon*>(static_cast<std::byte*>(node->Reserved18)-0x10);net::Detach_Membership(&list,static_cast<MultiLinkedListMember*>(r));r->Release();}reinterpret_cast<net::PacketReferenceList*>(&list)->~PacketReferenceList();}
void Attach_Terrain_Ribbon(void* terrain,Terrain_Ribbon* r){if(!r)throw std::invalid_argument("Null terrain ribbon");if(net::Attach_Membership(&List(terrain),static_cast<MultiLinkedListMember*>(r),true)){r->Terrain=terrain;r->AddRef();}}
bool Ribbon_Source_Requires_Quality(void* renderer)noexcept{if(!renderer||!Render_Features().Stencil)return false;auto* terrain=*reinterpret_cast<void**>(static_cast<std::byte*>(renderer)+8);if(!terrain)return false;auto& list=*reinterpret_cast<net::MembershipListLayout*>(static_cast<std::byte*>(terrain)+0x1b8);auto* node=list.Sentinel.RingNext;for(std::uint32_t i=0;i<list.Count&&node&&node!=&list.Sentinel;++i,node=node->RingNext){auto* r=reinterpret_cast<const Terrain_Ribbon*>(static_cast<const std::byte*>(node->Reserved18)-0x10);if(r->Mode==8)return true;}return false;}
void* Construct_Terrain_Ribbon_Task(void* memory,const void* context,void* renderer,void* bounds,bool debug,int quality){Initialize(memory,context,renderer,bounds,debug,quality);Select(*static_cast<Terrain_Ribbon_Task*>(memory),context);return memory;}
Terrain_Ribbon_Task* Queue_Terrain_Ribbon_Task(void* context,void* renderer,void* bounds,bool debug,int quality){auto* t=static_cast<Terrain_Ribbon_Task*>(foundation::Allocate(sizeof(Terrain_Ribbon_Task)));bool initialized=false;try{Initialize(t,context,renderer,bounds,debug,quality);initialized=true;net::Attach_Membership(&static_cast<Render_Task_Context*>(context)->Lists[0],t,true);Select(*t,context);}catch(...){if(initialized)Delete_Render_Task_78(t,1);else foundation::Deallocate_Sized(t,sizeof(*t));throw;}return t;}
void Fill_Terrain_Ribbon_Task(void* object,void*,std::int32_t narrow,std::int32_t wide,std::int32_t indices){auto& t=*static_cast<Terrain_Ribbon_Task*>(object);auto* source=Terrain(t.Renderer);std::uint64_t nv=0,wv=0;Each(source,[&](Terrain_Ribbon& r){if(r.Visible){const auto c=Validate(r,t.Debug);nv+=c.Narrow;wv+=c.Wide;}});const auto check=[](auto* pool,int id,std::uint64_t count){return !count||(pool&&pool->Locked&&pool->Current==id&&pool->Cursor>=0&&pool->Cursor<=pool->Count&&count<=std::uint64_t(pool->Count-pool->Cursor));};if(!check(Primitive_Vertex_Buffers_24(),narrow,nv)||!check(Primitive_Vertex_Buffers_36(),wide,wv))throw std::invalid_argument("Ribbon task exceeds locked primitive ranges");Each(source,[&](Terrain_Ribbon& r){if(r.Visible)Emit_Terrain_Ribbon(&r,narrow,wide,indices,t.Debug);});}
void Draw_Terrain_Ribbon_Task(void* object,void* context){if(!object||!context||!*static_cast<Camera_Geometry**>(context))throw std::invalid_argument("Missing ribbon draw camera");auto& t=*static_cast<Terrain_Ribbon_Task*>(object);const std::uint32_t identity[]={0x3f800000,0,0,0,0,0x3f800000,0,0,0,0,0x3f800000,0};Set_World_Matrix(identity);*Inverse_Basis_Dirty_Field()=1;Camera_Scope restore(**static_cast<Camera_Geometry**>(context));try{Each(Terrain(t.Renderer),[&](Terrain_Ribbon& r){if(r.Visible)Draw_Terrain_Ribbon(&r,t.Debug,t.Quality);});restore.Restore();}catch(...){Invalidate_Device_Bindings();throw;}}
}
