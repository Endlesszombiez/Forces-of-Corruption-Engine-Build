#pragma once
// Entry points of other groups' recovered routines that group leaf_in calls.
// The leaf_v definitions sit in that file's anonymous namespace, so each one
// is forwarded from a one-line appended definition at the end of leaf_v.cpp.
#include <cstdint>

namespace leaf {
bool Initialize_Speech_Conversation_IN(std::uint16_t* flag);

// 0x140341f00 (leaf_v). Appends a 48-byte element to the vector at self+0x8 or
// grows it; returns the rax of the append path.
std::uint64_t Append_Element48_Or_Grow_Entry(void* self, std::uintptr_t p2);

// 0x1402618e0 (leaf_v). Reads two dwords from the sub-table of self into out1
// and out2.
void Read_Sub_Words_48_4c_Entry(void* self, std::uint32_t* out1, std::uint32_t* out2);

// 0x1404c46c0 (this group). Removes the object's pointer from the global vector
// at 0x140a28588, then runs the vector destructor of vtable 0x140878d40.
void Remove_From_Global_Vector_Then_Destroy(void* self);  // 0x1404c46c0

// 0x140692cc0 (this group). Returns -1.0f when the pointer at +0x80 is null,
// otherwise Compute_Clamped_Quotient of that pointer.
float Clamped_Quotient_Or_Default(void* self, float value);  // 0x140692cc0

}  // namespace leaf

namespace leaf_ex {

// 0x140355de0 (leaf_ex_objects.cpp, outside its anonymous namespace).
void Forward_Sub78_Call(void* first, std::uint64_t second, void* third);

}  // namespace leaf_ex

namespace leaf {
bool Initialize_Speech_Conversation_IN(std::uint16_t* flag);std::uint32_t Next_Registry_Object_ID_IN(void* self); // 1402ac980
}

namespace leaf {void Read_Crawl_Words_IN(void*,void*);}
