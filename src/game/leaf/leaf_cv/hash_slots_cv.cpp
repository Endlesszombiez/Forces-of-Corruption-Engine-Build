#include "leaf_api_cv.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include <cstdint>
namespace {
struct HashNode { HashNode* Next; HashNode* Previous; std::uint64_t Key; std::uint64_t Value; };
struct HashBucket { HashNode* First; HashNode* Last; };
struct HashTable {
    std::uint64_t Unknown00; HashNode* Head; std::uint64_t Count;
    HashBucket* Buckets; HashBucket* BucketsEnd; std::uint64_t Unknown28;
    std::uint64_t Mask; std::uint64_t Unknown38;
};
static_assert(sizeof(HashTable)==0x40);
static_assert(offsetof(HashTable,Head)==8);
static_assert(offsetof(HashTable,Buckets)==0x18);
static_assert(offsetof(HashTable,Mask)==0x30);
static_assert(offsetof(HashNode,Key)==0x10);
static_assert(offsetof(HashNode,Value)==0x18);
struct HashOwner { std::uint8_t Unknown00[0x1f0]; HashTable First; HashTable Second; };
static_assert(offsetof(HashOwner,First)==0x1f0);
static_assert(offsetof(HashOwner,Second)==0x230);
void* FindSlot(const HashTable* table,std::uint64_t key) {
    const auto seed=(std::uint32_t(key)^0xdeadbeefU)&0x7fffffffU;
    auto hash=std::int64_t(seed%0x1f31dU)*0x41a7-std::int64_t(seed/0x1f31dU)*0xb14;
    if(hash<0) hash+=0x7fffffff;
    auto* head=table->Head;
    const auto* bucket=&table->Buckets[std::uint64_t(hash)&table->Mask];
    auto* node=bucket->Last;
    if(node==head) return nullptr;
    while(key<node->Key) {
        if(node==bucket->First) return nullptr;
        node=node->Previous;
    }
    if(key>node->Key) return nullptr;
    if(!node) node=head;
    return node!=head?&node->Value:nullptr;
}
}
namespace leaf {
// Original names unknown. Hashing takes only the low dword; key comparison
// remains unsigned 64bit. Return the value's address, rather than its contents.
void* Find_Second_U64_Value_Slot_CV(void* self,std::uint64_t key) { return FindSlot(&static_cast<HashOwner*>(self)->Second,key); }
REIMPL_REPLACE(0x1402817e0,Find_Second_U64_Value_Slot_CV);
void* Find_First_U64_Value_Slot_CV(void* self,std::uint64_t key) { return FindSlot(&static_cast<HashOwner*>(self)->First,key); }
REIMPL_REPLACE(0x140281890,Find_First_U64_Value_Slot_CV);
}
