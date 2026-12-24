#pragma once
#include <Windows.h>
#include <usp10.h>
#include <cstdint>

namespace engine::text {
// Shared layout of embedded edit-control and IME text records.
struct Buffer {
    wchar_t* Text;
    std::int32_t Capacity, Length;
    HDC DeviceContext;
    std::uint8_t Dirty, Padding[7];
    SCRIPT_STRING_ANALYSIS Analysis;
};
void* Construct(void*, std::int32_t capacity);
void Destroy(void*);
bool Assign(void*, const wchar_t*);
bool Grow(void*, std::int32_t requested);
bool Insert(void*, std::int32_t position, const wchar_t*, std::int32_t length);
HRESULT Analyse(void*);
void Position(void*, std::uint32_t character, std::uint32_t trailing, std::uint32_t* pixel);
std::int32_t Hit_Test(void*, std::uint32_t pixel, std::int32_t* character, std::int32_t* trailing);
void Next_Boundary(void*, std::int32_t position, std::int32_t* result);
void Previous_Boundary(void*, std::int32_t position, std::int32_t* result);
// Uniscribe is a normal Windows import. These maintain only an optional explicit
// startup lease; releasing it cannot invalidate analyses owned by this engine.
std::uintptr_t Load();
std::int32_t Unload();
}
