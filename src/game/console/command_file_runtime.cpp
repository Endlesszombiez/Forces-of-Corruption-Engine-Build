#include "game/console/storage.hpp"
#include "game/console/command_file.hpp"
#include "core/hook.hpp"
#include "game/console/commands.hpp"

namespace engine::console {
namespace {
void Dispatch_Line(void*, const char* line) {
    // Registry/dispatch are native; command handlers retain their own services.
    void* console = engine::console::Get();
    engine::console::Execute_Command(console, line);
}
}
bool Execute_Command_File(const char* filename) {
    return Read_Command_File(filename, nullptr, Dispatch_Line);
}
}  // namespace engine::console
