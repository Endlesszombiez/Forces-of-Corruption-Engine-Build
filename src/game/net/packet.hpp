#pragma once
#include "game/net/bit_stream.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/render/ref_count.hpp"
#include <new>

namespace net {
// Initialized image values, with no recovered writers. Header: CRC32, sequence22,
// kind2, flag1. The byte threshold is derived at native compile time.
inline constexpr int kPacketHeaderBits = 32 + 22 + 2 + 1;
inline constexpr int kPacketHeaderBytes = (kPacketHeaderBits + 7) / 8;
inline constexpr std::uint32_t kPacketSequenceSentinel = (1u << 22) - 1;
}

class PacketClass : public BitStreamClass, public MultiLinkedListMember, public RefCountClass {
public:
    explicit PacketClass(int bytes = 0, void* buffer = nullptr);
    void Reset() override;
    // Primary slot 1, after the stream Reset slot.
    virtual void* Assign(void* source);
    ~PacketClass() override;
    PacketClass(const PacketClass&) = delete;
    PacketClass& operator=(const PacketClass&) = delete;
    void Attach(std::uint8_t* buffer, int bytes);
    void Write_Header();
    bool Read_Header();
    static void* operator new(std::size_t bytes);
    static void operator delete(void* block) noexcept;

    std::int32_t BufferBytes;          // +0x70 capacity, not received length
    std::int32_t Length;               // +0x74 received length including header
    std::int32_t Kind;                 // +0x78
    std::int32_t Field7c;
    std::uint32_t Sequence;            // +0x80
    std::int32_t Flag;
    std::uint32_t Field88, Field8c, CompletedAt;
    std::int32_t Field94;
    std::int32_t TagValue;             // +0x98
    std::uint16_t TagFlag, TagPad;
    std::uint32_t Checksum;            // +0xa0
    std::uint8_t* Storage;             // +0xa8 mirrors stream Buffer
    std::uint8_t OwnsStorage;          // +0xb0
};
static_assert(sizeof(PacketClass) == 0xb8);
static_assert(offsetof(PacketClass, BufferBytes) == 0x70);
static_assert(offsetof(PacketClass, Length) == 0x74);
static_assert(offsetof(PacketClass, Kind) == 0x78);
static_assert(offsetof(PacketClass, Sequence) == 0x80);
static_assert(offsetof(PacketClass, TagValue) == 0x98);
static_assert(offsetof(PacketClass, Checksum) == 0xa0);
static_assert(offsetof(PacketClass, Storage) == 0xa8);
static_assert(offsetof(PacketClass, OwnsStorage) == 0xb0);
