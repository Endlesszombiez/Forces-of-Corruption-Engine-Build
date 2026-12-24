#pragma once
#include "game/net/packet_chain.hpp"
namespace net {
// Fully constructed fragments own queue refs until atomically appended to the
// reliable outgoing queue. Failed construction discards acquired pool entries.
class FragmentBatch {
public:
    explicit FragmentBatch(PacketPool& pool);
    ~FragmentBatch();
    FragmentBatch(FragmentBatch&& other) noexcept;
    FragmentBatch(const FragmentBatch&)=delete;
    FragmentBatch& operator=(const FragmentBatch&)=delete;
    PacketQueue Packets{};
    void Append_To(PacketQueue& outgoing);
    void Validate_Append(const PacketQueue& outgoing) const;
    // Caller holds queue ownership; validation must precede prepared commit.
    void Append_Prepared(PacketQueue& outgoing) noexcept;
private:
    PacketPool* Pool;
    PacketClass* Acquire();
    friend FragmentBatch Build_Fragment_Packets(PacketPool&,const PacketClass&,std::uint64_t,std::uint32_t);
};
FragmentBatch Build_Fragment_Packets(PacketPool& pool,const PacketClass& source,std::uint64_t destination,std::uint32_t sequence);
}
