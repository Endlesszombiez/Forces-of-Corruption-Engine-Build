#pragma once
#include "packet_pool.hpp"
namespace net {
// Pool's All list retains an acquired packet. Serialized pool/connection lifetime
// is required until this handle is returned, discarded or transferred.
class Acquired_Packet {
public:
    PacketPool& Pool;
    PacketClass* Packet;
    Acquired_Packet(PacketPool& pool,PacketClass* packet) noexcept:Pool(pool),Packet(packet){}
    Acquired_Packet(const Acquired_Packet&)=delete;
    Acquired_Packet& operator=(const Acquired_Packet&)=delete;
    ~Acquired_Packet() noexcept {
        if(Packet) {try {Pool.Return(Packet);}catch(...) {Pool.Discard_Acquired(Packet);}}
    }
    PacketClass* Release() noexcept {auto* result=Packet;Packet=nullptr;return result;}
    void Return() {
        auto* packet=Release();
        try {Pool.Return(packet);}catch(...) {Pool.Discard_Acquired(packet);throw;}
    }
};
}
