#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
namespace engine::modes {
enum class Mode_Kind:unsigned char {Base,Land,Space,Galactic};
using Mode_Dispatch=std::array<void*,89>;
// Complete native tables are resolved before mode storage is allocated. The
// original target identities are metadata only; no image/table is loaded.
const Mode_Dispatch& Native_Mode_Table(Mode_Kind);
// Owns raw allocation until construction succeeds. Unpublished constructor
// rollback uses only constructor-owned storage, never active-game cleanup.
void* Allocate_Mode(Mode_Kind);
void* Construct_Galactic_Mode(void* self);
void* Delete_Base_Mode(void*,std::uint32_t flags);
// Concrete slot29 getters return native immutable names; base slot29 is abstract.
const char* Land_Mode_Name() noexcept;
const char* Space_Mode_Name() noexcept;
const char* Galactic_Mode_Name() noexcept;
// Native equivalent of the shared clamped camera-vector slot (4b1600).
void Sample_Clamped_Camera_Vectors(void*,float* point,float* origin,float* direction);
}
