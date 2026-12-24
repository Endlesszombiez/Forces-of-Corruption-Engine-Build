#include "registry_resources.hpp"
#include "game/foundation/memory.hpp"
#include "game/render/scene_object_lists.hpp"
#include "game/render/particle_constants.hpp"
#include "game/net/packet_pool.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/leaf/leaf_to/leaf_api_to.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_zv/leaf_api_zv.hpp"
#include "game/statics/msvc_stl.hpp"
#include "core/hook.hpp"
#include <new>
#include <windows.h>
namespace gameobject {
namespace {
using Delete=void*(*)(void*,std::uint32_t);
struct List_Table {const void*(*Type)(void*) noexcept;Delete Delete_Object;};
const void* List_Type(void*) noexcept{return engine::graphics::Particle_List_Type_Identity();}
constinit const List_Table referenceTable{List_Type,leaf::Delete_GameObject_Reference_List_TO};
constinit const Delete registryTable[]={Delete_Registry};
struct Vector {const Delete* Table;void* Data;std::int32_t Count;std::uint32_t Capacity;};
static_assert(sizeof(Vector)==0x18);
template<Registry_Vector Kind> void* Delete_Vector(void* p,std::uint32_t flags){
    Destroy_Registry_Vector(p,Kind);if(flags&1)foundation::Deallocate_Sized(p,0x18);return p;
}
struct Deployment_Scratch {
    Vector Values{};
    Deployment_Scratch(){Install_Registry_Vector_Table(&Values,Registry_Vector::Pointers);}
    ~Deployment_Scratch(){Destroy_Registry_Vector(&Values,Registry_Vector::Pointers);}
};
Deployment_Scratch& Deployment_State(){static Deployment_Scratch value;return value;}
constinit const Delete vectorTables[][1]={{Delete_Vector<Registry_Vector::Pointers>},{Delete_Vector<Registry_Vector::References>},{Delete_Vector<Registry_Vector::Conflicts>},{Delete_Vector<Registry_Vector::Creation>}};
}
void* Deployment_Objects_Scratch(){return &Deployment_State().Values;}
void Clear_Deployment_Objects_Scratch(){Destroy_Registry_Vector(&Deployment_State().Values,Registry_Vector::Pointers);}
void Install_Registry_Table(void* p) noexcept{*static_cast<const Delete**>(p)=registryTable;}
void* Delete_Registry(void* p,std::uint32_t flags){leaf::Destroy_Object_Manager_ZV(p);if(flags&1)foundation::Deallocate_Sized(p,0x640);return p;}
REIMPL_REPLACE(0x14029b990,Delete_Registry);
void Install_Registry_Reference_List_Table(void* p) noexcept{*static_cast<const List_Table**>(p)=&referenceTable;}
void* Construct_Registry_Reference_List(void* p) noexcept{::new(p)engine::graphics::Generic_Object_List;Install_Registry_Reference_List_Table(p);return p;}
void* First_Registry_List_Object(void* p) noexcept{
    auto& list=*static_cast<net::MembershipListLayout*>(p);auto* node=list.Sentinel.RingNext;
    return node!=&list.Sentinel && node->Reserved18?static_cast<unsigned char*>(node->Reserved18)-0x18:nullptr;
}
void Install_Registry_Vector_Table(void* p,Registry_Vector kind) noexcept{static_cast<Vector*>(p)->Table=vectorTables[static_cast<unsigned>(kind)];}
void Destroy_Registry_Vector(void* p,Registry_Vector kind){
    Install_Registry_Vector_Table(p,kind);auto& v=*static_cast<Vector*>(p);
    if(kind==Registry_Vector::References){leaf::DynamicVectorRefClass_Clear_OY(p);return;}
    if(!v.Data)return;
    if(v.Capacity&0x80000000u)HeapFree(GetProcessHeap(),0,v.Data);
    else if(kind==Registry_Vector::Conflicts)leaf::Delete_Selection_Records_OU(v.Data,3);
    else foundation::Deallocate(v.Data);
    v.Data=nullptr;v.Count=0;v.Capacity&=0x80000000u;
}
}
