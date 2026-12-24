#include "group_scratch.hpp"
namespace engine::ai {
namespace {
struct Storage {
 game_stl::Vector<Group_Object_Record> Objects{},Keys{};
 game_stl::Vector<Group_Pair_Record> Pairs{};
 game_stl::Vector<std::uint32_t> Owner_Ids{};
 Group_Visited_Bits Visited{};
 ~Storage(){game_stl::Free_Storage(&Owner_Ids);game_stl::Free_Storage(&Pairs);game_stl::Free_Storage(&Objects);game_stl::Free_Storage(&Keys);game_stl::Free_Storage(&Visited.Words);}
};
Storage& State(){static Storage storage;return storage;}
}
game_stl::Vector<std::uint32_t>& Owner_Unit_Ids_Scratch(){return State().Owner_Ids;}
void Clear_Owner_Unit_Ids_Scratch(){game_stl::Free_Storage(&State().Owner_Ids);}
game_stl::Vector<Group_Pair_Record>& Matching_Group_Pairs_Scratch(){return State().Pairs;}
void Clear_Matching_Group_Pairs_Scratch(){game_stl::Free_Storage(&State().Pairs);}
game_stl::Vector<Group_Object_Record>& Group_Objects_Scratch(){return State().Objects;}
game_stl::Vector<Group_Object_Record>& Key_Groups_Scratch(){return State().Keys;}
Group_Visited_Bits& Group_Visited_Scratch(){return State().Visited;}
void Clear_Group_Objects_Scratch(){game_stl::Free_Storage(&State().Objects);}
void Clear_Key_Groups_Scratch(){game_stl::Free_Storage(&State().Keys);}
void Clear_Group_Visited_Scratch(){game_stl::Free_Storage(&State().Visited.Words);State().Visited.Count=0;}
}
