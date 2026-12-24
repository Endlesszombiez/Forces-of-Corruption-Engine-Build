#pragma once
#include "named_state.hpp"
#include "game/render/ref_count.hpp"
namespace foundation {
// AIHintZoneClass has exactly the four RefCountClass virtual slots. Save/load
// are direct functions. Body retains the recovered 0x158-byte object ABI.
class AI_Hint_Zone final : public RefCountClass {
public:
    AI_Hint_Zone();
    ~AI_Hint_Zone() override;
    static void* operator new(std::size_t bytes);
    static void operator delete(void* block) noexcept;
    Named_State& State() noexcept{return *reinterpret_cast<Named_State*>(this);}
    alignas(8) std::uint8_t Body[0x148];
};
static_assert(offsetof(AI_Hint_Zone,Body)==0x10 && sizeof(AI_Hint_Zone)==0x158);
}
