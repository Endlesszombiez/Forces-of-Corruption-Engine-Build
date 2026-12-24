#pragma once
// Leaf routines in group leaf_y that other recovered code calls directly.
// Object parameters are untyped; the definitions cast to their own partial
// layout structs (see leaf_y.cpp). Original names are unknown unless noted.
#include <cstdint>

namespace leaf {

// Stores four values into the parameter block at self (+0x4c..+0x60) and
// tail-jumps to 0x140198540 with rcx=self and rdx/r8/r9 passed through
// unchanged, so the result is whatever 0x140198540 returns (rax, kept at full
// width). The callee's own signature is not verified.
std::uint64_t Set_Params_A_Tail_Call(void* self, std::uint64_t a, std::uint64_t b, std::uint64_t c);  // 0x1401981b0

// Same as Set_Params_A_Tail_Call with a different block layout (+0x48..+0x5c)
// and a tail jump to 0x140198c00.
std::uint64_t Set_Params_B_Tail_Call(void* self, std::uint64_t a, std::uint64_t b, std::uint64_t c);  // 0x140198aa0

// Constructor of a D3dResource node (vtable 0x14081c508, RTTI ValD3dResource):
// sets the vtable, then links the node at the head of the global list at
// 0x140a70a40. Returns self.
void* Construct_D3dResource_Linked(void* self);  // 0x1401ab9f0

// Initializes a ValShaderInstance base (primary vtable 0x14084de70, secondary
// at +0x10 = 0x14084df38). Returns self.
void* Construct_ShaderInstance_Base(void* self);  // 0x1401b5580

}  // namespace leaf
