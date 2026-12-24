#include "game/chunk/chunk_writer.hpp"
#include <cwchar>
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
bool ready(const ChunkWriterClass& w){return w.File&&w.File->Is_Open()&&!(w.Micro_Flag_29&0x80)&&w.Depth>=0&&w.Depth<=256;}
bool room(const ChunkWriterClass& w,std::uint32_t bytes){
    // Reserve space in every ancestor, including all currently uncharged child headers.
    std::uint64_t pending=bytes;
    for(int i=w.Depth-1;i>=0;--i){pending+=w.Headers[i].Size&kChunkSizeMask;if(pending>kChunkSizeMask)return false;pending+=8;}
    const auto position=w.File->Tell();return position!=UINT32_MAX&&std::uint64_t(position)+bytes<UINT32_MAX;
}
bool write(ChunkWriterClass& w,const void* source,std::uint32_t bytes,int* count=nullptr){
    if(count)*count=0;std::uint32_t total=0;const auto* input=static_cast<const std::uint8_t*>(source);
    while(total<bytes){const auto got=w.File->Write(input+total,bytes-total);if(got<=0||static_cast<unsigned>(got)>bytes-total){w.Micro_Flag_29|=0x80;break;}total+=got;}
    if(count)*count=static_cast<int>(total);return total==bytes;
}
bool patch(ChunkWriterClass& w,std::uint32_t position,const void* source,std::uint32_t bytes){
    const auto end=w.File->Tell();
    const bool moved=static_cast<std::uint32_t>(w.File->Seek(position,FILE_SEEK_SET))==position;
    const bool wrote=moved&&write(w,source,bytes);
    const bool restored=static_cast<std::uint32_t>(w.File->Seek(end,FILE_SEEK_SET))==end;
    if(!wrote||!restored)w.Micro_Flag_29|=0x80;return wrote&&restored;
}
}
ChunkWriterClass::ChunkWriterClass(FileClass* file):File(file),Depth(0),Counters(nullptr),Headers(nullptr),Micro_Active(false),Micro_Flag_29(0),Micro_Consumed(0),Micro(nullptr){
    Owned<std::int32_t> counters(static_cast<std::int32_t*>(foundation::Allocate(256*sizeof(std::int32_t))));
    Owned<ChunkHeader> headers(static_cast<ChunkHeader*>(foundation::Allocate(256*sizeof(ChunkHeader))));
    Owned<MicroChunkHeader> micro(static_cast<MicroChunkHeader*>(foundation::Allocate(sizeof(MicroChunkHeader))));
    std::memset(counters.get(),0,256*sizeof(std::int32_t));std::memset(headers.get(),0,256*sizeof(ChunkHeader));*micro={};
    if(!File||(!File->Is_Open()&&!File->Open(FILE_ACCESS_WRITE,false)))throw std::runtime_error("Chunk output open");
    Counters=counters.release();Headers=headers.release();Micro=micro.release();
}
ChunkWriterClass::~ChunkWriterClass(){foundation::Deallocate(Counters);foundation::Deallocate(Headers);foundation::Deallocate(Micro);}
bool ChunkWriterClass::Begin_Chunk(std::uint32_t id){
    if(!ready(*this)||Depth>=256||Micro_Active||!room(*this,8))return false;
    const auto position=File->Tell();ChunkHeader header{id,0};if(!write(*this,&header,8))return false;
    if(Depth)Headers[Depth-1].Size|=kChunkHasSubchunks;Counters[Depth]=static_cast<int>(position);Headers[Depth]=header;++Depth;return true;
}
bool ChunkWriterClass::End_Chunk(){
    if(!ready(*this)||!Depth||Micro_Active)return false;
    const auto index=Depth-1;if(!patch(*this,static_cast<unsigned>(Counters[index]),&Headers[index],8))return false;
    --Depth;if(Depth)Headers[Depth-1].Size+=(Headers[index].Size&kChunkSizeMask)+8;Micro_Flag_29=0;return true;
}
bool ChunkWriterClass::Begin_Micro_Chunk(std::uint8_t id){
    if(!ready(*this)||!Depth||Micro_Active||!room(*this,2))return false;
    const auto position=File->Tell();MicroChunkHeader header{id,0};if(!write(*this,&header,2))return false;
    Headers[Depth-1].Size+=2;*Micro=header;Micro_Consumed=static_cast<int>(position);Micro_Active=true;return true;
}
bool ChunkWriterClass::End_Micro_Chunk(){
    if(!ready(*this)||!Micro_Active)return false;
    if(!patch(*this,static_cast<unsigned>(Micro_Consumed),Micro,2))return false;Micro_Active=false;Micro_Flag_29=1;return true;
}
bool ChunkWriterClass::Write(const void* source,std::int32_t bytes,std::int32_t* count){
    if(count)*count=0;if(!ready(*this)||!Depth||bytes<0||(!source&&bytes)||!room(*this,static_cast<unsigned>(bytes))||(Micro_Active&&bytes>255-Micro->Length))return false;
    int total=0;const bool result=write(*this,source,static_cast<unsigned>(bytes),&total);Headers[Depth-1].Size+=total;if(Micro_Active)Micro->Length=static_cast<std::uint8_t>(Micro->Length+total);if(count)*count=total;return result;
}
bool ChunkWriterClass::Write_String(const char* text,std::int32_t* count){
    if(count)*count=0;if(!text)return false;const auto length=std::strlen(text);return length<INT_MAX&&Write(text,static_cast<int>(length+1),count);
}
bool ChunkWriterClass::Write_WString(const wchar_t* text,std::int32_t* count){
    static_assert(sizeof(wchar_t)==2);if(count)*count=0;if(!text)return false;const auto length=std::wcslen(text);return length<INT_MAX/2&&Write(text,static_cast<int>((length+1)*2),count);
}

REIMPL_CONSTRUCTOR(0x14021fcc0, ChunkWriterClass, FileClass*);
REIMPL_DESTRUCTOR(0x14021fdc0, ChunkWriterClass);
REIMPL_DELETING_DESTRUCTOR(0x140220e10, ChunkWriterClass);
REIMPL_METHOD(0x14021fe20, ChunkWriterClass, Begin_Chunk);
REIMPL_METHOD(0x14021feb0, ChunkWriterClass, End_Chunk);
REIMPL_METHOD(0x14021ffa0, ChunkWriterClass, Begin_Micro_Chunk);
REIMPL_METHOD(0x140220030, ChunkWriterClass, End_Micro_Chunk);
REIMPL_METHOD(0x1402200b0, ChunkWriterClass, Write);
REIMPL_METHOD(0x140220140, ChunkWriterClass, Write_String);
REIMPL_METHOD(0x1402201e0, ChunkWriterClass, Write_WString);
