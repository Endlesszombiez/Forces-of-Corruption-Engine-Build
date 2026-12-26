#include "game/io/verbose_log.hpp"
#include "game/application/development_session.hpp"
#include "logging.hpp"
#include "file_class.hpp"
#include "core/hook.hpp"
#include <windows.h>
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <limits>
#include <map>
#include <memory>
#include <mutex>
#include <set>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>
namespace engine::logging {
namespace {
struct Mutex_Handle {
    HANDLE Value;
    explicit Mutex_Handle(HANDLE value):Value(value){}
    ~Mutex_Handle(){if(Value)CloseHandle(Value);}
    Mutex_Handle(Mutex_Handle&& other)noexcept:Value(std::exchange(other.Value,nullptr)){}
    Mutex_Handle(const Mutex_Handle&)=delete;
    Mutex_Handle& operator=(const Mutex_Handle&)=delete;
};
struct State {
    std::recursive_mutex Lock;
    std::uint8_t First_Write=1,Enabled=1,Buffered=1,Timestamp=1,Random_History=0;
    std::string Filename;
    std::vector<Mutex_Handle> Mutexes;
    std::map<std::string,std::shared_ptr<FileClass>> Files;
    std::set<std::string> Formatted_Files;
    Output_Callback Callback=nullptr;
};
State& Get(){static State value;return value;}
// A redirected install-directory write enables overlay lookups for every
// asset. Keep ordinary engine logs inside the profile from the first open.
std::string Log_Path(const std::string& name){
    const auto& session=engine::development::Current();
    if(session.Installed && !std::filesystem::path(name).has_parent_path())
        return (session.Root/"logs"/name).string();
    return name;
}
void Truncate(const char* filename){
    const auto destination=engine::development::Write_Path(Log_Path(filename)).string();
    const auto handle=CreateFileA(destination.c_str(),GENERIC_WRITE,FILE_SHARE_READ,nullptr,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr);
    if(handle!=INVALID_HANDLE_VALUE)CloseHandle(handle);
}
void Write(State& state,const char* message){
    if(!message||!*message)return;
    verbose::Log("engine", "%s | %s", state.Filename.empty() ? "_LogFile.txt" : state.Filename.c_str(), message);
    if(!state.Enabled)return;
    if(state.First_Write){
        if(state.Filename.empty())state.Filename="_LogFile.txt";
        Set_Executable_Working_Directory();
        const auto mutex=engine::development::IPC_Name(state.Filename);
        auto handle=OpenMutexA(MUTEX_ALL_ACCESS,FALSE,mutex.c_str());
        if(!handle){
            SECURITY_ATTRIBUTES attributes{sizeof attributes,nullptr,FALSE};
            handle=CreateMutexA(&attributes,TRUE,mutex.c_str());
            if(!handle)return;
            // Retain the original first-writer mutex semantics, including no
            // wait/release. The owned handle lives until shutdown/process exit.
            Mutex_Handle owner(handle);
            state.Mutexes.push_back(std::move(owner));
            Truncate(state.Filename.c_str());
        }else{Mutex_Handle owner(handle);state.Mutexes.push_back(std::move(owner));}
    }
    auto found=state.Files.find(state.Filename);
    if(found==state.Files.end())found=state.Files.emplace(state.Filename,std::make_shared<FileClass>()).first;
    const auto retained=found->second;auto& file=*retained;
    bool opened=false;
    if(!file.Is_Open()){
        if(!file.Open_Name(Log_Path(state.Filename).c_str(),FILE_ACCESS_WRITE,false,true))return;
        opened=true;file.Set_Write_Cache(0x4000);
    }
    std::string output;
    if(state.Timestamp){
        SYSTEMTIME time;GetLocalTime(&time);char prefix[80];
        const int count=std::snprintf(prefix,sizeof prefix,"[0x%08x] %02d-%02d-%04d %02d:%02d:%02d,%03d|    ",
            static_cast<unsigned>(GetCurrentThreadId()),time.wMonth,time.wDay,time.wYear,time.wHour,time.wMinute,time.wSecond,time.wMilliseconds);
        if(count<0||static_cast<std::size_t>(count)>=sizeof prefix)throw std::runtime_error("Log timestamp formatting");
        output.assign(prefix,static_cast<std::size_t>(count));
    }
    for(const char* p=message;*p;++p){if(*p=='\n')output.push_back('\r');output.push_back(*p);}
    if(output.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error("Log output");
    const auto length=static_cast<std::uint32_t>(output.size());
    // Callback observes the exact non-NUL-terminated byte range before the write.
    // Recursive logging is allowed; the retained file and this call's buffer stay alive.
    if(state.Callback)state.Callback(output.data(),length);
    if(file.Is_Open()){
        state.First_Write=0;
        if(opened)file.Seek(0,FILE_SEEK_END);
        file.Write(output.data(),length);
        if(!state.Buffered)file.Flush_Write_Cache();
    }
}
struct Temporary_Target {
    State& Owner;std::string Filename;std::uint8_t Timestamp;
    Temporary_Target(State& owner,const char* filename):Owner(owner),Filename(owner.Filename),Timestamp(owner.Timestamp){owner.Filename=filename;owner.Timestamp=owner.Random_History==0;}
    ~Temporary_Target(){Owner.Filename.swap(Filename);Owner.Timestamp=Timestamp;}
};
}
Status Get_Status(){auto& s=Get();std::lock_guard guard(s.Lock);return {s.First_Write,s.Enabled,s.Buffered,s.Timestamp,s.Random_History,s.Filename,s.Files.size(),s.Formatted_Files.size()};}
void Set_Enabled(std::uint8_t enabled){auto& s=Get();std::lock_guard guard(s.Lock);s.Enabled=enabled;}
void Set_Buffered(std::uint8_t enabled){auto& s=Get();std::lock_guard guard(s.Lock);if(!enabled&&s.Buffered)for(auto& [name,file]:s.Files)if(file->Is_Open())file->Close();s.Buffered=enabled;}
void Set_Timestamp(std::uint8_t enabled){auto& s=Get();std::lock_guard guard(s.Lock);s.Timestamp=enabled;}
void Set_Random_History(std::uint8_t enabled){auto& s=Get();std::lock_guard guard(s.Lock);s.Random_History=enabled;}
std::uint8_t Random_History(){auto& s=Get();std::lock_guard guard(s.Lock);return s.Random_History;}
void Set_Output_Callback(Output_Callback callback){auto& s=Get();std::lock_guard guard(s.Lock);s.Callback=callback;}
void Set_Filename(const char* filename){auto& s=Get();std::lock_guard guard(s.Lock);s.Filename=filename?filename:"";s.First_Write=1;}
void Write_Debug(const char* message){auto& s=Get();std::lock_guard guard(s.Lock);Write(s,message);}
void Write_File_V(const char* filename,const char* format,std::va_list arguments){
    auto& s=Get();std::lock_guard guard(s.Lock);if(!s.Enabled||!filename||!format)return;
    if(s.Formatted_Files.insert(filename).second){Set_Executable_Working_Directory();Truncate(filename);}
    std::va_list copy;va_copy(copy,arguments);const int count=std::vsnprintf(nullptr,0,format,copy);va_end(copy);
    if(count<0)throw std::runtime_error("Log message formatting");
    std::vector<char> buffer(static_cast<std::size_t>(count)+1);
    va_copy(copy,arguments);const int written=std::vsnprintf(buffer.data(),buffer.size(),format,copy);va_end(copy);
    if(written!=count)throw std::runtime_error("Log message formatting");
    Temporary_Target target(s,filename);Write(s,buffer.data());
}
void Write_File(const char* filename,const char* format,...){std::va_list args;va_start(args,format);try{Write_File_V(filename,format,args);}catch(...){va_end(args);throw;}va_end(args);}
std::uint32_t Set_Executable_Working_Directory(){
    std::vector<wchar_t> path(260);
    for(;;){const DWORD count=GetModuleFileNameW(nullptr,path.data(),static_cast<DWORD>(path.size()));if(!count)return 0;
        if(count<path.size()){const auto slash=std::wstring_view(path.data(),count).find_last_of(L"\\/");if(slash==std::wstring_view::npos)return 0;path[slash]=0;return SetCurrentDirectoryW(path.data())!=FALSE;}
        if(path.size()>=32768)return 0;path.resize((std::min)(path.size()*2,std::size_t{32768}));}
}
int Initialize_Synchronization(){(void)Get();return 0;}
int Initialize_Files(){(void)Get();return 0;}
int Initialize_History(){(void)Get();return 0;}
void Close_Files(){auto& s=Get();std::lock_guard guard(s.Lock);for(auto& [name,file]:s.Files)if(file->Is_Open())file->Close();s.Files.clear();}
void Clear_History(){auto& s=Get();std::lock_guard guard(s.Lock);s.Formatted_Files.clear();}
void Shutdown(){auto& s=Get();std::lock_guard guard(s.Lock);Close_Files();s.Formatted_Files.clear();s.Mutexes.clear();s.Callback=nullptr;}
}
namespace leaf {
void Log_To_File_TZ(const char* filename,const char* format,...){std::va_list args;va_start(args,format);try{engine::logging::Write_File_V(filename,format,args);}catch(...){va_end(args);throw;}va_end(args);}
void Write_Debug_Log_TJ(const char* message){engine::logging::Write_Debug(message);}
void Set_File_Cache_Enabled_OE(std::uint8_t enabled){engine::logging::Set_Buffered(enabled);}
std::uint32_t Set_Executable_Working_Directory(){return engine::logging::Set_Executable_Working_Directory();}
void Destroy_Static_List_And_Vector_ADE(){engine::logging::Close_Files();}
void Destroy_Static_Critical_Section_ADE(){engine::logging::Shutdown();}
std::int32_t Initialize_Global_Large_Node_Table_LK(){return engine::logging::Initialize_Files();}
}
namespace leaf_fn {void Copy_Name_To_Global_Buffer(const char* name){engine::logging::Set_Filename(name);}}
REIMPL_REPLACE(0x140214a70,leaf::Log_To_File_TZ);
REIMPL_REPLACE(0x140214de0,leaf::Write_Debug_Log_TJ);
REIMPL_REPLACE(0x140215250,leaf::Set_File_Cache_Enabled_OE);
REIMPL_REPLACE(0x140215190,leaf::Set_Executable_Working_Directory);
REIMPL_REPLACE(0x140215160,leaf_fn::Copy_Name_To_Global_Buffer);
REIMPL_REPLACE(0x140014c20,engine::logging::Initialize_Synchronization);
REIMPL_REPLACE(0x140014c50,leaf::Initialize_Global_Large_Node_Table_LK);
REIMPL_REPLACE(0x140014cd0,engine::logging::Initialize_History);
REIMPL_REPLACE(0x1407ed410,leaf::Destroy_Static_Critical_Section_ADE);
REIMPL_REPLACE(0x1407ed420,leaf::Destroy_Static_List_And_Vector_ADE);
REIMPL_REPLACE(0x1407ed490,engine::logging::Clear_History);
