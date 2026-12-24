#pragma once
#include <winsock2.h>
#include "game/render/ref_count.hpp"
#include "game/foundation/memory.hpp"

namespace net {
struct Endpoint {
    std::uint32_t Host = 0;
    std::uint16_t Port = 0;
    std::uint16_t Padding = 0;
};
struct SocketConfiguration {
    Endpoint Address;
    std::int32_t ReceiveSize = 32768;
    std::int32_t SendSize = 8192;
    std::uint8_t Nonblocking = 1;
    std::uint8_t Broadcast = 1;
    std::uint8_t Padding[6]{};
};
static_assert(sizeof(Endpoint)==8 && sizeof(SocketConfiguration)==24);
void* Endpoint_To_Sockaddr(const void* source,void* destination) noexcept;
void* Endpoint_From_Sockaddr(void* destination,const void* source) noexcept;

// Original socket ABI, including all ten native virtual slots. The socket's
// valid handle owns one synchronized engine Winsock lease.
class AsyncSocket final : public RefCountClass {
public:
    explicit AsyncSocket(const SocketConfiguration& configuration);
    ~AsyncSocket() override;
    virtual std::uint32_t Maximum_Datagram_Size(); // slot4
    virtual std::int32_t Clear_Error(); // slot5
    virtual bool Bytes_Available(std::uint64_t* output); // slot6
    virtual bool Receive(char* buffer,std::int64_t length,std::uint64_t* received,void* endpoint); // slot7
    virtual bool Send(const char* buffer,std::int64_t length,std::uint64_t* sent,const void* endpoint); // slot8
    virtual std::int32_t Last_Error(); // slot9
    void Initialize();
    std::int32_t Close() noexcept;
    bool Local_Endpoint(Endpoint& output) const noexcept;
    AsyncSocket(const AsyncSocket&) = delete;
    AsyncSocket& operator=(const AsyncSocket&) = delete;
    static void* operator new(std::size_t bytes) { return foundation::Allocate(bytes); }
    static void operator delete(void* memory) noexcept { foundation::Deallocate(memory); }
    SOCKET Handle = INVALID_SOCKET;
    SocketConfiguration Configuration;
};
static_assert(sizeof(AsyncSocket)==0x30);
static_assert(offsetof(AsyncSocket,Handle)==0x10 && offsetof(AsyncSocket,Configuration)==0x18);
}
