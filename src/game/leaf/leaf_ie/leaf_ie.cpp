#include "game/foundation/crt_random.hpp"
// Leaf group ie: small original routines with no direct callers (see
// CALLBACK_ROUND.txt). Original names are unknown for all of them; the names
// describe what each routine does. Routines whose callee contracts or object
// layouts could not be confirmed are listed in REPORT.txt, not written here.

#include "core/hook.hpp"
#include "game/leaf/leaf_ie/leaf_api_ie.hpp"
#include "game/statics/static_templates.hpp"

#include <windows.h>

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_to/leaf_api_to.hpp"

namespace leaf_ie {
namespace {

// Miles stream pause (import slot 0x1407fdb08, AIL_pause_stream). Arguments:
// the stream handle and a flag (1 pauses, 0 resumes).
using AilPauseStreamFn = void (*)(void*, std::int32_t);

// ---- 0x1401a7980 -----------------------------------------------------------
// Original name unknown. Converts a narrow string into a wide buffer with
// MultiByteToWideChar (import slot 0x1407fd1c8): CP_ACP, no flags, source length
// -1 (the source must be NUL-terminated). byte_count is the destination size in
// bytes; the wide capacity is byte_count / 2, computed as a logical 64-bit shift
// of the sign-extended value. The last wide character of the buffer is then set
// to 0 whatever the conversion returned. The result is 0 when the conversion
// wrote something and E_FAIL (0x80004005) when it returned zero characters. A
// null pointer or a capacity below one returns E_INVALIDARG (0x80070057) without
// converting.
std::uint32_t Narrow_To_Wide_Fixed_Buffer(wchar_t* destination, const char* source, std::int32_t byte_count) {
    using Convert = int(WINAPI*)(UINT, DWORD, LPCCH, int, LPWSTR, int);
    const auto halved = static_cast<std::uint64_t>(static_cast<std::int64_t>(byte_count)) >> 1;
    const auto capacity = static_cast<std::int32_t>(static_cast<std::uint32_t>(halved));
    if (destination == nullptr || source == nullptr || capacity < 1) return 0x80070057u;
    const int converted = (*reimpl::at<Convert>(reimpl::Import::KERNEL32_MultiByteToWideChar))(CP_ACP, 0, source, -1, destination, capacity);
    destination[static_cast<std::int64_t>(capacity) - 1] = 0;
    return converted == 0 ? 0x80004005u : 0u;
}

// ---- 0x1401a7ad0 -----------------------------------------------------------
// Original name unknown. A second copy of 0x1401a7980 with the same body and the
// same import; kept as its own entry point.
std::uint32_t Narrow_To_Wide_Fixed_Buffer_Copy(wchar_t* destination, const char* source, std::int32_t byte_count) {
    return Narrow_To_Wide_Fixed_Buffer(destination, source, byte_count);
}

// ---- 0x140201e70 -----------------------------------------------------------
// Layout of the object at the first argument, as far as this routine uses it.
struct Guarded_Dword {
    std::uint8_t Unknown_0[0x14];
    std::uint32_t Value;  // +0x14
};
static_assert(offsetof(Guarded_Dword, Value) == 0x14);

struct Mutex_Guarded_Object {
    std::uint8_t Unknown_0[0x8];
    void* Mutex;                // +0x8: handle waited on and released
    Guarded_Dword* Guarded;     // +0x10: null means nothing to read
};
static_assert(offsetof(Mutex_Guarded_Object, Mutex) == 0x8);
static_assert(offsetof(Mutex_Guarded_Object, Guarded) == 0x10);

// Original name unknown. Waits on the mutex with the timeout passed in edx
// (the original forwards rdx untouched into WaitForSingleObject, import slot
// 0x1407fd570). On WAIT_TIMEOUT or WAIT_FAILED it returns 0 without touching
// the mutex. Otherwise it reads the dword at Guarded->Value, releases the mutex
// (ReleaseMutex, slot 0x1407fd170, result ignored) and returns the value read.
std::uint32_t Wait_Mutex_And_Read_Dword(Mutex_Guarded_Object* self, std::uint32_t timeout_ms) {
    using WaitForSingleObjectFn = DWORD(WINAPI*)(HANDLE, DWORD);
    using ReleaseMutexFn = BOOL(WINAPI*)(HANDLE);
    if (self->Guarded == nullptr) return 0;
    const DWORD wait = (*reimpl::at<WaitForSingleObjectFn>(reimpl::Import::KERNEL32_WaitForSingleObject))(self->Mutex, timeout_ms);
    if (wait == WAIT_TIMEOUT || wait == WAIT_FAILED) return 0;
    const std::uint32_t value = self->Guarded->Value;
    (*reimpl::at<ReleaseMutexFn>(reimpl::Import::KERNEL32_ReleaseMutex))(self->Mutex);
    return value;
}

// ---- 0x1402347f0 -----------------------------------------------------------
// Original name unknown. Fills the four floats at v with C rand() values (the
// 15-bit generator at 0x1407825f4, no arguments) each divided by 65536.0f
// (the constant at 0x140854f40), then normalizes them with
// Normalize_Float4_In_Place (0x1402346a0, appended to leaf_fp_math.cpp). The
// original tail-jumps there, so its rax is whatever that routine leaves, which
// is not a result: the routine is declared void.
void Random_Float4_Normalized(float* v) {
    for (int component = 0; component < 4; ++component) {
        const int random_value = foundation::Crt_Random();
        v[component] = static_cast<float>(static_cast<std::uint16_t>(random_value)) / 65536.0f;
    }
    leaf_fp::Normalize_Float4_In_Place_Entry(v);
}

// ---- 0x140216f90 -----------------------------------------------------------
// Original name unknown. Builds a temporary game-owned std::string from the
// NUL-terminated text (strlen, then assign through 0x140022730 with the length),
// passes the object and a pointer to that string to 0x140216de0 and returns its
// bool zero-extended. The temporary is released with the game's tidy routine.
std::uint32_t Check_Text_Against_Object(void* self, const char* text) {
    statics::GameString name{};
    name.Capacity = 0xf;
    std::uint64_t length = 0;
    while (text[length] != 0) ++length;
    leaf::Assign_String_TA(&name, text, length);
    const bool accepted = static_cast<bool>(leaf::Remove_Named_Archive_TO(self, &name));
    statics::Tidy_Game_String(&name);
    return accepted ? 1u : 0u;
}

// ---- 0x14022c2f0 -----------------------------------------------------------
// Layout of the object used by the routine below.
struct Pausable_Stream {
    std::uint8_t Unknown_0[0x8];
    std::uint8_t Enabled;      // +0x8
    std::uint8_t Unknown_9[0x3];
    std::uint32_t Count;       // +0xc
    std::uint8_t Unknown_10[0x8];
    void* Stream;              // +0x18
    std::uint8_t Unknown_20[0xc];
    std::uint8_t Pending;      // +0x2c
};
static_assert(offsetof(Pausable_Stream, Enabled) == 0x8);
static_assert(offsetof(Pausable_Stream, Count) == 0xc);
static_assert(offsetof(Pausable_Stream, Stream) == 0x18);
static_assert(offsetof(Pausable_Stream, Pending) == 0x2c);

// Original name unknown. When the object is enabled, has a stream, and its
// pending flag is exactly 1: if the count is zero the stream is resumed
// (AIL_pause_stream with flag 0), then the pending flag is cleared. The
// original leaves rax with unrelated values, so the routine is void.


// ---- 0x14022ce00 -----------------------------------------------------------
// Entries of the owner's std::list (MSVC layout: node next, previous and the
// value at +0x10; the list head sits at +0x18 of the owner with its size at
// +0x20).
struct Stream_Entry {
    std::uint32_t Id;          // +0x0: compared with the id argument
    std::uint8_t Unknown_4[0x4];
    void* Stream;              // +0x8
    std::uint8_t Unknown_10[0x18];
    std::uint8_t Paused;       // +0x28
};
static_assert(offsetof(Stream_Entry, Id) == 0x0);
static_assert(offsetof(Stream_Entry, Stream) == 0x8);
static_assert(offsetof(Stream_Entry, Paused) == 0x28);

struct Stream_Node {
    Stream_Node* Next;
    Stream_Node* Previous;
    Stream_Entry* Value;
};
static_assert(offsetof(Stream_Node, Value) == 0x10);

struct Stream_List_Owner {
    std::uint8_t Unknown_0[0x18];
    Stream_Node* Head;         // +0x18: list sentinel
    std::uint64_t Size;        // +0x20
};
static_assert(offsetof(Stream_List_Owner, Head) == 0x18);
static_assert(offsetof(Stream_List_Owner, Size) == 0x20);

// Original name unknown. Walks the list from the first node and, at the first
// entry whose id equals the argument, pauses its stream (AIL_pause_stream with
// flag 1) and sets its paused byte to 1. Only the first match is handled. The
// original leaves rax with values unrelated to a result, so the routine is void.


}  // namespace
}  // namespace leaf_ie

REIMPL_REPLACE(0x1401a7980, leaf_ie::Narrow_To_Wide_Fixed_Buffer);
REIMPL_REPLACE(0x1401a7ad0, leaf_ie::Narrow_To_Wide_Fixed_Buffer_Copy);
REIMPL_REPLACE(0x140201e70, leaf_ie::Wait_Mutex_And_Read_Dword);
REIMPL_REPLACE(0x1402347f0, leaf_ie::Random_Float4_Normalized);
REIMPL_REPLACE(0x140216f90, leaf_ie::Check_Text_Against_Object);


