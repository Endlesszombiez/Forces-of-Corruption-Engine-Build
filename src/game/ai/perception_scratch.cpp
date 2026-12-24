#include <stdexcept>
#include "perception_scratch.hpp"
namespace engine::ai {
namespace {
struct Dword_Scratch {game_stl::Vector<std::uint32_t> Values{};~Dword_Scratch(){game_stl::Free_Storage(&Values);}};
template<std::uintptr_t Id> Dword_Scratch& Dword_State(){static Dword_Scratch storage;return storage;}
struct Refresh_Scratch {
 game_stl::Vector<void*> Values{};
 ~Refresh_Scratch(){game_stl::Free_Storage(&Values);}
};
struct Reachability_Scratch {
 game_stl::Vector<void*> Vectors[2]{};AnimationBits Bits[2]{};
 ~Reachability_Scratch(){for(int i=1;i>=0;--i){clear_animation_auxiliary_storage(Bits+i);game_stl::Free_Storage(Vectors+i);}}
};
void Tidy_Names(game_stl::Vector<game_stl::String>& v){for(auto* p=v.First;p!=v.Last;++p)game_stl::Tidy(p);game_stl::Free_Storage(&v);}
struct Name_Scratch {game_stl::Vector<game_stl::String> Values{};~Name_Scratch(){Tidy_Names(Values);}};
template<std::uintptr_t Id> auto& Name_State(){static Name_Scratch storage;return storage.Values;}
struct Script_Type_Scratch {
 game_stl::Vector<game_stl::String> Names{};game_stl::Vector<void*> Types{};
 ~Script_Type_Scratch(){Tidy_Names(Names);game_stl::Free_Storage(&Types);}
};
Script_Type_Scratch& Script_Types(){static Script_Type_Scratch storage;return storage;}
template<std::uintptr_t Id> Refresh_Scratch& Type_State(){static Refresh_Scratch storage;return storage;}
Refresh_Scratch& Required_Types(){static Refresh_Scratch storage;return storage;}
struct Category_Scratch {game_stl::Vector<std::uint64_t> Values{};~Category_Scratch(){game_stl::Free_Storage(&Values);}};
template<std::uintptr_t Id> Category_Scratch& Mask_State(){static Category_Scratch storage;return storage;}
Category_Scratch& Categories(){static Category_Scratch storage;return storage;}
Refresh_Scratch& Refresh(){static Refresh_Scratch storage;return storage;}
Reachability_Scratch& Reachability(){static Reachability_Scratch storage;return storage;}
}
game_stl::Vector<std::uint32_t>& Perception_Dword_Scratch(std::uintptr_t id){switch(id){
 case 0x140b3b0e8:return Dword_State<0x140b3b0e8>().Values;
 case 0x140b3b108:return Dword_State<0x140b3b108>().Values;
 default:throw std::invalid_argument("Unknown perception dword scratch");}}
void Clear_Perception_Dword_Scratch(std::uintptr_t id){game_stl::Free_Storage(&Perception_Dword_Scratch(id));}

game_stl::Vector<void*>& Perception_Type_Scratch(std::uintptr_t id){switch(id){
 case 0x140b39c30:return Type_State<0x140b39c30>().Values;
 case 0x140b3b2e8:return Type_State<0x140b3b2e8>().Values;
 case 0x140b3b328:return Type_State<0x140b3b328>().Values;
 case 0x140b3b388:return Type_State<0x140b3b388>().Values;
 case 0x140b3b008:return Type_State<0x140b3b008>().Values;
 default:throw std::invalid_argument("Unknown perception type scratch");}}
void Clear_Perception_Type_Scratch(std::uintptr_t id){game_stl::Free_Storage(&Perception_Type_Scratch(id));}
game_stl::Vector<std::uint64_t>& Perception_Mask_Scratch(std::uintptr_t id){switch(id){
 case 0x140b3ab80:return Categories().Values;
 case 0x140b3abc0:return Mask_State<0x140b3abc0>().Values;
 default:throw std::invalid_argument("Unknown perception mask scratch");}}
void Clear_Perception_Mask_Scratch(std::uintptr_t id){game_stl::Free_Storage(&Perception_Mask_Scratch(id));}
game_stl::Vector<void*>& Required_Unit_Types_Scratch(){return Required_Types().Values;}
game_stl::Vector<std::uint64_t>& Perception_Category_Scratch(){return Categories().Values;}
void Clear_Required_Unit_Types_Scratch(){game_stl::Free_Storage(&Required_Types().Values);}
void Clear_Perception_Category_Scratch(){game_stl::Free_Storage(&Categories().Values);}
game_stl::Vector<game_stl::String>& Perception_Name_Scratch(std::uintptr_t id){switch(id){
 case 0x140b3b308:return Name_State<0x140b3b308>();
 case 0x140b39c50:return Script_Types().Names;
 case 0x140b39b70:return Name_State<0x140b39b70>();
 case 0x140b3b1a8:return Name_State<0x140b3b1a8>();
 case 0x140b3a0d0:return Name_State<0x140b3a0d0>();
case 0x140b3ab40:return Name_State<0x140b3ab40>();
case 0x140b3ab60:return Name_State<0x140b3ab60>();
 case 0x140b3ab20:return Name_State<0x140b3ab20>();
 case 0x140b39bb0:return Name_State<0x140b39bb0>();
case 0x140b39bd0:return Name_State<0x140b39bd0>();
 case 0x140b39bf0:return Name_State<0x140b39bf0>();
case 0x140b3b348:return Name_State<0x140b3b348>();
 case 0x140b3ac70:return Name_State<0x140b3ac70>();
case 0x140b39c10:return Name_State<0x140b39c10>();
case 0x140b3a0b0:return Name_State<0x140b3a0b0>();
case 0x140b3aba0:return Name_State<0x140b3aba0>();
case 0x140b3b368:return Name_State<0x140b3b368>();
case 0x140b3afe8:return Name_State<0x140b3afe8>();
 default:throw std::invalid_argument("Unknown perception name scratch");}}
void Clear_Perception_Name_Scratch(std::uintptr_t id){Tidy_Names(Perception_Name_Scratch(id));}
game_stl::Vector<game_stl::String>& Script_Type_Names_Scratch(){return Script_Types().Names;}
game_stl::Vector<void*>& Script_Type_Values_Scratch(){return Script_Types().Types;}
void Clear_Script_Type_Names_Scratch(){Tidy_Names(Script_Types().Names);}
void Clear_Script_Type_Values_Scratch(){game_stl::Free_Storage(&Script_Types().Types);}
game_stl::Vector<void*>& Perception_Refresh_Scratch(){return Refresh().Values;}
game_stl::Vector<void*>* Perception_Reachability_Vectors(){return Reachability().Vectors;}
AnimationBits* Perception_Reachability_Bits(){return Reachability().Bits;}
void Clear_Perception_Refresh_Scratch(){game_stl::Free_Storage(&Refresh().Values);}
void Clear_Perception_Reachability_Vectors(){for(int i=1;i>=0;--i)game_stl::Free_Storage(Reachability().Vectors+i);}
void Clear_Perception_Reachability_Bits(){for(int i=1;i>=0;--i)clear_animation_auxiliary_storage(Reachability().Bits+i);}
}
