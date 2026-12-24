#pragma once
#include <cstddef>
#include <cstdint>
namespace story {
struct Node {Node* Next;Node* Prev;std::uint32_t Key;unsigned char Value[36];};
struct Bucket {Node* First;Node* Last;};
struct Map {
    std::uint32_t Policy;float MaximumLoad;Node* Head;std::uint64_t Count;
    Bucket* Buckets;Bucket* BucketsEnd;Bucket* BucketsCapacity;
    std::uint64_t Mask;std::uint64_t BucketCount;
};
static_assert(sizeof(Node)==0x38 && offsetof(Node,Value)==0x14);
static_assert(sizeof(Map)==0x40 && offsetof(Map,Head)==8 && offsetof(Map,Buckets)==0x18 && offsetof(Map,Mask)==0x30);
// Reject same-map mutation during allocation callbacks or save traversal.
class Operation {
public:
    explicit Operation(void* map);
    ~Operation();
    Operation(const Operation&)=delete;
    Operation& operator=(const Operation&)=delete;
private:void* Map_;Operation* Previous_;
};
Map& Get();
void Initialize();
void Shutdown();
void Clear();
#ifdef REIMPL_ALLOCATION_FAULT_TESTING
namespace testing {void Fail_Next_Exit_Registration() noexcept;}
#endif
template<class T,std::size_t Offset=0>T* Field(){static_assert(Offset<sizeof(Map));return reinterpret_cast<T*>(reinterpret_cast<unsigned char*>(&Get())+Offset);}
}
namespace leaf {void Clear_Story_Map_Node38(void*);}
