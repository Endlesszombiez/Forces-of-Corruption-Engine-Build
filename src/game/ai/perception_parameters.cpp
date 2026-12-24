#include "perception_parameters.hpp"
#include <array>
#include <atomic>
#include <cstdlib>
namespace engine::ai {
namespace {
using Parameters = game_stl::Vector<std::uint32_t>;
struct Parameter_Owner;
constexpr auto list_count = static_cast<std::size_t>(Perception_Parameter_List::Count);
constinit std::array<std::atomic<Parameter_Owner*>, list_count> owners{};
void Tidy_Parameters(Parameters& values) noexcept {
    if (!values.First) return;
    const auto bytes = (reinterpret_cast<std::uintptr_t>(values.End) - reinterpret_cast<std::uintptr_t>(values.First)) & ~std::uint64_t{3};
    game_stl::Deallocate_Bytes(values.First, bytes);
    values.First = nullptr;
    values.Last = nullptr;
    values.End = nullptr;
}
struct Parameter_Owner {
    Parameters Values{};
    const std::size_t Index;
    explicit Parameter_Owner(std::size_t index) noexcept : Index(index) {
        owners[Index].store(this, std::memory_order_release);
    }
    ~Parameter_Owner() {
        Tidy_Parameters(Values);
        owners[Index].store(nullptr, std::memory_order_release);
    }
};
template<Perception_Parameter_List List> Parameters& Parameter_State() {
    // Separate function statics retain per-list first-use and atexit ordering.
    static Parameter_Owner owner(static_cast<std::size_t>(List));
    return owner.Values;
}
}
game_stl::Vector<std::uint32_t>& Perception_Parameters(Perception_Parameter_List list) {
    switch (list) {
    case Perception_Parameter_List::Weighted_Group: return Parameter_State<Perception_Parameter_List::Weighted_Group>();
    case Perception_Parameter_List::Weighted_First_Denominator: return Parameter_State<Perception_Parameter_List::Weighted_First_Denominator>();
    case Perception_Parameter_List::Weighted_Second_Denominator: return Parameter_State<Perception_Parameter_List::Weighted_Second_Denominator>();
    case Perception_Parameter_List::Contained_Objects: return Parameter_State<Perception_Parameter_List::Contained_Objects>();
    case Perception_Parameter_List::Ratio_Denominator: return Parameter_State<Perception_Parameter_List::Ratio_Denominator>();
    case Perception_Parameter_List::Ratio_Numerator: return Parameter_State<Perception_Parameter_List::Ratio_Numerator>();
    case Perception_Parameter_List::Enemy: return Parameter_State<Perception_Parameter_List::Enemy>();
    case Perception_Parameter_List::Object_Mode: return Parameter_State<Perception_Parameter_List::Object_Mode>();
    case Perception_Parameter_List::Lua_Bit_Results: return Parameter_State<Perception_Parameter_List::Lua_Bit_Results>();
    default: std::abort();
    }
}
void Destroy_Perception_Parameters(Perception_Parameter_List list) noexcept {
    const auto index = static_cast<std::size_t>(list);
    if (index >= list_count) std::abort();
    if (auto* owner = owners[index].load(std::memory_order_acquire)) Tidy_Parameters(owner->Values);
}
}
