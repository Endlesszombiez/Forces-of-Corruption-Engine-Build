#include "game/mega/mega_file.hpp"
#include "game/io/archive_manager.hpp"
#include "game/ramfile/ram_file_class.hpp"
#include "game/foundation/dynamic_array_stage.hpp"
#include "core/hook.hpp"
#include <windows.h>
#include <algorithm>
#include <cstring>
#include <memory>
#include <stdexcept>
namespace game {std::uint32_t crc32_bytes(const void*,std::uint32_t,std::uint32_t)noexcept;}
namespace {
struct Free {void operator()(void* p)const noexcept{foundation::Deallocate(p);}};
template<class T>using Owned=std::unique_ptr<T,Free>;
bool exact(FileClass& file,void* output,std::uint32_t bytes){auto* out=static_cast<std::uint8_t*>(output);std::uint32_t got=0;while(got<bytes){const auto count=file.Read(out+got,bytes-got);if(count<=0)return false;got+=count;}return true;}
bool valid(const MegaFileClass& file,int index){return file.Mode!=-1&&index>=0&&static_cast<unsigned>(index)<file.RecordCount;}
void append(DynamicVectorClass<void*>& list,void* value){foundation::DynamicArrayStage<void*> stage;const auto count=static_cast<unsigned>(list.ActiveCount);stage.Prepare(list,count+1);stage.Storage.Vector[count]=value;stage.Storage.ActiveCount=count+1;stage.Commit(list);}
bool remove(DynamicVectorClass<void*>& list,void* value){for(int i=0;i<list.ActiveCount;++i)if(list.Vector[i]==value){for(int j=i+1;j<list.ActiveCount;++j)list.Vector[j-1]=list.Vector[j];--list.ActiveCount;return true;}return false;}
class MemberFile final:public FileClass {
    std::uint32_t Begin,Length,Cursor=0;
public:
    MemberFile(const std::string& name,std::uint32_t begin,std::uint32_t length):FileClass(name),Begin(begin),Length(length){}
    int Read(void* output,std::uint32_t bytes)override{
        if(!Is_Open()||(!output&&bytes)||bytes>INT_MAX)return -1;
        const auto logical=Tell();if(logical>Length)return -1;
        const auto count=(std::min)(bytes,Length-logical);
        LARGE_INTEGER where;where.QuadPart=std::uint64_t(Begin)+Cursor;
        if(!SetFilePointerEx(Handle,where,nullptr,FILE_BEGIN))return -1;
        const auto got=FileClass::Read(output,count);
        LARGE_INTEGER zero{},position{};
        if(!SetFilePointerEx(Handle,zero,&position,FILE_CURRENT))return -1;
        Cursor=static_cast<std::uint32_t>(position.QuadPart-Begin);return got;
    }
    int Write(const void*,std::uint32_t)override{return -1;}
    int Seek(std::uint32_t offset,int origin)override{
        if(!Is_Open()||static_cast<unsigned>(origin)>FILE_SEEK_END)return -1;
        const std::int64_t target=origin==FILE_SEEK_SET?std::int64_t(offset):(origin==FILE_SEEK_CUR?std::int64_t(Tell()):std::int64_t(Length))+static_cast<std::int32_t>(offset);
        Cursor=static_cast<std::uint32_t>((std::clamp)(target,std::int64_t(0),std::int64_t(Length)));LinePos=LineBytes=0;return static_cast<int>(Cursor);
    }
    std::uint32_t Tell()override{
        const auto unread=LineBuffer?LineBytes-LinePos*(Unicode?2:1):0;
        return Cursor-static_cast<std::uint32_t>((std::max)(unread,0));
    }
    std::uint32_t Size()override{return Length;}
    std::uint64_t Get_Date_Time()override{return 0;}
};
}
MegaFileClass::MegaFileClass():Mode(-1),RecordCount(0),MappedOrigin(0),Records(nullptr),Positions(nullptr),MappedData(nullptr),MappedPointers{},LoadedBuffers{}{}
MegaFileClass::MegaFileClass(const char* name):MegaFileClass(){if(name)ArchiveName=name;}
MegaFileClass::MegaFileClass(const std::string& name):MegaFileClass(){ArchiveName=name;}
MegaFileClass::~MegaFileClass(){Close_Archive();}
bool MegaFileClass::Open_Archive(const std::string& name,std::uint32_t mode){
    if(name.empty()||mode>1||Mode!=-1||Is_Open())return false;
    std::string remembered(name);if(!FileClass::Open_String(remembered,FILE_ACCESS_READ,false,false))return false;
    struct Failure {MegaFileClass& File;bool Committed=false;~Failure(){if(!Committed)File.FileClass::Close();}} failure{*this};
    const auto total=FileClass::Size();std::uint32_t names_count=0,count=0;
    // Classic MEG stores name count first, record count second. They need not match.
    if(total==UINT32_MAX || total<8 || !exact(*this,&names_count,4)||!exact(*this,&count,4)||names_count>(total-8)/2 || count>(total-8)/20)return false;
    std::vector<std::string> names;names.reserve(names_count);
    for(unsigned i=0;i<names_count;++i){std::uint16_t length=0;if(!exact(*this,&length,2)||length>total-FileClass::Tell())return false;std::string text(length,'\0');if(!exact(*this,text.data(),length))return false;names.push_back(std::move(text));}
    const std::uint64_t table_bytes=std::uint64_t(count)*sizeof(MegaFileRecord);const auto table_start=FileClass::Tell();
    if(table_start>total || table_bytes>total-table_start || table_bytes>INT_MAX)return false;
    Owned<MegaFileRecord> records(count?static_cast<MegaFileRecord*>(foundation::Allocate(static_cast<std::size_t>(table_bytes))):nullptr);
    if(count&&!exact(*this,records.get(),static_cast<std::uint32_t>(table_bytes)))return false;
    const auto origin=FileClass::Tell();
    for(unsigned i=0;i<count;++i){const auto& record=records.get()[i];if(record.NameIndex>=names.size()||record.Start<origin||std::uint64_t(record.Start)+record.Size>total)return false;}
    Owned<std::uint32_t> positions(count?static_cast<std::uint32_t*>(foundation::Allocate(std::size_t(count)*4)):nullptr);if(count)std::memset(positions.get(),0,std::size_t(count)*4);
    const auto payload=total-origin;Owned<std::uint8_t> mapped(mode==1&&payload?static_cast<std::uint8_t*>(foundation::Allocate(payload)):nullptr);
    if(mode==1&&payload&&!exact(*this,mapped.get(),payload))return false;
    if(mode==1&&!FileClass::Close())return false;
    // Publish only after the complete index/payload is validated and owned.
    SortedByCrc = count < 2 || std::is_sorted(records.get(), records.get() + count,
        [](const MegaFileRecord& a, const MegaFileRecord& b) { return a.Crc < b.Crc; });
    Names.swap(names);ArchiveName.swap(remembered);RecordCount=count;MappedOrigin=origin;
    Records=records.release();Positions=positions.release();MappedData=mapped.release();Mode=static_cast<int>(mode);failure.Committed=true;return true;
}
bool MegaFileClass::Open_Archive_Name(const char* name,std::uint32_t mode){return name&&Open_Archive(std::string(name),mode);}
bool MegaFileClass::Reopen_Archive(std::uint32_t mode){const auto name=ArchiveName;return Open_Archive(name,mode);}
bool MegaFileClass::Close_Archive(){
    const bool closed=!FileClass::Is_Open()||FileClass::Close();
    for(int i=0;i<LoadedBuffers.ActiveCount;++i)foundation::Deallocate(LoadedBuffers.Vector[i]);
    foundation::Clear_Dynamic_Array(LoadedBuffers);foundation::Clear_Dynamic_Array(MappedPointers);
    foundation::Deallocate(Records);Records=nullptr;foundation::Deallocate(Positions);Positions=nullptr;foundation::Deallocate(MappedData);MappedData=nullptr;
    Names.clear();SortedByCrc=false;RecordCount=MappedOrigin=0;Mode=-1;return closed;
}
void MegaFileClass::Reset_Index(){Close_Archive();ArchiveName.clear();}
int MegaFileClass::Find_Member(const std::string& name){
    if(Mode==-1||name.empty())return -1;const auto key=Normalize_Archive_Path(name);const auto crc=game::crc32_bytes(key.data(),static_cast<std::uint32_t>(key.size()),0);
    return Find_Normalized_Member(key, crc);
}
int MegaFileClass::Find_Normalized_Member(const std::string& key, std::uint32_t crc) {
    if (Mode == -1 || !RecordCount) return -1;
    // Some mods supply unsorted indexes. Keep their order, including first
    // match semantics for duplicate filenames and full checks on CRC ties.
    const auto* end = Records + RecordCount;
    const MegaFileRecord* it = Records;
    if (SortedByCrc)
        it = std::lower_bound(it, end, crc,
            [](const MegaFileRecord& record, std::uint32_t value) { return record.Crc < value; });
    for (; it != end; ++it) {
        if (it->Crc != crc) {
            if (SortedByCrc) break;
            continue;
        }
        if (Normalize_Archive_Path(Names[it->NameIndex]) == key) return static_cast<int>(it - Records);
    }
    return -1;
}
FileClass* MegaFileClass::Open_Member(int index){
    if(!valid(*this,index))return FileClass::kNoStream;const auto& record=Records[index];
    if(Mode==1){
        auto stream=std::make_unique<RAMFileClass>(Names[record.NameIndex]);stream->Open(FILE_ACCESS_WRITE,false);
        if(record.Size && stream->Write(MappedData+record.Start-MappedOrigin,record.Size)!=static_cast<int>(record.Size))return FileClass::kNoStream;
        stream->Open(FILE_ACCESS_READ,false);return stream.release();
    }
    auto stream=std::make_unique<MemberFile>(Filename,record.Start,record.Size);
    if(!stream->FileClass::Open_Name(Filename.c_str(),FILE_ACCESS_READ,false,false))return FileClass::kNoStream;
    return stream.release();
}
std::uint32_t MegaFileClass::Read_Member(int index,FileClass* stream,void* output,std::uint32_t bytes){
    if(!valid(*this,index)||(!output&&bytes)||bytes>INT_MAX)return UINT32_MAX;
    if(stream&&stream!=FileClass::kNoStream)return static_cast<std::uint32_t>(stream->Read(output,bytes));
    const auto& record=Records[index];auto& position=Positions[index];if(position>record.Size)return UINT32_MAX;const auto count=(std::min)(bytes,record.Size-position);if(!count)return 0;
    int got=0;if(Mode==1){std::memcpy(output,MappedData+record.Start-MappedOrigin+position,count);got=static_cast<int>(count);}
    else {if(static_cast<std::uint32_t>(FileClass::Seek(record.Start+position,FILE_SEEK_SET))!=record.Start+position)return UINT32_MAX;got=FileClass::Read(output,count);}
    if(got<0)return UINT32_MAX;position+=static_cast<unsigned>(got);return static_cast<std::uint32_t>(got);
}
std::uint32_t MegaFileClass::Seek_Member(int index,FileClass* stream,std::uint32_t offset,int origin){
    if(!valid(*this,index)||static_cast<unsigned>(origin)>FILE_SEEK_END)return UINT32_MAX;
    if(stream&&stream!=FileClass::kNoStream)return static_cast<std::uint32_t>(stream->Seek(offset,origin));
    const std::int64_t target=origin==FILE_SEEK_SET?std::int64_t(offset):(origin==FILE_SEEK_CUR?std::int64_t(Positions[index]):std::int64_t(Records[index].Size))+static_cast<std::int32_t>(offset);
    return Positions[index]=static_cast<std::uint32_t>((std::clamp)(target,std::int64_t(0),std::int64_t(Records[index].Size)));
}
int MegaFileClass::Tell_Member(int index,FileClass* stream){return !valid(*this,index)?-1:static_cast<int>(stream&&stream!=FileClass::kNoStream?stream->Tell():Positions[index]);}
void* MegaFileClass::Map_Member(int index){if(!valid(*this,index)||Mode!=1||!MappedData)return nullptr;auto* data=MappedData+Records[index].Start-MappedOrigin;append(MappedPointers,data);return data;}
void* MegaFileClass::Load_Member(int index){
    if(!valid(*this,index)||Mode!=0||!Records[index].Size)return nullptr;
    std::unique_ptr<FileClass> stream(Open_Member(index));if(stream.get()==FileClass::kNoStream){stream.release();return nullptr;}
    Owned<std::uint8_t> data(static_cast<std::uint8_t*>(foundation::Allocate(Records[index].Size)));
    if(!exact(*stream,data.get(),Records[index].Size))return nullptr;append(LoadedBuffers,data.get());return data.release();
}
bool MegaFileClass::Release_Member(void* data){if(!data||Mode==-1)return false;if(Mode==1)return remove(MappedPointers,data);if(!remove(LoadedBuffers,data))return false;foundation::Deallocate(data);return true;}
void MegaFileClass::Get_Member_Name(int index,std::string& name){name=valid(*this,index)?Names[Records[index].NameIndex]:std::string{};}
std::uint32_t MegaFileClass::Member_Size(int index){return valid(*this,index)?Records[index].Size:0;}
std::uint32_t MegaFileClass::Member_Checksum(int index){return valid(*this,index)?Records[index].Crc:0;}

REIMPL_CONSTRUCTOR(0x14023e0e0, MegaFileClass);
REIMPL_CONSTRUCTOR(0x14023e260, MegaFileClass, const char*);
REIMPL_CONSTRUCTOR(0x14023e420, MegaFileClass, const std::string&);
REIMPL_DESTRUCTOR(0x14023e5f0, MegaFileClass);
REIMPL_METHOD(0x14023e6a0, MegaFileClass, Open_Archive);
REIMPL_METHOD(0x14023eae0, MegaFileClass, Open_Archive_Name);
REIMPL_METHOD(0x14023f000, MegaFileClass, Reopen_Archive);
REIMPL_METHOD(0x14023f080, MegaFileClass, Close_Archive);
REIMPL_METHOD(0x14023f6c0, MegaFileClass, Reset_Index);
REIMPL_METHOD(0x14023f7d0, MegaFileClass, Open_Member);
REIMPL_METHOD(0x14023f880, MegaFileClass, Find_Member);
REIMPL_METHOD(0x14023fd70, MegaFileClass, Read_Member);
REIMPL_METHOD(0x14023ff20, MegaFileClass, Seek_Member);
REIMPL_METHOD(0x140240080, MegaFileClass, Tell_Member);
REIMPL_METHOD(0x140240100, MegaFileClass, Map_Member);
REIMPL_METHOD(0x1402401d0, MegaFileClass, Load_Member);
REIMPL_METHOD(0x140240370, MegaFileClass, Release_Member);
REIMPL_METHOD(0x140240470, MegaFileClass, Get_Member_Name);
REIMPL_METHOD(0x1402404e0, MegaFileClass, Member_Size);
REIMPL_METHOD(0x140240510, MegaFileClass, Member_Checksum);
