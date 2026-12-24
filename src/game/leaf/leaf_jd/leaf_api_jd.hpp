#pragma once
// Entry points of other groups' routines that group jd calls. Object parameters are
// untyped; the definitions cast them to their own layouts.
#include <cstdint>

namespace leaf {

// 0x140570210 (leaf_it, anonymous namespace): std::range_error(const char*) constructor
// that builds the exception object at self. Returns self.
void* Construct_StdRangeError_Entry(void* self, const char* message);  // 0x140570210

// 0x1405f64f0 (AIDiagnostics-style constructor with two extra pointers). Not registered yet:
// leaf_cx forwards to it with reimpl::call.
void* Construct_AIDiagnostics_Two_Extras(void* self, void* first, void* second);  // 0x1405f64f0

}  // namespace leaf
