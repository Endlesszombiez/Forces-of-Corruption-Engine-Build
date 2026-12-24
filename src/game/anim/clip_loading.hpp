#pragma once
#include "game/anim/animation_clip.hpp"
#include "game/statics/msvc_stl.hpp"
#include <windows.h>
class ChunkReaderClass;
namespace engine::animation {
// Reader is inside the 300/1000 root. Failure leaves the target unchanged.
HRESULT Load_Raw_Clip(RawAnimation&,ChunkReaderClass&,const char*) noexcept;
HRESULT Load_Quantized_Clip(QuantizedAnimation&,ChunkReaderClass&,const char*) noexcept;
bool Load_Raw_Clip_Entry(void*,void*,const void*);
bool Load_Quantized_Clip_Entry(void*,ChunkReaderClass*,const game_stl::String*);
// The actual asset context retains the loaded clip. Factory owns failures.
bool Load_Animation_Into_Context(void*,void*,void*) noexcept;
}
