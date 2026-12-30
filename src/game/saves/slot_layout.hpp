#pragma once
#include "game/chunk/chunk_reader.hpp"
#include "game/ramfile/ram_file_class.hpp"
#include <climits>
#include <cstdint>
#include <stdexcept>
#include <string>

namespace engine::saves {
struct Slot_Layout {
    std::wstring Title;
    std::uint32_t Version=0;
    bool Galactic=false;
};
namespace slot_layout {
// Open_Chunk and Open_Micro_Chunk return false for both EOF and a malformed
// header. Charge the exact parent extent before accepting either loop.
inline bool Metadata(ChunkReaderClass& reader,Slot_Layout& layout) {
    const auto end=reader.Get_Position()+reader.Cur_Chunk_Length();
    bool title=false;
    while(reader.Open_Micro_Chunk()) {
        switch(reader.Cur_Micro_Chunk_Id()) {
        case 0:
            if(title || !reader.Read_WString(&layout.Title,nullptr) || layout.Title.empty())return false;
            title=true;
            break;
        case 6:
            if(reader.Cur_Micro_Chunk_Length()!=4 || !reader.Read_Dword(&layout.Version,nullptr))return false;
            break;
        }
        if(!reader.Close_Micro_Chunk())return false;
    }
    return title && reader.Get_Position()==end;
}
inline bool Children(ChunkReaderClass& reader,std::uint32_t required) {
    const auto end=reader.Get_Position()+reader.Cur_Chunk_Length();
    bool found=false;
    while(reader.Open_Chunk()) {
        if(reader.Cur_Chunk_Id()==required && reader.Cur_Chunk_Length())found=true;
        if(!reader.Close_Chunk())return false;
    }
    return found && reader.Get_Position()==end;
}
// Match the fields whose failure propagates from Load_Player. Inspect
// them on the immutable snapshot, before freeing the current mode. Unknown
// top-level extensions still belong to the native reader.
inline bool Player_Field(std::uint32_t chunk,std::uint32_t field,std::uint32_t bytes) noexcept {
    switch(chunk) {
    case 0:
        if(field==10)return bytes>=8;
        if(field==20)return bytes>=4;
        return true;
    case 0x22: case 0x24: case 0x26:return field==chunk+1 && bytes>=4;
    case 0xf:return field==0x2a && bytes>=4;
    case 0x10:return field==0x2b && bytes>=4;
    case 0x13:return field<10 && bytes%4==0;
    case 0x16:return (field==0x3e || field==0x3f) && bytes>=4;
    default:return true;
    }
}
// Load_Tactical_AI_Owner_TV registers the saved address in field 1.
// A truncated identity must fail before the previous mode is torn down.
template<class Reader> bool AI_Owner(Reader& reader) {
    const auto end=reader.Get_Position()+reader.Cur_Chunk_Length();
    while(reader.Open_Chunk()) {
        if(reader.Cur_Chunk_Id()==0) {
            const auto stop=reader.Get_Position()+reader.Cur_Chunk_Length();
            while(reader.Open_Micro_Chunk()) {
                const auto field=reader.Cur_Micro_Chunk_Id();
                const auto bytes=reader.Cur_Micro_Chunk_Length();
                if((field==1 && bytes<8) || (field==2 && bytes<4) ||
                   !reader.Close_Micro_Chunk())return false;
            }
            if(reader.Get_Position()!=stop)return false;
        }
        if(!reader.Close_Chunk())return false;
    }
    return reader.Get_Position()==end;
}
template<class Reader> bool Player(Reader& reader) {
    const auto end=reader.Get_Position()+reader.Cur_Chunk_Length();
    bool record=false;
    while(reader.Open_Chunk()) {
        const auto id=reader.Cur_Chunk_Id();
        switch(id) {
        case 1:
            if(!AI_Owner(reader))return false;
            break;
        case 0: case 0x22: case 0x24: case 0x26: case 0xf: case 0x10: case 0x13: case 0x16: {
            const auto stop=reader.Get_Position()+reader.Cur_Chunk_Length();
            while(reader.Open_Micro_Chunk()) {
                if(!Player_Field(id,reader.Cur_Micro_Chunk_Id(),reader.Cur_Micro_Chunk_Length()) ||
                   !reader.Close_Micro_Chunk())return false;
            }
            if(reader.Get_Position()!=stop)return false;
            if(id==0 && reader.Cur_Chunk_Length())record=true;
            break;
        }
        }
        if(!reader.Close_Chunk())return false;
    }
    return record && reader.Get_Position()==end;
}
template<class Reader> bool Players(Reader& reader) {
    const auto end=reader.Get_Position()+reader.Cur_Chunk_Length();
    bool found=false;
    while(reader.Open_Chunk()) {
        if(reader.Cur_Chunk_Id()==1) {
            if(!Player(reader))return false;
            found=true;
        }
        if(!reader.Close_Chunk())return false;
    }
    return found && reader.Get_Position()==end;
}
inline bool Manager(ChunkReaderClass& reader,Slot_Layout& layout) {
    const auto end=reader.Get_Position()+reader.Cur_Chunk_Length();
    std::uint32_t count=0,declared=0,loaded=0,direction=0;
    while(reader.Open_Chunk()) {
        const auto id=reader.Cur_Chunk_Id();
        if(id==1) {
            if(count)return false;
            const auto stop=reader.Get_Position()+reader.Cur_Chunk_Length();
            while(reader.Open_Micro_Chunk()) {
                const auto field=reader.Cur_Micro_Chunk_Id();
                if(field==4) {
                    if(count || reader.Cur_Micro_Chunk_Length()!=4 || !reader.Read_Dword(&count,nullptr) ||
                       !count || count>INT_MAX-1000)return false;
                } else if(field==2 || field==0x1c) {
                    // AAU accepts both the forward and the reversed mode list.
                    std::uint32_t kind=0;
                    if((direction && direction!=field) || reader.Cur_Micro_Chunk_Length()!=4 ||
                       !reader.Read_Dword(&kind,nullptr) || kind>=3)return false;
                    direction=field;
                    if(kind==0)layout.Galactic=true;
                    ++declared;
                }
                if(!reader.Close_Micro_Chunk())return false;
            }
            if(reader.Get_Position()!=stop || !count || declared!=count)return false;
        } else if(id>=1000 && (!count || id-1000<count)) {
            if(!count || loaded>=count || id-1000!=(direction==2?loaded:count-1-loaded) ||
               !Children(reader,0))return false;
            ++loaded;
        }
        if(!reader.Close_Chunk())return false;
    }
    return count && loaded==count && reader.Get_Position()==end;
}
}
// No changes to the mode stack, save metadata, fixups or simulation here.
// Success rewinds this exact RAM snapshot to the first top-level chunk.
inline bool Inspect_Slot(RAMFileClass& memory,Slot_Layout& layout) {
    layout={};
    std::uint32_t header[6]{};
    if(!memory.Is_Open() || memory.Seek(0,FILE_SEEK_SET)!=0 ||
       memory.Read(header,sizeof header)!=static_cast<int>(sizeof header))return false;
    std::uint32_t start=0;
    if(header[0]==0x484d4752u) {
        if(header[1]!=1 || header[2]!=0x2028 || header[3] ||
           memory.Size()<0x2028 || header[5]>memory.Size()-0x2028)return false;
        start=0x2028+header[5];
    }
    if(memory.Seek(start,FILE_SEEK_SET)!=static_cast<int>(start))return false;
    ChunkReaderClass reader(&memory);
    constexpr std::uint32_t order[]={1000,1002,1001,1003,1004};
    unsigned next=0;
    while(reader.Open_Chunk()) {
        const auto id=reader.Cur_Chunk_Id();
        if(id>=1000 && id<=1004) {
            if(next>=5 || order[next++]!=id)return false;
            if(id==1000 && !slot_layout::Metadata(reader,layout))return false;
            if(id==1002 && !slot_layout::Players(reader))return false;
            if(id==1001 && !slot_layout::Manager(reader,layout))return false;
            if(id==1003 && !slot_layout::Children(reader,0))return false;
            if(id==1004 && !slot_layout::Children(reader,1))return false;
        }
        if(!reader.Close_Chunk())return false;
    }
    return next==5 && memory.Tell()==memory.Size() &&
           memory.Seek(start,FILE_SEEK_SET)==static_cast<int>(start);
}
inline bool Read_Slot_Snapshot(FileClass& source,RAMFileClass& memory,Slot_Layout& layout) {
    if(!source.Is_Open() || source.Size()>INT_MAX || source.Tell()!=0 || memory.Is_Open())return false;
    try {
        memory.Copy_From_File(&source);
    } catch(const std::length_error&) {
        return false;
    } catch(const std::runtime_error&) {
        return false; // Short read. Do not touch the running campaign.
    }
    return Inspect_Slot(memory,layout);
}
}
