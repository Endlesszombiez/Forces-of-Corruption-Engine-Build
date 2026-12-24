#include "world_callbacks.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
namespace {
struct Storage {game_stl::Vector<engine::modes::World_Callback> Values{};~Storage(){if(Values.First)game_stl::Free_Storage(&Values);}};
Storage& Owner(){static Storage value;return value;}
}
const game_stl::Vector<engine::modes::World_Callback>& engine::modes::Peek_World_Callbacks() noexcept{return Owner().Values;}
void engine::modes::Queue_World_Callback(World_Callback callback){auto& v=Owner().Values;if(v.Last!=v.End)*v.Last++=callback;else leaf::Insert_Words16_SW(&v,v.Last,&callback);}
void engine::modes::Cancel_World_Callback(void(*function)(void*,void*),void* context) noexcept{auto& v=Owner().Values;for(auto* p=v.First;p!=v.Last;++p)if(p->Function==function&&p->Context==context)p->Function=nullptr;}
void engine::modes::Drain_World_Callbacks(){auto& v=Owner().Values;for(std::int32_t i=0;i<static_cast<std::int32_t>(v.size());++i){auto callback=v.First[i];if(callback.Function)callback.Function(callback.Context,v.Last);}v.Last=v.First;}
void engine::modes::Shutdown_World_Callbacks() noexcept{auto& v=Owner().Values;if(v.First)game_stl::Free_Storage(&v);}
