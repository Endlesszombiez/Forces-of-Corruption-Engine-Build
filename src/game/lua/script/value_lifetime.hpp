#pragma once
#include <cstdint>
namespace engine::lua {
// Payloads are borrowed. These wrappers neither retain nor root Lua objects.
enum class Pointer_Kind : int { Pointer=3, Function_Int=7, Function=8, Void_Pointer=10 };
const void* Pointer_Type() noexcept;
const void* Function_Int_Type() noexcept;
const void* Function_Type() noexcept;
const void* Void_Pointer_Type() noexcept;
void Initialize_Pointer_Header(void*,Pointer_Kind) noexcept;
const void* Number_Type() noexcept;
void Initialize_Number_Header(void*) noexcept;
void* Delete_Number_Value(void*,std::uint32_t flags);
const void* Bool_Type() noexcept;
const void* Table_Type() noexcept;
void Initialize_Bool_Header(void*) noexcept;
void Initialize_Table_Header(void*) noexcept;
void* Delete_Bool_Value(void*,std::uint32_t flags);
void* Delete_Table_Value(void*,std::uint32_t flags);
}
