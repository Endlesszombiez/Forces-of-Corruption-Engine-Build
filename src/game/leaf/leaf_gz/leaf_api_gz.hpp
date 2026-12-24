#pragma once
// Leaf entry points of other groups' recovered routines that group leaf_gz
// calls. Each one is defined at the end of the owning .cpp as a one-line
// forwarder to the (anonymous-namespace or leaf_xx) original definition.
#include <cstdint>
#include <string>

namespace leaf {

// Dialog entry dispatch: the caller passes the object as an untyped pointer.
void Dispatch_Named_Dialog_Entry_Thunk(void* self, std::int32_t id, const std::string* name, void* value, std::uint32_t a5, void* a6, void* a7, std::uint32_t a8, std::uint8_t a9, std::uint8_t a10, std::uintptr_t a11);  // 0x1401c3c50
bool Any_Record_Matches_Masked_Bits(std::uint32_t bits, std::int32_t level);  // 0x140207460 (leaf_fm)
void Set_Interval_Ratio_And_Refresh(void* self, float p2, float p3, float p4, float p5, float p6, float p7);  // 0x140261ab0 (leaf_n)
void Set_Transform_Tail(void* owner, float a, float b, float c, float d);  // 0x140261e00 (leaf_r)
bool Check_Global_Chain_Flags();  // 0x14042a720 (leaf_ae)
std::uint32_t Or_Of_Child_Results(void* self);  // 0x140397350 (leaf_ad)
void* Reset_Inline_Buffer30(void* self, std::uint32_t flags);  // 0x14059eda0 (leaf_as)
bool Remove_Compact_Pointer_CS(void* self, void* value);  // 0x14059ef20 (leaf_cs, already leaf::)
bool Holder_Vector_Contains(void* self, void* value);  // 0x14059efe0 (leaf_dj)
std::uint64_t Holder_Set_Value(void* self, std::uint64_t value);  // 0x14059f430 (leaf_dj)
void Release_Owned_Buffer(void* self);  // 0x140496140 (leaf_am)
void Decay_Table_And_Clear_Flag50(void* self);  // 0x1404c1970 (leaf_eh)
std::int64_t Pointer_Range_Count(void* self, std::int32_t index);  // 0x14027b4d0 (leaf_z)

}  // namespace leaf
