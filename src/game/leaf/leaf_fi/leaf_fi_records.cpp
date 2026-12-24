// Leaf group fi: dynamic-vector appends, a keyed record table, the owned-mutex
// release and a wide-name formatter. Original names are unknown for all of them;
// the names describe what each routine does.

#include "core/hook.hpp"
#include "game/core/debug.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"

#include <cstddef>
#include <cstdint>
#include <windows.h>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"

namespace leaf_f {
// 0x140202370 (leaf_f_records.cpp): sets the int at +0 and the flag at +4 of an IntWordRecord.
IntWordRecord* Init_Int_Word_Record(IntWordRecord* self, std::int32_t value, std::uint16_t flag);
}  // namespace leaf_f

namespace leaf_fi {
namespace {

// Appends a copy of *element to a DynamicVectorClass. When the count is at least
// the capacity, the vector grows through 0x140339350 to capacity + max(capacity / 10, 10),
// then the count is read again and the element is copied with 0x1402024a0.
template <class T>
void Append_Copy(DynamicVectorClass<T>* vector, const T* element) {
    if (vector->ActiveCount >= vector->VectorMax) {
        std::int32_t growth = vector->VectorMax / 10;
        if (growth < 10) {
            growth = 10;
        }
        leaf::Resize_Word_Vector_SL(vector, vector->VectorMax + growth, std::uintptr_t{0}, std::uint8_t{1});
    }
    const std::int32_t index = vector->ActiveCount;
    vector->ActiveCount = index + 1;
    static_cast<void*>(leaf::Copy_Word_RW(&(*vector)[index], element));
}

// ---- 0x1403332d0 -----------------------------------------------------------
// Original name unknown. Appends one 8-byte element (copied as one qword) to the
// vector at its first argument and returns true.
bool Append_Qword_Element(void* vector, const void* element) {
    Append_Copy(static_cast<DynamicVectorClass<std::uint64_t>*>(vector),
                static_cast<const std::uint64_t*>(element));
    return true;
}

// ---- 0x140333350 -----------------------------------------------------------
// Original name unknown. Builds an IntWordRecord (value -1, the 16-bit flag
// argument) and appends it to the global vector at 0x140a17330. The first
// argument is not used by the original.
void Append_Int_Word_Record(void* unused, std::uint16_t flag) {
    (void)unused;
    leaf_f::IntWordRecord record{};
    leaf_f::Init_Int_Word_Record(&record, -1, flag);
    Append_Copy(reimpl::at<DynamicVectorClass<leaf_f::IntWordRecord>>(0x140a17330), &record);
}

// ---- 0x14033a010 -----------------------------------------------------------
// Original name unknown. Formats the int at +0x9c of the object as a wide string
// with "P%d" (0x14085ecd8) into an 8-wchar buffer, then assigns that text to the
// object through 0x1400228a0 (ptr, length). The first argument is not used; the
// original's length loop is what supplies the length argument.
struct NamedIntObject {
    std::uint8_t Unknown00[0x9c];
    std::int32_t Value_9c;
};
static_assert(offsetof(NamedIntObject, Value_9c) == 0x9c);

void Set_Object_Name_From_Int_9c(void* unused, void* object) {
    (void)unused;
    const std::int32_t value = static_cast<NamedIntObject*>(object)->Value_9c;
    wchar_t buffer[8];
    static_cast<std::int32_t>(leaf::Format_Wide_Counted_IY(buffer, std::size_t{8}, L"P%d", value));
    std::size_t length = 0;
    while (buffer[length] != L'\0') {
        ++length;
    }
    leaf::Assign_Wide_Text_TC(object, buffer, length);
}

// ---- 0x140334fd0 / 0x140335020 ---------------------------------------------
// Original names unknown. A table of 0x1d8-byte records at +0xe8 (count at
// +0xf0), searched by the dword at +0xa0 of each record.
struct KeyedRecord1D8 {
    std::uint8_t Unknown00[0xa0];
    std::int32_t Key_a0;
    std::uint8_t Unknown_a4[0x1d8 - 0xa4];
};
static_assert(sizeof(KeyedRecord1D8) == 0x1d8);
static_assert(offsetof(KeyedRecord1D8, Key_a0) == 0xa0);

struct KeyedRecordOwner {
    std::uint8_t Unknown00[0xe8];
    KeyedRecord1D8* Records_e8;
    std::int32_t Count_f0;
};
static_assert(offsetof(KeyedRecordOwner, Records_e8) == 0xe8);
static_assert(offsetof(KeyedRecordOwner, Count_f0) == 0xf0);

// Returns the first record whose key equals the argument, or null.
KeyedRecord1D8* Find_Record_By_Key_a0(void* self, std::int32_t key) {
    auto* owner = static_cast<KeyedRecordOwner*>(self);
    for (std::int32_t i = 0; i < owner->Count_f0; ++i) {
        if (owner->Records_e8[i].Key_a0 == key) {
            return &owner->Records_e8[i];
        }
    }
    return nullptr;
}

// Returns the index of the first record whose key equals the argument, or
// 0xffffffff (the original's `mov eax, 0xffffffff`) when none does.
std::uint32_t Find_Record_Index_By_Key_a0(void* self, std::int32_t key) {
    auto* owner = static_cast<KeyedRecordOwner*>(self);
    for (std::int32_t i = 0; i < owner->Count_f0; ++i) {
        if (owner->Records_e8[i].Key_a0 == key) {
            return static_cast<std::uint32_t>(i);
        }
    }
    return 0xffffffffu;
}

// ---- 0x140333040 -----------------------------------------------------------
// Original name unknown. Releases the mutex in the object that the slot points
// to: clears the owner string, calls ReleaseMutex, and on failure reports
// GetLastError through Debug_Printf. Finally clears the slot. Same pattern as
// the Get_Local_Player_Locked_BQ release.
struct OwnedMutex {
    void* Handle_00;
    const char* Owner_08;
};
static_assert(offsetof(OwnedMutex, Owner_08) == 0x08);

void Release_Owned_Mutex(OwnedMutex** slot) {
    OwnedMutex* owned = *slot;
    if (owned != nullptr) {
        const char* owner = owned->Owner_08;
        owned->Owner_08 = nullptr;
        using Release = BOOL(WINAPI*)(HANDLE);
        if ((*reimpl::at<Release>(reimpl::Import::KERNEL32_ReleaseMutex))(static_cast<HANDLE>(owned->Handle_00)) == 0) {
            using Last_Error = DWORD(WINAPI*)();
            const DWORD error = (*reimpl::at<Last_Error>(reimpl::Import::KERNEL32_GetLastError))();
            Debug_Printf("ReleaseMutex failed with error code %d - %s (mutex owner is %s)\012", error, "RunDebugBuild", owner);
        }
        *slot = nullptr;
    }
}

}  // namespace
}  // namespace leaf_fi

REIMPL_REPLACE(0x1403332d0, leaf_fi::Append_Qword_Element);
REIMPL_REPLACE(0x140333350, leaf_fi::Append_Int_Word_Record);
REIMPL_REPLACE(0x14033a010, leaf_fi::Set_Object_Name_From_Int_9c);
REIMPL_REPLACE(0x140334fd0, leaf_fi::Find_Record_By_Key_a0);
REIMPL_REPLACE(0x140335020, leaf_fi::Find_Record_Index_By_Key_a0);
REIMPL_REPLACE(0x140333040, leaf_fi::Release_Owned_Mutex);
