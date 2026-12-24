#pragma once
#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <string>
namespace engine::logging {
using Output_Callback=void(*)(const char*,std::uint32_t);
struct Status {
    std::uint8_t First_Write,Enabled,Buffered,Timestamp,Random_History;
    std::string Filename;
    std::size_t Files,Formatted_Files;
};
// Process-owned defaults match the original initialized bytes:1,1,1,1; history0.
Status Get_Status();
void Set_Enabled(std::uint8_t enabled);
void Set_Buffered(std::uint8_t enabled);
void Set_Timestamp(std::uint8_t enabled);
void Set_Random_History(std::uint8_t enabled);
std::uint8_t Random_History();
void Set_Output_Callback(Output_Callback callback);
void Set_Filename(const char* filename);
void Write_Debug(const char* message);
void Write_File_V(const char* filename,const char* format,std::va_list arguments);
void Write_File(const char* filename,const char* format,...);
std::uint32_t Set_Executable_Working_Directory();
// Legacy startup/teardown entries construct and release owned services. Local
// static destruction also closes/flushed files for a native executable host.
int Initialize_Synchronization();
int Initialize_Files();
int Initialize_History();
void Close_Files();
void Clear_History();
void Shutdown();
}
