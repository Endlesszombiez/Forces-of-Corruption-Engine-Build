#pragma once
namespace foundation {
// Shared name-CRC scratch: b2c260 through b2c2df; next labelled state b2c2e0.
// Callers retain the recovered unbounded-copy boundary and shared lifetime.
inline char Type_Name_Scratch[0x80]{};
inline char* Type_Name_Buffer() noexcept {return Type_Name_Scratch;}
}
