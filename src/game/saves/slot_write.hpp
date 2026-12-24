#pragma once
#include "game/application/development_session.hpp"
#include "game/io/file_class.hpp"
#include "game/statics/msvc_stl.hpp"
#include <atomic>
#include <filesystem>

namespace engine::saves {
bool Write_Slot(void* metadata,const game_stl::WString* title);

// Keep incomplete bytes out of the slot. A unique file in the destination
// directory permits a same-volume rename and will never match the save filter.
class Slot_Output final : public FileClass {
    std::filesystem::path destination, pending;
    bool failed=false;
public:
    Slot_Output()=default;
    Slot_Output(const Slot_Output&)=delete;
    Slot_Output& operator=(const Slot_Output&)=delete;
    ~Slot_Output() override {
        // Discard dirty buffers on failure. Close() would retry the failed I/O.
        Reset();
        if(!pending.empty()) DeleteFileW(pending.c_str());
    }
    bool Begin(const std::filesystem::path& requested) {
        if(!pending.empty() || Is_Open() || !destination.empty())return false;
        destination=development::Extended_Path(development::Write_Path(requested));
        static std::atomic<unsigned long long> next{0};
        for(unsigned attempt=0;attempt<32;++attempt) {
            auto name=L".fork-save-"+std::to_wstring(GetCurrentProcessId())+L"-"+
                      std::to_wstring(next.fetch_add(1))+L".tmp";
            auto path=destination.parent_path()/name;
            HANDLE out=CreateFileW(path.c_str(),GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
            if(out==INVALID_HANDLE_VALUE) {
                if(GetLastError()==ERROR_FILE_EXISTS)continue;
                return false;
            }
            pending=std::move(path);
            Handle=out;
            Access=FILE_ACCESS_WRITE;
            Set_Write_Cache(4096);
            return true;
        }
        return false;
    }
    int Write(const void* data,std::uint32_t count) override {
        if(failed)return -1;
        const int written=FileClass::Write(data,count);
        if(written<0 || static_cast<std::uint32_t>(written)!=count)failed=true;
        return written;
    }
    bool Commit(bool replace) {
        if(failed || pending.empty() || !Is_Open() || !Flush_Write_Cache() ||
           !FlushFileBuffers(Handle) || !FileClass::Close())return false;
        const DWORD flags=MOVEFILE_WRITE_THROUGH | (replace ? MOVEFILE_REPLACE_EXISTING : 0);
        if(!MoveFileExW(pending.c_str(),destination.c_str(),flags))return false;
        pending.clear();
        return true;
    }
};
}
