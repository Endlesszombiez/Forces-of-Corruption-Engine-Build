#include "area_match_scratch.hpp"
#include <atomic>
#include <type_traits>
namespace engine::ai {
namespace {
template<class T> struct Scratch_Owner;
template<class T> constinit std::atomic<Scratch_Owner<T>*> live{};
template<class T> void Tidy_Scratch(game_stl::Vector<T>& values) noexcept {
    if (!values.First) return;
    if constexpr (std::is_same_v<T,game_stl::String>) {
        for (auto* item=values.First;item!=values.Last;++item) game_stl::Tidy(item);
    }
    game_stl::Free_Storage(&values);
}
template<class T> struct Scratch_Owner {
    game_stl::Vector<T> Values{};
    Scratch_Owner() noexcept { live<T>.store(this,std::memory_order_release); }
    ~Scratch_Owner() {
        Tidy_Scratch(Values);
        live<T>.store(nullptr,std::memory_order_release);
    }
};
template<class T> game_stl::Vector<T>& Scratch_State() {
    static Scratch_Owner<T> owner;
    return owner.Values;
}
template<class T> void Destroy_Scratch() noexcept {
    if (auto* owner=live<T>.load(std::memory_order_acquire)) Tidy_Scratch(owner->Values);
}
}
game_stl::Vector<game_stl::String>& Area_Match_Strings() { return Scratch_State<game_stl::String>(); }
game_stl::Vector<void*>& Area_Match_Keys() { return Scratch_State<void*>(); }
void Destroy_Area_Match_Strings() noexcept { Destroy_Scratch<game_stl::String>(); }
void Destroy_Area_Match_Keys() noexcept { Destroy_Scratch<void*>(); }
}
