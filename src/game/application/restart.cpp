#include "restart.hpp"
#include "command_line.hpp"
#include "development_session.hpp"
#include "runtime.hpp"
#include "game/io/file_class.hpp"
#include <charconv>
#include <fstream>
#include <optional>
#include <string_view>

namespace engine::restart {
namespace {
bool requested = false;
std::string options, content;
std::optional<Mod> active, pending;
constexpr wchar_t Parent[] = L"ENGINEFORK_RESTART_PARENT";

auto Selection_File() { return development::Current().Root / "next-mod.txt"; }

bool Valid(const Mod& mod) {
    if (mod.Folder.empty()) return true;
    const auto& name = mod.Folder;
    if (name == "." || name == ".." || name.find_first_of("\\/:*?\"<>|\r\n") != name.npos ||
        name.find('\0') != name.npos || name.back() == '.' || name.back() == ' ') return false;
    const auto attributes = GetFileAttributesA(("Mods\\" + name).c_str());
    return attributes != INVALID_FILE_ATTRIBUTES && (attributes & FILE_ATTRIBUTE_DIRECTORY);
}

bool Save(const Mod& mod) {
    if (!Valid(mod)) return false;
    const auto file = Selection_File();
    const auto temp = std::filesystem::path(file).concat(L".tmp");
    std::ofstream out(temp, std::ios::trunc);
    if (!out) return false;
    if (!mod.Folder.empty()) out << "local=" << mod.Folder;
    else if (mod.Workshop) out << "steam=" << mod.Workshop;
    else out << "base";
    out.close();
    if (out && MoveFileExW(temp.c_str(),file.c_str(),MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) return true;
    DeleteFileW(temp.c_str());
    return false;
}

std::optional<Mod> Take_Selection() {
    const auto file = Selection_File();
    std::ifstream in(file);
    if (!in) return {};
    std::string value;
    std::getline(in, value);
    in.close();
    if (!DeleteFileW(file.c_str())) return {};
    Mod mod;
    if (value.starts_with("local=") && value.size()>6) mod.Folder = value.substr(6);
    else if (value.starts_with("steam=")) {
        const auto end = value.data()+value.size();
        const auto result = std::from_chars(value.data()+6, end, mod.Workshop);
        if (result.ec != std::errc{} || result.ptr != end || !mod.Workshop) return {};
    } else if (value != "base") return {};
    return mod;
}

// Keep the parser's token boundaries and mod order. Save, replay and logging
// arguments belong to the original launch and must not run again.
void Collect_Options(std::string_view command) {
    for (auto pos=command.find_first_not_of(" \""); pos!=command.npos;) {
        const auto end=command.find_first_of(" \"",pos);
        const std::string token(command.substr(pos,end-pos));
        auto starts=[&](const char* prefix){return !_strnicmp(token.c_str(),prefix,std::strlen(prefix));};
        if (starts("MODPATH=") || starts("STEAMMOD=") || starts("FALLBACKPATH="))
            content += " " + token;
        else if (starts("DEVSESSION=") || starts("LOCALPORT=") || starts("MONITOR=") ||
                 starts("SCREENWIDTH=") || starts("SCREENHEIGHT=") || starts("FPSCAP=") ||
                 starts("PROFILE=") || starts("LANGUAGE=") || starts("BCAST2=") ||
                 starts("BCAST3=") || starts("BCAST4=") || !_stricmp(token.c_str(),"WINDOWED") ||
                 !_stricmp(token.c_str(),"FULLSCREEN") || !_stricmp(token.c_str(),"SAFEMODE") ||
                 !_stricmp(token.c_str(),"LOWRAM") || !_stricmp(token.c_str(),"MULTI"))
            options += " " + token;
        pos=command.find_first_not_of(" \"",end);
    }
}
}

void Wait_For_Parent() {
    wchar_t value[24]{};
    const auto length = GetEnvironmentVariableW(Parent,value,std::size(value));
    if (!length) return;
    SetEnvironmentVariableW(Parent,nullptr);
    if (length >= std::size(value)) return;
    const DWORD pid = wcstoul(value,nullptr,10);
    if (!pid || pid == GetCurrentProcessId()) return;
    // Steam and the exclusive session leases can outlive Run_Game until CRT exit.
    HANDLE parent = OpenProcess(SYNCHRONIZE,FALSE,pid);
    if (!parent) {
        if (GetLastError()==ERROR_INVALID_PARAMETER) return; // Already exited.
        throw std::runtime_error("Could not check the previous game process.");
    }
    const auto wait = WaitForSingleObject(parent,60000);
    CloseHandle(parent);
    if (wait != WAIT_OBJECT_0) throw std::runtime_error("The previous game did not finish closing.");
}

void Apply_Selection(const char* command) {
    Collect_Options(command);
    active = Take_Selection();
    if (!content.empty() || application::Startup().Launch_Save.Size) active.reset();
    if (!active) return;
    const auto unavailable = [] {
        active.reset();
        std::fputs("Selected mod is unavailable. Starting Forces of Corruption.\n",stderr);
        if (!development::Background())
            MessageBoxW(nullptr,L"The selected mod is unavailable. Starting Forces of Corruption without it.",
                        L"Mods",MB_OK | MB_ICONWARNING);
    };
    if (!Valid(*active)) return unavailable();
    const auto apply = application::Command_Services().Apply;
    using application::Command_Action;
    if (active->Workshop) {
        const auto count = FileClass::Data_Roots_Snapshot(true).size();
        apply(Command_Action::Workshop,std::to_string(active->Workshop).c_str(),0);
        if (FileClass::Data_Roots_Snapshot(true).size()==count) return unavailable();
    } else if (!active->Folder.empty()) {
        // A folder name is data, never a string of additional launch arguments.
        const auto root = "Mods\\" + active->Folder + "\\";
        apply(Command_Action::Priority_Root,root.c_str(),0);
        apply(Command_Action::Effect_Path,(root+"DATA\\ART\\SHADERS\\").c_str(),0);
        apply(Command_Action::Effect_Path,(root+"DATA\\ART\\SHADERS\\TERRAIN\\").c_str(),0);
    }
    std::fprintf(stderr,"Mods startup: local=%s workshop=%llu\n",active->Folder.c_str(),active->Workshop);
}

bool Choose(const Mod& mod, bool now) {
    if (!Save(mod)) return false;
    pending = mod;
    if (now) Request();
    return true;
}

void Request() {
    requested = true;
    application::Current().Quit = true;
}

bool Launch_If_Requested() {
    if (!requested) return true;
    if (!pending && active && !Save(*active)) return false;
    wchar_t module[32768];
    const auto size = GetModuleFileNameW(nullptr,module,std::size(module));
    if (!size || size>=std::size(module)) return false;
    const auto args = pending ? options : options + content;
    std::wstring line = L"\"" + std::wstring(module) + L"\"";
    if (!args.empty()) {
        const int n = MultiByteToWideChar(CP_ACP,0,args.data(),int(args.size()),nullptr,0);
        if (!n) return false;
        const auto offset = line.size();
        line.resize(offset+n);
        if (!MultiByteToWideChar(CP_ACP,0,args.data(),int(args.size()),line.data()+offset,n)) return false;
    }
    STARTUPINFOW startup{sizeof(STARTUPINFOW)};
    PROCESS_INFORMATION process{};
    if (development::Background()) {
        startup.dwFlags = STARTF_USESHOWWINDOW;
        startup.wShowWindow = SW_HIDE;
    }
    const auto directory = std::filesystem::path(module).parent_path();
    if (!SetEnvironmentVariableW(Parent,std::to_wstring(GetCurrentProcessId()).c_str())) return false;
    const auto created = CreateProcessW(module,line.data(),nullptr,nullptr,FALSE,
        development::Background() ? CREATE_NO_WINDOW : 0,nullptr,directory.c_str(),&startup,&process);
    SetEnvironmentVariableW(Parent,nullptr);
    if (!created) return false;
    std::fprintf(stderr,"Restart launched: pid=%lu\n",process.dwProcessId);
    CloseHandle(process.hThread);
    CloseHandle(process.hProcess);
    return true;
}
}
