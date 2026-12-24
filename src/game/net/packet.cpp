#include "game/net/packet_backing.hpp"
#include "game/net/packet.hpp"
#include "game/foundation/memory.hpp"
#include "core/hook.hpp"
#include <cstring>
#include <limits>
#include <stdexcept>

namespace game { std::uint32_t crc32_words(const void*, std::uint32_t, std::uint32_t) noexcept; }
namespace {
void Check_Buffer(int bytes, const void* buffer) {
    if (bytes < 0 || bytes > (std::numeric_limits<int>::max)() / 8 || (bytes && !buffer))
        throw std::invalid_argument("Invalid packet buffer");
}
}
void* PacketClass::operator new(std::size_t bytes) { return foundation::Allocate(bytes); }
void PacketClass::operator delete(void* block) noexcept { foundation::Deallocate(block); }
PacketClass::PacketClass(int bytes, void* buffer)
    : BitStreamClass(nullptr, 0), BufferBytes(0), Length(0), Kind(1), Field7c(0),
      Sequence(net::kPacketSequenceSentinel), Flag(0), Field88(0), Field8c(0),
      CompletedAt(0), Field94(-1), TagValue(0), TagFlag(0), TagPad(0),
      Checksum(0), Storage(nullptr), OwnsStorage(0) {
    // Validate before allocation; signed bit limits must not overflow.
    if (bytes < 0 || bytes > (std::numeric_limits<int>::max)() / 8)
        throw std::invalid_argument("Invalid packet capacity");
    if (buffer || bytes) {
        const bool own = buffer == nullptr;
        if (own) buffer = foundation::Allocate(static_cast<std::size_t>(bytes));
        Attach(static_cast<std::uint8_t*>(buffer), bytes);
        OwnsStorage = own ? 1 : 0;
    }
}
PacketClass::~PacketClass() {
    net::Release_Packet_Backing(this);
    if (OwnsStorage) foundation::Deallocate(Storage);
    Storage = nullptr;
    OwnsStorage = 0;
    // Native secondary-base destructors unlink all rings and destroy cursors.
}
void PacketClass::Attach(std::uint8_t* buffer, int bytes) {
    Check_Buffer(bytes, buffer);
    if (buffer != Storage) net::Release_Packet_Backing(this);
    // Recovered Attach does not transfer ownership or free previous storage.
    Storage = buffer;
    BufferBytes = bytes;
    Attach_Buffer(buffer, bytes);
    Write_Position = net::kPacketHeaderBits;
}
void PacketClass::Reset() {
    BitStreamClass::Reset();
    Write_Position = net::kPacketHeaderBits;
}
void* PacketClass::Assign(void* source) {
    auto& from = *static_cast<PacketClass*>(source);
    if (&from == this) return this;
    Check_Buffer(from.BufferBytes, from.Storage);
    if (from.Write_Position < 0 || from.Write_Position > from.BufferBytes * 8)
        throw std::invalid_argument("Packet copy cursor exceeds capacity");
    const auto bytes = (static_cast<std::size_t>(from.Write_Position) + 7) / 8;
    std::uint8_t* copy = nullptr;
    if (from.BufferBytes) {
        copy = static_cast<std::uint8_t*>(foundation::Allocate(from.BufferBytes));
        std::memcpy(copy, from.Storage, bytes);
    }
    net::Release_Packet_Backing(this);
    if (OwnsStorage) foundation::Deallocate(Storage);
    Attach(copy, from.BufferBytes);
    OwnsStorage = copy != nullptr;
    Length = from.Length; Kind = from.Kind; Field7c = from.Field7c;
    Sequence = from.Sequence; Flag = from.Flag; Field88 = from.Field88;
    Field8c = from.Field8c; CompletedAt = from.CompletedAt; Field94 = from.Field94;
    Checksum = from.Checksum;
    Write_Position = from.Write_Position; Read_Position = from.Read_Position;
    // Tags, reference count, saved cursors and ring membership belong to this object.
    return this;
}
void PacketClass::Write_Header() {
    Check_Buffer(BufferBytes, Storage);
    if (!Storage || Buffer != Storage || Write_Position < net::kPacketHeaderBits || Write_Position >= Write_Limit
        || Write_Position > BufferBytes * 8 || Write_Limit > BufferBytes * 8)
        throw std::invalid_argument("Packet header does not fit");
    const int saved = Write_Position;
    Write_Position = 0;
    Write_Bits(Checksum, 32); Write_Bits(Sequence, 22);
    Write_Bits(static_cast<std::uint32_t>(Kind), 2); Write_Bits(Flag != 0, 1);
    Write_Position = saved;
    const auto bytes = (static_cast<std::uint32_t>(saved) + 7) / 8;
    const auto crc = game::crc32_words(Storage + 4, bytes - 4, 0);
    std::memcpy(Storage, &crc, 4);
}
bool PacketClass::Read_Header() {
    if (!Storage || Buffer != Storage || BufferBytes < 0 || BufferBytes > (std::numeric_limits<int>::max)() / 8
        || Length < net::kPacketHeaderBytes || Length > BufferBytes || Read_Limit < net::kPacketHeaderBits + 1
        || Read_Position < 0 || Read_Position > Read_Limit - net::kPacketHeaderBits - 1
        || Read_Limit > BufferBytes * 8) return false;
    Write_Position = 0; // Recovered behavior: caller prepares Read_Position.
    Checksum = Read_Bits(32);
    if (game::crc32_words(Storage + 4, static_cast<std::uint32_t>(Length - 4), 0) != Checksum) return false;
    Sequence = Read_Bits(22); Kind = static_cast<int>(Read_Bits(2)); Flag = Read_Bits(1) & 1;
    return true;
}

// Keep the recovered entry ABI and named production callers; only addresses in
// registration metadata remain. No resolver or hook installer is needed here.
namespace leaf {
void* Construct_Packet_KQ(void* self, std::int32_t bytes, void* buffer) { return ::new (self) PacketClass(bytes, buffer); }
void Destroy_Packet_LT(void* self) { static_cast<PacketClass*>(self)->~PacketClass(); }
void* PacketClass_Assign(void* self, void* source) { return static_cast<PacketClass*>(self)->PacketClass::Assign(source); }
void Write_Packet_Header_JK(void* self) { static_cast<PacketClass*>(self)->Write_Header(); }
bool Read_Packet_Header_JK(void* self) { return static_cast<PacketClass*>(self)->Read_Header(); }
void* Packet_Deleting_Destructor_JK(void* self, std::uint64_t flags) {
    static_cast<PacketClass*>(self)->~PacketClass();
    if (flags & 1) foundation::Deallocate(self);
    return self;
}
}
namespace leaf_ed {
void PacketClass_Reset_Then_Store_Global_Write_Position(void* self) { static_cast<PacketClass*>(self)->PacketClass::Reset(); }
}
void Attach_Buffer_And_Store_Fields(void* self, std::uint8_t* buffer, std::int32_t bytes) { static_cast<PacketClass*>(self)->Attach(buffer, bytes); }
namespace {
void* Delete_Link(void* self, std::uint64_t flags) { return leaf::Packet_Deleting_Destructor_JK(static_cast<unsigned char*>(self) - 0x50, flags); }
void* Delete_Reference(void* self, std::uint64_t flags) { return leaf::Packet_Deleting_Destructor_JK(static_cast<unsigned char*>(self) - 0x60, flags); }
}
REIMPL_REPLACE(0x14023bc40, leaf::Construct_Packet_KQ);
REIMPL_REPLACE(0x14023bd70, leaf::Destroy_Packet_LT);
REIMPL_REPLACE(0x14023be40, leaf::PacketClass_Assign);
REIMPL_REPLACE(0x14023bf90, leaf_ed::PacketClass_Reset_Then_Store_Global_Write_Position);
REIMPL_REPLACE(0x14023bfc0, Attach_Buffer_And_Store_Fields);
REIMPL_REPLACE(0x14023c000, leaf::Write_Packet_Header_JK);
REIMPL_REPLACE(0x14023c0b0, leaf::Read_Packet_Header_JK);
REIMPL_REPLACE(0x14023c1f0, leaf::Packet_Deleting_Destructor_JK);
REIMPL_REPLACE(0x14023c1cc, Delete_Link);
REIMPL_REPLACE(0x14023c1d8, Delete_Reference);
