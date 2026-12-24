#pragma once

namespace tiny {
// Original3f8b40: borrowed object+b8 planetary record, then pointer at+140.
// self is ignored, but callers retain its evaluation. No added null checks.
void* Planetary_Type_Through_Object(const void* self, const void* object);
}
