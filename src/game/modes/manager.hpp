#pragma once
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
namespace engine::modes {
#pragma pack(push,1)
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
struct ModeManagerGlobals {
    void* VTable;
    std::uint8_t Unknown8[0x10];
    std::uint64_t InvalidHandle;
    std::uint64_t State20;
    std::uint64_t State28;
    std::uint32_t Enabled;
    std::uint8_t Flag34;
    std::uint8_t Unknown35[0x3];
    void* Pointer38;
    void* ModesVTable;
    std::uint64_t ModesPointer;
    std::uint64_t ModesCounts;
    std::uint64_t State58;
    std::uint64_t TextBuffer;
    std::uint8_t Unknown68[0x8];
    std::uint64_t TextSize;
    std::uint64_t TextCapacity;
    std::uint32_t State80;
    std::uint8_t Unknown84[0x4];
    std::uint64_t Pointer88;
    std::uint64_t State90;
    float Scale;
    std::uint8_t Unknown9C[0xc];
    std::uint64_t PointerA8;
    std::uint16_t FlagsB0;
    std::uint8_t UnknownB2[0x2];
    std::uint32_t StateB4;
    std::uint32_t StateB8;
    std::uint8_t RenderSelection[0x24];
    std::uint64_t PointerE0;
    std::uint8_t FlagE8;
    std::uint8_t UnknownE9[0x7];
    std::uint8_t FlagF0;
    std::uint8_t UnknownF1[0x3];
    std::uint64_t InvalidPair;
    std::uint32_t Mask;
    game_stl::String Text100;
    game_stl::String Text120;
    std::uint64_t Pointer140;
    game_stl::String Text148;
    std::uint8_t Flag168;
    std::uint8_t Unknown169[0x3];
    std::uint32_t State16C;
    std::uint16_t Flags170;
    std::uint8_t Unknown172[0x2];
    std::uint32_t State174;
    std::uint16_t Flags178;
    std::uint8_t Flag17A;
    std::uint8_t Unknown17B[0x5];
    std::uint8_t CountedRecords[0x50];
    std::uint64_t Pointer1D0;
    std::uint8_t Flag1D8;
    std::uint8_t Unknown1D9[0x3];
    std::uint32_t State1DC;
    std::uint32_t Mask1E0;
    std::uint16_t Flags1E4;
    std::uint8_t Unknown1E6[0xa];
    std::uint32_t State1F0;
    std::uint64_t InvalidPair1F4;
    std::uint32_t State1FC;
};
FIELD(ModeManagerGlobals, VTable, 0x0);
FIELD(ModeManagerGlobals, InvalidHandle, 0x18);
FIELD(ModeManagerGlobals, State20, 0x20);
FIELD(ModeManagerGlobals, State28, 0x28);
FIELD(ModeManagerGlobals, Enabled, 0x30);
FIELD(ModeManagerGlobals, Flag34, 0x34);
FIELD(ModeManagerGlobals, Pointer38, 0x38);
FIELD(ModeManagerGlobals, ModesVTable, 0x40);
FIELD(ModeManagerGlobals, ModesPointer, 0x48);
FIELD(ModeManagerGlobals, ModesCounts, 0x50);
FIELD(ModeManagerGlobals, State58, 0x58);
FIELD(ModeManagerGlobals, TextBuffer, 0x60);
FIELD(ModeManagerGlobals, TextSize, 0x70);
FIELD(ModeManagerGlobals, TextCapacity, 0x78);
FIELD(ModeManagerGlobals, State80, 0x80);
FIELD(ModeManagerGlobals, Pointer88, 0x88);
FIELD(ModeManagerGlobals, State90, 0x90);
FIELD(ModeManagerGlobals, Scale, 0x98);
FIELD(ModeManagerGlobals, PointerA8, 0xa8);
FIELD(ModeManagerGlobals, FlagsB0, 0xb0);
FIELD(ModeManagerGlobals, StateB4, 0xb4);
FIELD(ModeManagerGlobals, StateB8, 0xb8);
FIELD(ModeManagerGlobals, RenderSelection, 0xbc);
FIELD(ModeManagerGlobals, PointerE0, 0xe0);
FIELD(ModeManagerGlobals, FlagE8, 0xe8);
FIELD(ModeManagerGlobals, FlagF0, 0xf0);
FIELD(ModeManagerGlobals, InvalidPair, 0xf4);
FIELD(ModeManagerGlobals, Mask, 0xfc);
FIELD(ModeManagerGlobals, Text100, 0x100);
FIELD(ModeManagerGlobals, Text120, 0x120);
FIELD(ModeManagerGlobals, Pointer140, 0x140);
FIELD(ModeManagerGlobals, Text148, 0x148);
FIELD(ModeManagerGlobals, Flag168, 0x168);
FIELD(ModeManagerGlobals, State16C, 0x16c);
FIELD(ModeManagerGlobals, Flags170, 0x170);
FIELD(ModeManagerGlobals, State174, 0x174);
FIELD(ModeManagerGlobals, Flags178, 0x178);
FIELD(ModeManagerGlobals, Flag17A, 0x17a);
FIELD(ModeManagerGlobals, CountedRecords, 0x180);
FIELD(ModeManagerGlobals, Pointer1D0, 0x1d0);
FIELD(ModeManagerGlobals, Flag1D8, 0x1d8);
FIELD(ModeManagerGlobals, State1DC, 0x1dc);
FIELD(ModeManagerGlobals, Mask1E0, 0x1e0);
FIELD(ModeManagerGlobals, Flags1E4, 0x1e4);
FIELD(ModeManagerGlobals, State1F0, 0x1f0);
FIELD(ModeManagerGlobals, InvalidPair1F4, 0x1f4);
FIELD(ModeManagerGlobals, State1FC, 0x1fc);
static_assert(sizeof(ModeManagerGlobals) == 0x200);
#undef FIELD
#pragma pack(pop)
// Stable zero-filled storage. Reading a field never constructs the manager.
inline void* Manager_Storage() noexcept {alignas(8) static constinit unsigned char storage[0x200]{};return storage;}
template<class T=void,std::size_t Offset=0>T* Manager_Field() noexcept {static_assert(Offset<0x200);return reinterpret_cast<T*>(static_cast<unsigned char*>(Manager_Storage())+Offset);}
void* Construct_Manager(void*);
void Destroy_Manager(void*);
void* Delete_Manager(void*,std::uint32_t);
std::int32_t Initialize_Manager();
void Shutdown_Manager();
bool Manager_Initialized() noexcept;
using MapLoader=bool(*)(const void*,std::int32_t,std::uint32_t,std::uint32_t,std::uint8_t);
inline MapLoader& Map_Load_Callback() noexcept {return *Manager_Field<MapLoader,0xa0>();}
void Install_Map_Load_Callback() noexcept;
}
