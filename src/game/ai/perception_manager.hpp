#pragma once
#include "perception_function.hpp"
#include "proposal_manager.hpp"
namespace engine::ai {
using Perception_Manager = Proposal_Manager;
void*& Perception_Manager_Slot();
void Create_Perception_Manager();
void* Delete_Perception_Manager(void*,std::uint32_t);
void Shutdown_Perception_Manager(void*);
Perception_Function* Find_Perception_Function(void*,const void* name);
void* Perception_Iterator_Begin(void*,void* output);
void* Perception_Iterator_End(void*,void* output);
bool Read_Perception_Equations(void*,const std::string& filename,bool reload);
bool Initialize_Perception_Manager(void*,ArchiveManagerClass*,bool reload);
void Initialize_Native_Perception(void*,Perception_Alias,Perception_Evaluate,Perception_Hash,
    Perception_Random,Perception_Allocate,Perception_Check_Date,Perception_Cache_Date,
    Perception_Conversion_Lookup,Perception_Add,Perception_Clear,ArchiveManagerClass*,bool*,
    const DynamicVectorClass<std::string>&);
// Opaque ABI adapters for the recovered game callers.
void* Get_Perception_Function(void*,const void* name);
bool Evaluate_Perception(const void*,const void*,void* output);
void* Get_Perception_Function_Token_String(void*);
}
