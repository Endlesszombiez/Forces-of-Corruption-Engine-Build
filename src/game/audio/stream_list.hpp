#pragma once
#include <cstddef>
#include <cstdint>
namespace audio {
struct ListedStream {
    std::int32_t Id;std::uint32_t Padding04;void* Handle;
    float Volume,Target,Rate,Pan;
    std::uint32_t Time;std::int32_t Priority;
    std::uint16_t Flags;std::uint8_t Padding2a[6];
};
struct StreamListNode {StreamListNode* Next;StreamListNode* Prev;ListedStream* Value;};
struct StreamList {
    void* Owner;std::uint8_t Enabled,Padding09[3];std::int32_t Paused;
    std::uint32_t Time;std::uint8_t Padding14[4];
    StreamListNode* Head;std::uint64_t Size;
    std::int32_t Count;std::uint32_t NextId;
    std::int32_t QueuedIndex;std::uint8_t Padding34[4];void* QueuedHandle;
    float QueuedVolume,QueuedTarget,QueuedRate,QueuedPan;
    std::uint32_t QueuedTime;std::int32_t QueuedPriority;
    std::uint16_t QueuedFlags;std::uint8_t Padding5a[6];
};
static_assert(sizeof(ListedStream)==0x30 && offsetof(ListedStream,Priority)==0x24);
static_assert(sizeof(StreamListNode)==0x18 && offsetof(StreamListNode,Value)==0x10);
static_assert(sizeof(StreamList)==0x60 && offsetof(StreamList,Head)==0x18);
static_assert(offsetof(StreamList,Count)==0x28 && offsetof(StreamList,QueuedHandle)==0x38);
static_assert(offsetof(StreamList,QueuedFlags)==0x58);
// Drains both list and queued handles, retaining the sentinel for restart.
void Close_Owned_Stream_List(void* self);
// Closes and resets only the separate speech/queued slot.
void Close_Owned_Queued_Stream(void* self);
}
