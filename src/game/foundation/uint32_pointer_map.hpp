#pragma once
#include <cstdint>
#include <cstddef>
namespace foundation {
struct UInt32PointerNode {
    UInt32PointerNode* Next;
    UInt32PointerNode* Prev;
    std::uint32_t Key;
    std::uint32_t Padding;
    std::uint64_t Value;
};
struct UInt32PointerBucket { UInt32PointerNode* First; UInt32PointerNode* Last; };
struct UInt32PointerMap {
    std::uint32_t Policy;
    float MaximumLoad;
    UInt32PointerNode* Head;
    std::uint64_t Count;
    UInt32PointerBucket* Buckets;
    UInt32PointerBucket* BucketsEnd;
    UInt32PointerBucket* BucketsCapacity;
    std::uint64_t Mask;
    std::uint64_t BucketCount;
};
struct UInt32PointerResult { UInt32PointerNode* Node; std::uint8_t Inserted; };
static_assert(sizeof(UInt32PointerMap)==0x40 && sizeof(UInt32PointerNode)==0x20);
static_assert(offsetof(UInt32PointerMap,Head)==8 && offsetof(UInt32PointerMap,Buckets)==0x18);
static_assert(offsetof(UInt32PointerMap,Mask)==0x30 && offsetof(UInt32PointerNode,Value)==0x18);
void Initialize_UInt32_Pointer_Map(void* map);
void Clear_UInt32_Pointer_Map(void* map) noexcept;
void Destroy_UInt32_Pointer_Map(void* map) noexcept;
UInt32PointerNode* Find_UInt32_Pointer_Map(UInt32PointerMap* map, std::uint32_t key) noexcept;
std::uint64_t UInt32_Map_Hash(std::uint32_t key) noexcept;
// Same recovered ABI and hash, with signed int32 collision ordering.
UInt32PointerNode* Find_Int32_Pointer_Map(UInt32PointerMap* map,std::int32_t key) noexcept;
void Insert_Int32_Pointer_Map(UInt32PointerMap* map,UInt32PointerResult* out,std::int32_t key);

}
