#pragma once
// Leaf group ja: entry points into other leaf groups that this group calls.
// The definition sits in the owning file's anonymous namespace; the entry was
// appended to that file (leaf_ij.cpp) and is declared here.

namespace leaf {
// 0x14019c910 (leaf_ij/leaf_ij.cpp, appended entry): copy-constructs the game
// vector of 12-byte triples at `source` into `self`; returns `self`.
void* Copy_Construct_Dword_Triple_Vector_Entry(void* self, const void* source);  // 0x14019c910
// 0x14019ecb0 (this group, leaf_ja.cpp): destroys the animation bits at +0x80 and +0x70, the three
// dynamic vectors at +0x58, +0x40 and +0x28 and the game string at +0 of the owner passed as self.
void Destroy_Anim_Bits_Vectors_And_String_JA(void* self);  // 0x14019ecb0
}  // namespace leaf
