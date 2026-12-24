#include "leaf_api_cw.hpp"
#include "core/hook.hpp"
#include <windows.h>
#include <string>
#include <vector>
namespace leaf {
// Original name unknown. Preserve enumeration order, and truncate only after
// enumeration finishes; the original can allocate space for more than2048.
void Enumerate_Mod_Directories_CW(std::vector<std::string>* output) {
    output->clear();
    WIN32_FIND_DATAA entry;
    const auto handle=FindFirstFileA(".\\Mods\\*.*",&entry); // rdata7ffb00 +7ffb08
    if(handle!=INVALID_HANDLE_VALUE) {
        do {
            const auto* name=entry.cFileName;
            const bool dot=name[0]=='.' && (name[1]=='\0' || (name[1]=='.' && name[2]=='\0'));
            if(!dot && (entry.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY))output->push_back(std::string(name));
        }while(FindNextFileA(handle,&entry));
        FindClose(handle);
    }
    if(output->size()>2048)output->resize(2048);
}
REIMPL_REPLACE(0x140024400,Enumerate_Mod_Directories_CW);
}
