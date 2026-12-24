#include "remainder.hpp"
#include "core/hook.hpp"
#include <cmath>
namespace foundation {
namespace {float (*const volatile Native_Remainder)(float,float)=&::fmodf;}
float Remainder(float dividend,float divisor){return Native_Remainder(dividend,divisor);}
}
REIMPL_REPLACE(0x140782638,foundation::Remainder);
