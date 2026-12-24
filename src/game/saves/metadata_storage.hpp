#pragma once
#include "game/io/dynamic_vector.hpp"
#include <cstddef>
namespace engine::saves {
// Complete a10b18 receiver; a10b48 belongs to a different owner.
struct Metadata_State {
 DynamicVectorClass<void*> Records;
 std::uint8_t AutoSave;std::uint8_t Pad19[7];
 void* Captured;std::int32_t CapturedCount;std::uint8_t Pad2c[4];
};
static_assert(offsetof(Metadata_State,Records)==0&&offsetof(Metadata_State,AutoSave)==0x18);
static_assert(offsetof(Metadata_State,Captured)==0x20&&offsetof(Metadata_State,CapturedCount)==0x28&&sizeof(Metadata_State)==0x30);
// Process-stable byte originally at b313e8. Raw values are not normalized.
// Separate from Metadata lifetime and the adjacent invasion callback.
std::uint8_t& Invasion_Notification_Flag() noexcept;
Metadata_State& Metadata();
const Metadata_State* Peek_Metadata() noexcept;
void Clear_Metadata_Vector(void*);
void* Delete_Metadata_Vector(void*,std::uint32_t flags);
// Non-initializing; caller must ensure the save module is quiescent.
// Explicit cleanup allows subsequent acquisition; concurrency/reentry unsupported.
void Shutdown_Metadata() noexcept;
// ADD calls this only after module release/nulling. Terminal; rejects late access.
void Finalize_Metadata_After_Module_Release() noexcept;
}
