#pragma once
namespace leaf {
// Owner holds a borrowed child at +0x68; a nonzero child byte at +0x108 is true.
bool Has_Flagged_Child_68_AR(void* self);
}
