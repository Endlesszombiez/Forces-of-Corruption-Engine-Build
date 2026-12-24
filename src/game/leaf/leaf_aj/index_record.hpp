#pragma once

namespace leaf {
// Reuse the existing constructor; bytes beyond its 0x2c-byte write extent stay untouched.
void* Init_Empty_Index_Record_AJ_Entry(void* self);
}
