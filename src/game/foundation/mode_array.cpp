#include "game/foundation/mode_array.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_je/leaf_api_je.hpp"
#include "core/hook.hpp"
#include <cstring>
#include <limits>
#include <new>
namespace foundation {
void* Initialize_Mode_Array(void* self,std::int32_t kind,std::int32_t stride) noexcept {
    auto& a=*static_cast<Mode_Array*>(self);a.Kind=kind;a.Data=nullptr;a.Stride=kind==1?8:stride;a.Count=0;a.Capacity=0;return self;
}
void Destroy_Mode_Array(void* self) noexcept {
    if(!self)return;auto& a=*static_cast<Mode_Array*>(self);Deallocate(a.Data);a.Data=nullptr;a.Count=0;a.Capacity=0;
}
void* Mode_Array_Element(void* self,std::uint32_t index) noexcept {
    auto& a=*static_cast<Mode_Array*>(self);
    return a.Kind?static_cast<void**>(a.Data)[index]:static_cast<unsigned char*>(a.Data)+static_cast<std::uint32_t>(index*a.Stride);
}
bool Mode_Array_Contains(void* self,const void* value) noexcept {
    auto& a=*static_cast<Mode_Array*>(self);
    for(std::uint32_t i=0;i<a.Count;++i){auto* item=Mode_Array_Element(self,i);if(a.Kind?item==value:std::memcmp(item,value,a.Stride)==0)return true;}
    return false;
}
std::uint32_t Append_Mode_Array(void* self,std::uintptr_t value) noexcept {
    auto& a=*static_cast<Mode_Array*>(self);
    if(!a.Stride || (a.Kind && a.Stride!=sizeof(void*)))return 0x80004005u;
    if(!a.Kind && !value)return 0x80070057u;
    if(a.Count==UINT32_MAX || a.Count+1>UINT32_MAX/a.Stride)return 0x8007000eu;
    try {
        if(!a.Data || a.Count+1>a.Capacity){
            const auto limit=UINT32_MAX/a.Stride;
            auto capacity=a.Capacity?(a.Capacity>limit/2?limit:a.Capacity*2):(limit<16?limit:16u);
            if(capacity<a.Count+1)capacity=a.Count+1;
            auto* data=static_cast<unsigned char*>(Allocate(static_cast<std::size_t>(capacity)*a.Stride));
            const auto used=static_cast<std::size_t>(a.Count)*a.Stride;
            if(a.Data)std::memmove(data,a.Data,used);
            // Value append can refer to an element in the same array during growth.
            const auto begin=reinterpret_cast<std::uintptr_t>(a.Data);
            if(!a.Kind && a.Data && value>=begin && value-begin<=used && a.Stride<=used-(value-begin))value=reinterpret_cast<std::uintptr_t>(data)+(value-begin);
            Deallocate(a.Data);a.Data=data;a.Capacity=capacity;
        }
        if(a.Kind)static_cast<std::uintptr_t*>(a.Data)[a.Count]=value;
        else std::memmove(static_cast<unsigned char*>(a.Data)+static_cast<std::size_t>(a.Count)*a.Stride,reinterpret_cast<const void*>(value),a.Stride);
        ++a.Count;return 0;
    }catch(const std::bad_alloc&){return 0x8007000eu;}
}
REIMPL_REPLACE(0x1401a8290,foundation::Initialize_Mode_Array);
REIMPL_REPLACE(0x1401a82c0,foundation::Destroy_Mode_Array);
REIMPL_REPLACE(0x1401a83f0,foundation::Mode_Array_Element);
REIMPL_REPLACE(0x1401a8420,foundation::Mode_Array_Contains);
}
namespace leaf {
std::uint32_t Append_Raw_Array_Element_BY(void* self,std::uintptr_t value){return foundation::Append_Mode_Array(self,value);}
void* Get_Element_Address_By_Mode_Entry(void* self,std::uint32_t index){return foundation::Mode_Array_Element(self,index);}
REIMPL_REPLACE(0x1401a82e0,leaf::Append_Raw_Array_Element_BY);
}
