#pragma once
#include "game/foundation/hash_map_layout.hpp"
#include "game/io/dynamic_vector.hpp"
#include <string>
class ArchiveManagerClass;
namespace engine::ai {
using Perception_Evaluator_Map=foundation::HashMapLayout<std::int32_t,std::uint64_t>;
Perception_Evaluator_Map& Global_Perception_Evaluators();
void Clear_Perception_Evaluators();
void Shutdown_Perception_Evaluators();
std::uint64_t Lookup_Perception_Local(void*,std::uint32_t);
std::uint64_t Lookup_Perception_Value(void*,std::uint32_t);
struct Perception_Context;
struct Perception_Function;
struct Perception_Evaluation_State {
 bool Add(std::int32_t token,double payload);
 void Clear();
};
struct Perception_Conversion;
using Perception_Alias=bool(*)(Perception_Context*,std::int32_t,std::int32_t);
using Perception_Evaluate=bool(*)(const Perception_Context*,Perception_Evaluation_State&,double&);
using Perception_Hash=void(*)(const Perception_Context&,const Perception_Function&);
using Perception_Random=float(*)(float,float);
using Perception_Allocate=void*(*)(std::uint32_t);
using Perception_Check_Date=bool(*)(const std::string&);
using Perception_Cache_Date=void(*)(const std::string&);
using Perception_Conversion_Lookup=const Perception_Conversion*(*)(const std::string&);
using Perception_Add=bool(Perception_Evaluation_State::*)(std::int32_t,double);
using Perception_Clear=void(Perception_Evaluation_State::*)();
static_assert(sizeof(Perception_Add)==sizeof(void*) && sizeof(Perception_Clear)==sizeof(void*));
using Perception_Initialize=void(*)(void*,Perception_Alias,Perception_Evaluate,Perception_Hash,Perception_Random,Perception_Allocate,Perception_Check_Date,Perception_Cache_Date,Perception_Conversion_Lookup,Perception_Add,Perception_Clear,ArchiveManagerClass*,bool*,const DynamicVectorClass<std::string>&);
void Bind_Perception_Callbacks(Perception_Initialize);
void Bind_Perception_Runtime();
}
