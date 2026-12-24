#pragma once
#include <cstdint>
namespace engine::lua {
struct Proxy_Cache_Node {Proxy_Cache_Node* Next;Proxy_Cache_Node* Prev;std::uint64_t Script,Key;void* Value;};
struct Proxy_Cache_Bucket {Proxy_Cache_Node* First;Proxy_Cache_Node* Last;};
struct Proxy_Cache_Storage {
 std::uint32_t Flags;float MaximumLoad;Proxy_Cache_Node* Head;std::uint64_t Count;
 Proxy_Cache_Bucket* Buckets;Proxy_Cache_Bucket* End;Proxy_Cache_Bucket* Capacity;std::uint64_t Mask,BucketCount;
};
static_assert(sizeof(Proxy_Cache_Storage)==0x40 && sizeof(Proxy_Cache_Node)==0x28);
Proxy_Cache_Storage& Script_Proxy_Cache();
Proxy_Cache_Storage* Peek_Script_Proxy_Cache() noexcept;
void Destroy_Script_Proxy_Cache() noexcept;
void Erase_Script_Proxy_Node(Proxy_Cache_Node*) noexcept;
void Remove_Script_Proxy_Token(void*) noexcept;
const void* Script_Proxy_Type() noexcept;
void Install_Script_Proxy_Tables(void*) noexcept;
void Install_Script_Proxy_Listener_Base(void*) noexcept;
void* Construct_Script_Proxy(void*);
std::uintptr_t Register_Script_Proxy(void*);
}
