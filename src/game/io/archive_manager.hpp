#pragma once
// Mounted MEG archives and the member files opened from them, reached through
// native The_Archive_Manager owner. The former image address is retired.
#include <cstddef>
#include <cstdint>
#include <list>
#include <string>
#include <vector>

#include "core/hook.hpp"
#include "game/core/thread_lock.hpp"
#include "game/io/file_class.hpp"
#include "game/mega/mega_file.hpp"

// A mounted archive as listed by the manager.
struct MountedArchiveStruct {
    std::string Filename;    // +0x00
    std::uint32_t Id;        // +0x20
    MegaFileClass Archive;   // +0x28
    int Status;              // +0x140 nonzero: not searched
};
static_assert(sizeof(MountedArchiveStruct) == 0x148);
static_assert(offsetof(MountedArchiveStruct, Status) == 0x140);

// A member opened through the manager. The stream is the FileClass handed
// back to callers as the member handle.
struct OpenArchiveMemberStruct {
    std::string Filename;
    FileClass* Stream;
    MountedArchiveStruct* Mounted;
    int Index;
};
static_assert(sizeof(OpenArchiveMemberStruct) == 0x38);

struct ArchiveMemberInfo { std::string Name; std::uint32_t Size; };

class ArchiveManagerClass {
public:
    ArchiveManagerClass();
    ~ArchiveManagerClass();
    ArchiveManagerClass(const ArchiveManagerClass&)=delete;
    ArchiveManagerClass& operator=(const ArchiveManagerClass&)=delete;
    std::int32_t Mount(const std::string&,std::uint32_t mode=0,std::uint32_t flags=0);
    bool Unmount(std::int32_t);
    bool Unmount(const std::string&);
    bool Clear();
    bool Contains(const std::string&);
    std::vector<ArchiveMemberInfo> Snapshot_Directory(const std::string& normalized_directory);
    void Close_Members(MountedArchiveStruct* mounted=nullptr);
    void* File_Handle(FileClass*);
    FileClass* Open_File(const std::string& name);
    bool Close_File(FileClass* stream);
    std::uint32_t Read_File(FileClass* stream, void* buffer, std::uint32_t bytes);
    std::uint32_t Seek_File(FileClass* stream, std::uint32_t offset, int origin);
    std::uint32_t File_Size(FileClass* stream);

    std::list<MountedArchiveStruct*> Archives;        // +0x00
    std::list<OpenArchiveMemberStruct> OpenMembers;   // +0x10
    // Native monotonically advancing mount ID source.
    std::uint64_t Unknown20;                          // +0x20
    ThreadLockMutexClass Lock;                        // +0x28
};
static_assert(sizeof(ArchiveManagerClass) == 0x38);
static_assert(offsetof(ArchiveManagerClass, Lock) == 0x28);

ArchiveManagerClass*& The_Archive_Manager();
std::string Normalize_Archive_Path(const std::string&);
