#pragma once
// Leaf routines in group leaf_ap that other recovered code calls directly.
// Object parameters are untyped; the definitions cast to their own partial
// layout structs (see leaf_ap.cpp). Original names are unknown for all of them.
#include <cstdint>

namespace leaf {

// Clears the 16-bit vector at self (data[0] = 0, count = 0) and sets the
// dirty byte at +0x18.
void Clear_Short_Vector_Mark_Dirty(void* self);  // 0x1401d2340

// Clamped and offset scale value computed from fields at +0x9c, +0xb0, +0xb8
// and two embedded objects (vtable slots 16 and 14).
float Scaled_Clamped_Offset_A(void* self);  // 0x1401d5c50

// Scale value from fields at +0x9c, +0xb4, +0xbc with embedded objects at
// +0xf8 and +0x2a8 (vtable slots 17 and 15).
float Scaled_Offset_B(void* self);  // 0x1401d5e20

// Writes the four bytes of a 0xAARRGGBB color as floats in [0, 1] to out.
void Unpack_ARGB_To_Floats(float* out, std::uint32_t color);  // 0x1401f9610

// Initializes a 0x30-byte tree header at self with a new 0x48-byte sentinel
// node, returns self.
void* Init_Tree_Header(void* self);  // 0x1401f99b0

// Index of name in the 11-entry string table at 0x140a14190 (case-insensitive
// compare), or -1 when not found or name is null.
std::int32_t Find_Name_Index_CaseInsensitive(const char* name);  // 0x140200180

// Sets the eleven int32 fields at +0x1ac .. +0x1d4 to -1.
void Reset_Index_Block_1ac(void* self);  // 0x140203b20

// Calls each function pointer in the table at +0xf0 (count at +0xf8) as
// (self, items[i], arg), where items is the array at +0x108.
void Call_Handler_Table_With_Item(void* self, std::uint64_t arg);  // 0x140206d90

// Frees a linked list of 0x18-byte nodes whose head is *self. Each node's
// owned value gets virtual slot 1 called on its embedded object at +0x60.
void Destroy_Owned_Value_List(void* self);  // 0x140207250

// 2x2 affine transforms of the input vector (x, y) at +0x18/+0x1c with
// matrix (a, b, c, d) at +0..+0xc and translation (tx, ty) at +0x10/+0x14.
// Each writes out[0], out[1] and returns out.
float* Affine2_Apply_Plus(void* self, float* out);            // 0x14020d1c0
float* Affine2_Apply_Minus(void* self, float* out);           // 0x14020d210
float* Affine2_Apply_Negated_X(void* self, float* out);       // 0x14020d260
float* Affine2_Apply_Negated_XY(void* self, float* out);      // 0x14020d2b0

// Clears the count and link of the node at self and recursively resets its
// children (linked through +0x10 and the sibling pointer at +0).
void Reset_Child_Tree_Recursive(void* self);  // 0x140215dd0

// Direct Miles AIL_init_sample(sample, 3); null samples are ignored.
void Call_AIL_Init_Sample_3(void* sample);  // 0x14021d440

// Direct Miles AIL_set_sample_volume_pan(sample, volume, 0.5); null samples are ignored.
void Set_Sample_Volume_Pan_Center(void* sample, float volume);  // 0x14021d530

// Returns the "%d.%02d.%03d" version string buffer at 0x140a7e210, formatting
// it on first use from three int globals.
char* Format_Version_String_Once();  // 0x14021dae0

// Low 32 bits of QueryPerformanceCounter, initializing the timer first when
// the owned performance-counter epoch has not been initialized.
std::uint32_t Query_Perf_Counter_Low();  // 0x140222fa0

// CoInitialize reference-count init of a 0x1c0-byte object.
void Init_COM_Ref_Object(void* self);  // 0x140223140

// Ensures the object at +0x50 exists (calling 0x140223a60 when it is null)
// and returns whether it is non-null.
bool Ensure_Object_50_And_Test(void* self);  // 0x140223940

// Stops the sample of each of the 16 voice slots at +0x28 (stride 0x40) that
// are active, not flagged, and not yet stopped.
void Stop_Finished_Voice_Slots(void* self);  // 0x140228630

// Element of the uint32 vector with begin at +0xb0 and end at +0xb8, or 0
// when index is past the element count.
std::uint32_t Get_Int_Vector_Item_Or_Zero(void* self, std::int32_t index);  // 0x140230920

}  // namespace leaf
