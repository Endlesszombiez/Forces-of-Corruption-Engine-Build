#include "game/ui/dialog_activity.hpp"
#include "game/foundation/trivial_hash_cleanup.hpp"
#pragma once
#include "game/foundation/string_records.hpp"
// One- to three-instruction functions: inline accessors, constant getters,
// type-id predicates and at-exit destructor forwarders. In the original source
// these are one-line inline members (int Get_Count() const { return Count; },
// static const TypeInfo& Get_Type() { return Type; }, ...) that MSVC emitted
// out of line, mostly for vtables. tools/tiny_families.py registers every
// unrecovered function whose instructions match one of these shapes exactly
// (RIP targets, displacements and immediates become template arguments).
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"

namespace tiny {

template <class T>
inline T& Field(const void* self, std::ptrdiff_t offset) {
    return *reinterpret_cast<T*>(const_cast<std::uint8_t*>(static_cast<const std::uint8_t*>(self)) + offset);
}

// lea rax, [Global]; ret
template <std::uintptr_t Global>
void* Global_Address() {
    return reimpl::at<void>(Global);
}

// lea rax, [rcx + Offset]; ret
template <std::ptrdiff_t Offset>
void* Field_Address(const void* self) {
    return &Field<std::uint8_t>(self, Offset);
}

// mov rax, [rcx + Offset]; ret
template <std::ptrdiff_t Offset>
std::uint64_t Get_Qword_Field(const void* self) {
    return Field<std::uint64_t>(self, Offset);
}

// mov eax, [rcx + Offset]; ret
template <std::ptrdiff_t Offset>
std::uint32_t Get_Dword_Field(const void* self) {
    return Field<std::uint32_t>(self, Offset);
}

// movzx eax, byte [rcx + Offset]; ret
template <std::ptrdiff_t Offset>
std::uint32_t Get_Byte_Field(const void* self) {
    return Field<std::uint8_t>(self, Offset);
}

// movss xmm0, [rcx + Offset]; ret
template <std::ptrdiff_t Offset>
float Get_Float_Field(const void* self) {
    return Field<float>(self, Offset);
}

// mov rax, [rcx + Offset]; add rax, Add; ret
template <std::ptrdiff_t Offset, std::int64_t Add>
std::uint64_t Get_Qword_Field_Plus(const void* self) {
    return Field<std::uint64_t>(self, Offset) + static_cast<std::uint64_t>(Add);
}

// movss xmm0, [rcx + A]; mulss xmm0, [rcx + B]; ret
template <std::ptrdiff_t A, std::ptrdiff_t B>
float Float_Field_Product(const void* self) {
    return Field<float>(self, A) * Field<float>(self, B);
}

// mov rax, [rcx + Outer]; mov eax, [rax + Inner]; ret
template <std::ptrdiff_t Outer, std::ptrdiff_t Inner>
std::uint32_t Get_Dword_Through_Field(const void* self) {
    return Field<std::uint32_t>(Field<const void*>(self, Outer), Inner);
}

// mov rax, [rdx + Outer]; mov eax, [rax + Inner]; ret (first argument unused)
template <std::ptrdiff_t Outer, std::ptrdiff_t Inner>
std::uint32_t Get_Dword_Through_Second(const void* /*self*/, const void* object) {
    return Field<std::uint32_t>(Field<const void*>(object, Outer), Inner);
}

// mov rax, [rdx + Outer]; mov rax, [rax + Inner]; ret (first argument unused)
template <std::ptrdiff_t Outer, std::ptrdiff_t Inner>
std::uint64_t Get_Qword_Through_Second(const void* /*self*/, const void* object) {
    return Field<std::uint64_t>(Field<const void*>(object, Outer), Inner);
}

// mov [rcx + Offset], rdx; ret
template <std::ptrdiff_t Offset>
void Set_Qword_Field(void* self, std::uint64_t value) {
    Field<std::uint64_t>(self, Offset) = value;
}

// mov [rcx + Offset], edx; ret
template <std::ptrdiff_t Offset>
void Set_Dword_Field(void* self, std::uint32_t value) {
    Field<std::uint32_t>(self, Offset) = value;
}

// mov [rcx + Offset], dl; ret
template <std::ptrdiff_t Offset>
void Set_Byte_Field(void* self, std::uint8_t value) {
    Field<std::uint8_t>(self, Offset) = value;
}

// movss [rcx + Offset], xmm1; ret
template <std::ptrdiff_t Offset>
void Set_Float_Field(void* self, float value) {
    Field<float>(self, Offset) = value;
}

// mov byte [rcx + Offset], Value; ret
template <std::ptrdiff_t Offset, std::uint8_t Value>
void Store_Byte_Field(void* self) {
    Field<std::uint8_t>(self, Offset) = Value;
}

// mov dword [rcx + Offset], Value; ret
template <std::ptrdiff_t Offset, std::uint32_t Value>
void Store_Dword_Field(void* self) {
    Field<std::uint32_t>(self, Offset) = Value;
}

// cmp qword [rcx + Offset], 0; setne al; ret
template <std::ptrdiff_t Offset>
bool Qword_Field_Nonzero(const void* self) {
    return Field<std::uint64_t>(self, Offset) != 0;
}

// cmp dword [rcx + Offset], Value; sete al; ret
template <std::ptrdiff_t Offset, std::int32_t Value>
bool Dword_Field_Equals(const void* self) {
    return Field<std::int32_t>(self, Offset) == Value;
}

// cmp ecx, Value; sete al; ret
template <std::int32_t Value>
bool Equals_Constant(std::int32_t value) {
    return value == Value;
}

// mov eax, Value; ret
template <std::uint32_t Value>
std::uint32_t Return_Constant() {
    return Value;
}

// ret
inline void Do_Nothing() {}

// movzx eax, byte [Global]; ret
template <std::uintptr_t Global>
std::uint32_t Get_Global_Byte() {
    if constexpr(Global==0x140a61f00) return engine::ui::Space_Auto_Resolve().Active;
    else if constexpr(Global==0x140a61c38) return engine::ui::Auto_Resolve_Vote().Active;
    else
    return *reimpl::at<std::uint8_t>(Global);
}

// mov eax, [Global]; ret
template <std::uintptr_t Global>
std::uint32_t Get_Global_Dword() {
    return *reimpl::at<std::uint32_t>(Global);
}

// mov rax, [Global]; ret
template <std::uintptr_t Global>
std::uint64_t Get_Global_Qword() {
    return *reimpl::at<std::uint64_t>(Global);
}

// movss xmm0, [Global]; ret (read at run time: .data values may change)
template <std::uintptr_t Global>
float Get_Global_Float() {
    return *reimpl::at<float>(Global);
}

// mov [Global], cl; ret
template <std::uintptr_t Global>
void Set_Global_Byte(std::uint8_t value) {
    *reimpl::at<std::uint8_t>(Global) = value;
}

// mov [Global], rcx; ret
template <std::uintptr_t Global>
void Set_Global_Qword(std::uint64_t value) {
    *reimpl::at<std::uint64_t>(Global) = value;
}

// At-exit destructor of one global object: lea rcx, [Global]; jmp Destructor.
// Registered with the game's atexit only, so it takes no arguments.
template <std::uintptr_t Global, std::uintptr_t Destructor>
std::uint64_t Destroy_Global() {
    if constexpr(Destructor==0x14007b260) { foundation::Destroy_Trivial_Hash_Map32(reimpl::at<void>(Global)); return 0; }
    else if constexpr(Destructor==0x140066600) { foundation::Destroy_String_Records(reimpl::at<void>(Global)); return 0; }
    else return reimpl::call<std::uint64_t>(Destructor, reimpl::at<void>(Global));
}

// Dynamic initializer of a global object with a trivial constructor: only
// registers the object's at-exit destructor (lea rcx, [Destructor]; jmp atexit).
template <std::uintptr_t Destructor>
std::int32_t Register_At_Exit() {
    return reimpl::call<std::int32_t>(0x140769ee4, reimpl::at<void>(Destructor));
}

// Dynamic initializer: constructs one global object and registers its at-exit
// destructor (lea rcx, [Global]; call Constructor; lea rcx, [Destructor]; jmp atexit).
template <std::uintptr_t Global, std::uintptr_t Constructor, std::uintptr_t Destructor>
std::int32_t Initialize_Global() {
    reimpl::call<void*>(Constructor, reimpl::at<void>(Global));
    return reimpl::call<std::int32_t>(0x140769ee4, reimpl::at<void>(Destructor));
}

// At-exit destructor of two global objects (two inlined member destructors).
template <std::uintptr_t First, std::uintptr_t FirstDestructor, std::uintptr_t Second, std::uintptr_t SecondDestructor>
std::uint64_t Destroy_Two_Globals() {
    reimpl::call<void>(FirstDestructor, reimpl::at<void>(First));
    return reimpl::call<std::uint64_t>(SecondDestructor, reimpl::at<void>(Second));
}

// this-adjusting thunk in a secondary vtable: sub rcx, Adjust; jmp Target,
// where Target is the class's scalar deleting destructor (this, flags) -> this.
template <std::ptrdiff_t Adjust, std::uintptr_t Target>
void* Deleting_Destructor_Thunk(void* self, std::uint32_t flags) {
    return reimpl::call<void*>(Target, static_cast<std::uint8_t*>(self) - Adjust, flags);
}

// Tail forwarders. tools/tiny_families.py accepts one only when the target and
// everything it calls take integer register arguments only (no SSE/x87 code,
// no stack arguments, no indirect calls), so forwarding rcx, rdx, r8 and r9 at
// full width and returning rax is exact.

// jmp Target
template <std::uintptr_t Target>
std::uint64_t Forward(std::uint64_t a, std::uint64_t b, std::uint64_t c, std::uint64_t d) {
    return reimpl::call<std::uint64_t>(Target, a, b, c, d);
}

// sub rcx, Adjust; jmp Target
template <std::ptrdiff_t Adjust, std::uintptr_t Target>
std::uint64_t Forward_Adjusted(void* self, std::uint64_t b, std::uint64_t c, std::uint64_t d) {
    return reimpl::call<std::uint64_t>(Target, static_cast<std::uint8_t*>(self) - Adjust, b, c, d);
}

// mov rcx, [rcx + Offset]; jmp Target
template <std::ptrdiff_t Offset, std::uintptr_t Target>
std::uint64_t Forward_Field(const void* self, std::uint64_t b, std::uint64_t c, std::uint64_t d) {
    return reimpl::call<std::uint64_t>(Target, Field<std::uint64_t>(self, Offset), b, c, d);
}

// lea rdx, [Global]; mov ecx, Value; jmp Target
template <std::uint32_t Value, std::uintptr_t Global, std::uintptr_t Target>
std::uint64_t Forward_Constant_Global(std::uint64_t, std::uint64_t, std::uint64_t c, std::uint64_t d) {
    return reimpl::call<std::uint64_t>(Target, std::uint64_t{Value}, reimpl::at<void>(Global), c, d);
}

// mov r9d, [Global]; jmp Target
template <std::uintptr_t Global, std::uintptr_t Target>
std::uint64_t Forward_R9_Global(std::uint64_t a, std::uint64_t b, std::uint64_t c, std::uint64_t) {
    return reimpl::call<std::uint64_t>(Target, a, b, c, std::uint64_t{*reimpl::at<std::uint32_t>(Global)});
}

// mov r9, r8; mov r8d, [Global]; jmp Target
template <std::uintptr_t Global, std::uintptr_t Target>
std::uint64_t Forward_R8_Global(std::uint64_t a, std::uint64_t b, std::uint64_t c, std::uint64_t) {
    return reimpl::call<std::uint64_t>(Target, a, b, std::uint64_t{*reimpl::at<std::uint32_t>(Global)}, c);
}

// xor r9d, r9d; jmp Target
template <std::uintptr_t Target>
std::uint64_t Forward_R9_Zero(std::uint64_t a, std::uint64_t b, std::uint64_t c, std::uint64_t) {
    return reimpl::call<std::uint64_t>(Target, a, b, c, std::uint64_t{0});
}

// mov r9b, 1; jmp Target (only the low byte of r9 changes)
template <std::uintptr_t Target>
std::uint64_t Forward_R9_Low_One(std::uint64_t a, std::uint64_t b, std::uint64_t c, std::uint64_t d) {
    return reimpl::call<std::uint64_t>(Target, a, b, c, (d & ~std::uint64_t{0xff}) | 1);
}

}  // namespace tiny
