#pragma once

// Entry points of this group's routines that other groups may call. Object parameters
// are untyped; the definitions in leaf_jv.cpp cast them to their own layouts.

#include <cstdint>

namespace leaf {

// Entry of 0x1400485a0 (leaf_jv.cpp): re-buckets the node list of the object for a bucket count.
void Rehash_Bucketed_Node_Map_Entry(void* object, std::uint64_t bucket_request);

// Entry of 0x140046100 (leaf_jj.cpp, anonymous): fills the qword range [first, last) with *value.
std::uint64_t Fill_Qwords_Alias_Checked_Entry(std::uint64_t* first, std::uint64_t* last, const std::uint64_t* value);

// Entry of 0x14016c810 (leaf_jv.cpp): make-heap over the 28-byte keyed records in [begin, end).
void Make_Heap_By_Keyed_Record_Entry(void* begin, void* end);

}  // namespace leaf
