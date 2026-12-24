#include "game/production/owner_defaults.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "core/hook.hpp"
#include <atomic>
#include <mutex>
namespace engine::production {
namespace {
struct Owner {
 std::mutex Mutex;Owner_Default_Record Value{};std::atomic<bool> Ready{false};
 void Clear() noexcept {std::lock_guard lock(Mutex);if(Ready.exchange(false)){leaf::Reset_Map_Pair_JL(&Value);Value.Modifiers.Head=nullptr;}}
 ~Owner(){Clear();}
 Owner_Default_Record* Peek() noexcept {std::lock_guard lock(Mutex);return Ready?&Value:nullptr;}
 Owner_Default_Record& Get(){
  // Keep both defaults initialized even for holder-backed planets. Travel
  // queries only need to observe publication, not lock per planet pair.
  if(Ready.load(std::memory_order_acquire))return Value;
  std::lock_guard lock(Mutex);
  if(!Ready.load(std::memory_order_relaxed)){
   leaf::Construct_Node_Holder_Entry(&Value);
   Ready.store(true,std::memory_order_release);
  }
  return Value;
 }
};
Owner& Default(){static Owner value;return value;}
Owner& Valid(){static Owner value;return value;}
void Destroy_Default(){Destroy_Cached_Owner_Default(false);}
void Destroy_Valid(){Destroy_Cached_Owner_Default(true);}
}
Owner_Default_Record& Cached_Owner_Default(bool valid){return (valid?Valid():Default()).Get();}
Owner_Default_Record* Peek_Cached_Owner_Default(bool valid) noexcept {auto& owner=valid?Valid():Default();return owner.Peek();}
void Destroy_Cached_Owner_Default(bool valid) noexcept {(valid?Valid():Default()).Clear();}
REIMPL_REPLACE(0x1407f0580,Destroy_Default);
REIMPL_REPLACE(0x1407f0590,Destroy_Valid);
}
