#include "game/io/verbose_log.hpp"
#include "game/application/development_session.hpp"
#include "startup_log.hpp"
#include "core/hook.hpp"
#include <windows.h>
#include <dbghelp.h>
#include <cstdio>
#include <cstring>
#include <cwchar>
#include <cstdlib>
namespace engine::standalone {
void Capture_Crash(EXCEPTION_POINTERS* exception) noexcept {
    if(!engine::development::Current().Enabled)return;
    if (exception && exception->ExceptionRecord)
        verbose::Log("crash", "exception=0x%08lx address=%p", exception->ExceptionRecord->ExceptionCode,
                     exception->ExceptionRecord->ExceptionAddress);
    else verbose::Log("crash", "snapshot requested");
    const auto& root=engine::development::Current().Root;
    const auto path=root/"crashes"/("engine-"+std::to_string(GetCurrentProcessId())+"-"+std::to_string(GetTickCount64())+".dmp");
    const auto file=CreateFileW(path.c_str(),GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
    if(file==INVALID_HANDLE_VALUE)return;
    MINIDUMP_EXCEPTION_INFORMATION information{GetCurrentThreadId(),exception,FALSE};
    const auto result=MiniDumpWriteDump(GetCurrentProcess(),GetCurrentProcessId(),file,MiniDumpNormal,exception?&information:nullptr,nullptr,nullptr);
    CloseHandle(file);
    verbose::Log("crash", "minidump saved=%d", int(result));
    Startup_Log(result?"Development crash snapshot retained.\r\n":"Development crash snapshot failed.\r\n");
}
void Startup_Log(const char* text) noexcept {
    OutputDebugStringA(text);
    const auto length=static_cast<DWORD>(std::strlen(text));DWORD written=0;
    const auto output=GetStdHandle(STD_ERROR_HANDLE);
    if(output && output!=INVALID_HANDLE_VALUE)WriteFile(output,text,length,&written,nullptr);
    wchar_t path[MAX_PATH];const auto count=GetModuleFileNameW(nullptr,path,MAX_PATH);
    if(!count || count>=MAX_PATH)return;
    auto* filename=std::wcsrchr(path,L'\\');filename=filename?filename+1:path;
    constexpr wchar_t log[]=L"starwars_engine-startup.log";
    if(static_cast<std::size_t>(filename-path)+sizeof(log)/sizeof(wchar_t)>MAX_PATH)return;
    std::memcpy(filename,log,sizeof log);
    const auto session_path=engine::development::Current().Enabled?(engine::development::Current().Root/"logs"/"startup.log").wstring():std::wstring(path);
    const auto file=CreateFileW(session_path.c_str(),FILE_APPEND_DATA,FILE_SHARE_READ|FILE_SHARE_WRITE,nullptr,OPEN_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr);
    if(file!=INVALID_HANDLE_VALUE){WriteFile(file,text,length,&written,nullptr);CloseHandle(file);}
}
}
namespace reimpl {
std::uintptr_t image_base() noexcept {
    using engine::standalone::Startup_Log;
    engine::verbose::Log("guard", "UNRESOLVED ORIGINAL IMAGE ACCESS");
    Startup_Log("UNRESOLVED ORIGINAL IMAGE ACCESS: independent entry stopped; no original image is resolved or loaded.\r\n");
    void* frames[20];const auto count=CaptureStackBackTrace(1,20,frames,nullptr);const auto process=GetCurrentProcess();
    const auto base=reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));
    const auto* dos=reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    const auto* nt=reinterpret_cast<const IMAGE_NT_HEADERS*>(base+dos->e_lfanew);
    const auto image_size=nt->OptionalHeader.SizeOfImage;
    // Retain the actual call sites even if bounded execution ends during symbol work.
    for(USHORT i=0;i<count;++i){
        char line[160];const auto address=reinterpret_cast<std::uintptr_t>(frames[i]);
        if(address>=base && address-base<image_size)std::snprintf(line,sizeof line,"  raw frame %p starwars_engine+0x%llx\r\n",frames[i],static_cast<unsigned long long>(address-base));
        else std::snprintf(line,sizeof line,"  raw frame %p\r\n",frames[i]);
        Startup_Log(line);
    }
    wchar_t image[MAX_PATH]{};const auto image_length=GetModuleFileNameW(nullptr,image,MAX_PATH);
    std::wstring directory(image_length && image_length<MAX_PATH?image:L"");
    const auto slash=directory.find_last_of(L"\\/");if(slash!=std::wstring::npos)directory.resize(slash);
    SymSetOptions(SYMOPT_DEFERRED_LOADS|SYMOPT_LOAD_LINES|SYMOPT_FAIL_CRITICAL_ERRORS|SYMOPT_NO_PROMPTS|SYMOPT_IGNORE_NT_SYMPATH);
    const bool initialized=!directory.empty() && SymInitializeW(process,directory.c_str(),FALSE)!=FALSE;
    const bool symbols=initialized && SymLoadModuleExW(process,nullptr,image,nullptr,base,0,nullptr,0)!=0;
    for(USHORT i=0;i<count;++i){
        char line[1200];alignas(SYMBOL_INFO)unsigned char buffer[sizeof(SYMBOL_INFO)+MAX_SYM_NAME]{};
        auto* symbol=reinterpret_cast<SYMBOL_INFO*>(buffer);symbol->SizeOfStruct=sizeof(SYMBOL_INFO);symbol->MaxNameLen=MAX_SYM_NAME;DWORD64 displacement=0;
        if(symbols && SymFromAddr(process,reinterpret_cast<DWORD64>(frames[i]),&displacement,symbol)){
            IMAGEHLP_LINE64 source{};source.SizeOfStruct=sizeof source;DWORD offset=0;
            if(SymGetLineFromAddr64(process,reinterpret_cast<DWORD64>(frames[i]),&offset,&source))std::snprintf(line,sizeof line,"  %s +0x%llx (%s:%lu)\r\n",symbol->Name,displacement,source.FileName,source.LineNumber);
            else std::snprintf(line,sizeof line,"  %s +0x%llx\r\n",symbol->Name,displacement);
        }
        else std::snprintf(line,sizeof line,"  native frame %p\r\n",frames[i]);
        Startup_Log(line);
    }
    if(initialized)SymCleanup(process);
    engine::standalone::Capture_Crash();
    RaiseFailFastException(nullptr,nullptr,0);std::abort();
}
}
