#include "game/statics/msvc_stl.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/memory.hpp"
#include "core/hook.hpp"
#include <algorithm>
#include <cstring>
#include <memory>
#include <stdexcept>
namespace {
struct Free {void operator()(void* p)const noexcept{foundation::Deallocate(p);}};
template<class T>using Owned=std::unique_ptr<T,Free>;
}
namespace {
int remaining(const ChunkReaderClass& r){
    if(r.Depth<=0||r.Depth>256)return -1;
    const auto left=std::int64_t(r.Headers[r.Depth-1].Size&kChunkSizeMask)-r.Counters[r.Depth-1];
    if(left<0)return -1;
    return static_cast<int>(r.Micro_Active?(std::min)(left,std::int64_t(r.Micro->Length)-r.Micro_Consumed):left);
}
bool exact(FileClass* f,void* destination,unsigned bytes){
    auto* out=static_cast<std::uint8_t*>(destination);unsigned total=0;
    while(total<bytes){const auto got=f->Read(out+total,bytes-total);if(got<=0||static_cast<unsigned>(got)>bytes-total)return false;total+=got;}return true;
}
bool seek(FileClass* f,std::uint32_t position){return f&&static_cast<std::uint32_t>(f->Seek(position,FILE_SEEK_SET))==position;}
}
ChunkReaderClass::ChunkReaderClass(FileClass* file):File(file),Depth(0),Counters(nullptr),Headers(nullptr),Micro_Active(false),Micro_Flag_29(0),Micro_Consumed(0),Micro(nullptr){
    Owned<std::int32_t> counters(static_cast<std::int32_t*>(foundation::Allocate(256*sizeof(std::int32_t))));
    Owned<ChunkHeader> headers(static_cast<ChunkHeader*>(foundation::Allocate(256*sizeof(ChunkHeader))));
    Owned<MicroChunkHeader> micro(static_cast<MicroChunkHeader*>(foundation::Allocate(sizeof(MicroChunkHeader))));
    std::memset(counters.get(),0,256*sizeof(std::int32_t));std::memset(headers.get(),0,256*sizeof(ChunkHeader));*micro={};
    if(!File||(!File->Is_Open()&&!File->Open(FILE_ACCESS_READ,false)))throw std::runtime_error("Chunk input open");
    Counters=counters.release();Headers=headers.release();Micro=micro.release();
}
ChunkReaderClass::~ChunkReaderClass(){foundation::Deallocate(Counters);foundation::Deallocate(Headers);foundation::Deallocate(Micro);}
bool ChunkReaderClass::Open_Chunk(){
    if(!File||Micro_Active||Depth<0||Depth>=256)return false;
    const auto position=File->Tell(),size=File->Size();
    if(position==UINT32_MAX||size==UINT32_MAX||position>size||size-position<8||(Depth&&remaining(*this)<8))return false;
    ChunkHeader header{};
    if(!exact(File,&header,8)){seek(File,position);return false;}
    const auto length=header.Size&kChunkSizeMask;
    if(length>size-position-8||(Depth&&std::uint64_t(length)+8>static_cast<unsigned>(remaining(*this)))){seek(File,position);return false;}
    Headers[Depth]=header;Counters[Depth]=0;++Depth;return true;
}
bool ChunkReaderClass::Close_Chunk(){
    if(Depth<=0||Depth>256)return false;
    if(Micro_Active&&!Close_Micro_Chunk())return false;
    const auto left=remaining(*this);if(left<0||!Skip(static_cast<unsigned>(left)))return false;
    const auto size=Cur_Chunk_Length();--Depth;if(Depth)Counters[Depth-1]+=static_cast<int>(size+8);return true;
}
std::uint32_t ChunkReaderClass::Cur_Chunk_Id(){return Depth>0&&Depth<=256?Headers[Depth-1].Id:0;}
std::uint32_t ChunkReaderClass::Cur_Chunk_Length(){return Depth>0&&Depth<=256?Headers[Depth-1].Size&kChunkSizeMask:0;}
bool ChunkReaderClass::Open_Micro_Chunk(){
    if(Micro_Active||remaining(*this)<2)return false;
    const auto position=File->Tell();MicroChunkHeader header{};
    if(!exact(File,&header,2)){seek(File,position);return false;}
    if(header.Length>remaining(*this)-2){seek(File,position);return false;}
    *Micro=header;Counters[Depth-1]+=2;Micro_Consumed=0;Micro_Active=true;return true;
}
bool ChunkReaderClass::Close_Micro_Chunk(){
    if(!Micro_Active||Depth<=0)return false;
    const auto left=remaining(*this);if(left<0||!Skip(static_cast<unsigned>(left)))return false;Micro_Active=false;return true;
}
std::uint32_t ChunkReaderClass::Cur_Micro_Chunk_Id(){return Micro_Active?Micro->Id:0;}
std::uint32_t ChunkReaderClass::Cur_Micro_Chunk_Length(){return Micro_Active?Micro->Length:0;}
bool ChunkReaderClass::Read(void* destination,std::int32_t bytes,std::int32_t* bytes_read){
    if(bytes_read)*bytes_read=0;
    if(bytes<0||(!destination&&bytes)||remaining(*this)<bytes)return false;
    auto* out=static_cast<std::uint8_t*>(destination);int total=0;
    while(total<bytes){const auto got=File->Read(out+total,static_cast<unsigned>(bytes-total));if(got<=0||got>bytes-total)break;
        total+=got;Counters[Depth-1]+=got;if(Micro_Active)Micro_Consumed+=got;}
    if(bytes_read)*bytes_read=total;return total==bytes;
}
bool ChunkReaderClass::Read_Dword(void* destination,std::int32_t* count){return Read(destination,4,count);}
bool ChunkReaderClass::Read_Three_Dwords(void* destination,std::int32_t* count){return Read(destination,12,count);}
bool ChunkReaderClass::Read_String(std::string* text,std::int32_t* count){
    if(count)*count=0;if(!text)return false;text->clear();const auto length=remaining(*this);if(length<=0)return false;
    std::string staged(length,'\0');if(!Read(staged.data(),length,count))return false;
    const auto end=staged.find('\0');if(end==std::string::npos)return false;staged.resize(end);text->swap(staged);return true;
}
bool ChunkReaderClass::Read_Engine_String(game_stl::String* text,std::int32_t* count){
    if(count)*count=0;if(!text)return false;const auto length=remaining(*this);if(length<0)return false;
    // Original220800 resizes to payload minus its terminator slot, then reads
    // the whole payload once. Embedded NULs do not change the logical size.
    if(!length)throw std::length_error("String payload has no terminator slot");
    const auto size=static_cast<std::uint64_t>(length-1),old_size=text->Size;
    if(size>text->Capacity){
        constexpr auto maximum=std::uint64_t{0x7fffffffffffffff};const auto old_capacity=text->Capacity;
        if(size>maximum)throw std::length_error("String size exceeded");
        const auto grown=old_capacity>maximum-(old_capacity>>1)?maximum:old_capacity+(old_capacity>>1);
        const auto capacity=(std::max)(size|15,grown);auto* fresh=static_cast<char*>(game_stl::Allocate_Bytes(capacity+1));
        if(old_size)std::memcpy(fresh,text->c_str(),old_size);
        if(text->Capacity>=16)game_stl::Deallocate_Bytes(text->Pointer,text->Capacity+1);
        text->Pointer=fresh;text->Capacity=capacity;
    }
    auto* data=text->Capacity>=16?text->Pointer:text->Buffer;
    if(size>old_size)std::memset(data+old_size,0,size-old_size);text->Size=size;data[size]=0;
    const auto got=File->Read(data,static_cast<std::uint32_t>(length));
    if(got==length){Counters[Depth-1]+=length;if(Micro_Active)Micro_Consumed+=length;if(count)*count=length;return true;}
    // A short raw read advances the file only. The original reports zero bytes
    // and leaves chunk counters unchanged, then empties the destination string.
    text->Size=0;data[0]=0;return false;
}
bool ChunkReaderClass::Read_WString(std::wstring* text,std::int32_t* count){
    static_assert(sizeof(wchar_t)==2);if(count)*count=0;if(!text)return false;text->clear();const auto length=remaining(*this);if(length<=0||length%2)return false;
    std::wstring staged(length/2,L'\0');if(!Read(staged.data(),length,count))return false;
    const auto end=staged.find(L'\0');if(end==std::wstring::npos)return false;staged.resize(end);text->swap(staged);return true;
}
bool ChunkReaderClass::Skip(std::uint32_t bytes){
    const auto left=remaining(*this);if(left<0||bytes>static_cast<unsigned>(left))return false;
    const auto before=File->Tell(),size=File->Size();if(before==UINT32_MAX||size==UINT32_MAX||before>size||bytes>size-before||!seek(File,before+bytes))return false;
    Counters[Depth-1]+=static_cast<int>(bytes);if(Micro_Active)Micro_Consumed+=static_cast<int>(bytes);return true;
}
const char* ChunkReaderClass::Get_Filename(){return File?File->Get_Filename():nullptr;}
std::uint32_t ChunkReaderClass::Get_File_Size(){return File?File->Size():0;}
std::uint32_t ChunkReaderClass::Get_Position(){return File?File->Tell():0;}

REIMPL_CONSTRUCTOR(0x140220280, ChunkReaderClass, FileClass*);
REIMPL_DESTRUCTOR(0x140220370, ChunkReaderClass);
REIMPL_DELETING_DESTRUCTOR(0x140220d90, ChunkReaderClass);
REIMPL_METHOD(0x1402204a0, ChunkReaderClass, Open_Chunk);
REIMPL_METHOD(0x140220520, ChunkReaderClass, Close_Chunk);
REIMPL_METHOD(0x1402205a0, ChunkReaderClass, Cur_Chunk_Id);
REIMPL_METHOD(0x1402205c0, ChunkReaderClass, Cur_Chunk_Length);
REIMPL_METHOD(0x140220610, ChunkReaderClass, Open_Micro_Chunk);
REIMPL_METHOD(0x1402206a0, ChunkReaderClass, Close_Micro_Chunk);
REIMPL_METHOD(0x140220710, ChunkReaderClass, Cur_Micro_Chunk_Id);
REIMPL_METHOD(0x140220720, ChunkReaderClass, Cur_Micro_Chunk_Length);
REIMPL_METHOD(0x140220730, ChunkReaderClass, Read);
REIMPL_METHOD(0x1402207e0, ChunkReaderClass, Read_Dword);
REIMPL_METHOD(0x140220b00, ChunkReaderClass, Read_Three_Dwords);
REIMPL_METHOD(0x140220800, ChunkReaderClass, Read_String);
REIMPL_METHOD(0x1402209a0, ChunkReaderClass, Read_WString);
REIMPL_METHOD(0x140220ce0, ChunkReaderClass, Skip);
REIMPL_METHOD(0x1402203d0, ChunkReaderClass, Get_Filename);
REIMPL_METHOD(0x1402203f0, ChunkReaderClass, Get_File_Size);
REIMPL_METHOD(0x140220460, ChunkReaderClass, Get_Position);
