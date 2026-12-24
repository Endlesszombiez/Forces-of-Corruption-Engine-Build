#pragma once
// Leaf group fv: entry points for the recovered routines. Object parameters are
// untyped void*; each definition casts them to the struct it touches.
#include <cstdint>

namespace leaf {
// 0x140208380: true when the first item passing 0x140202490(item+0x40, key) has kind 4.
bool Find_Kind4_Entry_Matching_Key(void* self, void* key);
// 0x140208b10: dword of the first global address in a private IPv4 range, else 0.
std::uint32_t Find_First_Private_Address();
// 0x14022c200: retargets a fade slot's pending stream and computes its fade rate.
void Retarget_Stream_Fade(void* self, float seconds);
// 0x14022c6f0: stops and frees every stream record in the list, then clears it.
void Clear_Stream_List(void* self);
// 0x14022cd40: stops and frees the first stream record whose id matches.
void Remove_Stream_Record_By_Id(void* self, std::int32_t id);
// 0x14020dc90: how far |offset| between two objects along an axis exceeds their extents.
float Axis_Separation_Gap(void* first, void* second, const float* axis);
// 0x140216650: total physical memory in kilobytes (GlobalMemoryStatusEx or fallback).
std::uint64_t Total_Physical_Memory_Kb();
// 0x14026a470: widens the box at +0xa4..+0xb0 with two points, stores two extents.
void Expand_Extent_Box(void* self, const float* lower, const float* upper,
                       std::int32_t extent_e8, std::int32_t extent_ec);
// 0x1402611c0: runs the two passes over the record list; always true.
bool Dispatch_Object_Records(void* self, std::uint32_t arg);
}  // namespace leaf
