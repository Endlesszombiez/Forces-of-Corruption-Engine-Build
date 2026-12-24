#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
namespace foundation {
struct Property_Descriptor {const char* Name;std::uint32_t Type,Padding;std::uintptr_t Member,Auxiliary;};
struct Property_Index {std::uint32_t Hash,Index;};
struct Property_Table {std::uintptr_t Identity;std::uint32_t Slot,Count;const Property_Descriptor* Data;};
static_assert(sizeof(Property_Descriptor)==32&&sizeof(Property_Index)==8);
inline constexpr unsigned Property_Table_Count=123;
// Table identities/callback IDs/converter IDs are offline provenance metadata.
// Converter dependencies are resolved explicitly only when the property is used.
std::span<const Property_Table,Property_Table_Count> Property_Tables();
const Property_Descriptor* Property_Descriptors(std::uintptr_t identity);
Property_Descriptor Resolve_Property_Descriptor(const Property_Descriptor*);
void Construct_Property_Indexes(void*);
void Release_Property_Indexes(void*) noexcept;
void* Property_Indexes();
std::int32_t Initialize_Property_Indexes();
void Destroy_Property_Indexes() noexcept;
std::int32_t Compare_Property_Hashes(const void*,const void*) noexcept;
using Property_Callback=void(*)(void*,std::uint32_t,void*,void*);
Property_Callback Resolve_Property_Callback(std::uintptr_t);
}
