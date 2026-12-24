#pragma once
#include "game/statics/msvc_stl.hpp"
#include "game/foundation/modifier_reduction.hpp"
#include <cstddef>
#include <cstdint>
namespace engine::players::credits {
struct Ring_Node {Ring_Node *Next,*Previous;std::uint64_t Key;modifiers::Reduction<float> Values;};
struct Ring {float Load;std::uint8_t Padding4[4];Ring_Node* Head;std::uint64_t Size;game_stl::Vector<Ring_Node*> Buckets;std::uint64_t Mask,BucketCount;};
struct Owner {game_stl::Vector<void*> Entries[2];std::int32_t Player;std::uint8_t Padding34[4];Ring Rings[2];};
static_assert(sizeof(Ring_Node)==0x38&&offsetof(Ring_Node,Values)==0x18);
static_assert(sizeof(Ring)==0x40&&offsetof(Ring,Head)==8&&offsetof(Ring,Buckets)==0x18&&offsetof(Ring,Mask)==0x30);
static_assert(sizeof(Owner)==0xb8&&offsetof(Owner,Player)==0x30&&offsetof(Owner,Rings)==0x38);
// A callback may mutate external state or delete its receiver before throwing.
// Interrupted callbacks propagate their original error and are never replayed.
// Such owners remain diagnostic objects; successful cleanup releases everything.
const char* Interrupted_Phase(void*) noexcept;
class Operation {public:Operation(void*,std::size_t);~Operation();Operation(const Operation&)=delete;Operation& operator=(const Operation&)=delete;private:std::uintptr_t Begin;std::size_t Size;Operation* Previous;static thread_local Operation* Active;};
struct Callbacks {void*(*Lookup)(std::int32_t);float(*Amount)(void*);void(*Refund)(void*,float);void(*Signal)(void*,void*);void(*DeleteItem)(void*);};
const Callbacks& Native_Callbacks() noexcept;
void* Construct_Ring(void*);
void Destroy_Ring(void*);
void* Construct(void*,std::int32_t);
void* Create(std::int32_t);
void* Replace(void*,std::int32_t,const Callbacks& = Native_Callbacks());
void* Delete(void*,std::uint32_t,const Callbacks& = Native_Callbacks());
void Release_Player(void*,void*,void(*removeChild)(void*,void*)=nullptr);
}
namespace leaf {float Credit_Queue_Refund_Amount_Entry(void*);}
