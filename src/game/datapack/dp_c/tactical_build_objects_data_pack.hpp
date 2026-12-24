#pragma once
#include <cstdint>
#include <cstddef>
// This data-pack table has two entries but Load also accepts the compact byte.
// It cannot use BaseDataPackClass's two-argument Load virtual interface.
namespace gameobject {
struct Tactical_Build_Data {
    void** Table;
    std::uint64_t Object_Reference,Build_Reference;
    void* Type;
    std::int32_t State;
    std::uint32_t Remaining,Count;
    std::uint8_t Flag;
};
static_assert(sizeof(Tactical_Build_Data)==0x30);
static_assert(offsetof(Tactical_Build_Data,Object_Reference)==8);
static_assert(offsetof(Tactical_Build_Data,Build_Reference)==0x10);
static_assert(offsetof(Tactical_Build_Data,Type)==0x18);
static_assert(offsetof(Tactical_Build_Data,State)==0x20);
static_assert(offsetof(Tactical_Build_Data,Remaining)==0x24);
static_assert(offsetof(Tactical_Build_Data,Count)==0x28);
static_assert(offsetof(Tactical_Build_Data,Flag)==0x2c);
void* Construct_Tactical_Build_Data(void*);
// Original reset/destructor leaves Flag and trailing padding unchanged.
void Reset_Tactical_Build_Data(void*);
}
