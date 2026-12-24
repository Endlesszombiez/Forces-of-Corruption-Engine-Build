#pragma once
#include <cstdint>
namespace engine::lua {
struct Object_Wrapper_Node {Object_Wrapper_Node* Next;Object_Wrapper_Node* Prev;std::uint64_t Object_Key,Script_Key;void* Value;};
struct Object_Wrapper_Bucket {Object_Wrapper_Node* First;Object_Wrapper_Node* Last;};
struct Object_Wrapper_Cache {std::uint32_t Flags;float MaximumLoad;Object_Wrapper_Node* Head;std::uint64_t Count;Object_Wrapper_Bucket* Buckets;Object_Wrapper_Bucket* End;Object_Wrapper_Bucket* Capacity;std::uint64_t Mask,BucketCount;};
static_assert(sizeof(Object_Wrapper_Cache)==0x40 && sizeof(Object_Wrapper_Node)==0x28);
Object_Wrapper_Cache& Game_Object_Wrapper_Cache();
Object_Wrapper_Cache* Peek_Game_Object_Wrapper_Cache() noexcept;
void Destroy_Game_Object_Wrapper_Cache() noexcept;
void Remove_Game_Object_Wrapper_Token(void*) noexcept;
const void* Game_Object_Wrapper_Type() noexcept;
bool Game_Object_Wrapper_Equals(void*,void*);
void* Construct_Game_Object_Wrapper(void*);
void* New_Game_Object_Wrapper(std::uint32_t type);
void Destroy_Game_Object_Range_Events(void* vector);
std::uint64_t Destroy_Game_Object_Range_Event_Range(std::uint64_t allocator,std::uint64_t begin,std::uint64_t end);
void* Delete_Game_Object_Wrapper(void*,std::uint32_t flags);
void* Wrap_Game_Object(void* object,void* script,std::uint8_t persist);
}
namespace leaf {std::uint32_t Wrapper_Mark_Parent_HX(void*,void*);std::uint32_t Wrapper_Engine_Flyby_HX(void*,void*);}
