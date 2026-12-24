#pragma once
#include <cstddef>
#include <cstdint>
namespace foundation {
// Shared native immutable type keys, originally85bfa0 and8693a8.
inline constexpr char Galactic_Fleet_Type_Name[]="Galactic_Fleet";
inline constexpr char Galactic_Squadron_Type_Name[]="Galactic_Squadron";
struct Type_Directory_Storage;
Type_Directory_Storage& Type_Directory();
const Type_Directory_Storage* Peek_Type_Directory() noexcept;
void Initialize_Type_Directory();
void Destroy_Type_Directory();
void* Type_Directory_Data();
template<class T,std::size_t Offset=0>T* Type_Directory_Field(){static_assert(Offset<0xb8);return reinterpret_cast<T*>(static_cast<std::uint8_t*>(Type_Directory_Data())+Offset);}
void* Find_Type_Directory_Key(void* directory,std::uint32_t key) noexcept;
std::int32_t Type_Directory_Count(void* directory) noexcept;
void* Type_Directory_Element(void* directory,std::int32_t index) noexcept;
template<class T>T* Type_Directory_Element_As(void* directory,std::int32_t index) noexcept {return static_cast<T*>(Type_Directory_Element(directory,index));}
}
