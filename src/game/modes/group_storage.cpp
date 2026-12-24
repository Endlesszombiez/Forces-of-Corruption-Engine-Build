#include "group_storage.hpp"
#include "mode_vectors.hpp"
#include "game/foundation/trivial_vector_storage.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_pq/leaf_api_pq.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "core/hook.hpp"
#include <windows.h>
#include <algorithm>
#include <cstring>
#include <limits>
namespace engine::modes {
namespace {
using Pointer_Vector=DynamicVectorClass<void*>;
struct Groups{void* Table;Pointer_Vector* Data;std::int32_t Count;std::uint32_t Capacity;};
static_assert(sizeof(Groups)==24);
int Capacity(const Groups& g){return static_cast<int>(g.Capacity&0x7fffffffu);}
void* Heap_Allocate(std::size_t bytes){auto* p=HeapAlloc(GetProcessHeap(),0,bytes);if(!p)throw std::bad_alloc();return p;}
struct Heap_Block{void* Pointer;~Heap_Block(){if(Pointer)HeapFree(GetProcessHeap(),0,Pointer);}};
template<class T>T& Field(void* p,unsigned offset){return *reinterpret_cast<T*>(static_cast<std::byte*>(p)+offset);}
}
bool Register_Group_Object(void* mode,void* object,Destroy_Group_Object destroy){
    if(!object)return false;
    if((Field<std::int8_t>(object,0x361)==-1&&Field<std::int8_t>(object,0x369)==-1)||Field<int>(object,0x58)<0)return false;
    auto& g=Field<Groups>(mode,0x1d8);const int owner=Field<int>(object,0x58);
    if(owner==(std::numeric_limits<int>::max)())throw std::length_error("Object group owner overflow");
    while(g.Count<=owner){
        // Preserve both recovered80-byte allocations while guarding temporary
        // resources and delaying count publication until the new slot is valid.
        Heap_Block temporary{Heap_Allocate(80)};auto** pointers=static_cast<void**>(temporary.Pointer);
        pointers[0]=pointers[1]=pointers[2]=nullptr;
        const int cap=Capacity(g);
        if(g.Count>=cap){const int growth=(std::max)(cap/10,10);if(cap>0x3fffffff-growth)throw std::length_error("Object group capacity overflow");leaf::Resize_Nested_Pointer_Vectors_PQ(&g,cap+growth,0,1);}
        Heap_Block fresh{Heap_Allocate(80)};std::memcpy(fresh.Pointer,temporary.Pointer,3*sizeof(void*));
        auto& slot=g.Data[g.Count];foundation::free_dynamic_vector_storage(&slot);
        slot.Vector=static_cast<void**>(fresh.Pointer);slot.VectorMax=10;slot.IsAllocated=-1;slot.ActiveCount=3;
        fresh.Pointer=nullptr;++g.Count;
    }
    void* type=Field<void*>(object,0x298);if(!type)return false;
    auto& group=g.Data[owner];const int index=Field<int>(type,0x1de4);
    if(index<0||index>=group.ActiveCount)return false;
    auto*& existing=group.Vector[index];if(!existing){existing=object;return true;}
    void* state=Field<void*>(existing,0x158);if(!state)return false;
    ++Field<std::uint32_t>(state,0x20);destroy(object,1);return true;
}
void Reset_Mode_Groups_For_Load(void* groups,std::int32_t count){
    if(count<0)throw std::length_error("Negative mode group count");
    leaf::Destroy_Nested_String_Vector_OZ(groups);auto& g=*static_cast<Groups*>(groups);
    if(Capacity(g)<count)leaf::Resize_Nested_Pointer_Vectors_PQ(groups,count,0,1);
    g.Count=count;for(int i=0;i<count;++i)foundation::free_dynamic_vector_storage(g.Data+i);
}
}
namespace leaf {
void* Assign_Pointer_Vector_BP(void* object,void* source){
    auto& dest=*static_cast<DynamicVectorClass<void*>*>(object);auto& from=*static_cast<DynamicVectorClass<void*>*>(source);
    if(&dest!=&from){foundation::free_dynamic_vector_storage(&dest);dest.VectorMax=from.VectorMax;dest.IsAllocated=from.IsAllocated;
        if(dest.VectorMax){foundation::resize_trivial_vector(&dest,static_cast<std::uint32_t>(dest.VectorMax),false,true);for(int i=0;i<from.ActiveCount;++i)dest.Vector[i]=from.Vector[i];dest.ActiveCount=from.ActiveCount;}}
    return object;
}
REIMPL_REPLACE(0x140046b30,Assign_Pointer_Vector_BP);
void Resize_Nested_Pointer_Vectors_PQ(void* self,std::int32_t count,std::uint8_t activate,std::uint8_t copy){
    using namespace engine::modes;auto& g=*static_cast<Groups*>(self);
    if(count<0||count>0x3fffffff)throw std::length_error("Invalid object group capacity");
    if(!count){Destroy_Nested_String_Vector_OZ(self);}
    else {
        auto* old=g.Data;Pointer_Vector* fresh;
        if(g.Capacity&0x80000000u){
            fresh=static_cast<Pointer_Vector*>(old?HeapReAlloc(GetProcessHeap(),0,old,static_cast<std::size_t>(count)*24):HeapAlloc(GetProcessHeap(),0,static_cast<std::size_t>(count)*24));
            if(!fresh)throw std::bad_alloc(); // Preserve previous storage on failure.
        }else{
            auto* cookie=static_cast<std::uint64_t*>(foundation::Allocate(8+static_cast<std::size_t>(count)*24));*cookie=count;fresh=reinterpret_cast<Pointer_Vector*>(cookie+1);
            for(int i=0;i<count;++i){Install_Vector_Table(fresh+i,Vector_Kind::Object_Pointers);fresh[i].Vector=nullptr;fresh[i].ActiveCount=0;fresh[i].VectorMax=0;fresh[i].IsAllocated=0;}
            try{if(old&&copy){const int limit=(std::min)(count,Capacity(g));for(int i=0;i<limit;++i)Assign_Pointer_Vector_BP(fresh+i,old+i);}}
            catch(...){Delete_Object_Pointers(fresh,3);throw;}
            // Actual inner-table dispatch for historical inputs is retained.
            if(old){auto* prior=reinterpret_cast<std::uint64_t*>(old)-1;if(*prior)(*reinterpret_cast<void*(***)(void*,std::uint32_t)>(old))[0](old,3);else foundation::Deallocate_Sized(prior,8);}
        }
        g.Data=fresh;g.Capacity=(g.Capacity&0x80000000u)|static_cast<unsigned>(count);g.Count=old?(std::min)(g.Count,count):0;
    }
    if(activate)g.Count=Capacity(g);
}
REIMPL_REPLACE(0x140362d20,Resize_Nested_Pointer_Vectors_PQ);
}
