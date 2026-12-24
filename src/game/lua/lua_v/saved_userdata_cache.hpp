#pragma once
#include <cstddef>
#include <cstdint>
namespace engine::lua {
// Shared by the native Lua registry loader and its final clear-cache call.
// The Lua allocator and explicit last-state cleanup retain their original roles.
struct Saved_Userdata_Record {void* udata;std::uint64_t key;};
static_assert(sizeof(Saved_Userdata_Record)==16&&offsetof(Saved_Userdata_Record,key)==8);
struct Saved_Userdata_Cache {Saved_Userdata_Record* Data=nullptr;int Capacity=0,Count=0;};
inline Saved_Userdata_Cache& Load_Userdata_Cache() noexcept {static constinit Saved_Userdata_Cache cache;return cache;}
}
