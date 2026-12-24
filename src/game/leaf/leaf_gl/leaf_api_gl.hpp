#pragma once
#include <cstdint>
namespace leaf {
// Query the ratio map using the complete unsigned key; missing entries yield one.
float Ratio_Map64_Lookup_Or_One_GL(void* self, std::uint64_t key);
// Query the existing signed-key float map through the shared private owner.
bool Float_Map_Entry_Is_Positive_GL(void* self, void* query);
// Erase one signed-dword/pointer node; writes its former successor to output.
void* Erase_Integer_Pointer_GL(void* map,void* output,void* node);
}
