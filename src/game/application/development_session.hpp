#pragma once
#include "game/io/verbose_log.hpp"
#include <Windows.h>
#include <filesystem>
#include <string>
#include <stdexcept>
#include <cstdint>
#include <cstring>
#include <atomic>
#include <cerrno>
#include <cstdio>
#include <cstdlib>

// Per-process runtime policy for private probes and persistent FoC installs.
namespace engine::development {
struct Session {
    bool Enabled=false,Background=false,Installed=false;
    std::string ID;
    std::filesystem::path Root;
    unsigned Port=0;
    HANDLE Port_Lease=nullptr,Runtime_Lease=INVALID_HANDLE_VALUE;
    ~Session(){if(Port_Lease)CloseHandle(Port_Lease);if(Runtime_Lease!=INVALID_HANDLE_VALUE)CloseHandle(Runtime_Lease);}
};
inline Session& Current(){static Session session;return session;}
inline bool Background(){return Current().Enabled&&Current().Background;}

// Finite first-occurrence diagnostics for probes and opt-in session logs. Records establish code
// boundaries, never UI, rendering, message causation or gameplay acceptance.
enum class Startup_Phase : unsigned {
    RunGameEntered,
    WindowCreateBegin,
    WindowCreated,
    ResourcesBegin,
    ResourcesReturnedTrue,
    PresentationBegin,
    PresentationReturned,
    LoopEntered,
    CameraStageBegin,
    CameraStageReturned,
    PumpBegin,
    PumpReturned,
    MainMenuEntered,
    MainMenuBackgroundReturned,
    MainMenuDialogBegin,
    MainMenuDialogReturned,
    MainMenuPublished,
    RenderEntered,
    RenderUIReady,
    RenderFrameBegun,
    RenderMovieStageBegin,
    RenderMovieStageReturned,
    RenderEndSceneReturned,
    RenderPacingReturned,
    NullBeforeIME,
    NullAfterIME,
    CloseBeforeIME,
    CloseAfterIME,
    CloseLifecycleHandled,
    EscapeBeforeIME,
    EscapeAfterIME,
    ShutdownBegin,
    ShutdownReturned,
    PresentBegin,
    PresentReturned,
    PresentNonFailure,
    EscapeHandlerEntered,
    EscapeEarlySplashBranch,
    EscapeEarlyMovieBranch,
    EscapeMovieStopReturned,
    EscapeMenuDialogBranch,
    EscapeGUIConsumed,
    EscapeQuitAssigned,
    EscapeInputDisabled,
    QuitLoopEnded,
    Count
};
inline void Trace_Startup_Phase(Startup_Phase phase) noexcept {
    if(!Background() && !verbose::Enabled())return;
    constexpr const char* labels[]={
        "RunGameEntered",
        "WindowCreateBegin",
        "WindowCreated",
        "ResourcesBegin",
        "ResourcesReturnedTrue",
        "PresentationBegin",
        "PresentationReturned",
        "LoopEntered",
        "CameraStageBegin",
        "CameraStageReturned",
        "PumpBegin",
        "PumpReturned",
        "MainMenuEntered",
        "MainMenuBackgroundReturned",
        "MainMenuDialogBegin",
        "MainMenuDialogReturned",
        "MainMenuPublished",
        "RenderEntered",
        "RenderUIReady",
        "RenderFrameBegun",
        "RenderMovieStageBegin",
        "RenderMovieStageReturned",
        "RenderEndSceneReturned",
        "RenderPacingReturned",
        "NullBeforeIME",
        "NullAfterIME",
        "CloseBeforeIME",
        "CloseAfterIME",
        "CloseLifecycleHandled",
        "EscapeBeforeIME",
        "EscapeAfterIME",
        "ShutdownBegin",
        "ShutdownReturned",
        "PresentBegin",
        "PresentReturned",
        "PresentNonFailure",
        "EscapeHandlerEntered",
        "EscapeEarlySplashBranch",
        "EscapeEarlyMovieBranch",
        "EscapeMovieStopReturned",
        "EscapeMenuDialogBranch",
        "EscapeGUIConsumed",
        "EscapeQuitAssigned",
        "EscapeInputDisabled",
        "QuitLoopEnded"
    };
    static_assert(sizeof(labels)/sizeof(labels[0])==static_cast<unsigned>(Startup_Phase::Count));
    static_assert(static_cast<unsigned>(Startup_Phase::Count)<=64);
    const unsigned index=static_cast<unsigned>(phase);
    if(index>=static_cast<unsigned>(Startup_Phase::Count))return;
    static_assert(std::atomic<std::uint64_t>::is_always_lock_free);
    static std::atomic<std::uint64_t> seen{0};
    const std::uint64_t bit=std::uint64_t{1}<<index;
    if (seen.load(std::memory_order_relaxed) & bit) return;
    if((seen.fetch_or(bit,std::memory_order_relaxed)&bit)==0){
        verbose::Log("phase", "%s", labels[index]);
        if (!Background()) return;
        const DWORD saved_error=GetLastError();const int saved_errno=errno;
        unsigned long saved_doserrno=0;(void)_get_doserrno(&saved_doserrno);
        const auto ticks=GetTickCount64();const auto thread=GetCurrentThreadId();
        std::fprintf(stderr,"Development phase: tick_ms=%llu tid=%lu phase=%s\n",
            static_cast<unsigned long long>(ticks),static_cast<unsigned long>(thread),labels[index]);
        std::fflush(stderr);
        (void)_set_doserrno(saved_doserrno);errno=saved_errno;SetLastError(saved_error);
    }
}

// The anonymous ABY stage logger supplies trusted literal labels. Emit at
// most64 completed-stage samples, clipping label text to96 bytes. This is not
// a stage-entry marker or a guarantee that the following stage completed.
inline void Trace_Startup_Stage(const char* label) noexcept {
    if (!label) return;
    verbose::Log("startup", "%.96s", label);
    if (!Background()) return;
    const DWORD saved_error=GetLastError();const int saved_errno=errno;
    unsigned long saved_doserrno=0;(void)_get_doserrno(&saved_doserrno);
    const auto restore=[&]() noexcept {(void)_set_doserrno(saved_doserrno);errno=saved_errno;SetLastError(saved_error);};
    static std::atomic<unsigned> emitted{0};
    unsigned index=emitted.load(std::memory_order_relaxed);
    do {if(index>=64){restore();return;}}
    while(!emitted.compare_exchange_weak(index,index+1,std::memory_order_relaxed));
    unsigned length=0;while(length<96&&label[length])++length;
    const auto ticks=GetTickCount64();const auto thread=GetCurrentThreadId();
    std::fprintf(stderr,"Development stage: tick_ms=%llu tid=%lu index=%u label=%.*s\n",
        static_cast<unsigned long long>(ticks),static_cast<unsigned long>(thread),index,
        static_cast<int>(length),label);
    std::fflush(stderr);restore();
}
// First actual presentation return bits, distinct from the nonfailure marker.
// S_PRESENT_OCCLUDED is nonnegative but is not proof of displayed pixels.
inline void Trace_Startup_Present_Status(std::int32_t status) noexcept {
    if(!Current().Enabled||!Current().Background)return;
    const DWORD saved_error=GetLastError();const int saved_errno=errno;
    unsigned long saved_doserrno=0;(void)_get_doserrno(&saved_doserrno);
    const auto restore=[&]() noexcept {(void)_set_doserrno(saved_doserrno);errno=saved_errno;SetLastError(saved_error);};
    static std::atomic_flag emitted=ATOMIC_FLAG_INIT;
    if(!emitted.test_and_set(std::memory_order_relaxed)){
        const auto ticks=GetTickCount64();const auto thread=GetCurrentThreadId();
        std::fprintf(stderr,"Development present: tick_ms=%llu tid=%lu hresult=0x%08lx\n",
            static_cast<unsigned long long>(ticks),static_cast<unsigned long>(thread),
            static_cast<unsigned long>(static_cast<std::uint32_t>(status)));
        std::fflush(stderr);
    }
    restore();
}
inline UINT Window_Position_Flags(UINT flags){return Background()?((flags&~SWP_SHOWWINDOW)|SWP_NOACTIVATE|SWP_NOZORDER):flags;}
inline LONG Window_Style(LONG style){return Background()?(style&~static_cast<LONG>(WS_VISIBLE)):style;}
inline std::string Environment(const char* name){
    const auto size=GetEnvironmentVariableA(name,nullptr,0);if(!size)return {};
    std::string value(size,'\0');const auto read=GetEnvironmentVariableA(name,value.data(),size);
    if(!read||read>=size)throw std::runtime_error("Development environment changed during initialization");
    value.resize(read);return value;
}
inline std::string IPC_Name(const std::string& name){
    if(!Current().Enabled)return name;
    // Object-manager names cannot contain filesystem separators.
    std::uint64_t hash=14695981039346656037ULL;
    for(const unsigned char c:name){hash^=c;hash*=1099511628211ULL;}
    return "Local\\EAWDev-"+Current().ID+"-"+std::to_string(hash);
}
inline bool Within(const std::filesystem::path& path,const std::filesystem::path& root){
    auto p=path.begin();for(auto r=root.begin();r!=root.end();++r,++p)
        if(p==path.end()||_wcsicmp(p->c_str(),r->c_str())!=0)return false;
    return true;
}
// Native Win32 IO must keep extended-length paths for nested session overlays.
inline std::filesystem::path Extended_Path(const std::filesystem::path& path){
    auto absolute=std::filesystem::absolute(path).lexically_normal();absolute.make_preferred();
    const auto& text=absolute.native();
    if(text.starts_with(LR"(\\?\)"))return absolute;
    if(text.starts_with(LR"(\\)"))return std::filesystem::path(std::wstring(LR"(\\?\UNC\)")+text.substr(2));
    return std::filesystem::path(std::wstring(LR"(\\?\)")+text);
}
inline std::filesystem::path Write_Path(const std::filesystem::path& requested,bool create=true){
    auto& s=Current();if(!s.Enabled)return requested;
    const auto absolute=std::filesystem::weakly_canonical(std::filesystem::absolute(requested));
    if(Within(absolute,s.Root))return absolute;
    // Keep absolute external destinations out of shared assets/user directories.
    auto drive=absolute.root_name().wstring();for(auto& c:drive)if(c==L':'||c==L'\\'||c==L'/')c=L'_';
    const auto result=(s.Root/"writes"/drive/absolute.relative_path()).lexically_normal();
    if(!Within(result,s.Root))throw std::runtime_error("Development write escaped session");
    if(create)std::filesystem::create_directories(Extended_Path(result.parent_path()));return result;
}
inline std::filesystem::path Read_Path(const std::filesystem::path& requested){
    auto& s=Current();if(!s.Enabled)return requested;
    // Fresh sessions have no external write overlay. Avoid canonicalizing every
    // asset probe (including absent cursor frames) until an overlay can exist.
    // Writes still canonicalize junctions before creating this directory; once
    // present, retain the same canonical overlay lookup and read fallback.
    if(!std::filesystem::exists(Extended_Path(s.Root/"writes")))return requested;
    const auto mapped=Write_Path(requested,false);
    return std::filesystem::exists(Extended_Path(mapped))?mapped:requested;
}
inline std::string Registry_Key(const char* key,bool current_user){
    if(!Current().Enabled||!current_user)return key;
    constexpr char prefix[]="Software\\Petroglyph";
    if(_strnicmp(key,prefix,sizeof(prefix)-1)!=0 || (key[sizeof(prefix)-1] && key[sizeof(prefix)-1]!='\\'))return key;
    return "Software\\Petroglyph\\DevelopmentSessions\\"+Current().ID+"\\"+key;
}
struct Mapping { HANDLE Handle=nullptr,Mutex=nullptr;void* View=nullptr; };
inline void Close_Mapping(Mapping& value){
    if(value.View)UnmapViewOfFile(value.View);
    if(value.Handle)CloseHandle(value.Handle);
    if(value.Mutex && value.Mutex!=INVALID_HANDLE_VALUE)CloseHandle(value.Mutex);
    value={};
}
inline bool Create_Mapping(const char* name,Mapping& out,std::uint32_t bytes){
    if(!name||out.View||bytes>UINT32_MAX-0x18)return false;
    Mapping staged;
    const auto mapping=IPC_Name(std::string("mapping:")+name),mutex=IPC_Name(std::string("mapping-lock:")+name);
    staged.Handle=CreateFileMappingA(INVALID_HANDLE_VALUE,nullptr,PAGE_READWRITE,0,bytes+0x18,mapping.c_str());
    const auto existing=GetLastError()==ERROR_ALREADY_EXISTS;
    if(!staged.Handle)return false;
    staged.View=MapViewOfFile(staged.Handle,FILE_MAP_WRITE,0,0,static_cast<SIZE_T>(bytes)+0x18);
    if(!staged.View){Close_Mapping(staged);return false;}
    staged.Mutex=CreateMutexA(nullptr,FALSE,mutex.c_str());
    if(!staged.Mutex){Close_Mapping(staged);return false;}
    const auto wait=WaitForSingleObject(staged.Mutex,0);
    if(wait!=WAIT_OBJECT_0 && wait!=WAIT_ABANDONED){Close_Mapping(staged);return false;}
    if(existing && *static_cast<std::uint32_t*>(staged.View)!=bytes){ReleaseMutex(staged.Mutex);Close_Mapping(staged);return false;}
    if(!existing){auto* header=static_cast<std::uint32_t*>(staged.View);header[0]=bytes;for(int i=1;i!=6;++i)header[i]=0;}
    ReleaseMutex(staged.Mutex);out=staged;return true;
}
inline bool Copy_Mapping(const char* name,const Mapping& source,Mapping& destination){
    if(!source.View||destination.View)return false;
    const auto wait=WaitForSingleObject(source.Mutex,0);
    if(wait!=WAIT_OBJECT_0 && wait!=WAIT_ABANDONED)return false;
    Mapping staged;const auto bytes=*static_cast<const std::uint32_t*>(source.View);
    try {
        if(!Create_Mapping(name,staged,bytes)){ReleaseMutex(source.Mutex);return false;}
        const auto locked=WaitForSingleObject(staged.Mutex,0);
        if(locked!=WAIT_OBJECT_0 && locked!=WAIT_ABANDONED){Close_Mapping(staged);ReleaseMutex(source.Mutex);return false;}
        std::memmove(staged.View,source.View,static_cast<SIZE_T>(bytes)+0x18);
        ReleaseMutex(staged.Mutex);ReleaseMutex(source.Mutex);destination=staged;return true;
    }catch(...){Close_Mapping(staged);ReleaseMutex(source.Mutex);throw;}
}
// Both launch modes use the same isolated I/O, IPC and network policy.
inline void Open_Session(const std::filesystem::path& destination,const std::string& identity,
                         unsigned number,bool background){
    auto& s=Current();if(s.Enabled)throw std::runtime_error("Engine session already initialized");
    const auto lease=CreateMutexA(nullptr,FALSE,("Local\\EAWDevPorts-"+std::to_string(number)).c_str());
    const auto error=GetLastError();if(!lease)throw std::runtime_error("Cannot lease development port block");
    if(error==ERROR_ALREADY_EXISTS){CloseHandle(lease);throw std::runtime_error("Development port block already leased");}
    const auto runtime_lease=CreateFileW((destination/"session.lock").c_str(),GENERIC_READ|GENERIC_WRITE,0,nullptr,OPEN_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr);
    if(runtime_lease==INVALID_HANDLE_VALUE){CloseHandle(lease);throw std::runtime_error("Development runtime directory already in use");}
    s.Runtime_Lease=runtime_lease;
    s.Background=background;
    s.Root=destination;s.ID=identity;s.Port=number;s.Port_Lease=lease;s.Enabled=true;
    for(const auto* folder:{"logs","crashes","temp","cache","userdata","Recordings"})std::filesystem::create_directories(s.Root/folder);
    const auto temp=s.Root/"temp";SetEnvironmentVariableW(L"TEMP",temp.c_str());SetEnvironmentVariableW(L"TMP",temp.c_str());
    SetErrorMode(SEM_FAILCRITICALERRORS|SEM_NOGPFAULTERRORBOX);
}
inline void Configure(const char* command){
    // DEVSESSION is deliberately distinct from the game's MULTI flag. The
    // launcher supplies an exclusive runtime directory and aligned port block.
    bool requested=false;std::string id;const std::string input=command?command:"";
    for(std::size_t pos=0;pos<input.size();){
        const auto begin=input.find_first_not_of(" \"",pos);if(begin==std::string::npos)break;
        auto end=input.find_first_of(" \"",begin);if(end==std::string::npos)end=input.size();
        const auto token=input.substr(begin,end-begin);
        if(token.starts_with("DEVSESSION=")){if(requested)throw std::runtime_error("Duplicate DEVSESSION");requested=true;id=token.substr(11);}
        pos=end;
    }
    if(!requested)return;
    if(id.empty())throw std::runtime_error("DEVSESSION requires an identity");
    if(id.size()>48||id.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-_")!=std::string::npos)
        throw std::runtime_error("DEVSESSION requires 1..48 letters, digits, dash or underscore");
    const auto root=Environment("EAW_DEV_ROOT"),port=Environment("EAW_DEV_PORT_BASE");
    if(root.empty()||port.empty()||port.find_first_not_of("0123456789")!=std::string::npos)
        throw std::runtime_error("DEVSESSION requires launcher EAW_DEV_ROOT and EAW_DEV_PORT_BASE");
    const auto number=std::stoul(port);if(number<1024||number>65520||number%16)throw std::runtime_error("Development port block must be aligned to 16");
    wchar_t module[32768];const auto count=GetModuleFileNameW(nullptr,module,32768);
    if(!count||count>=32768)throw std::runtime_error("Cannot locate development runtime");
    const auto location=std::filesystem::weakly_canonical(std::filesystem::path(module).parent_path());
    const auto destination=std::filesystem::weakly_canonical(std::filesystem::path(root));
    if(location!=destination)throw std::runtime_error("Development root must be the exclusive executable runtime directory");
    const std::string identity=id+"-"+std::to_string(GetCurrentProcessId());
    Open_Session(destination,identity,static_cast<unsigned>(number),Environment("EAW_DEV_BACKGROUND")!="0");
}
}
