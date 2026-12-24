#include "game/players/deferred_players.hpp"
#include "game/foundation/owned_trivial_vector.hpp"
#include <stdexcept>
namespace players {
namespace {
using Queue=foundation::OwnedTrivialVector<std::int32_t>;
Queue& owner(){static Queue queue;return queue;}
bool busy=false;
void readable(){if(busy)throw std::logic_error("Deferred-player queue synchronous reentry");}
struct Guard{Guard(){readable();busy=true;}~Guard(){busy=false;}};
}
DynamicVectorClass<std::int32_t>& Deferred_Players(){readable();return *owner().Storage();}
std::int32_t Initialize_Deferred_Players(){Deferred_Players();return 0;}
void Append_Deferred_Player(std::int32_t id){Guard guard;owner().Append(id);}
void Reset_Deferred_Players(){Guard guard;owner().ActiveCount=0;}
void Shutdown_Deferred_Players(){Guard guard;owner().Clear();}
}
