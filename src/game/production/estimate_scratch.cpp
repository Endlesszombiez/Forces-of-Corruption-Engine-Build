#include "estimate_scratch.hpp"
namespace engine::production {
namespace {
struct Storage {game_stl::Vector<Estimate_Time> Tables[2]{};~Storage(){for(int i=1;i>=0;--i)game_stl::Free_Storage(Tables+i);}};
Storage& State(){static Storage storage;return storage;}
}
game_stl::Vector<Estimate_Time>* Estimate_Tables(){return State().Tables;}
void Clear_Estimate_Tables(){for(int i=1;i>=0;--i)game_stl::Free_Storage(State().Tables+i);}
}
