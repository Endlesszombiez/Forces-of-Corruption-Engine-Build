#pragma once
#include "sound_manager_storage.hpp"
class ChunkReaderClass;
class ChunkWriterClass;
namespace audio
{
// The enclosing save-game chunk is opened/closed by the caller. Like the
// recovered loader, successful entry does not imply every payload was valid.
bool Read_SFX_Categories(SoundManagerStorage *, ChunkReaderClass *);
bool Write_SFX_Categories(const SoundManagerStorage *, ChunkWriterClass *);
} // namespace audio
