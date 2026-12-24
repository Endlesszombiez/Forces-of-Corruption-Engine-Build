#include "pending_records.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstdlib>
namespace engine::production {
namespace {
struct Store {
 game_stl::Vector<void*> Value{};
 ~Store(){if(Value.First)game_stl::Free_Storage(&Value);}
};
Store store;
}
void* Pending_Records() noexcept{return &store.Value;}
void Clear_Pending_Records() noexcept{if(store.Value.First)game_stl::Free_Storage(&store.Value);}
std::int32_t Register_Pending_Record_Cleanup(){return std::atexit(Clear_Pending_Records);}
}
