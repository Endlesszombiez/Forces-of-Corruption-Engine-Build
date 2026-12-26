#include "game/io/archive_manager.hpp"
#include "game/io/script_probe_scope.hpp"
#include "game/ramfile/ram_file_class.hpp"
#include "core/hook.hpp"
#include <algorithm>
#include <memory>
#include <stdexcept>
#include <system_error>
namespace game {std::uint32_t crc32_bytes(const void*,std::uint32_t,std::uint32_t)noexcept;}
namespace {
// Called with the manager lock after ordinary loose-file and MEG resolution.
// Mode 0 holds the mounted file open for shared reads. Copy small scripts in
// one read instead of opening the same .meg hundreds of times per AI pass.
// Keep the archive cursor and every member's relative position independent.
FileClass* Read_Script_Member(MegaFileClass& archive, int index) {
    const auto& record = archive.Records[index];
    if (archive.Mode != 0 || archive.Handle == INVALID_HANDLE_VALUE || archive.LineBuffer ||
        !record.Size || record.Size > 65536) return FileClass::kNoStream;
    try {
        auto file = std::make_unique<RAMFileClass>(archive.Names[record.NameIndex]);
        file->Open(FILE_ACCESS_READ, false);
        if (record.Size > static_cast<unsigned>(file->Capacity)) return FileClass::kNoStream;
        const auto saved = archive.Tell();
        if (saved == UINT32_MAX || static_cast<unsigned>(archive.Seek(record.Start, FILE_SEEK_SET)) != record.Start)
            return FileClass::kNoStream;
        const auto got = archive.Read(file->Buffer, record.Size);
        if (static_cast<unsigned>(archive.Seek(saved, FILE_SEEK_SET)) != saved ||
            got != static_cast<int>(record.Size)) return FileClass::kNoStream;
        file->Length = got;
        return file.release();
    } catch (const std::bad_alloc&) {
        return FileClass::kNoStream;
    }
}

class Guard {
    HANDLE Mutex;
public:
    explicit Guard(ThreadLockMutexClass& lock):Mutex(lock.Mutex){const auto result=WaitForSingleObject(Mutex,INFINITE);if(result!=WAIT_OBJECT_0&&result!=WAIT_ABANDONED)throw std::system_error(GetLastError(),std::system_category(),"Archive mutex");}
    ~Guard(){ReleaseMutex(Mutex);}
};
}
std::string Normalize_Archive_Path(const std::string& source){
    auto first=source.find_first_not_of(" \t\r\n");if(first==std::string::npos)return {};
    const auto last=source.find_last_not_of(" \t\r\n");std::string name=source.substr(first,last-first+1);
    for(char& c:name){if(c=='/')c='\\';if(c>='a'&&c<='z')c-=32;}
    while(name.starts_with(".\\"))name.erase(0,2);while(!name.empty()&&name.front()=='\\')name.erase(0,1);return name;
}
ArchiveManagerClass::ArchiveManagerClass():Unknown20(0),Lock{nullptr,nullptr}{Lock.Mutex=CreateMutexW(nullptr,FALSE,nullptr);if(!Lock.Mutex)throw std::system_error(GetLastError(),std::system_category(),"Archive mutex creation");}
ArchiveManagerClass::~ArchiveManagerClass(){Clear();for(auto& member:OpenMembers)delete member.Stream;OpenMembers.clear();CloseHandle(Lock.Mutex);}
ArchiveManagerClass*& The_Archive_Manager(){static ArchiveManagerClass owner;static ArchiveManagerClass* pointer=&owner;return pointer;}
bool ArchiveManagerClass::Contains(const std::string& name){Guard guard(Lock);const auto key=Normalize_Archive_Path(name);return std::any_of(Archives.begin(),Archives.end(),[&](auto* archive){return Normalize_Archive_Path(archive->Filename)==key;});}
std::int32_t ArchiveManagerClass::Mount(const std::string& name,std::uint32_t mode,std::uint32_t flags){
    if(name.empty()||mode>1)return -1;Guard guard(Lock);if(Contains(name))return -1;
    auto archive=std::make_unique<MountedArchiveStruct>();archive->Filename=name;archive->Status=static_cast<int>(flags);
    if(!archive->Archive.Open_Archive(name,mode))return -1;
    auto id=static_cast<std::uint32_t>(Unknown20);while(id==UINT32_MAX||std::any_of(Archives.begin(),Archives.end(),[&](auto* item){return item->Id==id;}))++id;
    archive->Id=id;Archives.push_front(archive.get());archive.release();Unknown20=std::uint64_t(id)+1;return static_cast<std::int32_t>(id);
}
void ArchiveManagerClass::Close_Members(MountedArchiveStruct* mounted){
    Guard guard(Lock);
    // Keep closed handles until their caller closes them. Reusing a freed pointer
    // here could make a stale facade operate on a newly opened member.
    for(auto& member:OpenMembers)if(member.Mounted&&(!mounted||member.Mounted==mounted)){
        member.Stream->Close();member.Mounted=nullptr;member.Index=-1;
    }
}
bool ArchiveManagerClass::Unmount(std::int32_t id){
    Guard guard(Lock);for(auto it=Archives.begin();it!=Archives.end();++it)if((*it)->Id==static_cast<std::uint32_t>(id)){
        auto* mounted=*it;Close_Members(mounted);Archives.erase(it);delete mounted;return true;}return false;
}
bool ArchiveManagerClass::Unmount(const std::string& name){Guard guard(Lock);const auto key=Normalize_Archive_Path(name);for(auto* mounted:Archives)if(Normalize_Archive_Path(mounted->Filename)==key)return Unmount(static_cast<std::int32_t>(mounted->Id));return false;}
bool ArchiveManagerClass::Clear(){Guard guard(Lock);const bool any=!Archives.empty()||!OpenMembers.empty();Close_Members();for(auto* archive:Archives)delete archive;Archives.clear();return any;}
FileClass* ArchiveManagerClass::Open_File(const std::string& name){
    if(name.empty())return FileClass::kNoStream;Guard guard(Lock);
    // All mounted archives use the same path convention. Compute this once
    // per request, including the many missing animation and Lua probes.
    const auto key = Normalize_Archive_Path(name);
    const auto crc = game::crc32_bytes(key.data(), static_cast<std::uint32_t>(key.size()), 0);
    for(auto* mounted:Archives){if(!mounted||mounted->Status)continue;const auto index=mounted->Archive.Find_Normalized_Member(key,crc);if(index<0)continue;
        auto* result = FileClass::kNoStream;
        if (engine::io::ScriptArchiveRead::Enabled() && key.ends_with(".LUA"))
            result = Read_Script_Member(mounted->Archive, index);
        if (result == FileClass::kNoStream) result = mounted->Archive.Open_Member(index);
        if (result == FileClass::kNoStream) continue;
        std::unique_ptr<FileClass> stream(result);OpenMembers.push_back({name,stream.get(),mounted,index});return stream.release();}
    return FileClass::kNoStream;
}
bool ArchiveManagerClass::Close_File(FileClass* stream){Guard guard(Lock);for(auto it=OpenMembers.begin();it!=OpenMembers.end();++it)if(it->Stream==stream){const bool result=it->Mounted&&stream->Close();delete stream;OpenMembers.erase(it);return result;}return false;}
std::uint32_t ArchiveManagerClass::Read_File(FileClass* stream,void* buffer,std::uint32_t bytes){Guard guard(Lock);for(const auto& member:OpenMembers)if(member.Stream==stream&&member.Mounted)return static_cast<std::uint32_t>(stream->Read(buffer,bytes));return UINT32_MAX;}
std::uint32_t ArchiveManagerClass::Seek_File(FileClass* stream,std::uint32_t offset,int origin){Guard guard(Lock);for(const auto& member:OpenMembers)if(member.Stream==stream&&member.Mounted)return static_cast<std::uint32_t>(stream->Seek(offset,origin));return UINT32_MAX;}
std::uint32_t ArchiveManagerClass::File_Size(FileClass* stream){Guard guard(Lock);for(const auto& member:OpenMembers)if(member.Stream==stream&&member.Mounted)return stream->Size();return UINT32_MAX;}
void* ArchiveManagerClass::File_Handle(FileClass* stream){Guard guard(Lock);for(const auto& member:OpenMembers)if(member.Stream==stream&&member.Mounted)return stream->Get_OS_Handle();return INVALID_HANDLE_VALUE;}
std::vector<ArchiveMemberInfo> ArchiveManagerClass::Snapshot_Directory(const std::string& directory){
    Guard guard(Lock);
    std::vector<ArchiveMemberInfo> entries;
    for(auto* mounted:Archives){
        if(!mounted||mounted->Status||mounted->Archive.Mode==-1)continue;
        auto& archive=mounted->Archive;
        for(unsigned i=0;i<archive.RecordCount;++i){
            // Filter while holding the mount lock. No borrowed member views escape.
            // Most MEG names are canonical. Avoid allocating unrelated paths.
            const auto& record=archive.Records[i];
            const auto& raw=archive.Names[record.NameIndex];
            if(!directory.empty() && !raw.empty() && raw.front()!='.' && raw.front()!='/' &&
               raw.front()!='\\' && raw.front()!=' ' && raw.front()!='\t' && raw.front()!='\r' && raw.front()!='\n') {
                if(raw.size()<=directory.size())continue;
                std::size_t j=0;
                for(;j<directory.size();++j){
                    auto c=raw[j];
                    if(c=='/')c='\\';
                    else if(c>='a'&&c<='z')c-=32;
                    if(c!=directory[j])break;
                }
                if(j!=directory.size())continue;
            }
            auto key=Normalize_Archive_Path(raw);
            if(key.starts_with(directory) && key.size()>directory.size())
                entries.push_back({std::move(key),record.Size});
        }
    }
    return entries;
}
namespace engine_io {
void* Construct_Manager(void* self){return new(self)ArchiveManagerClass();}
void Destroy_Manager(void* self){static_cast<ArchiveManagerClass*>(self)->~ArchiveManagerClass();}
void Clear_Priority_Roots(){FileClass::Clear_Priority_Data_Roots();}
void Clear_Fallback_Roots(){FileClass::Clear_Fallback_Data_Roots();}
}
namespace leaf {
std::int32_t Add_Megafile_UA(void* self,const void* name,std::uint32_t mode,std::uint32_t flags){return static_cast<ArchiveManagerClass*>(self)->Mount(*static_cast<const std::string*>(name),mode,flags);}
std::int32_t Add_Megafile_Name_US(void* self,const char* name,std::uint32_t mode,std::uint32_t flags){return name?static_cast<ArchiveManagerClass*>(self)->Mount(name,mode,flags):-1;}
bool Remove_Archive_Id_TX(void* self,std::int32_t id){return static_cast<ArchiveManagerClass*>(self)->Unmount(id);}
bool Remove_Named_Archive_TO(void* self,const void* name){return static_cast<ArchiveManagerClass*>(self)->Unmount(*static_cast<const std::string*>(name));}
bool Remove_All_Archives_TO(void* self){return static_cast<ArchiveManagerClass*>(self)->Clear();}
std::uint32_t Contains_Locked_Name_SZ(void* self,const void* name){return static_cast<ArchiveManagerClass*>(self)->Contains(*static_cast<const std::string*>(name))?1:0;}
void Clear_Mutex_List_SY(void* self){static_cast<ArchiveManagerClass*>(self)->Close_Members();}
}
REIMPL_REPLACE(0x140216a50,engine_io::Construct_Manager);
REIMPL_REPLACE(0x140216ac0,engine_io::Destroy_Manager);
REIMPL_REPLACE(0x1407ed330,engine_io::Clear_Fallback_Roots);
REIMPL_REPLACE(0x1407ed3a0,engine_io::Clear_Priority_Roots);
REIMPL_REPLACE(0x140216b50,leaf::Add_Megafile_UA);
REIMPL_REPLACE(0x140216d20,leaf::Add_Megafile_Name_US);
REIMPL_REPLACE(0x140217030,leaf::Remove_Archive_Id_TX);
REIMPL_REPLACE(0x140216de0,leaf::Remove_Named_Archive_TO);
REIMPL_REPLACE(0x1402175b0,leaf::Remove_All_Archives_TO);
REIMPL_REPLACE(0x1402171c0,leaf::Contains_Locked_Name_SZ);
REIMPL_REPLACE(0x140219f10,leaf::Clear_Mutex_List_SY);

REIMPL_METHOD(0x140219ff0, ArchiveManagerClass, Open_File);
REIMPL_METHOD(0x14021a630, ArchiveManagerClass, Close_File);
REIMPL_METHOD(0x14021a810, ArchiveManagerClass, Read_File);
REIMPL_METHOD(0x14021aa10, ArchiveManagerClass, Seek_File);
REIMPL_METHOD(0x14021abe0, ArchiveManagerClass, File_Size);
