#pragma once
// RAMFileClass: FileClass backed by a growable heap block instead of a disk
// handle. RTTI name RAMFileClass; vtable 0x140853448; 0xa0 bytes. Slots 2, 3
// and 10 (Open_Name, Open_String, Get_Filename) are inherited from FileClass.
#include <cstddef>
#include <cstdint>
#include <string>

#include "game/io/file_class.hpp"

class RAMFileClass : public FileClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140853448;

    RAMFileClass();
    explicit RAMFileClass(const char* filename);
    explicit RAMFileClass(const std::string& filename);
    ~RAMFileClass() override;

    // Vtable slot 1. Read (0) and write (1) only; `archive_only` is ignored.
    bool Open(int access, bool archive_only) override;
    // Vtable slot 4. Clears only the open flag; the data is kept.
    bool Close() override;
    // Vtable slot 5. Reads regardless of the access mode.
    int Read(void* buffer, std::uint32_t bytes) override;
    // Vtable slot 6. Writes only in write mode, growing the buffer as needed.
    int Write(const void* buffer, std::uint32_t bytes) override;
    // Signed CUR/END deltas; SET is an absolute offset. Sparse writes zero gaps.
    // Vtable slot 7.
    int Seek(std::uint32_t offset, int origin) override;
    // Vtable slot 8.
    std::uint32_t Tell() override;
    // Vtable slot 9. Logical length, regardless of the open state.
    std::uint32_t Size() override;
    // Vtable slot 11. Reports the memory open flag, not FileClass::Handle.
    bool Is_Open() override;
    // Vtable slot 12. The original slot points at a shared stub (0x14017d070)
    // that returns 0; this declaration returns 0 as well.
    std::uint64_t Get_Date_Time() override;

    // Vtable slots 13 and 14 are new virtuals. The original names are unknown;
    // both return false in the original.
    virtual bool Is_Archive_Member();
    virtual bool Is_Disk_Backed();

    // Non-virtual helpers. Names are not original.
    void Grow_Buffer(int needed);
    void Copy_From_File(FileClass* source);

    void* Buffer;       // +0x88 foundation-owned block, 0x10000 bytes initially
    int Offset;         // +0x90 read/write position
    int Length;         // +0x94 logical size
    int Capacity;       // +0x98 bytes allocated in Buffer
    bool Memory_Open;   // +0x9c open flag, separate from FileClass::Handle
};

static_assert(sizeof(RAMFileClass) == 0xa0);
static_assert(offsetof(RAMFileClass, Buffer) == 0x88);
static_assert(offsetof(RAMFileClass, Offset) == 0x90);
static_assert(offsetof(RAMFileClass, Length) == 0x94);
static_assert(offsetof(RAMFileClass, Capacity) == 0x98);
static_assert(offsetof(RAMFileClass, Memory_Open) == 0x9c);
