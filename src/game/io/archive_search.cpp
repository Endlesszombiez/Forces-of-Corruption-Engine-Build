#include "game/io/content.hpp"
#include "game/foundation/memory.hpp"
#include "core/hook.hpp"
#include <algorithm>
#include <cstring>
#include <memory>
#include <mutex>
#include <stdexcept>
#include <system_error>
#include <unordered_map>
#include <unordered_set>

namespace engine_io {
namespace detail {
std::wstring Wide_Path(const std::string& path) {
    if(path.empty())return {};
    if(path.size()>INT_MAX)throw std::length_error("Content path");
    UINT page=CP_UTF8;DWORD flags=MB_ERR_INVALID_CHARS;
    int length=MultiByteToWideChar(page,flags,path.data(),static_cast<int>(path.size()),nullptr,0);
    if(!length){page=CP_ACP;flags=0;length=MultiByteToWideChar(page,flags,path.data(),static_cast<int>(path.size()),nullptr,0);}
    if(!length)throw std::system_error(GetLastError(),std::system_category(),"Content path conversion");
    std::wstring out(length,L'\0');
    if(!MultiByteToWideChar(page,flags,path.data(),static_cast<int>(path.size()),out.data(),length))
        throw std::system_error(GetLastError(),std::system_category(),"Content path conversion");
    return out;
}
std::string Utf8_Path(const std::wstring& path) {
    if(path.empty())return {};
    if(path.size()>INT_MAX)throw std::length_error("Content path");
    const auto length=WideCharToMultiByte(CP_UTF8,WC_ERR_INVALID_CHARS,path.data(),static_cast<int>(path.size()),nullptr,0,nullptr,nullptr);
    if(!length)throw std::system_error(GetLastError(),std::system_category(),"Content path conversion");
    std::string out(length,'\0');
    if(!WideCharToMultiByte(CP_UTF8,WC_ERR_INVALID_CHARS,path.data(),static_cast<int>(path.size()),out.data(),length,nullptr,nullptr))
        throw std::system_error(GetLastError(),std::system_category(),"Content path conversion");
    return out;
}
}
std::string Join_Content_Path(const std::string& root,const std::string& name) {
    if(root.empty()||(!name.empty()&&(name.front()=='/'||name.front()=='\\'))||(name.size()>1&&name[1]==':'))return name;
    std::string path=root;if(path.back()!='/'&&path.back()!='\\')path+='\\';return path+name;
}
namespace {
unsigned char upper(unsigned char c)noexcept{return c>='a'&&c<='z'?c-32:c;}
struct Search {
    ArchiveManagerClass* Manager;
    std::vector<WIN32_FIND_DATAA> Entries;
    std::size_t Next=0;
    explicit Search(ArchiveManagerClass* manager):Manager(manager){}
    static void* operator new(std::size_t bytes){return foundation::Allocate(bytes);}
    static void operator delete(void* p)noexcept{foundation::Deallocate(p);}
};
struct Searches {
    std::mutex Lock;
    std::unordered_map<void*,std::unique_ptr<Search>> Live;
};
Searches& searches(){static Searches owner;return owner;}
struct FindHandle {
    HANDLE Value;
    ~FindHandle(){if(Value!=INVALID_HANDLE_VALUE)FindClose(Value);}
};
void set_name(WIN32_FIND_DATAA& out,const std::string& name) {
    if(name.size()>=sizeof(out.cFileName))throw std::length_error("Search filename exceeds engine find record");
    std::memcpy(out.cFileName,name.c_str(),name.size()+1);
}
void add_disk(Search& state,const std::string& directory,std::string_view pattern,std::unordered_set<std::string>& seen) {
    const auto query=detail::Wide_Path(Join_Content_Path(directory,"*"));
    WIN32_FIND_DATAW data{};FindHandle handle{FindFirstFileW(query.c_str(),&data)};
    if(handle.Value==INVALID_HANDLE_VALUE){
        const auto error=GetLastError();if(error==ERROR_FILE_NOT_FOUND||error==ERROR_PATH_NOT_FOUND||error==ERROR_INVALID_NAME)return;
        throw std::system_error(error,std::system_category(),"Content directory search");
    }
    do {
        const auto name=detail::Utf8_Path(data.cFileName);
        if(name=="."||name==".."||!Wildcard_Match(pattern,name))continue;
        if(!seen.insert(Normalize_Archive_Path(name)).second)continue;
        WIN32_FIND_DATAA out{};out.dwFileAttributes=data.dwFileAttributes;
        out.ftCreationTime=data.ftCreationTime;out.ftLastAccessTime=data.ftLastAccessTime;out.ftLastWriteTime=data.ftLastWriteTime;
        out.nFileSizeHigh=data.nFileSizeHigh;out.nFileSizeLow=data.nFileSizeLow;
        out.dwReserved0=data.dwReserved0;out.dwReserved1=data.dwReserved1;set_name(out,name);
        const auto alternate=detail::Utf8_Path(data.cAlternateFileName);
        if(alternate.size()<sizeof(out.cAlternateFileName))std::memcpy(out.cAlternateFileName,alternate.c_str(),alternate.size()+1);
        state.Entries.push_back(out);
    }while(FindNextFileW(handle.Value,&data));
    if(GetLastError()!=ERROR_NO_MORE_FILES)throw std::system_error(GetLastError(),std::system_category(),"Content directory search");
}
}
bool Wildcard_Match(std::string_view pattern,std::string_view name)noexcept {
    if(pattern=="*.*")pattern="*";
    std::size_t p=0,n=0,star=std::string_view::npos,retry=0;
    while(n<name.size()){
        if(p<pattern.size()&&(pattern[p]=='?'||upper(pattern[p])==upper(name[n]))){++p;++n;}
        else if(p<pattern.size()&&pattern[p]=='*'){star=p++;retry=n;}
        else if(star!=std::string_view::npos){p=star+1;n=++retry;}
        else return false;
    }
    while(p<pattern.size()&&pattern[p]=='*')++p;
    return p==pattern.size();
}
void* Find_First(ArchiveManagerClass& manager,const char* pattern,WIN32_FIND_DATAA* output) {
    const auto priority=FileClass::Data_Roots_Snapshot(true), fallback=FileClass::Data_Roots_Snapshot(false);
    return Find_First_With_Roots(manager,pattern,output,priority,fallback);
}
void* Find_First_With_Roots(ArchiveManagerClass& manager,const char* pattern,WIN32_FIND_DATAA* output,
                            std::span<const std::string> priority,std::span<const std::string> fallback) {
    static_assert(sizeof(WIN32_FIND_DATAA)==0x140);
    if(!pattern||!*pattern||!output)return INVALID_HANDLE_VALUE;
    std::string input(pattern);std::replace(input.begin(),input.end(),'/','\\');
    const auto slash=input.find_last_of('\\');
    const auto disk_directory=slash==std::string::npos?std::string():input.substr(0,slash+1);
    const auto mask=slash==std::string::npos?input:input.substr(slash+1);
    if(mask.empty())return INVALID_HANDLE_VALUE;
    const auto normalized=Normalize_Archive_Path(input);
    const auto split=normalized.find_last_of('\\');
    const auto directory=split==std::string::npos?std::string():normalized.substr(0,split+1);
    auto state=std::make_unique<Search>(&manager);std::unordered_set<std::string> seen;
    const auto root_search=[&](bool use_priority){
        if(!directory.starts_with("DATA\\"))return;
        for(const auto& root:(use_priority?priority:fallback))add_disk(*state,Join_Content_Path(root,directory),mask,seen);
    };
    root_search(true);add_disk(*state,disk_directory,mask,seen);
    for(const auto& member:manager.Snapshot_Members()){
        const auto key=Normalize_Archive_Path(member.Name);
        if(!key.starts_with(directory)||key.size()==directory.size())continue;
        const auto rest=key.substr(directory.size());const auto separator=rest.find('\\');
        const bool folder=separator!=std::string::npos;const auto name=folder?rest.substr(0,separator):rest;
        if(name.empty()||!Wildcard_Match(mask,name)||!seen.insert(name).second)continue;
        WIN32_FIND_DATAA out{};out.dwFileAttributes=folder?FILE_ATTRIBUTE_DIRECTORY:FILE_ATTRIBUTE_ARCHIVE;
        out.nFileSizeLow=folder?0:member.Size;set_name(out,name);state->Entries.push_back(out);
    }
    root_search(false);
    if(state->Entries.empty())return INVALID_HANDLE_VALUE;
    auto& owner=searches();std::lock_guard guard(owner.Lock);
    auto* handle=state.get();const auto first=state->Entries[0];state->Next=1;
    owner.Live.emplace(handle,std::move(state));*output=first;return handle;
}
bool Find_Next(ArchiveManagerClass* manager,void* handle,WIN32_FIND_DATAA* output) {
    if(!output)return false;
    auto& owner=searches();std::lock_guard guard(owner.Lock);const auto it=owner.Live.find(handle);
    if(it==owner.Live.end()||(manager&&it->second->Manager!=manager)||it->second->Next>=it->second->Entries.size())return false;
    *output=it->second->Entries[it->second->Next++];return true;
}
bool Close_Search(void* manager,void* handle) {
    auto& owner=searches();std::lock_guard guard(owner.Lock);const auto it=owner.Live.find(handle);
    if(it==owner.Live.end()||(manager&&it->second->Manager!=manager))return false;
    owner.Live.erase(it);return true;
}
void* Destroy_Search(void* handle,std::uint64_t flags) {
    auto& owner=searches();std::lock_guard guard(owner.Lock);const auto it=owner.Live.find(handle);
    if(it!=owner.Live.end()){
        if(!(flags&1)){auto* storage=it->second.release();storage->~Search();}
        owner.Live.erase(it);
    }
    return handle;
}
}
namespace leaf {
void* Find_First_Archive_File_UL(void* self,const char* pattern,void* data){return self?engine_io::Find_First(*static_cast<ArchiveManagerClass*>(self),pattern,static_cast<WIN32_FIND_DATAA*>(data)):INVALID_HANDLE_VALUE;}
bool Find_Next_Archive_Or_Disk_File_UO(void* self,void* search,void* data){return engine_io::Find_Next(static_cast<ArchiveManagerClass*>(self),search,static_cast<WIN32_FIND_DATAA*>(data));}
void* Destroy_Record98_JK(void* search,std::uint64_t flags){return engine_io::Destroy_Search(search,flags);}
std::uint32_t Match_Filename_Wildcard_TU(const void* pattern,const void* filename){
    if(!pattern||!filename)return 0;
    const auto& mask=*static_cast<const std::string*>(pattern);const auto& path=*static_cast<const std::string*>(filename);
    const auto slash=path.find_last_of("/\\");return engine_io::Wildcard_Match(mask,slash==std::string::npos?std::string_view(path):std::string_view(path).substr(slash+1));
}
}
bool Close_Find_Object(void* manager,void* search){return engine_io::Close_Search(static_cast<ArchiveManagerClass*>(manager),search);}
REIMPL_REPLACE(0x140217e80,leaf::Find_First_Archive_File_UL);
REIMPL_REPLACE(0x140218e40,leaf::Find_Next_Archive_Or_Disk_File_UO);
REIMPL_REPLACE(0x1402199d0,Close_Find_Object);
REIMPL_REPLACE(0x14021b730,leaf::Destroy_Record98_JK);
REIMPL_REPLACE(0x14021b8c0,leaf::Match_Filename_Wildcard_TU);
