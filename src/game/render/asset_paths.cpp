#include "game/render/asset_paths.hpp"
#include "game/io/file_class.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_tg/leaf_api_tg.hpp"
#include "core/hook.hpp"
#include <cstring>
#include <mutex>
#include <new>
namespace engine::graphics {
namespace {
struct Path {std::string Text;Path* Next=nullptr;explicit Path(const char* text):Text(text){}};
struct Paths {
    std::mutex Lock;Path* First=nullptr;Path* Last=nullptr;
    void Clear() noexcept {while(First){auto* p=First;First=p->Next;p->~Path();foundation::Deallocate(p);}Last=nullptr;}
    ~Paths(){Clear();}
};
Paths& Storage(){static Paths paths;return paths;}
}
std::string Texture_DDS_Path(const char* name){std::string path(name);const auto start=path.find_first_not_of('.');const auto dot=start==std::string::npos?std::string::npos:path.find('.',start);if(dot!=std::string::npos)path.resize(dot);return path+".dds";}
void Add_Asset_Search_Path(const char* text) {
    void* memory=foundation::Allocate(sizeof(Path));Path* path;
    try {path=new(memory) Path(text);}catch(...){foundation::Deallocate(memory);throw;}
    auto& paths=Storage();std::lock_guard guard(paths.Lock);
    if(paths.Last)paths.Last->Next=path;else paths.First=path;paths.Last=path;
}
void Clear_Asset_Search_Paths() noexcept {auto& paths=Storage();std::lock_guard guard(paths.Lock);paths.Clear();}
std::string Asset_Basename(const char* path) {
    // Recovered helper truncates to1023 bytes, strips every dot suffix after
    // the final slash, then lowercases the basename in the engine's ASCII names.
    std::string name(path,std::char_traits<char>::length(path));if(name.size()>1023)name.resize(1023);
    std::size_t start=0,end=name.size();
    for(auto i=name.size();i>0;--i){const char c=name[i-1];if(c=='.')end=i-1;else if(c=='/' || c=='\\'){start=i;break;}}
    name=name.substr(start,end-start);for(auto& c:name)if(c>='A' && c<='Z')c=static_cast<char>(c-'A'+'a');return name;
}
bool Resolve_Asset_Path(const char* original,std::string& path,std::string& name) {
    const std::string source(original);const auto slash=source.find_last_of('\\');const auto basename=slash==std::string::npos?source:source.substr(slash+1);
    auto& paths=Storage();std::lock_guard guard(paths.Lock);auto* next=paths.First;
    for(;;){FileClass file(path);if(file.Open(FILE_ACCESS_READ,false)){file.Close();name=Asset_Basename(path.c_str());return true;}
        file.Close();if(!next)return false;path=next->Text+basename;next=next->Next;}
}
}
char* leaf::Normalize_Asset_Basename_BY(char* destination,const char* path){const auto name=engine::graphics::Asset_Basename(path);std::memmove(destination,name.c_str(),name.size()+1);return destination;}
REIMPL_REPLACE(0x140143740,leaf::Normalize_Asset_Basename_BY);
namespace leaf {
std::uint32_t Resolve_Asset_Path_KO(const char* original,char* path,char* normalized){std::string candidate(path),name;const bool found=engine::graphics::Resolve_Asset_Path(original,candidate,name);std::memmove(path,candidate.c_str(),candidate.size()+1);if(found)std::memmove(normalized,name.c_str(),name.size()+1);return found?1u:0u;}
REIMPL_REPLACE(0x14013f450,leaf::Resolve_Asset_Path_KO);
void Append_Global_String_TG(const char* text){engine::graphics::Add_Asset_Search_Path(text);}
REIMPL_REPLACE(0x14013e5f0,leaf::Append_Global_String_TG);
}
REIMPL_REPLACE(0x14013e700,engine::graphics::Clear_Asset_Search_Paths);
REIMPL_REPLACE(0x1407eb040,engine::graphics::Clear_Asset_Search_Paths);
namespace engine::graphics {void Initialize_Asset_Search_Lifetime(){(void)Storage();}}
REIMPL_REPLACE(0x1400138d0,engine::graphics::Initialize_Asset_Search_Lifetime);
