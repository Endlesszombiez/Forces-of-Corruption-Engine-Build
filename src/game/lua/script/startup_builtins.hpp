#pragma once
#include <cstdint>
namespace engine::lua {
enum class Startup_Builtin {StringCompare,Exit,Message,DebugBreak,CustomMessage,GlobalValue,MessagePopup,DebugPrint,GetThreadID,DumpCallStack,ConsolePrint,Count};
const void* Startup_Builtin_Type(Startup_Builtin) noexcept;
bool Startup_Builtin_Identity(const void*,std::uintptr_t&) noexcept;
void Publish_Startup_Builtin(void* script,void* value,const char* name);
void* New_Startup_Builtin(Startup_Builtin);
template<Startup_Builtin Kind> const void* Startup_Builtin_Descriptor() noexcept{return Startup_Builtin_Type(Kind);}
}
