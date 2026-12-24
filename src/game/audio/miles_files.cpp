#include "core/hook.hpp"
#include "game/audio/miles_drivers.hpp"
#include "game/foundation/memory.hpp"
#include "game/io/file_class.hpp"
#include "game/leaf/leaf_lw/leaf_api_lw.hpp"
#include "game/leaf/leaf_mi/leaf_api_mi.hpp"
#include "game/leaf/leaf_oi/leaf_api_oi.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include <memory>
namespace
{
// Virtual deletion stays native and returns storage to the same engine allocator.
class MilesFile final : public FileClass
{
  public:
    using FileClass::FileClass;
    static void *operator new(std::size_t bytes)
    {
        return foundation::Allocate(bytes);
    }
    static void operator delete(void *p) noexcept
    {
        foundation::Deallocate(p);
    }
};
static_assert(sizeof(MilesFile) == sizeof(FileClass));
} // namespace
std::uint32_t leaf::Open_File_Into_MI(const char *name, void **out)
{
    if (!name || !out)
        return 0;
    try
    {
        auto file = std::make_unique<MilesFile>(name);
        if (!file->Open(0, false))
            return 0;
        *out = file.release();
        return 1;
    }
    catch (...)
    {
        return 0;
    } // C callback cannot propagate C++ allocation/I/O exceptions.
}
void leaf::Miles_Close_File_OI(void *object)
{
    std::unique_ptr<FileClass> file(static_cast<FileClass *>(object));
    if (file)
        file->Close();
}
std::int32_t leaf::Audio_File_Seek_OZ(void *object, std::int32_t offset, std::uint32_t origin)
{
    return object ? static_cast<FileClass *>(object)->Seek(std::uint32_t(offset), std::int32_t(origin)) : -1;
}
std::uint32_t leaf::Audio_File_Read_LW(void *object, void *data, std::uint32_t bytes)
{
    return object ? std::uint32_t(static_cast<FileClass *>(object)->Read(data, bytes)) : 0;
}
REIMPL_REPLACE(0x14021d630, leaf::Open_File_Into_MI);
REIMPL_REPLACE(0x14021d6b0, leaf::Miles_Close_File_OI);
REIMPL_REPLACE(0x14021d6e0, leaf::Audio_File_Seek_OZ);
REIMPL_REPLACE(0x14021d730, leaf::Audio_File_Read_LW);
