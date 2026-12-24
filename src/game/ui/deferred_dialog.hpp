#pragma once
#include <cstdint>
namespace engine::ui {
struct Deferred_Dialog_State {
    std::uint8_t Active=0;
    std::int32_t Id=-1;
    std::uint32_t Result=0;
    std::uintptr_t Callback=0;
};
Deferred_Dialog_State& Deferred_Dialog() noexcept;
bool Deferred_Dialog_Ready();
}
