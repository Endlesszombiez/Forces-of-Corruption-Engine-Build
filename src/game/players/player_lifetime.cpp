#include "game/leaf/leaf_tg/leaf_api_tg.hpp"
#include "game/leaf/leaf_tq/leaf_api_tq.hpp"
#include "player_lifetime.hpp"
#include "game/foundation/memory.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/foundation/modifier_reduction.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/render/ref_count.hpp"
#include "core/hook.hpp"
namespace engine::players {
namespace {
using Delete=void*(*)(void*,std::uint32_t);
struct Reference_Table {std::uint32_t(*Add)(void*);std::uint32_t(*Release)(void*);Delete DeleteObject;void(*Destroy)(void*);};
std::uint32_t Add(void* p){return static_cast<RefCountClass*>(p)->RefCountClass::AddRef();}
std::uint32_t Release(void* p){return static_cast<RefCountClass*>(p)->RefCountClass::Release();}
void Destroy(void* p){if(p)Delete_Player_Reference(p,1);}
const Reference_Table references{Add,Release,Delete_Player_Reference,Destroy};
Delete primary[]={Delete_Player};
template<std::uintptr_t I>void* Delete_Vector(void* p,std::uint32_t flags){Destroy_Player_Vector(p,I);if(flags&1){if constexpr(I==0x1408159c8)foundation::retire_reference_fixup_destinations(reinterpret_cast<std::uintptr_t>(p),0x18);foundation::Deallocate_Sized(p,0x18);}return p;}
template<std::uintptr_t I>const Delete* Vector_Table(){static const Delete table[]={Delete_Vector<I>};return table;}
struct TreeNode {TreeNode* Next;TreeNode* Previous;std::uint64_t Key;engine::modifiers::Reduction<float> Values;};
struct TreeMap {std::uint32_t Traits;float Load;TreeNode* Head;std::uint64_t Size;game_stl::Vector<void*> Buckets;std::uint64_t Mask,Count;};
static_assert(sizeof(TreeNode)==0x38 && offsetof(TreeNode,Values)==0x18 && sizeof(TreeMap)==0x40);
struct NameRecord {std::uint64_t Tag;game_stl::String Name;std::uint64_t Value;};
static_assert(sizeof(NameRecord)==0x30);
}
void Install_Player_Tables(void* p) noexcept{*static_cast<Delete**>(p)=primary;*reinterpret_cast<const Reference_Table**>(static_cast<char*>(p)+0x18)=&references;}
void* Player_Vector_Table(std::uintptr_t identity) noexcept{
 const Delete* table=identity==0x1408159c8?Vector_Table<0x1408159c8>():identity==0x1407ff900?Vector_Table<0x1407ff900>():identity==0x14085adf0?Vector_Table<0x14085adf0>():identity==0x14085ae00?Vector_Table<0x14085ae00>():Vector_Table<0x1408159d8>();
 return const_cast<Delete*>(table);
}
void Install_Player_Vector(void* p,std::uintptr_t identity) noexcept{*static_cast<void**>(p)=Player_Vector_Table(identity);}
void Destroy_Player_Vector(void* p,std::uintptr_t identity){
 Install_Player_Vector(p,identity);
 if(identity==0x1408159c8){
  auto* v=static_cast<DynamicVectorClass<void*>*>(p);
  if(v->Vector&&v->VectorMax>0)foundation::retire_reference_fixup_destinations(reinterpret_cast<std::uintptr_t>(v->Vector),static_cast<std::size_t>(v->VectorMax)*sizeof(void*));
 }
 // Keep the allocation bit and the recovered null-storage no-op behavior.
 foundation::free_dynamic_vector_storage(p);
}
void Destroy_Borrowed_Player_Vector(void* p){Destroy_Player_Vector(p,0x1408159c8);}
void* Delete_Borrowed_Player_Vector(void* p,std::uint32_t flags){return Delete_Vector<0x1408159c8>(p,flags);}
REIMPL_REPLACE(0x1400cca00,Destroy_Borrowed_Player_Vector);
REIMPL_REPLACE(0x1400c7640,Delete_Borrowed_Player_Vector);
void Clear_Player_Map(void* p){auto* map=static_cast<TreeMap*>(p);auto* head=map->Head;
 for(auto* n=head->Next;n!=head;){auto* next=n->Next;engine::modifiers::Destroy_Modifier_Tree(&n->Values);foundation::Deallocate_Sized(n,0x38);n=next;}
 head->Next=head->Previous=head;map->Size=0;for(auto** b=map->Buckets.First;b!=map->Buckets.Last;++b)*b=head;
}
void Destroy_Player_Map(void* p){auto* map=static_cast<TreeMap*>(p);Clear_Player_Map(p);game_stl::Free_Storage(&map->Buckets);foundation::Deallocate_Sized(map->Head,0x38);map->Head=nullptr;}
void Destroy_Player_Names(void* p){auto* v=static_cast<game_stl::Vector<NameRecord>*>(p);for(auto* n=v->First;n!=v->Last;++n)game_stl::Tidy(&n->Name);game_stl::Free_Storage(v);}
void* New_Player(){void* p=foundation::Allocate(0x490);try{return leaf::Construct_Player_TQ(p);}catch(...){foundation::Deallocate_Sized(p,0x490);throw;}}
void* New_Named_Player(const void* name){void* p=foundation::Allocate(0x490);try{return leaf::Construct_Player_TG(p,name);}catch(...){foundation::Deallocate_Sized(p,0x490);throw;}}
void* Delete_Player(void* p,std::uint32_t flags){leaf::Destroy_Player_UQ(p);if(flags&1)foundation::Deallocate_Sized(p,0x490);return p;}
void* Delete_Player_Reference(void* p,std::uint32_t flags){return Delete_Player(static_cast<char*>(p)-0x18,flags);}
}
