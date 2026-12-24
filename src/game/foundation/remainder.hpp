#pragma once
namespace foundation {
// Native CRT binary32 remainder (original CRT fmodf at140782638).
// Keeps the linked CRT's signed-zero and domain-error behavior.
float Remainder(float dividend,float divisor);
}
