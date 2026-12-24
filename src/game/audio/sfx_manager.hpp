#pragma once
#include "sound_manager_storage.hpp"
#include <type_traits>
namespace audio
{
struct AudioFrameState;
// Whole-manager ownership: active records are drained before their definitions.
void Clear_Sound_Manager(SoundManagerStorage &, AudioFrameState &);
void Reset_Sound_Manager(SoundManagerStorage &, AudioFrameState &);
SoundManagerStorage &Primary_Sound_Manager();
void Drain_Primary_Sound_Playback(AudioFrameState &);
void Reset_Primary_Sound_Manager();
void Destroy_Primary_Sound_Manager();
template <class T = SoundManagerStorage, std::size_t Offset = 0> T *Primary_Sound_Manager_Field()
{
    static_assert(Offset < sizeof(SoundManagerStorage));
    if constexpr (!std::is_void_v<T>)
        static_assert(sizeof(T) <= sizeof(SoundManagerStorage) - Offset);
    return reinterpret_cast<T *>(reinterpret_cast<unsigned char *>(&Primary_Sound_Manager()) +
                                 Offset);
}
} // namespace audio
