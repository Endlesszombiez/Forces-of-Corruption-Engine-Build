#include "hierarchy_model.hpp"
#include "collision_children.hpp"
#include "tick_attachments.hpp"
#include "tick_transforms.hpp"
#include "segment_box.hpp"
#include "game/application/development_session.hpp"
#include <bit>
#include <cstdlib>
#include "vulkan_display.hpp"
#include "hierarchy_pose.hpp"
#include "model_access.hpp"
#include "mesh_queries.hpp"
#include "renderable_mesh.hpp"
#include "game/foundation/memory.hpp"
#include "game/anim/animation_math.hpp"
#include "core/hook.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <memory>
#include <stdexcept>
#include <xmmintrin.h>
namespace engine::graphics {
namespace {
bool Is(Renderable* p,const Renderable_Type* type){for(auto* t=p->Runtime_Type();t;t=t->Parent)if(t==type)return true;return false;}
void Release_Field(RefCountClass*& p){if(!p)return;try{p->Release();}catch(...){if(!p->RefCount)p->AddRef();throw;}p=nullptr;}
float Min(float a,float b){return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a),_mm_set_ss(b)));}
float Max(float a,float b){return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a),_mm_set_ss(b)));}
}
Hierarchy_Settings& Hierarchy_Options() noexcept{static Hierarchy_Settings s;return s;}
void Set_Hierarchy_Local_Lights(std::uint8_t v) noexcept{Hierarchy_Options().Local_Lights=v;}
std::uint8_t Get_Hierarchy_Local_Lights() noexcept{return Hierarchy_Options().Local_Lights;}
const Renderable_Type* Light_Renderable_Type() noexcept{static const Renderable_Type type{0,Base_Renderable_Type()};return &type;}
void* Hierarchy_Model::operator new(std::size_t n){return foundation::Allocate(n);}
void Hierarchy_Model::operator delete(void* p) noexcept{foundation::Deallocate(p);}
Hierarchy_Model::Hierarchy_Model(){tick_attachments::Register(this);Flags[0]|=0x80;}
Hierarchy_Model::Hierarchy_Model(const Hierarchy_Model& from):Hierarchy_Model(){
 try{
  Model_Name=from.Model_Name;Bounds=from.Bounds;Marked_Bounds=from.Marked_Bounds;std::memcpy(Color,from.Color,sizeof Color);std::memcpy(Explicit_Min,from.Explicit_Min,sizeof Explicit_Min);std::memcpy(Explicit_Max,from.Explicit_Max,sizeof Explicit_Max);
  std::memcpy(Flags,from.Flags,sizeof Flags);Flags[0]|=0x30;State=from.State;Enabled=from.Enabled;Index=from.Index;
  std::memcpy(Transform,from.Transform,sizeof Transform);std::memcpy(Relative,from.Relative,sizeof Relative);World_Bounds=from.World_Bounds;
  Last_LOD=from.Last_LOD;
  std::unique_ptr<animation::Skeleton> skeleton(from.Skeleton?new animation::Skeleton(*from.Skeleton):nullptr);Skeleton=skeleton.release();
  for(auto* p=from.Children.First;p!=from.Children.Last;++p){std::unique_ptr<Renderable> child(static_cast<Renderable*>(p->Object->Clone()));if(!child)throw std::bad_alloc();Add_Child(child.get(),p->Bone);child.release();}
  if(Skeleton)Update_Parent();Update_Visibility();
 }catch(...){Release_Owned();throw;}
}
void Hierarchy_Model::Release_Owned(){
 // Clear each owner only after release succeeds so Destroy can be retried.
 Passes.Clear();Release_Field(ClipB);Release_Field(ClipA);
 for(auto* p=Children.First;p!=Children.Last;++p)if(p->Object){auto* child=p->Object;auto* parent=child->Parent;child->Set_Attachment_Parent(nullptr);try{child->Release();}catch(...){if(!child->RefCount)child->AddRef();child->Set_Attachment_Parent(parent);throw;}p->Object=nullptr;}
 collision_children::Changed(this);
 if(Children.First)game_stl::Free_Storage(&Children);Children={};delete Skeleton;Skeleton=nullptr;
}
Hierarchy_Model::~Hierarchy_Model(){Release_Owned();}
void Hierarchy_Model::Destroy(){try{Release_Owned();}catch(...){if(!RefCount)RefCount=1;throw;}delete this;}
const Renderable_Type* Hierarchy_Model::Runtime_Type() const noexcept{return Hierarchy_Type<Renderable_Type>();}
void* Hierarchy_Model::Clone(){return new Hierarchy_Model(*this);}
const char* Hierarchy_Model::Name() const noexcept{return Model_Name.c_str();}
void Hierarchy_Model::Queue(void* c){Queue_Hierarchy(this,c);}
float Hierarchy_Model::Local_Bounds(float* out){std::memcpy(out,&Bounds,sizeof Bounds);return Bounds.Extent[2];}
std::uintptr_t Hierarchy_Model::Set_Transform(const float* matrix){
 const auto result=Renderable::Set_Transform(matrix);Flags[0]|=0x20;
 if(auto* tick=tick_transforms::writer)tick_attachments::Publish(*this,*tick);
 return result;
}
void Hierarchy_Model::Attach_Scene(void* scene){for(auto* p=Children.First;p!=Children.Last;++p)p->Object->Attach_Scene(scene);}
void Hierarchy_Model::Detach_Scene(void* scene){for(auto* p=Children.First;p!=Children.Last;++p)p->Object->Detach_Scene(scene);}
void Hierarchy_Model::Update_Parent(){Update_Hierarchy_Pose(this);}
std::uint32_t Hierarchy_Model::Intersect(void* q){return Intersect_Hierarchy(this,q);}
void Hierarchy_Model::Set_Render_Flag(std::uint8_t f){Renderable::Set_Render_Flag(f);for(auto* p=Children.First;p!=Children.Last;++p)p->Object->Set_Render_Flag(f);}
void Hierarchy_Model::Add_Child(Renderable* child,std::int32_t bone){
 if(!child||bone<0||(Skeleton&&bone>=Skeleton->Count))throw std::invalid_argument("Invalid hierarchy attachment");
 if(child==this||child->Parent)throw std::invalid_argument("Attached hierarchy child");
 for(auto* ancestor=Parent;ancestor;ancestor=ancestor->Parent)if(ancestor==child)throw std::invalid_argument("Hierarchy cycle");
 const auto count=Children.First?Children.Last-Children.First:0,capacity=Children.First?Children.End-Children.First:0;
 if(count==capacity){const auto n=std::max<std::size_t>(4,static_cast<std::size_t>(count)+static_cast<std::size_t>(count)/2+1);auto* next=static_cast<Hierarchy_Attachment*>(game_stl::Allocate_Bytes(n*sizeof(Hierarchy_Attachment)));if(count)std::memcpy(next,Children.First,count*sizeof(Hierarchy_Attachment));if(Children.First)game_stl::Free_Storage(&Children);Children={next,next+count,next+n};}
 child->AddRef();*Children.Last++={bone,0,child};child->Set_Attachment_Parent(this);Flags[0]|=0x30;collision_children::Changed(this);
}
bool Hierarchy_Model::Remove_Child(Renderable* child){
 if(!child)return false;auto* p=Children.First;for(;p!=Children.Last&&p->Object!=child;++p){}if(p==Children.Last)return false;
 if(auto* scene=Find_Renderable_Scene(this))child->Detach_Scene(scene);child->Set_Attachment_Parent(nullptr);
 try{child->Release();}catch(...){if(!child->RefCount)child->AddRef();child->Set_Attachment_Parent(this);throw;}
 const auto rest=Children.Last-p-1;if(rest)std::memmove(p,p+1,rest*sizeof *p);--Children.Last;*Children.Last={};collision_children::Changed(this);Flags[0]|=0x30;if(Skeleton)Refresh_Bounds();return true;
}
void Hierarchy_Model::Update_Visibility(std::uint8_t force){Update_Hierarchy_Visibility(this,force);}
std::uint32_t Update_Hierarchy_Visibility(void* self,std::uint8_t force){
 auto& m=*static_cast<Hierarchy_Model*>(self);const auto& settings=Hierarchy_Options();float lod=settings.Mesh_Detail;
 if(m.LOD_Enabled&&settings.LOD_Enabled){const float cap=(lod+1.f)*.5f,scaled=m.LOD_Scale*m.Screen_Coverage*Detail_Bias();lod=scaled<cap?scaled:cap;}
 if(!(m.Last_LOD-lod>=.1f)&&!(lod-m.Last_LOD>=.1f)&&m.Last_Variant==m.Index)return static_cast<std::uint32_t>(m.Index);
 int maximum=0;for(auto* p=m.Children.First;p!=m.Children.Last;++p)if(Is(p->Object,Mesh_Renderable_Type()))maximum=std::max(maximum,static_cast<Renderable_Mesh*>(p->Object)->LOD);
 int selected=_mm_cvtt_ss2si(_mm_set_ss(static_cast<float>(static_cast<std::uint32_t>(maximum)+1)*lod));selected=std::clamp(selected,0,maximum);
 if (selected>0 && Detail_Bias()>1 && m.LOD_Enabled && settings.LOD_Enabled) {
  static thread_local bool seen=false;
  if (!seen && float(maximum+1)*(m.LOD_Scale*m.Screen_Coverage)<selected) {
   std::fprintf(stderr,"Unit detail: promoted to %d of %d coverage=%.4f bias=%.2f\n",selected,maximum,m.Screen_Coverage,Detail_Bias());
   seen=true;
  }
 }
 for(auto* p=m.Children.First;p!=m.Children.Last;++p){auto* c=p->Object;if(Is(c,Mesh_Renderable_Type())){const auto n=static_cast<Renderable_Mesh*>(c)->LOD;c->Flags[0]=static_cast<std::uint8_t>((c->Flags[0]&0xfb)|((n==-1||n==selected)?0:4));}
  bool hidden=(c->Index!=-1&&c->Index!=m.Index)||((c->Flags[1]&0x20)&&m.Index<m.Last_Variant&&(c->Flags[0]&8));if(force&&(c->Flags[1]&0x20))hidden=true;c->Flags[0]=static_cast<std::uint8_t>((c->Flags[0]&0xf7)|(hidden?8:0));}
 m.Last_Variant=m.Index;m.Last_LOD=lod;return static_cast<std::uint32_t>(m.Index);
}
void Hierarchy_Model::Refresh_Bounds(){Refresh_Hierarchy_Bounds(this);}
std::uintptr_t Refresh_Hierarchy_Bounds(void* self){
 auto& m=*static_cast<Hierarchy_Model*>(self);m.Get_Transform();if(!m.Skeleton)throw std::invalid_argument("Missing hierarchy skeleton");animation::Update_Skeleton_Bind_Pose(m.Skeleton);
 float low[3]={1e18f,1e18f,1e18f},high[3]={-1e18f,-1e18f,-1e18f},marked_low[3]={1e18f,1e18f,1e18f},marked_high[3]={-1e18f,-1e18f,-1e18f};bool marked=false;
 if(m.Flags[1]&4)for(int a=0;a<3;++a){low[a]=m.Explicit_Min[a];high[a]=m.Explicit_Max[a];}
 for(auto* p=m.Children.First;p!=m.Children.Last;++p){auto* c=p->Object;if(Is(c,Light_Renderable_Type()))continue;Renderable_Bounds local;c->Local_Bounds(reinterpret_cast<float*>(&local));const auto& matrix=m.Skeleton->Matrices[0].First[p->Bone];
  for(int a=0;a<3;++a){const auto* row=matrix.Row[a];const float center=(local.Center[1]*row[1]+local.Center[2]*row[2])+(local.Center[0]*row[0]+row[3]);const float extent=std::fabs(local.Extent[2]*row[2])+(std::fabs(local.Extent[0]*row[0])+std::fabs(local.Extent[1]*row[1]));const float l=center-extent,h=extent+center;low[a]=Min(l,low[a]);high[a]=Max(h,high[a]);if(static_cast<std::int8_t>(c->Flags[0])<0){marked=true;marked_low[a]=Min(l,marked_low[a]);marked_high[a]=Max(h,marked_high[a]);}}
 }
 for(int a=0;a<3;++a){m.Bounds.Center[a]=(low[a]+high[a])*.5f;m.Bounds.Extent[a]=std::fabs(high[a]-low[a])*.5f;}
 if(marked)for(int a=0;a<3;++a){m.Marked_Bounds.Center[a]=(marked_low[a]+marked_high[a])*.5f;m.Marked_Bounds.Extent[a]=std::fabs(marked_high[a]-marked_low[a])*.5f;}else m.Marked_Bounds={{0,0,0},{1,1,1}};
 m.Flags[0]|=0x20;auto result=reinterpret_cast<std::uintptr_t>(m.Parent);
 if(m.Parent&&(m.Parent->Flags[0]&0x40)){m.Cull_Bounds();struct Node{void* Owner;void* Prev;Node* Next;};for(auto* n=static_cast<Node*>(m.Cull_Link);n;n=n->Next)result=reinterpret_cast<std::uintptr_t(*)(void*,void*,const Renderable_Bounds*)>((*static_cast<void***>(n->Owner))[4])(n->Owner,n,&m.World_Bounds);}return result;
}
namespace {
enum class Child_Mode { Serial, Indexed, Verify };
Child_Mode Query_Mode() {
    static const auto mode = [] {
        if (!engine::development::Background()) return Child_Mode::Indexed;
        const auto value = engine::development::Environment("EAW_FORK_COLLISION_CHILDREN");
        return value == "0" ? Child_Mode::Serial :
               value == "verify" ? Child_Mode::Verify : Child_Mode::Indexed;
    }();
    return mode;
}

std::uint32_t Walk_Children(Hierarchy_Model& model, Mesh_Query& q, unsigned start) {
    std::uint32_t hit = 0;
    auto& list = model.Children;
    if (list.First == list.Last || list.Last - list.First <= start) return 0;
    for (auto* p = list.First + start; p != list.Last; ++p) hit |= p->Object->Intersect(&q);
    return hit;
}

struct Checks {
    std::uint64_t queries = 0, empty = 0, rejected = 0, calls = 0;
    void Miss(Renderable* child, Mesh_Query& query) {
        // Run the omitted dispatch in situ, exactly once. Never replay
        // callbacks, or run a second walk on an already updated pose.
        Mesh_Query before;
        Query_Hit result;
        std::memcpy(&before, &query, sizeof before);
        if (query.Hit) std::memcpy(&result, query.Hit, sizeof result);
        auto** table = *reinterpret_cast<void***>(child);
        const auto value = child->Intersect(&query);
        const bool query_changed = std::memcmp(&before, &query, sizeof before) != 0;
        const bool hit_changed = before.Hit && std::memcmp(&result, before.Hit, sizeof result) != 0;
        if (value || query_changed || hit_changed) {
            std::fprintf(stderr, "Fork collision children mismatch=1 value=%08x query=%d hit=%d noop=%d mesh=%d flags=%02x\n",
                value, query_changed, hit_changed, table[16] == Base_Renderable_Table()[16],
                table == collision_children::mesh_table.load(), child->Flags[0]);
            std::abort();
        }
    }
};

std::uint32_t Query_Children(Hierarchy_Model& model, Mesh_Query& q) {
    using namespace collision_children;
    auto& list = model.Children;
    if (list.First == list.Last) return 0;
    const auto size = list.Last - list.First;
    const auto mode = Query_Mode();
    if (mode == Child_Mode::Serial || q.Flag || size < 4 || size > Limit)
        return Walk_Children(model, q, 0);

    const unsigned count = static_cast<unsigned>(size);
    const auto* noop = Base_Renderable_Table()[16];
    const auto* parent = Base_Renderable_Table()[15];
    const auto* native_mesh = mesh_table.load(std::memory_order_relaxed);
    static thread_local Index cache;
    static thread_local Checks checks;
    const bool verify = mode == Child_Mode::Verify;
    const auto& index = cache.Get(&model, list.First, count, [&](unsigned i) {
        return (*reinterpret_cast<void***>(list.First[i].Object))[16] != noop;
    });
    const auto ray = q.Ray;
    const Segment_Box_Test segment(reinterpret_cast<const float*>(&ray));
    std::uint32_t hit = 0;
    unsigned checked = 0;
    for (unsigned offset = 0; offset < count; offset += 64) {
        auto bits = index.words[offset / 64];
        while (bits) {
            const unsigned i = offset + std::countr_zero(bits);
            bits &= bits - 1;
            if (verify) {
                for (; checked < i; ++checked) {
                    ++checks.empty;
                    checks.Miss(list.First[checked].Object, q);
                }
                checked = i + 1;
            }
            auto* child = list.First[i].Object;
            // A clean root (or one under the base scene's empty parent
            // chain) makes all three parent walks no-ops. Never bypass
            // lazy pose or world bounds publication for dirty meshes.
            if (*reinterpret_cast<void***>(child) == native_mesh && child->Parent == &model &&
                !(model.Flags[0] & 0x20) && (!model.Parent || (!model.Parent->Parent &&
                (*reinterpret_cast<void***>(model.Parent))[15] == parent))) {
                const auto flags = child->Flags[0];
                if ((flags & 2) || !(flags & 0x80) || !(child->Enabled & q.Mask) ||
                    (!(flags & 0x10) && !segment.Intersects(child->World_Bounds.Center))) {
                    if (verify) { ++checks.rejected; checks.Miss(child, q); }
                    continue;
                }
                hit |= Intersect_Renderable_Mesh(child, &q);
            } else {
                hit |= child->Intersect(&q);
                // An arbitrary callback may change the ray, the list or
                // the cache slot via a nested query. Resume in order.
                if (!index.Current(&model, list.First, count) || list.Last != list.First + count ||
                    q.Flag || std::memcmp(&ray, &q.Ray, sizeof ray))
                    return hit | Walk_Children(model, q, i + 1);
            }
            if (verify) ++checks.calls;
        }
    }
    if (verify) {
        for (; checked < count; ++checked) {
            ++checks.empty;
            checks.Miss(list.First[checked].Object, q);
        }
        if (!(++checks.queries % 65536))
            std::fprintf(stderr, "Fork collision children queries=%llu empty=%llu rejected=%llu calls=%llu mismatch=0\n",
                         checks.queries, checks.empty, checks.rejected, checks.calls);
    }
    return hit;
}
}
std::uint32_t Intersect_Hierarchy(void* self,void* input){
 auto& m=*static_cast<Hierarchy_Model*>(self);auto& q=*static_cast<Mesh_Query*>(input);if(static_cast<std::int8_t>(m.Flags[0])>=0&&!q.Flag)return 0;bool marked=false;
 if(q.Flag==1 || Query_Mode()==Child_Mode::Serial)for(auto* p=m.Children.First;p!=m.Children.Last;++p)if(static_cast<std::int8_t>(p->Object->Flags[0])<0){marked=true;break;}
 std::uint32_t hit=0;if(!marked&&q.Flag==1){auto* world=static_cast<float*>(m.Get_Transform());float inverse[12];Invert_Query_Transform(world,inverse);float start[3],end[3];for(int i=0;i<3;++i){const auto* row=inverse+i*4;start[i]=((row[1]*q.Ray.Start[1]+row[0]*q.Ray.Start[0])+row[2]*q.Ray.Start[2])+row[3];end[i]=i==0?((row[1]*q.Ray.End[1]+row[0]*q.Ray.End[0])+row[2]*q.Ray.End[2])+row[3]:((row[0]*q.Ray.End[0]+row[1]*q.Ray.End[1])+row[2]*q.Ray.End[2])+row[3];}Query_Segment ray;Set_Query_Segment(&ray,start,end);hit=Query_Ray_Box(reinterpret_cast<float*>(&ray),reinterpret_cast<float*>(&m.Bounds),q.Hit)?1:0;
  if(hit){if(q.Hit->Want_Normal){float point[3];std::memcpy(point,q.Hit->Point,12);for(int a=0;a<3;++a){const auto* row=world+a*4;q.Hit->Point[a]=(point[1]*row[1]+point[0]*row[0])+(point[2]*row[2]+row[3]);}}float normal[3];std::memcpy(normal,q.Hit->Normal,12);for(int a=0;a<3;++a){const auto* row=world+a*4;q.Hit->Normal[a]=(a==0?normal[1]*row[1]+normal[0]*row[0]:normal[0]*row[0]+normal[1]*row[1])+normal[2]*row[2];}q.Object=&m;}
 }else hit=Query_Children(m,q);return hit;
}
void* Construct_Hierarchy(void* p){return ::new(p)Hierarchy_Model;}
void* Copy_Hierarchy(void* p,const void* from){return ::new(p)Hierarchy_Model(*static_cast<const Hierarchy_Model*>(from));}
void* Destroy_Hierarchy(void* p){auto* m=static_cast<Hierarchy_Model*>(p);m->Release_Owned();m->~Hierarchy_Model();return *static_cast<void**>(p);}
void* Delete_Hierarchy(void* p,std::uint32_t f){Destroy_Hierarchy(p);if(f&1)foundation::Deallocate(p);return p;}
}

namespace {
using H=engine::graphics::Hierarchy_Model;
void* Clone_Hierarchy(void* p){return static_cast<H*>(p)->Clone();}
const char* Hierarchy_Name(void* p){return static_cast<H*>(p)->Name();}
void Hierarchy_Local_Bounds(void* p,float* out){static_cast<H*>(p)->Local_Bounds(out);}
void Hierarchy_Transform(void* p,const float* matrix){static_cast<H*>(p)->Set_Transform(matrix);}
std::uint64_t Hierarchy_Attach(void* p,void* scene){auto* m=static_cast<H*>(p);m->Attach_Scene(scene);return m->Children.First?m->Children.Last-m->Children.First:0;}
std::uint64_t Hierarchy_Detach(void* p,void* scene){auto* m=static_cast<H*>(p);m->Detach_Scene(scene);return m->Children.First?m->Children.Last-m->Children.First:0;}
std::uint64_t Hierarchy_Flag(void* p,std::uint8_t f){auto* m=static_cast<H*>(p);m->Set_Render_Flag(f);return m->Children.First?m->Children.Last-m->Children.First:0;}
void* Delete_Hierarchy_Member(void* p,std::uint32_t f){return engine::graphics::Delete_Hierarchy(static_cast<std::byte*>(p)-0x10,f);}
void* Delete_Hierarchy_Cull(void* p,std::uint32_t f){return engine::graphics::Delete_Hierarchy(static_cast<std::byte*>(p)-0x20,f);}
void* Hierarchy_Cull_Bounds(void* p){return static_cast<engine::graphics::Cull_Interface*>(p)->Cull_Bounds();}
void* Delete_Hierarchy_Passes(void* p,std::uint32_t f){static_cast<engine::graphics::Particle_Reference_List*>(p)->~Particle_Reference_List();if(f&1)foundation::Deallocate(p);return p;}
}
REIMPL_REPLACE(0x14012b080,engine::graphics::Construct_Hierarchy);
REIMPL_REPLACE(0x14012b330,engine::graphics::Copy_Hierarchy);
REIMPL_REPLACE(0x14012b760,engine::graphics::Destroy_Hierarchy);
REIMPL_REPLACE(0x14012bdf0,Clone_Hierarchy);
REIMPL_REPLACE(0x14012be30,Hierarchy_Name);
REIMPL_REPLACE(0x14012be50,engine::graphics::Queue_Hierarchy);
REIMPL_REPLACE(0x14012c660,Hierarchy_Local_Bounds);
REIMPL_REPLACE(0x14012c6a0,Hierarchy_Transform);
REIMPL_REPLACE(0x14012c6c0,Hierarchy_Attach);
REIMPL_REPLACE(0x14012c740,Hierarchy_Detach);
REIMPL_REPLACE(0x14012c9c0,engine::graphics::Intersect_Hierarchy);
REIMPL_REPLACE(0x14012cf90,Hierarchy_Flag);
REIMPL_REPLACE(0x14012def0,engine::graphics::Refresh_Hierarchy_Bounds);
REIMPL_REPLACE(0x14012e620,engine::graphics::Update_Hierarchy_Visibility);
REIMPL_REPLACE(0x140147390,engine::graphics::Orient_Hierarchy_Bone);
REIMPL_REPLACE(0x14012e8d0,engine::graphics::Update_Hierarchy_Billboards);
REIMPL_REPLACE(0x14012eed0,engine::graphics::Delete_Hierarchy);
REIMPL_REPLACE(0x14012edf8,Delete_Hierarchy_Member);
REIMPL_REPLACE(0x14012ee04,Delete_Hierarchy_Cull);
REIMPL_REPLACE(0x14012ef30,Hierarchy_Cull_Bounds);
REIMPL_REPLACE(0x14012ee10,Delete_Hierarchy_Passes);
