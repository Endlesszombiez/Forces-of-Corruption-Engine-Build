#pragma once
#include "game/statics/msvc_stl.hpp"
#include <cstdint>
namespace engine::ai {
enum class Property_Marshaller : unsigned { Reinforcement, FreeStore, Budget, TechTree, Plan, Production, Hero, TerrainType, Survival, TacticalBuild, Contrast };
game_stl::Vector<void*>* Property_Lists();
void Initialize_Property_Lists();
void Shutdown_Property_Lists() noexcept;
void* Property_Marshaller_Object(Property_Marshaller);
void* Restore_Property_Marshaller(Property_Marshaller);
const void* Instantiation_Marshaller_Base_Table();
const void* Contrast_Marshaller_Table();
void*& Contrast_Marshaller_Instance_Storage() noexcept;
void* Contrast_Marshaller_Instance();
std::uint8_t& Property_Estimate_Mode() noexcept;
void* Delete_Instantiation_Marshaller(void*, std::uint32_t flags);
}
