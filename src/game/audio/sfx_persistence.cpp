#include "game/chunk/micro_chunk_field.hpp"
#include "sfx_persistence.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "core/hook.hpp"
namespace audio
{
bool Read_SFX_Categories(SoundManagerStorage *manager, ChunkReaderClass *reader)
{
    if (!reader || !manager->Enabled)
        return false;
    auto *categories = reinterpret_cast<std::uint8_t *>(&manager->Flags);
    while (reader->Open_Micro_Chunk())
    {
        const auto id = reader->Cur_Micro_Chunk_Id();
        if (id <= 3)
            reader->Read(categories + id, 1, nullptr);
        else if (id <= 7)
            reader->Read(manager->Indices + id - 4, 4, nullptr);
        // Retain the recovered eager/partial load and ignored read/close results.
        reader->Close_Micro_Chunk();
    }
    return true;
}
bool Write_SFX_Categories(const SoundManagerStorage *manager, ChunkWriterClass *writer)
{
    if (!writer || !manager->Enabled)
        return false;
    const auto *categories = reinterpret_cast<const std::uint8_t *>(&manager->Flags);
    bool good = true;
    for (std::uint8_t id = 0; id < 4; ++id)
        good = chunk_io::Write_Micro_Field(writer, id, categories + id, 1) && good;
    for (std::uint8_t id = 4; id < 8; ++id)
        good = chunk_io::Write_Micro_Field(writer, id, manager->Indices + id - 4, 4) && good;
    return good;
}
} // namespace audio
REIMPL_REPLACE(0x1402d4bc0, audio::Read_SFX_Categories);
REIMPL_REPLACE(0x1402d4e40, audio::Write_SFX_Categories);
