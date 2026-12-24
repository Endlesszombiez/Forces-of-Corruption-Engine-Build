#pragma once
#include "perception_runtime.hpp"
#include "game/statics/msvc_stl.hpp"
namespace engine::ai {
struct Perception_Program_Node;
struct Perception_Function {
    const void* Table;
    game_stl::Vector<Perception_Program_Node*> Nodes;
    game_stl::String Name;
};
static_assert(sizeof(Perception_Function)==0x40 && offsetof(Perception_Function,Name)==0x20);
struct Perception_Function_Services {
    void* Tokens;
    Perception_Evaluate Evaluate;
    Perception_Hash Hash;
    Perception_Random Random;
    Perception_Conversion_Lookup Conversion;
    Perception_Add Add;
    Perception_Clear Clear;
};
void Configure_Perception_Functions(const Perception_Function_Services&);
Perception_Function* Build_Perception_Function(const std::string& expression,const std::string& name);
bool Rebuild_Perception_Function(Perception_Function*,const std::string& expression);
void Reset_Perception_Function(Perception_Function*) noexcept;
void* Delete_Perception_Function(void*,std::uint32_t);
bool Evaluate_Perception_Function(const Perception_Function*,const Perception_Context*,double*);
const game_stl::String* Perception_Function_Token_Name(const Perception_Function*);
void Report_Perception_Error(const char* name,const char* message);
}
