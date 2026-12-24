#pragma once
// MEG archive reader. The archive manager (io/archive_manager.hpp) embeds it
// by value in MountedArchiveStruct at +0x28, so the layout must not change.
//
// Native compiler dispatch is retained. File operations are inherited; the
// virtual destructor owns and releases the archive index and payload.
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

#include "core/hook.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/io/file_class.hpp"

// One MEG file record: 0x14 bytes. Records are sorted by Crc for lookup, and
// Start is the member's byte offset within the .meg file.
struct MegaFileRecord {
    std::uint32_t Crc;
    std::uint32_t Index;
    std::uint32_t Size;
    std::uint32_t Start;
    std::uint32_t NameIndex;   // index into the name table
};
static_assert(sizeof(MegaFileRecord) == 0x14);

// An open MEG archive: a FileClass on the .meg plus its decoded index.
class MegaFileClass : public FileClass {
public:
    MegaFileClass();
    explicit MegaFileClass(const char* archive_name);
    explicit MegaFileClass(const std::string& archive_name);
    ~MegaFileClass();

    // Opens the archive and loads its index. Mode 0 keeps the .meg open and
    // reads members from it; mode 1 reads the whole payload into MappedData.
    bool Open_Archive(const std::string& name, std::uint32_t mode);
    bool Open_Archive_Name(const char* name, std::uint32_t mode);
    // Reopens the archive named by ArchiveName.
    bool Reopen_Archive(std::uint32_t mode);
    // Closes the .meg (mode 0) and frees the index, mapped payload and member
    // buffers. Reports backing-file close failure.
    bool Close_Archive();
    // Releases the index and backing resources and forgets the archive name.
    void Reset_Index();

    // Member index of a file name, or -1.
    int Find_Member(const std::string& name);
    int Find_Normalized_Member(const std::string& key, std::uint32_t crc);
    // A new bounded stream with an independent member-relative cursor.
    FileClass* Open_Member(int index);
    std::uint32_t Member_Size(int index);
    std::uint32_t Member_Checksum(int index);
    void Get_Member_Name(int index, std::string& name);
    int Tell_Member(int index, FileClass* stream);
    std::uint32_t Read_Member(int index, FileClass* stream, void* buffer, std::uint32_t bytes);
    std::uint32_t Seek_Member(int index, FileClass* stream, std::uint32_t offset, int origin);
    // Mode 1: pointer into the mapped payload, remembered for Release_Member.
    void* Map_Member(int index);
    // Mode 0: the whole member copied into a new buffer, remembered for Release_Member.
    void* Load_Member(int index);
    bool Release_Member(void* data);

    int Mode;                         // +0x88 -1 closed, 0 open .meg, 1 mapped payload
    bool SortedByCrc = false;          // +0x8c in the alignment gap before ArchiveName
    std::string ArchiveName;          // +0x90
    std::vector<std::string> Names;   // +0xb0 names indexed by MegaFileRecord::NameIndex
    std::uint32_t RecordCount;        // +0xc8
    std::uint32_t MappedOrigin;       // +0xcc bytes of archive header consumed by the load
    MegaFileRecord* Records;          // +0xd0
    std::uint32_t* Positions;         // +0xd8 per-member read position (mode 0 and member seeks)
    std::uint8_t* MappedData;         // +0xe0 mode 1 payload
    DynamicVectorClass<void*> MappedPointers;  // +0xe8 pointers from Map_Member (not owned)
    DynamicVectorClass<void*> LoadedBuffers;   // +0x100 buffers from Load_Member (owned)
};

static_assert(sizeof(MegaFileClass) == 0x118);
static_assert(offsetof(MegaFileClass, Mode) == 0x88);
static_assert(offsetof(MegaFileClass, ArchiveName) == 0x90);
static_assert(offsetof(MegaFileClass, Names) == 0xb0);
static_assert(offsetof(MegaFileClass, RecordCount) == 0xc8);
static_assert(offsetof(MegaFileClass, MappedOrigin) == 0xcc);
static_assert(offsetof(MegaFileClass, Records) == 0xd0);
static_assert(offsetof(MegaFileClass, Positions) == 0xd8);
static_assert(offsetof(MegaFileClass, MappedData) == 0xe0);
static_assert(offsetof(MegaFileClass, MappedPointers) == 0xe8);
static_assert(offsetof(MegaFileClass, LoadedBuffers) == 0x100);
