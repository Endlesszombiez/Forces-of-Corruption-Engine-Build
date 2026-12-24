#include "load_progress.hpp"
#include <atomic>
namespace {
// UI writer and loading-worker reader may run on different threads. This owns
// only callback publication; it does not synchronize the callback's UI state.
constinit std::atomic<engine::maps::Load_Progress_Callback> callback{nullptr};
}
engine::maps::Load_Progress_Callback engine::maps::Load_Progress() noexcept {return callback.load(std::memory_order_acquire);}
void engine::maps::Set_Load_Progress(Load_Progress_Callback value) noexcept {callback.store(value,std::memory_order_release);}
