#pragma once
namespace foundation {
// Header-only POD24 storage cleanup; null First leaves the header untouched.
void Tidy_Trivial_Vector24(void* vector);
// Reference record stride80: actual MC range cleanup, then outer storage free.
void Destroy_Reference_Record_Vector80(void* vector);
// Original self-first adapter returns last even for a nonnull empty range.
void* Destroy_Reference_Record_Range80(void* allocator, void* first, void* last);
}
