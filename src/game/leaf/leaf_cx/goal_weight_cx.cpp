#include "leaf_api_cx.hpp"
#include "core/hook.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
namespace {
struct GoalWeightRecordCX {std::uint8_t Gap0[0x3c];float Weight;};
struct GoalWeightNodeCX {GoalWeightNodeCX* Next;GoalWeightNodeCX* Previous;std::int32_t Key;std::uint32_t Padding14;GoalWeightRecordCX* Record;};
struct GoalWeightBucketCX {GoalWeightNodeCX* First;GoalWeightNodeCX* Last;};
struct GoalWeightOwnerCX {std::uint8_t Gap0[0x30];GoalWeightNodeCX* Sentinel;std::uint64_t Count;GoalWeightBucketCX* Buckets;void* BucketsEnd;void* BucketsCapacity;std::uint64_t Mask;};
static_assert(offsetof(GoalWeightOwnerCX,Sentinel)==0x30 && offsetof(GoalWeightOwnerCX,Buckets)==0x40 && offsetof(GoalWeightOwnerCX,Mask)==0x58 && offsetof(GoalWeightNodeCX,Record)==0x18 && offsetof(GoalWeightRecordCX,Weight)==0x3c);
}
namespace leaf {
// Original name unknown. The return is float in XMM0, despite Ghidra's DWORD type.
float Query_Goal_Record_Weight_CX(const void* self,std::uint32_t key) {
    auto* owner=static_cast<const GoalWeightOwnerCX*>(self);const auto value=(key^0xdeadbeefU)&0x7fffffffU;
    const auto raw=std::int32_t((value%127773U)*16807U)-std::int32_t((value/127773U)*2836U);const auto hash=raw<0?raw+0x7fffffff:raw;
    const auto& bucket=owner->Buckets[std::uint64_t(std::int64_t(hash))&owner->Mask];auto* node=bucket.Last;const auto signedKey=std::bit_cast<std::int32_t>(key);
    if(node==owner->Sentinel)return 0.0f;
    while(signedKey<node->Key) {if(node==bucket.First)return 0.0f;node=node->Previous;}
    if(node->Key<signedKey)return 0.0f;if(!node)node=owner->Sentinel;
    return node==owner->Sentinel?0.0f:node->Record->Weight;
}
REIMPL_REPLACE(0x140612ee0,Query_Goal_Record_Weight_CX);
}
