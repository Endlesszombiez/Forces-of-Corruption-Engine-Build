#pragma once
#include <string>

namespace engine::restart {
// One launch only. An explicit mod or save on the command line takes precedence.
struct Mod {
    std::string Folder;
    unsigned long long Workshop = 0;
    std::wstring Title;
};
void Wait_For_Parent();
void Apply_Selection(const char* command);
bool Choose(const Mod& mod, bool now);
void Request();
bool Launch_If_Requested();
}
