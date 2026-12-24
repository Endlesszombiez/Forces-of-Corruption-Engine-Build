#pragma once
#include "registry.hpp"
#include "game/statics/msvc_stl.hpp"
namespace engine::signals {
using Pointer_Vector=game_stl::Vector<void*>;
struct Deferred_Node {Deferred_Node* Next;Deferred_Node* Previous;std::int32_t Signal;std::uint32_t Unwritten14;Pointer_Vector Listeners;};
struct Deferred_Bucket {Deferred_Node* First;Deferred_Node* Last;};
struct Deferred_Map {
    std::uint32_t Policy;float MaximumLoad;Deferred_Node* Head;std::uint64_t Count;
    Deferred_Bucket* Buckets;Deferred_Bucket* BucketsEnd;Deferred_Bucket* BucketsCapacity;
    std::uint64_t Mask,BucketCount;
};
using Deferred_Vector=game_stl::Vector<Deferred_Map>;
struct Dispatcher_Layout {void* VTable;foundation::IdentityMap Generators;Pointer_Vector Sources;Deferred_Vector Deferred;};
static_assert(sizeof(Deferred_Node)==0x30 && offsetof(Deferred_Node,Listeners)==0x18);
static_assert(sizeof(Deferred_Map)==0x40 && offsetof(Deferred_Map,Head)==8);
static_assert(sizeof(Dispatcher_Layout)==0x78 && offsetof(Dispatcher_Layout,Sources)==0x48 && offsetof(Dispatcher_Layout,Deferred)==0x60);
void Initialize_Deferred_Map(void* map);
void Destroy_Deferred_Map(void* map) noexcept;
void Destroy_Deferred_Range(void* first,void* last) noexcept;
void Destroy_Deferred_Range_Entry(void* unused,void* first,void* last) noexcept;
void Destroy_Deferred_Vector(void* vector) noexcept;
void Free_Deferred_Chain(void* unused,void* chain) noexcept;
void* Construct_Deferred_Range(void* unused,void* first,std::uint64_t count);
void Copy_Deferred_Range(void* unused,const void* first,const void* last,void* destination);
void Resize_Deferred_Vector(void* vector,std::uint64_t count);
void* Insert_Deferred_Copy(void* map,void* output,const void* value);
void* Insert_Deferred_Move(void* map,void* output,void* value);
// The callback retains acquisition placement and may throw. On failure the
// deferred records remain owned for retry;already attached listeners stay live.
using Restore_Listener=void(*)(void* generator,std::int32_t signal,void* listener);
void Restore_Deferred_Listeners(void* dispatcher,Restore_Listener restore);
void* Construct_Dispatcher(void* dispatcher);
void Destroy_Dispatcher(void* dispatcher) noexcept;
void* Delete_Dispatcher(void* dispatcher,std::uint32_t flags) noexcept;
// Containers own their allocations;source and listener pointers are borrowed.
// Pointer fixup destinations must remain stable while fixups are pending.
}
