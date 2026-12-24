#pragma once
#include "game/audio/frame_update.hpp"
namespace audio {
// Construct storage once, start/stop drivers repeatedly, then destroy storage.
void Construct_Audio(AudioFrameState& owner);
void Reset_Audio(AudioFrameState& owner);
void Destroy_Audio(AudioFrameState& owner);
AudioFrameState& Primary_Audio();
void Destroy_Primary_Audio();
template<class T,std::size_t Offset=0> T* Primary_Audio_Field() {
    static_assert(Offset<sizeof(AudioFrameState));
    return reinterpret_cast<T*>(reinterpret_cast<unsigned char*>(&Primary_Audio())+Offset);
}
}
