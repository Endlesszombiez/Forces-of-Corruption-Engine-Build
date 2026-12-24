#include "perception_selectors.hpp"
#include <stdexcept>
namespace engine::ai {
namespace {
struct Selector {game_stl::Vector<std::uint32_t> Values{};~Selector(){game_stl::Free_Storage(&Values);}};
template<std::uintptr_t Id> auto& State(){static Selector owner;return owner.Values;}
}
game_stl::Vector<std::uint32_t>& Perception_Selector(std::uintptr_t id){switch(id){
case 0x140b39e50:return State<0x140b39e50>();
case 0x140b39e70:return State<0x140b39e70>();
case 0x140b3af68:return State<0x140b3af68>();
case 0x140b3af88:return State<0x140b3af88>();
case 0x140b39f50:return State<0x140b39f50>();
case 0x140b39f70:return State<0x140b39f70>();
case 0x140b39f90:return State<0x140b39f90>();
case 0x140b3aa00:return State<0x140b3aa00>();
case 0x140b2eeb0:return State<0x140b2eeb0>();
case 0x140b3abe0:return State<0x140b3abe0>();
case 0x140b2ef50:return State<0x140b2ef50>();
case 0x140b3ad30:return State<0x140b3ad30>();
case 0x140b39ef0:return State<0x140b39ef0>();
case 0x140b3a9e0:return State<0x140b3a9e0>();
case 0x140b39750:return State<0x140b39750>();
case 0x140b39f10:return State<0x140b39f10>();
case 0x140b39f30:return State<0x140b39f30>();
case 0x140b39dd0:return State<0x140b39dd0>();
case 0x140b39df0:return State<0x140b39df0>();
case 0x140b3a050:return State<0x140b3a050>();
case 0x140b39d90:return State<0x140b39d90>();
case 0x140b39db0:return State<0x140b39db0>();
case 0x140b39e90:return State<0x140b39e90>();
case 0x140b3aee8:return State<0x140b3aee8>();
case 0x140b3b248:return State<0x140b3b248>();
case 0x140b3af08:return State<0x140b3af08>();
case 0x140b3b228:return State<0x140b3b228>();
case 0x140b39ab0:return State<0x140b39ab0>();
case 0x140b39ad0:return State<0x140b39ad0>();
case 0x140b3a070:return State<0x140b3a070>();
case 0x140b3a090:return State<0x140b3a090>();
case 0x140b3aa60:return State<0x140b3aa60>();
case 0x140b3af28:return State<0x140b3af28>();
case 0x140b3af48:return State<0x140b3af48>();
case 0x140b39af0:return State<0x140b39af0>();
case 0x140b3a010:return State<0x140b3a010>();
case 0x140b3a030:return State<0x140b3a030>();
case 0x140b3aa20:return State<0x140b3aa20>();
case 0x140b3aa40:return State<0x140b3aa40>();
case 0x140b39d70:return State<0x140b39d70>();
case 0x140b3b268:return State<0x140b3b268>();
case 0x140b3b288:return State<0x140b3b288>();
case 0x140b39b90:return State<0x140b39b90>();
case 0x140b39ff0:return State<0x140b39ff0>();
case 0x140b39fb0:return State<0x140b39fb0>();
case 0x140b39fd0:return State<0x140b39fd0>();
case 0x140b39e10:return State<0x140b39e10>();
case 0x140b39e30:return State<0x140b39e30>();
case 0x140b3aae0:return State<0x140b3aae0>();
case 0x140b3ab00:return State<0x140b3ab00>();
default:throw std::invalid_argument("Unknown perception selector");}}
void Clear_Perception_Selector(std::uintptr_t id){game_stl::Free_Storage(&Perception_Selector(id));}
}
