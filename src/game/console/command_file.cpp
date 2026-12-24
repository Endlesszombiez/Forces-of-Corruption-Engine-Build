#include "game/console/command_file.hpp"
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <stdexcept>
#include "core/hook.hpp"

namespace engine::console {
std::string& Command_Filename() {
    static std::string filename = ".\\ConsoleCommands.txt";
    return filename;
}
void Release_Command_Filename() { std::string().swap(Command_Filename()); }
int Initialize_Command_Filename() {
    Command_Filename() = ".\\ConsoleCommands.txt";
    return std::atexit(Release_Command_Filename);
}
bool Execute_Line(std::uint8_t first) noexcept {
    return first > 45 || ((std::uint64_t{0x200000002401} >> first) & 1) == 0;
}
bool Read_Command_File(const char* filename, void* context, Line_Handler handler) {
    if (!handler) throw std::invalid_argument("console command-file handler");
    if (!filename) filename = Command_Filename().c_str();
    const std::unique_ptr<std::FILE, decltype(&std::fclose)> file(std::fopen(filename, "rt"), &std::fclose);
    if (!file) return false;
    char line[512];
    line[0] = 0;
    while (std::fgets(line, 511, file.get()))
        if (Execute_Line(static_cast<std::uint8_t>(line[0]))) handler(context, line);
    return true;
}
}  // namespace engine::console
REIMPL_REPLACE(0x1400124e0, engine::console::Initialize_Command_Filename);
REIMPL_REPLACE(0x1407e7360, engine::console::Release_Command_Filename);
