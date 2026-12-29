#include "game/application/development_session.hpp"
#include "game/io/file_class.hpp"
#include "game/simulation/work_profile.hpp"
#include "game/io/script_probe_scope.hpp"
#include "game/io/archive_manager.hpp"
#include "game/foundation/dynamic_array_stage.hpp"
#include "core/hook.hpp"
#include <windows.h>
#include <algorithm>
#include <cstring>
#include <limits>
#include <memory>
#include <mutex>
#include <stdexcept>
#include <string_view>

namespace engine::io {
namespace {
thread_local ScriptProbeScope* current = nullptr;
}
ScriptProbeScope::ScriptProbeScope(Pass scope) noexcept : previous(current), pass(scope) { current = this; }
ScriptProbeScope::~ScriptProbeScope() { current = previous; }
bool ScriptProbeScope::Tracks(const std::string& path) const noexcept {
    if (pass == Pass::CommandBar) return path.ends_with(".fx") || path.ends_with(".fxo");
    return path.ends_with(".lua") || path.ends_with(".lc");
}
unsigned long ScriptProbeScope::Lookup(const std::string& path) const {
    if (misses) {
        const auto found = misses->find(path);
        if (found != misses->end()) { ++hits; return found->second; }
    }
    return ERROR_SUCCESS;
}
void ScriptProbeScope::Remember(const std::string& path, unsigned long error) {
    if (error != ERROR_FILE_NOT_FOUND && error != ERROR_PATH_NOT_FOUND) return;
    try {
        if (!misses) misses.emplace();
        // Initial plan discovery can probe over 10,000 distinct paths in a large mod.
        const auto limit = pass == Pass::PlanDirectory ? 16384u : 1024u;
        if (misses->size() < limit) misses->emplace(path, error);
    } catch (const std::bad_alloc&) {
        // An optional optimization must not turn a missing file into a failure.
    }
}
void ScriptProbeScope::Invalidate() {
    for (auto* scope = this; scope; scope = scope->previous) {
        scope->misses.reset();
        scope->animations.reset();
    }
}
}

namespace {
constexpr int kLineBufferBytes=4096;
struct Roots {
    std::recursive_mutex Lock;
    DynamicVectorClass<std::string> Priority{},Fallback{};
    ~Roots(){foundation::Clear_Dynamic_Array(Priority);foundation::Clear_Dynamic_Array(Fallback);}
};
Roots& roots(){static Roots value;return value;}
struct Free {void operator()(void* p)const noexcept{foundation::Deallocate(p);}};
using Block=std::unique_ptr<std::uint8_t,Free>;
std::wstring wide_path(const std::string& path){
    if(path.size()>INT_MAX)throw std::length_error("File path");
    UINT page=CP_UTF8;DWORD flags=MB_ERR_INVALID_CHARS;
    int count=MultiByteToWideChar(page,flags,path.data(),static_cast<int>(path.size()),nullptr,0);
    if(!count){page=CP_ACP;flags=0;count=MultiByteToWideChar(page,flags,path.data(),static_cast<int>(path.size()),nullptr,0);}
    if(!count)return {};
    std::wstring result(count,L'\0');
    if(!MultiByteToWideChar(page,flags,path.data(),static_cast<int>(path.size()),result.data(),count))return {};
    return result;
}
}

bool engine::io::ScriptProbeScope::Animation_Missing(const std::string& path) {
    // Only skip disk opens for simple generated animation names. Other
    // encodings, aliases, incomplete enumerations and overlays use disk_open.
    const auto start = path.find_last_of("/\\") + 1;
    const auto size = path.size() - start;
    if (!path.ends_with(".ALA") || !size || size >= MAX_PATH || path.find('\0') != std::string::npos) return false;
    wchar_t file[MAX_PATH];
    for (std::size_t i=0; i<size; ++i) {
        const unsigned char c = path[start+i];
        if (c < 32 || c >= 127 || c == '~' || c == ':' || c == '?' || c == '*') return false;
        file[i] = c >= 'a' && c <= 'z' ? c - 'a' + 'A' : c;
    }
    try {
        if (!animations) animations.emplace();
        const auto prefix = path.substr(0, start);
        if (animations->size() >= 32 && !animations->contains(prefix)) return false;
        auto [position, inserted] = animations->try_emplace(prefix);
        auto& directory = position->second;
        if (inserted) {
            if (engine::development::Current().Enabled &&
                std::filesystem::exists(engine::development::Extended_Path(engine::development::Current().Root/"writes")))
                return false;
            auto pattern = wide_path(prefix + "*.ALA");
            if (pattern.empty()) return false;
            if (engine::development::Current().Enabled)
                pattern = engine::development::Extended_Path(pattern).native();
            WIN32_FIND_DATAW data{};
            HANDLE handle = FindFirstFileW(pattern.c_str(), &data);
            if (handle == INVALID_HANDLE_VALUE) {
                const auto err = GetLastError();
                directory.complete = err == ERROR_FILE_NOT_FOUND || err == ERROR_PATH_NOT_FOUND;
            } else {
                struct CloseSearch { HANDLE handle; ~CloseSearch() { FindClose(handle); } } close{handle};
                // Index once, even for large loose mod folders. If any name
                // needs Windows Unicode case folding, use normal opens instead.
                auto add = [&](const wchar_t* name) {
                    // Gameplay spawns search the same directories as the command
                    // bar. Count both long names and 8.3 aliases in every pass.
                    if (directory.names.size() >= 16384u) return false;
                    auto& key = directory.names.emplace_back(name);
                    for (auto& c : key) {
                        if (c >= 127) return false;
                        if (c >= L'a' && c <= L'z') c -= L'a' - L'A';
                    }
                    return true;
                };
                do {
                    if (!add(data.cFileName) || (data.cAlternateFileName[0] && !add(data.cAlternateFileName))) return false;
                } while (FindNextFileW(handle, &data));
                if (GetLastError() != ERROR_NO_MORE_FILES) return false;
                std::sort(directory.names.begin(), directory.names.end());
                directory.complete = true;
            }
        }
        if (!directory.complete) return false;
        return !std::binary_search(directory.names.begin(), directory.names.end(), std::wstring_view(file, size));
    } catch (const std::bad_alloc&) {
        return false;
    } catch (const std::filesystem::filesystem_error&) {
        return false;
    }
}

namespace {
HANDLE disk_open(const std::string& path,int access,bool append){
    auto* probes = engine::io::current;
    if (probes && access != FILE_ACCESS_READ) probes->Invalidate();
    if (probes && access == FILE_ACCESS_READ && path.ends_with(".ALA") && probes->Animation_Missing(path)) {
        SetLastError(ERROR_FILE_NOT_FOUND);
        return INVALID_HANDLE_VALUE;
    }
    const bool tracked = probes && access == FILE_ACCESS_READ && probes->Tracks(path);
    if (tracked) {
        if (const auto error = probes->Lookup(path)) {
            SetLastError(error);
            return INVALID_HANDLE_VALUE;
        }
    }
    auto name=wide_path(path);if(name.empty())return INVALID_HANDLE_VALUE;
    if(engine::development::Current().Enabled){
        const std::filesystem::path requested(name);
        const auto actual=access==FILE_ACCESS_READ?engine::development::Read_Path(requested):engine::development::Write_Path(requested);
        name=engine::development::Extended_Path(actual).native();
    }
    auto handle=CreateFileW(name.c_str(),access==FILE_ACCESS_READ?GENERIC_READ:GENERIC_WRITE,
        FILE_SHARE_READ,nullptr,access==FILE_ACCESS_READ?OPEN_EXISTING:(append?OPEN_ALWAYS:CREATE_ALWAYS),FILE_ATTRIBUTE_NORMAL,nullptr);
    if (tracked && handle == INVALID_HANDLE_VALUE) {
        const auto error = GetLastError();
        probes->Remember(path, error);
        SetLastError(error);
    }
    return handle;
}
bool disk_seek(HANDLE handle,std::uint32_t position){LARGE_INTEGER where;where.QuadPart=position;return SetFilePointerEx(handle,where,nullptr,FILE_BEGIN)!=FALSE;}
std::uint32_t disk_tell(HANDLE handle){LARGE_INTEGER zero{},position{};if(!SetFilePointerEx(handle,zero,&position,FILE_CURRENT)||position.QuadPart<0||position.QuadPart>=UINT32_MAX)return UINT32_MAX;return static_cast<std::uint32_t>(position.QuadPart);}
std::uint32_t disk_size(HANDLE handle){LARGE_INTEGER size{};if(!GetFileSizeEx(handle,&size)||size.QuadPart<0||size.QuadPart>=UINT32_MAX)return UINT32_MAX;return static_cast<std::uint32_t>(size.QuadPart);}
void add_root(DynamicVectorClass<std::string>& list,const std::string& path){
    if(path.empty())return;
    std::lock_guard guard(roots().Lock);foundation::DynamicArrayStage<std::string> stage;
    const auto count=static_cast<unsigned>(list.ActiveCount);stage.Prepare(list,count+1);
    stage.Storage.Vector[count]=path;stage.Storage.ActiveCount=static_cast<int>(count+1);stage.Commit(list);
}
}
DynamicVectorClass<std::string>& FileClass::Priority_Data_Roots(){return roots().Priority;}
DynamicVectorClass<std::string>& FileClass::Fallback_Data_Roots(){return roots().Fallback;}
std::vector<std::string> FileClass::Data_Roots_Snapshot(bool priority){
    std::lock_guard guard(roots().Lock);const auto& list=priority?roots().Priority:roots().Fallback;
    if(!list.ActiveCount)return {};return {list.Vector,list.Vector+list.ActiveCount};
}
void FileClass::Clear_Priority_Data_Roots(){std::lock_guard guard(roots().Lock);foundation::Clear_Dynamic_Array(roots().Priority);}
void FileClass::Clear_Fallback_Data_Roots(){std::lock_guard guard(roots().Lock);foundation::Clear_Dynamic_Array(roots().Fallback);}
FileClass::FileClass():Access(FILE_ACCESS_CLOSED),Handle(INVALID_HANDLE_VALUE),InArchive(false),ArchiveStream(kNoStream),Unicode(false),LineBuffer(nullptr),LinePos(0),LineBytes(0),CacheSize(0),Cache(nullptr),CacheDirty(nullptr),CacheStart(0),CacheUsed(0),Position(0){}
FileClass::FileClass(const char* name):FileClass(){if(name)Filename=name;}
FileClass::FileClass(const std::string& name):FileClass(){Filename=name;}
FileClass::~FileClass(){FileClass::Close();Reset();}
void FileClass::Reset(){
    if(Handle!=INVALID_HANDLE_VALUE)CloseHandle(Handle);
    if(ArchiveStream!=kNoStream)if(auto* manager=The_Archive_Manager())manager->Close_File(ArchiveStream);
    foundation::Deallocate(LineBuffer);LineBuffer=nullptr;foundation::Deallocate(Cache);Cache=nullptr;foundation::Deallocate(CacheDirty);CacheDirty=nullptr;
    Access=FILE_ACCESS_CLOSED;Handle=INVALID_HANDLE_VALUE;InArchive=false;ArchiveStream=kNoStream;Unicode=false;
    Filename.clear();LinePos=LineBytes=0;CacheSize=CacheStart=CacheUsed=Position=0;
}
bool FileClass::Open(int access,bool archive_only){return Open_Name(Filename.c_str(),access,archive_only,false);}
bool FileClass::Open_Name(const char* name,int access,bool archive_only,bool append){return name && Open_String(std::string(name),access,archive_only,append);}
bool FileClass::Open_String(const std::string& name,int access,bool archive_only,bool append){
    engine::simulation::Work_Profile::Span scope(engine::simulation::Work_Profile::Opens);
    if(name.empty()||static_cast<unsigned>(access)>1||Is_Open()||Access!=FILE_ACCESS_CLOSED)return false;
    std::string requested(name),resolved(name);
    if(!archive_only){
        if(access==FILE_ACCESS_READ)Search_Roots(requested,resolved,Priority_Data_Roots());
        if(Handle==INVALID_HANDLE_VALUE)Handle=disk_open(requested,access,append);
    }
    if(Handle==INVALID_HANDLE_VALUE){
        if(access!=FILE_ACCESS_READ)return false;
        if(auto* manager=The_Archive_Manager())ArchiveStream=manager->Open_File(requested);
        InArchive=ArchiveStream!=kNoStream;
        if(!InArchive && (archive_only||!Search_Roots(requested,resolved,Fallback_Data_Roots())))return false;
    }
    Access=access;Filename.swap(resolved);CacheStart=CacheUsed=Position=0;LinePos=LineBytes=0;
    if(CacheDirty)std::memset(CacheDirty,0,CacheSize);
    if(append && access==FILE_ACCESS_WRITE){const auto end=Size();if(end==UINT32_MAX || static_cast<std::uint32_t>(Seek(end,FILE_SEEK_SET))!=end){Close();return false;}}
    return true;
}
bool FileClass::Search_Roots(const std::string& name,std::string& found,DynamicVectorClass<std::string>& list){
    std::lock_guard guard(roots().Lock);std::size_t prefix=0;
    for(const char* candidate:{"./Data/",".\\Data\\","Data/","Data\\"}){const auto length=std::strlen(candidate);if(_strnicmp(name.c_str(),candidate,length)==0){prefix=length;break;}}
    if(!prefix)return false;
    for(int i=0;i<list.ActiveCount;++i){
        std::string path=list.Vector[i];if(!path.empty()&&path.back()!='\\'&&path.back()!='/')path+='\\';path+="Data\\";path+=name.substr(prefix);
        auto opened=disk_open(path,FILE_ACCESS_READ,false);if(opened==INVALID_HANDLE_VALUE)continue;
        try{found=path;}catch(...){CloseHandle(opened);throw;}Handle=opened;return true;
    }
    return false;
}
bool FileClass::Close(){
    if(Handle==INVALID_HANDLE_VALUE && ArchiveStream==kNoStream)return false;
    if(!Flush_Write_Cache())return false;
    bool ok=true;
    if(Handle!=INVALID_HANDLE_VALUE)ok=CloseHandle(Handle)!=FALSE;
    else if(auto* manager=The_Archive_Manager())ok=manager->Close_File(ArchiveStream);else ok=false;
    Handle=INVALID_HANDLE_VALUE;ArchiveStream=kNoStream;InArchive=false;Access=FILE_ACCESS_CLOSED;Unicode=false;
    foundation::Deallocate(LineBuffer);LineBuffer=nullptr;LinePos=LineBytes=0;
    foundation::Deallocate(Cache);Cache=nullptr;foundation::Deallocate(CacheDirty);CacheDirty=nullptr;CacheSize=CacheStart=CacheUsed=Position=0;
    return ok;
}
int FileClass::Read(void* output,std::uint32_t bytes){
    engine::simulation::Work_Profile::Span scope(engine::simulation::Work_Profile::Reads);
    if(Access!=FILE_ACCESS_READ || (!output&&bytes)||bytes>INT_MAX||!Is_Open())return -1;
    auto* out=static_cast<std::uint8_t*>(output);std::uint32_t copied=0;
    const int unit=Unicode?2:1;const auto consumed=LinePos*unit;
    if(LineBuffer && consumed<LineBytes){copied=(std::min)(bytes,static_cast<std::uint32_t>(LineBytes-consumed));if(copied)std::memcpy(out,LineBuffer+consumed,copied);
        // Arbitrary byte reads end line decoding and retain any remainder bytewise.
        if(Unicode){LinePos=consumed;Unicode=false;}LinePos+=static_cast<int>(copied);}
    if(copied==bytes)return static_cast<int>(copied);
    int result=-1;
    if(Handle!=INVALID_HANDLE_VALUE){DWORD read=0;if(ReadFile(Handle,out+copied,bytes-copied,&read,nullptr))result=static_cast<int>(read);}
    else if(auto* manager=The_Archive_Manager())result=static_cast<int>(manager->Read_File(ArchiveStream,out+copied,bytes-copied));
    return result<0?(copied?static_cast<int>(copied):-1):static_cast<int>(copied)+result;
}
bool FileClass::Flush_Write_Cache(){
    if(!Cache||Access!=FILE_ACCESS_WRITE)return !CacheUsed;
    if(Handle==INVALID_HANDLE_VALUE)return !CacheUsed;
    if(!CacheUsed)return disk_seek(Handle,Position);
    for(std::uint32_t i=0;i<CacheUsed;){
        if(!CacheDirty[i]){++i;continue;}const auto begin=i;while(i<CacheUsed && CacheDirty[i])++i;
        if(!disk_seek(Handle,CacheStart+begin))return false;
        for(auto cursor=begin;cursor<i;){DWORD written=0;if(!WriteFile(Handle,Cache+cursor,i-cursor,&written,nullptr)||!written)return false;std::memset(CacheDirty+cursor,0,written);cursor+=written;}
    }
    if(!disk_seek(Handle,Position))return false;CacheUsed=0;return true;
}
int FileClass::Write(const void* input,std::uint32_t bytes){
    if(Access!=FILE_ACCESS_WRITE || Handle==INVALID_HANDLE_VALUE||ArchiveStream!=kNoStream||(!input&&bytes)||bytes>INT_MAX)return -1;
    if(!bytes)return 0;
    if(Cache){
        if(std::uint64_t(Position)+bytes>=UINT32_MAX)return -1;
        if(Position<CacheStart || std::uint64_t(Position)-CacheStart+bytes>CacheSize){if(!Flush_Write_Cache())return -1;CacheStart=Position;}
        if(bytes<=CacheSize){const auto offset=Position-CacheStart;std::memcpy(Cache+offset,input,bytes);std::memset(CacheDirty+offset,1,bytes);Position+=bytes;CacheUsed=(std::max)(CacheUsed,offset+bytes);return static_cast<int>(bytes);}
        if(!disk_seek(Handle,Position))return -1;
    }
    DWORD written=0;if(!WriteFile(Handle,input,bytes,&written,nullptr))return -1;
    if(Cache){Position+=written;CacheStart=Position;}return static_cast<int>(written);
}
int FileClass::Seek(std::uint32_t offset,int origin){
    if(!Is_Open()||static_cast<unsigned>(origin)>FILE_SEEK_END)return -1;
    std::uint32_t current=Tell();if(current==UINT32_MAX)return -1;
    const std::int64_t target=origin==FILE_SEEK_SET?std::int64_t(offset):(origin==FILE_SEEK_CUR?std::int64_t(current):std::int64_t(Size()))+static_cast<std::int32_t>(offset);
    if(target<0||target>=UINT32_MAX)return -1;
    const auto position=static_cast<std::uint32_t>(target);
    if(Cache&&Access==FILE_ACCESS_WRITE){Position=position;}
    else if(Handle!=INVALID_HANDLE_VALUE){if(!disk_seek(Handle,position))return -1;}
    else {auto* manager=The_Archive_Manager();if(!manager||manager->Seek_File(ArchiveStream,position,FILE_SEEK_SET)!=position)return -1;}
    LinePos=LineBytes=0;return static_cast<int>(position);
}
std::uint32_t FileClass::Tell(){
    if(!Is_Open())return UINT32_MAX;if(Cache&&Access==FILE_ACCESS_WRITE)return Position;
    auto position=Handle!=INVALID_HANDLE_VALUE?disk_tell(Handle):(The_Archive_Manager()?The_Archive_Manager()->Seek_File(ArchiveStream,0,FILE_SEEK_CUR):UINT32_MAX);
    if(position!=UINT32_MAX && LineBuffer){const auto unread=LineBytes-LinePos*(Unicode?2:1);if(unread>0 && static_cast<std::uint32_t>(unread)<=position)position-=unread;}
    return position;
}
std::uint32_t FileClass::Size(){
    if(!Is_Open())return UINT32_MAX;auto size=Handle!=INVALID_HANDLE_VALUE?disk_size(Handle):(The_Archive_Manager()?The_Archive_Manager()->File_Size(ArchiveStream):UINT32_MAX);
    if(size!=UINT32_MAX && CacheUsed)size=(std::max)(size,CacheStart+CacheUsed);return size;
}
const char* FileClass::Get_Filename(){return Filename.c_str();}
bool FileClass::Is_Open(){return Handle!=INVALID_HANDLE_VALUE||(ArchiveStream!=kNoStream&&The_Archive_Manager()&&The_Archive_Manager()->File_Size(ArchiveStream)!=UINT32_MAX);}
std::uint64_t FileClass::Get_Date_Time(){FILETIME time{};if(Handle!=INVALID_HANDLE_VALUE && GetFileTime(Handle,nullptr,nullptr,&time))return (std::uint64_t(time.dwHighDateTime)<<32)|time.dwLowDateTime;return 0;}
void* FileClass::Get_OS_Handle(){if(Handle!=INVALID_HANDLE_VALUE)return Handle;return ArchiveStream!=kNoStream && The_Archive_Manager()?The_Archive_Manager()->File_Handle(ArchiveStream):INVALID_HANDLE_VALUE;}
void FileClass::Set_Write_Cache(std::uint32_t bytes){
    if(bytes>INT_MAX)throw std::length_error("File cache");
    Block data(bytes?static_cast<std::uint8_t*>(foundation::Allocate(bytes)):nullptr),dirty(bytes?static_cast<std::uint8_t*>(foundation::Allocate(bytes)):nullptr);
    if(bytes)std::memset(dirty.get(),0,bytes);if(!Flush_Write_Cache())throw std::runtime_error("File cache flush");
    const auto position=Is_Open()?Tell():0;foundation::Deallocate(Cache);foundation::Deallocate(CacheDirty);Cache=data.release();CacheDirty=dirty.release();CacheSize=bytes;CacheStart=Position=position;CacheUsed=0;
}
void FileClass::Set_Unicode(bool unicode){if(!LineBuffer)Unicode=unicode;}
bool FileClass::Read_Line(std::string& text){text.clear();return !Unicode && Read_Line_Internal(&text,nullptr);}
bool FileClass::Read_Line(std::wstring& text){text.clear();return Unicode && Read_Line_Internal(nullptr,&text);}
bool FileClass::Read_Line_Internal(std::string* narrow,std::wstring* wide){
    if(Access!=FILE_ACCESS_READ || (Unicode?!wide:!narrow))return false;
    const int unit=Unicode?2:1;const bool beginning=Tell()==0;bool first=beginning,got=false;
    if(!LineBuffer)LineBuffer=static_cast<char*>(foundation::Allocate(kLineBufferBytes));
    for(;;){
        if(LinePos*unit>=LineBytes){LinePos=LineBytes=0;const auto count=Read(LineBuffer,kLineBufferBytes);if(count<0)return false;if(!count)return got;LineBytes=count;}
        if(LinePos*unit+unit>LineBytes)return false;
        std::uint16_t value=static_cast<unsigned char>(LineBuffer[LinePos*unit]);if(Unicode)std::memcpy(&value,LineBuffer+LinePos*unit,2);++LinePos;
        if(first){first=false;if(Unicode && value==0xfeff)continue;}
        got=true;if(value=='\n')return true;if(value=='\r'||value==0)continue;
        if(Unicode)wide->push_back(static_cast<wchar_t>(value));else narrow->push_back(static_cast<char>(value));
    }
}
void FileClass::Add_Priority_Data_Root(const std::string& root){add_root(Priority_Data_Roots(),root);}
void FileClass::Add_Fallback_Data_Root(const std::string& root){add_root(Fallback_Data_Roots(),root);}

REIMPL_CONSTRUCTOR(0x140213010, FileClass);
REIMPL_CONSTRUCTOR(0x1402130d0, FileClass, const char*);
REIMPL_CONSTRUCTOR(0x1402131e0, FileClass, const std::string&);
REIMPL_DESTRUCTOR(0x1402132f0, FileClass);
REIMPL_DELETING_DESTRUCTOR(0x140214900, FileClass);
REIMPL_METHOD(0x140214150, FileClass, Reset);
REIMPL_METHOD(0x140213840, FileClass, Open);
REIMPL_METHOD(0x1402136f0, FileClass, Open_Name);
REIMPL_METHOD(0x1402134c0, FileClass, Open_String);
REIMPL_METHOD(0x140214550, FileClass, Search_Roots);
REIMPL_METHOD(0x1402138d0, FileClass, Close);
REIMPL_METHOD(0x1402139d0, FileClass, Read);
REIMPL_METHOD(0x140213ff0, FileClass, Flush_Write_Cache);
REIMPL_METHOD(0x140213a50, FileClass, Write);
REIMPL_METHOD(0x140213bd0, FileClass, Seek);
REIMPL_METHOD(0x140213d80, FileClass, Tell);
REIMPL_METHOD(0x140213db0, FileClass, Size);
REIMPL_METHOD(0x140213e00, FileClass, Get_Filename);
REIMPL_METHOD(0x140213e20, FileClass, Is_Open);
REIMPL_METHOD(0x140213e40, FileClass, Get_Date_Time);
REIMPL_METHOD(0x140213e90, FileClass, Get_OS_Handle);
REIMPL_METHOD(0x140213f90, FileClass, Set_Write_Cache);
REIMPL_METHOD(0x140213f70, FileClass, Set_Unicode);
REIMPL_METHOD_SIG(0x140213ee0, FileClass, Read_Line, bool (FileClass::*)(std::string&));
REIMPL_METHOD_SIG(0x140213f30, FileClass, Read_Line, bool (FileClass::*)(std::wstring&));
REIMPL_METHOD(0x1402141f0, FileClass, Read_Line_Internal);
REIMPL_REPLACE(0x140214110, FileClass::Add_Fallback_Data_Root);
REIMPL_REPLACE(0x140214130, FileClass::Add_Priority_Data_Root);
