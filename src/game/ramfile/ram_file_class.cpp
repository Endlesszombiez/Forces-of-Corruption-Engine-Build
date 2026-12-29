#include "game/ramfile/ram_file_class.hpp"
#include "game/foundation/memory.hpp"
#include "core/hook.hpp"
#include <algorithm>
#include <cstring>
#include <limits>
#include <memory>
#include <stdexcept>
namespace {
constexpr int kBlock=65536;
struct Free {void operator()(void* p)const noexcept{foundation::Deallocate(p);}};
using Block=std::unique_ptr<std::uint8_t,Free>;
int capacity_for(std::uint64_t needed){if(needed>INT_MAX)throw std::length_error("RAM file size");const auto rounded=(needed+65535)&~std::uint64_t(65535);return static_cast<int>((std::min)(rounded,std::uint64_t(INT_MAX)));}
}
RAMFileClass::RAMFileClass():Buffer(nullptr),Offset(0),Length(0),Capacity(0),Memory_Open(false){}
RAMFileClass::RAMFileClass(const char* name):FileClass(name),Buffer(nullptr),Offset(0),Length(0),Capacity(0),Memory_Open(false){}
RAMFileClass::RAMFileClass(const std::string& name):FileClass(name),Buffer(nullptr),Offset(0),Length(0),Capacity(0),Memory_Open(false){}
RAMFileClass::~RAMFileClass(){foundation::Deallocate(Buffer);Buffer=nullptr;}
bool RAMFileClass::Open(int access,bool){
    if(static_cast<unsigned>(access)>1)return false;
    if(!Buffer){auto* data=foundation::Allocate(kBlock);Buffer=data;Capacity=kBlock;}
    foundation::Deallocate(LineBuffer);LineBuffer=nullptr;LinePos=LineBytes=0;
    Memory_Open=true;Offset=0;if(access==FILE_ACCESS_WRITE)Length=0;Access=access;return true;
}
bool RAMFileClass::Close(){Memory_Open=false;foundation::Deallocate(LineBuffer);LineBuffer=nullptr;LinePos=LineBytes=0;return true;}
int RAMFileClass::Read(void* output,std::uint32_t bytes){
    if(!Memory_Open||!Buffer||(!output&&bytes)||bytes>INT_MAX)return 0;
    auto* out=static_cast<std::uint8_t*>(output);std::uint32_t copied=0;
    const int consumed=LinePos*(Unicode?2:1);
    if(LineBuffer&&consumed<LineBytes){copied=(std::min)(bytes,static_cast<std::uint32_t>(LineBytes-consumed));
        if(copied)std::memmove(out,LineBuffer+consumed,copied);
        if(Unicode){LinePos=consumed;Unicode=false;}LinePos+=static_cast<int>(copied);}
    const auto count=(std::min)(bytes-copied,static_cast<std::uint32_t>((std::max)(Length-Offset,0)));
    if(count)std::memmove(out+copied,static_cast<std::uint8_t*>(Buffer)+Offset,count);Offset+=static_cast<int>(count);return static_cast<int>(copied+count);
}
int RAMFileClass::Write(const void* input,std::uint32_t bytes){
    if(!Memory_Open||!Buffer||Access!=FILE_ACCESS_WRITE||(!input&&bytes)||std::uint64_t(Tell())+bytes>INT_MAX)return 0;
    if(!bytes)return 0;
    const auto position=static_cast<int>(Tell());
    // A caller may copy from the current RAM buffer while growth moves it.
    Block copy;const auto address=reinterpret_cast<std::uintptr_t>(input),begin=reinterpret_cast<std::uintptr_t>(Buffer);
    if(address>=begin && address<begin+static_cast<unsigned>(Capacity)){
        if(std::uint64_t(address-begin)+bytes>static_cast<unsigned>(Capacity))return 0;
        copy.reset(static_cast<std::uint8_t*>(foundation::Allocate(bytes)));std::memcpy(copy.get(),input,bytes);input=copy.get();
    }
    const auto end=position+static_cast<int>(bytes);if(end>Capacity)Grow_Buffer(end-Capacity);
    Offset=position;LinePos=LineBytes=0;
    if(Offset>Length)std::memset(static_cast<std::uint8_t*>(Buffer)+Length,0,Offset-Length);
    std::memmove(static_cast<std::uint8_t*>(Buffer)+Offset,input,bytes);Offset=end;Length=(std::max)(Length,end);return static_cast<int>(bytes);
}
int RAMFileClass::Seek(std::uint32_t offset,int origin){
    if(!Memory_Open||static_cast<unsigned>(origin)>FILE_SEEK_END)return -1;
    const std::int64_t target=origin==FILE_SEEK_SET?std::int64_t(offset):(origin==FILE_SEEK_CUR?std::int64_t(Tell()):std::int64_t(Length))+static_cast<std::int32_t>(offset);
    if(target<0||target>INT_MAX)return -1;Offset=static_cast<int>(target);LinePos=LineBytes=0;return Offset;
}
std::uint32_t RAMFileClass::Tell(){return static_cast<std::uint32_t>(Offset-(LineBuffer?(std::max)(LineBytes-LinePos*(Unicode?2:1),0):0));}
std::uint32_t RAMFileClass::Size(){return static_cast<std::uint32_t>(Length);}
bool RAMFileClass::Is_Open(){return Memory_Open;}
std::uint64_t RAMFileClass::Get_Date_Time(){return 0;}
bool RAMFileClass::Is_Archive_Member(){return false;}
bool RAMFileClass::Is_Disk_Backed(){return false;}
void RAMFileClass::Grow_Buffer(int needed){
    if(needed<=0)return;const auto capacity=capacity_for(std::uint64_t(Capacity)+static_cast<unsigned>(needed));
    Block staged(static_cast<std::uint8_t*>(foundation::Allocate(capacity)));if(Length)std::memcpy(staged.get(),Buffer,Length);
    foundation::Deallocate(Buffer);Buffer=staged.release();Capacity=capacity;
}
void RAMFileClass::Copy_From_File(FileClass* source){
    if(!source||source==this||!source->Is_Open())throw std::invalid_argument("RAM file source");
    const auto size=source->Size();if(size>INT_MAX)throw std::length_error("RAM file source size");
    const int position=Memory_Open?static_cast<int>(Tell()):0;const auto end=std::uint64_t(position)+size;if(end>INT_MAX)throw std::length_error("RAM file copy size");
    if(!size){if(!Memory_Open)Open(FILE_ACCESS_READ,false);return;}
    // On growth, stage the read directly in the final allocation. Keep
    // Buffer alive and untouched until the last byte succeeds, even if
    // the source aliases the old storage. In-place overwrites still stage.
    const bool grow=!Buffer || end>static_cast<unsigned>(Capacity);
    const int capacity=grow ? capacity_for(end) : Capacity;
    Block data(static_cast<std::uint8_t*>(foundation::Allocate(grow ? capacity : size)));
    auto* dest=data.get()+(grow ? position : 0);
    std::uint32_t got=0;
    while(got<size){
        const auto read=source->Read(dest+got,size-got);
        if(read<=0 || static_cast<unsigned>(read)>size-got)throw std::runtime_error("Short RAM file source");
        got+=read;
    }
    if(grow){
        const auto prefix=(std::min)(Length,position);
        if(prefix)std::memcpy(data.get(),Buffer,prefix);
        foundation::Deallocate(Buffer);Buffer=data.release();Capacity=capacity;
    } else std::memcpy(static_cast<std::uint8_t*>(Buffer)+position,dest,size);
    if(position>Length)std::memset(static_cast<std::uint8_t*>(Buffer)+Length,0,position-Length);
    Offset=position;LinePos=LineBytes=0;Length=(std::max)(Length,static_cast<int>(end));
    if(!Memory_Open){Memory_Open=true;Offset=0;Access=FILE_ACCESS_READ;}
    // Copy_From_File fills at the current offset and leaves that offset in place.
}

REIMPL_CONSTRUCTOR(0x1402227e0, RAMFileClass);
REIMPL_CONSTRUCTOR(0x140222830, RAMFileClass, const char*);
REIMPL_CONSTRUCTOR(0x140222880, RAMFileClass, const std::string&);
REIMPL_DESTRUCTOR(0x1402228d0, RAMFileClass);
REIMPL_DELETING_DESTRUCTOR(0x140222d90, RAMFileClass);
REIMPL_METHOD(0x140222950, RAMFileClass, Open);
REIMPL_METHOD(0x1402229e0, RAMFileClass, Close);
REIMPL_METHOD(0x140222a00, RAMFileClass, Read);
REIMPL_METHOD(0x140222a70, RAMFileClass, Write);
REIMPL_METHOD(0x140222b30, RAMFileClass, Seek);
REIMPL_METHOD(0x140222be0, RAMFileClass, Tell);
REIMPL_METHOD(0x140222bf0, RAMFileClass, Size);
REIMPL_METHOD(0x140222e10, RAMFileClass, Is_Open);
REIMPL_METHOD(0x140222940, RAMFileClass, Is_Archive_Member);
REIMPL_METHOD(0x140222930, RAMFileClass, Is_Disk_Backed);
REIMPL_METHOD(0x140222d30, RAMFileClass, Grow_Buffer);
REIMPL_METHOD(0x140222c30, RAMFileClass, Copy_From_File);
