#pragma once
#include <cstdint>
#include <cstddef>
namespace audio {
// Nonowning native conversation state, independent of the sound definitions.
struct SFX_Conversation {std::uint32_t Index=0,Padding=0;std::uint64_t Value=0;std::uint16_t Flags=0;};
static_assert(sizeof(SFX_Conversation)==0x18 && offsetof(SFX_Conversation,Flags)==0x10);
SFX_Conversation& SFX_Conversation_State() noexcept;
std::int32_t& SFX_Conversation_Phase() noexcept;
template<class T,std::size_t Offset=0>T* SFX_Conversation_Field()noexcept{static_assert(Offset<sizeof(SFX_Conversation));return reinterpret_cast<T*>(reinterpret_cast<std::uint8_t*>(&SFX_Conversation_State())+Offset);}
bool Initialize_SFX_Conversation(void* flags);
void Reset_SFX_Conversation(void* flags);
void Pause_Conversation(void* flags);
void Resume_Conversation(void* flags);
void Cancel_SFX_Conversation(void* ignored=nullptr);
}
