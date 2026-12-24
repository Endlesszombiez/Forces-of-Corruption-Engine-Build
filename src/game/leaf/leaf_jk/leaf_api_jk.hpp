#pragma once

// Entry points of routines in leaf_jk that other groups reach through reimpl::call
// (the orchestrator rewrites those callers). Each one takes untyped object pointers;
// the implementation casts them to the layouts it reads.

#include <cstdint>

namespace leaf {

// 0x1401a4bb0 (leaf_jk): vector of dwords, reallocate exactly to the new capacity.
void* Reallocate_Exactly_Dwords_JK(void* self, std::uint64_t new_capacity);  // 0x1401a4bb0

// 0x1401c2bf0 (leaf_jk): writes the placed-entry offset (x, y) of the key, or zeros.
float* Find_Placed_Offset_JK(void* self, float* out, std::int32_t key, const void* name);  // 0x1401c2bf0

// 0x1401c9a40 (leaf_jk): clears a std::list of 0x18-byte nodes and resets it to empty.
void Clear_Node18_List_JK(void* list);  // 0x1401c9a40

// 0x1401cacb0 (leaf_jk): finds the node for a dword key in a hashed identity map.
void** Find_Node_By_Dword_Key_JK(void* map, void** out, const std::uint32_t* key);  // 0x1401cacb0

// 0x1401e0330 (leaf_jk): maps a text to a code through two fixed tables.
std::int32_t Find_Text_Code_JK(const char* text);  // 0x1401e0330

// 0x14020a8c0 (leaf_jk): unlinks and frees every link whose owner matches the head's owner.
void Unlink_Owner_Links_JK(void* self);  // 0x14020a8c0

// 0x14021b730 (leaf_jk): destroys a 0x98-byte record (hash map and two strings), optionally frees it.
void* Destroy_Record98_JK(void* self, std::uint64_t flags);  // 0x14021b730

// 0x140221940 (leaf_jk): frees a singly linked chain of 0x30-byte nodes with byte storage.
void Free_Chain_Nodes_JK(void* unused, void* chain);  // 0x140221940

// 0x1402377f0 (leaf_jk): scales 27 floats by three angle constants.
void Scale_Float_Groups_JK(float* values);  // 0x1402377f0

// 0x14023af60 (leaf_jk): DatabaseUIntConversionClass destructor body (unregisters the object).
void Unregister_DatabaseUInt_JK(void* self);  // 0x14023af60

// 0x14023c000 (leaf_jk): writes the packet header and the CRC-32 of the body.
void Write_Packet_Header_JK(void* packet);  // 0x14023c000

// 0x14023c0b0 (leaf_jk): reads the packet header and verifies the CRC-32.
bool Read_Packet_Header_JK(void* packet);  // 0x14023c0b0

// 0x14023c1f0 (leaf_jk): PacketClass scalar deleting destructor (slot 0).
void* Packet_Deleting_Destructor_JK(void* self, std::uint64_t flags);  // 0x14023c1f0

// 0x14024c3c0 (leaf_jk): resets a vector of 0x20-byte records to the given storage.
void Reset_Records32_JK(void* vector, void* first, std::uint64_t count, std::uint64_t capacity);  // 0x14024c3c0

// 0x14025c3c0 (leaf_jk): moves a range of qwords inside a container (memmove semantics).
std::uintptr_t Move_Qword_Range_JK(void* self, std::int32_t dst, std::int32_t src, std::uint32_t count);  // 0x14025c3c0

// 0x14025d470 (leaf_jk): destroys an object with a string, a string vector and a dword vector.
void Destroy_Object_Dwords_JK(void* self);  // 0x14025d470


// 0x140268200 (leaf_jk): FillRectClass constructor.
void* FillRect_Construct_JK(void* self, float first, float second, float third, float fourth, const void* rect);  // 0x140268200

// 0x14027ec50 (leaf_jk): tidies a std::map with 0x28-byte values and frees its head.
void Tidy_Tree_Map_JK(void* self);  // 0x14027ec50

// 0x140281540 (leaf_jk): appends a copy of each key record of the source list to the destination list.
void Copy_Key_Record_List_JK(void* source, void* destination);  // 0x140281540

// 0x140285e40 (leaf_jk): removes the key records whose level is below the registry value.
bool Prune_Key_Record_List_JK(void* list);  // 0x140285e40

}  // namespace leaf
