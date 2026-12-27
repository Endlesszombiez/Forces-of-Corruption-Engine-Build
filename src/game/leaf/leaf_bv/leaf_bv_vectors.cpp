#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "core/hook.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/foundation/trivial_vector_storage.hpp"
#include <windows.h>
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
namespace leaf {
namespace {
// Original specialization names unknown. Pointer arrays have trivial elements.
using PointerVectorBV=DynamicVectorClass<std::uint64_t>;
static_assert(offsetof(PointerVectorBV,Vector)==8 && offsetof(PointerVectorBV,ActiveCount)==0x10);
template<class T>void Resize_BV(DynamicVectorClass<T>* vector,std::uint32_t capacity,std::uint8_t activate,std::uint8_t preserve){
    foundation::resize_trivial_vector(vector,capacity,activate!=0,preserve!=0);
}
template<class T>void Add_BV(DynamicVectorClass<T>* vector,const T* value){
    foundation::append_trivial_vector(vector,*value);
}
}
bool Remove_First_Vector_Pointer_BV(void* object,const void* value){
    auto* vector=static_cast<PointerVectorBV*>(object);
    if(!vector->Vector||vector->ActiveCount<=0)return false;
    const auto match=*static_cast<const std::uint64_t*>(value);
    // Large mods can register hundreds of thousands of references. Let the
    // standard library vectorize the search while retaining first-match order.
    auto* end=vector->Vector+vector->ActiveCount;
    auto* found=std::find(vector->Vector,end,match);
    if(found==end)return false;
    const auto remaining=end-found-1;
    if(remaining)std::memmove(found,found+1,remaining*sizeof(*found));
    --vector->ActiveCount;
    return true;
}
REIMPL_REPLACE(0x1400474a0,Remove_First_Vector_Pointer_BV);
void Resize_Pointer_Vector_BV(void* vector,std::uint32_t capacity,std::uint8_t activate,std::uint8_t preserve){Resize_BV(static_cast<PointerVectorBV*>(vector),capacity,activate,preserve);}
REIMPL_REPLACE(0x140047aa0,Resize_Pointer_Vector_BV);
void Resize_Reference_Vector_BV(void* vector,std::uint32_t capacity,std::uint8_t activate,std::uint8_t preserve){Resize_BV(static_cast<PointerVectorBV*>(vector),capacity,activate,preserve);}
REIMPL_REPLACE(0x1401399c0,Resize_Reference_Vector_BV);
bool Add_Vector_Pointer_BV(void* vector,const void* value){Add_BV(static_cast<PointerVectorBV*>(vector),static_cast<const std::uint64_t*>(value));return true;}
REIMPL_REPLACE(0x140046fc0,Add_Vector_Pointer_BV);
bool Add_Vector_Dword_BV(void* vector,const void* value){Add_BV(static_cast<DynamicVectorClass<std::uint32_t>*>(vector),static_cast<const std::uint32_t*>(value));return true;}
REIMPL_REPLACE(0x14008c8d0,Add_Vector_Dword_BV);
}
