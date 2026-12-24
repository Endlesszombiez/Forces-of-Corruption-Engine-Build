#include "game/application/build_version.hpp"
#include "core/hook.hpp"
namespace
{
void Set_Source(std::uint64_t value)
{
    engine::build::Current().Set_Source(reinterpret_cast<const engine::build::Record *>(value));
}
void Release_Description() { engine::build::Current().Release_Description(); }
} // namespace
REIMPL_REPLACE(0x140216860, Set_Source);
REIMPL_REPLACE(0x1407ed810, Release_Description);
