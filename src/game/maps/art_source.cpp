#include "art_source.hpp"
#include "game/application/development_session.hpp"
#include <Windows.h>
#include <fstream>
#include <vector>
namespace fs=std::filesystem;
namespace engine::maps {
namespace {
constinit std::uint8_t disabled=0;
fs::path Extended(const fs::path& path){return development::Extended_Path(path);}
void Error(Art_Copy_Report& report,std::error_code error){
    ++report.Failed;if(!report.First_Error)report.First_Error=error?error:std::make_error_code(std::errc::io_error);
}
std::error_code Windows_Error(){return {static_cast<int>(GetLastError()),std::system_category()};}
fs::path Read(const fs::path& path){return development::Read_Path(path);}
fs::path Write(const fs::path& path){
    // Map before directory creation, so a Data junction cannot receive writes.
    auto mapped=development::Write_Path(path,false);
    if(development::Current().Enabled&&!development::Within(fs::weakly_canonical(mapped),development::Current().Root))
        throw fs::filesystem_error("Art-copy destination outside session",mapped,std::make_error_code(std::errc::permission_denied));
    return mapped;
}
struct File_Log {fs::path Source,Destination;const char* Action;};
using File_Logs=std::vector<File_Log>;
void Path_Text(std::ostream& out,const fs::path& path){auto text=path.u8string();out.write(reinterpret_cast<const char*>(text.data()),static_cast<std::streamsize>(text.size()));}
void Log(Art_Copy_Report& report,const fs::path& cwd,const File_Logs& files={}){
    try{
        const auto path=Write(cwd/L"_ArtProcessLog.txt");std::error_code ec;
        fs::create_directories(Extended(path.parent_path()),ec);if(ec){Error(report,ec);return;}
        std::ofstream out(Extended(path),std::ios::binary|std::ios::app);
        out<<"Native map-art copy: copied="<<report.Copied<<" unchanged="<<report.Unchanged<<" skipped="<<report.Skipped<<" failed="<<report.Failed<<" first_error="<<report.First_Error.value()<<"\r\n";
        for(const auto& file:files){out<<file.Action<<" ";Path_Text(out,file.Source);out<<" -> ";Path_Text(out,file.Destination);out<<"\r\n";}
        out.flush();if(!out)Error(report,std::make_error_code(std::errc::io_error));
    }catch(const fs::filesystem_error& error){Error(report,error.code());}
}
void Copy_One(const fs::path& source,const fs::path& destination,Art_Copy_Report& report,fs::path& actual){
    std::error_code ec;const auto source_time=fs::last_write_time(Extended(source),ec);if(ec){Error(report,ec);return;}
    const auto visible=Read(destination);
    const bool exists=fs::exists(Extended(visible),ec);if(ec){Error(report,ec);return;}
    if(exists){
        if(!fs::is_regular_file(Extended(visible),ec)||ec){Error(report,ec?ec:std::make_error_code(std::errc::is_a_directory));return;}
        const auto time=fs::last_write_time(Extended(visible),ec);if(ec){Error(report,ec);return;}
        if(time>=source_time){++report.Unchanged;return;}
    }
    const auto output=Write(destination);actual=output;fs::create_directories(Extended(output.parent_path()),ec);if(ec){Error(report,ec);return;}
    const auto target=Extended(output),input=Extended(source);
    const DWORD attributes=GetFileAttributesW(target.c_str());
    const bool readonly=attributes!=INVALID_FILE_ATTRIBUTES&&(attributes&FILE_ATTRIBUTE_READONLY);
    if(readonly&&!SetFileAttributesW(target.c_str(),attributes&~FILE_ATTRIBUTE_READONLY)){Error(report,Windows_Error());return;}
    if(!CopyFileW(input.c_str(),target.c_str(),FALSE)){
        const auto failure=Windows_Error();if(readonly&&!SetFileAttributesW(target.c_str(),attributes))Error(report,Windows_Error());Error(report,failure);return;
    }
    // XCOPY without /K does not preserve the source's read-only attribute.
    const auto copied_attributes=GetFileAttributesW(target.c_str());
    if(copied_attributes==INVALID_FILE_ATTRIBUTES){Error(report,Windows_Error());return;}
    if((copied_attributes&FILE_ATTRIBUTE_READONLY)&&!SetFileAttributesW(target.c_str(),copied_attributes&~FILE_ATTRIBUTE_READONLY)){Error(report,Windows_Error());return;}
    ++report.Copied;
}
}
std::uint8_t& Map_Art_Copy_Disabled() noexcept{return disabled;}
Art_Copy_Report Copy_Art_Directory(const fs::path& source,const fs::path& destination){
    Art_Copy_Report report;File_Logs files;std::error_code ec;const auto cwd=fs::current_path(ec);if(ec){Error(report,ec);return report;}
    try{
        const auto input=Read((source.is_absolute()?source:cwd/source).lexically_normal());
        const auto output=(destination.is_absolute()?destination:cwd/destination).lexically_normal();
        const bool exists=fs::exists(Extended(input),ec);if(ec){Error(report,ec);Log(report,cwd);return report;}
        if(!exists){report.Source_Absent=true;return report;}
        if(!fs::is_directory(Extended(input),ec)||ec){Error(report,ec?ec:std::make_error_code(std::errc::not_a_directory));Log(report,cwd);return report;}
        fs::directory_iterator it(Extended(input),ec),end;if(ec){Error(report,ec);Log(report,cwd);return report;}
        while(it!=end){
            const auto path=it->path();const auto attributes=GetFileAttributesW(path.c_str());
            if(attributes==INVALID_FILE_ATTRIBUTES)Error(report,Windows_Error());
            else if(attributes&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_HIDDEN|FILE_ATTRIBUTE_SYSTEM))++report.Skipped;
            else{
                const auto before=report.Copied,failed=report.Failed;auto actual=output/path.filename();
                try{Copy_One(path,actual,report,actual);}catch(const fs::filesystem_error& error){Error(report,error.code());}
                files.push_back({path,actual,report.Copied>before?"copied":report.Failed>failed?"failed":"unchanged"});
            }
            it.increment(ec);if(ec){Error(report,ec);break;}
        }
    }catch(const fs::filesystem_error& error){Error(report,error.code());}
    Log(report,cwd,files);return report;
}
Art_Copy_Report Prepare_Map_Art(){
    if(disabled){Art_Copy_Report report;report.Suppressed=true;return report;}
    return Copy_Art_Directory(L"..\\Art\\Maps",L"Data\\Art\\Maps");
}
}
