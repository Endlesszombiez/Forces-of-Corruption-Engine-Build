#pragma once
// FileClass: Win32 file with transparent fallback to mounted archives (MEG),
// alternate Data roots, an optional sparse write cache and text line reading.
// RTTI name FileClass; vtable 0x140852720; 0x88 bytes. RAMFileClass derives.
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

#include "game/io/dynamic_vector.hpp"

enum FileAccess : int {
    FILE_ACCESS_CLOSED = -1,
    FILE_ACCESS_READ = 0,
    FILE_ACCESS_WRITE = 1,
};

enum FileSeek : int {
    FILE_SEEK_SET = 0,
    FILE_SEEK_CUR = 1,
    FILE_SEEK_END = 2,
};

class FileClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140852720;
    // ArchiveStream value when the file is not an archive member.
    static inline FileClass* const kNoStream = reinterpret_cast<FileClass*>(~std::uintptr_t{0});

    FileClass();
    explicit FileClass(const char* filename);
    explicit FileClass(const std::string& filename);
    virtual ~FileClass();

    // Reopens the remembered filename.
    virtual bool Open(int access, bool archive_only);
    virtual bool Open_Name(const char* filename, int access, bool archive_only, bool append);
    // Read access tries the priority Data roots, then the plain path, then
    // mounted archives, then the fallback Data roots. `archive_only` skips
    // both disk opens. Write access truncates unless `append`.
    virtual bool Open_String(const std::string& filename, int access, bool archive_only, bool append);
    virtual bool Close();
    virtual int Read(void* buffer, std::uint32_t bytes);
    virtual int Write(const void* buffer, std::uint32_t bytes);
    virtual int Seek(std::uint32_t offset, int origin);
    virtual std::uint32_t Tell();
    virtual std::uint32_t Size();
    virtual const char* Get_Filename();
    virtual bool Is_Open();
    // FILETIME of the last write as a 64-bit value; 0 for archive members.
    virtual std::uint64_t Get_Date_Time();

    // Win32 handle backing this file, following archive member streams down
    // to the .meg file; INVALID_HANDLE_VALUE when closed.
    void* Get_OS_Handle();
    void Set_Write_Cache(std::uint32_t bytes);
    void Set_Unicode(bool unicode);
    bool Read_Line(std::string& line);
    bool Read_Line(std::wstring& line);

    // Roots whose "<root>\Data\<rest>" replaces a "Data\<rest>" name.
    static DynamicVectorClass<std::string>& Priority_Data_Roots();
    static DynamicVectorClass<std::string>& Fallback_Data_Roots();
    static std::vector<std::string> Data_Roots_Snapshot(bool priority);
    static void Clear_Priority_Data_Roots();
    static void Clear_Fallback_Data_Roots();
    static void Add_Priority_Data_Root(const std::string& root);
    static void Add_Fallback_Data_Root(const std::string& root);

    // Members stay public: replacement thunks call them from outside the class.
    void Reset();
    bool Flush_Write_Cache();
    bool Search_Roots(const std::string& filename, std::string& found,
                      DynamicVectorClass<std::string>& roots);
    bool Read_Line_Internal(std::string* narrow, std::wstring* wide);

    int Access;                     // +0x08 FileAccess
    void* Handle;                   // +0x10 Win32 HANDLE or INVALID_HANDLE_VALUE
    bool InArchive;                 // +0x18
    std::string Filename;           // +0x20 resolved path
    FileClass* ArchiveStream;       // +0x40 archive member stream or kNoStream
    bool Unicode;                   // +0x48 Read_Line decodes UTF-16 units
    char* LineBuffer;               // +0x50 0x1000-byte read-ahead for Read_Line
    int LinePos;                    // +0x58 units consumed from LineBuffer
    int LineBytes;                  // +0x5c bytes valid in LineBuffer
    std::uint32_t CacheSize;        // +0x60 write cache capacity (0 = unbuffered)
    std::uint8_t* Cache;            // +0x68
    std::uint8_t* CacheDirty;       // +0x70 nonzero per cached byte awaiting write
    std::uint32_t CacheStart;       // +0x78 file offset of Cache[0]
    std::uint32_t CacheUsed;        // +0x7c high-water mark within Cache
    std::uint32_t Position;         // +0x80 logical position while cached
};

static_assert(sizeof(FileClass) == 0x88);
static_assert(offsetof(FileClass, Access) == 0x08);
static_assert(offsetof(FileClass, Filename) == 0x20);
static_assert(offsetof(FileClass, ArchiveStream) == 0x40);
static_assert(offsetof(FileClass, LineBuffer) == 0x50);
static_assert(offsetof(FileClass, LineBytes) == 0x5c);
static_assert(offsetof(FileClass, CacheDirty) == 0x70);
static_assert(offsetof(FileClass, Position) == 0x80);
