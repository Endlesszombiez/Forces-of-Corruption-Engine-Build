#pragma once
#include "game/io/dynamic_vector.hpp"
#include "game/foundation/memory.hpp"
#include <windows.h>
#include <cstdint>
#include <limits>
#include <new>
#include <stdexcept>
#include <type_traits>
#include <utility>

namespace foundation {
// Native DynamicVectorClass arrays. Nontrivial elements use the recovered
// eight-byte count cookie and construct every capacity slot. Process-heap
// arrays contain the same constructed elements without a cookie. This owns
// engine/CRT storage only; it does not adopt original-executable CRT blocks.
template<class T> void Clear_Dynamic_Array(DynamicVectorClass<T>& v) noexcept {
    if(v.Vector){
        if constexpr(!std::is_trivially_destructible_v<T>){
            const auto count=v.IsAllocated?static_cast<std::uint64_t>(v.VectorMax):reinterpret_cast<const std::uint64_t*>(v.Vector)[-1];
            for(auto i=count;i>0;--i)v.Vector[i-1].~T();
        }
        if(v.IsAllocated)HeapFree(GetProcessHeap(),0,v.Vector);
        else if constexpr(std::is_trivially_destructible_v<T>)Deallocate(v.Vector);
        else Deallocate(reinterpret_cast<std::uint64_t*>(v.Vector)-1);
    }
    v.Vector=nullptr;v.ActiveCount=0;v.VectorMax=0;v.IsAllocated=0;
}
template<class T> void Swap_Dynamic_Storage(DynamicVectorClass<T>& a,DynamicVectorClass<T>& b) noexcept {
    // Keep each vector's dispatch field, swapping storage ownership only.
    std::swap(a.Vector,b.Vector);std::swap(a.ActiveCount,b.ActiveCount);
    const int capacity=a.VectorMax,heap=a.IsAllocated;
    a.VectorMax=b.VectorMax;a.IsAllocated=b.IsAllocated;b.VectorMax=capacity;b.IsAllocated=heap;
}
template<class T> class DynamicArrayStage {
public:
    static_assert(std::is_nothrow_default_constructible_v<T>);
    static_assert(alignof(T)<=alignof(std::uint64_t));
    DynamicVectorClass<T> Storage{};
    DynamicArrayStage()=default;
    DynamicArrayStage(const DynamicArrayStage&)=delete;
    DynamicArrayStage& operator=(const DynamicArrayStage&)=delete;
    ~DynamicArrayStage(){Clear_Dynamic_Array(Storage);}
    // Failure cannot change the caller's array. Raw pointer elements are
    // borrowed until Commit; their pointed-to objects are never released here.
    void Prepare(const DynamicVectorClass<T>& source,std::uint32_t capacity){
        if(Storage.Vector)throw std::logic_error("Dynamic array stage already prepared");
        if(source.ActiveCount<0 || source.ActiveCount>source.VectorMax ||
           (source.ActiveCount && !source.Vector))throw std::logic_error("Invalid dynamic array");
        if(capacity>static_cast<unsigned>((std::numeric_limits<int>::max)()>>1) ||
           capacity<static_cast<unsigned>(source.ActiveCount))throw std::length_error("Dynamic array capacity");
        if(!capacity)return;
        if constexpr(std::is_trivially_destructible_v<T>){
            Storage.Vector=static_cast<T*>(Allocate(std::size_t(capacity)*sizeof(T)));
        }else{
            auto* block=static_cast<std::uint64_t*>(Allocate(std::size_t(capacity)*sizeof(T)+8));
            *block=capacity;Storage.Vector=reinterpret_cast<T*>(block+1);
        }
        Storage.VectorMax=static_cast<int>(capacity);
        for(unsigned i=0;i<capacity;++i)new(Storage.Vector+i)T();
        for(int i=0;i<source.ActiveCount;++i)Storage.Vector[i]=source.Vector[i];
        Storage.ActiveCount=source.ActiveCount;
    }
    void Commit(DynamicVectorClass<T>& destination)noexcept{Swap_Dynamic_Storage(Storage,destination);}
};
}
