#pragma once
namespace foundation {
// 1404c5510: replace the owned name pointer at +8; leave the first qword intact.
// Frees before copying, including on allocation failure. Aliasing the old name
// is unsupported, as in the original routine. Null text clears the name.
void Assign_Owned_C_String(void* object, const char* text);
}
