#pragma once
#include "game/statics/msvc_stl.hpp"
#include "game/anim/animation_bits.hpp"
namespace engine::ai {
game_stl::Vector<std::uint32_t>& Perception_Dword_Scratch(std::uintptr_t);
void Clear_Perception_Dword_Scratch(std::uintptr_t);
template<std::uintptr_t Id> void Clear_Perception_Dword_Scratch_Entry(){Clear_Perception_Dword_Scratch(Id);}

game_stl::Vector<void*>& Perception_Type_Scratch(std::uintptr_t);
void Clear_Perception_Type_Scratch(std::uintptr_t);
template<std::uintptr_t Id> void Clear_Perception_Type_Scratch_Entry(){Clear_Perception_Type_Scratch(Id);}
game_stl::Vector<std::uint64_t>& Perception_Mask_Scratch(std::uintptr_t);
void Clear_Perception_Mask_Scratch(std::uintptr_t);
template<std::uintptr_t Id> void Clear_Perception_Mask_Scratch_Entry(){Clear_Perception_Mask_Scratch(Id);}
game_stl::Vector<void*>& Required_Unit_Types_Scratch();
game_stl::Vector<std::uint64_t>& Perception_Category_Scratch();
void Clear_Required_Unit_Types_Scratch();
void Clear_Perception_Category_Scratch();
game_stl::Vector<game_stl::String>& Perception_Name_Scratch(std::uintptr_t);
void Clear_Perception_Name_Scratch(std::uintptr_t);
template<std::uintptr_t Id> void Clear_Perception_Name_Scratch_Entry(){Clear_Perception_Name_Scratch(Id);}
game_stl::Vector<game_stl::String>& Script_Type_Names_Scratch();
game_stl::Vector<void*>& Script_Type_Values_Scratch();
void Clear_Script_Type_Names_Scratch();
void Clear_Script_Type_Values_Scratch();
game_stl::Vector<void*>& Perception_Refresh_Scratch();
game_stl::Vector<void*>* Perception_Reachability_Vectors();
AnimationBits* Perception_Reachability_Bits();
void Clear_Perception_Refresh_Scratch();
void Clear_Perception_Reachability_Vectors();
void Clear_Perception_Reachability_Bits();
}
