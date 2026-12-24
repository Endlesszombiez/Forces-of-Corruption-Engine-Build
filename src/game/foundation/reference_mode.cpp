#include "reference_fixup_runtime.hpp"
namespace foundation {
namespace {constinit bool alternate_mode=false;}
bool reference_fixup_mode() noexcept{return alternate_mode;}
void set_reference_fixup_mode(bool alternate) noexcept{alternate_mode=alternate;}
}
