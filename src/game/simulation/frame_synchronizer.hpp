#pragma once
#include <cstddef>
#include <cstdint>
namespace foundation {template<class T>class OwnedTrivialVector;}
namespace engine::simulation {
inline constexpr std::size_t kSynchronizerBytes=0xb0b8;
struct Frame_Info {std::uint32_t Frame,Checksum,Commands;};
struct Frame_History {Frame_Info Frames[256];std::uint32_t Latest,Estimated;};
struct Player_Metrics {std::uint32_t Ping,FPS;};
static_assert(sizeof(Frame_History)==0xc08 && sizeof(Player_Metrics)==8);
using History_Vector=foundation::OwnedTrivialVector<Frame_History*>;
// Five profile speed indices map to simulation frames per second.
// Reject invalid saved/profile state instead of indexing outside the table.
std::uint32_t Game_Speed_Frequency(std::int32_t index);
void* Peek_Synchronizer() noexcept;
void* Synchronizer_Storage();
template<class T,std::size_t Offset=0>T* Synchronizer_Field(){static_assert(Offset<kSynchronizerBytes);return reinterpret_cast<T*>(static_cast<std::byte*>(Synchronizer_Storage())+Offset);}
void* Construct_Synchronizer(void*);
void Reset_Synchronizer(void*);
void Destroy_Synchronizer(void*) noexcept;
int Initialize_Synchronizer();
void Shutdown_Synchronizer() noexcept;
void Reset_Frame_History(void*) noexcept;
void* Construct_Frame_History(void*) noexcept;
// Unsigned wrapping alignment used when outgoing scheduled events are packed.
std::uint32_t Next_Aligned_Frame(void*) noexcept;
std::int32_t Snap_Frame(void*,std::int32_t,bool enabled);
void Sample_Render_Frame(void*,std::int32_t);
void Sample_Simulation_Frame(void*,std::int32_t);
void Add_Render_Cost(void*,std::uint32_t);
std::uint32_t Player_FPS(void*,std::int32_t);
void Dispatch_Frame_Sync(void*);
void Dispatch_Performance_Metrics(void*);
void Apply_Frame_Sync(void*);
void Apply_Performance_Metrics(void*);
}
