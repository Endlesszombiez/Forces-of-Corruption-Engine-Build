#pragma once
#include "game/foundation/memory.hpp"
#include <cstdint>
#include <cstddef>
#include <limits>
#include <map>
#include <string>
#include <new>
namespace atlas {
// Preserve the recovered MSVC map/record layout at GUI owner+0xa0.
struct Record {
    std::string Texture,Name;
    std::uint32_t Width=0,Height=0;
    std::uint8_t Flag=0,Padding[7]{};
    std::uint32_t X=0,Y=0;
};
static_assert(sizeof(Record)==0x58&&offsetof(Record,Name)==0x20&&offsetof(Record,X)==0x50);
template<class T>struct Allocator {
    using value_type=T;using is_always_equal=std::true_type;
    Allocator()=default;template<class U>Allocator(const Allocator<U>&)noexcept{}
    T* allocate(std::size_t n){if(n>SIZE_MAX/sizeof(T))throw std::bad_array_new_length();return static_cast<T*>(foundation::Allocate(n*sizeof(T)));}
    void deallocate(T* p,std::size_t)noexcept{foundation::Deallocate(p);}
    template<class U>bool operator==(const Allocator<U>&)const noexcept{return true;}
};
using Index=std::map<std::uint32_t,Record,std::less<std::uint32_t>,Allocator<std::pair<const std::uint32_t,Record>>>;
static_assert(sizeof(Index)==0x10);
struct RecordRange {const Record *First,*Last,*End;};
bool Load(Index&,const std::string&);
bool Save(const Index&,const std::string&);
bool Update(Index&,const RecordRange&);
bool Find(const Index*,const char*,std::uint32_t* x,std::uint32_t* y,std::uint32_t* width,std::uint32_t* height);
void* Construct_Index(void*);
void Destroy_Index(void*)noexcept;
Index& Command_Bar();
void*& Command_Bar_Texture();
template<class T>T*& Command_Bar_Texture_As(){return reinterpret_cast<T*&>(Command_Bar_Texture());}
std::uint32_t Release_Command_Bar_Texture();
template<class T>T* Command_Bar_As(){return reinterpret_cast<T*>(&Command_Bar());}
}
