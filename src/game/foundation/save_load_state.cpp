#include "save_load_state.hpp"
#include "core/hook.hpp"
namespace foundation {
namespace {
constinit std::uint32_t generation=0;
constinit std::uint32_t metadata=0;
constinit std::uint8_t loading=0;
constinit std::uint8_t legacy_references=0;
}
std::uint32_t& save_load_generation() noexcept{return generation;}
std::uint32_t& selected_save_metadata() noexcept{return metadata;}
std::uint32_t load_flag() noexcept{return loading;}
void set_load_flag(std::uint8_t value) noexcept{loading=value;}
std::uint32_t legacy_reference_flag() noexcept{return legacy_references;}
void set_legacy_reference_flag(std::uint8_t value) noexcept{legacy_references=value;}
}
REIMPL_REPLACE(0x1401fecd0,foundation::load_flag);
REIMPL_REPLACE(0x1401fece0,foundation::set_load_flag);
REIMPL_REPLACE(0x1401fecf0,foundation::set_legacy_reference_flag);
REIMPL_REPLACE(0x1401fed00,foundation::legacy_reference_flag);
