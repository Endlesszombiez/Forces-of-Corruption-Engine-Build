#pragma once
#include "sound_manager_storage.hpp"
namespace audio {
// Existing storage must be initialized. An invocation stages all file and event
// changes before publishing. Updates retain definition pointers and indices;
// newly introduced names append a zero twelve-byte sequence record.
bool Load_SFX_Database(SoundManagerStorage&,const game_stl::String&,bool update);
std::uint32_t Reload_SFX_Database(void* manager);
// Does not stop active playback or release the manager's container storage.
void Clear_SFX_Database_Definitions(SoundManagerStorage&) noexcept;
void Resolve_SFX_References(SoundManagerStorage&) noexcept;
}
