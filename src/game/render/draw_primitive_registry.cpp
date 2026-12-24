#include "draw_primitive_registry.hpp"
#include "ref_count.hpp"
#include "particle_constants.hpp"
#include "scene_object_lists.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/foundation/memory.hpp"
namespace engine::graphics {
namespace {
std::uint32_t Retain(void* p){return static_cast<RefCountClass*>(p)->RefCountClass::AddRef();}
std::uint32_t Release(void* p){return static_cast<RefCountClass*>(p)->RefCountClass::Release();}
void Dispose(void* p){if(p)reinterpret_cast<void*(*)(void*,std::uint32_t)>((*static_cast<void***>(p))[2])(p,1);}
std::uint32_t Vertex_Count(void* p){return static_cast<Draw_Primitive_3D*>(p)->Vertices;}
void Update(void*,float){}
void Fill(void*,void*,void*){}
const void* List_Identity(void*){return Particle_List_Type_Identity();}
#define ENTRY(f) reinterpret_cast<void*>(&f)
void* primitive_table[]={ENTRY(Retain),ENTRY(Release),ENTRY(Delete_Draw_Primitive_3D),ENTRY(Dispose),ENTRY(Vertex_Count),ENTRY(Update),ENTRY(Fill)};
void* membership_table[]={ENTRY(Delete_Draw_Primitive_Membership)};
void* list_table[]={ENTRY(List_Identity)};
#undef ENTRY
struct Registry {
    net::MembershipListLayout List{};
    Registry(){List.VTable=list_table;List.Sentinel.RingPrev=List.Sentinel.RingNext=&List.Sentinel;List.Growth=1;List.Cache=-999;}
    ~Registry(){leaf::Release_Draw_Primitives_NM();}
};
}
net::MembershipListLayout& Draw_Primitive_Registry(){static Registry registry;return registry.List;}
std::uint32_t& Draw_Primitive_Vertex_Total() noexcept{static std::uint32_t total=0;return total;}
void* Construct_Draw_Primitive_3D(void* self,std::uint32_t vertices){
    auto& p=*static_cast<Draw_Primitive_3D*>(self);
    p.Chain=nullptr;p.References=0;p.Table=primitive_table;p.MembershipTable=membership_table;p.Vertices=vertices;p.Removed=0;
    if(leaf::Prepend_Intrusive_Membership_BS(&Draw_Primitive_Registry(),&p.MembershipTable,1))Retain(self);
    return self;
}
void Destroy_Draw_Primitive_3D(void* self){
    auto& p=*static_cast<Draw_Primitive_3D*>(self);p.Table=primitive_table;p.MembershipTable=membership_table;
    reinterpret_cast<MultiLinkedListMember*>(&p.MembershipTable)->Unlink_All();
    static_cast<RefCountClass*>(self)->RefCountClass::~RefCountClass();
}
void* Delete_Draw_Primitive_3D(void* self,std::uint32_t flags){
    Destroy_Draw_Primitive_3D(self);if(flags&1)foundation::Deallocate_Sized(self,0x28);return self;
}
void* Delete_Draw_Primitive_Membership(void* self,std::uint32_t flags){return Delete_Draw_Primitive_3D(static_cast<unsigned char*>(self)-0x10,flags);}
void Destroy_Draw_Primitive_Registry(){
    auto& list=Draw_Primitive_Registry();list.VTable=list_table;
    leaf::Release_Draw_Primitives_NM();Install_Generic_Object_List_Table(&list);
}
}
