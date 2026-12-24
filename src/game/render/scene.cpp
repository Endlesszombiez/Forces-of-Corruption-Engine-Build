#include "scene.hpp"
#include "scene_render_settings.hpp"
#include "terrain_queries.hpp"
#include "game/net/packet_pool.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include <bit>
#include <cstring>
#include <new>
namespace engine::graphics {
namespace {
void Fields(Scene& s){
 s.Camera=nullptr;s.Time=0;for(auto& v:s.Origin)v=0;s.Radius=3;s.Distance=1000;s.Records={};
 s.Uniform=1;s.Zero1DC=s.Zero1E0=0;for(auto& v:s.Background)v=.5f;
 s.Fog_Start=1000;s.Fog_End=10000;for(auto& v:s.Fog_Color)v=1;s.Fog_Enabled=0;s.Terrain=nullptr;
 s.Defaults.Flags=0;s.Defaults.Values[0]=.9f;s.Defaults.Values[1]=1;s.Defaults.Values[2]=.25f;s.Flags[0]|=0x40;
}
void Install(Scene* s){*reinterpret_cast<void***>(s)=Base_Scene_Table();*reinterpret_cast<void***>(static_cast<MultiLinkedListMember*>(s))=Base_Scene_Member_Table();*reinterpret_cast<void***>(static_cast<Cull_Interface*>(s))=Base_Scene_Cull_Table();}
void Release_Fields(Scene& s){if(s.Terrain){Release_Owned_Render_Reference(s.Terrain);s.Terrain=nullptr;}Clear_Scene_Records(&s.Records);}
void* Indexed(Scene* p,std::int32_t i){return reinterpret_cast<std::byte*>(p)+0xc8+std::ptrdiff_t(i)*0x48;}
struct Terrain_Motion {std::byte Prefix[0xd8];void* Renderer;std::byte GapE0[0x2c];float Velocity[3],Position[3];std::byte Gap124[0x1bc];float Age;};
static_assert(offsetof(Terrain_Motion,Velocity)==0x10c&&offsetof(Terrain_Motion,Position)==0x118&&offsetof(Terrain_Motion,Age)==0x2e0);
}
void* Scene::operator new(std::size_t bytes){return foundation::Allocate(bytes);}
void Scene::operator delete(void* p) noexcept{foundation::Deallocate(p);}
Scene::Scene(){Fields(*this);}
Scene::~Scene(){Release_Fields(*this);}
const Renderable_Type* Scene::Runtime_Type() const noexcept{return Scene_Renderable_Type();}
void* Scene::Clone(){return nullptr;} // Original17d070 returns zero.
const char* Scene::Name() const noexcept{return "alScene";}
void Scene::Update(float elapsed){Advance_Scene(this,elapsed);}
float Scene::Local_Bounds(float* out){const float half=std::bit_cast<float>(0x5dde0b6bu)*.5f;out[0]=out[1]=out[2]=0;out[3]=out[4]=out[5]=half;return half;}
std::uintptr_t Scene::Set_Transform(const float*){for(unsigned i=0;i<12;++i)Transform[i]=(i%5==0)?1.f:0.f;return 0;}
void Scene::Set_Camera(void* camera){Camera=camera;}
void* Scene::Get_Camera(){return Camera;}
void Scene::Render(std::uint32_t){Apply_Scene_Render_Settings(this);}
std::uint8_t Scene::Trace_Terrain(const float* start,const float* end,void* hit){return Terrain?Trace_Terrain_Segment(Terrain,start,end,hit):0;}
std::uint32_t Scene::Cast_Ray(void*){return 0;} // Original base13b7d0 is false.
bool Scene::Attach_Indexed(Renderable* object,std::int32_t index){return net::Attach_Membership(Indexed(this,index),object?static_cast<MultiLinkedListMember*>(object):nullptr,true);}
void* Scene::Detach_Indexed(Renderable* object,std::int32_t index){return net::Detach_Membership(Indexed(this,index),object?static_cast<MultiLinkedListMember*>(object):nullptr);}
void Clear_Scene_Records(void* p){auto& records=*static_cast<game_stl::Vector<Scene_Record>*>(p);if(records.First)game_stl::Free_Storage(&records);}
std::uintptr_t Advance_Scene_Terrain(void* p,float delta){auto& t=*static_cast<Terrain_Motion*>(p);const float x=delta*t.Velocity[0]+t.Position[0],y=t.Velocity[1]*delta+t.Position[1],z=t.Velocity[2]*delta+t.Position[2];t.Position[0]=x;const auto age=delta+t.Age;t.Position[1]=y;t.Position[2]=z;t.Age=age;using Update=std::uintptr_t(*)(void*,float);return reinterpret_cast<Update>((*static_cast<void***>(t.Renderer))[1])(t.Renderer,delta);}
std::uintptr_t Advance_Scene(void* p,float elapsed){auto& scene=*static_cast<Scene*>(p);elapsed=elapsed<1.f?elapsed:1.f;const auto time=elapsed+scene.Time;scene.Time=time;if(time>28800.f)scene.Time=time-28800.f;std::uintptr_t result=0;if(scene.Terrain)result=Advance_Scene_Terrain(scene.Terrain,elapsed);auto* node=scene.Updates.Sentinel.RingNext;while(node!=&scene.Updates.Sentinel){auto* member=static_cast<MultiLinkedListMember*>(node->Reserved18);node=node->RingNext;auto* object=member?static_cast<Renderable*>(member):nullptr;using Tick=std::uintptr_t(*)(void*,float);result=reinterpret_cast<Tick>((*reinterpret_cast<void***>(object))[7])(object,elapsed);}return result;}
void* Construct_Scene(void* p){leaf::Construct_Al_Renderable_LK(p);auto* s=static_cast<Scene*>(p);Install(s);::new(&s->Objects)Scene_Object_List;::new(&s->Updates)Scene_Object_List;::new(&s->References)Scene_Reference_List;Fields(*s);return p;}
void* Destroy_Scene(void* p){auto* s=static_cast<Scene*>(p);Install(s);Release_Fields(*s);Delete_Scene_Reference_List(&s->References,0);Delete_Scene_Object_List(&s->Updates,0);Delete_Scene_Object_List(&s->Objects,0);return leaf::Destroy_Al_Renderable_LK(p);}
void* Delete_Scene(void* p,std::uint32_t flags){Destroy_Scene(p);if(flags&1)foundation::Deallocate(p);return p;}
void* Delete_Scene_Member(void* p,std::uint32_t f){return Delete_Scene(static_cast<std::byte*>(p)-0x10,f);}
void* Delete_Scene_Cull(void* p,std::uint32_t f){return Delete_Scene(static_cast<std::byte*>(p)-0x20,f);}
std::uint32_t Scene_Bounds(void* p,float* out){static_cast<Scene*>(p)->Scene::Local_Bounds(out);return 0x5dde0b6b;}
namespace {
const char* Name(Scene* p){return p->Scene::Name();}
void* Clone(Scene* p){return p->Scene::Clone();}
float Bounds(Scene* p,float* out){return p->Scene::Local_Bounds(out);}
std::uintptr_t Reset(Scene* p,const float* matrix){return p->Scene::Set_Transform(matrix);}
void Camera_Set(Scene* p,void* camera){p->Scene::Set_Camera(camera);}
void* Camera_Get(Scene* p){return p->Scene::Get_Camera();}
void Render(Scene* p,std::uint32_t flags){p->Scene::Render(flags);}
std::uint8_t Trace(Scene* p,const float* a,const float* b,void* hit){return p->Scene::Trace_Terrain(a,b,hit);}
std::uint32_t Ray(Scene* p,void* ray){return p->Scene::Cast_Ray(ray);}
bool Attach(Scene* p,Renderable* object,std::int32_t i){return p->Scene::Attach_Indexed(object,i);}
void* Detach(Scene* p,Renderable* object,std::int32_t i){return p->Scene::Detach_Indexed(object,i);}
}
void** Base_Scene_Table(){static void* table[29];static const bool initialized=[](){std::memcpy(table,Base_Renderable_Table(),18*sizeof(void*));table[2]=reinterpret_cast<void*>(Delete_Scene);table[4]=reinterpret_cast<void*>(Scene_Renderable_Type);table[5]=reinterpret_cast<void*>(Clone);table[6]=reinterpret_cast<void*>(Name);table[7]=reinterpret_cast<void*>(Advance_Scene);table[10]=reinterpret_cast<void*>(Bounds);table[11]=reinterpret_cast<void*>(Reset);table[18]=reinterpret_cast<void*>(Camera_Set);table[19]=reinterpret_cast<void*>(Camera_Get);table[20]=reinterpret_cast<void*>(Render);for(unsigned i=21;i<25;++i)table[i]=reinterpret_cast<void*>(&_purecall);table[25]=reinterpret_cast<void*>(Trace);table[26]=reinterpret_cast<void*>(Ray);table[27]=reinterpret_cast<void*>(Attach);table[28]=reinterpret_cast<void*>(Detach);return true;}();(void)initialized;return table;}
void** Base_Scene_Member_Table(){static void* table[]={reinterpret_cast<void*>(Delete_Scene_Member)};return table;}
void** Base_Scene_Cull_Table(){static void* table[]={reinterpret_cast<void*>(Delete_Scene_Cull),Base_Renderable_Cull_Table()[1]};return table;}
}
#include "core/hook.hpp"
REIMPL_REPLACE(0x140199480,engine::graphics::Construct_Scene);
REIMPL_REPLACE(0x1401996b0,engine::graphics::Destroy_Scene);
REIMPL_REPLACE(0x14019a420,engine::graphics::Delete_Scene);
REIMPL_REPLACE(0x140199ea0,engine::graphics::Advance_Scene);
REIMPL_REPLACE(0x1401322d0,engine::graphics::Advance_Scene_Terrain);
REIMPL_REPLACE(0x14019a280,engine::graphics::Clear_Scene_Records);
REIMPL_REPLACE(0x140199e10,engine::graphics::Scene_Bounds);
REIMPL_REPLACE(0x14019a5d0,engine::graphics::Reset);
REIMPL_REPLACE(0x140199c30,engine::graphics::Trace);
REIMPL_REPLACE(0x140199c50,engine::graphics::Attach);
REIMPL_REPLACE(0x140199c80,engine::graphics::Detach);
REIMPL_REPLACE(0x14019a590,engine::graphics::Camera_Get);
REIMPL_REPLACE(0x14019a5a0,engine::graphics::Name);
REIMPL_REPLACE(0x14019a5c0,engine::graphics::Camera_Set);
